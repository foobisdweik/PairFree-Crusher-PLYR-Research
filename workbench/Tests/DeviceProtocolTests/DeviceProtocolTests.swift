import Foundation
import XCTest
@testable import DeviceProtocol

final class DeviceProtocolTests: XCTestCase {
    private var repository: URL {
        URL(fileURLWithPath: #filePath).deletingLastPathComponent().deletingLastPathComponent()
            .deletingLastPathComponent().deletingLastPathComponent()
    }

    private var research: URL {
        repository.appendingPathComponent("docs/research/crusher-plyr-720")
    }

    func testStockSliderCaptures() throws {
        // RACE bytes at ATT 0x0053 / 0x0055, STREAM 394, 397 and 400.
        // Each tuple includes absolute RACE offsets for optional private capture replay.
        let traces: [(String, UInt8, [Int])] = [
            ("stock-slider-level-1-032041", 1, [323012,323063,330360,330946]),
            ("listening-boost-off-20-040119", 20, [563032,563063,567399,567865]),
            ("listening-boost-off-100-040505", 100, [587807,588057,592174,592224]),
            ("listening-boost-on-100-040732", 100, [621666,621717,621926,621976])
        ]
        for (name, level, offsets) in traces {
            let frames = [data("055a0300d02c") + [level], data("055b0300d02c00"),
                          data("055a0200d12c"), data("055b0400d12c00") + [level]]
            let setter = try RACERequest.intensity(level)
            let getter = try RACERequest.read(.stockLevel)
            XCTAssertEqual(setter.frame, frames[0])
            XCTAssertEqual(try setter.reply(Array(frames[1])), Data())
            XCTAssertEqual(getter.frame, frames[2])
            XCTAssertEqual(try getter.reply(Array(frames[3])), Data([level]))
            XCTAssertThrowsError(try setter.reply(Array(data("055b0300d02c01"))))
            XCTAssertNil(try setter.reply(Array(frames[3])))
            XCTAssertThrowsError(try getter.reply(Array(data("055b0300d12c00"))))
            if let root = ProcessInfo.processInfo.environment["PLYR_CAPTURE_DIR"] {
                let bytes = try Data(contentsOf: URL(fileURLWithPath: root).appendingPathComponent(name + ".pklg"))
                for (i, offset) in offsets.enumerated() {
                    let att = data(i.isMultiple(of: 2) ? "525300" : "1b5500")
                    XCTAssertEqual(bytes.subdata(in: (offset-3)..<(offset+frames[i].count)), att + frames[i])
                }
            }
        }
        XCTAssertThrowsError(try RACERequest.intensity(101))
    }

    func testRecordedRouteFrames() throws {
        // Project memory 123273, screen-off-0409/session.log 04:12:49–04:12:53.
        for enabled in [false, true] {
            let request = RACERequest.auxPath(enabled)
            XCTAssertEqual(request.frame, data("055a0d00010d0002055a050000090a00") + [enabled ? 1 : 0])
            XCTAssertEqual(try request.reply(Array(data("055d0d00010d0002055b050000090a0000"))), Data())
            XCTAssertThrowsError(try request.reply(Array(data("055d0d00010d0002055b050000090a0001"))))
            XCTAssertNil(try request.reply(Array(data("055d0d00010d0002055b05000009000a00"))))
        }
    }

    func testRecordedMasterGetterFraming() throws {
        let cases: [(ReadOperation, String, UInt8)] = [
            (.crusherLevel(.master), "crusher-volume", 60),
            (.crusherBoost(.master), "crusher-boost", 1),
            (.crusherPreset(.master), "crusher-eq-preset", 0)
        ]
        for (operation, name, expected) in cases {
            let events = try capture("audio-route/downstream/live/skullhq-get/\(name).json")
            let request = try RACERequest.read(operation)
            XCTAssertEqual(request.frame, try frame(in: events, kind: "request"))
            let replies = try events.filter { $0.kind == "notification" }.compactMap { event -> Data? in
                guard let hex = event.hex else { return nil }
                return try request.reply(Array(data(hex)))
            }
            XCTAssertEqual(replies, [Data([expected])])
        }
        XCTAssertThrowsError(try RACERequest.read(.crusherLevel(.slave))) {
            XCTAssertEqual($0 as? DeviceProtocolError, .unsupportedRoute)
        }
    }

    func testDirectAndRelayBuildIdentity() throws {
        for (target, file) in [(ChipTarget.slave, "build-version-response"), (.master, "relay-build-response")] {
            let request = RACERequest.build(target)
            let events = try capture("bluetooth-query/\(file).json")
            XCTAssertEqual(request.frame, try frame(in: events, kind: "request"))
            let matching = try XCTUnwrap(events.last?.hex)
            let response = try XCTUnwrap(request.reply(Array(data(matching))))
            XCTAssertTrue(BuildFingerprint.matches(response, target: target))
            XCTAssertFalse(BuildFingerprint.matches(response, target: target == .master ? .slave : .master))
        }
    }

    // Frames and replies follow audio-route/live/gain-nvkeys/write-9.
    func testLineInGainFramesOfferOnlyTwoSafeTables() throws {
        let boosted = data("6500" + String(repeating: "f4010000", count: 101))
        let master = try RACERequest.lineInGain(.boosted, target: .master)
        let slave = try RACERequest.lineInGain(.boosted, target: .slave)
        XCTAssertEqual(master.frame, data("055aa201010d0002055a9a010d0a21e0") + boosted)
        XCTAssertEqual(slave.frame, data("055a9a010d0a21e0") + boosted)
        XCTAssertEqual(try slave.reply(Array(data("055b05000d0a0021e0"))), Data())
        for gain in [LineInGain.shipped, .boosted] {
            for target in ChipTarget.allCases {
                XCTAssertEqual(gain.table(target).count, LineInGain.byteCount)
                XCTAssertLessThanOrEqual(gain.level(target), LineInGain.limit)
            }
        }
        XCTAssertEqual(LineInGain.shipped.appliedWord, data("38ffffff"))
    }

    func testRamAddressAndRoutingEchoChecks() throws {
        let master = try RACERequest.read(.crusherRAM(.level))
        let slave = try RACERequest.read(.crusherRAM(.dialWiper))
        // Raw frames from dynamic-bass-1/master.jsonl.
        let masterReply = Array(data("055d1500010d0002055b0d008016000000b0f4200464640000"))
        let slaveReply = Array(data("055b0d008016000000e45e2314b50a0000"))
        XCTAssertEqual(master.frame, data("055a1000010d0002055a080080160000b0f42004"))
        XCTAssertEqual(slave.frame, data("055a080080160000e45e2314"))
        XCTAssertEqual(try master.reply(masterReply), data("64640000"))
        XCTAssertEqual(try slave.reply(slaveReply), data("b50a0000"))
        XCTAssertNil(try slave.reply(masterReply))
        XCTAssertNil(try master.reply(slaveReply))
        XCTAssertNil(try RACERequest.read(.crusherRAM(.gate)).reply(masterReply))
        XCTAssertNil(try RACERequest.read(.crusherRAM(.dialReference)).reply(slaveReply))
        var bad = masterReply
        bad[6] = 1
        XCTAssertNil(try master.reply(bad))
        bad = masterReply
        bad[14] = 0xFE
        XCTAssertThrowsError(try master.reply(bad)) {
            XCTAssertEqual($0 as? DeviceProtocolError, .status(0xFE))
        }
    }

    func testNotificationAssemblyAndMalformedInnerFrames() throws {
        let reply = data("055d0c00010d0002055b0400d12c003c")
        let ack = data("055b0300010d00")
        var framer = RACEFramer()
        XCTAssertEqual(framer.receive(Data([0x24, 0x42]) + reply.prefix(11)), [])
        XCTAssertEqual(framer.receive(reply.dropFirst(11) + ack), [Array(reply), Array(ack)])
        let request = try RACERequest.read(.crusherLevel(.master))
        XCTAssertThrowsError(try request.reply(Array(data("055d0c00010d0002055b0500d12c003c"))))
        XCTAssertEqual(framer.receive(data("055bffff") + reply), [Array(reply)])
    }

    func testVerifiedGuardFramingAndTags() throws {
        let request = try RACERequest.guardMix(10)
        let events = try capture("audio-route/live/mix-set-10/1-set-10.json")
        XCTAssertEqual(request.frame, try frame(in: events, kind: "request"))
        let reply = try XCTUnwrap(events.last?.hex)
        XCTAssertEqual(try request.reply(Array(data(reply))), Data())
        XCTAssertThrowsError(try RACERequest.guardMix(21))
        XCTAssertThrowsError(try RACERequest.guardMix(255))

        let stored = try RACERequest.read(.guardMixStored)
        let storedEvents = try capture("audio-route/live/mix-nv-check/nvkey-f601.json")
        XCTAssertEqual(stored.frame, try frame(in: storedEvents, kind: "request"))
        XCTAssertEqual(try stored.reply(Array(data(try XCTUnwrap(storedEvents.last?.hex)))), Data([9]))

        let f323 = try RACERequest.read(.guardF323)
        XCTAssertThrowsError(try f323.reply(Array(data("055d0f00010d0002055b07000c0afc23f30000")))) {
            XCTAssertEqual($0 as? DeviceProtocolError, .status(0xFC))
        }
        XCTAssertEqual(try f323.reply(Array(data("055d1100010d0002055b09000c0a0023f302003100"))), Data([0x31, 0]))
        XCTAssertNil(try f323.reply(Array(data("055d1000010d0002055b08000c0a0001f6010008"))))
        XCTAssertEqual(RACERequest.guardF323(false).frame, data("055a0e00010d0002055a06000d0a23f33000"))
        XCTAssertEqual(try RACERequest.guardF323(true).reply(Array(data("055d0d00010d0002055b05000d0a0023f3"))), Data())
    }

    func testBundledCatalogAndMappedDecoding() throws {
        let map = try String(contentsOf: repository.appendingPathComponent("FIRMWARE_MAP.md"), encoding: .utf8)
        var mapIDs = Set(map.split(separator: "\n").compactMap { line -> String? in
            guard line.hasPrefix("### ") else { return nil }
            return line.dropFirst(4).split(separator: " ").first.map(String.init)
        })
        // The two new nodes live in the SQLite snapshot, outside the frozen import.
        mapIDs.formUnion(["ram:0423D524", "ram:0423B074"])
        let catalog = try BindingCatalog.load(mapIDs: mapIDs)
        XCTAssertEqual(catalog.observations.count, 30)
        let wireless = catalog.observations.filter { ["ram:0423D524", "ram:0423B074"].contains($0.mapID) }
        let addresses = ["90d52304", "20d62304", "b0d62304", "40d72304", "d0d72304", "60d82304",
                         "74b02304", "78b02304", "7cb02304"]
        XCTAssertEqual(wireless.count, addresses.count)
        for (binding, address) in zip(wireless, addresses) {
            let request = try RACERequest.read(binding.operation)
            XCTAssertEqual(request.frame, data("055a1000010d0002055a080080160000" + address))
            let reply = data("055d1500010d0002055b0d008016000000" + address + "00010003")
            let raw = try XCTUnwrap(request.reply(Array(reply)))
            XCTAssertThrowsError(try binding.decode(raw.dropLast()))
            let values = try binding.decode(raw).map(\.value)
            switch binding.id {
            case "ull.downlink": XCTAssertEqual(values, [0, 1])
            case "ull.lifecycle": XCTAssertEqual(values, [3])
            case "ull.phase": XCTAssertEqual(values, [0])
            default:
                XCTAssertEqual(values, [1])
                XCTAssertThrowsError(try binding.decode(data("00020000")))
            }
        }
        XCTAssertEqual(catalog.controls.count, 6)
        XCTAssertEqual(catalog.controls.filter { $0.writeOperation != nil }.map(\.id), ["crusher.intensity"])
        let level = try XCTUnwrap(catalog.observations.first { $0.id == "crusher.ram.level" })
        let decoded = try level.decode(data("28640000"))
        XCTAssertEqual(decoded.map(\.display), ["40%", "100%"])
        XCTAssertEqual(decoded.map(\.role), [.measured, .target])
        XCTAssertThrowsError(try level.decode(data("2864")))
        XCTAssertThrowsError(try level.decode(data("28650000")))
        let preset = try XCTUnwrap(catalog.observations.first { $0.id == "crusher.ram.preset" })
        XCTAssertEqual(try preset.decode(data("040a0700")).single?.value, 7)
        let wiper = try XCTUnwrap(catalog.observations.first { $0.id == "crusher.dial.wiper" })
        XCTAssertEqual(try wiper.decode(data("b50a0000")).single?.value, 2741)
        let byID = Dictionary(uniqueKeysWithValues: catalog.observations.map { ($0.id, $0) })
        let aux = try XCTUnwrap(byID["aux.path"])
        XCTAssertEqual(aux.operation, .guardAuxPath)
        XCTAssertEqual(try aux.decode(data("05011e00")).map(\.display), ["On", "30", "Off"])
        let savedPath = try XCTUnwrap(byID["aux.saved-path"])
        XCTAssertEqual(try savedPath.decode(data("3100")).single?.role, .stored)
        XCTAssertThrowsError(try savedPath.decode(data("3101")))
        let gain = try XCTUnwrap(byID["aux.gain"])
        XCTAssertEqual(try gain.decode(data("f0d80000")).single?.display, "-100.00 dB")
        let votes = try XCTUnwrap(byID["aux.votes"])
        XCTAssertEqual(try votes.decode(data("00010001")).map(\.value), [0, 1, 0, 1])
        XCTAssertEqual(try votes.decode(data("01000001")).first?.name, "Call mode active")
        XCTAssertNotNil(votes.note)
        let mic = try XCTUnwrap(byID["mic.present"])
        XCTAssertEqual(try mic.decode(data("01010000")).map(\.display), ["On"])
        XCTAssertEqual(try mic.decode(data("00010000")).map(\.display), ["Off"])
        XCTAssertEqual(try RACERequest.read(mic.operation).frame.suffix(4), data("28772404"))
        // Request and unmuted reply from live/skullhq-get/mic-mute.json.
        let mute = try XCTUnwrap(byID["mic.mute"])
        let muteRequest = try RACERequest.read(mute.operation)
        XCTAssertEqual(muteRequest.frame, data("055a0c00010d0002055a0400832c0d00"))
        for (state, display) in [("00", "Off"), ("01", "On")] {
            let raw = try XCTUnwrap(muteRequest.reply(Array(data("055d0e00010d0002055b0600832c000d00" + state))))
            XCTAssertEqual(try mute.decode(raw).map(\.display), [display])
        }
        // Another 2C83 setting's reply must not be taken as the mute state.
        XCTAssertNil(try muteRequest.reply(Array(data("055d0e00010d0002055b0600832c000c0000"))))
        let mask = try XCTUnwrap(byID["aux.mcu-mask"])
        XCTAssertEqual(try mask.decode(data("03000000")).single?.value, 3)
        XCTAssertEqual(try RACERequest.read(votes.operation).frame.suffix(4), data("d8f42004"))
        XCTAssertEqual(try RACERequest.read(mask.operation).frame.suffix(4), data("c4f42004"))
        XCTAssertThrowsError(try BindingCatalog.load(mapIDs: mapIDs.subtracting(["ram:04247C36"])))
        let encoded = try JSONEncoder().encode(catalog)
        let tampered = String(decoding: encoded, as: UTF8.self).replacingOccurrences(of: "crusherLevel", with: "unknown")
        XCTAssertThrowsError(try BindingCatalog.load(Data(tampered.utf8), mapIDs: mapIDs))
    }

    private struct Capture: Decodable {
        let events: [Event]

        struct Event: Decodable {
            let kind: String
            let hex: String?
        }
    }

    private func capture(_ path: String) throws -> [Capture.Event] {
        try JSONDecoder().decode(Capture.self, from: Data(contentsOf: research.appendingPathComponent(path))).events
    }

    private func frame(in events: [Capture.Event], kind: String) throws -> Data {
        let hex = try XCTUnwrap(events.first { $0.kind == kind }?.hex)
        return data(hex)
    }

    private func data(_ hex: String) -> Data {
        let chars = Array(hex.utf8)
        return Data(stride(from: 0, to: chars.count, by: 2).map { offset in
            UInt8(String(decoding: chars[offset..<(offset + 2)], as: UTF8.self), radix: 16)!
        })
    }
}

private extension Array {
    var single: Element? { count == 1 ? first : nil }
}
