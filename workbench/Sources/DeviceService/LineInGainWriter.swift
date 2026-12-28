import DeviceProtocol
import Foundation

public enum LineInGainState: String, Codable, Sendable {
    case shipped, boosted, custom

    init(master: Data, slave: Data) {
        func holds(_ gain: LineInGain) -> Bool { master == gain.table(.master) && slave == gain.table(.slave) }
        self = holds(.boosted) ? .boosted : holds(.shipped) ? .shipped : .custom
    }
}

// The headset reads E021 again whenever it recalculates the line-in gain. A volume step does that, and so
// does a mix SET: on v1.0.0.35 both end in 0x08247848 with the same handle and volume level. Sending the
// current mix value again therefore applies a new table without the joystick.
@MainActor
struct LineInGainWriter {
    let transport: DeviceTransport
    let backups: BackupStore
    let session: ConnectedSession
    let allowed: () -> Bool

    func run(_ gain: LineInGain) async -> (result: ApplyResult, status: String) {
        var steps: [ApplyStep] = []
        for target in [ChipTarget.master, .slave] {
            let step = await write(gain, target)
            steps.append(step)
            guard step.outcome == .verified || step.outcome == .unchanged else {
                let done = steps.dropLast().contains { $0.outcome == .verified } ? " The Master was already changed." : ""
                return (result(steps), "AUX gain stopped on the \(target.name). \(step.message)\(done)")
            }
        }
        do {
            return (result(steps), try await applyNow(gain))
        } catch {
            return (result(steps), "AUX gain saved, but not confirmed as applied. \(error.localizedDescription)")
        }
    }

    private func write(_ gain: LineInGain, _ target: ChipTarget) async -> ApplyStep {
        let id = UUID()
        let wanted = gain.table(target)
        var backup: UUID?
        func step(_ outcome: ApplyStep.Outcome, _ message: String, _ observed: Data? = nil) -> ApplyStep {
            ApplyStep(operationID: id, controlID: "nv:E021", target: target, outcome: outcome,
                      backupID: backup, observed: observed, message: message)
        }
        do {
            try PersistentWriteSafety.validateE021Maximum(wanted)
            try check()
            // A missing key or another length fails this read, so the key is never created or resized.
            let prior = try await transport.read(.lineInGainTable(target))
            try check()
            guard prior.count == wanted.count, prior.prefix(2) == wanted.prefix(2) else {
                throw DeviceServiceError.invalid("The stored E021 table has another shape.")
            }
            if prior == wanted { return step(.unchanged, "The table already matches.", prior) }
            backup = try save(key: 0xE021, target: target, prior: prior, intended: wanted, operation: id)
        } catch {
            return step(.rejected, error.localizedDescription)
        }
        var failure: String?
        do { try await transport.writeLineInGain(gain, target: target) } catch { failure = error.localizedDescription }
        do {
            try requireSession()
            let stored = try await transport.read(.lineInGainTable(target))
            try requireSession()
            guard stored == wanted else { return step(.verificationFailed, "Read-back bytes differ from the request.", stored) }
            if let failure { return step(.writeFailed, "\(failure) Read-back matches.", stored) }
            return step(.verified, "Stored bytes verified.", stored)
        } catch {
            return step(failure == nil ? .verificationFailed : .writeFailed,
                        [failure, error.localizedDescription].compactMap { $0 }.joined(separator: " "))
        }
    }

    private func applyNow(_ gain: LineInGain) async throws -> String {
        let label = gain == .boosted ? "AUX gain +5 dB" : "Shipped AUX gain"
        try check()
        if try await transport.read(.lineInApplied) == gain.appliedWord { return "\(label) is active." }
        let route = try await RouteReading.read(using: transport)
        guard route.matches(true), route.canChange, route.aux.ull == 0 else {
            return "\(label) is saved. It applies when AUX sound next starts."
        }
        // The route check takes about a second, and the user can change the mix meanwhile. Send only a value read just now.
        let bytes = try await transport.read(.guardMixRatio)
        guard bytes.count == 1, let mix = bytes.first, mix <= 20, try await transport.read(.guardMixStored) == bytes else {
            return "\(label) is saved. Move the headset volume one step to apply it."
        }
        _ = try save(key: 0xF601, target: .master, prior: bytes, intended: bytes, operation: UUID())
        try check()
        try await transport.writeGuardMix(value: mix)
        for _ in 0..<6 {
            try await Task.sleep(for: .milliseconds(250))
            try requireSession()
            guard try await transport.read(.lineInApplied) == gain.appliedWord else { continue }
            guard try await transport.read(.guardMixRatio) == bytes, try await transport.read(.guardMixStored) == bytes else {
                throw DeviceServiceError.conflict("The mix value changed.")
            }
            return "\(label) is active."
        }
        return "\(label) is saved, but the headset did not apply it. Move the headset volume one step."
    }

    private func save(key: UInt16, target: ChipTarget, prior: Data, intended: Data, operation: UUID) throws -> UUID {
        let record = PersistentBackup(schemaVersion: 1, id: UUID(), operationID: operation, timestamp: Date(),
                                      device: session.device, target: target, key: key, length: prior.count,
                                      prior: prior, intended: intended)
        try backups.save(record)
        return record.id
    }

    private func result(_ steps: [ApplyStep]) -> ApplyResult { ApplyResult(id: UUID(), timestamp: Date(), steps: steps) }

    private func check() throws {
        guard allowed() else { throw DeviceServiceError.conflict("The operation is no longer authorized.") }
        try requireSession()
    }

    private func requireSession() throws {
        guard ConnectedSession(transport) == session else {
            throw DeviceServiceError.unavailable("The verified BLE session changed.")
        }
    }
}
