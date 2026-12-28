// Read-only RACE over the 2.4 GHz dongle's vendor HID channel (usage page 0xFF13, report 0x06 out / 0x07 in).
// HID framing (from the Skull-HQ SDK, HidTransport.cpp): [0x06][RACE byte count][recipient][RACE frame], padded to 62 bytes.
// Recipient 0x00 = the dongle answers; 0x80 = the dongle forwards to the headset Master.
// Usage: swift dongle_hid_read.swift <kind> ...
//   read:0xADDR          dongle READ_ADDRESS (RACE 0x1680), four bytes, recipient 0x00
//   hs-read:0xADDR       same, recipient 0x80 (headset Master)
//   get:IIII[:PAYLOAD]   any RACE GET id to the dongle (recipient 0x00); only send GET ids
//   hs-get:IIII[:PAYLOAD] same, recipient 0x80 (the dongle forwards it to the headset Master)
// Replies are polled, not pushed: the Skull-HQ SDK calls HidD_GetInputReport for report 0x07, and on Linux the data
// sits in the FEATURE report (skullcandy-hq-apple-silicon/docs/PROTOCOL.md). So this polls GetReport (input, then feature).
//   hs-set-mix:N         the ONE state-changing kind: RACE 2C82 config 000B ratio N (0-20), recipient 0x80 (headset).
//                        Same inner frame as the approved BLE SET (downstream/live/mix/20-command.json). Needs user approval.
//   wait:MS              sleep MS milliseconds (lets the headset push the mix to the dongle before a re-read)
// Prints one JSON object per kind. Sends no other SET commands.
import Foundation
import IOKit.hid

let vid = 0x34F0, pid = 0x5320
var replies: [[UInt8]] = []

func hex(_ b: [UInt8]) -> String { b.map { String(format: "%02x", $0) }.joined() }
func bytes(_ s: Substring) -> [UInt8] { var o=[UInt8](); var i=s.startIndex; while i < s.endIndex, let j = s.index(i, offsetBy: 2, limitedBy: s.endIndex) { o.append(UInt8(s[i..<j], radix: 16)!); i = j }; return o }

func frame(_ kind: String) -> (recipient: UInt8, race: [UInt8], expect: UInt16, tag: [UInt8])? {
  if kind.hasPrefix("read:0x") || kind.hasPrefix("hs-read:0x") {
    let r: UInt8 = kind.hasPrefix("hs-") ? 0x80 : 0x00
    guard let a = UInt32(kind.split(separator: "x", maxSplits: 1)[1], radix: 16) else { return nil }
    return (r, [5,0x5a,8,0,0x80,0x16,0,0,UInt8(a & 255),UInt8((a>>8)&255),UInt8((a>>16)&255),UInt8((a>>24)&255)], 0x1680,
            [UInt8(a & 255),UInt8((a>>8)&255),UInt8((a>>16)&255),UInt8((a>>24)&255)])
  }
  if kind.hasPrefix("hs-set-mix:") {
    guard let n = UInt8(kind.dropFirst(11)), n <= 20 else { return nil }
    return (0x80, [5,0x5a,5,0,0x82,0x2c,0x0b,0,n], 0x2C82, [])
  }
  if kind.hasPrefix("get:") || kind.hasPrefix("hs-get:") {
    let r: UInt8 = kind.hasPrefix("hs-") ? 0x80 : 0x00
    let p = kind.split(separator: ":").dropFirst().map { $0 }; guard let id = UInt16(p[0], radix: 16) else { return nil }
    let pl = p.count > 1 ? bytes(p[1]) : []
    return (r, [5,0x5a,UInt8(2+pl.count),0,UInt8(id & 255),UInt8(id >> 8)] + pl, id, [])
  }
  return nil
}

