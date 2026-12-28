import AppKit
import DeviceService
import WorkbenchIPC

@MainActor
final class MenuRoutes: NSObject {
    private let application = URL(fileURLWithPath: "/Applications/PLYR Workbench.app")
    private var latest: ServiceState?
    private var updating = false
    private var pending = false

    var title: String {
        guard let latest, latest.connected else { return "PLYR ○" }
        return latest.audioInterface?.title ?? "PLYR ●"
    }

    private func client() throws -> WorkbenchClient {
        guard let team = Bundle(url: application)?.object(forInfoDictionaryKey: "WorkbenchSigningTeam") as? String
        else { throw WorkbenchFault("Signed Workbench installation required.") }
        return try WorkbenchClient(service: WorkbenchWire.userService, team: team)
    }

    func update() {
        guard !updating, !pending else { return }
        updating = true
        Task {
            defer { updating = false }
            do {
                let connection = try client()
                latest = try await connection.request(WireRequest("status"))
            } catch { latest = nil }
            refresh()
        }
    }

    func populate(_ menu: NSMenu) {
        menu.autoenablesItems = false
        func label(_ text: String) {
            let item = menu.addItem(withTitle: text, action: nil, keyEquivalent: "")
            item.isEnabled = false
        }
        label("Audio Interface")
        for mode in AudioInterface.allCases {
            let button = menu.addItem(withTitle: mode.title + "…", action: #selector(selectMode(_:)), keyEquivalent: "")
            button.target = self
            button.representedObject = mode.rawValue
            button.state = mode == latest?.audioInterface ? .on : .off
        }
        menu.addItem(.separator())
        if let latest {
            label(latest.connected ? latest.pathSummary : latest.status)
            let item = menu.addItem(withTitle: latest.guardStatus, action: nil, keyEquivalent: "")
            item.isEnabled = false
            item.toolTip = latest.guardStatus
            if let output = latest.outputStatus, !output.isEmpty { label(output) }
            if latest.connected {
                menu.addItem(withTitle: "Disconnect Headset", action: #selector(disconnect), keyEquivalent: "").target = self
            } else {
                menu.addItem(withTitle: "Connect Headset", action: #selector(connect), keyEquivalent: "").target = self
            }
            let bleOnly = menu.addItem(withTitle: "BLE Only", action: #selector(toggleBLEOnly), keyEquivalent: "")
            bleOnly.target = self
            bleOnly.state = latest.bleOnly == true ? .on : .off
            bleOnly.toolTip = ServiceState.bleOnlyHelp
            let gain = menu.addItem(withTitle: "AUX Gain +5 dB", action: #selector(toggleGain), keyEquivalent: "")
            gain.target = self
            gain.state = latest.lineInGain == .boosted ? .on : latest.lineInGain == .custom ? .mixed : .off
            gain.isEnabled = latest.lineInGain != nil
            gain.toolTip = ServiceState.lineInGainHelp
            if let status = latest.lineInStatus { label(status) }
        } else {
            label("No answer from the helper")
            label("Restart this item, or check the helper in Workbench")
        }
        menu.addItem(withTitle: "Open Workbench", action: #selector(openApp), keyEquivalent: "").target = self
    }

    func addLifecycle(_ menu: NSMenu) {
        menu.addItem(.separator())
        menu.addItem(withTitle: "Restart Menu Bar Item", action: #selector(restart), keyEquivalent: "").target = self
        let item = menu.addItem(withTitle: "Quit Menu Bar Item", action: #selector(quit), keyEquivalent: "q")
        item.target = self
        item.toolTip = "Returns at the next login. The helper and AUX guard keep running."
    }

    @objc private func restart() { perform(MenuLifecycle.restart) }

    @objc private func quit() { perform(MenuLifecycle.quit) }

    private func perform(_ action: () throws -> Void) {
        do { try action() } catch {
            let alert = NSAlert()
            alert.messageText = "PLYR Workbench"
            alert.informativeText = error.localizedDescription
            alert.runModal()
        }
    }

    @objc private func openApp() { NSWorkspace.shared.open(application) }

    @objc private func disconnect() {
        performRequest(WireRequest("disconnect"))
    }

    @objc private func connect() {
        performRequest(WireRequest("connect"))
    }

    @objc private func toggleBLEOnly(_ sender: NSMenuItem) {
        performRequest(WireRequest("bleOnly", enabled: sender.state != .on))
    }

    @objc private func toggleGain(_ sender: NSMenuItem) {
        performRequest(WireRequest("lineInBoost", enabled: sender.state != .on))
    }

    @objc private func selectMode(_ sender: NSMenuItem) {
        guard let value = sender.representedObject as? String, let mode = AudioInterface(rawValue: value) else { return }
        let alert = NSAlert()
        alert.messageText = mode.title
        let session = latest?.sessionID
        alert.informativeText = mode.explanation + "\n\n" + AudioInterface.notice
        if mode == .bluetooth, latest?.bleOnly == true {
            alert.informativeText = ServiceState.bleOnlyNoMacSound + "\n\n" + alert.informativeText
        }
        if session == nil {
            alert.informativeText += "\n\nConnect with Workbench first. Stop competing Mac and Android guards before connecting."
            alert.addButton(withTitle: "OK")
        } else {
            alert.addButton(withTitle: "Cancel")
            alert.addButton(withTitle: "Apply")
        }
        NSApp.activate(ignoringOtherApps: true)
        guard alert.runModal() == .alertSecondButtonReturn, let session else { return }
        performRequest(WireRequest("interface", ids: [value, session.uuidString]))
    }

    private func performRequest(_ request: WireRequest) {
        guard !pending else { return }
        pending = true
        Task {
            defer { pending = false; update() }
            do {
                let connection = try client()
                let _: Bool = try await connection.request(WireRequest("visibility", enabled: true))
                let _: Bool = try await connection.request(request)
                let _: Bool = try await connection.request(WireRequest("visibility", enabled: false))
            } catch {
                let alert = NSAlert()
                alert.messageText = "PLYR Workbench"
                alert.informativeText = error.localizedDescription
                alert.runModal()
            }
        }
    }
}
