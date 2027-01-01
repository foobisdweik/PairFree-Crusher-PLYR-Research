// plyr_watch: read-only watcher for the PLYR 720 headset over one BLE connection.
// It keeps the connection open, records every unsolicited RACE frame (notifications, debug logs), and polls
// Master RAM words (RACE 0x1680 READ_ADDRESS, relayed to the Master with relay id 0x0200) and RACE GETs in a
// loop. It prints JSON lines: "baseline" (first value), "change" (value differs from the previous poll),
// "unsolicited" (a frame no request asked for), "block" (a RAM range read word by word at start and end).
// Sends only READ_ADDRESS and GET frames. Run through tools/crusherble/ble.sh (needs the Bluetooth grant).
// Usage: plyr_watch [--addr 0xADDR ...] [--saddr 0xADDR ...] [--get IIII[:PAYLOAD] ...] [--sget IIII[:PAYLOAD] ...] [--block 0xSTART:0xLEN ...]
//                   [--duration SECONDS] [--stop-file PATH] [--peer IDPREFIX] [--samples] [--ready-file PATH]
//                   [--diff-block 0xSTART:0xLEN ...] [--sdiff-block 0xSTART:0xLEN ...] [--trigger KEYPREFIX ...] [--settle SECONDS]
//                   [--slow-addr 0xADDR ...] [--slow-saddr 0xADDR ...] [--slow-get IIII[:PAYLOAD] ...] [--slow-per-cycle N]
//                   [--tee PATH] [--heartbeat SECONDS]
// --slow-*: values that are read in rotation, N per cycle (default 2), after the values that are read every cycle.
// One read takes about 70 ms, so a long list without this rotation would miss changes shorter than a second.
// --tee: also append every output line to PATH, because ble.sh shows the output only after the tool exits.
// --heartbeat: emit "alive" with the slowest cycle since the last one, so a quiet headset and a stalled link differ.
// --diff-block: read the range once after the start blocks (the diff base). Then, each time a polled key that
// matches a --trigger prefix (all keys if none) changes and then stays quiet for --settle seconds (default 2),
// read the range again and emit "block-diff" with every word that differs from the previous read.
import CoreBluetooth
import Foundation

let svc = CBUUID(string: "5052494D-2DAB-0341-6972-6F6861424C45")
let txU = "43484152-2DAB-3241-6972-6F6861424C45", rxU = "43484152-2DAB-3141-6972-6F6861424C45"

struct Req { let key: String; let frame: [UInt8]; let id: UInt16; let addr: [UInt8]? }
func hex(_ b: [UInt8]) -> String { b.map { String(format: "%02x", $0) }.joined() }
func hb(_ s: Substring) -> [UInt8] { var o = [UInt8](); var i = s.startIndex
  while let j = s.index(i, offsetBy: 2, limitedBy: s.endIndex), i < s.endIndex { o.append(UInt8(s[i..<j], radix: 16)!); i = j }; return o }
func relay(_ inner: [UInt8]) -> [UInt8] { [5, 0x5a, UInt8(4 + inner.count), 0, 1, 0x0d, 0, 2] + inner }
func readReq(_ a: UInt32) -> Req {
  let ab = [UInt8(a & 255), UInt8((a >> 8) & 255), UInt8((a >> 16) & 255), UInt8(a >> 24)]
  return Req(key: String(format: "ram:%08X", a), frame: relay([5, 0x5a, 8, 0, 0x80, 0x16, 0, 0] + ab), id: 0x1680, addr: ab)
}
// A direct read goes to the chip that holds the BLE link (the Slave), with no relay wrapper.
func slaveReq(_ a: UInt32) -> Req {
  let ab = [UInt8(a & 255), UInt8((a >> 8) & 255), UInt8((a >> 16) & 255), UInt8(a >> 24)]
  return Req(key: String(format: "slave:%08X", a), frame: [5, 0x5a, 8, 0, 0x80, 0x16, 0, 0] + ab, id: 0x1680, addr: ab)
}
func getReq(_ s: String) -> Req {
  let p = s.split(separator: ":"); let id = UInt16(p[0], radix: 16)!; let pl = p.count > 1 ? hb(p[1]) : []
  return Req(key: "get:" + s, frame: relay([5, 0x5a, UInt8(2 + pl.count), 0, UInt8(id & 255), UInt8(id >> 8)] + pl), id: id, addr: nil)
}
// Several GETs share one command id (for example 2C83 configs 000B and 000C). So a reply counts only when the
// 2 bytes after its status equal the first 2 payload bytes (the config id or NVKEY id). Without this check,
// a late 000B reply was recorded under the 000C key (run mic-aux-1).
func tagMatches(_ key: String, _ fr: [UInt8]) -> Bool {
  let p = key.split(separator: ":"); guard p.count > 2 else { return true }
  let tag = Array(hb(p[2]).prefix(2)); return fr.count >= 7 + tag.count && Array(fr[7..<(7 + tag.count)]) == tag
}
// The same GET sent to the connected chip (the Slave), with no relay wrapper.
func sgetReq(_ s: String) -> Req {
  let p = s.split(separator: ":"); let id = UInt16(p[0], radix: 16)!; let pl = p.count > 1 ? hb(p[1]) : []
  return Req(key: "sget:" + s, frame: [5, 0x5a, UInt8(2 + pl.count), 0, UInt8(id & 255), UInt8(id >> 8)] + pl, id: id, addr: nil)
}

