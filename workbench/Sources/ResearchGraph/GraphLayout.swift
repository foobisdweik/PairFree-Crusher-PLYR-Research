import CoreGraphics
import Foundation

public struct GraphControl: Identifiable, Sendable {
    public let id: String
    public let title: String
    public let anchorID: String
    public let dependencyIDs: [String]

    public init(id: String, title: String, anchorID: String, dependencyIDs: [String]) {
        self.id = id
        self.title = title
        self.anchorID = anchorID
        self.dependencyIDs = dependencyIDs
    }
}

public struct GraphRegion: Identifiable, Sendable {
    public let id: String
    public let title: String
    public let frame: CGRect
    public let header: CGRect
    public let isCollapsed: Bool
    public let nodeCount: Int
}

public enum FlowNodeRole: Hashable, Sendable {
    case entry, operation, decision, state, reference, control
}

public struct GraphOccurrence: Identifiable, Sendable {
    public let id: String
    public let nodeID: String
    public let title: String
    public let subsystemID: String
    public let frame: CGRect
    public let isShared: Bool
    public let isReference: Bool
    public let isControl: Bool
    public let anchorID: String?
    public let role: FlowNodeRole
    public let decision: FlowDecision?
}

public struct GraphLocation: Identifiable, Sendable {
    public let occurrenceID: String
    public let subsystemID: String
    public let isReference: Bool

    public var id: String { occurrenceID }
}

public struct GraphEdge: Identifiable, Sendable {
    public let id: String
    public let linkID: Int?
    public let sourceOccurrenceID: String?
    public let destinationOccurrenceID: String?
    public let source: CGPoint
    public let destination: CGPoint
    public let controlPoint1: CGPoint
    public let controlPoint2: CGPoint
    public let isCrossSubsystem: Bool
    public let isContinuation: Bool
    public let branchLabel: String?

    public func point(at t: CGFloat) -> CGPoint {
        let u = 1 - t
        let a = u * u * u, b = 3 * u * u * t, c = 3 * u * t * t, d = t * t * t
        return CGPoint(x: a * source.x + b * controlPoint1.x + c * controlPoint2.x + d * destination.x,
                       y: a * source.y + b * controlPoint1.y + c * controlPoint2.y + d * destination.y)
    }

    /// The cubic lies within the convex hull of its start, end, and two handles.
    public var drawingBounds: CGRect {
        let points = [source, destination, controlPoint1, controlPoint2]
        return points.reduce(CGRect.null) { rect, point in
            rect.union(CGRect(x: point.x, y: point.y, width: 1, height: 1))
        }
    }
}

public struct GraphLayout: Sendable {
    public let regions: [GraphRegion]
    public let occurrences: [GraphOccurrence]
    public let edges: [GraphEdge]
    public let bounds: CGRect

    private let nodesInViewport: ViewportIndex
    private let edgesInViewport: ViewportIndex
    private let occurrenceByID: [String: GraphOccurrence]
    private let regionIndex: [String: GraphRegion]
    private let occurrenceIndex: [String: [GraphOccurrence]]
    private let locationIndex: [String: [GraphLocation]]

    public init(map: FirmwareMap, collapsed: Set<String> = [], controls: [GraphControl] = []) {
        let builder = LayoutBuilder(map: map, collapsed: collapsed, controls: controls)
        let placement = builder.placeRegions()
        regions = placement.regions
        occurrences = placement.occurrences
        locationIndex = placement.locations
        regionIndex = Dictionary(uniqueKeysWithValues: regions.map { ($0.id, $0) })
        occurrenceIndex = Dictionary(grouping: occurrences, by: \.nodeID)
        edges = builder.connect(in: regionIndex, occurrences: occurrenceIndex)
        nodesInViewport = ViewportIndex(occurrences.map(\.frame))
        edgesInViewport = ViewportIndex(edges.map(\.drawingBounds))
        occurrenceByID = Dictionary(uniqueKeysWithValues: occurrences.map { ($0.id, $0) })
        let regionBounds = regions.map(\.frame).reduce(CGRect.null) { $0.union($1) }
        bounds = edges.reduce(regionBounds) { $0.union($1.drawingBounds) }
    }

    public func occurrences(in viewport: CGRect) -> [GraphOccurrence] {
        nodesInViewport.indices(in: viewport).map { occurrences[$0] }
    }

    public func edges(in viewport: CGRect) -> [GraphEdge] {
        edgesInViewport.indices(in: viewport).map { edges[$0] }
    }

    public func occurrence(id: String) -> GraphOccurrence? { occurrenceByID[id] }

