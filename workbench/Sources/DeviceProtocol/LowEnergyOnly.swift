import Foundation
import IOBluetooth

@MainActor
protocol ClassicLink: AnyObject {
    var isUp: Bool { get }
    func open()
    func close()
}

// The headset's classic Bluetooth link, which carries sound to and from the Mac.
@MainActor
final class HeadsetClassicLink: NSObject, ClassicLink {
    private static let name = "CRUSHER PLYR 720 XBOX"

    private var paired: [IOBluetoothDevice] {
        (IOBluetoothDevice.pairedDevices() as? [IOBluetoothDevice] ?? []).filter { $0.name == Self.name }
    }

    var isUp: Bool { paired.contains { $0.isConnected() } }

    // Never guess between two paired headsets.
    private var device: IOBluetoothDevice? {
        let devices = paired
        return devices.count == 1 ? devices[0] : nil
    }

    func open() { _ = device?.openConnection(self) }
    func close() { _ = device?.closeConnection() }

    // A target makes openConnection return at once. LowEnergyOnly checks the link itself.
    @objc func connectionComplete(_ device: IOBluetoothDevice, status: IOReturn) {}
}

// On v1.0.0.35 a Low Energy session survives without classic, but no Low Energy advertisement
// was seen while classic was down (memory 128520, 128522). Bring classic up to find the
// headset, then close it once the Low Energy session is verified.
@MainActor
final class LowEnergyOnly {
    static let closeLimit = 3
    private let classic: ClassicLink
    private var closes = 0
    private(set) var closedClassic = false

    init(classic: ClassicLink) { self.classic = classic }

    func prepareDiscovery() {
        closes = 0
        if !classic.isUp { classic.open() }
    }

    /// Returns true when classic is down. macOS can reopen it, so callers repeat this check.
    func enforce() -> Bool {
        guard classic.isUp else { return true }
        guard closes < Self.closeLimit else { return false }
        closes += 1
        closedClassic = true
        classic.close()
        return !classic.isUp
    }

    func restoreClassic() {
        closedClassic = false
        if !classic.isUp { classic.open() }
    }
}
