import AppKit
import XCTest
import DeviceService
@testable import WorkbenchApp

final class GraphRenderingTests: XCTestCase {
    @MainActor
    func testStagingUndoAndReconnectClearHistory() throws {
        let repository = URL(fileURLWithPath: #filePath).deletingLastPathComponent().deletingLastPathComponent()
            .deletingLastPathComponent().deletingLastPathComponent()
        let model = WorkbenchModel(repository: repository.path)
        model.focusIntensity()
        XCTAssertEqual(model.selectedControl?.id, "crusher.intensity")
        model.stageIntensity(50)
        XCTAssertNil(model.graph.intensity)
        func receive(_ session: UUID) throws {
            var items: [[String: Any]] = []
            for (id, bytes) in [("crusher.get.level", Data([20])), ("crusher.ram.level", Data([20,20,0,0])),
                                ("crusher.ram.gate", Data([1,0,0,0]))] {
                let binding = try XCTUnwrap(model.catalog?.observations.first { $0.id == id })
                let sample: [String: Any] = ["id": UUID().uuidString, "bindingID": id, "target": "master",
                    "mapID": binding.mapID, "timestamp": 0, "raw": bytes.base64EncodedString(), "values": []]
                items.append(["id": id, "mapID": binding.mapID, "target": "master", "latest": sample,
                              "stale": false, "sampleRateHz": 1, "successCount": 1, "failureCount": 0])
            }
            let state: [String: Any] = ["status": "Connected", "connected": true, "sessionID": session.uuidString,
                "guardEnabled": false, "guardStatus": "Disabled", "observations": items, "predictions": [], "recordingIDs": []]
            model.receive(try JSONDecoder().decode(ServiceState.self, from: JSONSerialization.data(withJSONObject: state)))
        }
        let id = UUID()
        try receive(id)
        model.stageIntensity(100)
        XCTAssertEqual(model.graph.intensity?.requested, 100)
        XCTAssertEqual(model.graph.intensity?.sessionID, id)
        model.undo()
        XCTAssertNil(model.graph.intensity)
        model.redo()
        XCTAssertEqual(model.graph.intensity?.expected, 20)
        model.discardIntensity()
        model.undo()
        XCTAssertEqual(model.graph.intensity?.requested, 100)
        try receive(UUID())
        model.redo()
        model.undo()
        XCTAssertNil(model.graph.intensity)
    }

    @MainActor
    func testCameraAndSelectionSettleAndRespectReduceMotion() async throws {
        _ = NSApplication.shared
        let repository = URL(fileURLWithPath: #filePath).deletingLastPathComponent().deletingLastPathComponent()
            .deletingLastPathComponent().deletingLastPathComponent()
        let model = WorkbenchModel(repository: repository.path)
        XCTAssertTrue(model.graph.colored.isEmpty)
        model.setSubsystemColors(true)
        XCTAssertTrue(model.allSubsystemsColored)
        let map = try XCTUnwrap(model.map)
        let crusher = try XCTUnwrap(map.nodes["ev:grp1/89"]?.subsystemID)
        let allIDs = Set(map.subsystems.map(\.id))
        XCTAssertEqual(model.graph.colored, allIDs)
        model.toggleColor(crusher)
        XCTAssertFalse(model.allSubsystemsColored)
        XCTAssertEqual(model.graph.colored, allIDs.subtracting([crusher]))

        let canvas = CanvasView(model: model)
        let size = CGRect(x: 0, y: 0, width: 750, height: 600)
        let window = NSWindow(contentRect: size, styleMask: [.titled], backing: .buffered, defer: false)
        window.isReleasedWhenClosed = false
        window.contentView = canvas
        defer { window.contentView = nil }
        canvas.layout()
        canvas.refresh()
        model.focusNode("ev:grp1/89")
        canvas.refresh()
        XCTAssertTrue(canvas.isMovingViewport)
        XCTAssertEqual(canvas.selectionFeedback, 1)

        let deadline = ContinuousClock().now.advanced(by: .seconds(1))
        while (canvas.isMovingViewport || canvas.selectionFeedback > 0) && ContinuousClock().now < deadline {
            try await Task.sleep(for: .milliseconds(20))
        }
        XCTAssertFalse(canvas.isMovingViewport)
        XCTAssertEqual(canvas.selectionFeedback, 0)
        XCTAssertGreaterThan(canvas.scale, 0.8)

        canvas.reduceMotion = true
        model.focusNode("fn:082455A4")
        canvas.refresh()
        XCTAssertEqual(model.selected?.decision?.question, "Jack detected?")
        XCTAssertFalse(canvas.isMovingViewport)
        XCTAssertEqual(canvas.selectionFeedback, 0)
    }

    @MainActor
    func testPanAndZoomWithFiveThousandNodes() async throws {
        let repository = FileManager.default.temporaryDirectory.appendingPathComponent(UUID().uuidString)
        try FileManager.default.createDirectory(at: repository, withIntermediateDirectories: false)
        defer { try? FileManager.default.removeItem(at: repository) }

        var lines = ["Last synced with STREAM.md: 2026-12-03 (line 1)."]
        for group in 0..<20 {
            lines.append("## Subsystem: Route \(group)")
            for id in (group * 250)..<((group + 1) * 250) {
                lines.append("### test:\(id) State \(id)")
            }
        }
        lines.append("## Links")
        for id in 0..<4_999 { lines.append("- test:\(id) -> test:\(id + 1) : next [static]") }
        try lines.joined(separator: "\n").write(to: repository.appendingPathComponent("FIRMWARE_MAP.md"),
                                                   atomically: true, encoding: .utf8)
        try "Evidence\n".write(to: repository.appendingPathComponent("STREAM.md"), atomically: true, encoding: .utf8)

        let model = WorkbenchModel(repository: repository.path)
        XCTAssertEqual(model.map?.nodes.count, 5_000)
        let canvas = CanvasView(model: model)
        canvas.frame = CGRect(x: 0, y: 0, width: 900, height: 650)
        canvas.layout()
        let bitmap = try XCTUnwrap(NSBitmapImageRep(
            bitmapDataPlanes: nil, pixelsWide: 1800, pixelsHigh: 1300, bitsPerSample: 8,
            samplesPerPixel: 4, hasAlpha: true, isPlanar: false, colorSpaceName: .deviceRGB, bytesPerRow: 0, bitsPerPixel: 0
        ))
        let bitmapContext = try XCTUnwrap(NSGraphicsContext(bitmapImageRep: bitmap)).cgContext
        bitmapContext.translateBy(x: 0, y: 1300)
        bitmapContext.scaleBy(x: 2, y: -2)
        let graphics = NSGraphicsContext(cgContext: bitmapContext, flipped: true)

        func drawFrame() {
            NSGraphicsContext.saveGraphicsState()
            defer { NSGraphicsContext.restoreGraphicsState() }
            NSGraphicsContext.current = graphics
            canvas.draw(canvas.bounds)
            bitmapContext.flush()
        }

        func render(_ durationName: String, change: (Int) -> Void) {
            var timings: [Double] = []
            for index in 0..<24 {
                let start = CACurrentMediaTime()
                change(index)
                canvas.refresh()
                drawFrame()
                timings.append((CACurrentMediaTime() - start) * 1_000)
            }
            let ordered = timings.sorted()
            print("Canvas \(durationName), 5,000 nodes at 2×: median \(ordered[12].formatted(.number.precision(.fractionLength(2)))) ms, p95 \(ordered[22].formatted(.number.precision(.fractionLength(2)))) ms")
        }

        XCTAssertLessThan(canvas.scale, 0.23)
        drawFrame()
        render("overview pan and zoom") { index in
            model.navigate(.zoom(index.isMultiple(of: 2) ? 1.08 : 1 / 1.08))
            canvas.pan(by: CGSize(width: index.isMultiple(of: 2) ? 8 : -8, height: 0))
        }
        model.focusNode("test:1234")
        canvas.refresh()
        XCTAssertGreaterThanOrEqual(canvas.scale, 0.62)
        for (name, appearance, reduceTransparency) in [
            ("light detail", NSAppearance.Name.aqua, false),
            ("dark detail", NSAppearance.Name.darkAqua, false),
            ("reduced transparency detail", NSAppearance.Name.aqua, true)
        ] {
            canvas.reduceTransparency = reduceTransparency
            let current = try XCTUnwrap(NSAppearance(named: appearance))
            canvas.appearance = current
            current.performAsCurrentDrawingAppearance {
                render("\(name) in motion") { index in
                    model.navigate(.zoom(index.isMultiple(of: 2) ? 1.02 : 1 / 1.02))
                }
            }
            XCTAssertTrue(canvas.isMovingViewport)
            let deadline = ContinuousClock().now.advanced(by: .seconds(1))
            while canvas.isMovingViewport && ContinuousClock().now < deadline {
                try await Task.sleep(for: .milliseconds(20))
            }
            XCTAssertFalse(canvas.isMovingViewport)
            current.performAsCurrentDrawingAppearance {
                drawFrame()
            }
            let center = try XCTUnwrap(bitmap.colorAt(x: 900, y: 650))
            XCTAssertGreaterThan(center.alphaComponent, 0.9)
            let corner = try XCTUnwrap(bitmap.colorAt(x: 3, y: 3)?.usingColorSpace(.sRGB))
            if appearance == .darkAqua {
                XCTAssertLessThan(corner.redComponent, 0.25)
            } else {
                XCTAssertGreaterThan(corner.redComponent, 0.75)
            }
        }
    }
}

extension GraphRenderingTests {
    @MainActor
    func testHypothesisHasRepeatedGapsAgainstSolidLink() throws {
        _ = NSApplication.shared
        let folder = FileManager.default.temporaryDirectory.appendingPathComponent(UUID().uuidString)
        try FileManager.default.createDirectory(at: folder, withIntermediateDirectories: false)
        defer { try? FileManager.default.removeItem(at: folder) }
        try "Fixture\n".write(to: folder.appendingPathComponent("STREAM.md"), atomically: true, encoding: .utf8)

        func render(_ tag: String, _ appearance: NSAppearance.Name) throws -> [CGFloat] {
            let fixture = """
            Last synced with STREAM.md: SQLite (line 1).
            ## Subsystem: Test
            ### test:A Input
            ### test:B Output
            ## Links
            - test:A -> test:B : test path [\(tag)] (STREAM 1)
            """
            try fixture.write(to: folder.appendingPathComponent("FIRMWARE_MAP.md"), atomically: true, encoding: .utf8)
            let model = WorkbenchModel(repository: folder.path)
            let graph = try XCTUnwrap(model.layout)
            let edge = try XCTUnwrap(graph.edges.first { $0.linkID != nil })
            let canvas = CanvasView(model: model)
            canvas.frame = CGRect(x: 0, y: 0, width: 420, height: 440)
            canvas.appearance = try XCTUnwrap(NSAppearance(named: appearance))
            canvas.layout()
            let bitmap = try XCTUnwrap(NSBitmapImageRep(bitmapDataPlanes: nil, pixelsWide: 840,
                pixelsHigh: 880, bitsPerSample: 8, samplesPerPixel: 4, hasAlpha: true,
                isPlanar: false, colorSpaceName: .deviceRGB, bytesPerRow: 0, bitsPerPixel: 0))
            let context = try XCTUnwrap(NSGraphicsContext(bitmapImageRep: bitmap)).cgContext
            context.translateBy(x: 0, y: 880)
            context.scaleBy(x: 2, y: -2)
            NSGraphicsContext.saveGraphicsState()
            defer { NSGraphicsContext.restoreGraphicsState() }
            NSGraphicsContext.current = NSGraphicsContext(cgContext: context, flipped: true)
            canvas.effectiveAppearance.performAsCurrentDrawingAppearance { canvas.draw(canvas.bounds) }
            context.flush()
            if let directory = ProcessInfo.processInfo.environment["PLYR_RENDER_TEST_DIR"] {
                let file = URL(fileURLWithPath: directory).appendingPathComponent("\(appearance.rawValue)-\(tag).png")
                try XCTUnwrap(bitmap.representation(using: .png, properties: [:])).write(to: file)
            }
            // Sample the rendered curve away from node borders and the arrowhead.
            return try (10...80).map { index in
                let point = edge.point(at: CGFloat(index) / 100)
                let x = Int(420 + 2 * canvas.scale * (point.x - graph.bounds.midX))
                let y = Int(440 + 2 * canvas.scale * (point.y - graph.bounds.midY))
                return try XCTUnwrap(bitmap.colorAt(x: x, y: y)?.usingColorSpace(.deviceRGB)).redComponent
            }
        }

        for appearance in [NSAppearance.Name.aqua, .darkAqua] {
            let solid = try render("static", appearance)
            let dotted = try render("hypothesis", appearance)
            let gaps = zip(solid, dotted).map { abs($0 - $1) > 0.04 }
            let transitions = zip(gaps, gaps.dropFirst()).filter { $0 != $1 }.count
            XCTAssertGreaterThanOrEqual(transitions, 6, "Expected repeated dots and gaps in \(appearance)")
        }
    }
}