    public func occurrences(of nodeID: String) -> [GraphOccurrence] {
        occurrenceIndex[nodeID, default: []].sorted {
            if $0.isReference != $1.isReference { return !$0.isReference }
            return $0.id < $1.id
        }
    }

    public func region(id: String) -> GraphRegion? { regionIndex[id] }

    public func locations(of nodeID: String) -> [GraphLocation] { locationIndex[nodeID, default: []] }
}

private struct LayoutBuilder {
    private struct Tile {
        let nodeID: String
        let title: String
        let control: GraphControl?
        let role: FlowNodeRole
        let decision: FlowDecision?

        var height: CGFloat { role == .decision ? 114 : 65 }
        var width: CGFloat { role == .decision ? 280 : 226 }
    }

    private struct RegionPlan {
        let subsystem: MapSubsystem
        let tiles: [Tile]
        let frames: [CGRect]
        let size: CGSize
        let collapsed: Bool
    }

    private static let xGap: CGFloat = 40
    private static let stageGap: CGFloat = 54
    private static let padding: CGFloat = 24
    private static let headerHeight: CGFloat = 52
    private static let groupGap: CGFloat = 88

    let map: FirmwareMap
    let collapsed: Set<String>
    let controls: [GraphControl]
    private let outgoing: [String: [MapLink]]
    private let references: [String: [String]]
    private let shared: Set<String>
    private let groupedControls: [String: [GraphControl]]

    init(map: FirmwareMap, collapsed: Set<String>, controls: [GraphControl]) {
        self.map = map
        self.collapsed = collapsed
        var controlIDs = Set<String>()
        self.controls = controls.filter {
            map.nodes[$0.id] == nil && map.nodes[$0.anchorID] != nil && controlIDs.insert($0.id).inserted
        }
        outgoing = Dictionary(grouping: map.links, by: \.sourceID)

        var seen: [String: Set<String>] = [:]
        var references: [String: [String]] = [:]
        var shared = Set<String>()
        for link in map.links {
            guard let source = map.nodes[link.sourceID], let destination = map.nodes[link.destinationID],
                  source.subsystemID != destination.subsystemID else { continue }
            if seen[source.subsystemID, default: []].insert(destination.id).inserted {
                references[source.subsystemID, default: []].append(destination.id)
                shared.insert(destination.id)
            }
        }
        self.references = references
        self.shared = shared
        groupedControls = Dictionary(grouping: self.controls) { map.nodes[$0.anchorID]?.subsystemID ?? "" }
    }

    func placeRegions() -> (regions: [GraphRegion], occurrences: [GraphOccurrence], locations: [String: [GraphLocation]]) {
        let plans = map.subsystems.map(planRegion)
        guard !plans.isEmpty else { return ([], [], [:]) }
        let typicalWidth = plans.map(\.size.width).sorted()[plans.count / 2]
        let rowWidth = typicalWidth * (plans.count > 3 ? 2.8 : 2.05) + Self.groupGap
        var origin = CGPoint.zero
        var rowHeight: CGFloat = 0
        var regions: [GraphRegion] = []
        var occurrences: [GraphOccurrence] = []
        var locations: [String: [GraphLocation]] = [:]

        for plan in plans {
            if origin.x > 0, origin.x + plan.size.width > rowWidth {
                origin = CGPoint(x: 0, y: origin.y + rowHeight + Self.groupGap)
                rowHeight = 0
            }
            let frame = CGRect(origin: origin, size: plan.size)
            let header = CGRect(x: origin.x, y: origin.y, width: frame.width, height: Self.headerHeight)
            let subsystem = plan.subsystem
            regions.append(GraphRegion(id: subsystem.id, title: subsystem.title, frame: frame, header: header,
                                       isCollapsed: plan.collapsed, nodeCount: subsystem.nodeIDs.count))
            rowHeight = max(rowHeight, frame.height)
            for (index, tile) in plan.tiles.enumerated() {
                let id: String
                if tile.control != nil {
                    id = "control|\(tile.nodeID)"
                } else if tile.role == .reference {
                    id = "reference|\(subsystem.id.utf8.count)|\(subsystem.id)|\(tile.nodeID)"
                } else {
                    id = "node|\(tile.nodeID)"
                }
                let location = GraphLocation(occurrenceID: id, subsystemID: subsystem.id, isReference: tile.role == .reference)
                locations[tile.nodeID, default: []].append(location)
                guard !plan.collapsed else { continue }
                let tileFrame = plan.frames[index].offsetBy(dx: origin.x, dy: origin.y)
                occurrences.append(GraphOccurrence(id: id, nodeID: tile.nodeID, title: tile.title,
                                                   subsystemID: subsystem.id, frame: tileFrame,
                                                   isShared: shared.contains(tile.nodeID), isReference: tile.role == .reference,
                                                   isControl: tile.control != nil, anchorID: tile.control?.anchorID,
                                                   role: tile.role, decision: tile.decision))
            }
            origin.x += plan.size.width + Self.groupGap
        }
        let orderedLocations = locations.mapValues { entries in
            entries.sorted {
                if $0.isReference != $1.isReference { return !$0.isReference }
                return $0.occurrenceID < $1.occurrenceID
            }
        }
        return (regions, occurrences, orderedLocations)
    }

