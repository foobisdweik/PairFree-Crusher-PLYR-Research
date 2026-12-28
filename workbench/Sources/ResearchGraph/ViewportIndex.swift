import CoreGraphics

/// Immutable bounding volume hierarchy. Queries return draw indices in their original order.
struct ViewportIndex: Sendable {
    private struct Entry: Sendable {
        let index: Int
        let bounds: CGRect
    }

    private indirect enum Branch: Sendable {
        case leaf(CGRect, [Entry])
        case split(CGRect, Branch, Branch)

        init(_ entries: [Entry]) {
            let bounds = entries.reduce(CGRect.null) { $0.union($1.bounds) }
            if entries.count <= 16 {
                self = .leaf(bounds, entries)
                return
            }
            let horizontal = bounds.width >= bounds.height
            let ordered = entries.sorted {
                horizontal ? $0.bounds.midX < $1.bounds.midX : $0.bounds.midY < $1.bounds.midY
            }
            let middle = ordered.count / 2
            self = .split(bounds, Branch(Array(ordered[..<middle])), Branch(Array(ordered[middle...])))
        }

        func collect(in viewport: CGRect, into results: inout [Int]) {
            switch self {
            case .leaf(let bounds, let entries) where bounds.intersects(viewport):
                for entry in entries where entry.bounds.intersects(viewport) {
                    results.append(entry.index)
                }
            case .split(let bounds, let first, let second) where bounds.intersects(viewport):
                first.collect(in: viewport, into: &results)
                second.collect(in: viewport, into: &results)
            default:
                break
            }
        }
    }

    private let root: Branch
    private let bounds: CGRect
    private let count: Int

    init(_ boxes: [CGRect]) {
        root = Branch(boxes.enumerated().map { Entry(index: $0.offset, bounds: $0.element) })
        bounds = boxes.reduce(CGRect.null) { $0.union($1) }
        count = boxes.count
    }

    func indices(in viewport: CGRect) -> [Int] {
        if viewport.contains(bounds) { return Array(0..<count) }
        var results: [Int] = []
        root.collect(in: viewport, into: &results)
        return results.sorted()
    }
}
