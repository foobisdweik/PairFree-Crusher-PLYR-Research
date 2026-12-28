// tap_latency: measure a phone's (or any device's) audio latency by tapping its screen next to a microphone.
// Each tap makes a short fingernail click (at the touch) and, a little later, a sound from the headset earcup
// (the app's reply). The mic hears both. The gap between the click and the sound is the device's touch-to-sound
// delay. Touch-screen and app delay are in every run, so measure a wired run (cable to the aux jack) and a
// Bluetooth run with the same app, then subtract: Bluetooth latency = Bluetooth gap - wired gap.
// Method: high-pass the recording, take a 0.5 ms RMS envelope, and find onsets where the envelope rises
// --thresh times above the noise floor (the median envelope). An onset re-arms after the envelope stays
// below a lower level for 8 ms. A tap is an onset with no earlier onset within --quiet seconds, paired with
// the next onset that comes --min-gap to --max-gap seconds later. Onset time is the 0.5 ms block where the
// envelope first crosses the threshold, so a slow attack (a piano) reads later than a sharp one (a drum).
// Tap at most once per 1.5 s: a faster rate puts one tap's sound too near the next tap's click.
// ble.sh prints stdout only when the tool exits, so there is no live feedback: start tapping about 3 s after
// you press Enter (the first --warmup seconds are ignored), then tap until --duration ends.
// Needs the microphone grant, so run it through ble.sh.
// Usage: tap_latency [--in <name>] [--label L] [--duration S] [--warmup S] [--hp Hz] [--thresh X]
//                    [--min-gap S] [--max-gap S] [--quiet S] [--in-channel C] [--wav out.wav] [--verbose]
//        tap_latency --analyze recording.wav [same analysis options]   (mono float32 or 16-bit WAV)
import CoreAudio
import Darwin
import Foundation

func fail(_ s: String) -> Never { FileHandle.standardError.write((s + "\n").data(using: .utf8)!); exit(1) }
let argv = Array(CommandLine.arguments.dropFirst())
func opt(_ k: String) -> String? { argv.firstIndex(of: k).flatMap { $0 + 1 < argv.count ? argv[$0 + 1] : nil } }
func emit(_ o: [String: Any]) {
  print(String(data: try! JSONSerialization.data(withJSONObject: o, options: [.sortedKeys]), encoding: .utf8)!); fflush(stdout)
}
func num(_ k: String, _ def: String) -> Double { guard let v = Double(opt(k) ?? def) else { fail("bad number for \(k)") }; return v }

let label = opt("--label") ?? "taps"
let duration = num("--duration", "40"), warmup = num("--warmup", "1.0")
let hpHz = num("--hp", "500"), mult = num("--thresh", "8")
let minGap = num("--min-gap", "0.015"), maxGap = num("--max-gap", "0.8"), quiet = num("--quiet", "0.15")
let inChannel = Int(opt("--in-channel") ?? "0") ?? 0
let verbose = argv.contains("--verbose")
guard minGap >= 0, maxGap > minGap, quiet > 0, mult > 1 else { fail("need 0 <= --min-gap < --max-gap, --quiet > 0, --thresh > 1") }

// MARK: Core Audio helpers (input side only)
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
func inChannels(_ d: AudioObjectID) -> Int {
  var a = addr(kAudioDevicePropertyStreamConfiguration, kAudioObjectPropertyScopeInput)
  var size: UInt32 = 0
  guard AudioObjectGetPropertyDataSize(d, &a, 0, nil, &size) == noErr, size > 0 else { return 0 }
  let buf = UnsafeMutableRawPointer.allocate(byteCount: Int(size), alignment: 16); defer { buf.deallocate() }
  guard AudioObjectGetPropertyData(d, &a, 0, nil, &size, buf) == noErr else { return 0 }
  return UnsafeMutableAudioBufferListPointer(buf.assumingMemoryBound(to: AudioBufferList.self)).reduce(0) { $0 + Int($1.mNumberChannels) }
}
func allDevices() -> [AudioObjectID] {
  var a = addr(kAudioHardwarePropertyDevices); let sys = AudioObjectID(kAudioObjectSystemObject)
  var size: UInt32 = 0; AudioObjectGetPropertyDataSize(sys, &a, 0, nil, &size)
  var ids = [AudioObjectID](repeating: 0, count: Int(size) / 4); AudioObjectGetPropertyData(sys, &a, 0, nil, &size, &ids)
  return ids
}
func findInput(_ want: String) -> AudioObjectID {
  let cands = allDevices().filter { inChannels($0) > 0 }
  if let d = cands.first(where: { name($0) == want }) { return d }
  let subs = cands.filter { name($0).lowercased().contains(want.lowercased()) }
  if subs.count == 1 { return subs[0] }
  fail(subs.isEmpty ? "no input device matches \"\(want)\"" : "\"\(want)\" matches several devices: \(subs.map(name)); give the full name")
}

