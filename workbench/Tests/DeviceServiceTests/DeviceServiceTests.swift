import DeviceProtocol
@testable import DeviceService
import Foundation
import XCTest

@MainActor
private final class FixtureTransport: DeviceTransport {
    var fixtureIdentity = DeviceIdentity(identifier: UUID(), model: DeviceIdentity.supportedModel,
                                         firmware: DeviceIdentity.supportedFirmware)
    var identity: DeviceIdentity? { connected ? fixtureIdentity : nil }
    var sessionID: UUID?
    var status: String { connected ? "Fixture connected" : "Fixture stopped" }
    var connected: Bool { sessionID != nil }
    var data: [ReadOperation: Data] = [
        .guardF323: Data([0x30, 0]), .guardAuxPath: Data([5, 1, 30, 1]), .guardJack: Data([0, 1, 1, 0]),
        .guardMixStored: Data([10]), .guardMixRatio: Data([10]), .guardLineInGain: Data([0, 0, 0, 0]),
        .a2dp0: Data([0, 0, 0, 0]),
        .a2dp1: Data([0, 0, 0, 0]),
        .a2dp2: Data([0, 0, 0, 0]),
        .a2dp3: Data([0, 0, 0, 0]),
        .a2dp4: Data([0, 0, 0, 0]),
        .a2dp5: Data([0, 0, 0, 0]),
        .ullDownlink: Data([0, 0, 0, 0]),
        .ullLifecycle: Data([0, 0, 0, 0]),
        .ullPhase: Data([0, 0, 0, 0]),
        .guardULL: Data([0, 0, 0, 0]), .auxArbiterVotes: Data([0, 0, 1, 1]),
        .auxMCUMask: Data([7, 0, 0, 0]),
        .micPresent: Data([1, 1, 0, 0]), .micMute: Data([0]),
        .crusherRAM(.level): Data([1, 4, 0, 0]), .crusherRAM(.boost): Data([1, 0, 0, 0])
    ]
    var readFailures: [ReadOperation: DeviceProtocolError] = [:]
    var writeFailures: Set<PersistentOperation> = []
    var writes: [(PersistentOperation, Data)] = []
    var reads: [ReadOperation] = []
    var onRead: ((ReadOperation) -> Void)?
    var overlappingReads = false
    private var reading = false

    func start() { sessionID = UUID() }
    func stop() { sessionID = nil }

    var bleOnly = false
    func setBLEOnly(_ enabled: Bool) {
        bleOnly = enabled
        fixtureIdentity = DeviceIdentity(identifier: UUID(), model: DeviceIdentity.supportedModel,
                                         firmware: DeviceIdentity.supportedFirmware)
        if connected { sessionID = UUID() }
    }

    func read(_ operation: ReadOperation) async throws -> Data {
        guard connected else { throw DeviceProtocolError.disconnected }
        if reading { overlappingReads = true }
        reading = true
        defer { reading = false }
        reads.append(operation)
        try await Task.sleep(for: .milliseconds(2))
        onRead?(operation)
        if let failure = readFailures[operation] { throw failure }
        if let value = data[operation] { return value }
        if case .crusherRAM = operation { return Data(repeating: 0, count: 4) }
        return Data([0])
    }

    var intensityWrites: [UInt8] = []
    var onIntensity: ((UInt8) throws -> Void)?
    var routeWrites: [Bool] = []

    func writeIntensity(_ value: UInt8) async throws {
        intensityWrites.append(value)
        try onIntensity?(value)
    }

    func writeAuxPath(_ enabled: Bool) async throws {
        routeWrites.append(enabled)
        data[.guardF323] = Data([enabled ? 0x31 : 0x30, 0])
        data[.guardAuxPath] = Data([5, enabled ? 1 : 0, 30, 1])
        data[.auxArbiterVotes]?[2] = enabled ? 1 : 0
        data[.auxLine] = Data([enabled ? 4 : 2, 0, 0, 0])
        data[.auxStream] = Data([enabled ? 3 : 1, 0, 0, 0])
    }

    func writeGuardF323(value: Bool) async throws {
        let bytes = Data([value ? 0x31 : 0x30, 0])
        writes.append((.auxFreeze, bytes))
        if writeFailures.contains(.auxFreeze) { throw DeviceProtocolError.status(1) }
        data[.guardF323] = bytes
    }

