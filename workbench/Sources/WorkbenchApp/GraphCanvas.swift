import AppKit
import Metal
import ResearchGraph
import SwiftUI

struct GraphCanvas: NSViewRepresentable {
    @ObservedObject var model: WorkbenchModel
    @Environment(\.accessibilityReduceTransparency) private var reduceTransparency
    @Environment(\.accessibilityReduceMotion) private var reduceMotion
    @Environment(\.colorSchemeContrast) private var contrast

    func makeNSView(context: Context) -> CanvasView { CanvasView(model: model) }

    func updateNSView(_ view: CanvasView, context: Context) {
        view.reduceTransparency = reduceTransparency
        view.reduceMotion = reduceMotion
        view.increaseContrast = contrast == .increased
        view.refresh()
    }
}

@MainActor final class CanvasView: NSView {
    private let model: WorkbenchModel
    private(set) var scale: CGFloat = 1
    private var origin = CGPoint.zero
    private var processedNavigation: UUID?
    private var lastViewportSize = CGSize.zero
    private var fittingSystem = true
    private var panning = false
    private var viewportMotion: Timer?
    var isMovingViewport: Bool { viewportMotion != nil || cameraMotion != nil }
    private var feedbackTimer: Timer?
    private var cameraMotion: CameraMotion?
    private var selectionBegan: TimeInterval?
    private(set) var selectionFeedback: CGFloat = 0
    private static let cameraDuration: TimeInterval = 0.24
    private static let selectionDuration: TimeInterval = 0.26

    private struct CameraMotion {
        let start: TimeInterval
        let fromScale: CGFloat
        let toScale: CGFloat
        let fromOrigin: CGPoint
        let toOrigin: CGPoint
    }
    private var lastDrag = CGPoint.zero
    private var tabMonitor: Any?
    private var resignObserver: NSObjectProtocol?
    private var menuActions: [() -> Void] = []
    var reduceTransparency = false { didSet { if oldValue != reduceTransparency { needsDisplay = true } } }
    var reduceMotion = false {
        didSet {
            guard oldValue != reduceMotion else { return }
            if reduceMotion { stopFeedback(finishCamera: true) }
            needsDisplay = true
        }
    }
    var increaseContrast = false { didSet { if oldValue != increaseContrast { needsDisplay = true } } }
    private var lastSelections: GraphSelections?
    private var lastValues: [String: String] = [:]
    private var lastPulse: [String: Date] = [:]
    private var cachedFace: (size: CGSize, isDark: Bool, image: CGImage?)?
    private var dots = CGMutablePath()
    private var dotsSize = CGSize.zero
    private lazy var links = Dictionary(uniqueKeysWithValues: (model.map?.links ?? []).map { ($0.id, $0) })
    private lazy var dottedLinkIDs = Set(links.values.filter {
        $0.evidence.kinds.contains(.hypothesis)
    }.map(\.id))
    private lazy var metalOverview = MetalOverview(rendererDevice: MTLCreateSystemDefaultDevice())
    private var overviewStyle: OverviewStyle?

    private struct OverviewStyle: Equatable {
        let graph: GraphSelections
        let appearance: NSAppearance.Name
        let contrast: Bool
    }
    private let backdrop = NSColor(name: nil) { appearance in
        appearance.bestMatch(from: [.darkAqua, .aqua]) == .darkAqua
            ? NSColor(srgbRed: 0.07, green: 0.09, blue: 0.12, alpha: 1)
            : NSColor(srgbRed: 0.91, green: 0.94, blue: 0.97, alpha: 1)
    }

    init(model: WorkbenchModel) {
        self.model = model
        super.init(frame: .zero)
        wantsLayer = true
        setAccessibilityElement(true)
        setAccessibilityRole(.group)
        setAccessibilityLabel("System graph. Use the subsystem list and search to navigate.")
    }

    required init?(coder: NSCoder) { nil }
    override var isFlipped: Bool { true }
    override var acceptsFirstResponder: Bool { true }

