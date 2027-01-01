import Foundation

// RACE framing, command IDs and echo rules follow plyr_watch.swift, aux_guard.swift,
// and the repository's raw query captures. There is no generic device command API.
struct RACERequest: Sendable {
    enum Response: Sendable {
        case auxPath
        case bytes(Int)
        case tagged(tag: UInt16, bytes: Int)
        case word(UInt32)
        case nvRead(key: UInt16, bytes: Int)
    }

    let target: ChipTarget
    let command: UInt16
    let arguments: [UInt8]
    let response: Response

    // Stock BLE 2CD0/1 use direct ATT 0x52. Keep logical Master identity
    // separate from framing. Observations still use the existing Master relay.
    var stockBLE: Bool = false
    var frame: Data {
        let inner = Self.frame(type: 0x5A, command: command, arguments: arguments)
        guard target == .master, !stockBLE else { return Data(inner) }
        return Data(Self.frame(type: 0x5A, command: 0x0D01, arguments: [0, 2] + inner))
    }

    private static func frame(type: UInt8, command: UInt16, arguments: [UInt8]) -> [UInt8] {
        [5, type] + le16(UInt16(arguments.count + 2)) + le16(command) + arguments
    }

    // Return nil for unrelated replies/notifications. Echo checks happen before
    // status checks when the frame has the echo necessary to associate it.
    func reply(_ outer: [UInt8]) throws -> Data? {
        guard outer.count >= 6, outer[0] == 5, outer.count == Int(number(outer, 2)) + 4 else {
            throw DeviceProtocolError.malformedReply("Invalid outer frame size or header.")
        }
        let received: ArraySlice<UInt8>
        if stockBLE || target == .slave {
            guard outer[1] == 0x5B else { return nil }
            received = outer[...]
        } else {
            if outer.count == 7, outer[1] == 0x5B, number(outer, 4) == 0x0D01 {
                if outer[6] != 0 { throw DeviceProtocolError.status(outer[6]) }
                return nil // Successful relay ACK is separate from the inner result.
            }
            guard outer.count >= 14, outer[1] == 0x5D, number(outer, 4) == 0x0D01,
                  number(outer, 6) == 0x0200 else { return nil }
            received = outer.dropFirst(8)
        }

        let inner = Array(received)
        guard inner.count >= 6, inner[0] == 5, inner[1] == 0x5B,
              number(inner, 4) == command else { return nil }
        guard inner.count == Int(number(inner, 2)) + 4, inner.count >= 7 else {
            throw DeviceProtocolError.malformedReply("Invalid inner frame size or missing status.")
        }
        let status = inner[6]
        switch response {
        case .auxPath:
            // 0900 places the module echo BEFORE status.
            guard inner.count == 9 else { throw DeviceProtocolError.malformedReply("Invalid AUX reply.") }
            guard number(inner, 6) == 10 else { return nil }
            try validate(inner[8], count: 0, actual: 0)
            return Data()
        case let .bytes(count):
            try validate(status, count: count, actual: inner.count - 7)
            return Data(inner.dropFirst(7))
        case let .tagged(tag, count):
            guard inner.count >= 9 else {
                if status != 0 { throw DeviceProtocolError.status(status) }
                throw DeviceProtocolError.malformedReply("Missing tag echo.")
            }
            guard number(inner, 7) == tag else { return nil }
            try validate(status, count: count, actual: inner.count - 9)
            return Data(inner.dropFirst(9))
        case let .word(address):
            guard inner.count >= 13 else {
                if status != 0 { throw DeviceProtocolError.status(status) }
                throw DeviceProtocolError.malformedReply("Missing RAM address echo.")
            }
            guard number32(inner, 9) == address else { return nil }
            try validate(status, count: 4, actual: inner.count - 13)
            return Data(inner.dropFirst(13))
        case let .nvRead(key, count):
            guard inner.count >= 9 else {
                if status != 0 { throw DeviceProtocolError.status(status) }
                throw DeviceProtocolError.malformedReply("Missing NVKEY ID echo.")
            }
            guard number(inner, 7) == key else { return nil }
            if status != 0 { throw DeviceProtocolError.status(status) }
            guard inner.count >= 11, number(inner, 9) == count, inner.count == 11 + count else {
                throw DeviceProtocolError.malformedReply("Unexpected NVKEY length.")
            }
            return Data(inner.dropFirst(11))
        }
    }

    private func validate(_ status: UInt8, count: Int, actual: Int) throws {
        if status != 0 { throw DeviceProtocolError.status(status) }
        guard actual == count else {
            throw DeviceProtocolError.malformedReply("Expected \(count) data bytes, received \(actual).")
        }
    }