var peer: String? = nil
var samples = false
var readyFile: String? = nil
var slow: [Req] = [], slowPerCycle = 2, tee: FileHandle? = nil, heartbeat: Double? = nil
var addrs: [Req] = [], blocks: [(UInt32, UInt32)] = [], duration = 60.0, stopFile: String? = nil
var diffBlocks: [(UInt32, UInt32, Bool)] = [], triggers: [String] = [], settle = 2.0
var it = CommandLine.arguments.dropFirst().makeIterator()
while let a = it.next() {
  switch a {
  case "--addr": addrs.append(readReq(UInt32(it.next()!.dropFirst(2), radix: 16)!))
  case "--saddr": addrs.append(slaveReq(UInt32(it.next()!.dropFirst(2), radix: 16)!))
  case "--get": addrs.append(getReq(it.next()!))
  case "--sget": addrs.append(sgetReq(it.next()!))
  case "--slow-addr": slow.append(readReq(UInt32(it.next()!.dropFirst(2), radix: 16)!))
  case "--slow-saddr": slow.append(slaveReq(UInt32(it.next()!.dropFirst(2), radix: 16)!))
  case "--slow-get": slow.append(getReq(it.next()!))
  case "--slow-per-cycle": slowPerCycle = max(1, Int(it.next()!)!)
  case "--heartbeat": heartbeat = Double(it.next()!)!
  case "--tee": let path = it.next()!
    guard FileManager.default.createFile(atPath: path, contents: nil), let f = FileHandle(forWritingAtPath: path) else {
      FileHandle.standardError.write("cannot write \(path)\n".data(using: .utf8)!); exit(73)
    }
    tee = f
  case "--block": let v = it.next()!.split(separator: ":")
    blocks.append((UInt32(v[0].dropFirst(2), radix: 16)!, UInt32(v[1].dropFirst(2), radix: 16)!))
  case "--diff-block": let v = it.next()!.split(separator: ":")
    diffBlocks.append((UInt32(v[0].dropFirst(2), radix: 16)!, UInt32(v[1].dropFirst(2), radix: 16)!, false))
  case "--sdiff-block": let v = it.next()!.split(separator: ":")  // the same, read from the connected chip (Slave)
    diffBlocks.append((UInt32(v[0].dropFirst(2), radix: 16)!, UInt32(v[1].dropFirst(2), radix: 16)!, true))
  case "--trigger": triggers.append(it.next()!)
  case "--settle": settle = Double(it.next()!)!
  case "--duration": duration = Double(it.next()!)!
  case "--samples": samples = true
  case "--ready-file": readyFile = it.next()
  case "--stop-file": stopFile = it.next()
  case "--peer": peer = it.next()!.uppercased()  // CoreBluetooth identifier prefix, when more than one PLYR link is open
  default: FileHandle.standardError.write("unknown arg \(a)\n".data(using: .utf8)!); exit(64)
  }
}
let t0 = Date()
func emit(_ o: [String: Any]) {
  var r = o; r["t"] = (Date().timeIntervalSince(t0) * 1000).rounded() / 1000
  if samples { r["monotonic_ns"] = DispatchTime.now().uptimeNanoseconds }
  let line = try! JSONSerialization.data(withJSONObject: r, options: [.sortedKeys])
  print(String(data: line, encoding: .utf8)!); fflush(stdout)
  tee?.write(line + Data([10]))
}

