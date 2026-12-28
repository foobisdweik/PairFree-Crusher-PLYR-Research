import AppKit
import DeviceProtocol
import DeviceService
import Foundation
import ResearchGraph
import ServiceManagement
import WorkbenchIPC
import os

struct GraphSelections: Equatable {
    var colored: Set<String> = []
    var collapsed: Set<String> = []
    var selected: String?
    var highlighted: Set<String> = []
    var intensity: StagedOperation?
}

@MainActor final class WorkbenchModel: ObservableObject {
    let map: FirmwareMap?
    let catalog: BindingCatalog?
    let launchError: String?
    let loadedAt = Date()
    let team: String?
    let agent = SMAppService.agent(plistName: WorkbenchWire.agentPlist)
    private let logger = Logger(subsystem: WorkbenchWire.bundleID, category: "application")

    @Published private(set) var graph = GraphSelections()
    @Published private(set) var layout: GraphLayout?
    @Published private(set) var service: ServiceState?
    @Published private(set) var status = "Helper not registered"
    @Published private(set) var samples: [ObservationSample] = []
    @Published private(set) var changedNodes: [String: Date] = [:]
    @Published var navigation: Navigation?
    @Published var rawHeld = false
    @Published var rawPinned = false
    @Published var target: ChipTarget = .master
    @Published var message: String?
    @Published private(set) var applying = false
    @Published private(set) var changingGain = false
    @Published private(set) var intensityResult: ApplyStep?
    private var client: WorkbenchClient?
    private var undoStack: [GraphSelections] = []
    private var redoStack: [GraphSelections] = []
    private var windowID: UUID?

    struct Navigation: Equatable {
        let id = UUID()
        let target: Destination
        enum Destination: Equatable {
            case fit, zoom(Double), occurrence(String), subsystem(String)
        }
    }

    init(repository: String? = Bundle.main.object(forInfoDictionaryKey: "ResearchRepository") as? String) {
        team = Bundle.main.object(forInfoDictionaryKey: "WorkbenchSigningTeam") as? String
        do {
            guard let repository else { throw WorkbenchFault("The app bundle does not identify a research checkout.") }
            let map = try FirmwareMap.load(repository: URL(fileURLWithPath: repository, isDirectory: true))
            self.map = map
            do {
                self.catalog = try BindingCatalog.load(mapIDs: Set(map.nodes.keys))
                self.launchError = nil
            } catch {
                self.catalog = nil
                self.launchError = error.localizedDescription
            }
        } catch {
            self.map = nil
            self.catalog = nil
            self.launchError = error.localizedDescription
        }
        rebuildLayout()
        if let map {
            logger.info("Loaded \(map.nodes.count) elements and \(map.links.count) links")
        }
        updateStatus()
    }

    var crusherNode: MapNode? { map?.nodes["dev:11"] }
    var auxNode: MapNode? { map?.nodes["ram:04247684"] }

    func subsystemColor(_ id: String) -> NSColor {
        guard graph.colored.contains(id) else { return .secondaryLabelColor }
        let colors: [NSColor] = [.systemTeal, .systemIndigo, .systemBlue, .systemOrange,
                                 .systemPurple, .systemPink, .systemGreen]
        let index = map?.subsystems.firstIndex { $0.id == id } ?? 0
        return colors[index % colors.count]
    }

    var canUndo: Bool { !undoStack.isEmpty }
    var canRedo: Bool { !redoStack.isEmpty }
    var raw: Bool { rawHeld || rawPinned }
    var isRegistered: Bool { team != nil && agent.status == .enabled }
    var canStopHelper: Bool { team != nil && [.enabled, .requiresApproval].contains(agent.status) }
    var selected: GraphOccurrence? {
        layout?.occurrences.first { $0.id == graph.selected }
    }
    var selectedNode: MapNode? { selected.flatMap { map?.nodes[$0.nodeID] } }
    var selectedControl: ControlBinding? {
        selected.flatMap { occurrence in catalog?.controls.first { $0.id == occurrence.nodeID } }
    }

    func rebuildLayout() {
        guard let map else { return }
        let controls = catalog?.controls.map {
            GraphControl(id: $0.id, title: $0.name, anchorID: $0.mapID, dependencyIDs: $0.dependencyMapIDs)
        } ?? []
        layout = GraphLayout(map: map, collapsed: graph.collapsed, controls: controls)
    }

    private func change(_ update: (inout GraphSelections) -> Void) {
        var next = graph
        update(&next)
        guard next != graph else { return }
        undoStack.append(graph)
        if undoStack.count > 100 { undoStack.removeFirst() }
        redoStack.removeAll()
        restore(next)
    }

    private func restore(_ previous: GraphSelections) {
        let relayout = graph.collapsed != previous.collapsed
        graph = previous
        if relayout { rebuildLayout() }
    }

