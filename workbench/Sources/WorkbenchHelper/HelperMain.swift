import Darwin
import DeviceProtocol
import DeviceService
import Foundation
import ResearchGraph
import WorkbenchIPC
import os

@main struct HelperMain {
    @MainActor static func main() {
        let log = Logger(subsystem: WorkbenchWire.bundleID, category: "helper")
        do {
            let bundle = Bundle.main
            guard let team = bundle.object(forInfoDictionaryKey: "WorkbenchSigningTeam") as? String,
                  let requirement = WorkbenchWire.requirement(identifier: WorkbenchWire.bundleID, team: team),
                  let menuRequirement = WorkbenchWire.requirement(identifier: WorkbenchWire.menuID, team: team),
                  let path = bundle.object(forInfoDictionaryKey: "ResearchRepository") as? String else {
                throw WorkbenchFault("Missing signed helper configuration.")
            }
            let map = try FirmwareMap.load(repository: URL(fileURLWithPath: path, isDirectory: true))
            let catalog = try BindingCatalog.load(mapIDs: Set(map.nodes.keys))
            let support = FileManager.default.homeDirectoryForCurrentUser
                .appendingPathComponent("Library/Application Support/PLYR Workbench", isDirectory: true)
            let configuredPeer = UserDefaults.standard.string(forKey: "BLEPeer")
            let transport = BLETransport(peer: configuredPeer.flatMap(UUID.init(uuidString:)),
                                         bleOnly: UserDefaults.standard.bool(forKey: Server.bleOnlyKey))
            let service = DeviceService(transport: transport, catalog: catalog,
                                        backupDirectory: support.appendingPathComponent("Backups", isDirectory: true),
                                        manageMacOutputs: true)
            let server = Server(service: service)
            do {
                // Stay idle until the user has chosen Connect. A restart keeps that choice.
                if UserDefaults.standard.bool(forKey: Server.connectKey) {
                    try server.checkLegacyOwner()
                    service.start()
                }
            } catch {
                log.info("BLE waiting for legacy owner to exit")
            }
            let application = NSXPCListener(machServiceName: WorkbenchWire.userService)
            let inspection = NSXPCListener(machServiceName: WorkbenchWire.inspectionService)
            let appListener = EndpointListener(server: server, signedRequirement: "(\(requirement)) or (\(menuRequirement))")
            let inspectionListener = EndpointListener(server: server, signedRequirement: nil)
            application.delegate = appListener
            inspection.delegate = inspectionListener
            application.resume()
            inspection.resume()
            log.info("Listening for application and inspection requests")
            withExtendedLifetime((application, inspection, appListener, inspectionListener)) {
                RunLoop.main.run()
            }
        } catch {
            log.error("Helper startup failed: \(error.localizedDescription, privacy: .public)")
            exit(1)
        }
    }
}

private final class EndpointListener: NSObject, NSXPCListenerDelegate {
    let server: Server
    let signedRequirement: String?

    init(server: Server, signedRequirement: String?) {
        self.server = server
        self.signedRequirement = signedRequirement
    }

    func listener(_ listener: NSXPCListener, shouldAcceptNewConnection connection: NSXPCConnection) -> Bool {
        guard connection.effectiveUserIdentifier == geteuid() else { return false }
        let privileged = signedRequirement != nil
        let session = Endpoint(server: server, privileged: privileged)
        if let signedRequirement { connection.setCodeSigningRequirement(signedRequirement) }
        connection.exportedInterface = NSXPCInterface(with: WorkbenchEndpoint.self)
        connection.exportedObject = session
        connection.invalidationHandler = { [session] in
            Task { @MainActor in session.close() }
        }
        connection.resume()
        return true
    }
}

private final class Endpoint: NSObject, WorkbenchEndpoint {
    let server: Server
    let privileged: Bool
    let id = UUID()
    @MainActor private var closed = false

    init(server: Server, privileged: Bool) {
        self.server = server
        self.privileged = privileged
    }

    @MainActor func close() {
        closed = true
        server.setWindow(id, visible: false)
    }

    func request(_ data: Data, reply: @escaping (Data) -> Void) {
        Task { @MainActor in
            let result: WireReply
            do {
                guard !closed else { throw WorkbenchFault("The helper connection has closed.") }
                guard data.count <= 2_000_000 else { throw WorkbenchFault("The request is too large.") }
                let request = try WorkbenchWire.decoder().decode(WireRequest.self, from: data)
                guard request.version == 1, (request.ids?.count ?? 0) <= 128 else {
                    throw WorkbenchFault("Unsupported protocol version or request size.")
                }
                result = try await server.respond(request, session: id, privileged: privileged)
            } catch { result = WireReply(error: error.localizedDescription) }
            reply((try? WorkbenchWire.encoder().encode(result)) ?? Data())
        }
    }
}

@MainActor private final class Server {
    static let connectKey = "ConnectOnStart"
    static let bleOnlyKey = "BLEOnly"
    let service: DeviceService
    private var windows: Set<UUID> = []
    private var publishedGraph: FirmwareMap?
    private var snapshotInProgress = false

    init(service: DeviceService) { self.service = service }

    func setWindow(_ id: UUID, visible: Bool) {
        if visible { windows.insert(id) }
        else { windows.remove(id) }
        service.setGUIVisible(!windows.isEmpty)
    }

