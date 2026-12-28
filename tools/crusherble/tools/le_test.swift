// le_test: can the Mac control the headset over Low Energy (LE) with classic Bluetooth off?
//
//   ble.sh le_test [--hold SECONDS] [--aux-on]
//
// 1. Bring the classic link up, scan for the headset's LE advertisement and connect to it.
// 2. Check model and firmware, then read state through the Master relay.
// 3. Close the classic link. Keep reading for --hold seconds and see whether LE survives.
// 4. If it survives, disconnect LE and look for it again with classic still off.
// 5. Restore the classic link.
//
// Changes made: it closes and reopens the classic link. With --aux-on it also sends the one
// verified AUX-path ON command (0900, module 0x000A, value 1), once, and reads the path back.
// The headset itself then rewrites its saved path (NVKEY F323), so the tool logs F323 before
// and after. Applying AUX in PLYR Workbench puts F323 back to the guard's value.
// It never sends OFF and never sends an NVKEY, gain or mix write.
//
// CoreBluetooth does not say which transport carries a connection. Check bluetoothd's
// "App ready ... transport: le|classic" log line for local.plyr.crusherble after a run.
import CoreBluetooth
import Foundation
import IOBluetooth

let leName = "BLE-CRUSHER PLYR 720"
let classicName = "CRUSHER PLYR 720 XBOX"
let service = CBUUID(string: "5052494D-2DAB-0341-6972-6F6861424C45")
let txID = CBUUID(string: "43484152-2DAB-3241-6972-6F6861424C45")
let rxID = CBUUID(string: "43484152-2DAB-3141-6972-6F6861424C45")
let infoID = CBUUID(string: "180A"), modelID = CBUUID(string: "2A24"), firmwareID = CBUUID(string: "2A26")
let pathWord: UInt32 = 0x0420F43C

struct Failure: Error, CustomStringConvertible { let description: String }

func trace(_ direction: String, _ data: Data?, _ error: Error? = nil) {
  #if PLYR_TRACE
  Wire.record(direction, data, error)
  #endif
}

let started = Date()
func log(_ kind: String, _ fields: [String: Any] = [:]) {
  var row = fields
  row["kind"] = kind
  row["t"] = (Date().timeIntervalSince(started) * 1000).rounded() / 1000
  row["time"] = Date().timeIntervalSince1970
  let data = try! JSONSerialization.data(withJSONObject: row, options: [.sortedKeys])
  FileHandle.standardOutput.write(data + Data([10]))
}

func le16(_ v: Int) -> [UInt8] { [UInt8(v & 255), UInt8(v >> 8 & 255)] }
func number(_ b: [UInt8], _ i: Int) -> Int { Int(b[i]) | Int(b[i + 1]) << 8 }
func race(_ command: Int, _ arguments: [UInt8]) -> [UInt8] {
  [5, 0x5A] + le16(arguments.count + 2) + le16(command) + arguments
}

// The inner frame of a Master-relay reply to `command`, or nil for any other frame.
func relayReply(_ f: [UInt8], command: Int) -> [UInt8]? {
  guard f.count >= 14, f[0] == 5, f[1] == 0x5D, number(f, 4) == 0x0D01, number(f, 6) == 0x0200 else { return nil }
  let inner = Array(f[8...])
  guard inner[0] == 5, inner[1] == 0x5B, inner.count == number(inner, 2) + 4, number(inner, 4) == command else { return nil }
  return inner
}

// Split notifications into whole frames. A notification can hold part of one or several.
func takeFrames(_ buffer: inout [UInt8]) -> [[UInt8]] {
  var out: [[UInt8]] = []
  while buffer.count >= 4 {
    let length = number(buffer, 2)
    guard buffer[0] == 5, (0x5A...0x5D).contains(buffer[1]), (2...512).contains(length) else { buffer.removeFirst(); continue }
    guard buffer.count >= length + 4 else { break }
    out.append(Array(buffer[..<(length + 4)]))
    buffer.removeFirst(length + 4)
  }
  return out
}

@MainActor
final class Rig: NSObject, @preconcurrency CBCentralManagerDelegate, @preconcurrency CBPeripheralDelegate {
  var central: CBCentralManager!
  var seen: [UUID: CBPeripheral] = [:]
  var adverts = 0
  var link: CBPeripheral?
  var up = false
  var lost: String?
  var tx: CBCharacteristic?, rx: CBCharacteristic?
  var model: String?, firmware: String?
  var buffer: [UInt8] = [], frames: [[UInt8]] = []
  var acked = false, writeError: Error?, subscribeError: Error?

  func start() {
    central = CBCentralManager(delegate: self, queue: .main, options: [CBCentralManagerOptionShowPowerAlertKey: false])
  }

