import DeviceProtocol
import Foundation

struct ConnectedSession: Equatable {
    let device: DeviceIdentity
    let id: UUID

    @MainActor
    init?(_ transport: DeviceTransport) {
        guard transport.connected, let device = transport.identity, device.isSupported,
              let id = transport.sessionID else { return nil }
        self.device = device
        self.id = id
    }
}

enum PersistentOperation: String {
    case auxFreeze = "aux-guard-freeze"
    case auxMix = "aux-guard-mix"

    var key: UInt16 {
        switch self {
        case .auxFreeze: 0xF323
        case .auxMix: 0xF601
        }
    }

    var read: ReadOperation {
        switch self {
        case .auxFreeze: .guardF323
        case .auxMix: .guardMixStored
        }
    }

    func validate(_ data: Data) throws {
        switch self {
        case .auxFreeze:
            guard data == Data([0x30, 0]) || data == Data([0x31, 0]) else {
                throw DeviceServiceError.invalid("F323 must be an existing two-byte decimal 0 or 1.")
            }
        case .auxMix:
            guard data.count == 1, let ratio = data.first, ratio <= 20 else {
                throw DeviceServiceError.invalid("F601 must be an existing one-byte ratio between 0 and 20.")
            }
        }
    }

    @MainActor
    func write(_ data: Data, using transport: DeviceTransport) async throws {
        try validate(data)
        switch self {
        case .auxFreeze: try await transport.writeGuardF323(value: data == Data([0x31, 0]))
        case .auxMix:
            guard let ratio = data.first else { throw DeviceServiceError.invalid("Missing mix ratio.") }
            try await transport.writeGuardMix(value: ratio)
        }
    }
}

struct PersistentMutation {
    struct GuardWitness {
        let jack: UInt8
        let path: UInt8?
        let gain: Int16?
    }

    let id: UUID
    let operation: PersistentOperation
    let expectedStored: Data
    let requested: Data
    var expectedMixRatio: UInt8? = nil
    var guardWitness: GuardWitness? = nil
    var restore: Bool = false
    // MMI path changes also save F323. Use its existing backup and rollback policy.
    var setPath: Bool? = nil
    var routeWitness: RouteReading? = nil
}

enum PersistentWriteSafety {
    static func validateE021Maximum(_ data: Data) throws {
        let bytes = [UInt8](data)
        guard bytes.count == 406, bytes[0] == 101, bytes[1] == 0 else {
            throw DeviceServiceError.invalid("E021 must have exactly 101 signed 32-bit entries.")
        }
        for (entry, offset) in stride(from: 2, to: bytes.count, by: 4).enumerated() {
            let value = UInt32(bytes[offset]) | UInt32(bytes[offset + 1]) << 8 |
                UInt32(bytes[offset + 2]) << 16 | UInt32(bytes[offset + 3]) << 24
            guard Int32(bitPattern: value) <= 600 else {
                throw DeviceServiceError.invalid("E021 entry \(entry) exceeds the +6.00 dB maximum.")
            }
        }
    }
}

struct BackupStore {
    let directory: URL

    func save(_ backup: PersistentBackup) throws {
        try FileManager.default.createDirectory(at: directory, withIntermediateDirectories: true,
                                                attributes: [.posixPermissions: 0o700])
        try JSONEncoder().encode(backup).write(to: path(backup.id), options: .atomic)
    }

    func load(_ id: UUID) throws -> PersistentBackup {
        let record = try JSONDecoder().decode(PersistentBackup.self, from: Data(contentsOf: path(id)))
        guard record.schemaVersion == 1, record.id == id,
              record.length == record.prior.count, record.length == record.intended.count else {
            throw DeviceServiceError.invalid("Backup metadata does not match its bytes.")
        }
        return record
    }

    func list() -> [PersistentBackup] {
        let entries = (try? FileManager.default.contentsOfDirectory(at: directory, includingPropertiesForKeys: nil)) ?? []
        return entries.compactMap { url in
            guard url.pathExtension == "json", let id = UUID(uuidString: url.deletingPathExtension().lastPathComponent) else {
                return nil
            }
            return try? load(id)
        }.sorted { $0.timestamp > $1.timestamp }
    }

