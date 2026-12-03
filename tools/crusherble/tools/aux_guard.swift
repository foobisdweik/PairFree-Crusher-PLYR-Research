// aux_guard: keeps the PLYR 720 aux input (3.5 mm line-in) audible after a dongle session.
// Problem: a game/chat mix ratio of 0 sets the line-in gain to -100 dB, and the headset saves the ratio
// (NVKEY F601). Skull-HQ can send that 0 over the dongle, and the mute then stays after the dongle is
// ejected (STREAM 251, 266). Ratios 10..20 all give aux 0 dB (the gain index is capped at 10), so 10 is the
// loudest aux setting that also keeps Bluetooth and dongle audio at full level.
// Rule (user choice, 2026-11-13; target changed from 10 to 20 by the user on 2026-12-01): while the headset's jack
// detect sees an aux source (byte 0x04247686 = 1), the mix must stay at the target (--ratio, default 20). At 20, aux
// is still 0 dB, and the Bluetooth/dongle side of the mix is at its lowest (dongle port 1 measured 0 %, STREAM 182).
// If GET 2C83/000B returns a ratio other than the target, or the line-in gain word 0x0423F364 is not 0 dB,
// send SET 2C82/000B with the target. This also undoes joystick and Skull-HQ mix changes
// while aux is plugged in, with or without the dongle. With no jack detected, the guard sends nothing.
// Jack detect reads 0 with some sources (an amp output, STREAM 97) and after some boom-mic plugs (STREAM 210);
// the guard then does nothing. At most 2 SETs per unchanged reading; after that it logs "gave-up" until the
// reading changes.
// Frames sent: RACE READ_ADDRESS (0x1680) and GET 2C83/000B every --interval seconds, relayed to the Master;
// and the SET above. Run through tools/crusherble/ble.sh or the LaunchAgent (needs the Bluetooth grant).
// Jack-dip freeze (2026-12-01, STREAM 342-351): a boom-mic plug makes jack detect read 0 for a few seconds, and the
// jack handler then drops the aux path and the aux vote (two audible cut-outs). NVKEY F323 = "0" (bytes 30 00) makes
// the handler ignore jack events, so the guard writes "0" while aux works (path 0x0420F43D = 1 and jack = 1).
// At start-up F323 = "0" forces the path to 0 (aux off, STREAM 347). So when the path is 0 and F323 is "0", the guard
// writes "1" (31 00, same as absent); the path then follows the jack again at the next jack event (reseat the
// aux cable or plug the mic once), and the guard freezes it again. At most 2 NVKEY writes per unchanged reading.
// Frames added: RACE 0x0A0C (NVKEY read) and 0x0A0D (NVKEY write) for F323, relayed to the Master.
// Gain tables (user choice, 2026-12-01; +800 was too loud, the user chose +600): line-in analog gain NVKEY E021 = +600 (+6.00 dB) in all 101
// entries on both chips, and digital curve NVKEY E011 = the factory curve on the Master. A firmware reset or another app
// may change them, so at connect and then every --gain-every polls the guard reads Master E021 and E011 (relayed) and
// Slave E021 (direct) and rewrites any that differ. It never creates a missing key or one with another length, and it
// refuses analog values above +600, the safe maximum on this device (STREAM 369). The headset applies new values at the next volume step. At most 2 writes per key
// per unchanged reading.
// Usage: aux_guard [--log PATH] [--interval SECONDS] [--dry-run] [--duration SECONDS] [--no-freeze] [--ratio 0..20]
//                  [--analog-gain CENTIDB (default 600, max 600)] [--no-gain] [--gain-every POLLS (default 20)]
// --dry-run logs "would-set"/"would-nv" in place of sending. --duration stops after that many seconds (testing).
// --no-freeze turns the F323 freeze and recovery off (F323 is still read and logged).
import CoreBluetooth
import Foundation

let svc = CBUUID(string: "5052494D-2DAB-0341-6972-6F6861424C45")
let txU = "43484152-2DAB-3241-6972-6F6861424C45", rxU = "43484152-2DAB-3141-6972-6F6861424C45"
let plyrName = "BLE-CRUSHER PLYR 720"