    func writeGuardMix(value: UInt8) async throws {
        let bytes = Data([value])
        writes.append((.auxMix, bytes))
        if writeFailures.contains(.auxMix) { throw DeviceProtocolError.status(1) }
        data[.guardMixStored] = bytes
        data[.guardMixRatio] = bytes
        // The headset recalculates the line-in gain from E021 after a mix SET.
        if let table = data[.lineInGainTable(.master)] { data[.lineInApplied] = Data(table.dropFirst(2).prefix(4)) }
    }

    var gainWrites: [ChipTarget] = []
    var gainFailure: ChipTarget?

    func writeLineInGain(_ gain: LineInGain, target: ChipTarget) async throws {
        gainWrites.append(target)
        if gainFailure == target { throw DeviceProtocolError.status(1) }
        data[.lineInGainTable(target)] = gain.table(target)
    }
}

final class DeviceServiceTests: XCTestCase {
    private let bindingMapIDs: Set<String> = [
        "race:2CD0..2CD9", "ram:0420F4B0", "ev:grp1/89", "ram:0420F4A0", "ram:04247C50",
        "ram:04247C36", "ram:Slave:142028C0", "ram:Slave:14235EE4", "ram:Slave:14235EE8",
        "ram:04247684", "ram:0420F43C", "nv:F323", "race:2C83/000B", "nv:F601", "ram:0423F364",
        "ram:0423D524", "ram:0423B074",
        "ram:04247C1D", "ram:0420F4D8", "ram:0420F4C4",
        "ram:04247728", "act:3E"
    ]

    private func temporaryDirectory() -> URL {
        FileManager.default.temporaryDirectory.appendingPathComponent(UUID().uuidString, isDirectory: true)
    }

    private func catalog() throws -> BindingCatalog {
        try BindingCatalog.load(mapIDs: bindingMapIDs)
    }

    @MainActor
    func testPollingSnapshotRecordingDisconnectionAndReconnect() async throws {
        let directory = temporaryDirectory()
        defer { try? FileManager.default.removeItem(at: directory) }
        let transport = FixtureTransport()
        let service = DeviceService(transport: transport, catalog: try catalog(),
                                    backupDirectory: directory.appendingPathComponent("Backups"))
        defer { service.stop() }
        service.setGUIVisible(true)
        XCTAssertFalse(transport.connected)
        try service.setRecording(ids: ["ram:0420F4B0", "ram:Slave:142028C0"])
        service.start()
        let before = await service.captureSnapshot()
        XCTAssertEqual(before.samples.count, 30)
        XCTAssertEqual(before.samples.first { $0.bindingID == "aux.jack" }?.values.first?.display, "On")
        XCTAssertEqual(before.samples.first { $0.bindingID == "aux.votes" }?.values[2].display, "On")
        XCTAssertNil(before.error)
        XCTAssertEqual(service.state().observations.filter { !$0.stale }.count, 30)
        XCTAssertEqual(service.state().predictions.first { $0.register == 0x27 }?.value, 0x30)
        XCTAssertEqual(service.state().predictions.first { $0.register == 0x2C }?.value, 0x80)

        transport.data[.crusherRAM(.level)] = Data([4, 4, 0, 0])
        let after = await service.captureSnapshot(ids: ["ram:0420F4B0"])
        let changes = SnapshotComparison.compare(before, after)
        XCTAssertEqual(changes.first { $0.bindingID == "crusher.ram.level" }?.changedByteOffsets, [0])
        XCTAssertTrue(service.history().contains { $0.target == .slave })
        XCTAssertTrue(service.history().contains { $0.target == .master && $0.values.first?.value == 4 })
        XCTAssertNotNil(service.state().recordingArchive)
        XCTAssertFalse(transport.overlappingReads)
        XCTAssertFalse(service.state().guardEnabled)
        XCTAssertTrue(transport.writes.isEmpty)

        service.setGUIVisible(false)
        XCTAssertTrue(service.state().connected)
        transport.stop()
        let stale = service.state().observations.first { $0.id == "crusher.ram.level" }
        XCTAssertTrue(stale?.stale == true)
        XCTAssertEqual(stale?.latest?.values.first?.value, 4)
        transport.start()
        XCTAssertTrue(service.state().observations.first { $0.id == "crusher.ram.level" }?.stale == true)
        let refreshed = await service.captureSnapshot(ids: ["ram:0420F4B0"])
        XCTAssertNil(refreshed.error)
        XCTAssertTrue(service.state().observations.first { $0.id == "crusher.ram.level" }?.stale == false)
    }