    private func path(_ id: UUID) -> URL {
        directory.appendingPathComponent(id.uuidString).appendingPathExtension("json")
    }
}

@MainActor
struct MutationEngine {
    let transport: DeviceTransport
    let backups: BackupStore

    func run(_ mutations: [PersistentMutation], session: ConnectedSession,
             allowed: () -> Bool) async -> ApplyResult {
        let resultID = UUID()
        let timestamp = Date()
        var results: [ApplyStep] = []
        for mutation in mutations {
            guard results.last.map({ $0.outcome == .verified || $0.outcome == .unchanged }) ?? true else {
                results.append(step(mutation, .skipped, "Stopped after a previous operation failed."))
                continue
            }
            results.append(await runOne(mutation, session: session, allowed: allowed))
        }
        return ApplyResult(id: resultID, timestamp: timestamp, steps: results)
    }

    func rollbackPlan(_ id: UUID, session: ConnectedSession) throws -> PersistentMutation {
        let backup = try backups.load(id)
        if backup.key == 0xE021 {
            try PersistentWriteSafety.validateE021Maximum(backup.prior)
            throw DeviceServiceError.invalid("E021 write and rollback are disabled in this workbench.")
        }
        let operation: PersistentOperation
        switch backup.key {
        case 0xF323: operation = .auxFreeze
        case 0xF601: operation = .auxMix
        default: throw DeviceServiceError.invalid("No verified write binding exists for this backup's key.")
        }
        guard backup.target == .master, backup.device == session.device else {
            throw DeviceServiceError.conflict("Backup device, target or firmware does not match the connected headset.")
        }
        try operation.validate(backup.prior)
        try operation.validate(backup.intended)
        return PersistentMutation(id: UUID(), operation: operation, expectedStored: backup.intended,
                                  requested: backup.prior, expectedMixRatio: operation == .auxMix ? backup.intended.first : nil,
                                  restore: true)
    }

    private func runOne(_ mutation: PersistentMutation, session: ConnectedSession,
                        allowed: () -> Bool) async -> ApplyStep {
        var backup: PersistentBackup?
        do {
            try requireSession(session, allowed: allowed)
            try mutation.operation.validate(mutation.expectedStored)
            try mutation.operation.validate(mutation.requested)
            if let enabled = mutation.setPath {
                guard mutation.operation == .auxFreeze, mutation.routeWitness != nil,
                      mutation.requested == Data([enabled ? 0x31 : 0x30, 0]) else {
                    throw DeviceServiceError.invalid("Invalid MMI path mutation.")
                }
            }
            if let route = mutation.routeWitness {
                guard try await RouteReading.read(using: transport) == route, route.canChange else {
                    throw DeviceServiceError.conflict("Audio routing changed during preflight.")
                }
            }
            if let witness = mutation.guardWitness {
                try await verifyGuardWitness(witness)
            }
            if let expected = mutation.expectedMixRatio {
                let current = try await transport.read(.guardMixRatio)
                guard current == Data([expected]) else {
                    throw DeviceServiceError.conflict("Effective mix changed since the operation was prepared.")
                }
            }
            let prior = try await transport.read(mutation.operation.read)
            try requireSession(session, allowed: allowed)
            try mutation.operation.validate(prior)
            guard prior == mutation.expectedStored else {
                return step(mutation, .rejected, "Stored bytes changed since the operation was prepared.", observed: prior)
            }
            if mutation.restore && prior == mutation.requested {
                return step(mutation, .unchanged, "The stored bytes already match the backup.", observed: prior)
            }
            let record = PersistentBackup(schemaVersion: 1, id: UUID(), operationID: mutation.id, timestamp: Date(),
                                          device: session.device, target: .master, key: mutation.operation.key,
                                          length: prior.count, prior: prior, intended: mutation.requested)
            try backups.save(record)
            backup = record
        } catch {
            return step(mutation, .rejected, error.localizedDescription)
        }

        var writeError: String?
        do {
            try requireSession(session, allowed: allowed)
            if let enabled = mutation.setPath {
                try await transport.writeAuxPath(enabled)
            } else {
                try await mutation.operation.write(mutation.requested, using: transport)
            }
        } catch {
            writeError = error.localizedDescription
        }

        var readBack: Data?
        do {
            try requireSession(session, allowed: { true })
            if let enabled = mutation.setPath {
                for attempt in 0..<4 {
                    try await Task.sleep(for: .milliseconds(250))
                    try requireSession(session, allowed: { true })
                    let route = try await RouteReading.read(using: transport)
                    readBack = route.aux.savedPath
                    if route.matches(enabled), readBack == mutation.requested { break }
                    if attempt == 3 {
                        throw DeviceServiceError.conflict("AUX path, vote, stream or F323 did not verify.")
                    }
                }
                try requireSession(session, allowed: { true })
            }
            let stored = try await transport.read(mutation.operation.read)
            readBack = stored
            try requireSession(session, allowed: { true })
            guard stored == mutation.requested else {
                throw DeviceServiceError.conflict("Read-back bytes differ from the requested bytes.")
            }
            if mutation.operation == .auxMix, let requested = mutation.requested.first {
                try await verifyMix(requested, session: session)
            }
            if let writeError {
                return step(mutation, .writeFailed, "Write response failed: \(writeError). Read-back matches.",
                            backupID: backup?.id, observed: readBack)
            }
            return step(mutation, .verified, "Stored bytes verified. Audible effect has not been measured.",
                        backupID: backup?.id, observed: readBack)
        } catch {
            let messages = [writeError, error.localizedDescription].compactMap { $0 }
            return step(mutation, writeError == nil ? .verificationFailed : .writeFailed,
                        messages.joined(separator: " "), backupID: backup?.id, observed: readBack)
        }
    }