var safeRatio: UInt8 = 20
var analogGain: Int32 = 600, enforceGain = true, gainEvery = 20
var logPath: String? = nil, interval = 3.0, dryRun = false, duration: Double? = nil, freeze = true
var it = CommandLine.arguments.dropFirst().makeIterator()
while let a = it.next() {
  switch a {
  case "--log": logPath = (it.next()! as NSString).expandingTildeInPath
  case "--interval": interval = max(1, Double(it.next()!)!)
  case "--dry-run": dryRun = true
  case "--duration": duration = Double(it.next()!)!
  case "--no-freeze": freeze = false
  case "--analog-gain": guard let g = Int32(it.next() ?? ""), g >= -10000, g <= 600 else { FileHandle.standardError.write("--analog-gain needs -10000..600\n".data(using: .utf8)!); exit(64) }; analogGain = g
  case "--no-gain": enforceGain = false
  case "--gain-every": gainEvery = max(1, Int(it.next() ?? "") ?? 20)
  // Below 10 the line-in gain itself drops (index min(ratio, 10)), so only 10..20 keep aux at 0 dB.
  // 0..9 are allowed on request (user, 2026-12-01); 0 mutes aux (-100 dB).
  case "--ratio": guard let r = UInt8(it.next() ?? ""), (0...20).contains(r) else { FileHandle.standardError.write("--ratio needs 0..20\n".data(using: .utf8)!); exit(64) }; safeRatio = r
  default: FileHandle.standardError.write("unknown arg \(a)\n".data(using: .utf8)!); exit(64)
  }
}

let iso = ISO8601DateFormatter(); iso.formatOptions = [.withInternetDateTime]; iso.timeZone = .current
var logFile: FileHandle? = nil
if let p = logPath {
  if !FileManager.default.fileExists(atPath: p) { FileManager.default.createFile(atPath: p, contents: nil) }
  logFile = FileHandle(forWritingAtPath: p); logFile?.seekToEndOfFile()
}
func emit(_ o: [String: Any]) {
  var r = o; r["time"] = iso.string(from: Date())
  let line = String(data: try! JSONSerialization.data(withJSONObject: r, options: [.sortedKeys]), encoding: .utf8)! + "\n"
  FileHandle.standardOutput.write(line.data(using: .utf8)!); logFile?.write(line.data(using: .utf8)!)
}