    private func planRegion(_ subsystem: MapSubsystem) -> RegionPlan {
        let sources = groupedControls[subsystem.id, default: []].map {
            Tile(nodeID: $0.id, title: $0.title, control: $0, role: .control, decision: nil)
        }
        let local = subsystem.nodeIDs.compactMap { id -> Tile? in
            guard let node = map.nodes[id] else { return nil }
            let decision = FlowDecision.forNode(id)
            let role: FlowNodeRole
            if decision != nil { role = .decision }
            else if ["pin", "usb", "key", "hid", "race"].contains(node.kind) { role = .entry }
            else if ["ram", "nv", "tbl", "flash", "reg"].contains(node.kind) { role = .state }
            else { role = .operation }
            return Tile(nodeID: id, title: node.title, control: nil, role: role, decision: decision)
        }
        let related = references[subsystem.id, default: []].compactMap { id in
            map.nodes[id].map { Tile(nodeID: id, title: $0.title, control: nil, role: .reference, decision: nil) }
        }
        let tiles = sources + local + related
        let collapsed = collapsed.contains(subsystem.id)
        if collapsed {
            return RegionPlan(subsystem: subsystem, tiles: tiles, frames: [],
                              size: CGSize(width: 348, height: Self.headerHeight), collapsed: true)
        }
        let indices = Dictionary(uniqueKeysWithValues: tiles.enumerated().map { ($0.element.nodeID, $0.offset) })
        let links = tiles.enumerated().flatMap { index, tile -> [(Int, Int)] in
            let targets: [String]
            if let control = tile.control { targets = Array(Set(control.dependencyIDs)).sorted() }
            else if tile.role != .reference { targets = outgoing[tile.nodeID, default: []].map(\.destinationID) }
            else { targets = [] }
            return targets.compactMap { id in indices[id].map { (index, $0) } }
        }
        let stages = FlowStages(count: tiles.count, links: links)
        var rows = stages.rows
        let disconnectedColumns = max(1, min(4, stages.rows.map(\.count).max() ?? 3))
        for start in stride(from: 0, to: stages.unconnected.count, by: disconnectedColumns) {
            rows.append(Array(stages.unconnected[start..<min(start + disconnectedColumns, stages.unconnected.count)]))
        }
        let rowWidths = rows.map { row in
            row.reduce(0) { $0 + tiles[$1].width } + CGFloat(max(0, row.count - 1)) * Self.xGap
        }
        let width = max(348, (rowWidths.max() ?? 0) + 2 * Self.padding)
        var frames = Array(repeating: CGRect.zero, count: tiles.count)
        var y = Self.headerHeight + Self.padding
        for (stage, row) in rows.enumerated() {
            let height = row.map { tiles[$0].height }.max() ?? 0
            var x = (width - rowWidths[stage]) / 2
            for index in row {
                let tile = tiles[index]
                frames[index] = CGRect(x: x, y: y + (height - tile.height) / 2,
                                       width: tile.width, height: tile.height)
                x += tile.width + Self.xGap
            }
            y += height + (stage + 1 < rows.count ? Self.stageGap : 0)
        }
        return RegionPlan(subsystem: subsystem, tiles: tiles, frames: frames,
                          size: CGSize(width: width, height: y + Self.padding), collapsed: false)
    }

