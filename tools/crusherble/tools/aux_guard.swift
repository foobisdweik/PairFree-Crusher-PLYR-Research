// The login agent supplies --always-on. Ordinary manual runs retain jack-following behavior.
// On SG200X .35 the Master MMI setter starts AUX and saves F323 as ASCII 1.
// Only freeze jack events after confirming the running route. At boot a frozen
// headset needs the Mac to issue a fresh ON request. Calls and ULL take priority.
// --no-freeze suppresses direct F323 writes. The MMI setter itself still saves 1.
// --dry-run performs reads and reports proposed changes without transmitting setters.
// Existing mix and gain options remain independent of the AUX activation command.
import CoreBluetooth
import Foundation

let svc = CBUUID(string: "5052494D-2DAB-0341-6972-6F6861424C45")
let txU = "43484152-2DAB-3241-6972-6F6861424C45", rxU = "43484152-2DAB-3141-6972-6F6861424C45"
let plyrName = "BLE-CRUSHER PLYR 720"

var handoff = false
var alwaysOn = false
var safeRatio: UInt8 = 20
var analogGain: Int32 = 600, enforceGain = true, gainEvery = 20
var logPath: String? = nil, interval = 3.0, dryRun = false, duration: Double? = nil, freeze = true
var it = CommandLine.arguments.dropFirst().makeIterator()
while let a = it.next() {
  switch a {
  case "--handoff": handoff = true
  case "--always-on": alwaysOn = true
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
var pollReqs = [
  Req(key: "ratio", frame: relay([5, 0x5a, 4, 0, 0x83, 0x2c, 0x0b, 0]), id: 0x2c83, addr: nil),
  nvRead("f601", 0xF601, slave:false),
  readReq("gain", 0x0423F364),   // line-in gain word, i16 in 0.01 dB (low half)
  readReq("ull", 0x04247C1C),    // byte +1 = ULL (dongle) link flag; logged only
  readReq("jack", 0x04247684),   // byte +2 = aux jack detect (1 = source seen)
  readReq("path", 0x0420F43C),   // byte +1 = aux path 0x0420F43D (1 = aux route on)
  Req(key: "f323", frame: relay([5, 0x5a, 6, 0, 0x0c, 0x0a, 0x23, 0xf3, 0, 1]), id: 0x0a0c, addr: nil, nv: 0xf323),
]
let auxOn = Req(key: "aux-on", frame: relay(race(0x0900, [0x0a, 0, 1])), id: 0x0900, addr: nil)
if alwaysOn {
  pollReqs += [readReq("votes", 0x0420F4D8), readReq("line", 0x042479DC),
               readReq("stream", 0x0423F828), readReq("setter", 0x0423BE44)]
}

enum AuxAction: String { case wait, activate, hold, running, blocked }

struct AuxPolicy {
  var activations = 0
  var freezes = 0
  var healthySamples = 0
  var unhealthySamples = 0
  var checking: AuxAction?
  var wasBusy = false
  var renewPending = false
  var lastWrite = Date.distantPast

  // Two writes per action, then stop. Only a new connection or the end of a call or dongle
  // session earns a new budget, and never within 10 minutes of the last write.
  mutating func renew(now: Date) {
    guard renewPending, now.timeIntervalSince(lastWrite) >= 600 else { return }
    renewPending = false; activations = 0; freezes = 0
  }

  mutating func decide(path: UInt8, gate: UInt8, busy: Bool, running: Bool,
                       frozen: Bool, freezeEnabled: Bool) -> AuxAction {
    guard !busy, gate == 1 else { healthySamples = 0; unhealthySamples = 0; wasBusy = true; return .wait }
    if wasBusy { wasBusy = false; renewPending = true }
    if path != 1 || !running {
      healthySamples = 0
      unhealthySamples += 1
      // With the path on, one stopped sample may only be the route resuming after a call.
      if path == 1 && unhealthySamples < 2 { return .wait }
      return activations < 2 ? .activate : .blocked
    }
    unhealthySamples = 0
    if freezeEnabled && !frozen {
      healthySamples = 0
      return freezes < 2 ? .hold : .blocked
    }
    healthySamples = min(healthySamples + 1, 5)
    if healthySamples == 5 { activations = 0; freezes = 0 }
    return .running
  }
}

func auxReply(_ inner: [UInt8]) -> UInt8? {
  // 0900 echoes the module BEFORE status, unlike 2C82.
  guard inner.count == 9, inner.dropLast().elementsEqual([5,0x5b,5,0,0,9,10,0]) else { return nil }
  return inner[8]
}

func nvWriteReq(_ text: UInt8) -> Req {   // F323 = one decimal digit + NUL, the format fn:082454BC saves
  Req(key: "nv", frame: relay([5, 0x5a, 6, 0, 0x0d, 0x0a, 0x23, 0xf3, text, 0]), id: 0x0a0d, addr: nil, nv: 0xf323)
}
let setReq = Req(key: "set", frame: relay([5, 0x5a, 5, 0, 0x82, 0x2c, 0x0b, 0, safeRatio]), id: 0x2c82, addr: nil)

// Only the login guard advertises. A request asks Android for one scan window.
// The active UUID expires if complete polls stop arriving, even on a hung link.
final class Handoff: NSObject, CBPeripheralManagerDelegate, CBCentralManagerDelegate {
  // Independent filter so reconnect scans cannot cancel ownership observation.
  var observer: CBCentralManager!
  var phoneSeen = Date.distantPast
  var phonePresent: Bool { Date().timeIntervalSince(phoneSeen) < 12 }
  func centralManagerDidUpdateState(_ cm: CBCentralManager) {
    if cm.state == .poweredOn {
      cm.scanForPeripherals(withServices:[CBUUID(string:"D1626CE6-2381-46ED-AA47-2AEE85A177F3")],
                            options:[CBCentralManagerScanOptionAllowDuplicatesKey:true])
    }
  }
  func centralManager(_ cm: CBCentralManager, didDiscover peer: CBPeripheral,
                      advertisementData data: [String: Any], rssi: NSNumber) {
    if !phonePresent { emit(["kind":"handoff-phone","state":"draining"]) }
    phoneSeen = Date()
  }
  // The iPhone can stay subscribed even when iOS coalesces scan reports.
  // Only a priority and liveness byte pair is exposed. No remote control.
  var lease: CBMutableCharacteristic?
  var published = false
  var sent: Data?
  var heartbeat = Date.distantPast
  var value: Data { Data([3, Date().timeIntervalSince(lastPoll) < 15 ? 1 : 2]) }
  func peripheralManager(_ peripheral: CBPeripheralManager, didReceiveRead r: CBATTRequest) {
    guard r.characteristic.uuid == lease?.uuid, r.offset == 0 else {
      peripheral.respond(to:r, withResult:.invalidOffset); return
    }
    r.value = value
    peripheral.respond(to:r, withResult:.success)
    emit(["kind":"handoff-ios-read","active":value.last == 1])
  }
  func peripheralManager(_ peripheral: CBPeripheralManager, didAdd service: CBService, error: Error?) {
    published = error == nil
    emit(["kind":"handoff-service","ready":published])
  }
  func peripheralManager(_ peripheral: CBPeripheralManager, central: CBCentral, didSubscribeTo characteristic: CBCharacteristic) {
    sent = nil
    emit(["kind":"handoff-ios-subscribed"])
  }
  var radio: CBPeripheralManager!
  var lastPoll = Date.distantPast
  var retry = Date.distantPast
  var advertised: Bool?
  func start() {
    observer = CBCentralManager(delegate:self, queue:.main)
    radio = CBPeripheralManager(delegate:self, queue:.main)
  }
  func peripheralManagerDidUpdateState(_ peripheral: CBPeripheralManager) {
    advertised = nil
    published = false
    if peripheral.state == .poweredOn {
      let service = CBMutableService(type:CBUUID(string:"C9937BF4-6BF7-42F0-AF61-09FCE409DE01"),primary:true)
      let ch = CBMutableCharacteristic(type:CBUUID(string:"C9937BF4-6BF7-42F0-AF61-09FCE409DE02"),
          properties:[.read,.notify],value:nil,permissions:[.readable])
      lease = ch
      service.characteristics = [ch]
      peripheral.add(service)
    }
    update()
  }
  func peripheralManagerDidStartAdvertising(_ peripheral: CBPeripheralManager, error: Error?) {
    if let error {
      advertised = nil
      emit(["kind":"handoff-error","error":error.localizedDescription])
      retry = Date().addingTimeInterval(10)
    } else { emit(["kind":"handoff","active":advertised == true]) }
  }
  func update() {
    guard radio?.state == .poweredOn, Date() >= retry else { return }
    let active = Date().timeIntervalSince(lastPoll) < 15
    if published, let lease, sent != value || Date().timeIntervalSince(heartbeat) >= 10 {
      let bytes = value
      if radio.updateValue(bytes, for:lease, onSubscribedCentrals:nil) {
        sent = bytes
        heartbeat = Date()
      }
    }
    guard advertised != active else { return }
    advertised = active
    radio.stopAdvertising()
    let uuid = active ? "A40D5BFB-2698-4BE9-A073-BD76E7A3122F" : "559FC88E-C271-4E72-B6E0-F3C6F9FFBC02"
    radio.startAdvertising([CBAdvertisementDataServiceUUIDsKey:[CBUUID(string:uuid)]])
  }
}

final class Guard: NSObject, CBCentralManagerDelegate, CBPeripheralDelegate {
  var c: CBCentralManager!; var p: CBPeripheral?; var tx: CBCharacteristic?; var rxBuf: [UInt8] = []
  var queue: [Req] = [], pending: Req?, pendingSince = Date(), reading: [String: [UInt8]] = [:]
  var identity: [String:String] = [:]
  let beacon = Handoff()
  var ownershipSince = Date.distantPast
  var policy = AuxPolicy()
  var generation = 0
  var nextAttempt = Date.distantPast
  var ready = false, scanning = false
  var attempts = 0, gaveUp = false
  var last: (ratio: Int, gain: Int, ull: Int, jack: Int, path: Int, f323: String)? = nil
  var nvAttempts = 0, nvGaveUp = false
  var pollCount = 0, gainTries: [String: Int] = [:], gainSeen: [String: String] = [:]
  var lastGainBytes: [String: [UInt8]] = [:]

  func centralManagerDidUpdateState(_ cm: CBCentralManager) {
    if cm.state == .unauthorized { emit(["kind": "error", "msg": "bluetooth not authorized"]); exit(1) }
    if cm.state == .poweredOn { emit(["kind": "start", "always_on": alwaysOn, "dry_run": dryRun, "interval": interval]); connect() }
    else { emit(["kind": "bluetooth-state", "state": cm.state.rawValue]); drop() }
  }
  func connect() {
    guard c.state == .poweredOn, p == nil else { return }
    let ps = c.retrieveConnectedPeripherals(withServices: [svc]).filter { $0.name == plyrName }
    guard ps.count <= 1 else { emit(["kind":"ambiguous-peer"]); return }
    if let pp = ps.first { use(pp); return }
    // No open LE link: scan for the headset's advertisement; if none in 15 s, try again 30 s later.
    scanning = true; c.scanForPeripherals(withServices: [svc], options: nil)
    DispatchQueue.main.asyncAfter(deadline: .now() + 15) {
      guard self.scanning else { return }
      self.c.stopScan(); self.scanning = false
      DispatchQueue.main.asyncAfter(deadline: .now() + 30) { self.connect() }
    }
  }
  func use(_ pp: CBPeripheral) {
    p = pp; pp.delegate = self; c.connect(pp, options: nil)
    let connection = generation
    DispatchQueue.main.asyncAfter(deadline: .now() + 20) {
      guard self.generation == connection, self.p === pp, self.pollCount == 0 else { return }
      self.emitIdentityTimeout(pp)
    }
  }
  func emitIdentityTimeout(_ pp: CBPeripheral) {
    emit(["kind":"identity-timeout"])
    c.cancelPeripheralConnection(pp)
  }
  func centralManager(_ cm: CBCentralManager, didDiscover pp: CBPeripheral, advertisementData a: [String: Any], rssi r: NSNumber) {
    guard p == nil, (a[CBAdvertisementDataLocalNameKey] as? String ?? pp.name) == plyrName else { return }
    cm.stopScan(); scanning = false; use(pp)
  }
  func centralManager(_ cm: CBCentralManager, didConnect pp: CBPeripheral) { pp.discoverServices([svc, CBUUID(string:"180A")]) }
  func centralManager(_ cm: CBCentralManager, didFailToConnect pp: CBPeripheral, error: Error?) { drop() }
  func centralManager(_ cm: CBCentralManager, didDisconnectPeripheral pp: CBPeripheral, error: Error?) { drop() }
  func drop() {
    if p != nil || ready { emit(["kind": "disconnected"]) }
    beacon.lastPoll = .distantPast
    ownershipSince = .distantPast
    identity.removeAll()
    generation += 1
    p?.delegate = nil
    policy.checking = nil
    policy.healthySamples = 0
    policy.unhealthySamples = 0
    policy.renewPending = true
    gainSeen.removeValue(forKey: "aux")
    p = nil; tx = nil; ready = false; pending = nil; queue = []; rxBuf = []; last = nil
    attempts = 0; gaveUp = false; nvAttempts = 0; nvGaveUp = false; pollCount = 0
    DispatchQueue.main.asyncAfter(deadline: .now() + 10) { self.connect() }
  }
  func peripheral(_ pp: CBPeripheral, didDiscoverServices e: Error?) {
    guard pp === p, e == nil, let services = pp.services,
          let raceService = services.first(where: { $0.uuid == svc }),
          let info = services.first(where: { $0.uuid.uuidString == "180A" }) else {
      emit(["kind":"identity-service-unavailable"]); c.cancelPeripheralConnection(pp); return
    }
    pp.discoverCharacteristics([CBUUID(string:"2A24"),CBUUID(string:"2A26")], for:info)
    pp.discoverCharacteristics(nil, for:raceService)
  }
  func peripheral(_ pp: CBPeripheral, didDiscoverCharacteristicsFor s: CBService, error: Error?) {
    guard pp === p, error == nil else { return }
    if s.uuid.uuidString == "180A" {
      for ch in s.characteristics ?? [] where ch.properties.contains(.read) { pp.readValue(for:ch) }
      return
    }
    guard s.uuid == svc else { return }
    tx = s.characteristics?.first { $0.uuid.uuidString == txU }
    if let r = s.characteristics?.first(where: { $0.uuid.uuidString == rxU }) { pp.setNotifyValue(true, for: r) }
    // Another process may have turned notifications on already, so start after 1 s in any case.
    let connection = generation
    DispatchQueue.main.asyncAfter(deadline: .now() + 1) {
      guard connection == self.generation, pp === self.p, self.tx != nil, !self.ready else { return }
      self.ready = true
      self.beginIfIdentified()
    }
  }
  func beginIfIdentified() {
    guard ready, let model = identity["2A24"], let firmware = identity["2A26"], pollCount == 0 else { return }
    guard model == "S6PXW-T964", firmware == "v1.0.0.35" else {
      emit(["kind":"identity-mismatch","model":model,"firmware":firmware]); return
    }
    emit(["kind":"connected","model":model,"firmware":firmware])
    poll()
  }
  func poll() {
    guard ready, pending == nil, queue.isEmpty else { return }
    reading = [:]; queue = pollReqs
    if enforceGain && pollCount % gainEvery == 0 { queue += gainReqs }
    pollCount += 1; pump()
  }
  func pump() {
    guard pending == nil, let pp = p, let t = tx else { return }
    if queue.isEmpty { return }
    let r = queue.removeFirst(); pending = r; pendingSince = Date()
    #if PLYR_TRACE
    Wire.record("tx", Data(r.frame))
    #endif
    pp.writeValue(Data(r.frame), for: t, type: .withResponse)
  }
  func tick() {
    beacon.update()
    guard let r = pending, Date().timeIntervalSince(pendingSince) > 2 else { return }
    emit(["kind": "timeout", "key": r.key]); pending = nil
    queue = []; schedulePoll()
  }
  func schedulePoll() {
    let connection = generation
    DispatchQueue.main.asyncAfter(deadline: .now() + interval) {
      if self.generation == connection { self.poll() }
    }
  }

  func peripheral(_ pp: CBPeripheral, didUpdateValueFor ch: CBCharacteristic, error: Error?) {
    #if PLYR_TRACE
    Wire.record("rx", ch.value, error)
    #endif
    guard pp === p, error == nil else { return }
    let uuid = ch.uuid.uuidString
    if uuid == "2A24" || uuid == "2A26" {
      identity[uuid] = String(data:ch.value ?? Data(), encoding:.utf8)
      beginIfIdentified()
      return
    }
    guard uuid == rxU else { return }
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
    guard inner[0] == 5, inner.count == 4 + Int(inner[2]) + 256 * Int(inner[3]) else { return }
    if r.key == "aux-on" {
      guard let status = auxReply(inner) else { return }
      pending = nil
      emit(["kind":"aux-on-reply", "status":Int(status), "hex":hex(inner)])
      schedulePoll()
      return
    }
    if let a = r.addr {
      guard inner.count == 17, inner[6] == 0, Array(inner[9..<13]) == a else { return }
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
      guard backup(String(format:"%04X", id), bytes:d, slave:slave) else { return nil }
      pollCount = 0
      emit(["kind": "gain-write", "table": key, "attempt": gainTries[key]!, "before_prefix": String(hex(d).prefix(24))])
      return nvWrite(id, want, slave: slave)
    }
    return nil
  }
  func log(_ key: String, _ state: String) {
    if gainSeen[key] == state { return }
    gainSeen[key] = state; emit(["kind": key == "aux" ? "aux-policy" : "gain-state", "table": key, "state": state])
  }

  // Persist the exact previous value, including when 0900 implicitly rewrites F323.
  func backup(_ key: String, bytes: [UInt8], slave: Bool = false) -> Bool {
    do {
      let dir = FileManager.default.homeDirectoryForCurrentUser
        .appendingPathComponent("Library/Logs/plyr-crusher-persistence/guard-backups")
      try FileManager.default.createDirectory(at: dir, withIntermediateDirectories: true,
                                               attributes: [.posixPermissions: 0o700])
      let record: [String:Any] = ["time":iso.string(from: Date()), "target":slave ? "Slave" : "Master",
        "peer":p?.identifier.uuidString ?? "", "firmware":"SG200X v1.0.0.35",
        "key":key, "length":bytes.count, "hex":hex(bytes)]
      let file = dir.appendingPathComponent(UUID().uuidString + ".json")
      try JSONSerialization.data(withJSONObject: record).write(to: file, options: .atomic)
      return true
    } catch {
      emit(["kind":"backup-error","key":key,"error":String(describing:error)])
      return false
    }
  }

  func handleAlwaysOn(_ path: [UInt8], _ nv: [UInt8], ull: Int) -> Bool {
    guard let votes = reading["votes"], let line = reading["line"], let stream = reading["stream"],
          reading["setter"] == [0x4d,0x55,0x24,0x08],
          nv == [0,0x23,0xf3,2,0,0x30,0] || nv == [0,0x23,0xf3,2,0,0x31,0],
          path[1] <= 1 else { log("aux", "invalid-readback"); schedulePoll(); return true }
    let running = path[1] == 1 && votes[2] == 1 && line[0] == 4 && stream[0] == 3
    let frozen = nv[5] == 0x30
    if let previous = policy.checking {
      let ok = running && (previous == .hold ? frozen : !frozen)
      emit(["kind":"aux-verify", "action":previous.rawValue, "ok":ok,
            "path":Int(path[1]), "votes":hex(votes), "line":Int(line[0]),
            "stream":Int(stream[0]), "f323":hex(Array(nv.suffix(2)))])
      policy.checking = nil
      if !ok { nextAttempt = Date().addingTimeInterval(15) }
    }
    policy.renew(now: Date())
    let action = policy.decide(path:path[1], gate:path[3], busy:ull != 0 || votes[0] != 0 || votes[1] != 0,
                               running:running, frozen:frozen, freezeEnabled:freeze)
    log("aux", action.rawValue)
    // Mix and gain checks still run while a call or the dongle has priority, as they did before.
    guard action == .activate || action == .hold else { return false }
    guard Date() >= nextAttempt else {
      schedulePoll(); return true
    }
    if dryRun {
      emit(["kind":"would-aux","action":action.rawValue]); schedulePoll(); return true
    }
    guard backup("F323", bytes:Array(nv.suffix(2))) else { schedulePoll(); return true }
    if action == .activate { policy.activations += 1 } else { policy.freezes += 1 }
    policy.checking = action
    policy.lastWrite = Date()
    emit(["kind":"aux-write","action":action.rawValue,"before":hex(Array(nv.suffix(2)))])
    queue = [action == .activate ? auxOn : nvWriteReq(0x30)]
    pump()
    return true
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
    if handoff && !dryRun {
      if Date().timeIntervalSince(beacon.lastPoll) >= 15 { ownershipSince = Date() }
      beacon.lastPoll = Date()
      beacon.update()
      // Let the phone drain an in-flight verification before enabling setters.
      if beacon.phonePresent || beacon.observer?.isScanning != true ||
          beacon.advertised != true || Date().timeIntervalSince(ownershipSince) < 8 {
        schedulePoll(); return
      }
    }
    if alwaysOn && handleAlwaysOn(pa, nv, ull:ull) { return }
    // Freeze while aux works; unfreeze when start-up (or the aux key) left the path at 0 with F323 = "0".
    var nvTo: UInt8? = nil, why = ""
    if !alwaysOn && freeze && path == 1 && jack == 1 && !frozen { nvTo = 0x30; why = "freeze" }
    if !alwaysOn && freeze && path == 0 && frozen { nvTo = 0x31; why = "unfreeze; reseat the aux cable or plug the mic once" }
    if let to = nvTo {
      if nvAttempts >= 2 {
        if !nvGaveUp { emit(["kind": "nv-gave-up", "why": why, "f323": f323]); nvGaveUp = true }
      } else {
        nvAttempts += 1
        if dryRun { emit(["kind": "would-nv", "why": why, "f323_to": String(UnicodeScalar(to))]) }
        else {
          emit(["kind": "nv", "why": why, "f323": f323, "f323_to": String(UnicodeScalar(to)), "attempt": nvAttempts])
          guard nv.count == 7, nv.prefix(5).elementsEqual([0,0x23,0xf3,2,0]),
                nv[6] == 0, [0x30,0x31].contains(nv[5]),
                backup("F323",bytes:Array(nv.suffix(2))) else {
            emit(["kind":"freeze-backup-unavailable"]); schedulePoll(); return
          }
          queue = [nvWriteReq(to)]; pump(); return
        }
      }
    }
    if let w = gainFix() { queue = [w]; pump(); return }
    // Below 10 the target itself lowers the line-in gain, so only the ratio is checked there.
    let deviates = ratio != Int(safeRatio) || (safeRatio >= 10 && gain != 0)
    if (jack == 0 && policy.healthySamples == 0) || !deviates { attempts = 0; gaveUp = false; schedulePoll(); return }
    if attempts >= 2 {
      if !gaveUp { emit(["kind": "gave-up", "ratio": ratio, "line_in_gain": gain]); gaveUp = true }
      schedulePoll(); return
    }
    attempts += 1
    if dryRun { emit(["kind": "would-set", "ratio_to": Int(safeRatio), "ratio": ratio, "line_in_gain": gain]); schedulePoll(); return }
    guard let previous = reading["f601"], previous.count == 6,
          previous.prefix(5).elementsEqual([0,1,0xf6,1,0]), previous[5] <= 20,
          backup("F601", bytes:[previous[5]]) else {
      emit(["kind":"mix-backup-unavailable"]); schedulePoll(); return
    }
    emit(["kind": "set", "ratio_to": Int(safeRatio), "ratio": ratio, "line_in_gain": gain, "attempt": attempts, "ratio_raw": hex(rt)])
    queue = [setReq]; pump()
  }
  func peripheral(_ pp: CBPeripheral, didWriteValueFor ch: CBCharacteristic, error: Error?) {
    #if PLYR_TRACE
    Wire.record("ack", nil, error)
    #endif
    if let e = error { emit(["kind": "write-error", "msg": "\(e)"]) }
  }
}

let g = Guard(); g.c = CBCentralManager(delegate: g, queue: .main, options: [CBCentralManagerOptionShowPowerAlertKey: false])
if handoff && !dryRun { g.beacon.start() }
Timer.scheduledTimer(withTimeInterval: 0.25, repeats: true) { _ in g.tick() }
if let d = duration { DispatchQueue.main.asyncAfter(deadline: .now() + d) { emit(["kind": "end"]); exit(0) } }
RunLoop.main.run()
