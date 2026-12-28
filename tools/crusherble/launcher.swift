// CrusherBLE launcher: the main executable of CrusherBLE.app.
// Why it exists: macOS TCC (the privacy permission system) charges Bluetooth use to the "responsible" app.
// The agent shell's responsible app has no NSBluetoothAlwaysUsageDescription, so TCC kills any CoreBluetooth
// call made from it. This bundle has that key. Started with `open`, it is its own responsible app, and the
// tools it starts from Contents/Helpers inherit its Bluetooth grant.
// Usage (through ble.sh): CrusherBLE <tool> [args...]; exit status goes to the file in $CRUSHERBLE_STATUS.
import Foundation
import AVFoundation
import CoreBluetooth
import IOKit.hid

let args = Array(CommandLine.arguments.dropFirst())

// One-time setup: ask macOS for every permission this app may need, so later runs do not stop at a prompt.
// Prompts appear once each; the answers are stored by TCC against this app's signature.
// Not requested here (no prompt API; granted on first use or by hand in System Settings): system audio capture,
// Apple Events (per target app), local network.
final class BTAsk: NSObject, CBCentralManagerDelegate {
  var m: CBCentralManager?; var done: (String) -> Void
  init(_ d: @escaping (String) -> Void) { done = d; super.init(); m = CBCentralManager(delegate: self, queue: .main) }
  func centralManagerDidUpdateState(_ c: CBCentralManager) { if c.state != .unknown && c.state != .resetting { done("bluetooth: auth \(CBManager.authorization.rawValue) state \(c.state.rawValue)") } }
}
if args.first == "--request-permissions" {
  var lines: [String] = []; var pending = 2
  func note(_ s: String) { lines.append(s); pending -= 1; if pending == 0 { finishAsk() } }
  func finishAsk() {
    let im = IOHIDCheckAccess(kIOHIDRequestTypeListenEvent)
    lines.append("input monitoring: \(im == kIOHIDAccessTypeGranted ? "granted" : im == kIOHIDAccessTypeDenied ? "denied" : "unknown")")
    print(lines.joined(separator: "\n")); if let f = ProcessInfo.processInfo.environment["CRUSHERBLE_STATUS"] { try? "0\n".write(toFile: f, atomically: true, encoding: .utf8) }; exit(0)
  }
  _ = IOHIDRequestAccess(kIOHIDRequestTypeListenEvent)   // Input Monitoring: read keyboard-class HID input reports
  let bt = BTAsk { note($0) }
  AVCaptureDevice.requestAccess(for: .audio) { ok in DispatchQueue.main.async { note("microphone: \(ok ? "granted" : "denied")") } }
  DispatchQueue.main.asyncAfter(deadline: .now() + 120) { lines.append("timeout waiting for answers"); _ = bt; finishAsk() }
  RunLoop.main.run()
}
let statusFile = ProcessInfo.processInfo.environment["CRUSHERBLE_STATUS"]
func done(_ code: Int32) -> Never {
  if let f = statusFile { try? "\(code)\n".write(toFile: f, atomically: true, encoding: .utf8) }
  exit(code)
}
guard let tool = args.first, !tool.contains("/"), !tool.hasPrefix(".") else {
  FileHandle.standardError.write("usage: CrusherBLE <tool> [args...]\n".data(using: .utf8)!); done(64)
}
let helpers = Bundle.main.bundleURL.appendingPathComponent("Contents/Helpers")
let exe = helpers.appendingPathComponent(tool)
guard FileManager.default.isExecutableFile(atPath: exe.path) else {
  FileHandle.standardError.write("no tool \(tool) in \(helpers.path)\n".data(using: .utf8)!); done(66)
}
let p = Process()
p.executableURL = exe
p.arguments = Array(args.dropFirst())
if let cwd = ProcessInfo.processInfo.environment["CRUSHERBLE_CWD"] { p.currentDirectoryURL = URL(fileURLWithPath: cwd) }
do { try p.run() } catch { FileHandle.standardError.write("spawn failed: \(error)\n".data(using: .utf8)!); done(70) }
p.waitUntilExit()
done(p.terminationStatus)
