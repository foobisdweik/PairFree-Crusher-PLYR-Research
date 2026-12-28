import AppKit
import MetalKit
import ResearchGraph
import os

/// The overview uploads world-space geometry once per graph or style change.
/// Camera motion changes only the uniforms, so it does not rebuild paths.
@MainActor final class MetalOverview: MTKView {
    struct Vertex {
        var position: SIMD2<Float>
        var offset: SIMD2<Float> = .zero
        var stroke: SIMD2<Float> = .zero // signed distance from center and half width
        var dash: SIMD2<Float> = .zero // distance along the curve and dotted flag
        var color: SIMD4<Float>
    }

    struct Camera {
        var origin: SIMD2<Float>
        var viewport: SIMD2<Float>
        var scale: Float
    }

    private let queue: MTLCommandQueue
    private let pipeline: MTLRenderPipelineState
    private var vertices: MTLBuffer?
    private var count = 0
    private var wireCount = 0
    private var camera = Camera(origin: .zero, viewport: .one, scale: 1)
    private var loggedFrame = false
    private let logger = Logger(subsystem: "local.plyr.workbench", category: "canvas")

    init?(rendererDevice: MTLDevice?) {
        guard let device = rendererDevice, let queue = device.makeCommandQueue() else {
            return nil
        }
        let format: MTLPixelFormat = .bgra8Unorm
        do {
            let library = try device.makeLibrary(source: Self.shader, options: nil)
            let descriptor = MTLRenderPipelineDescriptor()
            descriptor.vertexFunction = library.makeFunction(name: "overviewVertex")
            descriptor.fragmentFunction = library.makeFunction(name: "overviewFragment")
            let attachment = descriptor.colorAttachments[0]!
            attachment.pixelFormat = format
            attachment.isBlendingEnabled = true
            attachment.sourceRGBBlendFactor = .one
            attachment.destinationRGBBlendFactor = .oneMinusSourceAlpha
            attachment.sourceAlphaBlendFactor = .one
            attachment.destinationAlphaBlendFactor = .oneMinusSourceAlpha
            pipeline = try device.makeRenderPipelineState(descriptor: descriptor)
        } catch {
            Logger(subsystem: "local.plyr.workbench", category: "canvas")
                .error("Metal overview unavailable: \(error.localizedDescription, privacy: .public)")
            return nil
        }
        self.queue = queue
        super.init(frame: .zero, device: device)
        colorPixelFormat = format
        clearColor = MTLClearColorMake(0, 0, 0, 0)
        isPaused = true
        enableSetNeedsDisplay = true
        autoresizingMask = [.width, .height]
        layer?.isOpaque = false
        setAccessibilityElement(false)
    }

    required init(coder: NSCoder) { fatalError("MetalOverview is created programmatically.") }
    override var isOpaque: Bool { false }
    override func hitTest(_ point: NSPoint) -> NSView? { nil }

    func setScene(_ layout: GraphLayout, selections: GraphSelections, contrast: Bool,
                  dottedLinks: Set<Int>, color: (String) -> NSColor) -> Bool {
        let label = Self.rgba(.labelColor, alpha: 1)
        let accents = Dictionary(uniqueKeysWithValues: layout.regions.map {
            ($0.id, Self.rgba(color($0.id), alpha: 1))
        })
        let neutral = Self.rgba(.secondaryLabelColor, alpha: 1)
        var mesh = Mesh()
        for edge in layout.edges {
            let source = edge.sourceOccurrenceID.flatMap(layout.occurrence(id:))
            let destination = edge.destinationOccurrenceID.flatMap(layout.occurrence(id:))
            let highlighted = source.map { selections.highlighted.contains($0.nodeID) } == true &&
                destination.map { selections.highlighted.contains($0.nodeID) } == true
            var tint = highlighted ? label : (source.flatMap { accents[$0.subsystemID] } ?? neutral)
            tint.w = highlighted ? 0.85 : contrast ? 0.85 : 0.46
            mesh.curve(edge, width: highlighted ? 1.25 : 0.7, color: tint,
                       dotted: edge.linkID.map(dottedLinks.contains) == true)
        }
        let wires = mesh.vertices.count
        for node in layout.occurrences {
            var tint = accents[node.subsystemID] ?? neutral
            tint.w = contrast ? 1 : 0.73
            mesh.node(node, color: tint, outline: selections.selected == node.id ? 1.5 :
                selections.highlighted.contains(node.nodeID) ? 0.9 : 0, outlineColor: label)
        }

        let buffer = mesh.vertices.withUnsafeBytes { bytes in
            bytes.baseAddress.flatMap { device?.makeBuffer(bytes: $0, length: bytes.count) }
        }
        guard mesh.vertices.isEmpty || buffer != nil else { return false }
        vertices = buffer
        count = mesh.vertices.count
        wireCount = wires
        return true
    }

    func updateCamera(origin: CGPoint, scale: CGFloat) {
        camera = Camera(origin: Self.point(origin),
                        viewport: SIMD2(Float(max(1, bounds.width)), Float(max(1, bounds.height))),
                        scale: Float(scale))
        needsDisplay = true
    }

    override func draw(_ dirtyRect: NSRect) {
        guard let pass = currentRenderPassDescriptor, let drawable = currentDrawable,
              let command = render(pass, camera: camera) else { return }
        if !loggedFrame {
            loggedFrame = true
            let logger = self.logger
            command.addCompletedHandler { result in
                if result.status == .completed { logger.info("Presented Metal topology overview") }
            }
        }
        command.present(drawable)
        command.commit()
    }