func hex(_ b: [UInt8]) -> String { b.map { String(format: "%02x", $0) }.joined() }
// The BLE link ends on the Slave; relay id 0x0200 forwards the inner RACE frame to the Master.
// Lengths are u16: a whole E021 write is a 414-byte inner frame (STREAM 282).
func le16(_ v: Int) -> [UInt8] { [UInt8(v & 255), UInt8((v >> 8) & 255)] }
func relay(_ inner: [UInt8]) -> [UInt8] { [5, 0x5a] + le16(4 + inner.count) + [1, 0x0d, 0, 2] + inner }
// direct = the frame goes to the Slave (the chip the BLE link ends on) without the relay.
struct Req { let key: String; let frame: [UInt8]; let id: UInt16; let addr: [UInt8]?; var nv: UInt16? = nil; var direct = false }
func race(_ cmd: Int, _ payload: [UInt8]) -> [UInt8] { [5, 0x5a] + le16(2 + payload.count) + le16(cmd) + payload }
func nvRead(_ key: String, _ id: Int, slave: Bool) -> Req {
  let f = race(0x0A0C, le16(id) + [0, 1])
  return Req(key: key, frame: slave ? f : relay(f), id: 0x0a0c, addr: nil, nv: UInt16(id), direct: slave)
}
func nvWrite(_ id: Int, _ data: [UInt8], slave: Bool) -> Req {
  let f = race(0x0A0D, le16(id) + data)
  return Req(key: "nv", frame: slave ? f : relay(f), id: 0x0a0d, addr: nil, nv: UInt16(id), direct: slave)
}
func unhex(_ s: String) -> [UInt8] { stride(from: 0, to: s.count, by: 2).map { i in UInt8(s.dropFirst(i).prefix(2), radix: 16)! } }
// Factory Master E011 (204 bytes: u16 count 101 + 101 x i16, 0.01 dB), read 2026-12-01 (write-7/tables-now.jsonl).
let factoryE011 = unhex("650020d1f4e826e958e98ae9bce920ea52ea84eab6eae8ea4ceb7eebb0ebe2eb14ec78ecaaecdcec0eed40eda4edd6ed08ee3aee6ceed0ee02ef34ef66ef98effcef2ef060f092f0c4f028f15af18cf1bef1f0f154f286f2b8f2eaf21cf380f3b2f3e4f316f448f4acf4def410f542f574f5d8f50af63cf66ef6a0f604f736f768f79af7ccf730f862f894f8c6f8f8f85cf98ef9c0f9f2f924fa88fabafaecfa1efb50fbb4fbe6fb18fc4afc7cfce0fc12fd44fd76fda8fd0cfe3efe70fea2fed4fe38ff6aff9cffceff0000")
var wantE021: [UInt8] { le16(101) + (0..<101).flatMap { _ in (0..<4).map { k in UInt8((UInt32(bitPattern: analogGain) >> (8 * UInt32(k))) & 255) } } }
let gainReqs = [nvRead("e021m", 0xE021, slave: false), nvRead("e021s", 0xE021, slave: true), nvRead("e011m", 0xE011, slave: false)]
func readReq(_ key: String, _ a: UInt32) -> Req {
  let ab = [UInt8(a & 255), UInt8((a >> 8) & 255), UInt8((a >> 16) & 255), UInt8(a >> 24)]
  return Req(key: key, frame: relay([5, 0x5a, 8, 0, 0x80, 0x16, 0, 0] + ab), id: 0x1680, addr: ab)
}
let pollReqs = [
  Req(key: "ratio", frame: relay([5, 0x5a, 4, 0, 0x83, 0x2c, 0x0b, 0]), id: 0x2c83, addr: nil),
  readReq("gain", 0x0423F364),   // line-in gain word, i16 in 0.01 dB (low half)
  readReq("ull", 0x04247C1C),    // byte +1 = ULL (dongle) link flag; logged only
  readReq("jack", 0x04247684),   // byte +2 = aux jack detect (1 = source seen)
  readReq("path", 0x0420F43C),   // byte +1 = aux path 0x0420F43D (1 = aux route on)
  Req(key: "f323", frame: relay([5, 0x5a, 6, 0, 0x0c, 0x0a, 0x23, 0xf3, 0, 1]), id: 0x0a0c, addr: nil, nv: 0xf323),
]
func nvWriteReq(_ text: UInt8) -> Req {   // F323 = one decimal digit + NUL, the format fn:082454BC saves
  Req(key: "nv", frame: relay([5, 0x5a, 6, 0, 0x0d, 0x0a, 0x23, 0xf3, text, 0]), id: 0x0a0d, addr: nil, nv: 0xf323)
}
let setReq = Req(key: "set", frame: relay([5, 0x5a, 5, 0, 0x82, 0x2c, 0x0b, 0, safeRatio]), id: 0x2c82, addr: nil)

final class Guard: NSObject, CBCentralManagerDelegate, CBPeripheralDelegate {
  var c: CBCentralManager!; var p: CBPeripheral?; var tx: CBCharacteristic?; var rxBuf: [UInt8] = []
  var queue: [Req] = [], pending: Req?, pendingSince = Date(), reading: [String: [UInt8]] = [:]
  var ready = false, scanning = false
  var attempts = 0, gaveUp = false
  var last: (ratio: Int, gain: Int, ull: Int, jack: Int, path: Int, f323: String)? = nil
  var nvAttempts = 0, nvGaveUp = false
  var pollCount = 0, gainTries: [String: Int] = [:], gainSeen: [String: String] = [:]
  var lastGainBytes: [String: [UInt8]] = [:]