    override func viewDidMoveToWindow() {
        super.viewDidMoveToWindow()
        if let tabMonitor { NSEvent.removeMonitor(tabMonitor); self.tabMonitor = nil }
        if let resignObserver { NotificationCenter.default.removeObserver(resignObserver); self.resignObserver = nil }
        model.rawHeld = false
        guard let window else {
            viewportMotion?.invalidate()
            viewportMotion = nil
            stopFeedback(finishCamera: true)
            return
        }
        tabMonitor = NSEvent.addLocalMonitorForEvents(matching: [.keyDown, .keyUp]) { [weak self, weak window] event in
            if event.keyCode == 48, event.window === window, self?.model.rawHeld != (event.type == .keyDown) {
                self?.model.rawHeld = event.type == .keyDown
            }
            return event
        }
        resignObserver = NotificationCenter.default.addObserver(
            forName: NSWindow.didResignKeyNotification, object: window, queue: .main
        ) { [weak self] _ in
            MainActor.assumeIsolated { self?.model.rawHeld = false }
        }
    }

    override func layout() {
        super.layout()
        let size = bounds.size
        guard size != lastViewportSize, size.width > 1, size.height > 1, let graph = model.layout else { return }
        if fittingSystem || lastViewportSize == .zero {
            fit(graph.bounds, maximum: 1.25, minimum: 0.0001)
        } else {
            // Keep the same part of the map centered when panes resize.
            cameraMotion = nil
            origin.x += (size.width - lastViewportSize.width) / 2
            origin.y += (size.height - lastViewportSize.height) / 2
            needsDisplay = true
        }
        lastViewportSize = size
    }

    func refresh() {
        if let request = model.navigation, request.id != processedNavigation, let graph = model.layout {
            processedNavigation = request.id
            switch request.target {
            case .fit:
                fittingSystem = true
                fit(graph.bounds, maximum: 1.25, minimum: 0.0001, animated: true)
            case .zoom(let factor): zoom(by: factor, around: CGPoint(x: bounds.midX, y: bounds.midY))
            case .subsystem(let id):
                fittingSystem = false
                if let region = graph.region(id: id) { fit(region.frame, maximum: 1.1, minimum: 0.52, animated: true) }
            case .occurrence(let id):
                fittingSystem = false
                if let occurrence = graph.occurrence(id: id) {
                    fit(occurrence.frame, maximum: 1.18, minimum: 0.9, animated: true)
                }
            }
        }
        if !reduceMotion, window != nil,
           lastSelections?.selected != model.graph.selected, model.graph.selected != nil {
            selectionBegan = ProcessInfo.processInfo.systemUptime
            selectionFeedback = 1
            startFeedback()
        }
        if !reduceMotion, window != nil, lastPulse != model.changedNodes, !model.changedNodes.isEmpty {
            startFeedback()
        }
        let values = model.canvasValues
        if lastSelections != model.graph || lastValues != values ||
            lastPulse != model.changedNodes || (!reduceMotion && !model.changedNodes.isEmpty) {
            lastSelections = model.graph
            lastValues = values
            lastPulse = model.changedNodes
            needsDisplay = true
        }
    }

    override func viewDidChangeEffectiveAppearance() {
        super.viewDidChangeEffectiveAppearance()
        needsDisplay = true
    }

    private func fit(_ box: CGRect, maximum: CGFloat, minimum: CGFloat, animated: Bool = false) {
        guard box.width > 0, box.height > 0, !bounds.isEmpty else { return }
        let proportion = min((bounds.width - 44) / box.width, (bounds.height - 44) / box.height)
        let targetScale = min(maximum, max(minimum, proportion))
        let targetOrigin = CGPoint(x: bounds.midX - box.midX * targetScale, y: bounds.midY - box.midY * targetScale)
        if animated, !reduceMotion, window != nil, targetScale != scale || targetOrigin != origin {
            cameraMotion = CameraMotion(start: ProcessInfo.processInfo.systemUptime,
                                        fromScale: scale, toScale: targetScale,
                                        fromOrigin: origin, toOrigin: targetOrigin)
            startFeedback()
        } else {
            cameraMotion = nil
            scale = targetScale
            origin = targetOrigin
        }
        needsDisplay = true
    }

    private func startFeedback() {
        guard feedbackTimer == nil else { return }
        let timer = Timer(timeInterval: 1 / 30, repeats: true) { [weak self] _ in
            MainActor.assumeIsolated { self?.stepFeedback() }
        }
        feedbackTimer = timer
        RunLoop.main.add(timer, forMode: .common)
    }

