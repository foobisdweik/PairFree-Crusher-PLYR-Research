import ActivityKit
import Foundation

struct GuardStatus: ActivityAttributes {
    struct ContentState: Codable, Hashable {
        var title: String
        var detail: String
        var healthy: Bool
    }
}