    func respond(_ request: WireRequest, session: UUID, privileged: Bool) async throws -> WireReply {
        switch request.command {
        case "status":
            return try WireReply(service.state())
        case "graph":
            guard let publishedGraph else { throw WorkbenchFault("Open the workbench once to publish its launch snapshot.") }
            return try WireReply(publishedGraph)
        case "history":
            return try WireReply(service.history(ids: request.ids))
        case "backups":
            return try WireReply(service.backups())
        case "snapshot":
            guard !snapshotInProgress else { throw WorkbenchFault("A mapped snapshot is already running.") }
            snapshotInProgress = true
            defer { snapshotInProgress = false }
            return try await WireReply(service.captureSnapshot(ids: request.ids))
        case "prepare":
            guard let id = request.ids?.first,
                  let control = service.catalog.controls.first(where: { $0.id == id }) else {
                throw WorkbenchFault("No validated research operation matches that control ID.")
            }
            return try WireReply(ResearchPreparation(controlID: id, eligible: false,
                                                     reason: control.writeOperation == nil ? control.disabledReason :
                                                        "Apply is available only from the signed Workbench inspector."))
        default:
            guard privileged else { throw WorkbenchFault("This operation requires the signed workbench window.") }
        }

        switch request.command {
        case "visibility":
            setWindow(session, visible: request.enabled == true)
        case "publishGraph":
            guard let payload = request.payload else { throw WorkbenchFault("Missing graph snapshot.") }
            let graph = try WorkbenchWire.decoder().decode(FirmwareMap.self, from: payload)
            guard graph.schemaVersion == 1 else { throw WorkbenchFault("Unsupported graph snapshot version.") }
            publishedGraph = graph
        default:
            guard windows.contains(session) else { throw WorkbenchFault("The workbench window must be open.") }
            switch request.command {
            case "connect":
                try checkLegacyOwner()
                UserDefaults.standard.set(true, forKey: Self.connectKey)
                service.start()
            case "disconnect":
                UserDefaults.standard.set(false, forKey: Self.connectKey)
                service.stop()
            case "bleOnly":
                guard let enabled = request.enabled else { throw WorkbenchFault("Missing BLE Only setting.") }
                try service.setBLEOnly(enabled)
                UserDefaults.standard.set(enabled, forKey: Self.bleOnlyKey)
            case "lineInBoost":
                guard let enabled = request.enabled else { throw WorkbenchFault("Missing AUX gain setting.") }
                try checkLegacyOwner()
                try await service.setLineInBoost(enabled)
            case "interface":
                guard let ids = request.ids, ids.count == 2, let mode = AudioInterface(rawValue: ids[0]),
                      let sessionID = UUID(uuidString: ids[1]) else { throw WorkbenchFault("Invalid route selection.") }
                try checkLegacyOwner()
                try service.selectInterface(mode, sessionID: sessionID)
            case "guard":
                guard let enabled = request.enabled, !enabled || request.ratio != nil else {
                    throw WorkbenchFault("Enabling the guard requires an explicit mix target.")
                }
                try service.setGuardEnabled(enabled, mixRatio: request.ratio ?? 0)
            case "record":
                try service.setRecording(ids: request.ids ?? [])
            case "apply":
                guard let payload = request.payload else { throw WorkbenchFault("No staged operations were supplied.") }
                let operations = try WorkbenchWire.decoder().decode([StagedOperation].self, from: payload)
                guard operations.count <= 32 else { throw WorkbenchFault("Too many staged operations.") }
                return try await WireReply(service.apply(operations))
            case "rollback":
                guard let id = request.ids?.first.flatMap(UUID.init(uuidString:)) else {
                    throw WorkbenchFault("A valid backup ID is required.")
                }
                return try await WireReply(service.rollback(backupID: id))
            default:
                throw WorkbenchFault("Unknown helper operation.")
            }
        }
        return try WireReply(true)
    }

    func checkLegacyOwner() throws {
        let home = FileManager.default.homeDirectoryForCurrentUser
        let legacyAgent = home.appendingPathComponent("Library/LaunchAgents/local.plyr.aux-guard.plist")
        if FileManager.default.fileExists(atPath: legacyAgent.path) {
            throw WorkbenchFault("The legacy AUX guard is installed. Disconnect that BLE owner before connecting the workbench.")
        }

        let process = Process()
        let output = Pipe()
        process.executableURL = URL(fileURLWithPath: "/bin/ps")
        process.arguments = ["-ax", "-o", "command="]
        process.standardOutput = output
        try process.run()
        let data = output.fileHandleForReading.readDataToEndOfFile()
        process.waitUntilExit()
        guard process.terminationStatus == 0, let commands = String(data: data, encoding: .utf8) else {
            throw WorkbenchFault("Unable to check for a competing legacy BLE owner.")
        }
        if commands.split(separator: "\n").contains(where: {
            $0.contains("/CrusherBLE.app/Contents/MacOS/CrusherBLE ") ||
            $0.contains("/CrusherBLE.app/Contents/Helpers/")
        }) {
            throw WorkbenchFault("A legacy CrusherBLE tool is using the headset. Wait for it to exit before connecting.")
        }
    }
}
