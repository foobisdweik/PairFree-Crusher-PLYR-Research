// aux_status_bar: menu-bar item that shows the aux guard's BLE link state.
// The signed Workbench build adds route controls through XPC. Never acquire a BLE session here.
// The guard logs "connected"/"disconnected"/"bluetooth-state" (state 4 = Bluetooth off) on link changes,
// and "state" lines (aux_jack, ratio, line_in_gain) when the readings change.
import AppKit
#if PLYR_MENU
import WorkbenchIPC
import DeviceService
let routes = MainActor.assumeIsolated { MenuRoutes() }
#endif

let logPath = NSString(string: "~/Library/Logs/crusher-aux-guard.log").expandingTildeInPath
let bar = NSStatusBar.system.statusItem(withLength: NSStatusItem.variableLength)
let menu = NSMenu()
bar.menu = menu
NSApplication.shared.setActivationPolicy(.accessory)

func guardRunning() -> Bool {
  let p = Process(); p.executableURL = URL(fileURLWithPath: "/usr/bin/pgrep"); p.arguments = ["-f", "Helpers/aux_guard"]
  p.standardOutput = Pipe(); try? p.run(); p.waitUntilExit(); return p.terminationStatus == 0
}
func lastLines() -> [[String: Any]] {
  guard let h = FileHandle(forReadingAtPath: logPath) else { return [] }
  defer { try? h.close() }
  let size = (try? h.seekToEnd()) ?? 0
  try? h.seek(toOffset: size > 65536 ? size - 65536 : 0)
  let text = String(data: h.readDataToEndOfFile(), encoding: .utf8) ?? ""
  return text.split(separator: "\n").compactMap { try? JSONSerialization.jsonObject(with: Data($0.utf8)) as? [String: Any] }
}
@MainActor func refresh() {
  let ev = lastLines()
  var link = "unknown", detail = "no log yet"
  for e in ev.reversed() {
    let k = e["kind"] as? String
    if k == "connected" { link = "up"; break }
    if k == "disconnected" { link = "down"; break }
    if k == "bluetooth-state", (e["state"] as? Int) == 4 { link = "bt-off"; break }
    if k == "start" { link = "starting"; break }
  }
  let st = ev.last { ($0["kind"] as? String) == "state" }
  if let s = st { detail = "jack \(s["aux_jack"] ?? "?"), mix \(s["ratio"] ?? "?"), line-in gain word \(s["line_in_gain"] ?? "?")" }
  let alive = guardRunning()
  #if PLYR_MENU
  let title = alive ? "BLE · Legacy" : routes.title
  #else
  let title = !alive ? "BLE ✕" : link == "up" ? "BLE ●" : link == "bt-off" ? "BLE off" : "BLE ○"
  #endif
  bar.button?.title = title
  menu.removeAllItems()
  #if PLYR_MENU
  routes.populate(menu)
  defer { routes.addLifecycle(menu) }
  if !alive { return }
  menu.addItem(NSMenuItem.separator())
  #endif
  menu.addItem(withTitle: "Guard process: \(alive ? "running" : "NOT running")", action: nil, keyEquivalent: "")
  menu.addItem(withTitle: "BLE link: \(link)", action: nil, keyEquivalent: "")
  menu.addItem(withTitle: "Last reading: \(detail)", action: nil, keyEquivalent: "")
  #if !PLYR_MENU
  menu.addItem(NSMenuItem.separator())
  menu.addItem(withTitle: "Quit", action: #selector(NSApplication.terminate(_:)), keyEquivalent: "q")
  #endif
}
MainActor.assumeIsolated {
  refresh()
  #if PLYR_MENU
  routes.update()
  #endif
}
Timer.scheduledTimer(withTimeInterval: 2, repeats: true) { _ in
  #if PLYR_MENU
  Task { @MainActor in routes.update() }
  #else
  Task { @MainActor in refresh() }
  #endif
}
NSApplication.shared.run()
