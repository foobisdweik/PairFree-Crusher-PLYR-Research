import Foundation

public enum ChipTarget: String, CaseIterable, Codable, Sendable {
    case master, slave

    public var name: String { rawValue.capitalized }
}

public struct DeviceIdentity: Codable, Equatable, Sendable {
    public static let supportedModel = "S6PXW-T964"
    public static let supportedFirmware = "v1.0.0.35"

    public let identifier: UUID
    public let model: String
    public let firmware: String

    public init(identifier: UUID, model: String, firmware: String) {
        self.identifier = identifier
        self.model = model
        self.firmware = firmware
    }

    public var isSupported: Bool {
        model == Self.supportedModel && firmware == Self.supportedFirmware
    }
}

public enum CrusherRAM: String, CaseIterable, Codable, Sendable {
    case level, gate, boost, preset, dialPosition, dialWiper, dialReference

    public var target: ChipTarget {
        switch self {
        case .level, .gate, .boost, .preset: .master
        case .dialPosition, .dialWiper, .dialReference: .slave
        }
    }

    public var address: UInt32 {
        switch self {
        case .level: 0x0420F4B0
        case .gate: 0x0420F4A0
        case .boost: 0x04247C50
        case .preset: 0x04247C34
        case .dialPosition: 0x142028C0
        case .dialWiper: 0x14235EE4
        case .dialReference: 0x14235EE8
        }
    }

    public var mapID: String {
        switch self {
        case .preset: "ram:04247C36"
        case .dialPosition, .dialWiper, .dialReference: String(format: "ram:Slave:%08X", address)
        case .level, .gate, .boost: String(format: "ram:%08X", address)
        }
    }
}

public enum ReadOperation: Hashable, Codable, Sendable {
    case crusherLevel(ChipTarget)
    case crusherBoost(ChipTarget)
    case crusherPreset(ChipTarget)
    case crusherRAM(CrusherRAM)
    case stockLevel, auxLine, auxStream, auxSetter
    case guardF323
    case guardJack
    case guardAuxPath
    case guardMixRatio
    case guardMixStored
    case guardLineInGain
    case guardULL
    case a2dp0, a2dp1, a2dp2, a2dp3, a2dp4, a2dp5, ullDownlink, ullLifecycle, ullPhase
    case auxArbiterVotes
    case auxMCUMask
    case micPresent, micMute
    case lineInGainTable(ChipTarget)
    case lineInApplied

    public var target: ChipTarget {
        switch self {
        case let .crusherLevel(target), let .crusherBoost(target), let .crusherPreset(target),
             let .lineInGainTable(target): target
        case let .crusherRAM(location): location.target
        case .a2dp0, .a2dp1, .a2dp2, .a2dp3, .a2dp4, .a2dp5, .ullDownlink, .ullLifecycle, .ullPhase: .master
        case .stockLevel, .auxLine, .auxStream, .auxSetter, .guardF323, .guardJack, .guardAuxPath, .guardMixRatio, .guardMixStored, .guardLineInGain, .guardULL, .auxArbiterVotes, .auxMCUMask, .lineInApplied, .micPresent, .micMute: .master
        }
    }
}

public enum DeviceProtocolError: Error, LocalizedError, Equatable, Sendable {
    case disconnected
    case busy
    case timeout
    case unsupportedRoute
    case identityMismatch(String)
    case transport(String)
    case malformedReply(String)
    case status(UInt8)
    case invalidValue(String)

    public var errorDescription: String? {
        switch self {
        case .disconnected: "The verified headset connection is unavailable."
        case .busy: "Another RACE request is in flight."
        case .timeout: "The headset did not reply before the deadline."
        case .unsupportedRoute: "This request has no verified route to the selected target."
        case let .identityMismatch(reason): "Headset identity check failed. \(reason)"
        case let .transport(reason): "Bluetooth transport failed. \(reason)"
        case let .malformedReply(reason): "Malformed RACE reply. \(reason)"
        case let .status(code): String(format: "RACE status 0x%02X.", code)
        case let .invalidValue(reason): reason
        }
    }
}

@MainActor
public protocol DeviceTransport: AnyObject {
    var identity: DeviceIdentity? { get }
    var sessionID: UUID? { get }
    var status: String { get }
    var connected: Bool { get }
    var bleOnly: Bool { get }
    func setBLEOnly(_ enabled: Bool)
    func start()
    func stop()
    func read(_ operation: ReadOperation) async throws -> Data

    // Internal to the trusted helper's transaction and aux_guard implementation.
    // The service owns user authorization, old-state checks, backups, and verification.
    func writeIntensity(_ value: UInt8) async throws
    func writeAuxPath(_ enabled: Bool) async throws
    func writeGuardF323(value: Bool) async throws
    func writeGuardMix(value: UInt8) async throws
    func writeLineInGain(_ gain: LineInGain, target: ChipTarget) async throws
}
