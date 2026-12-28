import UIKit
import CoreBluetooth
import ActivityKit
import SwiftUI

private let service = CBUUID(string:"5052494D-2DAB-0341-6972-6F6861424C45")
private let txID = CBUUID(string:"43484152-2DAB-3241-6972-6F6861424C45")
private let rxID = CBUUID(string:"43484152-2DAB-3141-6972-6F6861424C45")
private let info = CBUUID(string:"180A")
private let model = CBUUID(string:"2A24"), version = CBUUID(string:"2A26")
private let lease = CBUUID(string:"C9937BF4-6BF7-42F0-AF61-09FCE409DE01")
private let stateID = CBUUID(string:"C9937BF4-6BF7-42F0-AF61-09FCE409DE02")
private let macActive = CBUUID(string:"A40D5BFB-2698-4BE9-A073-BD76E7A3122F")
private let macRequest = CBUUID(string:"559FC88E-C271-4E72-B6E0-F3C6F9FFBC02")
private let androidClaim = CBUUID(string:"D1626CE6-2381-46ED-AA47-2AEE85A177F3")
private let name = "BLE-CRUSHER PLYR 720"
private let defaults = UserDefaults.standard
private var now: Double { ProcessInfo.processInfo.systemUptime }
enum Mode: String { case off, monitor, automatic }

final class Controller: NSObject, ObservableObject, CBCentralManagerDelegate, CBPeripheralDelegate {
    static let shared = Controller()
    @Published private(set) var mode = Mode(rawValue:defaults.string(forKey:"mode") ?? "") ?? .off
    @Published var title = "Guard stopped", detail = "Your headset settings stay in place."
    @Published var healthy = false, live = false
    @Published var events = [String]()
    @Published var observed: Date?
    @Published var last: Route?
    @Published var owner = "None"
    private var manager: CBCentralManager!
    private var mac = Priority(), phone = Priority()
    private var peers = [UUID:CBPeripheral](), seen = [UUID:Double]()
    private var channels = [UUID:CBCharacteristic]()
    private var ranks = [UUID:UInt8]()
    private var headset: CBPeripheral?, candidate: CBPeripheral?, tx: CBCharacteristic?
    private var identity = Set<CBUUID>(), subscribed = false
    private var started = 0.0, nextPoll = 0.0, since = 0.0, began = 0.0, lastLive = 0.0
    private var retry = 0.0, ready = false, active = false, blocked = false
    private var stream = Stream(), policy = Policy()
    private var queue = [Command](), pending: Command?, reads = [Command:Bytes]()
    private var timer: Timer?
    private var task = UIBackgroundTaskIdentifier.invalid
    private var pinned: UUID? { defaults.string(forKey:"headset").flatMap(UUID.init(uuidString:)) }
    private var priority: String? { mac.holds(now) ? "Mac" : phone.holds(now) ? "A17" : nil }

