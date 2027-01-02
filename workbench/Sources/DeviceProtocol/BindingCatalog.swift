import Foundation

public enum ValueRole: String, Codable, Sendable { case measured, target, stored }

public struct DecodedValue: Codable, Equatable, Sendable {
    public let id: String
    public let name: String
    public let value: Int64
    public let unit: String?
    public let display: String
    public let role: ValueRole
}

public struct ObservationComponent: Codable, Sendable {
    public enum Encoding: String, Codable, Sendable {
        case u8, bool, u16le, u32le, centiDecibels, asciiFlag

        var size: Int {
            switch self {
            case .u8, .bool: 1
            case .u16le, .centiDecibels, .asciiFlag: 2
            case .u32le: 4
            }
        }

        var range: ClosedRange<Int64> {
            switch self {
            case .bool, .asciiFlag: 0...1
            case .u8: 0...255
            case .u16le: 0...Int64(UInt16.max)
            case .u32le: 0...Int64(UInt32.max)
            case .centiDecibels: Int64(Int16.min)...Int64(Int16.max)
            }
        }
    }

    public let id: String
    public let name: String
    public let offset: Int
    public let encoding: Encoding
    public let unit: String?
    public let role: ValueRole
    public let minimum: Int64?
    public let maximum: Int64?

    func decode(_ bytes: [UInt8]) throws -> DecodedValue {
        let word = (0..<encoding.size).reduce(Int64.zero) {
            $0 | Int64(bytes[offset + $1]) << (8 * $1)
        }
        let value: Int64
        switch encoding {
        case .centiDecibels:
            value = Int64(Int16(bitPattern: UInt16(word)))
        case .asciiFlag:
            guard word == 0x30 || word == 0x31 else {
                throw DeviceProtocolError.invalidValue("Expected a NUL-terminated ASCII 0 or 1 for \(name).")
            }
            value = word - 0x30
        default:
            value = word
        }
        guard encoding.range.contains(value),
              minimum.map({ value >= $0 }) ?? true,
              maximum.map({ value <= $0 }) ?? true else {
            throw DeviceProtocolError.invalidValue("Unexpected \(name) value \(value).")
        }
        let display: String
        if encoding == .centiDecibels {
            display = String(format: "%.2f dB", Double(value) / 100)
        } else if encoding == .bool {
            display = value == 0 ? "Off" : "On"
        } else if let unit {
            display = unit == "%" ? "\(value)%" : "\(value) \(unit)"
        } else {
            display = String(value)
        }
        return DecodedValue(id: id, name: name, value: value, unit: unit, display: display, role: role)
    }
}

public struct ObservationBinding: Codable, Identifiable, Sendable {
    // Closed operation references. Firmware addresses are resolved by the codec, not by the catalog.
    private enum Reference: String, Codable, Sendable {
        case crusherLevel, crusherBoost, crusherPreset
        case level, gate, boost, preset, dialPosition, dialWiper, dialReference

        case a2dp0, a2dp1, a2dp2, a2dp3, a2dp4, a2dp5, ullDownlink, ullLifecycle, ullPhase
        case auxJack, auxPath, auxSavedPath, auxMix, auxSavedMix, auxGain, auxULL, auxVotes, auxMask
        case micPresent, micMute

