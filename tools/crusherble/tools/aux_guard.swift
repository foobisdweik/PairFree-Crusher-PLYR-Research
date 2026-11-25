// aux_guard: keeps the PLYR 720 aux input (3.5 mm line-in) audible after a dongle session.
// Problem: a game/chat mix ratio of 0 sets the line-in gain to -100 dB, and the headset saves the ratio
// (NVKEY F601). Skull-HQ can send that 0 over the dongle, and the mute then stays after the dongle is
// ejected (STREAM 251, 266). Ratios 10..20 all give aux 0 dB (the gain index is capped at 10), so 10 is the
// loudest aux setting that also keeps Bluetooth and dongle audio at full level.
// Rule (user choice, 2026-11-13): while the headset's jack detect sees an aux source (byte 0x04247686 = 1),
// the mix must stay at 10. If GET 2C83/000B returns a ratio other than 10, or the line-in gain word
// 0x0423F364 is not 0 dB, send SET 2C82/000B ratio 10. This also undoes joystick and Skull-HQ mix changes
// while aux is plugged in, with or without the dongle. With no jack detected, the guard sends nothing.
// Jack detect reads 0 with some sources (an amp output, STREAM 97) and after some boom-mic plugs (STREAM 210);
// the guard then does nothing. At most 2 SETs per unchanged reading; after that it logs "gave-up" until the
// reading changes.
// Frames sent: RACE READ_ADDRESS (0x1680) and GET 2C83/000B every --interval seconds, relayed to the Master;
// and the SET above. Run through tools/crusherble/ble.sh or the LaunchAgent (needs the Bluetooth grant).
// Usage: aux_guard [--log PATH] [--interval SECONDS] [--dry-run] [--duration SECONDS]
// --dry-run logs "would-set" in place of sending the SET. --duration stops after that many seconds (testing).
import CoreBluetooth
import Foundation

let svc = CBUUID(string: "5052494D-2DAB-0341-6972-6F6861424C45")
let txU = "43484152-2DAB-3241-6972-6F6861424C45", rxU = "43484152-2DAB-3141-6972-6F6861424C45"
let plyrName = "BLE-CRUSHER PLYR 720"
let safeRatio: UInt8 = 10

var logPath: String? = nil, interval = 3.0, dryRun = false, duration: Double? = nil
var it = CommandLine.arguments.dropFirst().makeIterator()
while let a = it.next() {
  switch a {
  case "--log": logPath = (it.next()! as NSString).expandingTildeInPath
  case "--interval": interval = max(1, Double(it.next()!)!)
  case "--dry-run": dryRun = true
  case "--duration": duration = Double(it.next()!)!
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
func relay(_ inner: [UInt8]) -> [UInt8] { [5, 0x5a, UInt8(4 + inner.count), 0, 1, 0x0d, 0, 2] + inner }
struct Req { let key: String; let frame: [UInt8]; let id: UInt16; let addr: [UInt8]? }
func readReq(_ key: String, _ a: UInt32) -> Req {
  let ab = [UInt8(a & 255), UInt8((a >> 8) & 255), UInt8((a >> 16) & 255), UInt8(a >> 24)]
  return Req(key: key, frame: relay([5, 0x5a, 8, 0, 0x80, 0x16, 0, 0] + ab), id: 0x1680, addr: ab)
}
let pollReqs = [
  Req(key: "ratio", frame: relay([5, 0x5a, 4, 0, 0x83, 0x2c, 0x0b, 0]), id: 0x2c83, addr: nil),
  readReq("gain", 0x0423F364),   // line-in gain word, i16 in 0.01 dB (low half)
  readReq("ull", 0x04247C1C),    // byte +1 = ULL (dongle) link flag; logged only
  readReq("jack", 0x04247684),   // byte +2 = aux jack detect (1 = source seen)
]
let setReq = Req(key: "set", frame: relay([5, 0x5a, 5, 0, 0x82, 0x2c, 0x0b, 0, safeRatio]), id: 0x2c82, addr: nil)

final class Guard: NSObject, CBCentralManagerDelegate, CBPeripheralDelegate {
  var c: CBCentralManager!; var p: CBPeripheral?; var tx: CBCharacteristic?; var rxBuf: [UInt8] = []
  var queue: [Req] = [], pending: Req?, pendingSince = Date(), reading: [String: [UInt8]] = [:]
  var ready = false, scanning = false
  var attempts = 0, gaveUp = false
  var last: (ratio: Int, gain: Int, ull: Int, jack: Int)? = nil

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
    attempts = 0; gaveUp = false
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
    reading = [:]; queue = pollReqs; pump()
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
    if r.key == "set" { schedulePoll() } else { queue = []; schedulePoll() }   // drop this incomplete cycle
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
    guard let r = pending, f.count > 14, f[1] == 0x5d, f[4] == 1, f[5] == 0x0d, f[6] == 0, f[7] == 2 else { return }
    let inner = Array(f[8...])
    guard inner.count >= 7, inner[1] == 0x5b, (UInt16(inner[4]) | UInt16(inner[5]) << 8) == r.id else { return }
    if let a = r.addr {
      guard inner.count >= 17, Array(inner[9..<13]) == a else { return }
      reading[r.key] = Array(inner[13..<17])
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
    if queue.isEmpty { evaluate() } else { pump() }
  }

  func evaluate() {
    guard let rt = reading["ratio"], rt.count >= 4, rt[0] == 0, let g = reading["gain"], let u = reading["ull"],
          let j = reading["jack"] else {
      emit(["kind": "bad-reading", "raw": reading.mapValues { hex($0) }]); schedulePoll(); return
    }
    let ratio = Int(rt[rt.count - 1]), gain = Int(Int16(bitPattern: UInt16(g[0]) | UInt16(g[1]) << 8))
    let ull = Int(u[1]), jack = Int(j[2])
    if last == nil || last! != (ratio, gain, ull, jack) {
      emit(["kind": "state", "ratio": ratio, "line_in_gain": gain, "dongle_link": ull, "aux_jack": jack])
      // A new reading earns new attempts; an unchanged one after 2 SETs does not.
      if let l = last, (l.ratio, l.gain) != (ratio, gain) { attempts = 0; gaveUp = false }
      last = (ratio, gain, ull, jack)
    }
    let deviates = ratio != Int(safeRatio) || gain != 0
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