    // The same encoding path is used for the drawable and for offscreen verification.
    func render(_ pass: MTLRenderPassDescriptor, camera: Camera) -> MTLCommandBuffer? {
        guard let buffer = queue.makeCommandBuffer(),
              let encoder = buffer.makeRenderCommandEncoder(descriptor: pass) else { return nil }
        let firstVertex = camera.scale >= 0.035 ? 0 : wireCount
        if let vertices, count > firstVertex {
            var camera = camera
            encoder.setRenderPipelineState(pipeline)
            encoder.setVertexBuffer(vertices, offset: 0, index: 0)
            encoder.setVertexBytes(&camera, length: MemoryLayout<Camera>.stride, index: 1)
            encoder.drawPrimitives(type: .triangle, vertexStart: firstVertex, vertexCount: count - firstVertex)
        }
        encoder.endEncoding()
        return buffer
    }

    private static func rgba(_ color: NSColor, alpha: Float) -> SIMD4<Float> {
        let resolved = color.usingColorSpace(.sRGB) ?? NSColor.gray
        return SIMD4(Float(resolved.redComponent), Float(resolved.greenComponent), Float(resolved.blueComponent), alpha)
    }

    nonisolated private static func point(_ position: CGPoint) -> SIMD2<Float> {
        SIMD2(Float(position.x), Float(position.y))
    }

    private struct Mesh {
        var vertices: [Vertex] = []

        mutating func node(_ node: GraphOccurrence, color: SIMD4<Float>, outline: Float,
                           outlineColor: SIMD4<Float>) {
            let frame = node.frame
            let corners = node.role == .decision ? [
                CGPoint(x: frame.midX, y: frame.minY), CGPoint(x: frame.maxX, y: frame.midY),
                CGPoint(x: frame.midX, y: frame.maxY), CGPoint(x: frame.minX, y: frame.midY)
            ] : [
                CGPoint(x: frame.minX, y: frame.minY), CGPoint(x: frame.maxX, y: frame.minY),
                CGPoint(x: frame.maxX, y: frame.maxY), CGPoint(x: frame.minX, y: frame.maxY)
            ]
            let face = corners.map { Vertex(position: MetalOverview.point($0), color: color) }
            vertices.append(contentsOf: [face[0], face[1], face[2], face[0], face[2], face[3]])
            if outline > 0 {
                for index in corners.indices {
                    segment(corners[index], corners[(index + 1) % 4], start: 0,
                            width: outline, color: outlineColor, dotted: false)
                }
            }
        }

        mutating func curve(_ edge: GraphEdge, width: Float, color: SIMD4<Float>, dotted: Bool) {
            let controlPolygon = Self.distance(edge.source, edge.controlPoint1) +
                Self.distance(edge.controlPoint1, edge.controlPoint2) +
                Self.distance(edge.controlPoint2, edge.destination)
            let steps = min(96, max(8, Int(controlPolygon / 24)))
            var distance: CGFloat = 0
            var previous = edge.source
            for index in 1...steps {
                let next = edge.point(at: CGFloat(index) / CGFloat(steps))
                segment(previous, next, start: distance, width: width, color: color, dotted: dotted)
                distance += Self.distance(previous, next)
                previous = next
            }
        }

        private static func distance(_ a: CGPoint, _ b: CGPoint) -> CGFloat {
            hypot(b.x - a.x, b.y - a.y)
        }

        private mutating func segment(_ a: CGPoint, _ b: CGPoint, start: CGFloat, width: Float,
                                      color: SIMD4<Float>, dotted: Bool) {
            let length = Self.distance(a, b)
            guard length > 0 else { return }
            let direction = SIMD2(Float((a.y - b.y) / length), Float((b.x - a.x) / length))
            let half = width / 2
            let extent = half + 0.5
            let offset = direction * extent
            let flag: Float = dotted ? 1 : 0
            let p = MetalOverview.point(a)
            let q = MetalOverview.point(b)
            let left = Vertex(position: p, offset: offset, stroke: SIMD2(extent, half),
                              dash: SIMD2(Float(start), flag), color: color)
            let right = Vertex(position: p, offset: -offset, stroke: SIMD2(-extent, half),
                               dash: left.dash, color: color)
            let endLeft = Vertex(position: q, offset: offset, stroke: left.stroke,
                                 dash: SIMD2(Float(start + length), flag), color: color)
            let endRight = Vertex(position: q, offset: -offset, stroke: right.stroke,
                                  dash: endLeft.dash, color: color)
            vertices.append(contentsOf: [left, right, endLeft, right, endRight, endLeft])
        }
    }

    private static let shader = """
    #include <metal_stdlib>
    using namespace metal;
    struct Vertex { float2 position, offset, stroke, dash; float4 color; };
    struct Camera { float2 origin, viewport; float scale; };
    struct Raster { float4 position [[position]]; float2 stroke, dash; float4 color; };

    vertex Raster overviewVertex(uint id [[vertex_id]], const device Vertex *vertices [[buffer(0)]],
                                 constant Camera &camera [[buffer(1)]]) {
        Vertex v = vertices[id];
        float2 p = (v.position * camera.scale + camera.origin + v.offset) / camera.viewport;
        return { float4(2 * p.x - 1, 1 - 2 * p.y, 0, 1),
                 v.stroke, float2(v.dash.x * camera.scale, v.dash.y), v.color };
    }

    fragment float4 overviewFragment(Raster v [[stage_in]]) {
        float alpha = v.color.a;
        if (v.stroke.y > 0)
            alpha *= saturate(v.stroke.y + 0.5 - abs(v.stroke.x));
        if (v.dash.y > 0 && fmod(v.dash.x, 5.0) > 1.5)
            discard_fragment();
        return float4(v.color.rgb * alpha, alpha);
    }
    """
}
