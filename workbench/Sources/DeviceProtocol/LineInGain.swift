import Foundation

// NVKEY E021: the analog gain of the AUX (line-in) input, 101 signed 32-bit entries in 0.01 dB.
// The headset accepts any value, so this type offers only two complete tables.
public enum LineInGain: String, Codable, Sendable {
    case shipped, boosted

    public static let entries = 101
    public static let byteCount = 2 + 4 * entries
    // The user reports damage above +6.00 dB (STREAM 369). Never raise this.
    public static let limit: Int32 = 600

    public func level(_ target: ChipTarget) -> Int32 {
        switch (self, target) {
        case (.boosted, _): 500
        case (.shipped, .master): -200 // STREAM 271
        case (.shipped, .slave): -100 // STREAM 275
        }
    }

    public func table(_ target: ChipTarget) -> Data {
        let value = Self.bytes(level(target))
        return Data([UInt8(Self.entries), 0]) + (0..<Self.entries).flatMap { _ in value }
    }

    // The analog gain most recently sent to the audio processor (STREAM 289).
    public var appliedWord: Data { Data(Self.bytes(level(.master))) }

    private static func bytes(_ value: Int32) -> [UInt8] {
        (0..<4).map { UInt8(truncatingIfNeeded: value >> (8 * $0)) }
    }
}