  func centralManagerDidUpdateState(_ cm: CBCentralManager) {
    if cm.state == .unauthorized { emit(["kind": "error", "msg": "bluetooth not authorized"]); exit(1) }
    if cm.state == .poweredOn { emit(["kind": "start", "dry_run": dryRun, "interval": interval]); connect() }
    else { emit(["kind": "bluetooth-state", "state": cm.state.rawValue]); drop() }
  }
  func connect() {
    guard c.state == .poweredOn, p == nil else { return }
    let ps = c.retrieveConnectedPeripherals(withServices: [svc]).filter { $0.name == plyrName }
    if let pp = ps.first { use(pp); return }
    // No open LE link: scan for the headset's advertisement; if none in 15 s, try again 30 s later.
    scanning = true; c.scanForPeripherals(withServices: [svc], options: nil)
    DispatchQueue.main.asyncAfter(deadline: .now() + 15) {
      guard self.scanning else { return }
      self.c.stopScan(); self.scanning = false
      DispatchQueue.main.asyncAfter(deadline: .now() + 30) { self.connect() }
    }
  }
  func use(_ pp: CBPeripheral) { p = pp; pp.delegate = self; c.connect(pp, options: nil) }
  func centralManager(_ cm: CBCentralManager, didDiscover pp: CBPeripheral, advertisementData a: [String: Any], rssi r: NSNumber) {
    guard p == nil, (a[CBAdvertisementDataLocalNameKey] as? String ?? pp.name) == plyrName else { return }
    cm.stopScan(); scanning = false; use(pp)
  }
  func centralManager(_ cm: CBCentralManager, didConnect pp: CBPeripheral) { pp.discoverServices([svc]) }
  func centralManager(_ cm: CBCentralManager, didFailToConnect pp: CBPeripheral, error: Error?) { drop() }
  func centralManager(_ cm: CBCentralManager, didDisconnectPeripheral pp: CBPeripheral, error: Error?) { drop() }
  func drop() {
    if p != nil || ready { emit(["kind": "disconnected"]) }
    p = nil; tx = nil; ready = false; pending = nil; queue = []; rxBuf = []; last = nil
    attempts = 0; gaveUp = false; nvAttempts = 0; nvGaveUp = false; pollCount = 0
    DispatchQueue.main.asyncAfter(deadline: .now() + 10) { self.connect() }
  }
  func peripheral(_ pp: CBPeripheral, didDiscoverServices e: Error?) { if let s = pp.services?.first { pp.discoverCharacteristics(nil, for: s) } }
  func peripheral(_ pp: CBPeripheral, didDiscoverCharacteristicsFor s: CBService, error: Error?) {
    tx = s.characteristics?.first { $0.uuid.uuidString == txU }
    if let r = s.characteristics?.first(where: { $0.uuid.uuidString == rxU }) { pp.setNotifyValue(true, for: r) }
    // Another process may have turned notifications on already, so start after 1 s in any case.
    DispatchQueue.main.asyncAfter(deadline: .now() + 1) {
      guard self.tx != nil, !self.ready else { return }
      self.ready = true; emit(["kind": "connected"]); self.poll()
    }
  }
  func poll() {
    guard ready else { return }
    reading = [:]; queue = pollReqs
    if enforceGain && pollCount % gainEvery == 0 { queue += gainReqs }
    pollCount += 1; pump()
  }
  func pump() {
    guard pending == nil, let pp = p, let t = tx else { return }
    if queue.isEmpty { return }
    let r = queue.removeFirst(); pending = r; pendingSince = Date()
    pp.writeValue(Data(r.frame), for: t, type: .withResponse)
  }
  func tick() {
    guard let r = pending, Date().timeIntervalSince(pendingSince) > 2 else { return }
    emit(["kind": "timeout", "key": r.key]); pending = nil
    if r.key == "set" || r.key == "nv" { schedulePoll() } else { queue = []; schedulePoll() }   // drop this incomplete cycle
  }
  func schedulePoll() { DispatchQueue.main.asyncAfter(deadline: .now() + interval) { self.poll() } }

