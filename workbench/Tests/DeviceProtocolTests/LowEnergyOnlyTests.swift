import CoreBluetooth
import XCTest
@testable import DeviceProtocol

@MainActor
private final class FakeClassicLink: ClassicLink {
    var isUp = false
    var closeWorks = true
    var events: [String] = []
    func open() { events.append("open"); isUp = true }
    func close() { events.append("close"); if closeWorks { isUp = false } }
}

@MainActor
final class LowEnergyOnlyTests: XCTestCase {
    func testClassicOpensForDiscoveryThenCloses() {
        let link = FakeClassicLink()
        let policy = LowEnergyOnly(classic: link)
        policy.prepareDiscovery()
        policy.prepareDiscovery()
        XCTAssertEqual(link.events, ["open"])
        XCTAssertTrue(policy.enforce())
        XCTAssertTrue(policy.enforce())
        XCTAssertEqual(link.events, ["open", "close"])
        policy.restoreClassic()
        XCTAssertTrue(link.isUp)
        XCTAssertFalse(policy.closedClassic)
    }

    func testClosingStopsAfterTheLimit() {
        let link = FakeClassicLink()
        link.isUp = true
        link.closeWorks = false
        let policy = LowEnergyOnly(classic: link)
        for _ in 0..<10 { XCTAssertFalse(policy.enforce()) }
        XCTAssertEqual(link.events.count, LowEnergyOnly.closeLimit)
        policy.prepareDiscovery()
        XCTAssertFalse(policy.enforce())
        XCTAssertEqual(link.events.count, LowEnergyOnly.closeLimit + 1)
    }

    func testDuplicatePairingsCloseOnlyASingleConnectedLink() {
        typealias Pairing = (name: String, up: Bool)
        let one: [Pairing] = [("old", false), ("current", true)]
        XCTAssertEqual(HeadsetClassicLink.only(one) { $0.up }?.name, "current")
        XCTAssertNil(HeadsetClassicLink.only(one), "Opening must not guess")
        let both: [Pairing] = [("first", true), ("second", true)]
        XCTAssertNil(HeadsetClassicLink.only(both) { $0.up })
        XCTAssertEqual(HeadsetClassicLink.only([both[0]])?.name, "first")
    }

    func testPairingErrorsNameTheFix() {
        XCTAssertTrue(BLETransport.explain(CBError(.peerRemovedPairingInformation))?.contains("Forget") == true)
        XCTAssertTrue(BLETransport.explain(CBATTError(.insufficientEncryption))?.contains("Accept") == true)
        XCTAssertNil(BLETransport.explain(nil))
    }
}
