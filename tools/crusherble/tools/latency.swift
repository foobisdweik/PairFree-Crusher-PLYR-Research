// latency: measure output-path latency by acoustic loopback.
// It plays a train of short chirps on one output device and records them with one input device (a mic held
// against the earcup). For each chirp it prints the delay from "first chirp sample handed to Core Audio" to
// "chirp arrives at the mic", in milliseconds. Both ends use host time (mach_absolute_time) from the Core Audio
// IOProc timestamps, so the two devices may run on different clocks and sample rates.
// The result includes the mic path's own delay. Measure a near-zero reference path (the aux cable) with the same
// mic and placement, then subtract its median from the Bluetooth and dongle medians.
// It opens only the output side of the output device, so a Bluetooth headset stays in A2DP (music mode).
// Needs the microphone grant, so run it through ble.sh.
// Usage: latency --list
//        latency --out <name> [--in <name>] [--label L] [--count N] [--interval S] [--min-latency S] [--max-latency S]
//                [--amp A] [--warmup S] [--in-channel C] [--wav path]
// <name> matches a device name exactly first, then as a case-insensitive substring.
// The tool searches for each chirp's arrival between --min-latency and --max-latency after it was sent.
// That window plus the chirp must fit inside --interval, so a slow path with short spacing needs a raised
// --min-latency (for example 0.3 and 0.6 at --interval 0.5 for a path near 430 ms).
import Accelerate
import CoreAudio
import Darwin
import Foundation

func fail(_ s: String) -> Never { FileHandle.standardError.write((s + "\n").data(using: .utf8)!); exit(1) }