    @MainActor
    func testGuardRunsAfterUIClosesAndRequiresVisibleUIForChanges() async throws {
        let directory = temporaryDirectory()
        defer { try? FileManager.default.removeItem(at: directory) }
        let transport = FixtureTransport()
        let service = DeviceService(transport: transport, catalog: try catalog(), backupDirectory: directory)
        defer { service.stop() }
        service.start()
        XCTAssertThrowsError(try service.setGuardEnabled(true))
        service.setGUIVisible(true)
        try service.setGuardEnabled(true, mixRatio: 20)
        service.setGUIVisible(false)

        for _ in 0..<100 {
            if service.state().lastApplyResult != nil { break }
            try await Task.sleep(for: .milliseconds(10))
        }
        XCTAssertTrue(service.state().guardEnabled)
        XCTAssertEqual(transport.writes.count, 1)
        XCTAssertEqual(transport.writes.first?.0, .auxMix)
        XCTAssertEqual(service.state().lastApplyResult?.steps.first?.outcome, .verified)
        let backup = try XCTUnwrap(service.backups().first)
        XCTAssertEqual(backup.prior, Data([10]))
        XCTAssertEqual(backup.intended, Data([20]))
        XCTAssertThrowsError(try service.setGuardEnabled(false))

        service.setGUIVisible(true)
        let blocked = await service.rollback(backupID: backup.id)
        XCTAssertEqual(blocked.steps.first?.outcome, .rejected)
        XCTAssertTrue(blocked.steps.first?.message.contains("Aux Guard") == true)
        try service.setGuardEnabled(false)
        let restored = await service.rollback(backupID: backup.id)
        XCTAssertEqual(restored.steps.first?.outcome, .verified)
        XCTAssertEqual(transport.data[.guardMixStored], Data([10]))
        XCTAssertEqual(transport.writes.count, 2)
    }

    @MainActor
    func testIntensityApplyVerifiesAndNeverReplays() async throws {
        let transport = FixtureTransport()
        let service = DeviceService(transport: transport, catalog: try catalog(), backupDirectory: temporaryDirectory())
        service.start()
        defer { service.stop() }
        let id = try XCTUnwrap(transport.sessionID)
        func edit(_ n: Int, _ chip: ChipTarget = .master, _ session: UUID? = nil) -> StagedOperation {
            StagedOperation(controlID: "crusher.intensity", target: chip, expected: 20, requested: n, sessionID: session ?? id)
        }
        transport.data[.crusherRAM(.gate)] = Data([1,0,0,0])
        transport.data[.crusherRAM(.level)] = Data([20,20,0,0])
        transport.data[.stockLevel] = Data([20])
        let hidden = await service.apply([edit(100)])
        XCTAssertEqual(hidden.steps.first?.outcome, .rejected)
        service.setGUIVisible(true)
        for invalid in [edit(-1), edit(101), edit(5, .slave), edit(100, .master, UUID())] {
            let result = await service.apply([invalid])
            XCTAssertEqual(result.steps.first?.outcome, .rejected)
        }
        transport.data[.crusherRAM(.gate)] = Data([0,0,0,0])
        let gated = await service.apply([edit(100)])
        XCTAssertEqual(gated.steps.first?.outcome, .rejected)
        transport.data[.crusherRAM(.gate)] = Data([1,0,0,0])
        transport.data[.stockLevel] = Data([19])
        let changed = await service.apply([edit(100)])
        XCTAssertEqual(changed.steps.first?.outcome, .rejected)
        transport.data[.stockLevel] = Data([20])
        let same = await service.apply([edit(20)])
        XCTAssertEqual(same.steps.first?.outcome, .unchanged)
        XCTAssertTrue(transport.intensityWrites.isEmpty)
        transport.onIntensity = { [unowned transport] value in
            transport.data[.stockLevel] = Data([value])
            transport.data[.crusherRAM(.level)] = Data([40,value,0,0])
        }
        var after = 0
        transport.onRead = { [unowned transport] operation in
            if operation == .stockLevel, !transport.intensityWrites.isEmpty {
                after += 1
                if after == 2 { transport.data[.crusherRAM(.level)] = Data([100,100,0,0]) }
            }
        }
        let result = await service.apply([edit(100)])
        XCTAssertEqual(result.steps.first?.outcome, .verified)
        XCTAssertEqual(result.steps.first?.observed, Data([100,100,100]))
        XCTAssertEqual(transport.intensityWrites, [100])
        XCTAssertTrue(service.backups().isEmpty)
        XCTAssertFalse(transport.overlappingReads)
    }