  func peripheral(_ pp: CBPeripheral, didUpdateValueFor ch: CBCharacteristic, error: Error?) {
    rxBuf += [UInt8](ch.value ?? Data())
    // Split the stream into RACE frames: 05 <type> <len u16 LE> <len bytes>.
    while rxBuf.count >= 4 {
      guard rxBuf[0] == 5 else { rxBuf.removeFirst(); continue }
      let n = Int(rxBuf[2]) | Int(rxBuf[3]) << 8
      guard rxBuf.count >= 4 + n else { break }
      let f = Array(rxBuf[0..<(4 + n)]); rxBuf.removeFirst(4 + n); handle(f)
    }
  }
  // A relay reply is 05 5D .. 01 0D 00 02 + inner 05 5B frame. Other frames (relay acks, notifications,
  // replies to other processes on the same link) are ignored.
  func handle(_ f: [UInt8]) {
    guard let r = pending else { return }
    let inner: [UInt8]
    if r.direct { inner = f }
    else {
      guard f.count > 14, f[1] == 0x5d, f[4] == 1, f[5] == 0x0d, f[6] == 0, f[7] == 2 else { return }
      inner = Array(f[8...])
    }
    guard inner.count >= 7, inner[1] == 0x5b, (UInt16(inner[4]) | UInt16(inner[5]) << 8) == r.id else { return }
    if let a = r.addr {
      guard inner.count >= 17, Array(inner[9..<13]) == a else { return }
      reading[r.key] = Array(inner[13..<17])
    } else if let k = r.nv {
      // NVKEY replies: status, key id u16, then (read only) length u16 and data.
      guard inner.count >= 9, (UInt16(inner[7]) | UInt16(inner[8]) << 8) == k else { return }
      reading[r.key] = Array(inner[6...])
    } else {
      // Both non-address requests (GET 2C83 and SET 2C82) use config 000B, and the reply carries the config id
      // after the status byte. Another process on the same link may poll other 2C83 configs, and every client
      // receives those replies. Without this check, a 000C reply (value 0) was read as ratio 0 (run mic-aux-1).
      guard inner.count >= 9, inner[7] == 0x0b, inner[8] == 0 else { return }
      reading[r.key] = Array(inner[6...])
    }
    pending = nil
    if r.key == "set" {
      let st = Int(inner[6])
      emit(["kind": "set-reply", "status": st, "hex": hex(inner)]); schedulePoll(); return
    }
    if r.key == "nv" {
      emit(["kind": "nv-reply", "status": Int(inner[6]), "hex": hex(inner)]); schedulePoll(); return
    }
    if queue.isEmpty { evaluate() } else { pump() }
  }

  // Returns a write for the first gain table that differs from its target, or nil. Logs each table's state once
  // per change. Skips a table whose read failed or whose length differs (never creates or resizes a key).
  func gainFix() -> Req? {
    guard enforceGain else { return nil }
    for (key, id, slave, want) in [("e021m", 0xE021, false, wantE021), ("e021s", 0xE021, true, wantE021), ("e011m", 0xE011, false, factoryE011)] {
      guard let b = reading[key] else { continue }
      guard b.count >= 5, b[0] == 0 else { log(key, "read-status-\(b.first.map(String.init) ?? "missing")"); continue }
      let d = Array(b[5...])
      let reportedLength = Int(b[3]) | Int(b[4]) << 8
      guard d.count == want.count, reportedLength == d.count else {
        log(key, "unexpected-length-\(reportedLength)-\(d.count)-expected-\(want.count)")
        continue
      }
      guard d.prefix(2) == want.prefix(2) else { log(key, "unexpected-entry-count"); continue }
      if lastGainBytes[key] != d {
        lastGainBytes[key] = d
        gainTries[key] = 0
      }
      if d == want { log(key, "ok"); gainTries[key] = 0; continue }
      if gainTries[key, default: 0] >= 2 { log(key, "gave-up"); continue }
      log(key, "differs:" + String(hex(d).prefix(24)))
      gainTries[key, default: 0] += 1
      if dryRun { emit(["kind": "would-gain", "table": key]); continue }
      emit(["kind": "gain-write", "table": key, "attempt": gainTries[key]!, "before_prefix": String(hex(d).prefix(24))])
      return nvWrite(id, want, slave: slave)
    }
    return nil
  }
  func log(_ key: String, _ state: String) {
    if gainSeen[key] == state { return }
    gainSeen[key] = state; emit(["kind": "gain-state", "table": key, "state": state])
  }