    func undo() {
        guard !applying, let previous = undoStack.popLast() else { return }
        redoStack.append(graph)
        restore(previous)
    }

    func redo() {
        guard !applying, let next = redoStack.popLast() else { return }
        undoStack.append(graph)
        restore(next)
    }

    func toggleColor(_ id: String) {
        change { if $0.colored.remove(id) == nil { $0.colored.insert(id) } }
    }

    var allSubsystemsColored: Bool {
        guard let subsystems = map?.subsystems, !subsystems.isEmpty else { return false }
        return graph.colored.count == subsystems.count
    }

    func setSubsystemColors(_ enabled: Bool) {
        change { $0.colored = enabled ? Set(map?.subsystems.map(\.id) ?? []) : [] }
    }

    func toggleCollapsed(_ id: String) {
        change { if $0.collapsed.remove(id) == nil { $0.collapsed.insert(id) } }
    }

    func select(_ id: String) {
        change { $0.selected = id }
    }

    func focusNode(_ id: String, in subsystem: String? = nil) {
        guard let layout, let map else { return }
        let region = subsystem ?? map.nodes[id]?.subsystemID
        if let region, graph.collapsed.contains(region) {
            change { $0.collapsed.remove(region) }
        }
        let candidates = (self.layout ?? layout).occurrences(of: id)
        guard let occurrence = candidates.first(where: { $0.subsystemID == region }) ?? candidates.first else { return }
        select(occurrence.id)
        navigate(.occurrence(occurrence.id))
    }

    func focusCrusher() {
        guard let crusherNode else { return }
        focusNode(crusherNode.id, in: crusherNode.subsystemID)
    }

    func focusAux() {
        guard let auxNode else { return }
        focusNode(auxNode.id, in: auxNode.subsystemID)
    }

    func focusSubsystem(_ id: String) {
        if graph.collapsed.contains(id) { change { $0.collapsed.remove(id) } }
        navigate(.subsystem(id))
    }

    func highlight(_ id: String, upstream: Bool) {
        guard let map else { return }
        let ids = map.reachable(from: id, direction: upstream ? .upstream : .downstream)
        change { $0.highlighted = ids.union([id]) }
    }

    func clearHighlight() {
        change { $0.highlighted = [] }
    }

    func navigate(_ destination: Navigation.Destination) {
        navigation = Navigation(target: destination)
    }

    func title(for occurrence: GraphOccurrence) -> String {
        if let node = map?.nodes[occurrence.nodeID] { return node.title }
        return catalog?.controls.first { $0.id == occurrence.nodeID }?.name ?? occurrence.nodeID
    }

    func observations(for nodeID: String) -> [ObservationState] {
        service?.observations.filter { $0.mapID == nodeID } ?? []
    }

    var canvasValues: [String: String] {
        let byNode = Dictionary(grouping: service?.observations ?? [], by: \.mapID)
        let boundNodes = Set(catalog?.observations.map(\.mapID) ?? [])
        var values: [String: String] = [:]
        for id in boundNodes {
            let sampled = byNode[id, default: []].compactMap { state -> String? in
                guard let sample = state.latest else { return nil }
                let value = raw ? (sample.raw?.hexBytes ?? "Unknown") :
                    sample.values.map(\.display).joined(separator: " / ")
                return state.stale ? "\(value) · stale" : value
            }
            values[id] = sampled.isEmpty ? "Awaiting observation" : sampled.joined(separator: " · ")
        }
        if let draft = graph.intensity {
            values["crusher.intensity"] = "Staged · \(draft.expected)% → \(draft.requested)%"
        } else if let baseline = intensityBaseline {
            values["crusher.intensity"] = "Measured · \(baseline)%"
        }
        return values
    }

    func register() {
        guard team != nil else { return }
        do {
            try agent.register()
            updateStatus()
        } catch {
            updateStatus()
            message = error.localizedDescription
        }
    }

    func unregister() async {
        do {
            if client != nil { let _: Bool = try await send(WireRequest("disconnect")) }
            try await agent.unregister()
            client = nil
            service = nil
            updateStatus()
        } catch { message = error.localizedDescription }
    }

    func updateStatus() {
        guard team != nil else { status = "Apple signing identity required for the BLE helper"; return }
        switch agent.status {
        case .enabled: status = service?.status ?? "Helper registered"
        case .requiresApproval: status = "Allow the helper in System Settings → Login Items & Extensions"
        case .notRegistered: status = "Helper not registered"
        case .notFound: status = "Helper unavailable in this app bundle"
        @unknown default: status = "Helper status unavailable"
        }
    }

