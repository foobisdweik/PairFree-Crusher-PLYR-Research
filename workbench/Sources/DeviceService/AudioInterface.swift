import DeviceProtocol
import Foundation

public enum AudioInterface: String, CaseIterable, Codable, Sendable {
    case factory, aux, bluetooth, dongle, usb

    public var title: String {
        switch self {
        case .factory: "Factory automatic"
        case .aux: "AUX · 3.5 mm"
        case .bluetooth: "Bluetooth"
        case .dongle: "2.4 GHz dongle"
        case .usb: "Wired USB-C"
        }
    }

    public var explanation: String {
        switch self {
        case .factory: "Follow jack detection again, restore the mix changed by this guard and stop enforcing. This preserves all other settings."
        case .aux: "Start and hold line-in even with jack detection off. Set mix 20 and mute competing PLYR outputs on this Mac. Other phones can still mix and a linked dongle has priority."
        case .bluetooth: "Turn off line-in and hold mix 0 for Bluetooth. A linked dongle can still take priority. Start playback on the paired device."
        case .usb: "Keep AUX off so normal USB audio selection can run. A linked dongle can block it. USB enumeration and playback remain unverified."
        case .dongle: "Turn off line-in and hold mix 10 for both dongle channels. The dongle must link separately. Bluetooth can still mix."
        }
    }

    public var mix: UInt8? {
        switch self {
        case .factory, .usb: nil
        case .aux: 20
        case .bluetooth: 0
        case .dongle: 10
        }
    }

    public static let notice = "Apply updates the saved path and mix. Forced modes mute competing PLYR outputs on this Mac and stay active after closing the window. Factory or Disconnect releases guard mutes. Calls take priority."
}

// SG200X .35, memory 122517 and 123273. Never infer the route from the MMI ACK.
struct RouteReading: Equatable {
    let aux: AuxGuardReading
    let gate: UInt8
    let votes: [UInt8]
    let line: UInt8
    let stream: UInt8
    let storedMix: UInt8

    @MainActor static func read(using transport: DeviceTransport) async throws -> Self {
        let aux = try await AuxGuardReading.read(using: transport)
        let path = try await transport.read(.guardAuxPath)
        let line = try await transport.read(.auxLine)
        let stream = try await transport.read(.auxStream)
        let mix = try await transport.read(.guardMixStored)
        let setter = try await transport.read(.auxSetter)
        let votes = Array(try await transport.read(.auxArbiterVotes))
        guard setter == Data([0x4D,0x55,0x24,0x08]), path.count == 4, path[1] == aux.path,
              let gate = AuxGuardReading.flag(path, byteIndex: 3), votes.count == 4,
              votes.allSatisfy({ $0 <= 1 }), votes[1] == aux.ull,
              line.count == 4, stream.count == 4, mix.count == 1, mix[0] <= 20 else {
            throw DeviceServiceError.invalid("Route identity or readings are inconsistent. No correction sent.")
        }
        return Self(aux: aux, gate: gate, votes: votes, line: line[0], stream: stream[0], storedMix: mix[0])
    }

    var canChange: Bool { gate == 1 && votes[0] == 0 }

    func matches(_ enabled: Bool) -> Bool {
        enabled ? aux.path == 1 && votes[2] == 1 && line == 4 && stream == 3 :
                  aux.path == 0 && votes[2] == 0 && (line == 1 || line == 2) && stream == 1
    }

    enum Decision {
        case wait(String)
        case settled(String)
        case change(PersistentMutation)
    }

    func decide(_ mode: AudioInterface, restoreMix: UInt8?) -> Decision {
        guard canChange else { return .wait("Call or route gate has priority.") }
        let automatic = mode == .factory
        let enabled = automatic ? aux.jack == 1 : mode == .aux
        if enabled && aux.ull == 1 && !automatic { return .wait("Dongle has priority. Waiting for release.") }
        guard let saved = aux.savedPath, saved == Data([0x30,0]) || saved == Data([0x31,0]) else {
            if automatic && aux.savedPath == nil && restoreMix == nil {
                return .settled("No saved jack override. Factory selection is free to run.")
            }
            return .wait("No valid two-byte F323. Guard cannot change the route.")
        }
        // Factory returns control to the jack handler. F323 alone does not reopen the path.
        if automatic && aux.path != aux.jack && aux.ull == 1 {
            return .wait("Waiting for dongle release before restoring jack selection.")
        }
        let needsPath = automatic ? aux.path != aux.jack : !matches(enabled)
        if needsPath && !automatic && aux.path == (enabled ? 1 : 0) {
            return .wait("Path flag matches. Waiting for vote and stream to settle.")
        }
        if needsPath {
            return .change(PersistentMutation(id: UUID(), operation: .auxFreeze, expectedStored: saved,
                requested: Data([enabled ? 0x31 : 0x30, 0]), setPath: enabled, routeWitness: self))
        }
        let savedTarget = Data([automatic ? 0x31 : 0x30, 0])
        if saved != savedTarget {
            return .change(PersistentMutation(id: UUID(), operation: .auxFreeze, expectedStored: saved,
                                               requested: savedTarget, routeWitness: self))
        }
        if let mix = mode.mix ?? restoreMix, aux.ratio != mix || storedMix != mix || (mode == .aux && aux.gain != 0) {
            return .change(PersistentMutation(id: UUID(), operation: .auxMix, expectedStored: Data([storedMix]),
                                               requested: Data([mix]), expectedMixRatio: aux.ratio, routeWitness: self))
        }
        switch mode {
        case .factory: return .settled("Factory selection released. Jack handling enabled.")
        case .aux: return .settled("Line-in running · mix 20. External Bluetooth sources can still mix.")
        case .bluetooth:
            return aux.ull == 1 ? .wait("AUX off. Dongle still has priority.") :
                .settled("AUX off. Bluetooth playback unverified.")
        case .usb:
            // Master selector 0824A404. No writes to F600 or USB enumeration controls.
            return aux.ull == 1 ? .wait("AUX off. Dongle link can block USB audio.") :
                .settled("AUX off. USB audio selection and output unverified.")
        case .dongle:
            return aux.ull == 0 ? .wait("AUX off. Waiting for dongle link.") :
                .settled("Dongle linked. AUX off. Bluetooth may still mix.")
        }
    }
}
