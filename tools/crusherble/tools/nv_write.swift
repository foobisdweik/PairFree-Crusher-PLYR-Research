// nv_write: write one whole NVKEY on the PLYR 720 Master or Slave with RACE 0x0A0D (WRITEFULLKEY_RETURN_NVID).
// DRY RUN BY DEFAULT: without --send it only reads the key (RACE 0x0A0C) and prints the frame it would send.
// With --send it writes, waits for the 0x0A0D status (0 = the firmware read the key back and every byte matched),
// then reads the key again and compares it with the intended bytes.
// A write changes only the chip that receives it (STREAM 281). Master frames go through the relay (0x0D01 to
// the partner), Slave frames go to the connected chip directly. Lengths are u16, because a whole E02x table is
// a 414-byte inner frame (STREAM 282).
// Usage: nv_write --key E021 --chip master|slave (--restore FILE | --fill-i32 V | --set-i32 I=V[,I=V...] | --hex HEX)
//                 [--create] [--send] [--allow-positive] [--peer IDPREFIX]
// --restore FILE: data from a plyr_watch backup (JSON lines; "get:0A0C:<id>..." for the Master,
//                 "sget:0A0C:<id>..." for the Slave). --fill-i32 / --set-i32: change i32 entries of a
//                 "u16 count + count x i32" table (E02x analog gain, 0.01 dB) and keep everything else.
// --hex HEX: raw new data, an even-length hex string of 1..16 bytes. --create (only with --hex): if the key is absent
//                 (read status 0xFC), write HEX as a new key; an existing key still needs the same length.
// E021 must already exist as a 406-byte table with 101 entries. Raw hex and creation are refused for E021.
// Safety rules: the new data must have the same length as the key on the chip; in a count + i32 table the count field may not change;
// an i32 entry above 0 needs --allow-positive, and above +600 (+6.00 dB) is refused. +600 is the safe maximum on this device (user,
// 2026-12-01, STREAM 369): +800 was too loud and higher values cause damage; the DSP's analog range is still not measured.
import CoreBluetooth
import Foundation

let svc = CBUUID(string: "5052494D-2DAB-0341-6972-6F6861424C45")
let txU = "43484152-2DAB-3241-6972-6F6861424C45", rxU = "43484152-2DAB-3141-6972-6F6861424C45"
let hardCap: Int32 = 600
let analogGainKey = 0xE021

func hex(_ b: [UInt8]) -> String { b.map { String(format: "%02x", $0) }.joined() }
func unhex(_ s: String) -> [UInt8] {
  var o = [UInt8](); var i = s.startIndex
  while let j = s.index(i, offsetBy: 2, limitedBy: s.endIndex), i < s.endIndex { o.append(UInt8(s[i..<j], radix: 16)!); i = j }
  return o
}
func le16(_ v: Int) -> [UInt8] { [UInt8(v & 255), UInt8((v >> 8) & 255)] }
let t0 = Date()
func emit(_ o: [String: Any]) {
  var r = o; r["t"] = (Date().timeIntervalSince(t0) * 1000).rounded() / 1000
  print(String(data: try! JSONSerialization.data(withJSONObject: r, options: [.sortedKeys]), encoding: .utf8)!); fflush(stdout)
}
func fail(_ m: String, _ code: Int32 = 64) -> Never { emit(["kind": "error", "msg": m]); exit(code) }

// ---- arguments
var keyId = 0, chip = "", restore: String? = nil, fill: Int32? = nil, sets: [(Int, Int32)] = []
var send = false, allowPositive = false, peer: String? = nil, hexData: [UInt8]? = nil, create = false
var it = CommandLine.arguments.dropFirst().makeIterator()
while let a = it.next() {
  switch a {
  case "--key":
    guard let key = UInt16(it.next() ?? "", radix: 16), key != 0 else { fail("--key needs a nonzero 16-bit hex ID") }
    keyId = Int(key)
  case "--chip": chip = it.next()!
  case "--restore": restore = it.next()
  case "--fill-i32": fill = Int32(it.next()!)!
  case "--set-i32": for p in it.next()!.split(separator: ",") { let kv = p.split(separator: "="); sets.append((Int(kv[0])!, Int32(kv[1])!)) }
  case "--hex":
    let h = it.next() ?? ""
    guard h.count % 2 == 0, (1...16).contains(h.count / 2), h.utf8.allSatisfy({ ($0 >= 48 && $0 <= 57) || ($0 >= 65 && $0 <= 70) || ($0 >= 97 && $0 <= 102) }) else {
      fail("--hex needs an even-length hex string of 1..16 bytes")
    }
    hexData = unhex(h)
  case "--create": create = true
  case "--send": send = true
  case "--allow-positive": allowPositive = true
  case "--peer": peer = it.next()!.uppercased()
  default: fail("unknown arg \(a)")
  }
}
guard keyId > 0, chip == "master" || chip == "slave" else { fail("need --key HEX and --chip master|slave") }
guard [restore != nil, fill != nil, !sets.isEmpty, hexData != nil].filter({ $0 }).count == 1 else { fail("give exactly one of --restore, --fill-i32, --set-i32, --hex") }
guard !create || hexData != nil else { fail("--create is only valid with --hex") }
guard keyId != analogGainKey || (!create && hexData == nil) else {
  fail("E021 requires an existing 101-entry table; --hex and --create are refused")
}
if keyId == analogGainKey, let maximum = ([fill].compactMap { $0 } + sets.map(\.1)).max(), maximum > hardCap {
  fail("E021 entry \(maximum) is above the hard cap \(hardCap) (+6.00 dB); refused")
}