    private func stepFeedback() {
        let now = ProcessInfo.processInfo.systemUptime
        if let camera = cameraMotion {
            let t = min(1, (now - camera.start) / Self.cameraDuration)
            let eased = t * t * (3 - 2 * t)
            scale = camera.fromScale + (camera.toScale - camera.fromScale) * eased
            origin = CGPoint(x: camera.fromOrigin.x + (camera.toOrigin.x - camera.fromOrigin.x) * eased,
                             y: camera.fromOrigin.y + (camera.toOrigin.y - camera.fromOrigin.y) * eased)
            if t >= 1 { cameraMotion = nil }
        }
        if let selectionBegan {
            selectionFeedback = max(0, 1 - (now - selectionBegan) / Self.selectionDuration)
            if selectionFeedback == 0 { self.selectionBegan = nil }
        }
        let livePulse = model.changedNodes.values.contains { Date().timeIntervalSince($0) < 0.65 }
        if cameraMotion == nil, selectionBegan == nil, !livePulse {
            stopFeedback(finishCamera: false)
        }
        needsDisplay = true
    }

    private func stopFeedback(finishCamera: Bool) {
        if finishCamera, let camera = cameraMotion {
            scale = camera.toScale
            origin = camera.toOrigin
        }
        cameraMotion = nil
        selectionBegan = nil
        selectionFeedback = 0
        feedbackTimer?.invalidate()
        feedbackTimer = nil
    }

    private func world(_ point: CGPoint) -> CGPoint {
        CGPoint(x: (point.x - origin.x) / scale, y: (point.y - origin.y) / scale)
    }

    private func zoom(by factor: CGFloat, around point: CGPoint) {
        fittingSystem = false
        cameraMotion = nil
        let anchored = world(point)
        scale = max(0.0001, min(3, scale * factor))
        origin = CGPoint(x: point.x - anchored.x * scale, y: point.y - anchored.y * scale)
        beginViewportMotion()
    }

    override func magnify(with event: NSEvent) {
        zoom(by: max(0.1, 1 + event.magnification), around: convert(event.locationInWindow, from: nil))
    }

    override func scrollWheel(with event: NSEvent) {
        if event.modifierFlags.contains(.command) || !event.hasPreciseScrollingDeltas {
            zoom(by: exp(event.scrollingDeltaY * 0.035), around: convert(event.locationInWindow, from: nil))
        } else {
            pan(by: CGSize(width: event.scrollingDeltaX, height: event.scrollingDeltaY))
        }
    }

    private func point(_ event: NSEvent) -> CGPoint { world(convert(event.locationInWindow, from: nil)) }

    private func occurrence(at point: CGPoint) -> GraphOccurrence? {
        model.layout?.occurrences(in: CGRect(origin: point, size: CGSize(width: 1, height: 1)))
            .last { $0.frame.contains(point) }
    }

    override func mouseDown(with event: NSEvent) {
        window?.makeFirstResponder(self)
        let location = point(event)
        if let occurrence = occurrence(at: location) {
            model.select(occurrence.id)
            if event.clickCount == 2 { model.navigate(.occurrence(occurrence.id)) }
        } else if let region = model.layout?.regions.first(where: { $0.header.contains(location) }) {
            if scale >= 0.30, location.x >= region.header.maxX - 42 { model.toggleCollapsed(region.id) }
            else { model.toggleColor(region.id) }
        } else {
            lastDrag = convert(event.locationInWindow, from: nil)
            panning = true
            NSCursor.closedHand.push()
        }
    }

    override func mouseDragged(with event: NSEvent) {
        guard panning else { return }
        let current = convert(event.locationInWindow, from: nil)
        pan(by: CGSize(width: current.x - lastDrag.x, height: current.y - lastDrag.y))
        lastDrag = current
    }

    func pan(by delta: CGSize) {
        fittingSystem = false
        cameraMotion = nil
        origin.x += delta.width
        origin.y += delta.height
        beginViewportMotion()
    }

    private func beginViewportMotion() {
        let interval: TimeInterval = 0.12
        if let viewportMotion {
            viewportMotion.fireDate = Date(timeIntervalSinceNow: interval)
        } else {
            let timer = Timer(timeInterval: interval, repeats: false) { [weak self] _ in
                MainActor.assumeIsolated {
                    self?.viewportMotion = nil
                    self?.needsDisplay = true
                }
            }
            viewportMotion = timer
            RunLoop.main.add(timer, forMode: .common)
        }
        needsDisplay = true
    }