    @MainActor
    func testIntensityWrongTargetAndDisconnectAfterWrite() async throws {
        let transport = FixtureTransport()
        let service = DeviceService(transport: transport, catalog: try catalog(), backupDirectory: temporaryDirectory())
        service.start()
        defer { service.stop() }
        service.setGUIVisible(true)
        let edit = StagedOperation(controlID: "crusher.intensity", target: .master, expected: 1, requested: 20,
                                   sessionID: transport.sessionID)
        transport.data[.crusherRAM(.gate)] = Data([1,0,0,0])
        transport.data[.stockLevel] = Data([1])
        transport.data[.crusherRAM(.level)] = Data([1,1,0,0])
        transport.onIntensity = { [unowned transport] _ in
            transport.data[.stockLevel] = Data([20])
            transport.data[.crusherRAM(.level)] = Data([20,30,0,0])
        }
        let diverged = await service.apply([edit])
        XCTAssertEqual(diverged.steps.first?.outcome, .verificationFailed)
        transport.data[.stockLevel] = Data([1])
        transport.data[.crusherRAM(.level)] = Data([1,1,0,0])
        transport.onIntensity = { [unowned transport] _ in transport.start() }
        let dropped = await service.apply([edit])
        XCTAssertEqual(dropped.steps.first?.outcome, .verificationFailed)
        let replay = await service.apply([edit])
        XCTAssertEqual(replay.steps.first?.outcome, .rejected)
        XCTAssertEqual(transport.intensityWrites, [20,20])
    }

    @MainActor
    func testRouteCorrectionAndFactoryReleaseAfterWindowCloses() async throws {
        let transport = FixtureTransport()
        let directory = temporaryDirectory()
        defer { try? FileManager.default.removeItem(at: directory) }
        let service = DeviceService(transport: transport, catalog: try catalog(), backupDirectory: directory)
        service.start()
        defer { service.stop() }
        let id = try XCTUnwrap(transport.sessionID)
        transport.data[.auxSetter] = Data([0x4D,0x55,0x24,0x08])
        transport.data[.auxLine] = Data([4,0,0,0])
        transport.data[.auxStream] = Data([3,5,0,0])
        XCTAssertThrowsError(try service.selectInterface(.bluetooth, sessionID: id))
        service.setGUIVisible(true)
        XCTAssertThrowsError(try service.selectInterface(.aux, sessionID: UUID()))
        try service.selectInterface(.bluetooth, sessionID: id)
        XCTAssertThrowsError(try service.setGuardEnabled(true))
        service.setGUIVisible(false)
        for _ in 0..<100 {
            if service.state().guardStatus.contains("Bluetooth playback") { break }
            try await Task.sleep(for: .milliseconds(50))
        }
        XCTAssertEqual(transport.routeWrites, [false])
        XCTAssertEqual(transport.data[.guardMixStored], Data([0]))
        XCTAssertEqual(service.backups().count, 2)
        XCTAssertEqual(service.state().audioInterface, .bluetooth)
        service.setGUIVisible(true)
        try service.selectInterface(.factory, sessionID: id)
        service.setGUIVisible(false)
        for _ in 0..<100 {
            if !service.state().guardEnabled { break }
            try await Task.sleep(for: .milliseconds(50))
        }
        XCTAssertFalse(service.state().guardEnabled)
        XCTAssertEqual(transport.routeWrites, [false,true])
        XCTAssertEqual(transport.data[.guardMixStored], Data([10]))
        XCTAssertEqual(transport.data[.guardF323], Data([0x31,0]))
        XCTAssertEqual(service.backups().count, 4)
        XCTAssertFalse(transport.overlappingReads)
    }