        var schema: (operation: ReadOperation, mapID: String, byteCount: Int) {
            switch self {
            case .crusherLevel: return (.crusherLevel(.master), "race:2CD0..2CD9", 1)
            case .crusherBoost: return (.crusherBoost(.master), "race:2CD0..2CD9", 1)
            case .crusherPreset: return (.crusherPreset(.master), "race:2CD0..2CD9", 1)
            case .a2dp0: return (.a2dp0, "ram:0423D524", 4)
            case .a2dp1: return (.a2dp1, "ram:0423D524", 4)
            case .a2dp2: return (.a2dp2, "ram:0423D524", 4)
            case .a2dp3: return (.a2dp3, "ram:0423D524", 4)
            case .a2dp4: return (.a2dp4, "ram:0423D524", 4)
            case .a2dp5: return (.a2dp5, "ram:0423D524", 4)
            case .ullDownlink: return (.ullDownlink, "ram:0423B074", 4)
            case .ullLifecycle: return (.ullLifecycle, "ram:0423B074", 4)
            case .ullPhase: return (.ullPhase, "ram:0423B074", 4)
            case .auxJack: return (.guardJack, "ram:04247684", 4)
            case .auxPath: return (.guardAuxPath, "ram:0420F43C", 4)
            case .auxSavedPath: return (.guardF323, "nv:F323", 2)
            case .auxMix: return (.guardMixRatio, "race:2C83/000B", 1)
            case .auxSavedMix: return (.guardMixStored, "nv:F601", 1)
            case .auxGain: return (.guardLineInGain, "ram:0423F364", 4)
            case .auxULL: return (.guardULL, "ram:04247C1D", 4)
            case .auxVotes: return (.auxArbiterVotes, "ram:0420F4D8", 4)
            case .auxMask: return (.auxMCUMask, "ram:0420F4C4", 4)
            case .micPresent: return (.micPresent, "ram:04247728", 4)
            case .micMute: return (.micMute, "act:3E", 1)
            case .level: return (.crusherRAM(.level), CrusherRAM.level.mapID, 4)
            case .gate: return (.crusherRAM(.gate), CrusherRAM.gate.mapID, 4)
            case .boost: return (.crusherRAM(.boost), CrusherRAM.boost.mapID, 4)
            case .preset: return (.crusherRAM(.preset), CrusherRAM.preset.mapID, 4)
            case .dialPosition: return (.crusherRAM(.dialPosition), CrusherRAM.dialPosition.mapID, 4)
            case .dialWiper: return (.crusherRAM(.dialWiper), CrusherRAM.dialWiper.mapID, 4)
            case .dialReference: return (.crusherRAM(.dialReference), CrusherRAM.dialReference.mapID, 4)
            }
        }
    }

    public let id: String
    public let mapID: String
    public let name: String
    public let target: ChipTarget
    public let firmware: String
    public let transport: String
    public let evidence: String
    /// Says how to read the value where its name alone can mislead.
    public let note: String?
    public let components: [ObservationComponent]
    private let read: Reference

    public var operation: ReadOperation { read.schema.operation }

    public var byteCount: Int { read.schema.byteCount }

    public func decode(_ raw: Data) throws -> [DecodedValue] {
        let bytes = Array(raw)
        guard bytes.count == byteCount, components.allSatisfy(validComponent) else {
            throw DeviceProtocolError.malformedReply("Incorrect byte count or format for \(id).")
        }
        return try components.map { try $0.decode(bytes) }
    }

    func validate() throws {
        guard firmware == DeviceIdentity.supportedFirmware, transport == "BLE",
              !id.isEmpty, !name.isEmpty, !evidence.isEmpty, note?.isEmpty != true,
              !components.isEmpty, Set(components.map(\.id)).count == components.count,
              components.allSatisfy(validComponent) else {
            throw BindingCatalog.Error.invalid(id)
        }
        guard target == operation.target, mapID == read.schema.mapID else {
            throw BindingCatalog.Error.invalid(id)
        }
        _ = try RACERequest.read(operation)
    }

    private func validComponent(_ component: ObservationComponent) -> Bool {
        let range = component.encoding.range
        let minimum = component.minimum ?? range.lowerBound
        let maximum = component.maximum ?? range.upperBound
        return !component.id.isEmpty && !component.name.isEmpty && component.offset >= 0
            && component.offset <= byteCount - component.encoding.size
            && range.contains(minimum) && range.contains(maximum) && minimum <= maximum
    }
}

public enum ControlKind: String, Codable, Sendable { case boolean, number, linkedNumbers, eqCurve, dropdown }
public enum ControlPersistence: String, Codable, Sendable { case volatile, persistent }