let mgr = IOHIDManagerCreate(kCFAllocatorDefault, IOOptionBits(kIOHIDOptionsTypeNone))
IOHIDManagerSetDeviceMatching(mgr, [kIOHIDVendorIDKey: vid, kIOHIDProductIDKey: pid] as CFDictionary)
let openRes = IOHIDManagerOpen(mgr, IOOptionBits(kIOHIDOptionsTypeNone))
guard let set = IOHIDManagerCopyDevices(mgr) as? Set<IOHIDDevice>, let dev = set.first(where: { d in
  let pairs = IOHIDDeviceGetProperty(d, kIOHIDDeviceUsagePairsKey as CFString) as? [[String: Int]] ?? []
  return pairs.contains { $0[kIOHIDDeviceUsagePageKey] == 0xFF13 } }) else {
  print("{\"error\":\"dongle 34F0:5320 with usage page 0xFF13 not found\",\"manager_open\":\(openRes)}"); exit(1)
}
let devOpen = IOHIDDeviceOpen(dev, IOOptionBits(kIOHIDOptionsTypeNone))
if devOpen != kIOReturnSuccess { print("{\"error\":\"IOHIDDeviceOpen failed\",\"code\":\(devOpen)}"); exit(1) }
let inBuf = UnsafeMutablePointer<UInt8>.allocate(capacity: 64)
IOHIDDeviceRegisterInputReportCallback(dev, inBuf, 64, { _, _, _, _, id, report, len in
  replies.append([UInt8(id)] + Array(UnsafeBufferPointer(start: report, count: len)))
}, nil)
IOHIDDeviceScheduleWithRunLoop(dev, CFRunLoopGetMain(), CFRunLoopMode.defaultMode.rawValue)

var code: Int32 = 0
for kind in CommandLine.arguments.dropFirst() {
  if kind.hasPrefix("wait:"), let ms = Double(kind.dropFirst(5)) {
    let end = Date().addingTimeInterval(ms/1000); while Date() < end { CFRunLoopRunInMode(.defaultMode, 0.05, false) }
    print("{\"kind\":\"\(kind)\"}"); continue
  }
  guard let f = frame(kind) else { print("{\"kind\":\"\(kind)\",\"error\":\"bad kind\"}"); code = 1; continue }
  var out = [UInt8](repeating: 0, count: 62)
  out[0] = 0x06; out[1] = UInt8(f.race.count); out[2] = f.recipient
  for (i, b) in f.race.enumerated() { out[3+i] = b }
  replies.removeAll()
  let r = IOHIDDeviceSetReport(dev, kIOHIDReportTypeOutput, 0x06, out, out.count)
  let end = Date().addingTimeInterval(2)
  var match: [UInt8]? = nil
  while Date() < end && match == nil {
    CFRunLoopRunInMode(.defaultMode, 0.05, false)
    for t in [kIOHIDReportTypeInput, kIOHIDReportTypeFeature] {
      var buf = [UInt8](repeating: 0, count: 64); var n = CFIndex(64)
      if IOHIDDeviceGetReport(dev, t, 0x07, &buf, &n) == kIOReturnSuccess, n > 0, buf[1...].contains(where: { $0 != 0 }) {
        let rep = Array(buf[0..<n]); if replies.last != rep { replies.append(rep) }
      }
    }
    for rep in replies {
      // Find a 05 5B / 05 5D frame with the expected id anywhere in the report. A 1680 reply is
      // 05 5B len id(80 16) status 00 00 addr(4) data(4); require the address so a queued reply for another read is not taken.
      for i in 0..<max(0, rep.count-6) where rep[i] == 5 && (rep[i+1] == 0x5b || rep[i+1] == 0x5d) && (UInt16(rep[i+4]) | UInt16(rep[i+5]) << 8) == f.expect
        && (f.tag.isEmpty || (i+13 <= rep.count && Array(rep[i+9..<i+13]) == f.tag)) {
        let n = Int(rep[i+2]) | Int(rep[i+3]) << 8; match = Array(rep[i..<min(rep.count, i+4+n)]); break
      }
      if match != nil { break }
    }
  }
  if match == nil { code = 3 }
  let obj: [String: Any] = ["kind": kind, "recipient": String(format: "0x%02x", f.recipient), "sent": hex(out), "set_report": r,
                            "reply": match.map(hex) ?? NSNull(), "all_reports": replies.map(hex)]
  print(String(data: try! JSONSerialization.data(withJSONObject: obj, options: [.sortedKeys]), encoding: .utf8)!)
}
IOHIDDeviceClose(dev, IOOptionBits(kIOHIDOptionsTypeNone))
exit(code)
