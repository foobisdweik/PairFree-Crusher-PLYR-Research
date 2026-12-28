import AppKit
import Metal
import ResearchGraph
import XCTest
@testable import WorkbenchApp

final class MetalOverviewTests: XCTestCase {
    @MainActor
    func testMetalRendersCanvasAndRepositionsUploadedScene() throws {
        _ = NSApplication.shared
        guard let device = MTLCreateSystemDefaultDevice() else { throw XCTSkip("Metal device unavailable") }
        let overview = try XCTUnwrap(MetalOverview(rendererDevice: device))
        let fixture = FileManager.default.temporaryDirectory.appendingPathComponent(UUID().uuidString)
        try FileManager.default.createDirectory(at: fixture, withIntermediateDirectories: false)
        defer { try? FileManager.default.removeItem(at: fixture) }
        try """
        Last synced with STREAM.md: 2026-12-03 (line 1).
        ## Subsystem: Route
        ### test:1 Source
        ### test:2 Destination
        ## Links
        - test:1 -> test:2 : candidate [hypothesis]
        """.write(to: fixture.appendingPathComponent("FIRMWARE_MAP.md"), atomically: true, encoding: .utf8)
        try "Evidence\n".write(to: fixture.appendingPathComponent("STREAM.md"), atomically: true, encoding: .utf8)
        let map = try FirmwareMap.load(repository: fixture)
        let layout = GraphLayout(map: map, collapsed: [], controls: [])
        let node = try XCTUnwrap(layout.occurrences(of: "test:1").first)
        let link = try XCTUnwrap(map.links.first)
        XCTAssertTrue(overview.setScene(layout, selections: GraphSelections(), contrast: false,
                                        dottedLinks: [link.id]) { _ in .systemBlue })

        let width = 128
        let descriptor = MTLTextureDescriptor.texture2DDescriptor(pixelFormat: .bgra8Unorm,
                                                                  width: width, height: width, mipmapped: false)
        descriptor.usage = .renderTarget
        descriptor.storageMode = .shared
        let texture = try XCTUnwrap(device.makeTexture(descriptor: descriptor))
        let pass = MTLRenderPassDescriptor()
        pass.colorAttachments[0].texture = texture
        pass.colorAttachments[0].loadAction = .clear
        pass.colorAttachments[0].storeAction = .store
        pass.colorAttachments[0].clearColor = MTLClearColorMake(0, 0, 0, 0)

        func render(offset: Float) throws -> [UInt8] {
            let scale: Float = 0.20
            let origin = SIMD2<Float>(40 + offset - Float(node.frame.midX) * scale,
                                      40 - Float(node.frame.midY) * scale)
            let camera = MetalOverview.Camera(origin: origin,
                                               viewport: SIMD2(repeating: Float(width)), scale: scale)
            let command = try XCTUnwrap(overview.render(pass, camera: camera))
            command.commit()
            command.waitUntilCompleted()
            XCTAssertEqual(command.status, .completed, command.error?.localizedDescription ?? "")
            var pixels = [UInt8](repeating: 0, count: width * width * 4)
            pixels.withUnsafeMutableBytes {
                texture.getBytes($0.baseAddress!, bytesPerRow: width * 4,
                                 from: MTLRegionMake2D(0, 0, width, width), mipmapLevel: 0)
            }
            return pixels
        }

        let nodePixel = (40 * width + 40) * 4
        let translatedPixel = nodePixel + 48 * 4
        let first = try render(offset: 0)
        XCTAssertGreaterThan(first[nodePixel], 70)
        XCTAssertGreaterThan(first[nodePixel + 3], 150)
        XCTAssertEqual(first[translatedPixel + 3], 0)
        let second = try render(offset: 48)
        XCTAssertEqual(second[nodePixel + 3], 0)
        XCTAssertEqual(second[translatedPixel + 3], first[nodePixel + 3])
    }
}
