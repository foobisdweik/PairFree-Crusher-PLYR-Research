import Foundation
let lines = try String(contentsOfFile:"Tests/transition.txt",encoding:.utf8).split(separator:"\n")
var stream = Stream(), queue = Command.poll, reads = [Command:Bytes]()
var policy = Policy(), budget = Budget(), writes = [Command]()
var pending: Command?, route: Route?
let now = Date()
for line in lines {
    let parts = line.split(separator:" ")
    let hex = Array(parts[1])
    let bytes = stride(from:0,to:hex.count,by:2).map { UInt8(String(hex[$0...$0+1]),radix:16)! }
    if parts[0]=="tx" {
        precondition(pending==nil)
        let next = queue.removeFirst()
        precondition(next.request == bytes)
        pending = next
        continue
    }
    for frame in try stream.push(bytes) {
        guard let cmd = pending, let response = try cmd.decode(frame) else { continue }
        pending = nil
        reads[cmd] = response
        if cmd == .nv {
            let r = try Route(reads)
            route = r
            if let action = try policy.evaluate(r,budget:&budget) {
                try budget.reserve(action,now:now,renewed:false)
                budget = try JSONDecoder().decode(Budget.self,from:JSONEncoder().encode(budget))
                writes.append(action); queue.append(action)
            }
            queue += Command.poll
        }
    }
}
precondition(writes == [.activate,.freeze] && budget.pending==nil && route!.running && route!.frozen)
var mac = Priority(), android = Priority()
mac.observe(1,0); android.observe(2,10)
precondition(mac.holds(25) && !mac.holds(26) && android.holds(26))
android.observe(2,35)
precondition(!android.holds(51))
android.observe(1,52)
precondition(android.holds(76))
android.observe(0,77)
precondition(!android.holds(77))
var invalid = reads
invalid[.signature] = [0,0,0,0]
precondition((try? Route(invalid)) == nil)
for field in [Command.dongle,.votes,.path] {
    var sample = reads
    sample[.nv] = [49,0]
    sample[field]![field == .dongle ? 1 : field == .votes ? 0 : 3] = field == .path ? 0 : 1
    let action = try policy.evaluate(Route(sample),budget:&budget)
    precondition(action==nil)
}
try budget.reserve(.freeze,now:now,renewed:false)
do {try budget.reserve(.activate,now:now,renewed:true);fatalError()} catch Fault.unverified {}
var bad = reads
bad[.nv] = [49,0]
do {_ = try policy.evaluate(Route(bad),budget:&budget);fatalError()} catch Fault.unverified {}
_ = try policy.evaluate(Route(reads),budget:&budget)
do {try budget.reserve(.freeze,now:now,renewed:true);fatalError()} catch Fault.limit {}
try budget.reserve(.freeze,now:now.addingTimeInterval(601),renewed:true)
print("Captured OFF → ON → freeze, verification, busy gates, ownership and limits passed")
