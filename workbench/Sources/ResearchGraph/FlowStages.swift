import Foundation

/// Layers documented relationships from roots toward outcomes. DFS back edges stay
/// in the drawing as feedback, but do not constrain the forward stages.
struct FlowStages {
    let rows: [[Int]]
    let unconnected: [Int]

    init(count: Int, links: [(Int, Int)]) {
        var outgoing = Array(repeating: [Int](), count: count)
        var neighbors = Array(repeating: [Int](), count: count)
        var indegree = Array(repeating: 0, count: count)
        for (source, destination) in links where source != destination {
            outgoing[source].append(destination)
            neighbors[source].append(destination)
            neighbors[destination].append(source)
            indegree[destination] += 1
        }
        // Visit roots first so feedback is cut where control returns to the flow.
        let roots = (0..<count).filter { indegree[$0] == 0 } + Array(0..<count)
        var state = Array(repeating: UInt8(0), count: count)
        var feedback = Set<BackEdge>()
        var finished: [Int] = []
        for root in roots where state[root] == 0 && !neighbors[root].isEmpty {
            state[root] = 1
            var stack = [Visit(node: root, offset: 0)]
            while let top = stack.last {
                if top.offset == outgoing[top.node].count {
                    state[top.node] = 2
                    finished.append(top.node)
                    stack.removeLast()
                    continue
                }
                stack[stack.count - 1].offset += 1
                let next = outgoing[top.node][top.offset]
                if state[next] == 1 {
                    feedback.insert(BackEdge(source: top.node, destination: next))
                } else if state[next] == 0 {
                    state[next] = 1
                    stack.append(Visit(node: next, offset: 0))
                }
            }
        }
        var depth = Array(repeating: 0, count: count)
        for source in finished.reversed() {
            for destination in outgoing[source]
                where !feedback.contains(BackEdge(source: source, destination: destination)) {
                depth[destination] = max(depth[destination], depth[source] + 1)
            }
        }

        let grouped = Dictionary(grouping: (0..<count).filter { !neighbors[$0].isEmpty }, by: { depth[$0] })
        var rows = grouped.keys.sorted().map { grouped[$0, default: []] }
        // Align branches with their neighbors in adjoining stages to reduce crossings.
        var lanes = Array(repeating: 0.0, count: count)
        for row in rows { Self.updateLanes(row, into: &lanes) }
        for forward in [true, false, true] {
            let indices = forward ? Array(rows.indices) : Array(rows.indices.reversed())
            for index in indices {
                let row = rows[index]
                guard row.count > 1 else { continue }
                let order = row.enumerated().map { offset, node in
                    let aligned = neighbors[node].filter { forward ? depth[$0] < index : depth[$0] > index }
                    let center = aligned.isEmpty ? lanes[node] :
                        aligned.reduce(0.0) { $0 + lanes[$1] } / Double(aligned.count)
                    return (node: node, center: center, offset: offset)
                }
                rows[index] = order.sorted {
                    $0.center == $1.center ? $0.offset < $1.offset : $0.center < $1.center
                }.map(\.node)
                Self.updateLanes(rows[index], into: &lanes)
            }
        }
        self.rows = rows
        unconnected = (0..<count).filter { neighbors[$0].isEmpty }
    }

    private static func updateLanes(_ row: [Int], into lanes: inout [Double]) {
        for (offset, node) in row.enumerated() {
            lanes[node] = (Double(offset) + 0.5) / Double(row.count)
        }
    }

    private struct Visit {
        let node: Int
        var offset: Int
    }

    private struct BackEdge: Hashable {
        let source: Int
        let destination: Int
    }
}