    static func read(_ operation: ReadOperation) throws -> RACERequest {
        switch operation {
        case .stockLevel:
            return RACERequest(target: .master, command: 0x2CD1, arguments: [], response: .bytes(1), stockBLE: true)
        case .auxLine: return .word(0x042479DC, target: .master)
        case .auxStream: return .word(0x0423F828, target: .master)
        case .auxSetter: return .word(0x0423BE44, target: .master)
        case .crusherLevel(.master): return .get(0x2CD1)
        case .crusherBoost(.master): return .get(0x2CD8)
        case .crusherPreset(.master): return .get(0x2CD9)
        case .crusherLevel(.slave), .crusherBoost(.slave), .crusherPreset(.slave):
            // The watcher labeled Slave also used --get (Master relay) for these commands.
            throw DeviceProtocolError.unsupportedRoute
        case let .crusherRAM(location): return .word(location.address, target: location.target)
        case .guardJack: return .word(0x04247684, target: .master)
        case .guardAuxPath: return .word(0x0420F43C, target: .master)
        case .guardLineInGain: return .word(0x0423F364, target: .master)
        case .a2dp0: return .word(0x0423D590, target: .master)
        case .a2dp1: return .word(0x0423D620, target: .master)
        case .a2dp2: return .word(0x0423D6B0, target: .master)
        case .a2dp3: return .word(0x0423D740, target: .master)
        case .a2dp4: return .word(0x0423D7D0, target: .master)
        case .a2dp5: return .word(0x0423D860, target: .master)
        case .ullDownlink: return .word(0x0423B074, target: .master)
        case .ullLifecycle: return .word(0x0423B078, target: .master)
        case .ullPhase: return .word(0x0423B07C, target: .master)
        case .guardULL: return .word(0x04247C1C, target: .master)
        case .auxArbiterVotes: return .word(0x0420F4D8, target: .master)
        case .auxMCUMask: return .word(0x0420F4C4, target: .master)
        case .micPresent: return .word(0x04247728, target: .master)
        case .micMute:
            return RACERequest(target: .master, command: 0x2C83, arguments: [0x0D, 0],
                               response: .tagged(tag: 0x000D, bytes: 1))
        case let .lineInGainTable(target):
            return .nvRead(0xE021, maximum: 0x0100, bytes: LineInGain.byteCount, target: target)
        case .lineInApplied: return .word(0x04211B98, target: .master)
        case .guardF323: return .nvRead(0xF323, maximum: 0x0100, bytes: 2)
        case .guardMixStored: return .nvRead(0xF601, maximum: 2, bytes: 1)
        case .guardMixRatio:
            return RACERequest(target: .master, command: 0x2C83, arguments: [0x0B, 0],
                               response: .tagged(tag: 0x000B, bytes: 1))
        }
    }

    private static func get(_ command: UInt16) -> RACERequest {
        RACERequest(target: .master, command: command, arguments: [], response: .bytes(1))
    }

    private static func word(_ address: UInt32, target: ChipTarget) -> RACERequest {
        RACERequest(target: target, command: 0x1680, arguments: [0, 0] + le32(address), response: .word(address))
    }

    private static func nvRead(_ key: UInt16, maximum: UInt16, bytes: Int,
                               target: ChipTarget = .master) -> RACERequest {
        RACERequest(target: target, command: 0x0A0C, arguments: le16(key) + le16(maximum),
                    response: .nvRead(key: key, bytes: bytes))
    }

    static func build(_ target: ChipTarget) -> RACERequest {
        RACERequest(target: target, command: 0x1E08, arguments: [], response: .bytes(112))
    }

    static func intensity(_ value: UInt8) throws -> RACERequest {
        guard value <= 100 else { throw DeviceProtocolError.invalidValue("Intensity must be 0…100%.") }
        return RACERequest(target: .master, command: 0x2CD0, arguments: [value], response: .bytes(0), stockBLE: true)
    }

    static func auxPath(_ enabled: Bool) -> RACERequest {
        RACERequest(target: .master, command: 0x0900, arguments: [10, 0, enabled ? 1 : 0], response: .auxPath)
    }

    static func guardF323(_ value: Bool) -> RACERequest {
        RACERequest(target: .master, command: 0x0A0D, arguments: [0x23, 0xF3, value ? 0x31 : 0x30, 0],
                    response: .tagged(tag: 0xF323, bytes: 0))
    }

    static func lineInGain(_ gain: LineInGain, target: ChipTarget) throws -> RACERequest {
        guard gain.level(target) <= LineInGain.limit else {
            throw DeviceProtocolError.invalidValue("The AUX gain limit is +6.00 dB.")
        }
        return RACERequest(target: target, command: 0x0A0D, arguments: [0x21, 0xE0] + gain.table(target),
                           response: .tagged(tag: 0xE021, bytes: 0))
    }

    static func guardMix(_ value: UInt8) throws -> RACERequest {
        guard (0...20).contains(value) else {
            throw DeviceProtocolError.invalidValue("Game/chat mix must be in 0…20.")
        }
        return RACERequest(target: .master, command: 0x2C82, arguments: [0x0B, 0, value],
                           response: .tagged(tag: 0x000B, bytes: 0))
    }
}

// BLE notifications can split or coalesce RACE frames. These requests and build
// identity replies are smaller than 512 bytes, so cap corrupted length prefixes.
struct RACEFramer {
    private var buffer: [UInt8] = []

    mutating func receive(_ data: Data) -> [[UInt8]] {
        buffer.append(contentsOf: data)
        var frames: [[UInt8]] = []
        var offset = 0
        while buffer.count - offset >= 4 {
            let type = buffer[offset + 1]
            let length = Int(number(buffer, offset + 2))
            guard buffer[offset] == 5, (0x5A...0x5D).contains(type), (2...512).contains(length) else {
                offset += 1
                continue
            }
            guard buffer.count - offset >= length + 4 else { break }
            frames.append(Array(buffer[offset..<(offset + length + 4)]))
            offset += length + 4
        }
        buffer.removeFirst(offset)
        return frames
    }
}

private func le16(_ value: UInt16) -> [UInt8] {
    [UInt8(truncatingIfNeeded: value), UInt8(value >> 8)]
}

private func le32(_ value: UInt32) -> [UInt8] {
    le16(UInt16(truncatingIfNeeded: value)) + le16(UInt16(value >> 16))
}

private func number(_ bytes: [UInt8], _ index: Int) -> UInt16 {
    UInt16(bytes[index]) | UInt16(bytes[index + 1]) << 8
}

private func number32(_ bytes: [UInt8], _ index: Int) -> UInt32 {
    UInt32(number(bytes, index)) | UInt32(number(bytes, index + 2)) << 16
}