    func connect(in regions: [String: GraphRegion], occurrences: [String: [GraphOccurrence]]) -> [GraphEdge] {
        var edges: [GraphEdge] = []
        for link in map.links {
            guard let sourceGroup = map.nodes[link.sourceID]?.subsystemID,
                  let destinationGroup = map.nodes[link.destinationID]?.subsystemID,
                  let sourceRegion = regions[sourceGroup], let destinationRegion = regions[destinationGroup] else { continue }
            let source = occurrences[link.sourceID]?.first { !$0.isReference && !$0.isControl }
            let destination = occurrences[link.destinationID]?.first { !$0.isReference && !$0.isControl }
            let cross = sourceGroup != destinationGroup
            let reference = occurrences[link.destinationID]?.first { $0.isReference && $0.subsystemID == sourceGroup }
            if let source, let reference, cross {
                edges.append(edge("link|\(link.id)", link.id, source, reference,
                                  source.frame, reference.frame, cross: false))
                edges.append(edge("continuation|\(link.id)", link.id, reference, destination,
                                  reference.frame, destination?.frame ?? port(in: destinationRegion, line: link.id),
                                  cross: true, continuation: true))
            } else if cross || (source != nil && destination != nil) {
                edges.append(edge("link|\(link.id)", link.id, source, destination,
                                  source?.frame ?? port(in: sourceRegion, line: link.id),
                                  destination?.frame ?? port(in: destinationRegion, line: link.id), cross: cross))
            }
        }

        for control in controls {
            guard let source = occurrences[control.id]?.first(where: \.isControl) else { continue }
            for dependencyID in Set(control.dependencyIDs).sorted() {
                guard let group = map.nodes[dependencyID]?.subsystemID, let region = regions[group] else { continue }
                let destination = occurrences[dependencyID]?.first { !$0.isReference && !$0.isControl }
                edges.append(edge("binding|\(control.id.utf8.count)|\(control.id)|\(dependencyID)", nil,
                                  source, destination, source.frame, destination?.frame ?? region.header,
                                  cross: source.subsystemID != group))
            }
        }
        return edges
    }

    private func port(in region: GraphRegion, line: Int) -> CGRect {
        // Spread collapsed endpoints along the header's lower edge, clear of the action buttons.
        let fraction = CGFloat((line % 13) + 1) / 14
        let x = region.header.minX + region.header.width * fraction
        return CGRect(x: x, y: region.header.maxY - 2, width: 4, height: 4)
    }

    private func edge(_ id: String, _ linkID: Int?, _ source: GraphOccurrence?, _ destination: GraphOccurrence?,
                      _ sourceFrame: CGRect, _ destinationFrame: CGRect, cross: Bool,
                      continuation: Bool = false) -> GraphEdge {
        let a = CGPoint(x: sourceFrame.midX, y: sourceFrame.midY)
        let b = CGPoint(x: destinationFrame.midX, y: destinationFrame.midY)
        let start: CGPoint
        let end: CGPoint
        let first: CGPoint
        let second: CGPoint
        if cross {
            let right = b.x >= a.x
            start = CGPoint(x: right ? sourceFrame.maxX : sourceFrame.minX, y: a.y)
            end = CGPoint(x: right ? destinationFrame.minX : destinationFrame.maxX, y: b.y)
            let dx = (right ? 1.0 : -1.0) * max(34, min(220, abs(b.x - a.x) * 0.28))
            first = CGPoint(x: start.x + dx, y: start.y)
            second = CGPoint(x: end.x - dx, y: end.y)
        } else if destinationFrame.minY > sourceFrame.maxY {
            let fan = source?.decision == nil ? max(-52, min(52, (b.x - a.x) * 0.16)) : 0
            start = CGPoint(x: a.x + fan, y: sourceFrame.maxY)
            end = CGPoint(x: b.x, y: destinationFrame.minY)
            let bend = (end.y - start.y) * 0.55
            first = CGPoint(x: start.x, y: start.y + bend)
            second = CGPoint(x: end.x, y: end.y - bend)
        } else {
            let toRight = b.x >= a.x || b == a
            start = CGPoint(x: toRight ? sourceFrame.maxX : sourceFrame.minX, y: a.y)
            end = CGPoint(x: toRight ? destinationFrame.maxX : destinationFrame.minX,
                          y: b.y - (a == b ? destinationFrame.height * 0.32 : 0))
            let outside = toRight ? max(start.x, end.x) + 38 : min(start.x, end.x) - 38
            first = CGPoint(x: outside, y: a.y + (a == b ? 26 : 0))
            second = CGPoint(x: outside, y: end.y - (a == b ? 16 : 0))
        }
        let label = destination.flatMap { source?.decision?.branches[$0.nodeID] }
        return GraphEdge(id: id, linkID: linkID, sourceOccurrenceID: source?.id, destinationOccurrenceID: destination?.id,
                         source: start, destination: end, controlPoint1: first, controlPoint2: second,
                         isCrossSubsystem: cross, isContinuation: continuation, branchLabel: label)
    }
}