// ---- frames
func race(_ cmd: Int, _ payload: [UInt8]) -> [UInt8] { [5, 0x5a] + le16(2 + payload.count) + le16(cmd) + payload }
func wrap(_ inner: [UInt8]) -> [UInt8] { chip == "master" ? [5, 0x5a] + le16(4 + inner.count) + [1, 0x0d, 0, 2] + inner : inner }
let readFrame = wrap(race(0x0A0C, le16(keyId) + le16(0x0100)))
func writeFrame(_ data: [UInt8]) -> [UInt8] {
  if keyId == analogGainKey { checkAnalogGain(data) }
  return wrap(race(0x0A0D, le16(keyId) + data))
}

// ---- new data
// Returns (count, entries) for a "u16 count + count x i32" table, or nil if the bytes do not have that shape.
func i32Table(_ d: [UInt8]) -> (Int, [Int32])? {
  guard d.count >= 2 else { return nil }
  let n = Int(d[0]) | Int(d[1]) << 8
  guard d.count == 2 + 4 * n else { return nil }
  return (n, (0..<n).map { i in Int32(bitPattern: UInt32(d[2+4*i]) | UInt32(d[3+4*i]) << 8 | UInt32(d[4+4*i]) << 16 | UInt32(d[5+4*i]) << 24) })
}
func checkAnalogGain(_ data: [UInt8]) {
  guard let (count, entries) = i32Table(data), count == 101 else {
    fail("E021 requires exactly 101 signed 32-bit entries; refused")
  }
  if let maximum = entries.max(), maximum > hardCap {
    fail("E021 entry \(maximum) is above the hard cap \(hardCap) (+6.00 dB); refused")
  }
}
func backupData() -> [UInt8] {
  let prefix = (chip == "master" ? "get:0A0C:" : "sget:0A0C:") + String(format: "%02X%02X", keyId & 255, keyId >> 8)
  guard let text = try? String(contentsOfFile: restore!, encoding: .utf8) else { fail("cannot read \(restore!)") }
  for line in text.split(separator: "\n") {
    guard let o = try? JSONSerialization.jsonObject(with: Data(line.utf8)) as? [String: Any],
          o["kind"] as? String == "baseline", let k = o["key"] as? String, k.uppercased().hasPrefix(prefix.uppercased()),
          let v = o["value"] as? String else { continue }
    let b = unhex(v)  // status, id u16, length u16, data
    guard b.count >= 5, b[0] == 0, Int(b[1]) | Int(b[2]) << 8 == keyId else { fail("backup line for \(prefix) has a bad header") }
    let n = Int(b[3]) | Int(b[4]) << 8
    guard b.count == 5 + n else { fail("backup line for \(prefix) has length \(b.count - 5), header says \(n)") }
    return Array(b[5...])
  }
  fail("no baseline line for \(prefix) in \(restore!)")
}
func newData(from cur: [UInt8]) -> [UInt8] {
  if let h = hexData { return h }
  if restore != nil { return backupData() }
  guard let (n, _) = i32Table(cur) else { fail("key is not a u16 count + i32 table; --fill-i32/--set-i32 refused") }
  var d = cur
  func put(_ i: Int, _ v: Int32) {
    guard i >= 0, i < n else { fail("index \(i) outside 0..\(n - 1)") }
    let u = UInt32(bitPattern: v); for k in 0..<4 { d[2 + 4 * i + k] = UInt8((u >> (8 * UInt32(k))) & 255) }
  }
  if let v = fill { for i in 0..<n { put(i, v) } }
  for (i, v) in sets { put(i, v) }
  return d
}
func check(_ cur: [UInt8], _ new: [UInt8]) {
  guard new.count == cur.count else { fail("new length \(new.count) differs from the key on the chip (\(cur.count)); refused") }
  if keyId == analogGainKey {
    guard let (count, _) = i32Table(cur), count == 101 else { fail("existing E021 table does not have 101 entries; refused") }
    checkAnalogGain(new)
  }
  // Only a "u16 count + count x i32" table has a count field; other keys (for example a --restore of a
  // non-table key) may change their first two bytes.
  if i32Table(cur) != nil {
    guard new[0] == cur[0], new[1] == cur[1] else { fail("count field would change; refused") }
  }
  if let (_, e) = i32Table(new) {
    if let m = e.max(), m > hardCap { fail("entry \(m) is above the hard cap \(hardCap) (+6.00 dB, the safe maximum); refused") }
    if let m = e.max(), m > 0, !allowPositive { fail("entry \(m) is above 0; needs --allow-positive") }
  }
}
func summary(_ d: [UInt8]) -> [String: Any] {
  if let (n, e) = i32Table(d) { return ["count": n, "min": Int(e.min() ?? 0), "max": Int(e.max() ?? 0), "distinct": Set(e).sorted().prefix(8).map { Int($0) }] }
  return ["bytes": d.count]
}