    @MainActor
    func testIdleLineAndPriorityChecks() async throws {
        let idle = RouteReading(aux: AuxGuardReading(ratio: 0, gain: -10000, ull: 0, jack: 0, path: 0,
                                                      savedPath: Data([0x30,0])),
                                gate: 1, votes: [0,0,0,1], line: 1, stream: 1, storedMix: 0)
        XCTAssertTrue(idle.matches(false))
        guard case .settled = idle.decide(.bluetooth, restoreMix: nil) else {
            return XCTFail("Idle line 1 should not cause another OFF write")
        }
        let transport = FixtureTransport()
        transport.data[.auxSetter] = Data([0x4D,0x55,0x24,0x08])
        transport.data[.auxLine] = Data([4,0,0,0])
        transport.data[.auxStream] = Data([3,5,0,0])
        transport.data[.guardMixStored] = Data([20])
        transport.data[.guardMixRatio] = Data([20])
        let service = DeviceService(transport: transport, catalog: try catalog(), backupDirectory: temporaryDirectory())
        service.start()
        defer { service.stop() }
        service.setGUIVisible(true)
        try service.selectInterface(.aux, sessionID: XCTUnwrap(transport.sessionID))
        service.setGUIVisible(false)
        for _ in 0..<100 {
            if transport.reads.filter({ $0 == .guardAuxPath }).count >= 8 { break }
            try await Task.sleep(for: .milliseconds(10))
        }
        XCTAssertGreaterThan(service.state().routeHz ?? 0, 0)
        XCTAssertTrue(transport.routeWrites.isEmpty)
        XCTAssertTrue(transport.writes.isEmpty)
        XCTAssertEqual(transport.reads.filter { $0 == .guardMixStored }.count, 1)
    }

    @MainActor
    func testBLEOnlySwitchKeepsTheAudioChoiceForOneNewSession() async throws {
        let transport = FixtureTransport()
        transport.data[.auxSetter] = Data([0x4D,0x55,0x24,0x08])
        transport.data[.auxLine] = Data([4,0,0,0])
        transport.data[.auxStream] = Data([3,5,0,0])
        transport.data[.guardMixStored] = Data([20])
        transport.data[.guardMixRatio] = Data([20])
        let directory = temporaryDirectory()
        defer { try? FileManager.default.removeItem(at: directory) }
        let service = DeviceService(transport: transport, catalog: try catalog(), backupDirectory: directory)
        service.start()
        defer { service.stop() }
        XCTAssertThrowsError(try service.setBLEOnly(true))
        XCTAssertFalse(transport.bleOnly)
        service.setGUIVisible(true)
        try service.selectInterface(.aux, sessionID: XCTUnwrap(transport.sessionID))
        func waitFor(_ text: String) async throws {
            for _ in 0..<100 where !service.state().guardStatus.contains(text) {
                try await Task.sleep(for: .milliseconds(50))
            }
            XCTAssertTrue(service.state().guardStatus.contains(text), service.state().guardStatus)
        }
        try await waitFor("Line-in running")
        let first = transport.identity
        try service.setBLEOnly(true)
        XCTAssertNotEqual(transport.identity, first)
        XCTAssertEqual(service.state().bleOnly, true)
        let polls = transport.reads.filter { $0 == .auxSetter }.count
        for _ in 0..<100 where transport.reads.filter({ $0 == .auxSetter }).count == polls {
            try await Task.sleep(for: .milliseconds(50))
        }
        try await waitFor("Line-in running")
        XCTAssertEqual(service.state().audioInterface, .aux)
        // Another headset, without a switch, still needs the user's approval.
        transport.setBLEOnly(true)
        try await waitFor("Different headset")
        XCTAssertTrue(transport.writes.isEmpty)
        XCTAssertTrue(transport.routeWrites.isEmpty)
    }