    private func verifyMix(_ ratio: UInt8, session: ConnectedSession) async throws {
        for attempt in 0..<3 {
            if attempt > 0 { try await Task.sleep(for: .milliseconds(250)) }
            try requireSession(session, allowed: { true })
            let ratioMatch = try await transport.read(.guardMixRatio) == Data([ratio])
            let gain = try await transport.read(.guardLineInGain)
            try requireSession(session, allowed: { true })
            if ratioMatch && (ratio < 10 || AuxGuardReading.lineInGain(gain) == 0) { return }
        }
        throw DeviceServiceError.conflict("Stored mix matches, but the live mix ratio or line-in gain did not verify.")
    }

    private func verifyGuardWitness(_ witness: PersistentMutation.GuardWitness) async throws {
        let jack = try await transport.read(.guardJack)
        guard AuxGuardReading.flag(jack, byteIndex: 2) == witness.jack else {
            throw DeviceServiceError.conflict("Jack detection changed during the guard check.")
        }
        if let path = witness.path {
            let current = try await transport.read(.guardAuxPath)
            guard AuxGuardReading.flag(current, byteIndex: 1) == path else {
                throw DeviceServiceError.conflict("The Aux path changed during the guard check.")
            }
        }
        if let gain = witness.gain {
            let current = try await transport.read(.guardLineInGain)
            guard AuxGuardReading.lineInGain(current) == gain else {
                throw DeviceServiceError.conflict("Line-in gain changed during the guard check.")
            }
        }
    }

    private func requireSession(_ session: ConnectedSession, allowed: () -> Bool) throws {
        guard allowed() else { throw DeviceServiceError.conflict("The operation authorization is no longer active.") }
        guard ConnectedSession(transport) == session else {
            throw DeviceServiceError.unavailable("The verified BLE session changed.")
        }
    }

    private func step(_ mutation: PersistentMutation, _ outcome: ApplyStep.Outcome, _ message: String,
                      backupID: UUID? = nil, observed: Data? = nil) -> ApplyStep {
        ApplyStep(operationID: mutation.id, controlID: mutation.operation.rawValue, target: .master,
                  outcome: outcome, backupID: backupID, observed: observed, message: message)
    }
}