// MARK: get the samples (record, or read a WAV)
var samples: [Float] = []; var rate = 0.0; var source = ""
if let path = opt("--analyze") {
  guard let d = FileManager.default.contents(atPath: path), d.count > 44 else { fail("cannot read \(path)") }
  func u16(_ o: Int) -> Int { Int(d[o]) | Int(d[o + 1]) << 8 }
  func u32(_ o: Int) -> Int { u16(o) | u16(o + 2) << 16 }
  guard String(data: d[0..<4], encoding: .ascii) == "RIFF" else { fail("\(path) is not a RIFF WAV file") }
  var o = 12, fmt = 0, ch = 1, bits = 0, dataOff = 0, dataLen = 0
  while o + 8 <= d.count {
    let id = String(data: d[o..<o + 4], encoding: .ascii) ?? ""; let len = u32(o + 4)
    if id == "fmt " { fmt = u16(o + 8); ch = max(1, u16(o + 10)); rate = Double(u32(o + 12)); bits = u16(o + 22) }
    if id == "data" { dataOff = o + 8; dataLen = min(len, d.count - dataOff); break }
    o += 8 + len + (len & 1)
  }
  guard rate > 0, dataLen > 0, inChannel < ch else { fail("WAV has no usable data (rate \(rate), channels \(ch), channel \(inChannel))") }
  let bytes = bits / 8
  guard (fmt == 3 && bits == 32) || (fmt == 1 && bits == 16) else { fail("only float32 and 16-bit PCM WAV are supported (format \(fmt), \(bits) bits)") }
  let n = dataLen / (bytes * ch)
  samples = [Float](repeating: 0, count: n)
  d.withUnsafeBytes { raw in
    for i in 0..<n {
      let off = dataOff + (i * ch + inChannel) * bytes
      samples[i] = fmt == 3 ? raw.loadUnaligned(fromByteOffset: off, as: Float.self) : Float(raw.loadUnaligned(fromByteOffset: off, as: Int16.self)) / 32768
    }
  }
  source = path
} else {
  let dev = opt("--in").map(findInput)
    ?? prop(AudioObjectID(kAudioObjectSystemObject), kAudioHardwarePropertyDefaultInputDevice, kAudioObjectPropertyScopeGlobal, AudioObjectID(0))
  guard dev != 0, inChannels(dev) > inChannel else { fail("no input device with channel \(inChannel)") }
  // Streams must be 32-bit float, which is what macOS gives for built-in, USB and Bluetooth inputs.
  var sa = addr(kAudioDevicePropertyStreams, kAudioObjectPropertyScopeInput); var ssz: UInt32 = 0
  AudioObjectGetPropertyDataSize(dev, &sa, 0, nil, &ssz)
  var ss = [AudioStreamID](repeating: 0, count: Int(ssz) / 4); AudioObjectGetPropertyData(dev, &sa, 0, nil, &ssz, &ss)
  for s in ss {
    let f: AudioStreamBasicDescription = prop(s, kAudioStreamPropertyVirtualFormat, kAudioObjectPropertyScopeGlobal, AudioStreamBasicDescription())
    guard f.mFormatID == kAudioFormatLinearPCM, f.mFormatFlags & kAudioFormatFlagIsFloat != 0, f.mBitsPerChannel == 32 else { fail("\(name(dev)): input is not 32-bit float PCM") }
  }
  rate = prop(dev, kAudioDevicePropertyNominalSampleRate, kAudioObjectPropertyScopeGlobal, Float64(0))
  guard rate > 0 else { fail("could not read the sample rate of \(name(dev))") }
  let cap = Int((duration + warmup + 2) * rate)
  let rec = UnsafeMutablePointer<Float>.allocate(capacity: cap); rec.initialize(repeating: 0, count: cap)
  var count = 0
  var proc: AudioDeviceIOProcID? = nil
  let st0 = AudioDeviceCreateIOProcIDWithBlock(&proc, dev, nil) { _, inData, _, _, _ in
    var ch = inChannel
    for b in UnsafeMutableAudioBufferListPointer(UnsafeMutablePointer(mutating: inData)) {
      let nc = Int(b.mNumberChannels)
      if ch >= nc { ch -= nc; continue }
      guard let p = b.mData?.assumingMemoryBound(to: Float.self) else { return }
      let n = min(Int(b.mDataByteSize) / 4 / nc, cap - count)
      if n <= 0 { return }
      for i in 0..<n { rec[count + i] = p[i * nc + ch] }
      count += n
      return
    }
  }
  guard st0 == noErr, let p = proc else { fail("AudioDeviceCreateIOProcID failed: \(st0)") }
  let st1 = AudioDeviceStart(dev, p); guard st1 == noErr else { fail("start input failed: \(st1) (microphone grant missing? run through ble.sh)") }
  Thread.sleep(forTimeInterval: warmup + duration)
  AudioDeviceStop(dev, p); AudioDeviceDestroyIOProcID(dev, p)
  guard count > 0 else { fail("no input was recorded (microphone grant missing, or the device did not run)") }
  samples = Array(UnsafeBufferPointer(start: rec, count: count))
  source = name(dev)
  if (samples.max() ?? 0) == 0 && (samples.min() ?? 0) == 0 {
    fail("input \(source) recorded only zeros; check its input volume and the microphone grant")
  }
  if let w = opt("--wav") {
    var d = Data()
    func u32(_ v: UInt32) { withUnsafeBytes(of: v.littleEndian) { d.append(contentsOf: $0) } }
    func u16(_ v: UInt16) { withUnsafeBytes(of: v.littleEndian) { d.append(contentsOf: $0) } }
    let bytes = UInt32(count * 4)
    d.append("RIFF".data(using: .ascii)!); u32(36 + bytes); d.append("WAVEfmt ".data(using: .ascii)!)
    u32(16); u16(3); u16(1); u32(UInt32(rate)); u32(UInt32(rate) * 4); u16(4); u16(32)
    d.append("data".data(using: .ascii)!); u32(bytes); d.append(Data(bytes: rec, count: count * 4))
    do { try d.write(to: URL(fileURLWithPath: w)) } catch { fail("could not write \(w): \(error)") }
  }
}