    override func mouseUp(with event: NSEvent) {
        if panning { NSCursor.pop(); panning = false }
    }

    override func menu(for event: NSEvent) -> NSMenu? {
        guard let occurrence = occurrence(at: point(event)), let graph = model.layout else { return nil }
        let menu = NSMenu()
        menuActions.removeAll()
        let nodeID = occurrence.anchorID ?? occurrence.nodeID
        func add(_ title: String, to menu: NSMenu, action: @escaping () -> Void) {
            let item = NSMenuItem(title: title, action: #selector(runMenu(_:)), keyEquivalent: "")
            item.target = self
            item.tag = menuActions.count
            menuActions.append(action)
            menu.addItem(item)
        }
        let other = graph.occurrences(of: occurrence.nodeID).filter { $0.id != occurrence.id }
        if !other.isEmpty {
            let locations = NSMenu(title: "Other Locations")
            for location in other {
                add(graph.region(id: location.subsystemID)?.title ?? location.subsystemID, to: locations) { [weak self] in
                    self?.model.focusNode(location.nodeID, in: location.subsystemID)
                }
            }
            let item = NSMenuItem(title: "Other Locations", action: nil, keyEquivalent: "")
            item.submenu = locations
            menu.addItem(item)
        }
        add("Highlight Upstream", to: menu) { [weak self] in self?.model.highlight(nodeID, upstream: true) }
        add("Highlight Downstream", to: menu) { [weak self] in self?.model.highlight(nodeID, upstream: false) }
        if let location = model.map?.nodes[nodeID]?.ghidra {
            add("Locate in Ghidra…", to: menu) { [weak self] in
                NSPasteboard.general.clearContents()
                NSPasteboard.general.setString(location.descriptor, forType: .string)
                self?.model.message = "The Ghidra location is on the clipboard. Open the identified project and program and check the address space before navigating.\n\n\(location.descriptor)"
            }
        }
        let bound = model.catalog?.observations.filter { $0.mapID == nodeID }.map(\.id) ?? []
        if !bound.isEmpty, model.service != nil {
            let recorded = Set(model.service?.recordingIDs ?? [])
            let isRecording = Set(bound).isSubset(of: recorded)
            add(isRecording ? "Stop Recording Node" : "Record Node", to: menu) { [weak self] in
                let ids = isRecording ? recorded.subtracting(bound) : recorded.union(bound)
                self?.model.setRecording(ids.sorted())
            }
        }
        return menu
    }

    @objc private func runMenu(_ item: NSMenuItem) {
        if menuActions.indices.contains(item.tag) { menuActions[item.tag]() }
    }

    override func draw(_ dirtyRect: NSRect) {
        guard let context = NSGraphicsContext.current?.cgContext else { return }
        let isDark = effectiveAppearance.bestMatch(from: [.darkAqua, .aqua]) == .darkAqua
        drawBackdrop(dirtyRect, context: context)
        guard let graph = model.layout else { return }

        let topLeft = world(dirtyRect.origin)
        let visible = CGRect(x: topLeft.x, y: topLeft.y, width: dirtyRect.width / scale, height: dirtyRect.height / scale)
        context.saveGState()
        context.translateBy(x: origin.x, y: origin.y)
        context.scaleBy(x: scale, y: scale)
        for region in graph.regions where region.frame.intersects(visible) { drawRegion(region) }
        if scale < 0.23, window?.isVisible == true, drawMetalOverview(graph) {
            context.restoreGState()
            return
        }
        if overviewStyle != nil { metalOverview?.isHidden = true }
        let edgeViewport = visible.insetBy(dx: -12 / scale, dy: -12 / scale)
        let edges = graph.edges(in: edgeViewport)
        let occurrences = graph.occurrences(in: visible.insetBy(dx: -12, dy: -12))
        if scale < 0.23 {
            drawOverview(occurrences, edges: edges, in: graph, context: context)
            context.restoreGState()
            return
        }
        for edge in edges { drawEdge(edge, in: graph) }
        if !isMovingViewport, scale >= 0.62 {
            var labelFrames: [CGRect] = []
            for edge in edges {
                if let frame = branchFrame(edge, graph: graph, occupied: labelFrames) {
                    drawBranch(edge, in: frame)
                    labelFrames.append(frame)
                }
            }
        }
        let glass = NodeGlass(isDark: isDark, reduceTransparency: reduceTransparency,
                              increaseContrast: increaseContrast)
        var frost: CGImage?
        if glass.allowsFrost, !isMovingViewport, scale >= 0.62, let size = occurrences.first(where: { $0.role != .decision })?.frame.size {
            if cachedFace?.size != size || cachedFace?.isDark != isDark {
                cachedFace = (size, isDark, glass.makeFace(size: size))
            }
            frost = cachedFace?.image
        }
        for occurrence in occurrences { drawNode(occurrence, glass: glass, frost: frost) }
        context.restoreGState()
    }

    private func drawMetalOverview(_ graph: GraphLayout) -> Bool {
        guard let overview = metalOverview else { return false }
        let style = OverviewStyle(graph: model.graph, appearance: effectiveAppearance.name, contrast: increaseContrast)
        if style != overviewStyle {
            guard overview.setScene(graph, selections: model.graph, contrast: increaseContrast,
                                    dottedLinks: dottedLinkIDs, color: model.subsystemColor) else { return false }
            overviewStyle = style
        }
        if overview.superview == nil {
            overview.frame = bounds
            addSubview(overview)
        }
        overview.isHidden = false
        overview.updateCamera(origin: origin, scale: scale)
        return true
    }

    private func drawOverview(_ nodes: [GraphOccurrence], edges: [GraphEdge], in graph: GraphLayout,
                              context: CGContext) {
        // Batch each accent into one stroke and one fill at overview scale.
        let emphasizedWires = CGMutablePath()
        var wires: [String: CGMutablePath] = [:]
        var dottedWires: [String: CGMutablePath] = [:]
        for edge in edges where scale >= 0.035 {
            let id = edge.sourceOccurrenceID.flatMap { graph.occurrence(id: $0)?.subsystemID } ?? ""
            let accent = model.graph.colored.contains(id) ? id : ""
            let dotted = edge.linkID.map(dottedLinkIDs.contains) == true
            let path = (dotted ? dottedWires : wires)[accent] ?? CGMutablePath()
            path.move(to: edge.source)
            path.addCurve(to: edge.destination, control1: edge.controlPoint1, control2: edge.controlPoint2)
            if dotted { dottedWires[accent] = path }
            else { wires[accent] = path }
            if !dotted, !model.graph.highlighted.isEmpty,
               let source = edge.sourceOccurrenceID.flatMap({ graph.occurrence(id: $0)?.nodeID }),
               let destination = edge.destinationOccurrenceID.flatMap({ graph.occurrence(id: $0)?.nodeID }),
               model.graph.highlighted.contains(source), model.graph.highlighted.contains(destination) {
                emphasizedWires.move(to: edge.source)
                emphasizedWires.addLine(to: edge.destination)
            }
        }
        context.setLineWidth(0.5 / scale)
        for (accent, path) in wires.sorted(by: { $0.key < $1.key }) {
            let color = model.subsystemColor(accent).withAlphaComponent(increaseContrast ? 0.85 : 0.40)
            context.setStrokeColor(color.cgColor)
            context.addPath(path)
            context.strokePath()
        }
        context.setLineDash(phase: 0, lengths: [1.5 / scale, 3.5 / scale])
        for (accent, path) in dottedWires.sorted(by: { $0.key < $1.key }) {
            context.setStrokeColor(model.subsystemColor(accent).withAlphaComponent(increaseContrast ? 0.85 : 0.46).cgColor)
            context.addPath(path)
            context.strokePath()
        }
        context.setLineDash(phase: 0, lengths: [])
        if !emphasizedWires.isEmpty {
            context.setStrokeColor(NSColor.labelColor.withAlphaComponent(0.75).cgColor)
            context.setLineWidth(1.1 / scale)
            context.addPath(emphasizedWires)
            context.strokePath()
        }
        var tiles: [String: CGMutablePath] = [:]
        for node in nodes {
            let accent = model.graph.colored.contains(node.subsystemID) ? node.subsystemID : ""
            let path = tiles[accent, default: CGMutablePath()]
            if node.role == .decision || node.role == .entry {
                path.addPath(NodeGlass.outline(for: node.role, frame: node.frame).cgPath)
            } else {
                path.addRect(node.frame)
            }
            tiles[accent] = path
        }
        for (accent, path) in tiles {
            let color = model.subsystemColor(accent).withAlphaComponent(increaseContrast ? 1 : 0.63)
            context.setFillColor(color.cgColor)
            context.addPath(path)
            context.fillPath()
        }
        if !model.graph.highlighted.isEmpty {
            let frames = nodes.filter { model.graph.highlighted.contains($0.nodeID) }.map(\.frame)
            context.setStrokeColor(NSColor.labelColor.cgColor)
            context.setLineWidth(0.8 / scale)
            let outline = CGMutablePath()
            outline.addRects(frames)
            context.addPath(outline)
            context.strokePath()
        }
        if let selected = model.selected, nodes.contains(where: { $0.id == selected.id }) {
            let color = model.graph.colored.contains(selected.subsystemID) ?
                model.subsystemColor(selected.subsystemID) : .labelColor
            context.setStrokeColor(color.cgColor)
            context.setLineWidth(1.5 / scale)
            context.stroke(selected.frame)
        }
    }

    private func drawBackdrop(_ rect: CGRect, context: CGContext) {
        let canvasColor = reduceTransparency || increaseContrast ? NSColor.controlBackgroundColor : backdrop
        canvasColor.setFill()
        rect.fill()

        guard !increaseContrast, scale >= 0.18 else { return }
        let spacing: CGFloat = 22
        if dotsSize != bounds.size {
            dotsSize = bounds.size
            dots = CGMutablePath()
            for x in stride(from: -spacing, through: bounds.maxX + spacing, by: spacing) {
                for y in stride(from: -spacing, through: bounds.maxY + spacing, by: spacing) {
                    dots.addEllipse(in: CGRect(x: x, y: y, width: 1.15, height: 1.15))
                }
            }
        }
        context.saveGState()
        context.translateBy(x: origin.x.truncatingRemainder(dividingBy: spacing),
                            y: origin.y.truncatingRemainder(dividingBy: spacing))
        context.setFillColor(NSColor.separatorColor.withAlphaComponent(0.32).cgColor)
        context.addPath(dots)
        context.fillPath()
        context.restoreGState()
    }

    private func drawRegion(_ region: GraphRegion) {
        let color = model.subsystemColor(region.id)
        let outline = NSBezierPath(roundedRect: region.frame, xRadius: 15, yRadius: 15)
        let base = NSColor.controlBackgroundColor
        if model.graph.colored.contains(region.id), !increaseContrast {
            (base.blended(withFraction: 0.055, of: color) ?? base).withAlphaComponent(reduceTransparency ? 1 : 0.62).setFill()
        } else {
            base.withAlphaComponent(reduceTransparency || increaseContrast ? 1 : 0.18).setFill()
        }
        outline.fill()
        color.withAlphaComponent(increaseContrast ? 0.85 : 0.26).setStroke()
        outline.lineWidth = max(1, 0.6 / scale)
        outline.stroke()
        if !region.isCollapsed, scale >= 0.35 {
            let separator = NSBezierPath()
            separator.move(to: CGPoint(x: region.header.minX + 18, y: region.header.maxY))
            separator.line(to: CGPoint(x: region.header.maxX - 18, y: region.header.maxY))
            color.withAlphaComponent(0.26).setStroke()
            separator.lineWidth = 1
            separator.stroke()
        }
        let overview = scale < 0.30
        let inset = region.header.insetBy(dx: 12, dy: 3)
        let title = overview ? region.title.components(separatedBy: " (")[0] : region.title
        let titleSize = overview ? min(86, 9.5 / scale) : min(31, max(15, 9 / scale))
        let titleY = overview ? inset.minY : inset.midY - titleSize * 0.65
        drawLabel(title, at: CGPoint(x: inset.minX, y: titleY),
                  width: inset.width - (overview ? 8 : 34), size: titleSize, weight: .semibold,
                  color: overview ? .labelColor : color)
        if !overview {
            drawLabel(region.isCollapsed ? "+" : "−",
                      at: CGPoint(x: region.header.maxX - 28, y: inset.midY - 12),
                      width: 24, size: 17, weight: .medium, color: color)
        }
    }

    private func drawNode(_ occurrence: GraphOccurrence, glass: NodeGlass, frost: CGImage?) {
        let rect = occurrence.frame
        let selected = model.graph.selected == occurrence.id || model.graph.highlighted.contains(occurrence.nodeID)
        let colored = model.graph.colored.contains(occurrence.subsystemID)
        let accent = selected && !colored ? NSColor.labelColor : model.subsystemColor(occurrence.subsystemID)
        let shape = NodeGlass.outline(for: occurrence.role, frame: rect)
        let detailed = glass.allowsFrost && !isMovingViewport && scale >= 0.62
        if occurrence.id == model.graph.selected, selectionFeedback > 0 {
            let spread = (1 - selectionFeedback) * 10 + 2
            let halo = NodeGlass.outline(for: occurrence.role, frame: rect.insetBy(dx: -spread, dy: -spread))
            accent.withAlphaComponent(selectionFeedback * 0.56).setStroke()
            halo.lineWidth = 1.6
            halo.stroke()
        }
        glass.draw(shape, frost: frost, accent: accent, role: occurrence.role, colored: colored,
                   selected: selected, scale: scale, detailed: detailed)
        guard scale >= 0.39 else { return }
        if let decision = occurrence.decision {
            let width = rect.width * 0.72
            let x = rect.midX - width / 2
            drawLabel(decision.question, at: CGPoint(x: x, y: rect.midY - 14), width: width,
                      size: 14, weight: .semibold, color: .labelColor, alignment: .center)
            drawLabel(decision.detail, at: CGPoint(x: x, y: rect.midY + 5), width: width,
                      size: 10, weight: .medium, color: .secondaryLabelColor, alignment: .center)
            return
        }
        if occurrence.role == .state {
            accent.withAlphaComponent(colored ? 0.8 : 0.48).setFill()
            NSBezierPath(roundedRect: CGRect(x: rect.minX + 5, y: rect.minY + 12, width: 2.5,
                                            height: rect.height - 24), xRadius: 1, yRadius: 1).fill()
        }
        let inset: CGFloat = occurrence.role == .entry ? 19 : 13
        let marker = occurrence.isShared ? "↗  " : occurrence.isControl ? "◈  " : ""
        drawLabel(marker + model.title(for: occurrence), at: CGPoint(x: rect.minX + inset, y: rect.minY + 7),
                  width: rect.width - 2 * inset, size: 13, weight: .semibold,
                  color: model.map?.nodes[occurrence.nodeID]?.isRetired == true ? .tertiaryLabelColor : .labelColor)
        let node = model.map?.nodes[occurrence.nodeID]
        let address = node?.address?.hex ?? node?.id
        let subtitle = lastValues[occurrence.nodeID] ?? address ?? "Source control"
        drawLabel(subtitle, at: CGPoint(x: rect.minX + inset, y: rect.minY + 26),
                  width: rect.width - 2 * inset, size: 11, weight: .regular, color: .secondaryLabelColor, mono: true)
        if let address, subtitle != address, rect.height >= 58 {
            drawLabel(address, at: CGPoint(x: rect.minX + inset, y: rect.minY + 43),
                      width: rect.width - 2 * inset, size: 10, weight: .regular, color: .secondaryLabelColor, mono: true)
        }
    }

    private func drawEdge(_ edge: GraphEdge, in graph: GraphLayout) {
        let source = edge.sourceOccurrenceID.flatMap { graph.occurrence(id: $0) }
        let destination = edge.destinationOccurrenceID.flatMap { graph.occurrence(id: $0) }
        let link = edge.linkID.flatMap { links[$0] }
        let sourceID = link?.sourceID ?? source?.nodeID
        let destinationID = link?.destinationID ?? destination?.nodeID
        let highlight = sourceID.map(model.graph.highlighted.contains) == true &&
            destinationID.map(model.graph.highlighted.contains) == true
        let recent = [sourceID, destinationID].compactMap { $0 }.compactMap { model.changedNodes[$0] }.max()
        let hypothesis = link?.evidence.kinds.contains(.hypothesis) == true
        let pulse = reduceMotion || hypothesis ? 0 : recent.map { max(0, 1 - Date().timeIntervalSince($0) / 0.65) } ?? 0
        let accent = source.map { model.subsystemColor($0.subsystemID) } ?? NSColor.secondaryLabelColor
        let baseAlpha = edge.isContinuation ? 0.26 : edge.branchLabel != nil ? 0.78 : 0.53
        let color = accent.withAlphaComponent(increaseContrast || highlight ? 1 : min(1, baseAlpha + pulse * 0.47))
        let path = NSBezierPath()
        path.move(to: edge.source)
        path.curve(to: edge.destination, controlPoint1: edge.controlPoint1, controlPoint2: edge.controlPoint2)
        if hypothesis {
            path.setLineDash([2, 4], count: 2, phase: 0)
        } else if scale >= 0.38,
           edge.isContinuation || link?.evidence.kinds.contains(.open) == true ||
           link?.evidence.kinds.contains(.inferred) == true {
            path.setLineDash([5, 4], count: 2, phase: 0)
        }
        path.lineWidth = max(highlight ? 2.2 : 1.05, 0.52 / scale) + pulse * 1.6
        color.setStroke()
        path.stroke()
        guard scale >= 0.38 else { return }

        let end = edge.destination
        let dx = end.x - edge.controlPoint2.x
        let dy = end.y - edge.controlPoint2.y
        let length = hypot(dx, dy)
        guard length > 0 else { return }
        let direction = CGPoint(x: dx / length, y: dy / length)
        let base = CGPoint(x: end.x - direction.x * 8, y: end.y - direction.y * 8)
        let arrow = NSBezierPath()
        arrow.move(to: end)
        arrow.line(to: CGPoint(x: base.x - direction.y * 3.5, y: base.y + direction.x * 3.5))
        arrow.line(to: CGPoint(x: base.x + direction.y * 3.5, y: base.y - direction.x * 3.5))
        arrow.close()
        color.setFill()
        arrow.fill()
    }

    private func branchFrame(_ edge: GraphEdge, graph: GraphLayout, occupied: [CGRect]) -> CGRect? {
        guard let label = edge.branchLabel else { return nil }
        let font = NSFont.systemFont(ofSize: 11, weight: .semibold)
        let width = (label as NSString).size(withAttributes: [.font: font]).width.rounded(.up) + 16
        for t: CGFloat in [0.42, 0.27, 0.56, 0.70] {
            let point = edge.point(at: t)
            let right = point.x >= edge.point(at: t - 0.1).x
            for side in [right, !right] {
                let x = side ? point.x + 8 : point.x - width - 8
                let frame = CGRect(x: x, y: point.y - 9, width: width, height: 18)
                let margin = frame.insetBy(dx: -4, dy: -3)
                if graph.occurrences(in: margin).isEmpty && !occupied.contains(where: { $0.intersects(margin) }) {
                    return frame
                }
            }
        }
        return nil
    }

    private func drawBranch(_ edge: GraphEdge, in rect: CGRect) {
        guard let label = edge.branchLabel else { return }
        let capsule = NSBezierPath(roundedRect: rect, xRadius: 9, yRadius: 9)
        NSColor.controlBackgroundColor.setFill()
        capsule.fill()
        NSColor.separatorColor.withAlphaComponent(0.65).setStroke()
        capsule.lineWidth = 0.75
        capsule.stroke()
        drawLabel(label, at: CGPoint(x: rect.minX + 8, y: rect.minY + 1), width: rect.width - 16, size: 11,
                  weight: .semibold, color: .labelColor)
    }

    private func drawLabel(_ text: String, at point: CGPoint, width: CGFloat, size: CGFloat, weight: NSFont.Weight,
                           color: NSColor, mono: Bool = false, alignment: NSTextAlignment = .left) {
        guard width > 0 else { return }
        let style = NSMutableParagraphStyle()
        style.lineBreakMode = .byTruncatingTail
        style.alignment = alignment
        let font = mono ? NSFont.monospacedSystemFont(ofSize: size, weight: weight) : NSFont.systemFont(ofSize: size, weight: weight)
        (text as NSString).draw(in: CGRect(origin: point, size: CGSize(width: width, height: size * 1.48)),
                               withAttributes: [.font: font, .foregroundColor: color, .paragraphStyle: style])
    }
}
