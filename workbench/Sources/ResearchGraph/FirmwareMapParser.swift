import Foundation
import SQLite3

public struct MapValidationError: LocalizedError, Sendable {
    public let problems: [String]

    public var errorDescription: String? { problems.joined(separator: "\n") }
}

public extension FirmwareMap {
    static func load(repository: URL) throws -> FirmwareMap {
        // The installed app, CLI and helper share a single read-only SQLite snapshot.
        // Fixture repositories without project tools keep the legacy parser.
        if FileManager.default.fileExists(atPath: repository.appendingPathComponent("tools/memory.py").path) {
            let home = ProcessInfo.processInfo.environment["PLYR_MEMORY_HOME"]
                ?? NSHomeDirectory() + "/Library/Application Support/PLYRMemory"
            var db: OpaquePointer?
            defer { sqlite3_close(db) }
            guard sqlite3_open_v2(home + "/memory.sqlite3", &db, SQLITE_OPEN_READONLY, nil) == SQLITE_OK else {
                throw MapValidationError(problems: ["Project memory unavailable at " + home])
            }
            sqlite3_busy_timeout(db, 5000)
            var statement: OpaquePointer?
            defer { sqlite3_finalize(statement) }
            guard sqlite3_prepare_v2(db, "SELECT graph,stream FROM snapshot WHERE id=1", -1, &statement, nil) == SQLITE_OK,
                  sqlite3_step(statement) == SQLITE_ROW,
                  let graph = sqlite3_column_text(statement, 0),
                  let stream = sqlite3_column_text(statement, 1) else {
                throw MapValidationError(problems: ["Unable to read the firmware snapshot"])
            }
            return try parse(markdown: String(cString: graph), stream: String(cString: stream))
        }
        let markdown = try String(contentsOf: repository.appendingPathComponent("FIRMWARE_MAP.md"), encoding: .utf8)
        let stream = try String(contentsOf: repository.appendingPathComponent("STREAM.md"), encoding: .utf8)
        return try parse(markdown: markdown, stream: stream)
    }

    static func parse(markdown: String, stream: String) throws -> FirmwareMap {
        var parser = FirmwareMapParser(markdown: markdown, stream: stream)
        return try parser.parse()
    }
}

private struct FirmwareMapParser {
    private struct NodeHeading {
        let id: String
        let title: String
    }

    private struct NodeBlock {
        let rawHeading: String
        let line: Int
        let headings: [NodeHeading]
        var facts: [MapEvidence] = []
    }

    private struct SubsystemBlock {
        let title: String
        let line: Int
        var nodeIDs: [String] = []
    }

    private enum Section {
        case subsystem, links, other
    }

