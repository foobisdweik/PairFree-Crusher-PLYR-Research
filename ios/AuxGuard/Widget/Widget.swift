import SwiftUI
import WidgetKit
import ActivityKit

@main struct StatusWidget: Widget {
    var body: some WidgetConfiguration {
        ActivityConfiguration(for: GuardStatus.self) { context in
            HStack(spacing: 14) {
                Image(systemName: "headphones").font(.title).foregroundStyle(.mint)
                VStack(alignment: .leading) {
                    Text(context.isStale ? "AUX Guard • Awaiting update" : context.state.title).bold()
                    Text(context.state.detail).font(.caption)
                }
                Spacer()
            }.padding().activityBackgroundTint(.black).foregroundStyle(.white)
        } dynamicIsland: { context in
            DynamicIsland {
                DynamicIslandExpandedRegion(.leading) { Image(systemName: "headphones").foregroundStyle(.mint) }
                DynamicIslandExpandedRegion(.center) { Text(context.isStale ? "Awaiting update" : context.state.title) }
                DynamicIslandExpandedRegion(.bottom) { Text(context.state.detail).font(.caption) }
            } compactLeading: {
                Image(systemName: "headphones").foregroundStyle(.mint)
            } compactTrailing: {
                Text(context.isStale ? "…" : context.state.healthy ? "AUX" : "•").font(.caption)
            } minimal: { Image(systemName: "headphones") }
        }
    }
}