  func wait(_ seconds: Double, until done: () -> Bool) async -> Bool {
    let end = Date().addingTimeInterval(seconds)
    while !done() {
      if Date() > end { return false }
      try? await Task.sleep(nanoseconds: 10_000_000)
    }
    return true
  }

  // MARK: classic link

  var classic: IOBluetoothDevice? {
    let paired = (IOBluetoothDevice.pairedDevices() as? [IOBluetoothDevice] ?? []).filter { $0.name == classicName }
    return paired.count == 1 ? paired[0] : nil
  }
  var classicUp: Bool { classic?.isConnected() ?? false }

  @objc func connectionComplete(_ device: IOBluetoothDevice, status: IOReturn) {
    log("classic-open-result", ["status": Int(status)])
  }

  func setClassic(_ on: Bool) async throws {
    guard let device = classic else { throw Failure(description: "expected one paired \(classicName)") }
    if device.isConnected() != on {
      log(on ? "classic-open" : "classic-close",
          ["request": Int(on ? device.openConnection(self) : device.closeConnection())])
    }
    guard await wait(20, until: { self.classicUp == on }) else { throw Failure(description: "classic link did not turn \(on ? "on" : "off")") }
    log("classic", ["up": on])
  }

  // MARK: LE link

  func scan(_ seconds: Double) async -> CBPeripheral? {
    seen = [:]
    adverts = 0
    central.scanForPeripherals(withServices: nil, options: [CBCentralManagerScanOptionAllowDuplicatesKey: true])
    _ = await wait(seconds, until: { !self.seen.isEmpty })
    if !seen.isEmpty { _ = await wait(2, until: { false }) }
    central.stopScan()
    log("scan", ["found": seen.keys.map(\.uuidString).sorted(), "adverts": adverts, "classic": classicUp])
    return seen.count == 1 ? seen.values.first : nil
  }

  func connect(_ device: CBPeripheral, limit: Double) async throws {
    (tx, rx, model, firmware, lost, subscribeError) = (nil, nil, nil, nil, nil, nil)
    buffer = []
    up = false
    link = device
    device.delegate = self
    central.connect(device, options: nil)
    guard await wait(limit, until: { self.up || self.lost != nil }), up else {
      central.cancelPeripheralConnection(device)
      throw Failure(description: "LE connect failed: \(lost ?? "timed out")")
    }
    log("le-connected", ["id": device.identifier.uuidString, "classic": classicUp])
    device.discoverServices([service, infoID])
    // Allow time to answer a macOS pairing request.
    guard await wait(45, until: { self.lost != nil || self.subscribeError != nil ||
                                  (self.rx?.isNotifying == true && self.model != nil && self.firmware != nil) }),
          lost == nil, subscribeError == nil else {
      throw Failure(description: "session setup failed: \(lost ?? subscribeError.map { "\($0)" } ?? "timed out")")
    }
    log("identity", ["model": model ?? "", "firmware": firmware ?? ""])
    guard model == "S6PXW-T964", firmware == "v1.0.0.35" else { throw Failure(description: "unknown model or firmware") }
  }

  func disconnect() async {
    guard let device = link else { return }
    if up, let rx, rx.isNotifying {
      device.setNotifyValue(false, for: rx)
      _ = await wait(5, until: { !rx.isNotifying || !self.up })
    }
    central.cancelPeripheralConnection(device)
    _ = await wait(5, until: { !self.up })
    link = nil
  }

  // One request at a time, never retried.
  func exchange(_ inner: [UInt8], command: Int, accept: ([UInt8]) -> Bool) async throws -> [UInt8] {
    guard up, let link, let tx else { throw Failure(description: "LE link is down: \(lost ?? "")") }
    frames = []
    (acked, writeError) = (false, nil)
    let packet = Data([5, 0x5A] + le16(inner.count + 4) + le16(0x0D01) + [0, 2] + inner)
    trace("tx", packet)
    link.writeValue(packet, for: tx, type: .withResponse)
    var reply: [UInt8]?
    let finished = await wait(4, until: {
      reply = self.frames.lazy.compactMap { relayReply($0, command: command) }.first(where: accept)
      return !self.up || self.writeError != nil || (self.acked && reply != nil)
    })
    guard finished, up, writeError == nil, let reply else {
      throw Failure(description: "no reply: \(lost ?? writeError.map { "\($0)" } ?? "timed out")")
    }
    return reply
  }