    func log(_ text: String) {
        let stamp = Date().formatted(date:.omitted,time:.standard)
        events = Array((["\(stamp)  \(text)"]+events).prefix(20))
        try? Journal.append("events.log",text)
        NSLog("PLYR %@",text)
    }
    private var content: ActivityContent<GuardStatus.ContentState> {
        ActivityContent(state:.init(title:title,detail:detail,healthy:healthy),staleDate:Date().addingTimeInterval(60))
    }
    func activity(_ enable: Bool) {
        if !enable {
            for a in Activity<GuardStatus>.activities { Task {await a.end(nil,dismissalPolicy:.immediate)} }
            live = false
        } else if Activity<GuardStatus>.activities.isEmpty {
            do {
                _ = try Activity.request(attributes:GuardStatus(),content:content,pushType:nil)
                live = true
            } catch { log("Live Activity unavailable • \(error.localizedDescription)") }
        } else { live = true }
    }
    private func status(_ t: String, _ d: String, _ ok: Bool = false) {
        let changed = title != t || detail != d || healthy != ok
        if changed { title = t; detail = d; healthy = ok; log(t+" • "+d) }
        if changed || now-lastLive>35 {
            lastLive = now
            let update = content
            let activities = Activity<GuardStatus>.activities
            live = !activities.isEmpty
            for a in activities { Task {await a.update(update)} }
        }
    }
    func start(_ newMode: Mode, interactive: Bool = false) {
        mode = newMode
        defaults.set(mode.rawValue,forKey:"mode")
        if mode == .off {
            activity(false)
            if manager?.state == .poweredOn {
                manager.stopScan()
                for p in peers.values {manager.cancelPeripheralConnection(p)}
            }
            peers.removeAll(); channels.removeAll(); seen.removeAll(); ranks.removeAll()
            reset(); timer?.invalidate(); timer = nil; owner = "None"
            status("Guard stopped","Your headset settings stay in place.")
            return
        }
        if manager == nil {
            manager = CBCentralManager(delegate:self,queue:.main,options:[CBCentralManagerOptionRestoreIdentifierKey:"plyr.central"])
        }
        if timer == nil { timer = Timer.scheduledTimer(withTimeInterval:1,repeats:true) { [weak self] _ in self?.tick() } }
        if manager.state == .poweredOn { scan(); tick() }
        else { status("Waiting for Bluetooth","Allow Bluetooth access to guard AUX.") }
        if interactive {activity(true)}
    }
    func centralManager(_ central: CBCentralManager, willRestoreState dict: [String:Any]) {
        for p in dict[CBCentralManagerRestoredStatePeripheralsKey] as? [CBPeripheral] ?? [] {
            if p.identifier == pinned {candidate = p}
            else {peers[p.identifier] = p; seen[p.identifier] = now}
            p.delegate = self
        }
        log("Restored Bluetooth session")
    }
    func centralManagerDidUpdateState(_ central: CBCentralManager) {
        guard mode != .off else {return}
        if central.state == .poweredOn {
            for p in peers.values where p.state == .connected {p.discoverServices([lease])}
            scan(); tick()
        } else {
            reset(); peers.removeAll(); channels.removeAll(); seen.removeAll(); ranks.removeAll()
            candidate = nil
            owner = "None"
            status("Bluetooth unavailable",central.state == .unauthorized ? "Allow Bluetooth in Settings." : "Waiting for Bluetooth.")
        }
    }
    private func scan() {
        manager.scanForPeripherals(withServices:[service,macActive,macRequest,androidClaim,lease],
                                   options:[CBCentralManagerScanOptionAllowDuplicatesKey:true])
        if let pin = pinned {candidate = manager.retrievePeripherals(withIdentifiers:[pin]).first}
        else {
            let matches = manager.retrieveConnectedPeripherals(withServices:[service]).filter{$0.name == name}
            if matches.count == 1 {candidate = matches.first}
        }
    }
    func centralManager(_ central: CBCentralManager, didDiscover p: CBPeripheral, advertisementData a: [String:Any], rssi: NSNumber) {
        guard mode != .off else {return}
        let ids = a[CBAdvertisementDataServiceUUIDsKey] as? [CBUUID] ?? []
        if ids.contains(macActive) || ids.contains(macRequest) || ids.contains(lease) || ids.contains(androidClaim) {
            if ids.contains(macActive) {mac.observe(1,now)}
            if ids.contains(macRequest) {mac.observe(2,now)}
            if ids.contains(androidClaim) {phone.observe(1,now)}
            if !ids.contains(androidClaim), peers[p.identifier] == nil, peers.count < 5,
               now-(seen[p.identifier] ?? -100)>12 {
                peers[p.identifier] = p; seen[p.identifier] = now; p.delegate = self
                central.connect(p,options:nil)
            }
            if priority != nil && headset != nil {tick()}
        } else if (pinned == p.identifier || (pinned == nil && (a[CBAdvertisementDataLocalNameKey] as? String ?? p.name)==name)) {
            candidate = p
            if headset == nil && priority == nil {tick()}
        }
    }
    private func forget(_ p: CBPeripheral) {
        let id = p.identifier
        peers[id] = nil; channels[id] = nil; ranks[id] = nil; seen[id] = now
        if manager.state == .poweredOn {manager.cancelPeripheralConnection(p)}
    }
    func centralManager(_ central: CBCentralManager, didConnect p: CBPeripheral) {
        if p === headset { identify(p) }
        else if peers[p.identifier] === p { p.discoverServices([lease]) }
        else {central.cancelPeripheralConnection(p)}
    }
    func centralManager(_ central: CBCentralManager, didDisconnectPeripheral p: CBPeripheral, error: Error?) {
        if p === headset { log("Headset disconnected"); reset(); tick() }
        else if peers[p.identifier] === p {forget(p); tick()}
    }
    func centralManager(_ central: CBCentralManager, didFailToConnect p: CBPeripheral, error: Error?) {
        if p === headset {fail("Could not connect")}
        else {forget(p)}
    }
    func peripheral(_ p: CBPeripheral, didModifyServices invalidatedServices: [CBService]) {
        if p === headset {fail("Headset services changed")}
        else if invalidatedServices.contains(where:{$0.uuid == lease}) {forget(p)}
    }
    private func identify(_ p: CBPeripheral) {
        started = now
        status("Checking headset","Validating model and firmware")
        p.discoverServices([service,info])
    }
    func peripheral(_ p: CBPeripheral, didDiscoverServices error: Error?) {
        if peers[p.identifier] === p {
            guard error == nil, let s = p.services?.first(where:{$0.uuid==lease}) else {forget(p);return}
            p.discoverCharacteristics([stateID],for:s); return
        }
        guard p === headset else {return}
        guard error == nil, let s = p.services?.first(where:{$0.uuid==service}),
              let i = p.services?.first(where:{$0.uuid==info}) else {fail("Missing PLYR service");return}
        p.discoverCharacteristics([model,version],for:i)
        p.discoverCharacteristics([txID,rxID],for:s)
    }
    func peripheral(_ p: CBPeripheral, didDiscoverCharacteristicsFor s: CBService, error: Error?) {
        guard error == nil, let cs = s.characteristics else {
            if p === headset {fail("Characteristic discovery failed")} else {forget(p)}
            return
        }
        if peers[p.identifier] === p, let c = cs.first(where:{$0.uuid==stateID}) {
            channels[p.identifier] = c
            p.setNotifyValue(true,for:c); p.readValue(for:c);return
        }
        guard p === headset else {return}
        if s.uuid == info {
            for c in cs where c.uuid == model || c.uuid == version {p.readValue(for:c)}
        } else if s.uuid == service {
            tx = cs.first(where:{$0.uuid==txID && $0.properties.contains(.write)})
            if let rx = cs.first(where:{$0.uuid==rxID}) {p.setNotifyValue(true,for:rx)}
        }
    }
    func peripheral(_ p: CBPeripheral, didUpdateNotificationStateFor c: CBCharacteristic, error: Error?) {
        if p === headset && c.uuid == rxID {
            guard error == nil && c.isNotifying else {fail("Pairing or subscription failed"); return}
            subscribed = true; begin()
        }
    }
    private func begin() {
        guard !ready, subscribed, identity == [model,version], tx != nil else {return}
        ready = true; log("S6PXW-T964 v1.0.0.35 • subscribed"); tick()
    }
    func peripheral(_ p: CBPeripheral, didUpdateValueFor c: CBCharacteristic, error: Error?) {
        if channels[p.identifier] === c {
            guard error == nil, let b = c.value.map({Bytes($0)}), b.count==2, [2,3].contains(b[0]), b[1]<=2 else {forget(p);return}
            if ranks[p.identifier] == nil { log(b[0]==3 ? "Mac status connected" : "A17 status connected") }
            ranks[p.identifier] = b[0]; seen[p.identifier] = now
            if b[0]==3 {mac.observe(b[1],now)} else {phone.observe(b[1],now)}
            tick();return
        }
        guard p === headset else {return}
        guard error == nil, let bytes = c.value.map({Bytes($0)}) else {fail(error?.localizedDescription ?? "Missing value");return}
        if c.uuid == model || c.uuid == version {
            guard String(decoding:bytes,as:UTF8.self) == (c.uuid==model ? "S6PXW-T964" : "v1.0.0.35") else {fail("Unknown headset or firmware");return}
            identity.insert(c.uuid); begin();return
        }
        guard c.uuid == rxID, pending != nil else {return}
        do {
            try? Journal.append("wire.log","rx "+bytes.hex)
            let frames = try stream.push(bytes)
            guard let cmd = pending else {return}
            for frame in frames {
                guard let result = try cmd.decode(frame) else {continue}
                pending = nil
                if cmd == .activate || cmd == .freeze {
                    log("\(cmd.rawValue) accepted • checking readback")
                    nextPoll = now+1
                } else {
                    reads[cmd] = result
                    if queue.isEmpty {try finish(p)} else {send(queue.removeFirst())}
                }
                return
            }
        } catch {fail("Invalid transaction • \(error)")}
    }
    func peripheral(_ p: CBPeripheral, didWriteValueFor c: CBCharacteristic, error: Error?) {
        if p === headset, let error {fail(error.localizedDescription)}
    }
