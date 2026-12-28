import XCTest
@testable import WorkbenchIPC

private final class EchoHelper: NSObject, WorkbenchEndpoint, NSXPCListenerDelegate {
    func listener(_ listener: NSXPCListener, shouldAcceptNewConnection connection: NSXPCConnection) -> Bool {
        connection.exportedInterface = NSXPCInterface(with: WorkbenchEndpoint.self)
        connection.exportedObject = self
        connection.resume()
        return true
    }

    func request(_ data: Data, reply: @escaping (Data) -> Void) {
        reply((try? WorkbenchWire.encoder().encode(WireReply(true))) ?? Data())
    }
}

final class WorkbenchClientTests: XCTestCase {
    // A helper restart interrupts the connection. The old client must not reach the new helper unregistered.
    func testInterruptedClientIsNotReused() async throws {
        let helper = EchoHelper()
        let listener = NSXPCListener.anonymous()
        listener.delegate = helper
        listener.resume()
        defer { listener.invalidate() }

        let connection = NSXPCConnection(listenerEndpoint: listener.endpoint)
        let client = WorkbenchClient(connection: connection)
        let first: Bool = try await client.request(WireRequest("status"))
        XCTAssertTrue(first)

        try XCTUnwrap(connection.interruptionHandler)()
        do {
            let _: Bool = try await client.request(WireRequest("status"))
            XCTFail("An interrupted client reached the helper")
        } catch {}

        let replacement = WorkbenchClient(connection: NSXPCConnection(listenerEndpoint: listener.endpoint))
        let second: Bool = try await replacement.request(WireRequest("visibility", enabled: true))
        XCTAssertTrue(second)
    }
}
