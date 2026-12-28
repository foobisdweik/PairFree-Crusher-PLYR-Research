import DeviceService
import Foundation
import ResearchGraph
import WorkbenchIPC
import Darwin

@main struct CLI {
    struct Output<Value: Encodable>: Encodable {
        let version = 1
        let result: Value
    }

    struct NodeOutput: Encodable {
        let node: MapNode
        let occurrences: [Occurrence]
        let links: [MapLink]
        let provenance: [String: String]
    }

    struct Occurrence: Encodable {
        let id: String
        let subsystemID: String
        let sharedReference: Bool
    }

    struct Navigation: Encodable {
        let navigated = false
        let reason = "No compatible live Ghidra navigation bridge was found."
        let location: GhidraLocation
        let descriptor: String
    }

    static func main() async {
        do {
            try await run(Array(CommandLine.arguments.dropFirst()))
        } catch {
            let output = WireReply(error: error.localizedDescription)
            if let data = try? WorkbenchWire.encoder().encode(output) {
                FileHandle.standardError.write(data)
                FileHandle.standardError.write(Data([10]))
            }
            exit(1)
        }
    }

    static func run(_ arguments: [String]) async throws {
        var args = arguments
        var repository: URL?
        if args.first == "--repository", args.count >= 3 {
            repository = URL(fileURLWithPath: args[1], isDirectory: true)
            args.removeFirst(2)
        }
        let command = args.first ?? "help"
        let remaining = Array(args.dropFirst())
        switch command {
        case "help", "--help":
            print("""
            plyr-workbench [--repository PATH] graph | lookup ID | search TERM | ghidra ID
            plyr-workbench status | history [OBSERVATION_ID ...] | snapshot [OBSERVATION_ID ...]
            plyr-workbench backups | prepare CONTROL_ID | compare BEFORE_JSON AFTER_JSON
            Output is JSON v1. The optional repository flag reads the checkout directly for offline graph queries.
            """)
        case "compare":
            guard remaining.count == 2 else { throw WorkbenchFault("Supply the before and after snapshot JSON files.") }
            let snapshots = try remaining.map { path in
                let bytes = try Data(contentsOf: URL(fileURLWithPath: path))
                if let snapshot = try? WorkbenchWire.decoder().decode(DeviceSnapshot.self, from: bytes) { return snapshot }
                return try WorkbenchWire.decoder().decode(SnapshotEnvelope.self, from: bytes).result
            }
            guard snapshots.allSatisfy({ $0.schemaVersion == 1 }) else { throw WorkbenchFault("Unsupported snapshot version.") }
            try emit(SnapshotComparison.compare(snapshots[0], snapshots[1]))
        case "graph", "lookup", "search", "ghidra":
            let graph: FirmwareMap
            if let repository { graph = try FirmwareMap.load(repository: repository) }
            else { graph = try await connection().request(WireRequest("graph")) }
            if command == "graph" { try emit(graph); return }
            let query = remaining.joined(separator: " ")
            guard !query.isEmpty else { throw WorkbenchFault("Provide a search term or canonical element ID.") }
            if command == "search" { try emit(graph.search(query)); return }
            guard let node = graph.nodes[query] else { throw WorkbenchFault("Unknown canonical ID \(query).") }
            if command == "ghidra" {
                guard let location = node.ghidra else { throw WorkbenchFault("No verified image address for this element.") }
                try emit(Navigation(location: location, descriptor: location.descriptor))
                return
            }
            let locations = GraphLayout(map: graph).locations(of: node.id)
            let links = graph.links.filter { $0.sourceID == node.id || $0.destinationID == node.id }
            var provenance: [String: String] = [:]
            for reference in (node.facts + links.map(\.evidence)).flatMap(\.streamReferences) {
                for line in reference.firstLine...reference.lastLine where graph.streamLines.indices.contains(line - 1) {
                    provenance[String(line)] = graph.streamLines[line - 1]
                }
            }
            try emit(NodeOutput(node: node, occurrences: locations.map {
                Occurrence(id: $0.occurrenceID, subsystemID: $0.subsystemID, sharedReference: $0.isReference)
            }, links: links, provenance: provenance))
        case "status":
            let state: ServiceState = try await connection().request(WireRequest(command))
            try emit(state)
        case "history":
            let history: [ObservationSample] = try await connection().request(WireRequest(command, ids: remaining.nilIfEmpty))
            try emit(history)
        case "snapshot":
            let snapshot: DeviceSnapshot = try await connection().request(WireRequest(command, ids: remaining.nilIfEmpty))
            try emit(snapshot)
        case "backups":
            let backups: [PersistentBackup] = try await connection().request(WireRequest(command))
            try emit(backups)
        case "prepare":
            guard remaining.count == 1 else { throw WorkbenchFault("Supply one control ID.") }
            let plan: ResearchPreparation = try await connection().request(WireRequest(command, ids: remaining))
            try emit(plan)
        default:
            throw WorkbenchFault("Unknown command \(command). Run plyr-workbench help.")
        }
    }

    private struct SnapshotEnvelope: Decodable { let result: DeviceSnapshot }

    private static func connection() throws -> WorkbenchClient {
        let cli = URL(fileURLWithPath: CommandLine.arguments[0]).resolvingSymlinksInPath()
        let bundle = cli.deletingLastPathComponent().deletingLastPathComponent().deletingLastPathComponent()
        guard let team = Bundle(url: bundle)?.object(forInfoDictionaryKey: "WorkbenchSigningTeam") as? String else {
            throw WorkbenchFault("Run the CLI from the signed application’s Contents/MacOS directory.")
        }
        return try WorkbenchClient(service: WorkbenchWire.inspectionService, team: team)
    }

    private static func emit<T: Encodable>(_ value: T) throws {
        let bytes = try WorkbenchWire.encoder().encode(Output(result: value))
        FileHandle.standardOutput.write(bytes)
        FileHandle.standardOutput.write(Data([10]))
    }
}

private extension Array {
    var nilIfEmpty: Self? { isEmpty ? nil : self }
}