  func evaluate() {
    guard let rt = reading["ratio"], rt.count >= 4, rt[0] == 0, let g = reading["gain"], let u = reading["ull"],
          let j = reading["jack"], let pa = reading["path"], let nv = reading["f323"] else {
      emit(["kind": "bad-reading", "raw": reading.mapValues { hex($0) }]); schedulePoll(); return
    }
    let ratio = Int(rt[rt.count - 1]), gain = Int(Int16(bitPattern: UInt16(g[0]) | UInt16(g[1]) << 8))
    let ull = Int(u[1]), jack = Int(j[2]), path = Int(pa[1])
    // F323 as the firmware sees it: "absent" (read status != 0), or its text up to the NUL, parsed like strtol.
    var f323 = "absent"
    if nv[0] == 0, nv.count >= 5 { f323 = String(decoding: nv[5...].prefix { $0 != 0 }, as: UTF8.self) }
    let frozen = f323 != "absent" && (Int(f323.prefix { $0.isNumber }) ?? 0) == 0
    if last == nil || last! != (ratio, gain, ull, jack, path, f323) {
      emit(["kind": "state", "ratio": ratio, "line_in_gain": gain, "dongle_link": ull, "aux_jack": jack,
            "aux_path": path, "f323": f323])
      // A new reading earns new attempts; an unchanged one after 2 writes does not.
      if let l = last, (l.ratio, l.gain) != (ratio, gain) { attempts = 0; gaveUp = false }
      if let l = last, (l.jack, l.path, l.f323) != (jack, path, f323) { nvAttempts = 0; nvGaveUp = false }
      last = (ratio, gain, ull, jack, path, f323)
    }
    // Freeze while aux works; unfreeze when start-up (or the aux key) left the path at 0 with F323 = "0".
    var nvTo: UInt8? = nil, why = ""
    if freeze && path == 1 && jack == 1 && !frozen { nvTo = 0x30; why = "freeze" }
    if freeze && path == 0 && frozen { nvTo = 0x31; why = "unfreeze; reseat the aux cable or plug the mic once" }
    if let to = nvTo {
      if nvAttempts >= 2 {
        if !nvGaveUp { emit(["kind": "nv-gave-up", "why": why, "f323": f323]); nvGaveUp = true }
      } else {
        nvAttempts += 1
        if dryRun { emit(["kind": "would-nv", "why": why, "f323_to": String(UnicodeScalar(to))]) }
        else {
          emit(["kind": "nv", "why": why, "f323": f323, "f323_to": String(UnicodeScalar(to)), "attempt": nvAttempts])
          queue = [nvWriteReq(to)]; pump(); return
        }
      }
    }
    if let w = gainFix() { queue = [w]; pump(); return }
    // Below 10 the target itself lowers the line-in gain, so only the ratio is checked there.
    let deviates = ratio != Int(safeRatio) || (safeRatio >= 10 && gain != 0)
    if jack == 0 || !deviates { attempts = 0; gaveUp = false; schedulePoll(); return }
    if attempts >= 2 {
      if !gaveUp { emit(["kind": "gave-up", "ratio": ratio, "line_in_gain": gain]); gaveUp = true }
      schedulePoll(); return
    }
    attempts += 1
    if dryRun { emit(["kind": "would-set", "ratio_to": Int(safeRatio), "ratio": ratio, "line_in_gain": gain]); schedulePoll(); return }
    emit(["kind": "set", "ratio_to": Int(safeRatio), "ratio": ratio, "line_in_gain": gain, "attempt": attempts, "ratio_raw": hex(rt)])
    queue = [setReq]; pump()
  }
  func peripheral(_ pp: CBPeripheral, didWriteValueFor ch: CBCharacteristic, error: Error?) {
    if let e = error { emit(["kind": "write-error", "msg": "\(e)"]) }
  }
}

let g = Guard(); g.c = CBCentralManager(delegate: g, queue: .main, options: [CBCentralManagerOptionShowPowerAlertKey: false])
Timer.scheduledTimer(withTimeInterval: 0.25, repeats: true) { _ in g.tick() }
if let d = duration { DispatchQueue.main.asyncAfter(deadline: .now() + d) { emit(["kind": "end"]); exit(0) } }
RunLoop.main.run()