    @MainActor
    func testLineInGainAppliesWithoutAVolumeStepAndStopsOnFailure() async throws {
        let transport = FixtureTransport()
        for target in ChipTarget.allCases { transport.data[.lineInGainTable(target)] = LineInGain.shipped.table(target) }
        transport.data[.lineInApplied] = LineInGain.shipped.appliedWord
        transport.data[.auxSetter] = Data([0x4D, 0x55, 0x24, 0x08])
        transport.data[.auxLine] = Data([4, 0, 0, 0])
        transport.data[.auxStream] = Data([3, 5, 0, 0])
        transport.data[.guardMixStored] = Data([20])
        transport.data[.guardMixRatio] = Data([20])
        let directory = temporaryDirectory()
        defer { try? FileManager.default.removeItem(at: directory) }
        let service = DeviceService(transport: transport, catalog: try catalog(), backupDirectory: directory)
        service.start()
        defer { service.stop() }
        for _ in 0..<100 where service.state().lineInGain == nil { try await Task.sleep(for: .milliseconds(20)) }
        XCTAssertEqual(service.state().lineInGain, .shipped)
        do { try await service.setLineInBoost(true); XCTFail("Needs an open window") } catch {}
        service.setGUIVisible(true)
        try await service.setLineInBoost(true)
        XCTAssertEqual(service.state().lineInGain, .boosted)
        XCTAssertEqual(service.state().lineInStatus, "AUX gain +5 dB is active.")
        XCTAssertEqual(transport.gainWrites, [.master, .slave])
        XCTAssertEqual(transport.writes.map(\.1), [Data([20])])
        XCTAssertEqual(service.backups().filter { $0.key == 0xE021 }.count, 2)
        // A mix changed during the route check must be kept, not overwritten with the earlier value.
        transport.onRead = { operation in
            guard operation == .auxArbiterVotes else { return }
            transport.data[.guardMixStored] = Data([15])
            transport.data[.guardMixRatio] = Data([15])
        }
        try await service.setLineInBoost(false)
        transport.onRead = nil
        XCTAssertEqual(transport.writes.last?.1, Data([15]))
        try await service.setLineInBoost(true)
        XCTAssertEqual(transport.writes.count, 3)
        // Without line-in sound there is nothing to recalculate, so no mix is sent.
        transport.data[.auxStream] = Data([1, 5, 0, 0])
        transport.gainFailure = .slave
        do { try await service.setLineInBoost(false); XCTFail("Slave write failed") } catch {}
        XCTAssertEqual(service.state().lineInGain, .custom)
        XCTAssertEqual(transport.writes.count, 3)
    }

    func testInterfacePriorityAndDrift() throws {
        func reading(ull: UInt8 = 0, busy: UInt8 = 0, path: UInt8 = 0, ratio: UInt8 = 10) -> RouteReading {
            RouteReading(aux: AuxGuardReading(ratio: ratio, gain: 0, ull: ull, jack: 0, path: path,
                                               savedPath: Data([0x30,0])), gate: 1, votes: [busy,ull,path,1],
                         line: path == 1 ? 4 : 2, stream: path == 1 ? 3 : 1, storedMix: ratio)
        }
        for mode in AudioInterface.allCases {
            guard case .wait = reading(busy: 1).decide(mode, restoreMix: nil) else { return XCTFail("Call priority") }
        }
        guard case .change(let on) = reading().decide(.aux, restoreMix: nil),
              case .change(let off) = reading(path: 1).decide(.dongle, restoreMix: nil),
              case .wait = reading(ull: 1).decide(.aux, restoreMix: nil),
              case .wait = reading(ull: 1, ratio: 0).decide(.bluetooth, restoreMix: nil),
              case .wait = reading().decide(.dongle, restoreMix: nil),
              case .change(let usb) = reading(path: 1).decide(.usb, restoreMix: nil),
              case .wait = reading(ull: 1).decide(.usb, restoreMix: nil),
              case .settled = reading().decide(.usb, restoreMix: nil),
              case .settled = reading(ull: 1).decide(.dongle, restoreMix: nil) else {
            return XCTFail("Unexpected source decision")
        }
        XCTAssertEqual(on.setPath, true)
        XCTAssertEqual(off.setPath, false)
        XCTAssertEqual(usb.setPath, false)
    }

    @MainActor
    func testBackendRejectsUnknownSetter() async throws {
        let transport = FixtureTransport()
        let service = DeviceService(transport: transport, catalog: try catalog(), backupDirectory: temporaryDirectory())
        defer { service.stop() }
        service.start()
        let result = await service.apply([
            StagedOperation(controlID: "crusher.intensity", target: .master, expected: 5, requested: 20),
            StagedOperation(controlID: "nv:E021", target: .slave, expected: 5, requested: 800)
        ])
        XCTAssertEqual(result.steps.map(\.outcome), [.rejected, .rejected])
        XCTAssertTrue(transport.writes.isEmpty)
    }