// MARK: Core Audio property helpers
func addr(_ sel: AudioObjectPropertySelector, _ scope: AudioObjectPropertyScope = kAudioObjectPropertyScopeGlobal) -> AudioObjectPropertyAddress {
  AudioObjectPropertyAddress(mSelector: sel, mScope: scope, mElement: kAudioObjectPropertyElementMain)
}
func prop<T>(_ obj: AudioObjectID, _ sel: AudioObjectPropertySelector, _ scope: AudioObjectPropertyScope, _ def: T) -> T {
  var a = addr(sel, scope)
  guard AudioObjectHasProperty(obj, &a) else { return def }
  var v = def; var size = UInt32(MemoryLayout<T>.size)
  return AudioObjectGetPropertyData(obj, &a, 0, nil, &size, &v) == noErr ? v : def
}
func name(_ d: AudioObjectID) -> String {
  var a = addr(kAudioObjectPropertyName)
  var s: Unmanaged<CFString>? = nil; var size = UInt32(MemoryLayout<Unmanaged<CFString>?>.size)
  guard AudioObjectGetPropertyData(d, &a, 0, nil, &size, &s) == noErr, let v = s else { return "" }
  return v.takeRetainedValue() as String
}
func channels(_ d: AudioObjectID, _ scope: AudioObjectPropertyScope) -> Int {
  var a = addr(kAudioDevicePropertyStreamConfiguration, scope)
  var size: UInt32 = 0
  guard AudioObjectGetPropertyDataSize(d, &a, 0, nil, &size) == noErr, size > 0 else { return 0 }
  let buf = UnsafeMutableRawPointer.allocate(byteCount: Int(size), alignment: 16); defer { buf.deallocate() }
  guard AudioObjectGetPropertyData(d, &a, 0, nil, &size, buf) == noErr else { return 0 }
  return UnsafeMutableAudioBufferListPointer(buf.assumingMemoryBound(to: AudioBufferList.self)).reduce(0) { $0 + Int($1.mNumberChannels) }
}
func fourcc(_ v: UInt32) -> String { String(bytes: [24, 16, 8, 0].map { UInt8((v >> $0) & 255) }, encoding: .ascii) ?? "\(v)" }
func allDevices() -> [AudioObjectID] {
  var a = addr(kAudioHardwarePropertyDevices); let sys = AudioObjectID(kAudioObjectSystemObject)
  var size: UInt32 = 0; AudioObjectGetPropertyDataSize(sys, &a, 0, nil, &size)
  var ids = [AudioObjectID](repeating: 0, count: Int(size) / 4); AudioObjectGetPropertyData(sys, &a, 0, nil, &size, &ids)
  return ids
}
// Some headsets show as two devices with one name (one input-only, one output-only), so match only devices
// that have channels in the wanted scope.
func find(_ want: String, _ scope: AudioObjectPropertyScope) -> AudioObjectID {
  let cands = allDevices().filter { channels($0, scope) > 0 }
  if let d = cands.first(where: { name($0) == want }) { return d }
  let subs = cands.filter { name($0).lowercased().contains(want.lowercased()) }
  if subs.count == 1 { return subs[0] }
  fail(subs.isEmpty ? "no \(scope == kAudioObjectPropertyScopeOutput ? "output" : "input") device matches \"\(want)\"; try --list"
                    : "\"\(want)\" matches several devices: \(subs.map(name)); give the full name")
}
// The IOProc sees each stream's virtual format. This tool handles only 32-bit float, which is what macOS
// gives for built-in, USB and Bluetooth devices.
func checkFloat(_ d: AudioObjectID, _ scope: AudioObjectPropertyScope) {
  var a = addr(kAudioDevicePropertyStreams, scope); var size: UInt32 = 0
  AudioObjectGetPropertyDataSize(d, &a, 0, nil, &size)
  var ss = [AudioStreamID](repeating: 0, count: Int(size) / 4); AudioObjectGetPropertyData(d, &a, 0, nil, &size, &ss)
  for s in ss {
    let f: AudioStreamBasicDescription = prop(s, kAudioStreamPropertyVirtualFormat, kAudioObjectPropertyScopeGlobal, AudioStreamBasicDescription())
    if f.mFormatID != kAudioFormatLinearPCM || f.mFormatFlags & kAudioFormatFlagIsFloat == 0 || f.mBitsPerChannel != 32 {
      fail("\(name(d)): stream format is not 32-bit float PCM (id \(fourcc(f.mFormatID)), flags \(f.mFormatFlags), bits \(f.mBitsPerChannel))")
    }
  }
}
// What Core Audio reports for the device's own delay, in frames. For Bluetooth this cannot include the radio
// link or the headset's decoder buffer; the measurement includes them.
func reported(_ d: AudioObjectID, _ scope: AudioObjectPropertyScope) -> [String: Any] {
  let rate: Float64 = prop(d, kAudioDevicePropertyNominalSampleRate, kAudioObjectPropertyScopeGlobal, Float64(0))
  var streamLat: UInt32 = 0
  var a = addr(kAudioDevicePropertyStreams, scope); var size: UInt32 = 0
  if AudioObjectGetPropertyDataSize(d, &a, 0, nil, &size) == noErr, size >= 4 {
    var ss = [AudioStreamID](repeating: 0, count: Int(size) / 4); AudioObjectGetPropertyData(d, &a, 0, nil, &size, &ss)
    streamLat = prop(ss[0], kAudioStreamPropertyLatency, kAudioObjectPropertyScopeGlobal, UInt32(0))
  }
  let lat: UInt32 = prop(d, kAudioDevicePropertyLatency, scope, UInt32(0))
  let safety: UInt32 = prop(d, kAudioDevicePropertySafetyOffset, scope, UInt32(0))
  let buf: UInt32 = prop(d, kAudioDevicePropertyBufferFrameSize, scope, UInt32(0))
  let total = Double(lat + safety + buf + streamLat)
  return ["name": name(d), "transport": fourcc(prop(d, kAudioDevicePropertyTransportType, kAudioObjectPropertyScopeGlobal, UInt32(0))),
          "rate": rate, "device_latency_frames": lat, "safety_offset_frames": safety, "buffer_frames": buf,
          "stream_latency_frames": streamLat, "reported_total_ms": rate > 0 ? (total / rate * 1e5).rounded() / 100 : 0]
}

// MARK: arguments
let argv = Array(CommandLine.arguments.dropFirst())
func opt(_ k: String) -> String? { argv.firstIndex(of: k).flatMap { $0 + 1 < argv.count ? argv[$0 + 1] : nil } }
func emit(_ o: [String: Any]) {
  print(String(data: try! JSONSerialization.data(withJSONObject: o, options: [.sortedKeys]), encoding: .utf8)!); fflush(stdout)
}
if argv.contains("--list") {
  for d in allDevices() {
    emit(["name": name(d), "transport": fourcc(prop(d, kAudioDevicePropertyTransportType, kAudioObjectPropertyScopeGlobal, UInt32(0))),
          "in_ch": channels(d, kAudioObjectPropertyScopeInput), "out_ch": channels(d, kAudioObjectPropertyScopeOutput),
          "rate": prop(d, kAudioDevicePropertyNominalSampleRate, kAudioObjectPropertyScopeGlobal, Float64(0))])
  }
  exit(0)
}
guard let outName = opt("--out") else { fail("usage: latency --list | latency --out <name> [--in <name>] [--label L] [--count N] [--interval S] [--min-latency S] [--max-latency S] [--amp A] [--warmup S] [--in-channel C] [--wav path]") }
let label = opt("--label") ?? outName
let count = Int(opt("--count") ?? "40")!
let interval = Double(opt("--interval") ?? "0.5")!
let minLat = Double(opt("--min-latency") ?? "0")!
let maxLat = Double(opt("--max-latency") ?? "0.38")!
let amp = Float(opt("--amp") ?? "0.3")!
let warmup = Double(opt("--warmup") ?? "3.0")!
let inChannel = Int(opt("--in-channel") ?? "0")!
let wavPath = opt("--wav")

