import Foundation

// A private append-only file per connection owner. Never open a second BLE
// session, decode a reply or retry a request on behalf of the recorder.
enum Wire {
    private static let lock = NSLock()
    private static let file: FileHandle? = {
        let env = ProcessInfo.processInfo.environment
        let home = env["PLYR_MEMORY_HOME"] ?? NSHomeDirectory() + "/Library/Application Support/PLYRMemory"
        let dir = env["PLYR_RUN"] ?? home + "/runs/" + UUID().uuidString
        do {
            try FileManager.default.createDirectory(atPath: dir, withIntermediateDirectories: true,
                                                    attributes: [.posixPermissions: 0o700])
            let path = dir + "/" + ProcessInfo.processInfo.processName + "-" + UUID().uuidString + ".wire"
            guard FileManager.default.createFile(atPath: path, contents: nil, attributes: [.posixPermissions: 0o600])
            else { throw CocoaError(.fileWriteUnknown) }
            return try FileHandle(forWritingTo: URL(fileURLWithPath: path))
        } catch {
            NSLog("PLYR capture unavailable: %@", error.localizedDescription)
            return nil
        }
    }()

    static func record(_ direction: String, _ data: Data?, _ error: Error? = nil) {
        lock.lock()
        defer { lock.unlock() }
        guard let file else { return }
        var event: [String: Any] = ["time": Date().timeIntervalSince1970, "direction": direction]
        if let data { event["hex"] = data.map { String(format: "%02x", $0) }.joined() }
        if let error { event["error"] = error.localizedDescription }
        do {
            var line = try JSONSerialization.data(withJSONObject: event)
            line.append(10)
            try file.write(contentsOf: line)
        } catch {
            NSLog("PLYR capture failed: %@", error.localizedDescription)
        }
    }
}