final class W: NSObject, CBCentralManagerDelegate, CBPeripheralDelegate {
  var c: CBCentralManager!; var p: CBPeripheral?; var tx: CBCharacteristic?
  var queue: [Req] = []; var pending: Req?; var pendingSince = Date(); var last: [String: String] = [:]
  var requestNS: UInt64 = 0
  var successfulReads = 0, batch = 0, slowNext = 0
  var cycleStart = Date(), slowest = 0.0, lastBeat = Date()
  var phase = "start"; var cycle = 0; var pollStart: Date? = nil; var blockOut: [String: String] = [:]; var rxBuf: [UInt8] = []
  var diffBase: [String: String] = [:], diffOut: [String: String] = [:], dirty = false, lastTrig = Date(), diffStart = Date()
  func centralManagerDidUpdateState(_ cm: CBCentralManager) {
    guard cm.state == .poweredOn else { if cm.state == .unauthorized || cm.state == .poweredOff { emit(["kind": "error", "msg": "bluetooth state \(cm.state.rawValue)"]); exit(1) }; return }
    let ps = cm.retrieveConnectedPeripherals(withServices: [svc]).filter { $0.name == "BLE-CRUSHER PLYR 720" && (peer == nil || $0.identifier.uuidString.hasPrefix(peer!)) }
    // No open LE control link: scan for the headset's advertisement and open one (a connection only, no writes).
    if ps.isEmpty {
      emit(["kind": "scan"]); cm.scanForPeripherals(withServices: [svc], options: nil)
      DispatchQueue.main.asyncAfter(deadline: .now() + 15) { if self.p == nil { cm.stopScan(); emit(["kind": "error", "msg": "no connected or advertising PLYR"]); exit(1) } }
      return
    }
    guard ps.count == 1 else { emit(["kind": "error", "msg": "expected one connected PLYR, found \(ps.count); pick one with --peer", "ids": ps.map { $0.identifier.uuidString }]); exit(1) }
    p = ps[0]; p!.delegate = self; cm.connect(p!, options: nil)
  }
  func centralManager(_ cm: CBCentralManager, didDiscover pp: CBPeripheral, advertisementData a: [String: Any], rssi r: NSNumber) {
    guard p == nil, (a[CBAdvertisementDataLocalNameKey] as? String ?? pp.name) == "BLE-CRUSHER PLYR 720",
          peer == nil || pp.identifier.uuidString.hasPrefix(peer!) else { return }
    cm.stopScan(); emit(["kind": "found-advertising"]); p = pp; pp.delegate = self; cm.connect(pp, options: nil)
  }
  func centralManager(_ cm: CBCentralManager, didConnect pp: CBPeripheral) { pp.discoverServices([svc]) }
  func centralManager(_ cm: CBCentralManager, didDisconnectPeripheral pp: CBPeripheral, error: Error?) { emit(["kind": "error", "msg": "disconnected"]); exit(1) }
  func peripheral(_ pp: CBPeripheral, didDiscoverServices e: Error?) { if let s = pp.services?.first { pp.discoverCharacteristics(nil, for: s) } }
  func peripheral(_ pp: CBPeripheral, didDiscoverCharacteristicsFor s: CBService, error: Error?) {
    tx = s.characteristics?.first { $0.uuid.uuidString == txU }
    if let r = s.characteristics?.first(where: { $0.uuid.uuidString == rxU }) { pp.setNotifyValue(true, for: r) }
    DispatchQueue.main.asyncAfter(deadline: .now() + 1) { self.begin() }
  }
  func peripheral(_ pp: CBPeripheral, didUpdateNotificationStateFor ch: CBCharacteristic, error: Error?) {
    guard ch.isNotifying else { return }; begin()
  }
  // Another watcher process may have turned notifications on already; then the callback above never fires,
  // so begin() also runs from a 1 s fallback timer. It runs only once.
  func begin() {
    guard phase == "start" else { return }
    emit(["kind": "start", "epoch": t0.timeIntervalSince1970, "addrs": (addrs + slow).map { $0.key }, "slow": slow.map { $0.key }, "blocks": blocks.map { String(format: "%08X+%X", $0.0, $0.1) },
          "diff_blocks": diffBlocks.map { ($0.2 ? "slave:" : "") + String(format: "%08X+%X", $0.0, $0.1) }, "triggers": triggers, "duration": duration,
          "max_write": p!.maximumWriteValueLength(for: .withResponse), "max_write_nr": p!.maximumWriteValueLength(for: .withoutResponse)])
    phase = "block-start"; queueBlocks(); pump()
    Timer.scheduledTimer(withTimeInterval: 0.2, repeats: true) { _ in self.tick() }
  }
  func queueBlocks() { blockOut = [:]
    for (s, n) in blocks { var a = s; while a < s + n { queue.append(readReq(a)); a += 4 } } }
  // --duration counts from the first poll, so a long start block does not eat the watch window.
  func stopNow() -> Bool { Date().timeIntervalSince(pollStart ?? Date()) > duration || (stopFile.map { FileManager.default.fileExists(atPath: $0) } ?? false) }
  func tick() {
    if samples && pollStart != nil && stopNow() && pending == nil { finish() }
    if pending != nil && Date().timeIntervalSince(pendingSince) > 1.5 { emit(["kind": "timeout", "key": pending!.key]); pending = nil; pump() }
  }
  func pump() {
    guard pending == nil else { return }
    if queue.isEmpty { nextPhase(); if queue.isEmpty { return } }
    let r = queue.removeFirst(); pending = r; pendingSince = Date()
    if samples { requestNS = DispatchTime.now().uptimeNanoseconds }
    #if PLYR_TRACE
    Wire.record("tx", Data(r.frame))
    #endif
    p!.writeValue(Data(r.frame), for: tx!, type: .withResponse)
  }
  func queueDiff() { diffOut = [:]; diffStart = Date()
    for (s, n, sl) in diffBlocks { var a = s; while a < s + n { queue.append(sl ? slaveReq(a) : readReq(a)); a += 4 } } }
  func nextPhase() {
    switch phase {
    case "block-start":
      emitBlocks("start")
      if !diffBlocks.isEmpty { phase = "diff-base"; queueDiff(); return }
      startPoll()
    case "diff-base":
      diffBase = diffOut; emit(["kind": "diff-base", "words": diffOut.count, "read_s": Date().timeIntervalSince(diffStart)]); startPoll()
    case "diff":
      var ch: [String: [String]] = [:]
      for (k, v) in diffOut where diffBase[k] != v { ch[k] = [diffBase[k] ?? "(none)", v] }
      emit(["kind": "block-diff", "changed": ch, "words": diffOut.count, "read_s": Date().timeIntervalSince(diffStart)])
      diffBase.merge(diffOut) { $1 }; cycleStart = Date(); pollNext()
    case "poll": pollNext()
    case "block-end": emitBlocks("end"); finish()
    default: break
    }
  }
  func startPoll() { pollStart = Date(); cycleStart = Date(); lastBeat = Date(); emit(["kind": "poll-start"]); pollNext() }
  func pollNext() {
    if let beat = heartbeat, cycle > 0 {
      slowest = max(slowest, Date().timeIntervalSince(cycleStart))
      if Date().timeIntervalSince(lastBeat) >= beat {
        emit(["kind": "alive", "cycle": cycle, "slowest_cycle_s": (slowest * 1000).rounded() / 1000]); slowest = 0; lastBeat = Date()
      }
    }
    if successfulReads == batch, successfulReads > 0, slow.allSatisfy({ last[$0.key] != nil }), let path = readyFile {
      do {
        try Data().write(to: URL(fileURLWithPath: path), options: .atomic)
        readyFile = nil
      } catch {
        emit(["kind": "error", "msg": "could not write ready file: \(error)"]); exit(1)
      }
    }
    if stopNow() { phase = "block-end"; queueBlocks(); if queue.isEmpty { finish() }; return }
    if dirty && Date().timeIntervalSince(lastTrig) >= settle {
      dirty = false; phase = "diff"; emit(["kind": "diff-start"]); queueDiff(); return
    }
    phase = "poll"; cycle += 1; queue = addrs; successfulReads = 0; cycleStart = Date()
    for _ in 0..<min(slowPerCycle, slow.count) { queue.append(slow[slowNext % slow.count]); slowNext += 1 }
    batch = queue.count
  }
  func emitBlocks(_ when: String) { if !blocks.isEmpty { emit(["kind": "block", "when": when, "words": blockOut]) } }
  func finish() { emit(["kind": "end", "cycles": cycle]); exit(0) }
  func peripheral(_ pp: CBPeripheral, didUpdateValueFor ch: CBCharacteristic, error: Error?) {
    #if PLYR_TRACE
    Wire.record("rx", ch.value, error)
    #endif
    rxBuf += [UInt8](ch.value ?? Data())
    // Split the stream into RACE frames: 05 <type> <len u16 LE> <len bytes>.
    while rxBuf.count >= 4 {
      guard rxBuf[0] == 5 else { rxBuf.removeFirst(); continue }
      let n = Int(rxBuf[2]) | Int(rxBuf[3]) << 8
      guard rxBuf.count >= 4 + n else { break }
      let f = Array(rxBuf[0..<(4 + n)]); rxBuf.removeFirst(4 + n); handle(f)
    }
  }
  func handle(_ f: [UInt8]) {
    // A relay reply is 05 5D .. 01 0D 00 02 + inner 05 5B frame. The bare 05 5B 03 00 01 0D 00 is the relay ack.
    if f.count == 7 && f[1] == 0x5b && f[4] == 1 && f[5] == 0x0d { return }
    if let r = pending, f.count > 14, f[1] == 0x5d, f[4] == 1, f[5] == 0x0d, f[6] == 0, f[7] == 2 {
      let inner = Array(f[8...])
      if inner.count >= 7, inner[1] == 0x5b, (UInt16(inner[4]) | UInt16(inner[5]) << 8) == r.id {
        if let a = r.addr {
          guard inner.count >= 17, Array(inner[9..<13]) == a else { emit(["kind": "unsolicited", "hex": hex(f)]); return }
          record(r.key, hex(Array(inner[13..<17])), status: inner[6])
        } else {
          guard tagMatches(r.key, inner) else { emit(["kind": "unsolicited", "hex": hex(f)]); return }
          record(r.key, hex(Array(inner[6...])), status: inner[6])
        }
        pending = nil; pump(); return
      }
    }
    // A direct reply: 05 5B len 00 80 16 status 00 00 addr4 data4.
    if let r = pending, r.key.hasPrefix("slave:"), f.count >= 17, f[1] == 0x5b, f[4] == 0x80, f[5] == 0x16, Array(f[9..<13]) == r.addr! {
      record(r.key, hex(Array(f[13..<17])), status: f[6]); pending = nil; pump(); return
    }
    // A direct GET reply: 05 5B len 00 id_lo id_hi status data...
    if let r = pending, r.key.hasPrefix("sget:"), f.count >= 7, f[1] == 0x5b, (UInt16(f[4]) | UInt16(f[5]) << 8) == r.id, tagMatches(r.key, f) {
      record(r.key, hex(Array(f[6...])), status: f[6]); pending = nil; pump(); return
    }
    emit(["kind": "unsolicited", "hex": hex(f)])
  }
  func record(_ key: String, _ v: String, status: UInt8) {
    if samples && phase == "poll" {
      emit(["kind": "sample", "key": key, "value": v, "status": Int(status),
            "cycle": cycle, "request_ns": requestNS])
    }
    if phase == "block-start" || phase == "block-end" { blockOut[key] = v; return }
    if phase == "diff-base" || phase == "diff" { diffOut[key] = v; return }
    if status == 0 { successfulReads += 1 }
    if let old = last[key] { if old != v {
      emit(["kind": "change", "key": key, "from": old, "to": v, "cycle": cycle])
      if !diffBlocks.isEmpty && (triggers.isEmpty || triggers.contains { key.hasPrefix($0) }) { dirty = true; lastTrig = Date() }
    } }
    else { emit(["kind": "baseline", "key": key, "value": v, "status": Int(status)]) }
    last[key] = v
  }
  func peripheral(_ pp: CBPeripheral, didWriteValueFor ch: CBCharacteristic, error: Error?) {
    #if PLYR_TRACE
    Wire.record("ack", nil, error)
    #endif
    if let e = error { emit(["kind": "write_error", "msg": "\(e)"]) }
  }
}
let w = W(); w.c = CBCentralManager(delegate: w, queue: .main, options: [CBCentralManagerOptionShowPowerAlertKey: false])
if samples, let path = stopFile {
  Timer.scheduledTimer(withTimeInterval: 0.2, repeats: true) { _ in
    if FileManager.default.fileExists(atPath: path) && w.pending == nil { w.finish() }
  }
}
DispatchQueue.main.asyncAfter(deadline: .now() + duration + 120) { emit(["kind": "error", "msg": "hard deadline"]); exit(2) }
RunLoop.main.run()
