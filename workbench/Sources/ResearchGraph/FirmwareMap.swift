import Foundation

public enum FirmwareTarget: String, Codable, Sendable {
    case master, slave, dongle
}

public struct FirmwareAddress: Codable, Equatable, Sendable {
    public let value: UInt32
    public let target: FirmwareTarget?

    public var hex: String { String(format: "0x%08X", value) }
}

public struct GhidraLocation: Codable, Equatable, Sendable {
    public let address: FirmwareAddress
    public let firmware: String
    public let projectPath: String
    public let programPath: String
    public let imageBase: UInt32
    public let addressSpace: String
    public let isImageBacked: Bool

    public var descriptor: String {
        let target = address.target?.rawValue.capitalized ?? "Unknown chip"
        return "\(target) · \(firmware) · \(projectPath) · \(programPath) · \(addressSpace):\(address.hex)"
    }
}

public enum MapEvidenceKind: String, Codable, CaseIterable, Sendable {
    case live, `static`, inferred, hypothesis, open
}

public struct MapEvidenceTag: Codable, Equatable, Sendable {
    public let text: String
    public let kinds: [MapEvidenceKind]
}

public struct StreamReference: Codable, Equatable, Sendable {
    public let firstLine: Int
    public let lastLine: Int
}

public struct MapEvidence: Codable, Equatable, Sendable {
    public let line: Int
    public let text: String
    public let tags: [MapEvidenceTag]
    public let streamReferences: [StreamReference]

    public var kinds: Set<MapEvidenceKind> { Set(tags.flatMap(\.kinds)) }
    public var strongest: MapEvidenceKind? { MapEvidenceKind.allCases.first(where: kinds.contains) }
}

public struct MapNode: Codable, Equatable, Identifiable, Sendable {
    public let id: String
    public let title: String
    public let subsystemID: String
    public let kind: String
    public let heading: String
    public let line: Int
    public let compoundIDs: [String]
    public let target: FirmwareTarget?
    public let address: FirmwareAddress?
    public let ghidra: GhidraLocation?
    public let facts: [MapEvidence]

    public var isRetired: Bool {
        facts.contains { $0.text.trimmingCharacters(in: .whitespaces) == "status: retired" ||
            $0.text.hasPrefix("status: retired [") }
    }
}

public struct MapSubsystem: Codable, Equatable, Identifiable, Sendable {
    public let id: String
    public let title: String
    public let line: Int
    public let nodeIDs: [String]
}

public struct MapLink: Codable, Equatable, Identifiable, Sendable {
    public let sourceID: String
    public let destinationID: String
    public let evidence: MapEvidence

    public var id: Int { evidence.line }
    public var text: String { evidence.text }
}

public enum GraphDirection: String, Codable, Sendable {
    case upstream, downstream
}

public struct FirmwareMap: Codable, Sendable {
    public let schemaVersion: Int
    public let markdown: String
    public let syncedStreamLine: Int
    public let streamLines: [String]
    public let subsystems: [MapSubsystem]
    public let nodes: [String: MapNode]
    public let links: [MapLink]

    public func search(_ query: String) -> [MapNode] {
        let term = query.trimmingCharacters(in: .whitespacesAndNewlines).lowercased()
        guard !term.isEmpty else { return [] }

        let commandText = term.replacingOccurrences(of: "^race[: ]+", with: "", options: .regularExpression)
        let bareTerm = commandText.hasPrefix("0x") ? String(commandText.dropFirst(2)) : commandText
        let command = bareTerm.count == 4 ? UInt16(bareTerm, radix: 16) : nil

        let matches = subsystems.flatMap(\.nodeIDs).compactMap { id -> (MapNode, Int)? in
            guard let node = nodes[id] else { return nil }
            let lowerID = id.lowercased()
            let address = node.address?.hex.lowercased()
            if lowerID == term || address == term || address == "0x" + bareTerm { return (node, 0) }
            if let command, node.containsRACECommand(command) { return (node, 1) }
            if node.title.lowercased().contains(term) { return (node, 2) }
            if lowerID.contains(term) || address?.contains(term) == true { return (node, 3) }
            if node.kind == "race", node.facts.contains(where: { $0.text.lowercased().contains(term) }) {
                return (node, 4)
            }
            return nil
        }
        return matches.sorted { lhs, rhs in
            if lhs.1 != rhs.1 { return lhs.1 < rhs.1 }
            if lhs.0.line != rhs.0.line { return lhs.0.line < rhs.0.line }
            return lhs.0.id < rhs.0.id
        }.map(\.0)
    }

    public func reachable(from id: String, direction: GraphDirection) -> Set<String> {
        guard nodes[id] != nil else { return [] }
        var adjacency: [String: [String]] = [:]
        for link in links {
            switch direction {
            case .upstream: adjacency[link.destinationID, default: []].append(link.sourceID)
            case .downstream: adjacency[link.sourceID, default: []].append(link.destinationID)
            }
        }

        var visited: Set = [id]
        var pending = [id]
        while let next = pending.popLast() {
            for neighbor in adjacency[next, default: []] where visited.insert(neighbor).inserted {
                pending.append(neighbor)
            }
        }
        visited.remove(id)
        return visited
    }

    public func streamEvidence(for reference: StreamReference) -> [String] {
        guard reference.firstLine > 0, reference.lastLine >= reference.firstLine,
            reference.lastLine <= streamLines.count else { return [] }
        return Array(streamLines[(reference.firstLine - 1)..<reference.lastLine])
    }
}

private extension MapNode {
    func containsRACECommand(_ command: UInt16) -> Bool {
        guard kind == "race" else { return false }
        guard let commandToken = id.dropFirst("race:".count).split(separator: "/", maxSplits: 1).first else { return false }
        let ends = commandToken.components(separatedBy: "..")
        guard let first = ends.first.flatMap({ UInt16($0, radix: 16) }) else { return false }
        if ends.count == 1 { return command == first }
        guard ends.count == 2, let last = UInt16(ends[1], radix: 16), first <= last else { return false }
        return first...last ~= command
    }
}