// MARK: onsets
let startIdx = min(samples.count, Int(warmup * rate))
let blk = max(4, Int(rate * 0.0005))
let nb = (samples.count - startIdx) / blk
guard nb > 100 else { fail("recording too short after the \(warmup) s warm-up (\(nb) blocks)") }
let hpA = Float(1.0 / (1.0 + 2.0 * Double.pi * hpHz / rate))
var xPrev: Float = 0, yPrev: Float = 0
var env = [Float](repeating: 0, count: nb)
for b in 0..<nb {
  var s: Float = 0
  for i in 0..<blk {
    let x = samples[startIdx + b * blk + i]; let y = hpA * (yPrev + x - xPrev); xPrev = x; yPrev = y; s += y * y
  }
  env[b] = (s / Float(blk)).squareRoot()
}
let floorLvl = max(env.sorted()[nb / 2], 1e-5)
let hi = floorLvl * Float(mult), lo = floorLvl * Float(max(1.5, mult / 2.5))
let holdBlocks = Int(0.008 / (Double(blk) / rate))
struct Onset { var t: Double; var peak: Float }
var onsets: [Onset] = []
var armed = true, lowRun = 0
for b in 0..<nb {
  if armed {
    if env[b] > hi {
      let pk = env[b..<min(nb, b + 20)].max() ?? env[b]
      onsets.append(Onset(t: Double(startIdx + b * blk) / rate, peak: pk)); armed = false; lowRun = 0
    }
  } else {
    lowRun = env[b] < lo ? lowRun + 1 : 0
    if lowRun >= holdBlocks { armed = true }
  }
}

// MARK: pair each tap's click with its sound
var used = [Bool](repeating: false, count: onsets.count)
var gaps: [Double] = []
var candidates = 0
for i in 0..<onsets.count where !used[i] {
  if i > 0 && onsets[i].t - onsets[i - 1].t < quiet { continue }
  candidates += 1
  guard i + 1 < onsets.count else { continue }
  let g = onsets[i + 1].t - onsets[i].t
  guard g >= minGap, g <= maxGap else { continue }
  used[i + 1] = true
  gaps.append(g * 1000)
  emit(["kind": "tap", "i": gaps.count - 1, "click_s": (onsets[i].t * 1000).rounded() / 1000, "sound_s": (onsets[i + 1].t * 1000).rounded() / 1000,
        "gap_ms": (g * 1e5).rounded() / 100, "click_ratio": Double((onsets[i].peak / floorLvl * 10).rounded() / 10),
        "sound_ratio": Double((onsets[i + 1].peak / floorLvl * 10).rounded() / 10)])
}
if verbose { for (k, o) in onsets.enumerated() { emit(["kind": "onset", "k": k, "t_s": (o.t * 1000).rounded() / 1000, "ratio": Double((o.peak / floorLvl * 10).rounded() / 10)]) } }
func pct(_ v: [Double], _ p: Double) -> Double { let s = v.sorted(); return s[min(s.count - 1, Int((Double(s.count - 1) * p).rounded()))] }
var summary: [String: Any] = ["kind": "summary", "label": label, "source": source, "rate": rate, "seconds": Double(samples.count - startIdx) / rate,
  "noise_floor": Double(floorLvl), "threshold": Double(hi), "n_onsets": onsets.count, "n_taps": candidates, "n_paired": gaps.count]
if !gaps.isEmpty {
  for (k, p) in [("min", 0.0), ("p10", 0.1), ("median", 0.5), ("p90", 0.9), ("max", 1.0)] { summary[k + "_ms"] = (pct(gaps, p) * 100).rounded() / 100 }
}
if gaps.count < candidates { summary["note"] = "\(candidates - gaps.count) tap(s) had no sound onset \(Int(minGap * 1000))-\(Int(maxGap * 1000)) ms later; check --verbose, or lower --thresh" }
emit(summary)
exit(gaps.isEmpty ? 2 : 0)