// ---- BLE
final class W: NSObject, CBCentralManagerDelegate, CBPeripheralDelegate {
  var c: CBCentralManager!; var p: CBPeripheral?; var tx: CBCharacteristic?; var rxBuf: [UInt8] = []
  var step = "start"; var cur: [UInt8] = []; var want: [UInt8] = []; var timer: DispatchWorkItem?
  func centralManagerDidUpdateState(_ cm: CBCentralManager) {
    guard cm.state == .poweredOn else { if cm.state == .unauthorized || cm.state == .poweredOff { fail("bluetooth state \(cm.state.rawValue)", 1) }; return }
    let ps = cm.retrieveConnectedPeripherals(withServices: [svc]).filter { $0.name == "BLE-CRUSHER PLYR 720" && (peer == nil || $0.identifier.uuidString.hasPrefix(peer!)) }
    guard ps.count == 1 else { emit(["kind": "error", "msg": "expected one connected PLYR, found \(ps.count); pick one with --peer", "ids": ps.map { $0.identifier.uuidString }]); exit(1) }
    p = ps[0]; p!.delegate = self; cm.connect(p!, options: nil)
  }
  func centralManager(_ cm: CBCentralManager, didConnect pp: CBPeripheral) { pp.discoverServices([svc]) }
  func centralManager(_ cm: CBCentralManager, didDisconnectPeripheral pp: CBPeripheral, error: Error?) { fail("disconnected during step \(step)", 2) }
  func peripheral(_ pp: CBPeripheral, didDiscoverServices e: Error?) { if let s = pp.services?.first { pp.discoverCharacteristics(nil, for: s) } }
  func peripheral(_ pp: CBPeripheral, didDiscoverCharacteristicsFor s: CBService, error: Error?) {
    tx = s.characteristics?.first { $0.uuid.uuidString == txU }
    if let r = s.characteristics?.first(where: { $0.uuid.uuidString == rxU }) { pp.setNotifyValue(true, for: r) }
    DispatchQueue.main.asyncAfter(deadline: .now() + 1) { self.begin() }
  }
  func begin() {
    guard step == "start" else { return }
    emit(["kind": "start", "key": String(format: "%04X", keyId), "chip": chip, "send": send,
          "max_write": p!.maximumWriteValueLength(for: .withResponse)])
    out("read-before", readFrame)
  }
  func out(_ s: String, _ f: [UInt8]) {
    guard f.count <= p!.maximumWriteValueLength(for: .withResponse) else { fail("frame \(f.count) bytes exceeds the BLE write limit") }
    step = s; timer?.cancel()
    let w = DispatchWorkItem { fail("no reply in step \(s)", 3) }; timer = w
    DispatchQueue.main.asyncAfter(deadline: .now() + 4, execute: w)
    #if PLYR_TRACE
    Wire.record("tx", Data(f))
    #endif
    p!.writeValue(Data(f), for: tx!, type: .withResponse)
  }
  func peripheral(_ pp: CBPeripheral, didWriteValueFor ch: CBCharacteristic, error: Error?) {
    #if PLYR_TRACE
    Wire.record("ack", nil, error)
    #endif
    if let e = error { fail("write error in step \(step): \(e)", 3) }
  }
  func peripheral(_ pp: CBPeripheral, didUpdateValueFor ch: CBCharacteristic, error: Error?) {
    #if PLYR_TRACE
    Wire.record("rx", ch.value, error)
    #endif
    rxBuf += [UInt8](ch.value ?? Data())
    while rxBuf.count >= 4 {
      guard rxBuf[0] == 5 else { rxBuf.removeFirst(); continue }
      let n = Int(rxBuf[2]) | Int(rxBuf[3]) << 8
      guard rxBuf.count >= 4 + n else { break }
      let f = Array(rxBuf[0..<(4 + n)]); rxBuf.removeFirst(4 + n); handle(f)
    }
  }
  // Returns (cmd, payload) of a reply from the target chip, or nil for frames that belong to someone else
  // (the guard shares this link) and for the bare relay ack 05 5B 03 00 01 0D 00.
  func reply(_ f: [UInt8]) -> (Int, [UInt8])? {
    var r = f
    if chip == "master" {
      guard f.count > 14, f[1] == 0x5d, f[4] == 1, f[5] == 0x0d, f[6] == 0, f[7] == 2 else { return nil }
      r = Array(f[8...])
    }
    guard r.count >= 7, r[1] == 0x5b else { return nil }
    return (Int(r[4]) | Int(r[5]) << 8, Array(r[6...]))
  }
  func handle(_ f: [UInt8]) {
    guard let (cmd, pl) = reply(f) else { return }
    // An absent-key reply may be shorter than 3 bytes and then has no key id to match; accept it only in read-before.
    let shortAbsent = step == "read-before" && cmd == 0x0A0C && pl.count >= 1 && pl.count < 3
    guard shortAbsent || (pl.count >= 3 && Int(pl[1]) | Int(pl[2]) << 8 == keyId) else { return }
    switch (step, cmd) {
    case ("read-before", 0x0A0C), ("read-after", 0x0A0C):
      if step == "read-before" && pl[0] != 0 {
        guard pl[0] == 0xFC, create, let h = hexData else { fail("key absent or unreadable (status \(pl[0])); creation requires status 0xFC and --hex with --create", 3) }
        createKey(Int(pl[0]), h); return
      }
      guard pl[0] == 0, pl.count >= 5 else { fail("read status \(pl[0])", 3) }
      let n = Int(pl[3]) | Int(pl[4]) << 8
      guard pl.count == 5 + n else { fail("read reply length \(pl.count - 5), header says \(n)", 3) }
      let d = Array(pl[5...])
      if step == "read-before" { before(d) } else { after(d) }
    case ("write", 0x0A0D):
      timer?.cancel()
      emit(["kind": "write-reply", "status": Int(pl[0])])
      guard pl[0] == 0 else { fail("write status \(pl[0]) (1 = read-back mismatch in the firmware)", 4) }
      out("read-after", readFrame)
    default: break
    }
  }
  func before(_ d: [UInt8]) {
    timer?.cancel(); cur = d
    emit(["kind": "before", "hex": hex(d), "summary": summary(d)])  // this line is the pre-write backup
    want = newData(from: d); check(cur, want)
    let wf = writeFrame(want)
    emit(["kind": send ? "will-write" : "would-write", "unchanged": want == cur, "summary": summary(want),
          "frame_bytes": wf.count, "frame_hex": hex(wf)])
    guard send else { emit(["kind": "end", "result": "dry-run"]); exit(0) }
    out("write", wf)
  }
  func createKey(_ status: Int, _ h: [UInt8]) {
    timer?.cancel(); cur = []
    emit(["kind": "before", "absent": true, "status": status])
    want = h  // no current length, so check() is skipped
    let wf = writeFrame(want)
    emit(["kind": send ? "will-write" : "would-write", "create": true, "unchanged": false, "summary": summary(want),
          "frame_bytes": wf.count, "frame_hex": hex(wf)])
    guard send else { emit(["kind": "end", "result": "dry-run"]); exit(0) }
    out("write", wf)
  }
  func after(_ d: [UInt8]) {
    timer?.cancel()
    let ok = d == want
    emit(["kind": "after", "hex": hex(d), "summary": summary(d), "verify": ok ? "match" : "MISMATCH"])
    emit(["kind": "end", "result": ok ? "written" : "mismatch"]); exit(ok ? 0 : 5)
  }
}
let w = W(); w.c = CBCentralManager(delegate: w, queue: .main, options: [CBCentralManagerOptionShowPowerAlertKey: false])
DispatchQueue.main.asyncAfter(deadline: .now() + 60) { fail("hard deadline", 2) }
RunLoop.main.run()