  func word(_ address: UInt32) async throws -> [UInt8] {
    let bytes = (0..<4).map { UInt8(truncatingIfNeeded: address >> ($0 * 8)) }
    let r = try await exchange(race(0x1680, [0, 0] + bytes), command: 0x1680) { $0.count == 17 && Array($0[9..<13]) == bytes }
    guard r[6] == 0 else { throw Failure(description: "read status \(r[6])") }
    return Array(r[13...])
  }

  // The saved AUX path, two bytes.
  func savedPath() async throws -> [UInt8] {
    let r = try await exchange(race(0x0A0C, [0x23, 0xF3, 0, 1]), command: 0x0A0C) { $0.count >= 9 && number($0, 7) == 0xF323 }
    guard r[6] == 0, r.count == 13, number(r, 9) == 2 else { throw Failure(description: "F323 read failed") }
    return Array(r[11...])
  }

  func auxOn() async throws {
    let before = try await word(pathWord), savedBefore = try await savedPath()
    log("aux-before", ["path_word": before.map { Int($0) }, "F323": savedBefore.map { Int($0) }])
    let r = try await exchange(race(0x0900, [10, 0, 1]), command: 0x0900) { $0.count == 9 && number($0, 6) == 10 }
    log("aux-on", ["status": Int(r[8]), "classic": classicUp])
    let after = try await word(pathWord), savedAfter = try await savedPath()
    log("aux-after", ["path_word": after.map { Int($0) }, "F323": savedAfter.map { Int($0) }])
  }

  // Read the path word repeatedly. Return false when the LE link ends or a read fails.
  func hold(_ seconds: Double, label: String) async -> Bool {
    let begin = Date()
    var times: [Double] = [], last: [UInt8] = [], failure: String?, classicSeen = false
    while Date().timeIntervalSince(begin) < seconds {
      let t = Date()
      do { last = try await word(pathWord) } catch { failure = "\(error)"; break }
      times.append(Date().timeIntervalSince(t) * 1000)
      if classicUp { classicSeen = true }
      if times.count % 100 == 0 { log("holding", ["phase": label, "reads": times.count, "classic": classicUp]) }
    }
    let sorted = times.sorted()
    log("hold", ["phase": label, "reads": times.count, "seconds": Date().timeIntervalSince(begin).rounded(),
                 "median_ms": sorted.isEmpty ? -1 : sorted[sorted.count / 2].rounded(),
                 "max_ms": (sorted.last ?? -1).rounded(), "path_word": last.map { Int($0) },
                 "classic_seen": classicSeen, "failure": failure ?? "none"])
    return failure == nil
  }

  // MARK: delegates

  func centralManagerDidUpdateState(_ c: CBCentralManager) { log("bluetooth", ["state": c.state.rawValue]) }
  func centralManager(_ c: CBCentralManager, didDiscover p: CBPeripheral, advertisementData a: [String: Any], rssi: NSNumber) {
    guard (a[CBAdvertisementDataLocalNameKey] as? String ?? p.name) == leName else { return }
    adverts += 1
    if seen.updateValue(p, forKey: p.identifier) == nil {
      log("advert", ["id": p.identifier.uuidString, "rssi": rssi.intValue, "classic": classicUp,
                     "connectable": a[CBAdvertisementDataIsConnectable] as? Bool ?? false])
    }
  }
  func centralManager(_ c: CBCentralManager, didConnect p: CBPeripheral) { if p === link { up = true } }
  func centralManager(_ c: CBCentralManager, didFailToConnect p: CBPeripheral, error: Error?) { ended(p, error) }
  func centralManager(_ c: CBCentralManager, didDisconnectPeripheral p: CBPeripheral, error: Error?) { ended(p, error) }
  func ended(_ p: CBPeripheral, _ error: Error?) {
    guard p === link else { return }
    up = false
    lost = error.map { "\($0)" } ?? "disconnected"
    log("le-ended", ["reason": lost ?? "", "classic": classicUp])
  }
  func peripheral(_ p: CBPeripheral, didDiscoverServices error: Error?) {
    for s in p.services ?? [] { p.discoverCharacteristics(nil, for: s) }
  }
  func peripheral(_ p: CBPeripheral, didDiscoverCharacteristicsFor s: CBService, error: Error?) {
    for c in s.characteristics ?? [] {
      switch c.uuid {
      case txID: tx = c
      case rxID: rx = c; p.setNotifyValue(true, for: c)
      case modelID, firmwareID: p.readValue(for: c)
      default: break
      }
    }
  }
  func peripheral(_ p: CBPeripheral, didUpdateNotificationStateFor c: CBCharacteristic, error: Error?) {
    trace(c.isNotifying ? "subscribed" : "unsubscribed", nil, error)
    if let error { subscribeError = error }
  }
  func peripheral(_ p: CBPeripheral, didWriteValueFor c: CBCharacteristic, error: Error?) {
    trace("ack", nil, error)
    acked = true
    writeError = error
  }
  func peripheral(_ p: CBPeripheral, didUpdateValueFor c: CBCharacteristic, error: Error?) {
    guard let value = c.value, error == nil else { return }
    switch c.uuid {
    case modelID: model = String(data: value, encoding: .utf8)
    case firmwareID: firmware = String(data: value, encoding: .utf8)
    case rxID:
      trace("rx", value)
      buffer += value
      frames += takeFrames(&buffer)
    default: break
    }
  }

