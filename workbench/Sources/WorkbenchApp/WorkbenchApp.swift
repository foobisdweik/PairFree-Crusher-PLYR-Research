import AppKit
import ResearchGraph
import SwiftUI

@main struct WorkbenchApp: App {
    @StateObject private var model = WorkbenchModel()
    @AppStorage("inspectorVisible") private var inspectorVisible = true
    @State private var searchRequest = UUID()

    var body: some Scene {
        Window("PLYR Workbench", id: "workbench") {
            WorkbenchWindow(model: model, inspectorVisible: $inspectorVisible, searchRequest: searchRequest)
                .frame(minWidth: 960, minHeight: 610)
                .task { await model.observeWindow() }
        }
        .defaultSize(width: 1360, height: 840)
        .commands {
            CommandGroup(replacing: .undoRedo) {
                Button("Undo", action: model.undo).keyboardShortcut("z")
                    .disabled(!model.canUndo)
                Button("Redo", action: model.redo).keyboardShortcut("z", modifiers: [.command, .shift])
                    .disabled(!model.canRedo)
            }
            CommandGroup(after: .toolbar) {
                Button("Find in Firmware Map") { searchRequest = UUID() }
                    .keyboardShortcut("f")
                Toggle("Show Inspector", isOn: $inspectorVisible)
                    .keyboardShortcut("i", modifiers: [.command, .option])
                Divider()
                Button("Focus Crusher Bass", action: model.focusCrusher).keyboardShortcut("1")
                    .disabled(model.crusherNode == nil)
                Button("Focus AUX Route", action: model.focusAux).keyboardShortcut("2")
                    .disabled(model.auxNode == nil)
                Button("Fit Entire System") { model.navigate(.fit) }.keyboardShortcut("0")
                Button("Zoom In") { model.navigate(.zoom(1.25)) }.keyboardShortcut("+")
                Button("Zoom Out") { model.navigate(.zoom(0.8)) }.keyboardShortcut("-")
                Menu("Focus Subsystem") {
                    ForEach(model.map?.subsystems ?? [], id: \.id) { subsystem in
                        Button(subsystem.title) { model.focusSubsystem(subsystem.id) }
                    }
                }
                Menu("Focus Decision") {
                    ForEach(model.map?.subsystems.flatMap(\.nodeIDs) ?? [], id: \.self) { id in
                        if let decision = FlowDecision.forNode(id) {
                            Button(decision.question) { model.focusNode(id) }
                        }
                    }
                }
                .disabled(model.map == nil)
                Divider()
                Button("Color All Subsystems") { model.setSubsystemColors(true) }
                    .disabled(model.map == nil || model.allSubsystemsColored)
                Button("Clear Subsystem Colors") { model.setSubsystemColors(false) }
                    .disabled(model.graph.colored.isEmpty)
                Divider()
                Toggle("Show Raw Values", isOn: $model.rawPinned)
                Button("Clear Path Highlight", action: model.clearHighlight)
                    .disabled(model.graph.highlighted.isEmpty)
            }
        }
    }
}
