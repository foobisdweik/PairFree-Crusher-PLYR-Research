import DeviceProtocol
import Foundation

struct AuxGuardReading: Equatable {
    let ratio: UInt8
    let gain: Int16
    let ull: UInt8
    let jack: UInt8
    let path: UInt8
    let savedPath: Data?

    @MainActor
    static func read(using transport: DeviceTransport) async throws -> Self {
        let ratio = try await transport.read(.guardMixRatio)
        let gain = try await transport.read(.guardLineInGain)
        let ull = try await transport.read(.guardULL)
        let jack = try await transport.read(.guardJack)
        let path = try await transport.read(.guardAuxPath)
        let savedPath: Data?
        do {
            savedPath = try await transport.read(.guardF323)
        } catch DeviceProtocolError.status(let code) where code == 0xFC {
            savedPath = nil
        }
        guard ratio.count == 1, let ratio = ratio.first, ratio <= 20, let signedGain = lineInGain(gain),
              let ull = flag(ull, byteIndex: 1), let jack = flag(jack, byteIndex: 2),
              let path = flag(path, byteIndex: 1) else {
            throw DeviceServiceError.invalid("Aux Guard received an invalid flag or mix reading.")
        }
        return Self(ratio: ratio, gain: signedGain, ull: ull, jack: jack, path: path, savedPath: savedPath)
    }

    static func lineInGain(_ data: Data) -> Int16? {
        guard data.count == 4 else { return nil }
        return Int16(bitPattern: UInt16(data[data.startIndex]) | UInt16(data[data.startIndex + 1]) << 8)
    }

    static func flag(_ data: Data, byteIndex: Int) -> UInt8? {
        guard data.count == 4 else { return nil }
        let value = data[data.startIndex + byteIndex]
        return value <= 1 ? value : nil
    }

    var description: String {
        "Mix \(ratio), line-in gain \(Double(gain) / 100) dB, jack \(jack), Aux path \(path), dongle \(ull)."
    }
}

struct AuxGuardPolicy {
    private struct FreezeState: Equatable {
        let jack: UInt8
        let path: UInt8
        let saved: Data
    }

    private struct MixState: Equatable {
        let ratio: UInt8
        let gain: Int16
    }

    struct Decision {
        let operation: PersistentOperation?
        let request: Data?
        let status: String
    }

    private var freeze: FreezeState?
    private var mix: MixState?
    private var freezeAttempts = 0
    private var mixAttempts = 0

    mutating func evaluate(_ reading: AuxGuardReading, target: UInt8) -> Decision {
        var status = reading.description
        if let prior = reading.savedPath, prior == Data([0x30, 0]) || prior == Data([0x31, 0]) {
            let state = FreezeState(jack: reading.jack, path: reading.path, saved: prior)
            if state != freeze { freezeAttempts = 0 }
            freeze = state
            let frozen = prior == Data([0x30, 0])
            let shouldFreeze = reading.path == 1 && reading.jack == 1 && !frozen
            let shouldUnfreeze = reading.path == 0 && frozen
            if shouldFreeze || shouldUnfreeze {
                if freezeAttempts < 2 {
                    return Decision(operation: .auxFreeze, request: Data([shouldFreeze ? 0x30 : 0x31, 0]),
                                    status: shouldFreeze ? "Freeze the working Aux path." :
                                        "Restore jack detection. Reseat the cable to reopen the Aux path.")
                }
                status += " F323 correction stopped after two attempts."
            } else if reading.path == 0 && reading.jack == 1 {
                status += " Reseat the Aux cable to reopen the path."
            }
        } else {
            status += " Freeze requires an existing two-byte F323 value of 0 or 1."
        }

        let state = MixState(ratio: reading.ratio, gain: reading.gain)
        if state != mix { mixAttempts = 0 }
        mix = state
        let deviates = reading.ratio != target || (target >= 10 && reading.gain != 0)
        if reading.jack == 0 || !deviates {
            mixAttempts = 0
        } else if mixAttempts < 2 {
            return Decision(operation: .auxMix, request: Data([target]), status: "Restore mix ratio \(target).")
        } else {
            status += " Mix correction stopped after two attempts."
        }
        return Decision(operation: nil, request: nil, status: status)
    }

    mutating func countAttempt(_ operation: PersistentOperation) {
        switch operation {
        case .auxFreeze: freezeAttempts += 1
        case .auxMix: mixAttempts += 1
        }
    }
}
