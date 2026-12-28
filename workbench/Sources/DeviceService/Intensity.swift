import DeviceProtocol
import Foundation

extension StagedOperation {
    var isIntensity: Bool {
        controlID == "crusher.intensity" && target == .master &&
        (0...100).contains(expected) && (0...100).contains(requested)
    }

    func result(_ outcome: ApplyStep.Outcome, _ message: String, observed: Data? = nil) -> ApplyResult {
        let step = ApplyStep(operationID: id, controlID: controlID, target: target, outcome: outcome,
                             observed: observed, message: message)
        return ApplyResult(id: UUID(), timestamp: Date(), steps: [step])
    }
}

extension MutationEngine {
    // STREAM 394–400. Direct stock getter and relayed Master RAM are independent checks.
    func applyIntensity(_ op: StagedOperation, session: ConnectedSession, allowed: () -> Bool) async -> ApplyResult {
        guard op.isIntensity, session.id == op.sessionID else { return op.result(.rejected, "Invalid intensity edit.") }
        func checkSession() throws {
            guard ConnectedSession(transport) == session else { throw DeviceProtocolError.disconnected }
        }
        func sample() async throws -> (UInt8, UInt8, UInt8) {
            try checkSession()
            let level = try await transport.read(.stockLevel)
            try checkSession()
            let ram = try await transport.read(.crusherRAM(.level))
            try checkSession()
            let gate = try await transport.read(.crusherRAM(.gate))
            try checkSession()
            guard gate.count == 4, gate.first == 1 else {
                throw DeviceServiceError.conflict("The Crusher gate must be on.")
            }
            guard level.count == 1, let value = level.first, value <= 100, ram.count == 4,
                  ram.prefix(2).allSatisfy({ $0 <= 100 }) else {
                throw DeviceServiceError.invalid("Invalid intensity read-back.")
            }
            return (value, ram[ram.startIndex], ram[ram.startIndex + 1])
        }
        let expected = UInt8(op.expected), requested = UInt8(op.requested)
        do {
            guard allowed(), try await sample() == (expected, expected, expected), allowed() else {
                return op.result(.rejected, "The level or authorization changed. Stage a new edit.")
            }
        } catch { return op.result(.rejected, error.localizedDescription) }
        guard requested != expected else { return op.result(.unchanged, "Already at \(expected)%.") }

        var failure: String?
        do { try await transport.writeIntensity(requested) }
        catch { failure = error.localizedDescription }
        var observed: Data?
        do {
            // The setter posts an event. A large increase can ramp in 100 ms steps.
            // Only reads are repeated. Even a failed reply may follow an applied write.
            for index in 0..<6 {
                if index > 0 { try await Task.sleep(for: .milliseconds(150)) }
                let (reported, current, target) = try await sample()
                observed = Data([reported, current, target])
                if (reported, current, target) == (requested, requested, requested) {
                    if let failure {
                        return op.result(.writeFailed, "\(failure) Read-back matches \(requested)%.", observed: observed)
                    }
                    return op.result(.verified, "Getter and Master current and target verified at \(requested)%.", observed: observed)
                }
                if target != expected && target != requested { break }
            }
            throw DeviceServiceError.conflict("Read-back did not settle at \(requested)%.")
        } catch {
            return op.result(failure == nil ? .verificationFailed : .writeFailed,
                             [failure, error.localizedDescription].compactMap { $0 }.joined(separator: " "), observed: observed)
        }
    }
}
