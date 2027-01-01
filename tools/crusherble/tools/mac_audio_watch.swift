// mac_audio_watch: watch the Mac's Core Audio state and print JSON lines on each change.
// Per device: name, transport, input/output channel counts, jack-connected flags, data source (for example
// "Headphones" or "External Microphone"), alive, running. Also the default input and output devices.
// Read-only: it opens no audio stream, so it does not switch a Bluetooth headset into its call (HFP) mode.
// Needs no TCC grant, so it can run in the agent shell directly. Usage: mac_audio_watch [--duration S]
import CoreAudio
import Foundation

func prop<T: FixedWidthInteger>(_ obj: AudioObjectID, _ sel: AudioObjectPropertySelector, _ scope: AudioObjectPropertyScope = kAudioObjectPropertyScopeGlobal, _ def: T) -> T {
  var a = AudioObjectPropertyAddress(mSelector: sel, mScope: scope, mElement: kAudioObjectPropertyElementMain)
  guard AudioObjectHasProperty(obj, &a) else { return def }
  var v = def; var size = UInt32(MemoryLayout<T>.size)
  return AudioObjectGetPropertyData(obj, &a, 0, nil, &size, &v) == noErr ? v : def
}
func str(_ obj: AudioObjectID, _ sel: AudioObjectPropertySelector) -> String {
  var a = AudioObjectPropertyAddress(mSelector: sel, mScope: kAudioObjectPropertyScopeGlobal, mElement: kAudioObjectPropertyElementMain)
  var s: Unmanaged<CFString>? = nil; var size = UInt32(MemoryLayout<Unmanaged<CFString>?>.size)
  guard AudioObjectGetPropertyData(obj, &a, 0, nil, &size, &s) == noErr, let v = s else { return "" }
  return v.takeRetainedValue() as String
}
func channels(_ d: AudioObjectID, _ scope: AudioObjectPropertyScope) -> Int {
  var a = AudioObjectPropertyAddress(mSelector: kAudioDevicePropertyStreamConfiguration, mScope: scope, mElement: kAudioObjectPropertyElementMain)
  var size: UInt32 = 0
  guard AudioObjectGetPropertyDataSize(d, &a, 0, nil, &size) == noErr, size > 0 else { return 0 }
  let buf = UnsafeMutableRawPointer.allocate(byteCount: Int(size), alignment: 16); defer { buf.deallocate() }
  guard AudioObjectGetPropertyData(d, &a, 0, nil, &size, buf) == noErr else { return 0 }
  return UnsafeMutableAudioBufferListPointer(buf.assumingMemoryBound(to: AudioBufferList.self)).reduce(0) { $0 + Int($1.mNumberChannels) }
}
func dataSource(_ d: AudioObjectID, _ scope: AudioObjectPropertyScope) -> String {
  let id: UInt32 = prop(d, kAudioDevicePropertyDataSource, scope, UInt32(0))
  if id == 0 { return "" }
  var a = AudioObjectPropertyAddress(mSelector: kAudioDevicePropertyDataSourceNameForIDCFString, mScope: scope, mElement: kAudioObjectPropertyElementMain)
  // The translation struct holds raw pointers, so both buffers must stay valid for the whole Get call.
  var inId = id; var name: Unmanaged<CFString>? = nil
  let ok: Bool = withUnsafeMutablePointer(to: &inId) { ip in
    withUnsafeMutablePointer(to: &name) { np in
      var t = AudioValueTranslation(mInputData: ip, mInputDataSize: 4, mOutputData: np,
                                    mOutputDataSize: UInt32(MemoryLayout<Unmanaged<CFString>?>.size))
      var size = UInt32(MemoryLayout<AudioValueTranslation>.size)
      return AudioObjectGetPropertyData(d, &a, 0, nil, &size, &t) == noErr
    }
  }
  guard ok, let n = name else { return String(format: "id %08X", id) }
  return n.takeRetainedValue() as String
}
// The input volume in System Settings. At 0 the microphone is silent on the Mac although the headset sends it.
func inputVolume(_ d: AudioObjectID) -> String {
  for element in [kAudioObjectPropertyElementMain, AudioObjectPropertyElement(1)] {
    var a = AudioObjectPropertyAddress(mSelector: kAudioDevicePropertyVolumeScalar, mScope: kAudioDevicePropertyScopeInput, mElement: element)
    var v: Float32 = 0; var size = UInt32(MemoryLayout<Float32>.size)
    if AudioObjectHasProperty(d, &a), AudioObjectGetPropertyData(d, &a, 0, nil, &size, &v) == noErr { return String(format: "%.2f", v) }
  }
  return ""
}
func fourcc(_ v: UInt32) -> String { String(bytes: [24, 16, 8, 0].map { UInt8((v >> $0) & 255) }, encoding: .ascii) ?? "\(v)" }
func snapshot() -> [String: String] {
  var out: [String: String] = [:]
  let sys = AudioObjectID(kAudioObjectSystemObject)
  var a = AudioObjectPropertyAddress(mSelector: kAudioHardwarePropertyDevices, mScope: kAudioObjectPropertyScopeGlobal, mElement: kAudioObjectPropertyElementMain)
  var size: UInt32 = 0; AudioObjectGetPropertyDataSize(sys, &a, 0, nil, &size)
  var ids = [AudioObjectID](repeating: 0, count: Int(size) / 4); AudioObjectGetPropertyData(sys, &a, 0, nil, &size, &ids)
  for d in ids {
    let name = str(d, kAudioObjectPropertyName)
    let k = "dev[\(name)]"
    out[k + ".transport"] = fourcc(prop(d, kAudioDevicePropertyTransportType, kAudioObjectPropertyScopeGlobal, UInt32(0)))
    // macOS lists a Bluetooth headset twice under one name, once per direction. Keep each direction's values from
    // the entry that has channels in that direction, or the empty entry would hide them.
    let inputs = channels(d, kAudioDevicePropertyScopeInput), outputs = channels(d, kAudioDevicePropertyScopeOutput)
    if inputs > 0 || out[k + ".in_ch"] == nil {
      out[k + ".in_ch"] = "\(inputs)"
      out[k + ".in_volume"] = inputVolume(d)
      out[k + ".in_source"] = dataSource(d, kAudioDevicePropertyScopeInput)
      out[k + ".in_jack"] = "\(prop(d, kAudioDevicePropertyJackIsConnected, kAudioDevicePropertyScopeInput, UInt32(99)))"
    }
    if outputs > 0 || out[k + ".out_ch"] == nil {
      out[k + ".out_ch"] = "\(outputs)"
      out[k + ".out_source"] = dataSource(d, kAudioDevicePropertyScopeOutput)
      out[k + ".out_jack"] = "\(prop(d, kAudioDevicePropertyJackIsConnected, kAudioDevicePropertyScopeOutput, UInt32(99)))"
    }
    if out[k + ".alive"] != "1" { out[k + ".alive"] = "\(prop(d, kAudioDevicePropertyDeviceIsAlive, kAudioObjectPropertyScopeGlobal, UInt32(0)))" }
    if out[k + ".running"] != "1" { out[k + ".running"] = "\(prop(d, kAudioDevicePropertyDeviceIsRunningSomewhere, kAudioObjectPropertyScopeGlobal, UInt32(0)))" }
  }
  out["default_in"] = str(prop(sys, kAudioHardwarePropertyDefaultInputDevice, kAudioObjectPropertyScopeGlobal, AudioObjectID(0)), kAudioObjectPropertyName)
  out["default_out"] = str(prop(sys, kAudioHardwarePropertyDefaultOutputDevice, kAudioObjectPropertyScopeGlobal, AudioObjectID(0)), kAudioObjectPropertyName)
  return out
}
var duration = 60.0
if let i = CommandLine.arguments.firstIndex(of: "--duration") { duration = Double(CommandLine.arguments[i + 1])! }
let t0 = Date()
func emit(_ o: [String: Any]) { var r = o; r["t"] = (Date().timeIntervalSince(t0) * 1000).rounded() / 1000
  print(String(data: try! JSONSerialization.data(withJSONObject: r, options: [.sortedKeys]), encoding: .utf8)!); fflush(stdout) }
var last = snapshot(); emit(["kind": "baseline", "epoch": t0.timeIntervalSince1970, "state": last])
while Date().timeIntervalSince(t0) < duration {
  Thread.sleep(forTimeInterval: 0.25)
  let now = snapshot()
  for k in Set(last.keys).union(now.keys).sorted() where last[k] != now[k] {
    emit(["kind": "change", "key": k, "from": last[k] ?? "(none)", "to": now[k] ?? "(none)"])
  }
  last = now
}
emit(["kind": "end"])