  // MARK: the experiment

  func run(hold seconds: Double, aux: Bool) async throws {
    guard await wait(5, until: { self.central.state == .poweredOn }) else { throw Failure(description: "Bluetooth is unavailable") }
    try await setClassic(true)
    guard let device = await scan(20) else { throw Failure(description: "expected one advertising headset, found \(seen.count)") }
    try await connect(device, limit: 15)
    guard await hold(5, label: "classic on") else { throw Failure(description: "reads failed with classic on") }

    try await setClassic(false)
    var survived = await hold(seconds, label: "classic off")
    if survived, aux { try await auxOn() }
    log("result", ["question": "LE survives classic off", "answer": survived && !classicUp])
    await disconnect()

    // A pending connect also catches advertisements that a scan does not report.
    try await setClassic(false)
    let again = await scan(20)
    do {
      try await connect(again ?? device, limit: 20)
      survived = await hold(5, label: "reconnected, classic off")
    } catch {
      log("reconnect-failed", ["error": "\(error)"])
      survived = false
    }
    log("result", ["question": "LE reconnects with classic off", "answer": survived && !classicUp, "advertised": again != nil])
    await disconnect()
  }
}

// Workbench must not hold the headset at the same time.
func workbenchIdle() -> Bool {
  let p = Process(), out = Pipe()
  p.executableURL = URL(fileURLWithPath: "/Applications/PLYR Workbench.app/Contents/MacOS/plyr-workbench")
  p.arguments = ["status"]
  p.standardOutput = out
  p.standardError = FileHandle.nullDevice
  guard (try? p.run()) != nil else { return true }  // not installed
  let data = out.fileHandleForReading.readDataToEndOfFile()
  p.waitUntilExit()
  let result = (try? JSONSerialization.jsonObject(with: data) as? [String: Any])?["result"] as? [String: Any]
  return result?["status"] as? String == "Disconnected"
}

var seconds = 60.0, aux = false
var arguments = Array(CommandLine.arguments.dropFirst())
if arguments == ["--self-test"] {
  // Offline check against the frames recorded from this headset.
  func bytes(_ hex: String) -> [UInt8] {
    stride(from: 0, to: hex.count, by: 2).map { UInt8(hex.dropFirst($0).prefix(2), radix: 16)! }
  }
  var stream = bytes("055b0300010d00" + "055d1500010d0002055b0d0080160000003cf4200405011e01" + "055d15")
  let parsed = takeFrames(&stream)
  precondition(parsed.count == 2 && stream.count == 3)
  precondition(relayReply(parsed[0], command: 0x1680) == nil)
  let inner = relayReply(parsed[1], command: 0x1680)!
  precondition(inner.count == 17 && inner[6] == 0 && Array(inner[9..<13]) == [0x3C, 0xF4, 0x20, 0x04])
  precondition(Array(inner[13...]) == [5, 1, 0x1E, 1])
  precondition(race(0x0900, [10, 0, 1]) == bytes("055a050000090a0001"))
  print("self-test passed")
  exit(0)
}
while let flag = arguments.first {
  arguments.removeFirst()
  if flag == "--aux-on" { aux = true }
  else if flag == "--hold", let v = arguments.first.flatMap(Double.init), (5...600).contains(v) { seconds = v; arguments.removeFirst() }
  else { FileHandle.standardError.write(Data("usage: le_test [--hold 5...600] [--aux-on]\n".utf8)); exit(64) }
}
guard workbenchIdle() else {
  FileHandle.standardError.write(Data("Choose Disconnect Headset in PLYR Workbench first.\n".utf8))
  exit(1)
}
let (holdSeconds, sendAux) = (seconds, aux)
Task { @MainActor in
  let rig = Rig()
  rig.start()
  var code: Int32 = 0
  do { try await rig.run(hold: holdSeconds, aux: sendAux) } catch {
    log("stopped", ["error": "\(error)"])
    code = 1
  }
  await rig.disconnect()
  do { try await rig.setClassic(true) } catch { log("classic-not-restored", ["error": "\(error)"]); code = 1 }
  exit(code)
}
RunLoop.main.run()
