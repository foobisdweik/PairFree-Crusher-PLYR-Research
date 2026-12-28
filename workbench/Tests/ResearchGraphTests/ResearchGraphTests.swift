import CoreGraphics
import Foundation
import ResearchGraph
import XCTest

final class ResearchGraphTests: XCTestCase {
    private var repository: URL {
        URL(fileURLWithPath: #filePath).deletingLastPathComponent().deletingLastPathComponent()
            .deletingLastPathComponent().deletingLastPathComponent()
    }

    func testCurrentMapImportsEverySubsystemAndLink() throws {
        let map = try FirmwareMap.load(repository: repository)
        let markdownLines = map.markdown.components(separatedBy: "\n")
        let names = markdownLines.filter { $0.hasPrefix("## Subsystem: ") }
            .map { String($0.dropFirst("## Subsystem: ".count)) }
        let linksStart = try XCTUnwrap(markdownLines.firstIndex(of: "## Links"))
        let linksEnd = try XCTUnwrap(markdownLines[(linksStart + 1)...].firstIndex { $0.hasPrefix("## ") })
        let linkLines = markdownLines[(linksStart + 1)..<linksEnd].filter { $0.hasPrefix("- ") }

        XCTAssertEqual(map.subsystems.map(\.title), names)
        XCTAssertEqual(map.links.count, linkLines.count)
        XCTAssertEqual(Set(map.subsystems.flatMap(\.nodeIDs)), Set(map.nodes.keys))
        for id in ["usb:34F0:5320", "hid:recipient", "race-port:cosys", "dsp:ipc", "tbl:RACE-ranges"] {
            XCTAssertEqual(map.nodes[id]?.id, id)
        }

        let voteSet = try XCTUnwrap(map.nodes["fn:0824D6D8"])
        let voteClear = try XCTUnwrap(map.nodes["fn:0824D700"])
        XCTAssertEqual(voteSet.title, "vote set")
        XCTAssertEqual(voteClear.title, "vote clear")
        XCTAssertEqual(voteSet.compoundIDs, [voteSet.id, voteClear.id])
        XCTAssertEqual(voteClear.facts, voteSet.facts)
        let callback = try XCTUnwrap(map.nodes["fn:08237DB4"])
        XCTAssertEqual(callback.compoundIDs, [callback.id])
        XCTAssertTrue(callback.title.contains("ev:grp10"))

        let snapshot = try JSONDecoder().decode(FirmwareMap.self, from: JSONEncoder().encode(map))
        XCTAssertEqual(snapshot.markdown, map.markdown)
        XCTAssertEqual(snapshot.nodes, map.nodes)
        XCTAssertEqual(snapshot.links, map.links)
        XCTAssertEqual(snapshot.streamLines, map.streamLines)
    }

    func testRealEvidenceSearchAndTargetAddresses() throws {
        let map = try FirmwareMap.load(repository: repository)
        XCTAssertEqual(map.search("race:2CD5").first?.id, "race:2CD0..2CD9")
        XCTAssertEqual(map.search("0x04247c50").first?.id, "ram:04247C50")
        XCTAssertEqual(map.search("boost mode cache").first?.id, "ram:04247C50")
        XCTAssertEqual(map.nodes["ram:0420F4B0"]?.address?.target, .master)
        XCTAssertEqual(map.nodes["ram:Slave:14235EE4"]?.address?.target, .slave)
        XCTAssertEqual(map.nodes["ram:dongle:14230510"]?.address?.target, .dongle)
        XCTAssertNil(map.nodes["dsp:ipc"]?.address)
        XCTAssertNil(map.nodes["dev:11"]?.address)

        let slave = try XCTUnwrap(map.nodes["fn:Slave:0814D278"]?.ghidra)
        XCTAssertEqual(slave.programPath, "/SG200X_Slave_Headset_DFU_v1.0.0.35.decoded.bin")
        XCTAssertEqual(slave.imageBase, 0x08015000)
        XCTAssertTrue(slave.isImageBacked)
        XCTAssertFalse(try XCTUnwrap(map.nodes["ram:Slave:14235EE4"]?.ghidra).isImageBacked)

        let evidence = try XCTUnwrap(map.links.first { $0.sourceID == "pin:micdet" && $0.destinationID == "pin:jackdet" }?.evidence)
        XCTAssertEqual(evidence.tags.first?.text, "[live, timing]")
        XCTAssertEqual(evidence.kinds, [.live, .open])
        let firstSource = try XCTUnwrap(evidence.streamReferences.first)
        XCTAssertEqual(firstSource.firstLine, 210)
        XCTAssertFalse(map.streamEvidence(for: firstSource).isEmpty)
    }

    func testValidationReportsMalformedAndDanglingEntries() throws {
        let malformed = """
        Last synced with STREAM.md: 2026-12-03 (line 2).
        ## Subsystem: Example
        ### invalid heading
        ### fn:AA a
        - untagged claim (STREAM 3)
        ### fn:AA duplicate
        ## Links
        - fn:AA -> fn:BB : dangling [open]
        - fn:AA -> malformed
        """
        XCTAssertThrowsError(try FirmwareMap.parse(markdown: malformed, stream: "evidence\n")) { error in
            guard let validation = error as? MapValidationError else { return XCTFail("\(error)") }
            let errors = validation.problems.joined(separator: "\n")
            for expected in ["synced line 2", "malformed element", "invalid STREAM citation 3", "missing evidence tag",
                             "already appears", "no element heading", "malformed link"] {
                XCTAssertTrue(errors.contains(expected), errors)
            }
        }
    }

    func testCyclesControlsAndSharedLocationsSurviveCollapse() throws {
        let document = """
        Last synced with STREAM.md: 2026-12-03 (line 2).
        ## Subsystem: Left
        ### newer-kind:foo Alpha / extra:unique retired node
        - status: retired
        ### fn:AA path / another name
        - claim [static send] [inferred from values] (STREAM 1-2)
        ## Subsystem: Right
        ### ram:FutureChip:AB012345 Beta
        ## Links
        - newer-kind:foo -> fn:AA : A [static]
        - fn:AA -> newer-kind:foo : B [live]
        - fn:AA -> fn:AA : self [open]
        - fn:AA -> ram:FutureChip:AB012345 : C [open]
        """
        let map = try FirmwareMap.parse(markdown: document, stream: "evidence 1\nevidence 2\n")
        XCTAssertEqual(map.reachable(from: "fn:AA", direction: .upstream), ["newer-kind:foo"])
        XCTAssertEqual(map.reachable(from: "fn:AA", direction: .downstream), ["newer-kind:foo", "ram:FutureChip:AB012345"])
        XCTAssertTrue(try XCTUnwrap(map.nodes["extra:unique"]).isRetired)
        XCTAssertEqual(map.nodes["fn:AA"]?.title, "path / another name")
        XCTAssertEqual(map.nodes["ram:FutureChip:AB012345"]?.address?.hex, "0xAB012345")
        XCTAssertNil(map.nodes["ram:FutureChip:AB012345"]?.address?.target)

        let control = GraphControl(id: "demo-control", title: "Demo", anchorID: "fn:AA", dependencyIDs: ["fn:AA", "fn:AA"])
        let full = GraphLayout(map: map, controls: [control])
        let canonicalID = "ram:FutureChip:AB012345"
        let occurrences = full.occurrences(of: canonicalID)
        XCTAssertEqual(occurrences.map(\.subsystemID), ["Right", "Left"])
        XCTAssertTrue(occurrences.allSatisfy(\.isShared))
        XCTAssertEqual(full.edges.filter { $0.linkID == nil }.count, 1)
        XCTAssertEqual(Set(full.edges.compactMap(\.linkID)), Set(map.links.map(\.id)))
        XCTAssertTrue(full.edges.allSatisfy { $0.source.x.isFinite && $0.destination.y.isFinite })

        let collapsed = GraphLayout(map: map, collapsed: ["Right"], controls: [control])
        XCTAssertTrue(try XCTUnwrap(collapsed.region(id: "Right")).isCollapsed)
        XCTAssertEqual(collapsed.occurrences(of: canonicalID).map(\.subsystemID), ["Left"])
        XCTAssertEqual(collapsed.locations(of: canonicalID).map(\.occurrenceID), occurrences.map(\.id))
        XCTAssertTrue(collapsed.edges.contains { $0.isContinuation && $0.destinationOccurrenceID == nil })
    }

    func testFlowStagesForkJoinAndRetainFeedback() throws {
        let markdown = """
        Last synced with STREAM.md: 2026-12-03 (line 1).
        ## Subsystem: Flow
        ### test:start Start
        ### test:left Left
        ### test:right Right
        ### test:join Join
        ### test:end End
        ## Links
        - test:start -> test:left : left [static]
        - test:start -> test:right : right [static]
        - test:left -> test:join : merge [static]
        - test:right -> test:join : merge [static]
        - test:join -> test:start : retry [static]
        - test:join -> test:end : finish [static]
        """
        let map = try FirmwareMap.parse(markdown: markdown, stream: "Evidence\n")
        let graph = GraphLayout(map: map)
        let start = try XCTUnwrap(graph.occurrences(of: "test:start").first)
        let left = try XCTUnwrap(graph.occurrences(of: "test:left").first)
        let right = try XCTUnwrap(graph.occurrences(of: "test:right").first)
        let join = try XCTUnwrap(graph.occurrences(of: "test:join").first)
        let end = try XCTUnwrap(graph.occurrences(of: "test:end").first)
        XCTAssertLessThan(start.frame.maxY, left.frame.minY)
        XCTAssertEqual(left.frame.midY, right.frame.midY)
        XCTAssertFalse(left.frame.intersects(right.frame))
        XCTAssertLessThan(max(left.frame.maxY, right.frame.maxY), join.frame.minY)
        XCTAssertLessThan(join.frame.maxY, end.frame.minY)
        let feedback = try XCTUnwrap(graph.edges.first { $0.sourceOccurrenceID == join.id &&
            $0.destinationOccurrenceID == start.id })
        XCTAssertGreaterThan(feedback.source.y, feedback.destination.y)
        XCTAssertTrue(graph.bounds.contains(feedback.drawingBounds))
        XCTAssertEqual(Set(graph.edges.compactMap(\.linkID)), Set(map.links.map(\.id)))
    }

    func testCrusherAndAuxDecisionsRetainDocumentedOutgoingLinks() throws {
        let map = try FirmwareMap.load(repository: repository)
        let graph = GraphLayout(map: map)
        XCTAssertEqual(Set(graph.occurrences.filter { !$0.isReference }.map(\.nodeID)), Set(map.nodes.keys))
        XCTAssertEqual(Set(graph.edges.compactMap(\.linkID)), Set(map.links.map(\.id)))
        for (id, question, branches) in [
            ("ev:grp1/89", "Crusher gate on?", Set(["Read gate", "Yes"])),
            ("fn:082455A4", "Jack detected?", Set(["Yes · set vote", "No · clear vote"]))
        ] {
            let node = try XCTUnwrap(graph.occurrences(of: id).first)
            XCTAssertEqual(node.role, .decision)
            XCTAssertEqual(node.decision?.question, question)
            XCTAssertEqual(Set(graph.edges.filter { $0.sourceOccurrenceID == node.id }.compactMap(\.branchLabel)), branches)
        }
    }

    func testIndexedViewportMatchesGraphDrawingOrderAndCrossingCurves() throws {
        var lines = ["Last synced with STREAM.md: 2026-12-03 (line 1).", "## Subsystem: Route"]
        for id in 0..<5_000 { lines.append("### node:\(id) Node \(id)") }
        lines.append("## Links")
        for id in 0..<4_999 { lines.append("- node:\(id) -> node:\(id + 1) : next [static]") }
        let map = try FirmwareMap.parse(markdown: lines.joined(separator: "\n"), stream: "evidence\n")
        let graph = GraphLayout(map: map)
        XCTAssertEqual(graph.occurrences.count, 5_000)
        XCTAssertEqual(graph.edges.count, 4_999)
        let step = graph.occurrences.count / 30
        for index in stride(from: 0, to: graph.occurrences.count, by: step) {
            let center = graph.occurrences[index].frame
            let viewport = CGRect(x: center.midX - 500, y: center.midY - 300, width: 1000, height: 600)
            let visibleNodes = graph.occurrences(in: viewport)
            XCTAssertEqual(visibleNodes.map(\.id), graph.occurrences.filter { $0.frame.intersects(viewport) }.map(\.id))
            XCTAssertEqual(graph.edges(in: viewport).map(\.id),
                           graph.edges.filter { $0.drawingBounds.intersects(viewport) }.map(\.id))
            XCTAssertLessThan(visibleNodes.count, 100)
        }
        XCTAssertTrue(graph.occurrences(in: CGRect(x: -1000, y: -1000, width: 50, height: 50)).isEmpty)
    }

    func testLargeCyclicGraphLayoutIsDeterministic() throws {
        let groups = 12
        let perGroup = 120
        let count = groups * perGroup
        var lines = ["Last synced with STREAM.md: 2026-12-03 (line 1)."]
        for group in 0..<groups {
            lines.append("## Subsystem: Group \(group)")
            for node in 0..<perGroup {
                let id = group * perGroup + node
                lines.append("### node:\(id) Node \(id)")
            }
        }
        lines.append("## Links")
        for id in 0..<count {
            lines.append("- node:\(id) -> node:\((id + 1) % count) : next [static]")
        }
        let map = try FirmwareMap.parse(markdown: lines.joined(separator: "\n"), stream: "evidence\n")
        XCTAssertEqual(map.reachable(from: "node:0", direction: .downstream).count, count - 1)
        let one = GraphLayout(map: map)
        let two = GraphLayout(map: map)
        XCTAssertEqual(one.occurrences.map(\.id), two.occurrences.map(\.id))
        XCTAssertEqual(one.occurrences.map(\.frame), two.occurrences.map(\.frame))
        XCTAssertEqual(Set(one.edges.compactMap(\.linkID)).count, count)
        XCTAssertEqual(one.occurrences.count, count + groups)
        for (index, region) in one.regions.enumerated() {
            XCTAssertTrue(one.bounds.contains(region.frame))
            for other in one.regions.dropFirst(index + 1) {
                XCTAssertFalse(region.frame.intersects(other.frame))
            }
        }
    }
}
