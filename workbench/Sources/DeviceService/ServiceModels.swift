import DeviceProtocol
import Foundation

public struct ObservationSample: Codable, Identifiable, Sendable {
    public let id: UUID
    public let bindingID: String
    public let mapID: String
    public let target: ChipTarget
    public let timestamp: Date
    public let raw: Data?
    public let values: [DecodedValue]
    public let error: String?
}

public struct ObservationState: Codable, Identifiable, Sendable {
    public let id: String
    public let mapID: String
    public let target: ChipTarget
    public let latest: ObservationSample?
    public let stale: Bool
    public let sampleRateHz: Double
    public let successCount: Int
    public let failureCount: Int
    public let lastError: String?
    public let changedAt: Date?
}

public struct RegisterPrediction: Codable, Identifiable, Sendable {
    public let id: String
    public let mapID: String
    public let target: ChipTarget
    public let register: UInt8
    public let value: UInt8?
    public let timestamp: Date
    public let stale: Bool
    public let basis: String
}

public struct DeviceSnapshot: Codable, Sendable {
    public let schemaVersion: Int
    public let id: UUID
    public let startedAt: Date
    public let completedAt: Date
    public let device: DeviceIdentity?
    public let samples: [ObservationSample]
    public let error: String?
}

public struct SnapshotChange: Codable, Sendable {
    public let bindingID: String
    public let mapID: String
    public let target: ChipTarget
    public let before: ObservationSample?
    public let after: ObservationSample?
    public let changedByteOffsets: [Int]
    public let comparable: Bool
}

public enum SnapshotComparison {
    public static func compare(_ before: DeviceSnapshot, _ after: DeviceSnapshot) -> [SnapshotChange] {
        let beforeByID = Dictionary(grouping: before.samples, by: \.bindingID)
        let afterByID = Dictionary(grouping: after.samples, by: \.bindingID)
        let sameDevice = before.device != nil && before.device == after.device
        return Set(beforeByID.keys).union(afterByID.keys).sorted().compactMap { id in
            let old = beforeByID[id]?.first
            let new = afterByID[id]?.first
            guard let sample = new ?? old else { return nil }
            let sameBinding = old?.target == new?.target && old?.mapID == new?.mapID
            let comparable = sameDevice && sameBinding && old?.raw != nil && new?.raw != nil &&
                old?.error == nil && new?.error == nil
            let offsets = comparable ? differences(old?.raw, new?.raw) : []
            guard !comparable || !offsets.isEmpty else { return nil }
            return SnapshotChange(bindingID: id, mapID: sample.mapID, target: sample.target,
                                  before: old, after: new, changedByteOffsets: offsets, comparable: comparable)
        }
    }

    private static func differences(_ lhs: Data?, _ rhs: Data?) -> [Int] {
        let lhs = Array(lhs ?? Data())
        let rhs = Array(rhs ?? Data())
        return (0..<max(lhs.count, rhs.count)).filter { offset in
            offset >= lhs.count || offset >= rhs.count || lhs[offset] != rhs[offset]
        }
    }
}

public struct ServiceState: Codable, Sendable {
    public let routeHz: Double?
    public var pathSummary: String {
        guard connected, let path = observations.first(where: { $0.id == "aux.path" }),
              !path.stale, let bytes = path.latest?.raw, bytes.count == 4 else { return "AUX path unavailable" }
        return String(format: "AUX path %d · %.1f checks/s", Int(bytes[1]), routeHz ?? 0)
    }
    public static let bleOnlyHelp = "Control the headset over Low Energy and close its classic Bluetooth link. " +
        "This Mac cannot play sound over Bluetooth while this is on. Classic opens briefly for each new connection."
    // Phones keep their own link to the headset, so this combination stays allowed.
    public static let bleOnlyNoMacSound = "BLE Only is on, so this Mac has no Bluetooth sound output. " +
        "Play from a phone, turn BLE Only off, or choose AUX."
    public static let lineInGainHelp = "Raises the headset's AUX input gain to +5.00 dB. Off restores the shipped " +
        "-2.00 dB. The headset saves this. AUX sound gets louder at once, and you may hear a short tone."
    public let status: String
    public let connected: Bool
    public let bleOnly: Bool?
    public let identity: DeviceIdentity?
    public let sessionID: UUID?
    public let audioInterface: AudioInterface?
    public let outputStatus: String?
    public let lineInGain: LineInGainState?
    public let lineInStatus: String?
    public let guardEnabled: Bool
    public let guardStatus: String
    public let guardRatio: UInt8?
    public let observations: [ObservationState]
    public let predictions: [RegisterPrediction]
    public let recordingIDs: [String]
    public let recordingArchive: URL?
    public let recordingError: String?
    public let lastApplyResult: ApplyResult?
}

public struct StagedOperation: Equatable, Codable, Identifiable, Sendable {
    public let id: UUID
    public let controlID: String
    public let target: ChipTarget
    public let expected: Int
    public let requested: Int
    public let sessionID: UUID?

    public init(id: UUID = UUID(), controlID: String, target: ChipTarget, expected: Int, requested: Int, sessionID: UUID? = nil) {
        self.sessionID = sessionID
        self.id = id
        self.controlID = controlID
        self.target = target
        self.expected = expected
        self.requested = requested
    }
}

public struct ApplyStep: Codable, Sendable {
    public enum Outcome: String, Codable, Sendable {
        case rejected, skipped, unchanged, verified, writeFailed, verificationFailed
    }

    public let operationID: UUID
    public let controlID: String
    public let target: ChipTarget
    public let outcome: Outcome
    public let backupID: UUID?
    public let observed: Data?
    public let message: String

    init(operationID: UUID, controlID: String, target: ChipTarget, outcome: Outcome,
         backupID: UUID? = nil, observed: Data? = nil, message: String) {
        self.operationID = operationID
        self.controlID = controlID
        self.target = target
        self.outcome = outcome
        self.backupID = backupID
        self.observed = observed
        self.message = message
    }
}

public struct ApplyResult: Codable, Sendable {
    public let id: UUID
    public let timestamp: Date
    public let steps: [ApplyStep]
}

public struct PersistentBackup: Codable, Identifiable, Sendable {
    public let schemaVersion: Int
    public let id: UUID
    public let operationID: UUID
    public let timestamp: Date
    public let device: DeviceIdentity
    public let target: ChipTarget
    public let key: UInt16
    public let length: Int
    public let prior: Data
    public let intended: Data
}

public enum DeviceServiceError: LocalizedError {
    case unavailable(String)
    case invalid(String)
    case conflict(String)

    public var errorDescription: String? {
        switch self {
        case .unavailable(let message), .invalid(let message), .conflict(let message): message
        }
    }
}