// MARK: test signal
// Linear chirp 2-8 kHz over 50 ms with 5 ms raised-cosine edges. Above 2 kHz avoids the bass (Crusher) drivers;
// the sweep makes the cross-correlation peak sharp. Defined in continuous time, so the output and the template
// match at any sample rate.
let chirpDur = 0.050, f0 = 2000.0, f1 = 8000.0, edge = 0.005
func chirp(_ t: Double) -> Float {
  guard t >= 0, t < chirpDur else { return 0 }
  var w = 1.0
  if t < edge { w = 0.5 - 0.5 * cos(.pi * t / edge) } else if t > chirpDur - edge { w = 0.5 - 0.5 * cos(.pi * (chirpDur - t) / edge) }
  return Float(w * sin(2 * .pi * (f0 * t + (f1 - f0) * t * t / (2 * chirpDur))))
}
// If the true latency lies in the window, the previous and next chirps arrive outside it only when this holds.
guard minLat >= 0, maxLat > minLat else { fail("need 0 <= --min-latency < --max-latency") }
guard interval > maxLat - minLat + chirpDur + 0.05 else { fail("--interval must exceed (--max-latency - --min-latency) + 0.1 s, or one window holds two chirps") }

// MARK: devices
let outDev = find(outName, kAudioObjectPropertyScopeOutput)
let inDev = opt("--in").map { find($0, kAudioObjectPropertyScopeInput) }
  ?? prop(AudioObjectID(kAudioObjectSystemObject), kAudioHardwarePropertyDefaultInputDevice, kAudioObjectPropertyScopeGlobal, AudioObjectID(0))
guard channels(inDev, kAudioObjectPropertyScopeInput) > inChannel else { fail("input \(name(inDev)) has no channel \(inChannel)") }
checkFloat(outDev, kAudioObjectPropertyScopeOutput); checkFloat(inDev, kAudioObjectPropertyScopeInput)
let outRate: Float64 = prop(outDev, kAudioDevicePropertyNominalSampleRate, kAudioObjectPropertyScopeGlobal, Float64(0))
let inRate: Float64 = prop(inDev, kAudioDevicePropertyNominalSampleRate, kAudioObjectPropertyScopeGlobal, Float64(0))
guard outRate > 0, inRate > 0 else { fail("could not read sample rates (out \(outRate), in \(inRate))") }

// MARK: host time
var tb = mach_timebase_info_data_t(); mach_timebase_info(&tb)
let secPerTick = Double(tb.numer) / Double(tb.denom) * 1e-9
func ticks(_ s: Double) -> Double { s / secPerTick }

// MARK: shared state (preallocated; the IOProcs must not allocate)
let total = warmup + Double(count) * interval + maxLat + 1.0
let capFrames = Int(total * inRate) + Int(inRate)
let rec = UnsafeMutablePointer<Float>.allocate(capacity: capFrames); rec.initialize(repeating: 0, count: capFrames)
// One anchor per input callback: (index of its first frame in rec, host time of that frame, host ticks per frame).
struct Anchor { var idx: Int; var host: Double; var tpf: Double }
let capAnchors = capFrames / 16 + 1024
let anchors = UnsafeMutablePointer<Anchor>.allocate(capacity: capAnchors)
var recCount = 0, anchorCount = 0
var startHost = 0.0   // host time of chirp 0; set before the output device starts

let inTpf = ticks(1 / inRate), outTpf = ticks(1 / outRate)
var inProc: AudioDeviceIOProcID? = nil, outProc: AudioDeviceIOProcID? = nil