    private static let identifierPattern = #"[A-Za-z][A-Za-z0-9-]*:[^\s`,;():]+(?::[^\s`,;():]+)*"#
    private static let headingPattern = NSRegularExpression(knownPattern: "^(\(identifierPattern))(?:[ \\t]+(.*))?$")
    private static let linkPattern = NSRegularExpression(knownPattern: "^- (\(identifierPattern)) -> (\(identifierPattern)) : (.+)$")
    private static let tagPattern = NSRegularExpression(knownPattern: #"\[((?:live|static|inferred|hypothesis|open)\b[^\[\]]*)\]"#)
    private static let kindPattern = NSRegularExpression(knownPattern: #"\b(live|static|inferred|hypothesis|open)\b"#)
    private static let syncPattern = NSRegularExpression(knownPattern: #"^Last synced with STREAM\.md: .*\(line (\d+)\)\.?$"#)
    private static let streamPattern = NSRegularExpression(knownPattern: #"\bSTREAM (\d+(?:-\d+)?(?:, \d+(?:-\d+)?)*)\b"#)
    private static let addressPattern = NSRegularExpression(knownPattern: #"^[0-9A-Fa-f]{8}$"#)

    let markdown: String
    let streamLines: [String]
    private var section = Section.other
    private var block: NodeBlock?
    private var subsystemBlocks: [SubsystemBlock] = []
    private var nodes: [String: MapNode] = [:]
    private var links: [MapLink] = []
    private var syncLine: Int?
    private var subsystemNames: Set<String> = []
    private var problems: [String] = []

    init(markdown: String, stream: String) {
        self.markdown = markdown
        self.streamLines = Self.lines(of: stream)
    }

    mutating func parse() throws -> FirmwareMap {
        for (offset, raw) in Self.lines(of: markdown).enumerated() {
            let line = offset + 1
            let references = streamReferences(on: raw, line: line)
            if raw.hasPrefix("Last synced with STREAM.md:") {
                recordSync(raw, line: line)
            }
            if raw.hasPrefix("## ") {
                finishNode()
                enterSection(String(raw.dropFirst(3)).trimmingCharacters(in: .whitespaces), line: line)
            } else if !raw.trimmingCharacters(in: .whitespaces).isEmpty {
                switch section {
                case .subsystem: parseSubsystem(raw, line: line, references: references)
                case .links: parseLink(raw, line: line, references: references)
                case .other: break
                }
            }
        }
        finishNode()

        if syncLine == nil { problems.append("Missing valid Last synced with STREAM.md line") }
        if nodes.isEmpty { problems.append("The map has no subsystem elements") }
        for link in links {
            for end in [link.sourceID, link.destinationID] where nodes[end] == nil {
                problems.append("Line \(link.id): link endpoint \(end) has no element heading")
            }
        }
        guard problems.isEmpty, let syncLine else { throw MapValidationError(problems: problems) }
        let subsystems = subsystemBlocks.map { MapSubsystem(id: $0.title, title: $0.title, line: $0.line, nodeIDs: $0.nodeIDs) }
        return FirmwareMap(schemaVersion: 1, markdown: markdown, syncedStreamLine: syncLine,
                           streamLines: streamLines, subsystems: subsystems, nodes: nodes, links: links)
    }

    private mutating func enterSection(_ title: String, line: Int) {
        if title.hasPrefix("Subsystem:") {
            let name = title.dropFirst("Subsystem:".count).trimmingCharacters(in: .whitespaces)
            if name.isEmpty { problems.append("Line \(line): empty subsystem title") }
            if !subsystemNames.insert(name).inserted {
                problems.append("Line \(line): repeated subsystem \(name)")
            }
            subsystemBlocks.append(SubsystemBlock(title: name, line: line))
            section = .subsystem
        } else {
            section = title == "Links" ? .links : .other
        }
    }

    private mutating func parseSubsystem(_ raw: String, line: Int, references: [StreamReference]) {
        if raw.hasPrefix("### ") {
            finishNode()
            let parts = String(raw.dropFirst(4)).components(separatedBy: " / ")
            var headings: [NodeHeading] = []
            for part in parts {
                let text = part.trimmingCharacters(in: .whitespaces)
                if let groups = Self.headingPattern.groups(in: text).first {
                    headings.append(NodeHeading(id: groups[1], title: groups[2]))
                } else if let previous = headings.popLast(), !text.contains(":") {
                    headings.append(NodeHeading(id: previous.id, title: previous.title + " / " + text))
                } else {
                    problems.append("Line \(line): malformed element heading part \(text)")
                    return
                }
            }
            block = NodeBlock(rawHeading: raw, line: line, headings: headings)
            return
        }
        let trimmed = raw.trimmingCharacters(in: .whitespaces)
        if trimmed.hasPrefix("- ") || trimmed == "status: retired" {
            guard block != nil else {
                problems.append("Line \(line): fact has no element heading")
                return
            }
            let fact = trimmed.hasPrefix("- ") ? String(trimmed.dropFirst(2)) : trimmed
            let evidence = makeEvidence(fact, line: line, references: references)
            block?.facts.append(evidence)
            return
        }
        problems.append("Line \(line): malformed subsystem content \(trimmed)")
    }

    private mutating func finishNode() {
        guard let block, let subsystem = subsystemBlocks.indices.last else { return }
        self.block = nil
        for heading in block.headings {
            if let previous = nodes[heading.id] {
                problems.append("Line \(block.line): \(heading.id) already appears on line \(previous.line)")
                continue
            }
            let parts = heading.id.split(separator: ":")
            let kind = String(parts[0])
            let explicitTarget = parts.count >= 3 ? FirmwareTarget(rawValue: parts[1].lowercased()) : nil
            let address: FirmwareAddress?
            if ["fn", "ram", "tbl", "flash"].contains(kind), let tail = parts.last,
                Self.addressPattern.groups(in: String(tail)).first != nil, let value = UInt32(tail, radix: 16) {
                address = FirmwareAddress(value: value, target: parts.count == 2 ? .master : explicitTarget)
            } else {
                address = nil
            }
            let location = address.flatMap { GhidraLocation.knownLocation(for: $0, markdown: markdown) }
            nodes[heading.id] = MapNode(id: heading.id, title: heading.title.isEmpty ? heading.id : heading.title,
                                         subsystemID: subsystemBlocks[subsystem].title, kind: kind,
                                         heading: block.rawHeading, line: block.line, compoundIDs: block.headings.map(\.id),
                                         target: address?.target ?? explicitTarget, address: address,
                                         ghidra: location, facts: block.facts)
            subsystemBlocks[subsystem].nodeIDs.append(heading.id)
        }
    }

    private mutating func parseLink(_ raw: String, line: Int, references: [StreamReference]) {
        guard let groups = Self.linkPattern.groups(in: raw).first else {
            problems.append("Line \(line): malformed link \(raw)")
            return
        }
        let evidence = makeEvidence(groups[3], line: line, references: references)
        links.append(MapLink(sourceID: groups[1], destinationID: groups[2], evidence: evidence))
    }

    private mutating func makeEvidence(_ text: String, line: Int, references: [StreamReference]) -> MapEvidence {
        let tags = Self.tagPattern.groups(in: text).map { tag in
            let kinds = Self.kindPattern.groups(in: tag[1]).compactMap { MapEvidenceKind(rawValue: $0[1]) }
            return MapEvidenceTag(text: tag[0], kinds: kinds)
        }
        if tags.isEmpty && text != "status: retired" {
            problems.append("Line \(line): missing evidence tag in \(text.prefix(80))")
        }
        return MapEvidence(line: line, text: text, tags: tags, streamReferences: references)
    }

    private mutating func recordSync(_ raw: String, line: Int) {
        guard syncLine == nil else {
            problems.append("Line \(line): duplicate STREAM sync declaration")
            return
        }
        guard let groups = Self.syncPattern.groups(in: raw).first, let declaredLine = Int(groups[1]) else {
            problems.append("Line \(line): invalid STREAM sync declaration")
            return
        }
        syncLine = declaredLine
        if declaredLine != streamLines.count {
            problems.append("Line \(line): synced line \(declaredLine), STREAM.md has \(streamLines.count) lines")
        }
    }

    private mutating func streamReferences(on text: String, line: Int) -> [StreamReference] {
        var references: [StreamReference] = []
        for group in Self.streamPattern.groups(in: text) {
            for part in group[1].components(separatedBy: ", ") {
                let bounds = part.split(separator: "-")
                guard let first = bounds.first.flatMap({ Int($0) }), let last = bounds.last.flatMap({ Int($0) }),
                      first >= 1, last >= first, last <= streamLines.count else {
                    problems.append("Line \(line): invalid STREAM citation \(part) for \(streamLines.count) lines")
                    continue
                }
                references.append(StreamReference(firstLine: first, lastLine: last))
            }
        }
        return references
    }

    private static func lines(of text: String) -> [String] {
        var lines = text.replacingOccurrences(of: "\r\n", with: "\n").components(separatedBy: "\n")
        if lines.last == "" { lines.removeLast() }
        return lines
    }
}

private extension NSRegularExpression {
    convenience init(knownPattern: String) {
        // These grammar expressions are constants compiled in this module.
        try! self.init(pattern: knownPattern)
    }

    func groups(in text: String) -> [[String]] {
        matches(in: text, range: NSRange(text.startIndex..., in: text)).map { match in
            (0..<match.numberOfRanges).map { index in
                Range(match.range(at: index), in: text).map { String(text[$0]) } ?? ""
            }
        }
    }
}