    func observeWindow() async {
        let id = UUID()
        windowID = id
        defer {
            if windowID == id {
                self.client = nil
                windowID = nil
            }
        }
        while !Task.isCancelled {
            updateStatus()
            if isRegistered {
                do {
                    if client == nil, let team {
                        client = try WorkbenchClient(service: WorkbenchWire.userService, team: team)
                        if let map {
                            let payload = try WorkbenchWire.encoder().encode(map)
                            let _: Bool = try await send(WireRequest("publishGraph", payload: payload))
                        }
                        let _: Bool = try await send(WireRequest("visibility", enabled: true))
                    }
                    let next: ServiceState = try await send(WireRequest("status"))
                    receive(next)
                } catch {
                    client = nil
                    service = nil
                    status = "Helper unavailable · \(error.localizedDescription)"
                }
            } else {
                client = nil
                service = nil
            }
            do { try await Task.sleep(for: .milliseconds(300)) } catch { break }
        }
    }

    func receive(_ next: ServiceState) {
        if service?.sessionID != next.sessionID {
            clearIntensityHistory()
            intensityResult = nil
        }
        let now = Date()
        var changed: [String: Date] = [:]
        for observation in next.observations where !observation.stale {
            guard let time = observation.changedAt, now.timeIntervalSince(time) < 1 else { continue }
            changed[observation.mapID] = max(time, changed[observation.mapID] ?? time)
        }
        changedNodes = changed
        service = next
        status = next.status
    }

    func send<T: Decodable & Sendable>(_ request: WireRequest) async throws -> T {
        guard let client else { throw WorkbenchFault("The signed helper has not attached.") }
        return try await client.request(request)
    }

    func report(_ operation: @escaping () async throws -> Void) {
        Task {
            do { try await operation() }
            catch { message = error.localizedDescription }
        }
    }

    func focusIntensity() {
        target = .master
        focusNode("crusher.intensity", in: map?.nodes["race:2CD0..2CD9"]?.subsystemID)
    }

    var intensityBaseline: Int? {
        guard target == .master, let service, service.sessionID != nil,
              catalog?.controls.contains(where: { $0.writeOperation == "stockIntensity" }) == true else { return nil }
        func reading(_ id: String) -> Data? {
            service.observations.first { $0.id == id && !$0.stale }?.latest?.raw
        }
        guard let level = reading("crusher.get.level")?.first, level <= 100,
              reading("crusher.ram.gate")?.first == 1,
              reading("crusher.ram.level")?.prefix(2) == Data([level, level]) else { return nil }
        return Int(level)
    }

    func stageIntensity(_ value: Int) {
        guard !applying, let sessionID = service?.sessionID, let expected = intensityBaseline,
              (0...100).contains(value), graph.intensity?.expected == nil || graph.intensity?.expected == expected
              else { return }
        intensityResult = nil
        change {
            $0.intensity = value == expected ? nil : StagedOperation(controlID: "crusher.intensity",
                target: .master, expected: expected, requested: value, sessionID: sessionID)
        }
    }

    func discardIntensity() { change { $0.intensity = nil } }

    private func clearIntensityHistory() {
        graph.intensity = nil
        for i in undoStack.indices { undoStack[i].intensity = nil }
        for i in redoStack.indices { redoStack[i].intensity = nil }
    }

    func applyIntensity() {
        guard !applying, let op = graph.intensity, op.sessionID == service?.sessionID,
              op.expected == intensityBaseline else { return }
        applying = true
        intensityResult = nil
        report {
            defer {
                self.applying = false
                self.clearIntensityHistory()
            }
            let data = try WorkbenchWire.encoder().encode([op])
            let result: ApplyResult = try await self.send(WireRequest("apply", payload: data))
            self.intensityResult = result.steps.first
        }
    }

    func setGuard(_ enabled: Bool, ratio: Int? = nil) {
        report { let _: Bool = try await self.send(WireRequest("guard", enabled: enabled, ratio: ratio.flatMap(UInt8.init(exactly:)))) }
    }

    func connect(_ enabled: Bool) {
        report { let _: Bool = try await self.send(WireRequest(enabled ? "connect" : "disconnect")) }
    }

    func setBLEOnly(_ enabled: Bool) {
        report { let _: Bool = try await self.send(WireRequest("bleOnly", enabled: enabled)) }
    }

    func setLineInBoost(_ enabled: Bool) {
        guard !changingGain else { return }
        changingGain = true
        report {
            defer { self.changingGain = false }
            let _: Bool = try await self.send(WireRequest("lineInBoost", enabled: enabled))
        }
    }

    func setRecording(_ ids: [String]) {
        report { let _: Bool = try await self.send(WireRequest("record", ids: ids)) }
    }

    func refreshHistory() async {
        guard client != nil else { return }
        do { samples = try await send(WireRequest("history")) }
        catch { message = error.localizedDescription }
    }
}

extension Data {
    var hexBytes: String { map { String(format: "%02X", $0) }.joined(separator: " ") }
}