    @MainActor
    func testReadDeduplicationAndFailuresKeepPreviousSuccessfulSamples() async throws {
        let transport = FixtureTransport()
        let encoded = try JSONEncoder().encode(catalog())
        var catalogData = try XCTUnwrap(try JSONSerialization.jsonObject(with: encoded) as? [String: Any])
        var bindings = try XCTUnwrap(catalogData["observations"] as? [[String: Any]])
        var alias = try XCTUnwrap(bindings.first { $0["id"] as? String == "crusher.ram.level" })
        alias["id"] = "crusher.ram.level.fixture-alias"
        bindings.append(alias)
        catalogData["observations"] = bindings
        let catalog = try BindingCatalog.load(JSONSerialization.data(withJSONObject: catalogData), mapIDs: bindingMapIDs)
        let service = DeviceService(transport: transport, catalog: catalog, backupDirectory: temporaryDirectory())
        defer { service.stop() }
        service.start()

        let first = await service.captureSnapshot(ids: ["ram:0420F4B0"])
        XCTAssertEqual(transport.reads.filter { $0 == .crusherRAM(.level) }.count, 1)
        XCTAssertEqual(first.samples.count, 2)
        XCTAssertEqual(first.samples.first?.timestamp, first.samples.last?.timestamp)
        transport.readFailures[.crusherRAM(.level)] = .malformedReply("fixture")
        let failed = await service.captureSnapshot(ids: ["ram:0420F4B0"])
        XCTAssertTrue(failed.samples.allSatisfy { $0.error != nil && $0.raw == nil })
        let stale = service.state().observations.filter { $0.mapID == "ram:0420F4B0" }
        XCTAssertEqual(stale.count, 2)
        XCTAssertTrue(stale.allSatisfy { $0.stale && $0.failureCount == 1 && $0.latest?.values.first?.value == 1 })
    }

    @MainActor
    func testReconnectDuringPreflightRefusesToSend() async throws {
        let transport = FixtureTransport()
        transport.start()
        let session = try XCTUnwrap(ConnectedSession(transport))
        let engine = MutationEngine(transport: transport, backups: BackupStore(directory: temporaryDirectory()))
        transport.onRead = { [weak transport] operation in
            if operation == .guardF323 { transport?.start() }
        }
        let freeze = PersistentMutation(id: UUID(), operation: .auxFreeze,
                                        expectedStored: Data([0x30, 0]), requested: Data([0x31, 0]))
        let result = await engine.run([freeze], session: session, allowed: { true })
        XCTAssertEqual(result.steps.first?.outcome, .rejected)
        XCTAssertTrue(transport.writes.isEmpty)
        XCTAssertTrue(engine.backups.list().isEmpty)
    }

    @MainActor
    func testMutationPartialFailureAndExactPrewriteBackup() async throws {
        let directory = temporaryDirectory()
        defer { try? FileManager.default.removeItem(at: directory) }
        let transport = FixtureTransport()
        transport.start()
        let session = try XCTUnwrap(ConnectedSession(transport))
        let engine = MutationEngine(transport: transport, backups: BackupStore(directory: directory))
        let freeze = PersistentMutation(id: UUID(), operation: .auxFreeze,
                                        expectedStored: Data([0x30, 0]), requested: Data([0x31, 0]))
        let mix = PersistentMutation(id: UUID(), operation: .auxMix,
                                     expectedStored: Data([10]), requested: Data([20]), expectedMixRatio: 10)
        transport.writeFailures.insert(.auxMix)
        let result = await engine.run([freeze, mix, freeze], session: session, allowed: { true })
        XCTAssertEqual(result.steps.map(\.outcome), [.verified, .writeFailed, .skipped])
        XCTAssertEqual(result.steps[1].observed, Data([10]))
        XCTAssertEqual(transport.writes.map(\.0), [.auxFreeze, .auxMix])
        let savedID = try XCTUnwrap(result.steps[0].backupID)
        let backup = try engine.backups.load(savedID)
        XCTAssertEqual(backup.device, session.device)
        XCTAssertEqual(backup.key, 0xF323)
        XCTAssertEqual(backup.target, .master)
        XCTAssertEqual(backup.length, 2)
        XCTAssertEqual(backup.prior, Data([0x30, 0]))
        XCTAssertEqual(backup.intended, Data([0x31, 0]))
    }