public struct ControlField: Codable, Identifiable, Sendable {
    public let id: String
    public let name: String
    public let minimum: Int?
    public let maximum: Int?
    public let unit: String?
    public let options: [String]?
}

public struct ControlBinding: Codable, Identifiable, Sendable {
    public let id: String
    public let mapID: String
    public let name: String
    public let kind: ControlKind
    public let targets: [ChipTarget]
    public let firmware: String
    public let transport: String
    public let fields: [ControlField]
    public let readObservationIDs: [String]
    public let dependencyMapIDs: [String]
    public let writeOperation: String?
    public let persistence: ControlPersistence?
    public let verificationObservationIDs: [String]
    public let disabledReason: String
    public let sideEffect: String?
}

public struct BindingCatalog: Codable, Sendable {
    public let version: Int
    public let observations: [ObservationBinding]
    public let controls: [ControlBinding]

    public enum Error: LocalizedError {
        case missing
        case version(Int)
        case invalid(String)

        public var errorDescription: String? {
            switch self {
            case .missing: "The packaged device bindings are missing."
            case let .version(value): "Unsupported device binding version \(value)."
            case let .invalid(id): "Invalid or unsupported device binding \(id)."
            }
        }
    }

    public static func load(mapIDs: Set<String>) throws -> BindingCatalog {
        guard let url = Bundle.module.url(forResource: "Bindings", withExtension: "json") else {
            throw Error.missing
        }
        return try load(Data(contentsOf: url), mapIDs: mapIDs)
    }

    public static func load(_ data: Data, mapIDs: Set<String>) throws -> BindingCatalog {
        let catalog = try JSONDecoder().decode(Self.self, from: data)
        guard catalog.version == 1 else { throw Error.version(catalog.version) }
        var identifiers: Set<String> = []
        for binding in catalog.observations {
            guard identifiers.insert(binding.id).inserted, mapIDs.contains(binding.mapID) else {
                throw Error.invalid(binding.id)
            }
            try binding.validate()
        }
        let observationIDs = identifiers
        for binding in catalog.controls {
            guard identifiers.insert(binding.id).inserted, !binding.id.isEmpty,
                  !binding.name.isEmpty, mapIDs.contains(binding.mapID),
                  binding.dependencyMapIDs.allSatisfy(mapIDs.contains),
                  binding.firmware == DeviceIdentity.supportedFirmware, binding.transport == "BLE",
                  !binding.targets.isEmpty, Set(binding.targets).count == binding.targets.count,
                  Set(binding.fields.map(\.id)).count == binding.fields.count,
                  binding.fields.allSatisfy(validField),
                  binding.readObservationIDs.allSatisfy(observationIDs.contains),
                  binding.verificationObservationIDs.allSatisfy(observationIDs.contains),
                  Self.validControl(binding) else {
                throw Error.invalid(binding.id)
            }
        }
        return catalog
    }

    private static func validControl(_ control: ControlBinding) -> Bool {
        guard let operation = control.writeOperation else { return !control.disabledReason.isEmpty }
        let observations = ["crusher.get.level", "crusher.ram.level", "crusher.ram.gate"]
        return control.id == "crusher.intensity" && operation == "stockIntensity" &&
            control.mapID == "race:2CD0..2CD9" && control.targets == [.master] &&
            control.kind == .number && control.persistence == .volatile && control.disabledReason.isEmpty &&
            control.fields.count == 1 && control.fields.first?.id == "level" &&
            control.fields.first?.minimum == 0 && control.fields.first?.maximum == 100 &&
            control.readObservationIDs == observations && control.verificationObservationIDs == observations
    }

    private static func validField(_ field: ControlField) -> Bool {
        guard !field.id.isEmpty, !field.name.isEmpty else { return false }
        switch (field.minimum, field.maximum) {
        case (nil, nil): return true
        case let (minimum?, maximum?): return maximum >= minimum
        default: return false
        }
    }
}
