import CoreAudio
import XCTest
@testable import DeviceService

private final class OutputFixture: OutputControls {
    var outputs = [MacOutput(id: 1, uid: "bt", mode: .bluetooth),
                   MacOutput(id: 2, uid: "game", mode: .dongle),
                   MacOutput(id: 3, uid: "chat", mode: .dongle)]
    var mutes: Set<String> = ["chat"]
    var writes: [String] = []
    var missing: Set<String> = []
    func devices() -> [MacOutput] { outputs.filter { !missing.contains($0.uid) } }
    func muted(_ output: MacOutput) -> Bool { mutes.contains(output.uid) }
    func setMuted(_ muted: Bool, on output: MacOutput) {
        writes.append(output.uid)
        if muted { mutes.insert(output.uid) } else { mutes.remove(output.uid) }
    }
}

final class MacOutputGuardTests: XCTestCase {
    func testOwnershipAndSwitching() throws {
        let key = UUID().uuidString
        let defaults = try XCTUnwrap(UserDefaults(suiteName: key))
        defer { defaults.removePersistentDomain(forName: key) }
        let fixture = OutputFixture()
        let guardPolicy = MacOutputGuard(controls: fixture, defaults: defaults)
        _ = guardPolicy.enforce(.aux)
        _ = guardPolicy.enforce(.aux)
        XCTAssertEqual(fixture.writes, ["bt", "game"])
        fixture.mutes.remove("bt")
        _ = guardPolicy.enforce(.aux)
        XCTAssertTrue(fixture.mutes.contains("bt"))
        _ = guardPolicy.enforce(.dongle)
        XCTAssertEqual(fixture.mutes, ["bt", "chat"])
        let afterRestart = MacOutputGuard(controls: fixture, defaults: defaults)
        _ = afterRestart.enforce(.factory)
        XCTAssertEqual(fixture.mutes, ["chat"])
        XCTAssertFalse(fixture.writes.contains("chat"))
    }

    func testMissingOutputStaysPendingUntilItReturns() throws {
        let key = UUID().uuidString
        let defaults = try XCTUnwrap(UserDefaults(suiteName: key))
        defer { defaults.removePersistentDomain(forName: key) }
        let fixture = OutputFixture()
        let policy = MacOutputGuard(controls: fixture, defaults: defaults)
        _ = policy.enforce(.aux)
        XCTAssertFalse(policy.releasePending)
        fixture.missing = ["bt"]
        _ = policy.enforce(.factory)
        XCTAssertTrue(policy.releasePending)
        let afterRestart = MacOutputGuard(controls: fixture, defaults: defaults)
        XCTAssertTrue(afterRestart.releasePending)
        fixture.missing = []
        _ = afterRestart.enforce(.factory)
        XCTAssertFalse(fixture.mutes.contains("bt"))
        XCTAssertFalse(afterRestart.releasePending)
    }

    func testOnlyKnownOutputsAndBoundedCorrections() throws {
        XCTAssertNil(MacOutput.mode(name: "TempoTec HD USB AUDIO", transport: kAudioDeviceTransportTypeUSB))
        XCTAssertNil(MacOutput.mode(name: "CRUSHER PLYR 720 XBOX", transport: kAudioDeviceTransportTypeUSB))
        let key = UUID().uuidString
        let defaults = try XCTUnwrap(UserDefaults(suiteName: key))
        defer { defaults.removePersistentDomain(forName: key) }
        let fixture = OutputFixture()
        let policy = MacOutputGuard(controls: fixture, defaults: defaults)
        for _ in 0..<6 {
            fixture.mutes.remove("bt")
            _ = policy.enforce(.dongle)
        }
        XCTAssertEqual(fixture.writes, ["bt", "bt", "bt"])
    }
}
