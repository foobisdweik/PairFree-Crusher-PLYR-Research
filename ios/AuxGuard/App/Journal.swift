import Foundation

struct Journal {
    static let directory = URL.documentsDirectory
    static let file = directory.appendingPathComponent("budget.json")
    static func load() throws -> Budget {
        do { return try JSONDecoder().decode(Budget.self,from:Data(contentsOf:file)) }
        catch let e as CocoaError where e.code == .fileReadNoSuchFile { return Budget() }
    }
    static func save(_ b: Budget) throws {
        try JSONEncoder().encode(b).write(to:file,options:[.atomic,.completeFileProtectionUntilFirstUserAuthentication])
        let handle = try FileHandle(forWritingTo:file)
        defer {try? handle.close()}
        try handle.synchronize()
    }
    static func append(_ name: String, _ text: String, sync: Bool = false) throws {
        let url = directory.appendingPathComponent(name)
        if !FileManager.default.fileExists(atPath:url.path) {
            try Data().write(to:url,options:[.withoutOverwriting,.completeFileProtectionUntilFirstUserAuthentication])
        }
        let h = try FileHandle(forWritingTo:url)
        defer {try? h.close()}
        let length = try h.seekToEnd()
        if !sync && length > 2_000_000 {
            _ = try FileManager.default.replaceItemAt(directory.appendingPathComponent(name),withItemAt:emptyFile(),backupItemName:nil)
            try append(name,text)
            return
        }
        try h.write(contentsOf:Data("\(Date().timeIntervalSince1970) \(text)\n".utf8))
        if sync {try h.synchronize()}
    }
    static func emptyFile() throws -> URL {
        let tmp = directory.appendingPathComponent(UUID().uuidString)
        try Data().write(to:tmp,options:.completeFileProtectionUntilFirstUserAuthentication)
        return tmp
    }
}