    @MainActor
    func testMissingKeyInvalidLengthAndExternalChangeNeverWrite() async throws {
        let directory = temporaryDirectory()
        defer { try? FileManager.default.removeItem(at: directory) }
        let transport = FixtureTransport()
        transport.start()
        let session = try XCTUnwrap(ConnectedSession(transport))
        let engine = MutationEngine(transport: transport, backups: BackupStore(directory: directory))
        let freeze = PersistentMutation(id: UUID(), operation: .auxFreeze,
                                        expectedStored: Data([0x31, 0]), requested: Data([0x30, 0]))
        let external = await engine.run([freeze], session: session, allowed: { true })
        XCTAssertEqual(external.steps.first?.outcome, .rejected)
        transport.data[.guardF323] = Data([0x31, 0, 0])
        let badLength = await engine.run([freeze], session: session, allowed: { true })
        XCTAssertEqual(badLength.steps.first?.outcome, .rejected)
        transport.readFailures[.guardF323] = .status(0xFC)
        let absent = await engine.run([freeze], session: session, allowed: { true })
        XCTAssertEqual(absent.steps.first?.outcome, .rejected)
        XCTAssertTrue(transport.writes.isEmpty)
        XCTAssertTrue(engine.backups.list().isEmpty)
    }

    @MainActor
    func testGuardStopsRetryingAnUnchangedCondition() throws {
        var policy = AuxGuardPolicy()
        let reading = AuxGuardReading(ratio: 8, gain: -193, ull: 0, jack: 1, path: 1, savedPath: Data([0x30, 0]))
        XCTAssertEqual(policy.evaluate(reading, target: 10).operation, .auxMix)
        policy.countAttempt(.auxMix)
        XCTAssertEqual(policy.evaluate(reading, target: 10).operation, .auxMix)
        policy.countAttempt(.auxMix)
        XCTAssertNil(policy.evaluate(reading, target: 10).operation)

        let needsReseat = AuxGuardReading(ratio: 10, gain: 0, ull: 0, jack: 1, path: 0, savedPath: Data([0x30, 0]))
        XCTAssertEqual(policy.evaluate(needsReseat, target: 10).request, Data([0x31, 0]))
        let missing = AuxGuardReading(ratio: 10, gain: 0, ull: 0, jack: 1, path: 1, savedPath: nil)
        XCTAssertNil(policy.evaluate(missing, target: 10).operation)
    }

    @MainActor
    func testE021CapRejectsAnUnsafeEntryOnEitherChipAndThroughRollback() throws {
        let directory = temporaryDirectory()
        defer { try? FileManager.default.removeItem(at: directory) }
        let transport = FixtureTransport()
        transport.start()
        let session = try XCTUnwrap(ConnectedSession(transport))
        let engine = MutationEngine(transport: transport, backups: BackupStore(directory: directory))
        let safe = Data([101, 0] + Array(repeating: [UInt8(0x58), 0x02, 0, 0], count: 101).flatMap { $0 })
        XCTAssertNoThrow(try PersistentWriteSafety.validateE021Maximum(safe))
        var unsafe = safe
        unsafe.replaceSubrange(402..<406, with: [0x20, 0x03, 0, 0])
        XCTAssertThrowsError(try PersistentWriteSafety.validateE021Maximum(unsafe))
        for target in ChipTarget.allCases {
            let backup = PersistentBackup(schemaVersion: 1, id: UUID(), operationID: UUID(), timestamp: Date(),
                                          device: session.device, target: target, key: 0xE021, length: 406,
                                          prior: unsafe, intended: safe)
            try engine.backups.save(backup)
            XCTAssertThrowsError(try engine.rollbackPlan(backup.id, session: session)) { error in
                XCTAssertTrue(error.localizedDescription.contains("+6.00 dB"))
            }
        }
        XCTAssertTrue(transport.writes.isEmpty)
    }
}