let inStatus = AudioDeviceCreateIOProcIDWithBlock(&inProc, inDev, nil) { _, inData, inTime, _, _ in
  let t = inTime.pointee
  guard t.mFlags.contains(.hostTimeValid) else { return }
  let tpf = t.mFlags.contains(.rateScalarValid) && t.mRateScalar > 0 ? inTpf * t.mRateScalar : inTpf
  // Find the wanted channel across the (possibly non-interleaved) buffers.
  var ch = inChannel
  for b in UnsafeMutableAudioBufferListPointer(UnsafeMutablePointer(mutating: inData)) {
    let nc = Int(b.mNumberChannels)
    if ch >= nc { ch -= nc; continue }
    guard let p = b.mData?.assumingMemoryBound(to: Float.self) else { return }
    let frames = Int(b.mDataByteSize) / 4 / nc
    let n = min(frames, capFrames - recCount)
    if n <= 0 || anchorCount >= capAnchors { return }
    anchors[anchorCount] = Anchor(idx: recCount, host: Double(t.mHostTime), tpf: tpf); anchorCount += 1
    for i in 0..<n { rec[recCount + i] = p[i * nc + ch] }
    recCount += n
    return
  }
}
let outStatus = AudioDeviceCreateIOProcIDWithBlock(&outProc, outDev, nil) { _, _, _, outData, outTime in
  let t = outTime.pointee
  let bl = UnsafeMutableAudioBufferListPointer(outData)
  guard t.mFlags.contains(.hostTimeValid), startHost > 0 else {
    for b in bl { if let p = b.mData { memset(p, 0, Int(b.mDataByteSize)) } }; return
  }
  let tpf = t.mFlags.contains(.rateScalarValid) && t.mRateScalar > 0 ? outTpf * t.mRateScalar : outTpf
  for b in bl {
    guard let p = b.mData?.assumingMemoryBound(to: Float.self) else { continue }
    let nc = Int(b.mNumberChannels), frames = Int(b.mDataByteSize) / 4 / max(nc, 1)
    for i in 0..<frames {
      // Seconds since chirp 0 for the frame that will be presented at this host time.
      let s = (Double(t.mHostTime) + Double(i) * tpf - startHost) * secPerTick
      var v: Float = 0
      if s >= 0 {
        let k = Int(s / interval)
        if k < count { v = amp * chirp(s - Double(k) * interval) }
      }
      for c in 0..<nc { p[i * nc + c] = v }
    }
  }
}
guard inStatus == noErr, outStatus == noErr, let inP = inProc, let outP = outProc else {
  fail("AudioDeviceCreateIOProcIDWithBlock failed (in \(inStatus), out \(outStatus))")
}

emit(["kind": "setup", "label": label, "out": reported(outDev, kAudioObjectPropertyScopeOutput), "in": reported(inDev, kAudioObjectPropertyScopeInput),
      "in_channel": inChannel, "count": count, "interval_s": interval, "window_s": [minLat, maxLat], "amp": Double(amp),
      "chirp": "linear \(Int(f0))-\(Int(f1)) Hz, \(Int(chirpDur * 1000)) ms"])

// MARK: run
startHost = Double(mach_absolute_time()) + ticks(warmup)
var st = AudioDeviceStart(inDev, inP); guard st == noErr else { fail("start input failed: \(st) (microphone grant missing? run through ble.sh)") }
st = AudioDeviceStart(outDev, outP); guard st == noErr else { fail("start output failed: \(st)") }
let endHost = startHost + ticks(Double(count) * interval + maxLat + 0.3)
while Double(mach_absolute_time()) < endHost { Thread.sleep(forTimeInterval: 0.1) }
AudioDeviceStop(outDev, outP); AudioDeviceStop(inDev, inP)
AudioDeviceDestroyIOProcID(outDev, outP); AudioDeviceDestroyIOProcID(inDev, inP)
guard anchorCount > 0 else { fail("no input was recorded (microphone grant missing, or the input device did not run)") }
// An input volume of 0 (or a denied grant) gives exact zeros, which would show only as every chirp failing.
var recMax: Float = 0; vDSP_maxmgv(rec, 1, &recMax, vDSP_Length(recCount))
if recMax == 0 {
  var vol = "unknown"
  for el in [kAudioObjectPropertyElementMain, 1] {
    var a = AudioObjectPropertyAddress(mSelector: kAudioDevicePropertyVolumeScalar, mScope: kAudioObjectPropertyScopeInput, mElement: el)
    var v: Float32 = 0; var size = UInt32(4)
    if AudioObjectHasProperty(inDev, &a), AudioObjectGetPropertyData(inDev, &a, 0, nil, &size, &v) == noErr { vol = "\(v)"; break }
  }
  fail("input \(name(inDev)) recorded only zeros; its input volume is \(vol). Raise the input volume, or check the microphone grant")
}

