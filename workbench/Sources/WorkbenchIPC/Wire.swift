import Foundation

@objc public protocol WorkbenchEndpoint {
    func request(_ data: Data, reply: @escaping (Data) -> Void)
}

public enum WorkbenchWire {
    public static let bundleID = "local.plyr.workbench"
    public static let menuID = "\(bundleID).menu"
    public static let helperID = "\(bundleID).helper"
    public static let userService = "\(helperID).application"
    public static let inspectionService = "\(helperID).inspection"
    public static let agentPlist = "\(helperID).plist"

    public static func requirement(identifier: String, team: String) -> String? {
        guard !team.isEmpty, team.count == 10, team.utf8.allSatisfy({
            (48...57).contains($0) || (65...90).contains($0)
        }) else { return nil }
        return """
        identifier "\(identifier)" and anchor apple generic and certificate leaf[subject.OU] = "\(team)"
        """
    }

    public static func encoder() -> JSONEncoder {
        let encoder = JSONEncoder()
        encoder.outputFormatting = [.sortedKeys]
        encoder.dateEncodingStrategy = .secondsSince1970
        return encoder
    }

    public static func decoder() -> JSONDecoder {
        let decoder = JSONDecoder()
        decoder.dateDecodingStrategy = .secondsSince1970
        return decoder
    }
}

public struct WireRequest: Codable {
    public var version = 1
    public var command: String
    public var ids: [String]?
    public var enabled: Bool?
    public var ratio: UInt8?
    public var payload: Data?

    public init(_ command: String, ids: [String]? = nil, enabled: Bool? = nil, ratio: UInt8? = nil, payload: Data? = nil) {
        self.command = command
        self.ids = ids
        self.enabled = enabled
        self.ratio = ratio
        self.payload = payload
    }
}

public struct WireReply: Codable {
    public var version = 1
    public let payload: Data?
    public let error: String?

    public init(error: String) {
        self.payload = nil
        self.error = error
    }

    public init<T: Encodable>(_ value: T) throws {
        self.payload = try WorkbenchWire.encoder().encode(value)
        self.error = nil
    }
}

public struct WorkbenchFault: LocalizedError {
    public let errorDescription: String?
    public init(_ message: String) { self.errorDescription = message }
}

public final class WorkbenchClient {
    private let connection: NSXPCConnection

    public convenience init(service: String, team: String) throws {
        guard let requirement = WorkbenchWire.requirement(identifier: WorkbenchWire.helperID, team: team) else {
            throw WorkbenchFault("A trusted workbench signing team is unavailable.")
        }
        let connection = NSXPCConnection(machServiceName: service)
        connection.setCodeSigningRequirement(requirement)
        self.init(connection: connection)
    }

    init(connection: NSXPCConnection) {
        self.connection = connection
        connection.remoteObjectInterface = NSXPCInterface(with: WorkbenchEndpoint.self)
        // XPC silently reattaches to a restarted helper, which has no record of this window or its graph.
        // Fail later requests so the owner creates a new client and registers again.
        connection.interruptionHandler = { [weak connection] in connection?.invalidate() }
        connection.resume()
    }

    deinit { connection.invalidate() }

    public func request<T: Decodable>(_ request: WireRequest, as type: T.Type = T.self) async throws -> T {
        let data = try WorkbenchWire.encoder().encode(request)
        let response: Data = try await withCheckedThrowingContinuation { continuation in
            guard let proxy = connection.remoteObjectProxyWithErrorHandler({ error in
                continuation.resume(throwing: error)
            }) as? WorkbenchEndpoint else {
                continuation.resume(throwing: WorkbenchFault("The helper interface is unavailable."))
                return
            }
            proxy.request(data) { continuation.resume(returning: $0) }
        }
        let envelope = try WorkbenchWire.decoder().decode(WireReply.self, from: response)
        guard envelope.version == 1, let payload = envelope.payload else {
            throw WorkbenchFault(envelope.error ?? "The helper returned an unsupported response.")
        }
        return try WorkbenchWire.decoder().decode(T.self, from: payload)
    }
}

public struct ResearchPreparation: Codable {
    public let controlID: String
    public let eligible: Bool
    public let reason: String

    public init(controlID: String, eligible: Bool, reason: String) {
        self.controlID = controlID
        self.eligible = eligible
        self.reason = reason
    }
}
