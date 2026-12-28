import Foundation

typealias Bytes = [UInt8]
extension Array where Element == UInt8 {
    var hex: String { map { String(format:"%02x",$0) }.joined() }
    func word(_ index: Int) -> Int { Int(self[index]) | Int(self[index+1]) << 8 }
}
enum Fault: Error { case frame, response, route, unverified, limit }
struct Stream {
    var bytes = Bytes()
    mutating func push(_ chunk: Bytes) throws -> [Bytes] {
        bytes += chunk
        var frames = [Bytes]()
        while bytes.count >= 4 {
            let n = bytes.word(2)+4
            guard bytes[0] == 5, (6...2052).contains(n) else { throw Fault.frame }
            if n > bytes.count { break }
            frames.append(Array(bytes.prefix(n)))
            bytes.removeFirst(n)
        }
        return frames
    }
}

// Only the two validated Master setters can be encoded.
enum Command: String, Codable {
    case signature, mix, jack, path, line, stream, votes, dongle, nv, activate, freeze
    static let poll: [Command] = [.signature,.mix,.jack,.path,.line,.stream,.votes,.dongle,.nv]
    var request: Bytes {
        func frame(_ id: Int, _ bytes: Bytes) -> Bytes {
            [5,90,UInt8(bytes.count+2),0,UInt8(id & 255),UInt8(id >> 8)] + bytes
        }
        func ram(_ addr: UInt32) -> Bytes {
            frame(0x1680, [0,0] + withUnsafeBytes(of: addr.littleEndian) { Array($0) })
        }
        let inner: Bytes
        switch self {
        case .signature: inner = ram(0x0423BE44)
        case .mix: inner = frame(0x2C83,[11,0])
        case .jack: inner = ram(0x04247684)
        case .path: inner = ram(0x0420F43C)
        case .line: inner = ram(0x042479DC)
        case .stream: inner = ram(0x0423F828)
        case .votes: inner = ram(0x0420F4D8)
        case .dongle: inner = ram(0x04247C1C)
        case .nv: inner = frame(0x0A0C,[35,243,0,1])
        case .activate: inner = frame(0x0900,[10,0,1])
        case .freeze: inner = frame(0x0A0D,[35,243,48,0])
        }
        return frame(0x0D01,[0,2]+inner)
    }
    func decode(_ f: Bytes) throws -> Bytes? {
        let req = request
        guard f.count >= 15, f.word(0)==0x5D05, f.word(2)==f.count-4,
              f.word(4)==0x0D01, f.word(6)==0x0200, f.word(8)==0x5B05,
              f.word(10)==f.count-12, f.word(12)==req.word(12) else { return nil }
        let b = Array(f.dropFirst(14))
        switch self {
        case .activate: guard b == [10,0,0] else { throw Fault.response }
        case .freeze: guard b == [0,35,243] else { throw Fault.response }
        case .nv:
            guard b == [0,35,243,2,0,48,0] || b == [0,35,243,2,0,49,0] else { throw Fault.response }
            return Array(b.suffix(2))
        case .mix:
            guard b.count==4, b.prefix(3)==[0,11,0], b[3]<=20 else { throw Fault.response }
        default:
            guard b.count==11, b[3...6]==req[16...19] else { return nil }
            guard b[0]==0 else { throw Fault.response }
            let value = Array(b.suffix(4))
            if self == .signature && value != [77,85,36,8] { throw Fault.route }
            return value
        }
        return b
    }
}

struct Route {
    let running, busy, frozen: Bool
    let path, jack, mix: UInt8
    let nv: Bytes
    init(_ reads: [Command:Bytes]) throws {
        guard reads[.signature] == [77,85,36,8], let n = reads[.nv], n == [48,0] || n == [49,0],
              let p = reads[.path], let v = reads[.votes], let u = reads[.dongle],
              let l = reads[.line], let s = reads[.stream], let j = reads[.jack], let m = reads[.mix],
              [p,v,u,l,s,j,m].allSatisfy({ $0.count == 4 }), p[1] <= 1 else { throw Fault.route }
        path = p[1]; jack = j[2]; mix = m[3]; nv = n
        running = path == 1 && v[2] == 1 && l[0] == 4 && s[0] == 3
        busy = p[3] != 1 || v[0] != 0 || v[1] != 0 || u[1] != 0
        frozen = n[0] == 48
    }
    var detail: String { "Path \(path)  ·  Jack \(jack)  ·  F323 \(frozen ? 0 : 1)  ·  Mix \(mix)" }
}

struct Budget: Codable {
    var pending: Command?
    var counts = [String:Int]()
    var lastWrite = Date.distantPast
    mutating func reserve(_ cmd: Command, now: Date, renewed: Bool) throws {
        guard pending == nil, cmd == .activate || cmd == .freeze else { throw Fault.unverified }
        if counts[cmd.rawValue,default:0] >= 2 {
            guard renewed, now.timeIntervalSince(lastWrite) >= 600 else { throw Fault.limit }
            counts[cmd.rawValue] = 0
        }
        counts[cmd.rawValue,default:0] += 1
        pending = cmd
        lastWrite = now
    }
}
struct Policy {
    var healthy = 0, unhealthy = 0, renewed = true
    mutating func evaluate(_ r: Route, budget: inout Budget) throws -> Command? {
        if let cmd = budget.pending {
            guard r.running, cmd == .activate || (cmd == .freeze && r.frozen) else { throw Fault.unverified }
            budget.pending = nil
        }
        healthy = r.running && r.frozen && !r.busy ? healthy+1 : 0
        if healthy == 5 { budget.counts.removeAll() }
        unhealthy = !r.busy && !r.running ? unhealthy+1 : 0
        if r.busy { renewed = true; return nil }
        if r.running { return r.frozen ? nil : .freeze }
        return r.path == 0 || unhealthy >= 2 ? .activate : nil
    }
}

struct Priority {
    // One bounded acquisition window per visit. Only a healthy poll renews ownership.
    var activeUntil = -1.0, requestUntil = -1.0, lastRequest = -100.0
    mutating func observe(_ state: UInt8, _ now: Double) {
        if state == 1 { activeUntil = now+26; requestUntil = -1 }
        if state == 2 {
            if now-lastRequest > 32 { requestUntil = now+40 }
            lastRequest = now
        }
        if state == 0 { activeUntil = -1; requestUntil = -1 }
    }
    func holds(_ now: Double) -> Bool { max(activeUntil,requestUntil)>now }
}
