#!/bin/zsh
# Exercise the guard without instantiating CBCentralManager.
set -eu
root=${0:A:h:h}
scratch=$(mktemp -d)
trap 'rm -rf "$scratch"' EXIT
sed -e '/^let g = Guard()/,$d' -e 's@FileManager.default.homeDirectoryForCurrentUser@URL(fileURLWithPath: ProcessInfo.processInfo.environment["TEST_DIR"]!)@' "$root/tools/aux_guard.swift" > "$scratch/main.swift"
cat >> "$scratch/main.swift" <<'SWIFT'
precondition(hex(auxOn.frame) == "055a0d00010d0002055a050000090a0001")
precondition(auxReply(unhex("055b050000090a0000")) == 0)
precondition(auxReply(unhex("055b050000090a0001")) == 1)
precondition(auxReply(unhex("055b050000090b0000")) == nil)
precondition(auxReply(unhex("055b050000090a00")) == nil)
var policy = AuxPolicy()
func decision(_ path: UInt8, _ frozen: Bool, _ running: Bool, gate: UInt8 = 1, busy: Bool = false) -> AuxAction {
  policy.decide(path:path, gate:gate, busy:busy, running:running, frozen:frozen, freezeEnabled:true)
}
precondition(decision(0,true,false) == .activate)
precondition(decision(0,false,false,gate:0) == .wait)
precondition(decision(0,false,false,busy:true) == .wait)
policy = AuxPolicy()
precondition(decision(1,true,false) == .wait)
precondition(decision(1,true,true) == .running)
precondition(decision(1,true,false) == .wait)
precondition(decision(1,true,false) == .activate)
precondition(decision(1,false,true) == .hold)
precondition(decision(1,true,true) == .running)
policy.activations = 2
policy.freezes = 2
precondition(decision(0,false,false) == .blocked)
precondition(decision(1,false,true) == .blocked)
// A blocked guard stays blocked until something changes, and then until 10 minutes have passed.
let start = Date()
policy.lastWrite = start
policy.renew(now:start.addingTimeInterval(3600))
precondition(decision(0,false,false) == .blocked)
precondition(decision(0,false,false,busy:true) == .wait)
precondition(decision(0,false,false) == .blocked)
policy.renew(now:start.addingTimeInterval(599))
precondition(decision(0,false,false) == .blocked)
policy.renew(now:start.addingTimeInterval(600))
precondition(decision(0,false,false) == .activate)
policy.activations = 2
policy.freezes = 2
for _ in 0..<5 { precondition(decision(1,true,true) == .running) }
precondition(decision(0,true,false) == .activate)
let fixture = Guard()
fixture.pending = auxOn
fixture.handle(unhex("055b0300010d00"))
precondition(fixture.pending != nil)
fixture.handle(unhex("055d0d00010d0002055b050000090a0000"))
precondition(fixture.pending == nil)
precondition(fixture.queue.isEmpty)
precondition(alwaysOn && dryRun)
fixture.reading = ["votes":[0,0,0,1],"line":[2,0,0,0],"stream":[1,5,0,0],"setter":[0x4d,0x55,0x24,8]]
let saved: [UInt8] = [0,0x23,0xf3,2,0,0x31,0]
precondition(fixture.handleAlwaysOn([5,0,30,1],saved,ull:0))
precondition(fixture.handleAlwaysOn([5,0,30,1],[0xfc],ull:0))
precondition(fixture.queue.isEmpty && fixture.policy.checking == nil)
// No peer or central manager: pump leaves the command queued for inspection.
dryRun = false
let frozenKey: [UInt8] = [0,0x23,0xf3,2,0,0x30,0]
precondition(fixture.handleAlwaysOn([5,0,30,1],frozenKey,ull:0))
precondition(fixture.queue.map { hex($0.frame) } == ["055a0d00010d0002055a050000090a0001"])
fixture.pending = fixture.queue.removeFirst()
fixture.handle(unhex("055d0d00010d0002055b050000090a0000"))
fixture.reading["votes"] = [0,0,1,1]
fixture.reading["line"] = [4,0,0,0]
fixture.reading["stream"] = [3,5,0,0]
precondition(fixture.handleAlwaysOn([5,1,30,1],saved,ull:0))
precondition(fixture.queue.map { $0.frame } == [nvWriteReq(0x30).frame])
fixture.pending = fixture.queue.removeFirst()
fixture.handle(unhex("055d0d00010d0002055b05000d0a0023f3"))
precondition(fixture.pending == nil)
precondition(!fixture.handleAlwaysOn([5,1,30,1],frozenKey,ull:0))
precondition(fixture.queue.isEmpty && fixture.policy.checking == nil)
// While the dongle has priority, no AUX command is queued and the mix and gain checks continue.
precondition(!fixture.handleAlwaysOn([5,0,30,0],frozenKey,ull:1))
precondition(fixture.queue.isEmpty && fixture.policy.healthySamples == 0)
let dir = URL(fileURLWithPath: ProcessInfo.processInfo.environment["TEST_DIR"]!)
  .appendingPathComponent("Library/Logs/plyr-crusher-persistence/guard-backups")
let backups = try FileManager.default.contentsOfDirectory(at:dir, includingPropertiesForKeys:nil)
let previous = try backups.map { try JSONSerialization.jsonObject(with: Data(contentsOf:$0)) as! [String:Any] }
precondition(previous.compactMap { $0["hex"] as? String }.sorted() == ["3000","3100"])
print("AUX guard checks passed")
SWIFT
TEST_DIR="$scratch" swift "$scratch/main.swift" --always-on --dry-run
