import Foundation

struct RecordingArchive {
    private struct Header: Encodable {
        let schemaVersion = 1
        let startedAt: Date
    }

    private let encoder: JSONEncoder = {
        let encoder = JSONEncoder()
        encoder.dateEncodingStrategy = .millisecondsSince1970
        encoder.outputFormatting = .sortedKeys
        return encoder
    }()
    private var handle: FileHandle?
    var directory: URL?
    private(set) var url: URL?
    private(set) var bindingIDs: Set<String> = []
    private(set) var recent: [ObservationSample] = []
    private(set) var error: String?

    mutating func select(_ selected: Set<String>) throws {
        do {
            if !selected.isEmpty && handle == nil { try open() }
            bindingIDs = selected
            error = nil
        } catch {
            self.error = error.localizedDescription
            throw error
        }
    }

    mutating func record(_ sample: ObservationSample) {
        guard bindingIDs.contains(sample.bindingID), let handle else { return }
        do {
            try handle.write(contentsOf: line(sample))
            recent.append(sample)
            if recent.count > 17_408 { recent.removeFirst(1_024) }
        } catch {
            self.error = error.localizedDescription
            bindingIDs.removeAll()
            try? handle.close()
            self.handle = nil
        }
    }

    private mutating func open() throws {
        guard let directory else { throw DeviceServiceError.unavailable("Recording directory is unavailable.") }
        try FileManager.default.createDirectory(at: directory, withIntermediateDirectories: true,
                                                attributes: [.posixPermissions: 0o700])
        let url = directory.appendingPathComponent(UUID().uuidString).appendingPathExtension("jsonl")
        guard FileManager.default.createFile(atPath: url.path, contents: try line(Header(startedAt: Date())),
                                             attributes: [.posixPermissions: 0o600]) else {
            throw DeviceServiceError.unavailable("Could not create the recording archive.")
        }
        let handle = try FileHandle(forWritingTo: url)
        try handle.seekToEnd()
        self.handle = handle
        self.url = url
    }

    private func line<T: Encodable>(_ value: T) throws -> Data {
        var bytes = try encoder.encode(value)
        bytes.append(0x0A)
        return bytes
    }
}
