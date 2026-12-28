import XCTest
@testable import DeviceProtocol

@MainActor
final class SubscriptionReleaseTests: XCTestCase {
    func testDisconnectWaitsForConfirmationAndRunsOnce() {
        var events: [String] = []
        let release = SubscriptionRelease()
        release.begin(unsubscribe: { events.append("off") }, disconnect: { events.append("disconnect") })
        XCTAssertEqual(events, ["off"])
        release.finish()
        release.finish()
        XCTAssertEqual(events, ["off", "disconnect"])
    }

    func testDisconnectRunsWithoutConfirmation() async {
        let done = expectation(description: "disconnect")
        let release = SubscriptionRelease()
        release.begin(limit: .milliseconds(20), unsubscribe: {}, disconnect: { done.fulfill() })
        await fulfillment(of: [done], timeout: 2)
    }

    func testLostConnectionCancelsPendingDisconnect() async throws {
        var disconnected = false
        let release = SubscriptionRelease()
        release.begin(limit: .milliseconds(20), unsubscribe: {}, disconnect: { disconnected = true })
        release.cancel()
        try await Task.sleep(for: .milliseconds(80))
        release.finish()
        XCTAssertFalse(disconnected)
    }
}