// MARK: analysis
func hostOf(_ idx: Double) -> Double {
  var lo = 0, hi = anchorCount - 1
  while lo < hi { let m = (lo + hi + 1) / 2; if Double(anchors[m].idx) <= idx { lo = m } else { hi = m - 1 } }
  let a = anchors[lo]; return a.host + (idx - Double(a.idx)) * a.tpf
}
func idxOf(_ host: Double) -> Double {
  var lo = 0, hi = anchorCount - 1
  while lo < hi { let m = (lo + hi + 1) / 2; if anchors[m].host <= host { lo = m } else { hi = m - 1 } }
  let a = anchors[lo]; return Double(a.idx) + (host - a.host) / a.tpf
}
let tplLen = Int(chirpDur * inRate)
let tpl = (0..<tplLen).map { chirp(Double($0) / inRate) }
let winLen = Int((maxLat - minLat) * inRate)   // candidate arrival offsets min-latency ..< max-latency
var lats: [Double] = []
for k in 0..<count {
  let emitHost = startHost + ticks(Double(k) * interval)
  let s0 = Int(idxOf(emitHost + ticks(minLat)).rounded(.down))
  guard s0 >= 0, s0 + winLen + tplLen <= recCount else { emit(["kind": "chirp", "i": k, "ok": false, "why": "window outside recording"]); continue }
  var r = [Float](repeating: 0, count: winLen)
  vDSP_conv(rec + s0, 1, tpl, 1, &r, 1, vDSP_Length(winLen), vDSP_Length(tplLen))
  var ab = r.map { abs($0) }
  var peak: Float = 0; var pi: vDSP_Length = 0
  vDSP_maxvi(ab, 1, &peak, &pi, vDSP_Length(winLen))
  var rms: Float = 0; vDSP_rmsqv(ab, 1, &rms, vDSP_Length(winLen))
  // Quality: peak against the second-highest peak more than 2 ms away (echoes, noise). Below 2 the pick is unsafe.
  let guardN = Int(0.002 * inRate)
  for j in max(0, Int(pi) - guardN)..<min(winLen, Int(pi) + guardN) { ab[j] = 0 }
  var second: Float = 0; vDSP_maxv(ab, 1, &second, vDSP_Length(winLen))
  // Parabolic interpolation around the peak for a sub-sample position.
  var frac = 0.0
  let i = Int(pi)
  if i > 0 && i < winLen - 1 {
    let a = Double(abs(r[i - 1])), b = Double(abs(r[i])), c = Double(abs(r[i + 1]))
    let d = a - 2 * b + c; if d != 0 { frac = 0.5 * (a - c) / d }
  }
  let arrivalHost = hostOf(Double(s0) + Double(i) + frac)
  let ms = (arrivalHost - emitHost) * secPerTick * 1000
  let q = second > 0 ? Double(peak / second) : 99
  // Also require the peak to stand well above the window's average correlation level (silence or noise only).
  let ok = q >= 2 && peak > 4 * rms && i < winLen - 1
  if ok { lats.append(ms) }
  emit(["kind": "chirp", "i": k, "ok": ok, "latency_ms": (ms * 100).rounded() / 100, "peak_ratio": (q * 100).rounded() / 100,
        "peak_level": Double(peak) / Double(tplLen)])
}
func pct(_ v: [Double], _ p: Double) -> Double { let s = v.sorted(); return s[min(s.count - 1, Int((Double(s.count - 1) * p).rounded()))] }
var summary: [String: Any] = ["kind": "summary", "label": label, "out": name(outDev), "in": name(inDev), "n_ok": lats.count, "n": count]
if !lats.isEmpty {
  for (k, p) in [("min", 0.0), ("p10", 0.1), ("median", 0.5), ("p90", 0.9), ("max", 1.0)] { summary[k + "_ms"] = (pct(lats, p) * 100).rounded() / 100 }
}
emit(summary)

// MARK: optional raw recording (mono float32 WAV) for checking picks by eye
if let w = wavPath {
  var d = Data()
  func u32(_ v: UInt32) { withUnsafeBytes(of: v.littleEndian) { d.append(contentsOf: $0) } }
  func u16(_ v: UInt16) { withUnsafeBytes(of: v.littleEndian) { d.append(contentsOf: $0) } }
  let bytes = UInt32(recCount * 4)
  d.append("RIFF".data(using: .ascii)!); u32(36 + bytes); d.append("WAVEfmt ".data(using: .ascii)!)
  u32(16); u16(3); u16(1); u32(UInt32(inRate)); u32(UInt32(inRate) * 4); u16(4); u16(32)
  d.append("data".data(using: .ascii)!); u32(bytes); d.append(Data(bytes: rec, count: recCount * 4))
  do { try d.write(to: URL(fileURLWithPath: w)) } catch { fail("could not write \(w): \(error)") }
}
exit(lats.isEmpty ? 2 : 0)
