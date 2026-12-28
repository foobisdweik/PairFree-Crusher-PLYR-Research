import CoreBluetooth
import Foundation

@MainActor
public final class BLETransport: NSObject, DeviceTransport, @preconcurrency CBCentralManagerDelegate,
                                 @preconcurrency CBPeripheralDelegate {
    private static let name = "BLE-CRUSHER PLYR 720"
    private static let vendor = CBUUID(string: "5052494D-2DAB-0341-6972-6F6861424C45")
    private static let txID = CBUUID(string: "43484152-2DAB-3241-6972-6F6861424C45")
    private static let rxID = CBUUID(string: "43484152-2DAB-3141-6972-6F6861424C45")
    private static let deviceInfo = CBUUID(string: "180A")
    private static let modelID = CBUUID(string: "2A24")
    private static let firmwareID = CBUUID(string: "2A26")

    public private(set) var identity: DeviceIdentity?
    public private(set) var sessionID: UUID?
    public private(set) var status = "Bluetooth transport stopped"
    public private(set) var bleOnly: Bool
    public var connected: Bool { identity != nil && sessionID != nil }

    private var central: CBCentralManager?
    private let configuredPeer: UUID?
    private var peer: UUID?
    private var peripheral: CBPeripheral?
    private var candidates: [UUID: CBPeripheral] = [:]
    private var tx: CBCharacteristic?
    private var rx: CBCharacteristic?
    private var model: String?
    private var firmware: String?
    private var running = false
    private var disconnecting = false
    private var identifying = false
    private var framer = RACEFramer()
    private var pending: Pending?
    private var discoveryTask: Task<Void, Never>?
    private var connectionTask: Task<Void, Never>?
    private var reconnectTask: Task<Void, Never>?
    private var classicTask: Task<Void, Never>?
    private var failedConnections = 0
    private let release = SubscriptionRelease()
    private let lowEnergy = LowEnergyOnly(classic: HeadsetClassicLink())

    private struct Pending {
        let request: RACERequest
        let continuation: CheckedContinuation<Data, Error>
        let timeout: Task<Void, Never>
        var acknowledged = false
        var reply: Result<Data, Error>?
    }

    public init(peer: UUID? = nil, bleOnly: Bool = false) {
        configuredPeer = peer
        self.peer = peer
        self.bleOnly = bleOnly
        super.init()
    }

    public func setBLEOnly(_ enabled: Bool) {
        guard enabled != bleOnly else { return }
        bleOnly = enabled
        // macOS identifies the headset separately over classic and Low Energy.
        peer = configuredPeer
        failedConnections = 0
        if !enabled, running || lowEnergy.closedClassic { lowEnergy.restoreClassic() }
        if running {
            reset(enabled ? "Switching to Low Energy only" : "Switching to standard Bluetooth",
                  error: DeviceProtocolError.disconnected)
        }
    }

    public func start() {
        guard !running else { return }
        running = true
        if let central {
            centralManagerDidUpdateState(central)
        } else {
            status = "Checking Bluetooth availability"
            central = CBCentralManager(delegate: self, queue: .main,
                                       options: [CBCentralManagerOptionShowPowerAlertKey: false])
        }
    }

    public func stop() {
        running = false
        reset("Bluetooth transport stopped", error: DeviceProtocolError.disconnected)
    }

    public func read(_ operation: ReadOperation) async throws -> Data {
        guard connected else { throw DeviceProtocolError.disconnected }
        return try await exchange(RACERequest.read(operation))
    }

    public func writeIntensity(_ value: UInt8) async throws {
        guard connected else { throw DeviceProtocolError.disconnected }
        _ = try await exchange(.intensity(value))
    }

    public func writeAuxPath(_ enabled: Bool) async throws {
        guard connected else { throw DeviceProtocolError.disconnected }
        _ = try await exchange(.auxPath(enabled))
    }

    public func writeGuardF323(value: Bool) async throws {
        guard connected else { throw DeviceProtocolError.disconnected }
        _ = try await exchange(.guardF323(value))
    }

    public func writeGuardMix(value: UInt8) async throws {
        guard connected else { throw DeviceProtocolError.disconnected }
        _ = try await exchange(.guardMix(value))
    }

    public func writeLineInGain(_ gain: LineInGain, target: ChipTarget) async throws {
        guard connected, let peripheral else { throw DeviceProtocolError.disconnected }
        let request = try RACERequest.lineInGain(gain, target: target)
        // Only send the table as one packet. A split write is unverified on this headset.
        guard request.frame.count <= peripheral.maximumWriteValueLength(for: .withoutResponse) else {
            throw DeviceProtocolError.transport("The gain table does not fit in one Bluetooth message.")
        }
        _ = try await exchange(request)
    }

    public func centralManagerDidUpdateState(_ manager: CBCentralManager) {
        guard running else { return }
        switch manager.state {
        case .poweredOn:
            failedConnections = 0
            discover()
        case .unauthorized:
            reset("Bluetooth access denied", error: DeviceProtocolError.disconnected)
        case .poweredOff:
            reset("Bluetooth is off", error: DeviceProtocolError.disconnected)
        case .unsupported:
            reset("Bluetooth Low Energy is unavailable", error: DeviceProtocolError.disconnected)
        default:
            reset("Waiting for Bluetooth", error: DeviceProtocolError.disconnected)
        }
    }

    private func discover() {
        guard running, let central, central.state == .poweredOn,
              peripheral == nil, discoveryTask == nil else { return }
        if bleOnly {
            // An already connected peripheral uses the classic link. Only an advertisement leads to Low Energy.
            lowEnergy.prepareDiscovery()
        } else {
            let connected = central.retrieveConnectedPeripherals(withServices: [Self.vendor]).filter {
                $0.name == Self.name && (peer == nil || $0.identifier == peer)
            }
            if connected.count == 1 {
                attach(connected[0])
                return
            }
            if connected.count > 1 {
                retry("Multiple PLYR headsets found. A specific Bluetooth identifier is required.")
                return
            }
        }

        status = "Looking for PLYR 720"
        candidates = [:]
        central.scanForPeripherals(withServices: [Self.vendor], options: nil)
        // Low Energy discovery first waits for the classic link to open.
        let limit = bleOnly ? 15 : 8
        discoveryTask = Task { [weak self] in
            do { try await Task.sleep(for: .seconds(limit)) } catch { return }
            self?.completeDiscovery()
        }
    }

    public func centralManager(_ manager: CBCentralManager, didDiscover device: CBPeripheral,
                               advertisementData: [String: Any], rssi: NSNumber) {
        guard running, discoveryTask != nil, peripheral == nil,
              (advertisementData[CBAdvertisementDataLocalNameKey] as? String ?? device.name) == Self.name,
              peer == nil || peer == device.identifier else { return }
        if peer != nil {
            attach(device)
        } else {
            candidates[device.identifier] = device
        }
    }

    private func completeDiscovery() {
        discoveryTask = nil
        central?.stopScan()
        switch candidates.count {
        case 1:
            if let device = candidates.values.first { attach(device) }
        case 0: retry("No matching PLYR 720 found")
        default: retry("Multiple PLYR headsets found. A specific Bluetooth identifier is required.")
        }
    }

    private func attach(_ device: CBPeripheral) {
        guard running, peripheral == nil else { return }
        discoveryTask?.cancel()
        discoveryTask = nil
        reconnectTask?.cancel()
        reconnectTask = nil
        central?.stopScan()
        candidates = [:]
        status = "Connecting to PLYR 720"
        peripheral = device
        device.delegate = self
        central?.connect(device, options: nil)
        // Low Energy pairs separately, and macOS may ask the user to accept it.
        let limit = bleOnly ? 45 : 12
        connectionTask = Task { [weak self] in
            do { try await Task.sleep(for: .seconds(limit)) } catch { return }
            self?.reset("Headset connection or identity check timed out", error: DeviceProtocolError.timeout)
        }
    }

    public func centralManager(_ manager: CBCentralManager, didConnect device: CBPeripheral) {
        guard accepts(device) else { return }
        status = "Reading headset identity"
        device.discoverServices([Self.vendor, Self.deviceInfo])
    }

    public func centralManager(_ manager: CBCentralManager, didFailToConnect device: CBPeripheral, error: Error?) {
        dropped(device, error: error)
    }

    public func centralManager(_ manager: CBCentralManager, didDisconnectPeripheral device: CBPeripheral, error: Error?) {
        dropped(device, error: error)
    }

    private func dropped(_ device: CBPeripheral, error: Error?) {
        guard device === peripheral else { return }
        let message = disconnecting ? status : Self.explain(error) ?? "Headset disconnected"
        device.delegate = nil
        peripheral = nil
        disconnecting = false
        reset(message, error: error ?? DeviceProtocolError.disconnected)
    }

    static func explain(_ error: Error?) -> String? {
        if let error = error as? CBError, error.code == .peerRemovedPairingInformation {
            return "The saved Low Energy pairing is out of date. Forget \(name) in Bluetooth settings."
        }
        if let error = error as? CBATTError, error.code == .insufficientEncryption || error.code == .insufficientAuthentication {
            return "Accept the pairing request for \(name)."
        }
        return error?.localizedDescription
    }

    private func accepts(_ device: CBPeripheral) -> Bool {
        running && !disconnecting && device === peripheral
    }

    public func peripheral(_ device: CBPeripheral, didDiscoverServices error: Error?) {
        guard accepts(device) else { return }
        guard error == nil,
              let vendor = device.services?.first(where: { $0.uuid == Self.vendor }),
              let identity = device.services?.first(where: { $0.uuid == Self.deviceInfo }) else {
            reset("Required headset services were unavailable", error: DeviceProtocolError.disconnected)
            return
        }
        device.discoverCharacteristics([Self.txID, Self.rxID], for: vendor)
        device.discoverCharacteristics([Self.modelID, Self.firmwareID], for: identity)
    }

    public func peripheral(_ device: CBPeripheral, didDiscoverCharacteristicsFor service: CBService, error: Error?) {
        guard accepts(device) else { return }
        guard error == nil, let characteristics = service.characteristics else {
            reset("Failed to discover headset characteristics", error: DeviceProtocolError.disconnected)
            return
        }
        if service.uuid == Self.vendor {
            guard let tx = characteristics.first(where: { $0.uuid == Self.txID }), tx.properties.contains(.write),
                  let rx = characteristics.first(where: { $0.uuid == Self.rxID }), rx.properties.contains(.notify) else {
                reset("Required RACE characteristics were unavailable", error: DeviceProtocolError.disconnected)
                return
            }
            self.tx = tx
            self.rx = rx
            if rx.isNotifying { identifyIfReady() } else { device.setNotifyValue(true, for: rx) }
        } else if service.uuid == Self.deviceInfo {
            let required = characteristics.filter {
                ($0.uuid == Self.modelID || $0.uuid == Self.firmwareID) && $0.properties.contains(.read)
            }
            guard required.count == 2 else {
                reset("Model or firmware field was unavailable", error: DeviceProtocolError.disconnected)
                return
            }
            for item in required { device.readValue(for: item) }
        }
    }

    public func peripheral(_ device: CBPeripheral, didUpdateNotificationStateFor characteristic: CBCharacteristic, error: Error?) {
        if disconnecting, device === peripheral, characteristic.uuid == Self.rxID {
            // A late reply to the original subscribe request can still arrive here.
            guard error != nil || !characteristic.isNotifying else { return }
            Wire.record("unsubscribed", nil, error)
            release.finish()
            return
        }
        guard accepts(device), characteristic === rx else { return }
        guard error == nil, characteristic.isNotifying else {
            let detail = error.map { failure in
                let cause = failure as NSError
                return "\(cause.domain) \(cause.code) · \(Self.explain(failure) ?? "")"
            } ?? "Notifications remained disabled"
            Wire.record("subscription-failed", nil, error)
            reset("RACE notification subscription failed (\(detail))", error: DeviceProtocolError.disconnected)
            return
        }
        identifyIfReady()
    }

    public func peripheral(_ device: CBPeripheral, didUpdateValueFor characteristic: CBCharacteristic, error: Error?) {
        Wire.record("rx", characteristic.value, error)
        guard accepts(device) else { return }
        guard error == nil, let data = characteristic.value else {
            reset("Headset data was unavailable", error: error ?? DeviceProtocolError.disconnected)
            return
        }
        switch characteristic.uuid {
        case Self.modelID:
            model = String(data: data, encoding: .utf8)
            identifyIfReady()
        case Self.firmwareID:
            firmware = String(data: data, encoding: .utf8)
            identifyIfReady()
        case Self.rxID:
            for frame in framer.receive(data) { receive(frame) }
        default:
            break
        }
    }

    public func peripheral(_ device: CBPeripheral, didWriteValueFor characteristic: CBCharacteristic, error: Error?) {
        Wire.record("ack", nil, error)
        guard accepts(device), characteristic === tx, pending != nil else { return }
        if let error {
            reset("Bluetooth send failed", error: error)
        } else {
            pending?.acknowledged = true
            completeExchange()
        }
    }

    private func identifyIfReady() {
        guard let device = peripheral, let model, let firmware, rx?.isNotifying == true,
              !identifying, identity == nil else { return }
        let candidate = DeviceIdentity(identifier: device.identifier, model: model, firmware: firmware)
        guard candidate.isSupported else {
            let error = DeviceProtocolError.identityMismatch("Found \(model) \(firmware).")
            reset(error.localizedDescription, error: error)
            return
        }

        identifying = true
        status = "Verifying Master and Slave BLE routes"
        Task { [weak self, weak device] in
            guard let self, let device, self.accepts(device) else { return }
            do {
                let slave = try await self.exchange(.build(.slave))
                let master = try await self.exchange(.build(.master))
                guard self.accepts(device) else { return }
                guard BuildFingerprint.matches(slave, target: .slave), BuildFingerprint.matches(master, target: .master) else {
                    throw DeviceProtocolError.identityMismatch("Direct or relayed build reply differs from the recorded build.")
                }
                self.peer = candidate.identifier
                self.identity = candidate
                self.sessionID = UUID()
                self.identifying = false
                self.connectionTask?.cancel()
                self.connectionTask = nil
                self.status = "Connected · \(firmware)"
                if self.bleOnly { self.keepClassicClosed(status: self.status) }
                else { self.failedConnections = 0 }
            } catch {
                guard self.accepts(device) else { return }
                self.reset(error.localizedDescription, error: error)
            }
        }
    }

    private func keepClassicClosed(status connected: String) {
        classicTask?.cancel()
        classicTask = Task { [weak self] in
            var checks = 0
            while !Task.isCancelled {
                guard let self, self.connected else { return }
                self.status = connected + (self.lowEnergy.enforce() ? " · Low Energy only" : " · classic is still connected")
                checks += 1
                // A session that ends soon after classic closes keeps the longer retry delay.
                if checks == 7 { self.failedConnections = 0 }
                do { try await Task.sleep(for: .seconds(5)) } catch { return }
            }
        }
    }

    private func exchange(_ request: RACERequest) async throws -> Data {
        try Task.checkCancellation()
        guard let peripheral, let tx, rx?.isNotifying == true, accepts(peripheral) else {
            throw DeviceProtocolError.disconnected
        }
        guard pending == nil else { throw DeviceProtocolError.busy }
        let packet = request.frame
        let type: CBCharacteristicWriteType = request.stockBLE ? .withoutResponse : .withResponse
        if request.stockBLE {
            guard tx.properties.contains(.writeWithoutResponse) else { throw DeviceProtocolError.unsupportedRoute }
            guard peripheral.canSendWriteWithoutResponse else { throw DeviceProtocolError.busy }
        }
        guard packet.count <= peripheral.maximumWriteValueLength(for: type) else {
            throw DeviceProtocolError.transport("Request exceeds the negotiated write length.")
        }
        return try await withCheckedThrowingContinuation { continuation in
            let timeout = Task { [weak self] in
                do { try await Task.sleep(for: .seconds(2)) } catch { return }
                // The protocol carries no request nonce. Reconnect before sending another
                // request so a late reply cannot satisfy a new request with the same ID.
                self?.reset("RACE response timed out", error: DeviceProtocolError.timeout)
            }
            pending = Pending(request: request, continuation: continuation, timeout: timeout)
            Wire.record("tx", packet)
            // ATT Write Command has no transport ACK. Still require the RACE reply.
            if request.stockBLE { pending?.acknowledged = true }
            peripheral.writeValue(packet, for: tx, type: type)
        }
    }

    private func receive(_ frame: [UInt8]) {
        guard let current = pending, current.reply == nil else { return }
        do {
            guard let data = try current.request.reply(frame) else { return }
            pending?.reply = .success(data)
        } catch let error as DeviceProtocolError {
            if case .malformedReply = error {
                reset(error.localizedDescription, error: error)
                return
            }
            pending?.reply = .failure(error)
        } catch {
            reset(error.localizedDescription, error: error)
            return
        }
        completeExchange()
    }

    private func completeExchange() {
        guard let current = pending, current.acknowledged, let reply = current.reply else { return }
        pending = nil
        current.timeout.cancel()
        current.continuation.resume(with: reply)
    }

    private func reset(_ message: String, error: Error) {
        let subscribed = rx
        status = message
        identity = nil
        sessionID = nil
        model = nil
        firmware = nil
        tx = nil
        rx = nil
        identifying = false
        framer = RACEFramer()
        discoveryTask?.cancel()
        discoveryTask = nil
        connectionTask?.cancel()
        connectionTask = nil
        reconnectTask?.cancel()
        reconnectTask = nil
        classicTask?.cancel()
        classicTask = nil
        central?.stopScan()
        if let current = pending {
            pending = nil
            current.timeout.cancel()
            current.continuation.resume(throwing: error)
        }
        if let peripheral, peripheral.state != .disconnected, central?.state == .poweredOn {
            if !disconnecting {
                disconnecting = true
                let disconnect = { [weak self] in
                    guard let self, self.disconnecting, self.peripheral === peripheral,
                          self.central?.state == .poweredOn else { return }
                    self.central?.cancelPeripheralConnection(peripheral)
                }
                if let subscribed, peripheral.state == .connected {
                    release.begin(unsubscribe: { peripheral.setNotifyValue(false, for: subscribed) },
                                  disconnect: disconnect)
                } else {
                    disconnect()
                }
            }
        } else {
            release.cancel()
            peripheral?.delegate = nil
            peripheral = nil
            disconnecting = false
            retry(message)
        }
    }

    private func retry(_ message: String) {
        status = message
        guard running, central?.state == .poweredOn else { return }
        // Low Energy discovery also calls the headset over classic, so space failed attempts further apart.
        let limit = bleOnly ? 6 : 4
        let seconds = 1 << min(failedConnections, limit)
        failedConnections = min(failedConnections + 1, limit)
        reconnectTask?.cancel()
        reconnectTask = Task { [weak self] in
            do { try await Task.sleep(for: .seconds(seconds)) } catch { return }
            self?.reconnectTask = nil
            self?.discover()
        }
    }
}

enum BuildFingerprint {
    // Exact three fields in the 112-byte GET_BUILD_VERSION captures for this headset.
    // "ab156x_evb" is the direct reply's SDK string, and isn't the identified chip model.
    static func matches(_ data: Data, target: ChipTarget) -> Bool {
        let expected: [String]
        switch target {
        case .slave:
            expected = ["ab156x_evb", "IoT_SDK_for_BT_Audio_V5.2.0.AB156x", "2026/01/22 17:51:06 GMT +08:00"]
        case .master:
            expected = ["ab158x_evb", "IoT_SDK_for_BT_Audio_V5.2.0.AB158x", "2026/01/22 17:49:52 GMT +08:00"]
        }
        guard data.count == 112 else { return false }
        let actual = data.split(separator: 0).map { String(data: $0, encoding: .ascii) }
        return actual == expected.map(Optional.some)
    }
}
