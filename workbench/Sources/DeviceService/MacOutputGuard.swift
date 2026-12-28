import CoreAudio
import Foundation

struct MacOutput {
    let id: AudioDeviceID
    let uid: String
    let mode: AudioInterface

    // Exact names only. A DAC feeding AUX may be shared with unrelated hardware.
    static func mode(name: String, transport: UInt32) -> AudioInterface? {
        switch (transport, name) {
        case (kAudioDeviceTransportTypeBluetooth, "CRUSHER PLYR 720 XBOX"):
            return .bluetooth
        case (kAudioDeviceTransportTypeUSB, "CRUSHER PLYR 720X Dongle Chat"),
             (kAudioDeviceTransportTypeUSB, "CRUSHER PLYR 720X Dongle Game"):
            return .dongle
        case (kAudioDeviceTransportTypeUSB, "CRUSHER PLYR 720X USB Chat"),
             (kAudioDeviceTransportTypeUSB, "CRUSHER PLYR 720X USB Game"):
            return .usb
        default:
            return nil
        }
    }
}

protocol OutputControls {
    func devices() throws -> [MacOutput]
    func muted(_ output: MacOutput) throws -> Bool
    func setMuted(_ muted: Bool, on output: MacOutput) throws
}

struct CoreAudioControls: OutputControls {
    private func address(_ selector: UInt32, output: Bool = false) -> AudioObjectPropertyAddress {
        AudioObjectPropertyAddress(mSelector: selector,
            mScope: output ? kAudioDevicePropertyScopeOutput : kAudioObjectPropertyScopeGlobal,
            mElement: kAudioObjectPropertyElementMain)
    }

    private func string(_ device: AudioObjectID, _ selector: UInt32) -> String? {
        var property = address(selector)
        var result: Unmanaged<CFString>?
        var size = UInt32(MemoryLayout.size(ofValue: result))
        guard AudioObjectGetPropertyData(device, &property, 0, nil, &size, &result) == noErr else { return nil }
        return result?.takeRetainedValue() as String?
    }

    private func number(_ device: AudioObjectID, _ selector: UInt32, output: Bool = false) -> UInt32? {
        var property = address(selector, output: output)
        var value: UInt32 = 0
        var size: UInt32 = 4
        guard AudioObjectGetPropertyData(device, &property, 0, nil, &size, &value) == noErr,
              size == 4 else { return nil }
        return value
    }

    func devices() throws -> [MacOutput] {
        let system = AudioObjectID(kAudioObjectSystemObject)
        var property = address(kAudioHardwarePropertyDevices)
        var size: UInt32 = 0
        guard AudioObjectGetPropertyDataSize(system, &property, 0, nil, &size) == noErr else {
            throw DeviceServiceError.unavailable("Cannot enumerate Mac outputs.")
        }
        guard size > 0 else { return [] }
        var ids = [AudioDeviceID](repeating: 0, count: Int(size) / MemoryLayout<AudioDeviceID>.size)
        guard AudioObjectGetPropertyData(system, &property, 0, nil, &size, &ids) == noErr else {
            throw DeviceServiceError.unavailable("Mac outputs changed during discovery.")
        }
        return ids.compactMap { id in
            var streams = address(kAudioDevicePropertyStreams, output: true)
            var bytes: UInt32 = 0
            guard AudioObjectGetPropertyDataSize(id, &streams, 0, nil, &bytes) == noErr, bytes > 0,
                  let name = string(id, kAudioObjectPropertyName),
                  let transport = number(id, kAudioDevicePropertyTransportType),
                  let mode = MacOutput.mode(name: name, transport: transport),
                  let uid = string(id, kAudioDevicePropertyDeviceUID), !uid.isEmpty else { return nil }
            return MacOutput(id: id, uid: uid, mode: mode)
        }
    }

    func muted(_ output: MacOutput) throws -> Bool {
        guard string(output.id, kAudioDevicePropertyDeviceUID) == output.uid,
              let value = number(output.id, kAudioDevicePropertyMute, output: true), value <= 1 else {
            throw DeviceServiceError.unavailable("Mute unavailable on \(output.mode.title).")
        }
        return value == 1
    }

    func setMuted(_ muted: Bool, on output: MacOutput) throws {
        var property = address(kAudioDevicePropertyMute, output: true)
        var writable: DarwinBoolean = false
        var value: UInt32 = muted ? 1 : 0
        guard AudioObjectIsPropertySettable(output.id, &property, &writable) == noErr, writable.boolValue,
              string(output.id, kAudioDevicePropertyDeviceUID) == output.uid,
              AudioObjectSetPropertyData(output.id, &property, 0, nil, 4, &value) == noErr else {
            throw DeviceServiceError.unavailable("Cannot change \(output.mode.title) mute.")
        }
    }
}

// Only restore outputs observed unmuted before this guard muted them.
// A saved UID allows an explicit release after helper restart. Never restore at launch without one.
final class MacOutputGuard {
    private let controls: OutputControls
    private let defaults: UserDefaults
    private let key = "MutedPLYROutputUIDs"
    private let releaseKey = "ReleasePLYROutputMutes"
    private var owned: Set<String>
    // The user released the mutes, but a muted output was missing. Saved so a helper restart still finishes it.
    private(set) var releasePending: Bool {
        didSet { if releasePending != oldValue { defaults.set(releasePending, forKey: releaseKey) } }
    }
    private var attempts: [String: Int] = [:]

    init(controls: OutputControls = CoreAudioControls(), defaults: UserDefaults = .standard) {
        self.controls = controls
        self.defaults = defaults
        owned = Set(defaults.stringArray(forKey: key) ?? [])
        releasePending = defaults.bool(forKey: releaseKey)
    }

    func resetAttempts() { attempts.removeAll() }

    func enforce(_ mode: AudioInterface) -> String {
        defer { releasePending = mode == .factory && !owned.isEmpty }
        var messages: [String] = []
        do {
            let outputs = try controls.devices()
            let bluetooth = outputs.filter { $0.mode == .bluetooth }
            for output in outputs {
                let suppress = mode != .factory && output.mode != mode
                if !suppress && !owned.contains(output.uid) { continue }
                if suppress && output.mode == .bluetooth && bluetooth.count > 1 {
                    messages.append("Multiple PLYR Bluetooth outputs. Mute skipped.")
                    continue
                }
                do {
                    let muted = try controls.muted(output)
                    if muted != suppress {
                        guard attempts[output.uid, default: 0] < 3 else {
                            messages.append("\(output.mode.title) mute paused. Review and reapply.")
                            continue
                        }
                        attempts[output.uid, default: 0] += 1
                        try controls.setMuted(suppress, on: output)
                        if suppress {
                            owned.insert(output.uid)
                            defaults.set(Array(owned), forKey: key)
                        }
                        guard try controls.muted(output) == suppress else {
                            messages.append("Checking \(output.mode.title) mute…")
                            continue
                        }
                    }
                    if suppress {
                        messages.append("\(output.mode.title) muted on Mac.")
                    } else {
                        owned.remove(output.uid)
                        defaults.set(Array(owned), forKey: key)
                        messages.append("\(output.mode.title) mute released.")
                    }
                } catch { messages.append(error.localizedDescription) }
            }
            if mode == .factory && !owned.isEmpty {
                messages.append("A muted Mac output is missing. It will be unmuted when it returns.")
            }
        } catch { messages.append(error.localizedDescription) }
        return Array(Set(messages)).sorted().joined(separator: " ")
    }
}
