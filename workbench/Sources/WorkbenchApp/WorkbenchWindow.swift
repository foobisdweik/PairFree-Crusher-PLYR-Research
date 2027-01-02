import DeviceProtocol
import DeviceService
import ResearchGraph
import SwiftUI

struct WorkbenchWindow: View {
    @ObservedObject var model: WorkbenchModel
    @Binding var inspectorVisible: Bool
    var searchRequest: UUID
    @State private var query = ""
    @FocusState private var searchFocused: Bool
    @State private var showRouting = false
    @State private var guardSetup = false
    @State private var guardRatio = 10
    @State private var showResearch = false

    var body: some View {
        HSplitView {
            sidebar.frame(minWidth: 214, idealWidth: 244, maxWidth: 320)
            Group {
                if model.layout != nil { GraphCanvas(model: model) }
                else {
                    ContentUnavailableView("Firmware map unavailable", systemImage: "point.3.connected.trianglepath.dotted",
                                           description: Text(model.launchError ?? "The repository snapshot could not be loaded."))
                }
            }
            .frame(minWidth: 370, maxWidth: .infinity, maxHeight: .infinity)
            if inspectorVisible {
                NodeInspector(model: model).frame(minWidth: 285, idealWidth: 306, maxWidth: 380)
            }
        }
        .toolbar {
            ToolbarItemGroup(placement: .automatic) {
                Button(action: model.focusCrusher) {
                    Label("Focus Crusher Bass", systemImage: "speaker.wave.3")
                }
                .disabled(model.crusherNode == nil)
                .help("Focus Crusher Bass")
                Button {
                    inspectorVisible = true
                    model.focusIntensity()
                } label: {
                    Label("Crusher Intensity", systemImage: model.graph.intensity == nil ? "dial.medium" : "dial.high.fill")
                }
                .help("Edit Crusher intensity")
                Button(action: model.focusAux) {
                    Label("Focus AUX Route", systemImage: "cable.connector")
                }
                .disabled(model.auxNode == nil)
                .help("Focus AUX Route")
                Button { model.navigate(.fit) } label: {
                    Label("Fit Entire System", systemImage: "arrow.up.left.and.arrow.down.right")
                }.help("Fit Entire System")
                Button { model.setSubsystemColors(!model.allSubsystemsColored) } label: {
                    Label(model.allSubsystemsColored ? "Clear Subsystem Colors" : "Color All Subsystems",
                          systemImage: model.allSubsystemsColored ? "paintpalette.fill" : "paintpalette")
                }
                .help("Toggle colors for all subsystems")
                .disabled(model.map == nil)
                Button { showResearch = true } label: {
                    Label("Recording and Snapshots", systemImage: "waveform.path")
                }.help("Recording and Snapshots")
                Toggle(isOn: $inspectorVisible) {
                    Label("Inspector", systemImage: "sidebar.right")
                }
                .toggleStyle(.button)
                .help(inspectorVisible ? "Hide Inspector" : "Show Inspector")
                Button { showRouting = true } label: {
                    Label("Audio Interface", systemImage: "headphones")
                }.help("Choose an audio interface")
                Menu {
                    if !model.isRegistered, model.team != nil {
                        Button("Register Helper", action: model.register)
                    }
                    if model.isRegistered {
                        Button(model.service?.connected == true ? "Disconnect Headset" : "Connect Headset") {
                            model.connect(model.service?.connected != true)
                        }
                        // The helper owns this setting, so the menu bar item always shows the same state.
                        Toggle("BLE Only", isOn: Binding(get: { model.service?.bleOnly == true }, set: model.setBLEOnly))
                            .disabled(model.service == nil)
                            .help(ServiceState.bleOnlyHelp)
                        Toggle("AUX Gain +5 dB", isOn: Binding(get: { model.service?.lineInGain == .boosted }, set: model.setLineInBoost))
                            .disabled(model.service?.lineInGain == nil || model.changingGain)
                            .help(ServiceState.lineInGainHelp)
                        Divider()
                        Button("Audio Interface…") { showRouting = true }
                        Button(model.service?.guardEnabled == true ? "Disable AUX Mix Guard" : "Enable AUX Mix Guard…") {
                            if model.service?.guardEnabled == true { model.setGuard(false) }
                            else { guardSetup = true }
                        }.disabled(model.service?.connected != true || model.service?.audioInterface != nil)
                    }
                    if model.canStopHelper {
                        Button("Stop and Unregister Helper", role: .destructive) { Task { await model.unregister() } }
                    }
                } label: {
                    Label(model.service?.connected == true ? "Headset Connected" : "Device",
                          systemImage: model.service?.connected == true ? "checkmark.circle" : "bolt.horizontal.circle")
                }
                .help(model.status)
            }
        }
        .onChange(of: searchRequest) { _, _ in searchFocused = true }
        .alert("PLYR Workbench", isPresented: Binding(
            get: { model.message != nil },
            set: { if !$0 { model.message = nil } }
        )) { Button("OK") { model.message = nil } } message: { Text(model.message ?? "") }
        .sheet(isPresented: $showResearch) { ResearchPanel(model: model) }
        .sheet(isPresented: $showRouting) { AudioInterfaceSheet(model: model) }
        .sheet(isPresented: $guardSetup) { guardDialog }
    }

    private var sidebar: some View {
        VStack(alignment: .leading, spacing: 0) {
            HStack(spacing: 7) {
                Image(systemName: "magnifyingglass")
                    .foregroundStyle(.secondary)
                    .accessibilityHidden(true)
                TextField("Search firmware map", text: $query)
                    .textFieldStyle(.plain)
                    .focused($searchFocused)
                    .onSubmit {
                        if let node = model.map?.search(query).first { model.focusNode(node.id) }
                    }
                    .onExitCommand {
                        if query.isEmpty { searchFocused = false }
                        else { query = "" }
                    }
                if !query.isEmpty {
                    Button {
                        query = ""
                        searchFocused = true
                    } label: {
                        Image(systemName: "xmark.circle.fill")
                            .foregroundStyle(.secondary)
                    }
                    .buttonStyle(.plain)
                    .accessibilityLabel("Clear search")
                }
            }
            .padding(.horizontal, 8)
            .padding(.vertical, 6)
            .background(.background, in: RoundedRectangle(cornerRadius: 7))
            .overlay {
                RoundedRectangle(cornerRadius: 7)
                    .strokeBorder(searchFocused ? Color.accentColor : Color(nsColor: .separatorColor))
                    .allowsHitTesting(false)
            }
            .padding(.horizontal, 12)
            .padding(.vertical, 10)
            Divider()
            ScrollView {
                VStack(alignment: .leading, spacing: 5) {
                    if !query.trimmingCharacters(in: .whitespacesAndNewlines).isEmpty {
                        Text("Search Results").font(.headline).padding(.vertical, 6)
                        let results = model.map?.search(query) ?? []
                        if results.isEmpty { Text("No matching elements").foregroundStyle(.secondary) }
                        ForEach(results) { node in
                            Button { model.focusNode(node.id) } label: {
                                VStack(alignment: .leading, spacing: 3) {
                                    Text(node.title).font(.callout).lineLimit(2)
                                    Text(node.id).font(.caption.monospaced()).foregroundStyle(.secondary).lineLimit(1)
                                }
                                .frame(maxWidth: .infinity, alignment: .leading)
                                .padding(6)
                                .background {
                                    if model.selectedNode?.id == node.id {
                                        RoundedRectangle(cornerRadius: 5).fill(Color.accentColor.opacity(0.14))
                                    }
                                }
                                .contentShape(Rectangle())
                            }.buttonStyle(.plain)
                        }
                    } else {
                        Text("Subsystems").font(.headline).padding(.vertical, 6)
                        ForEach(model.map?.subsystems ?? []) { system in
                            HStack(alignment: .top, spacing: 7) {
                                Button { model.toggleColor(system.id) } label: {
                                    Image(systemName: model.graph.colored.contains(system.id) ? "circle.inset.filled" : "circle")
                                        .foregroundStyle(model.graph.colored.contains(system.id) ? Color(nsColor: model.subsystemColor(system.id)) : .secondary)
                                }
                                .accessibilityLabel("Color \(system.title)")
                                .accessibilityValue(model.graph.colored.contains(system.id) ? "On" : "Off")
                                .accessibilityIdentifier("color-subsystem-\(system.id)")
                                .help("Toggle subsystem coloring")
                                Button { model.focusSubsystem(system.id) } label: {
                                    Text(system.title)
                                        .font(.callout)
                                        .frame(maxWidth: .infinity, alignment: .leading)
                                        .multilineTextAlignment(.leading)
                                }.help("Focus \(system.title)")
                                Button { model.toggleCollapsed(system.id) } label: {
                                    Image(systemName: model.graph.collapsed.contains(system.id) ? "chevron.right" : "chevron.down")
                                        .font(.caption)
                                }
                                .foregroundStyle(.secondary)
                                .accessibilityLabel(model.graph.collapsed.contains(system.id) ? "Expand \(system.title)" : "Collapse \(system.title)")
                            }
                            .buttonStyle(.plain).padding(.vertical, 5)
                        }
                    }
                }.padding(.horizontal, 12).padding(.bottom, 12)
            }
            Divider()
            VStack(alignment: .leading, spacing: 6) {
                if let map = model.map {
                    Text("\(map.nodes.count) elements · \(map.links.count) links").font(.caption)
                    Text("Snapshot loaded \(model.loadedAt.formatted(date: .omitted, time: .shortened))")
                        .font(.caption2).foregroundStyle(.secondary)
                }
                Label(model.status, systemImage: model.service?.connected == true ? "dot.radiowaves.left.and.right" : "circle.dashed")
                    .font(.caption).foregroundStyle(.secondary)
                if let service = model.service {
                    if let mode = service.audioInterface {
                        Label(mode.title, systemImage: "headphones").font(.caption.bold())
                    }
                    if service.connected { Text(service.pathSummary).font(.caption.monospacedDigit()) }
                    Text(service.guardStatus).font(.caption2).foregroundStyle(.secondary)
                    if let output = service.outputStatus, !output.isEmpty {
                        Label(output, systemImage: "speaker.slash").font(.caption2)
                    }
                    if let gain = service.lineInStatus { Text(gain).font(.caption2).foregroundStyle(.secondary) }
                }
            }.padding(12)
        }
        .background(.bar)
    }

    private var guardDialog: some View {
        VStack(alignment: .leading, spacing: 14) {
            Text("Enable AUX Guard").font(.title2.bold())
            Text("The helper can update the Master’s saved AUX path and game/chat mix while it runs, including after this window closes. The saved path can require a cable reseat after power-on.")
                .fixedSize(horizontal: false, vertical: true)
            Picker("Game/chat mix target", selection: $guardRatio) {
                ForEach(0...20, id: \.self) { Text(String($0)).tag($0) }
            }
            HStack {
                Spacer()
                Button("Cancel", role: .cancel) { guardSetup = false }
                Button("Enable Guard") {
                    guardSetup = false
                    model.setGuard(true, ratio: guardRatio)
                }.keyboardShortcut(.defaultAction)
            }
        }.padding(22).frame(width: 435)
    }
}

struct NodeInspector: View {
    @ObservedObject var model: WorkbenchModel

    var body: some View {
        ScrollView {
            VStack(alignment: .leading, spacing: 16) {
                HStack {
                    Text("Inspector").font(.headline)
                    Spacer()
                    Toggle(isOn: $model.rawPinned) { Label("Raw values", systemImage: "number") }
                        .toggleStyle(.button)
                        .labelStyle(.iconOnly)
                        .help("Show raw values")
                }
                if let control = model.selectedControl {
                    controlDetail(control)
                } else if let node = model.selectedNode {
                    nodeDetail(node)
                } else {
                    Text("System Graph").font(.title2.bold())
                    Text("Select an element to inspect its state and relationships. Use search or the subsystem list to focus the canvas.")
                        .foregroundStyle(.secondary)
                    if let error = model.launchError { Text(error).foregroundStyle(.red) }
                }
            }
            .padding(15)
            .frame(maxWidth: .infinity, alignment: .leading)
        }
        .textSelection(.enabled)
        .background(.bar)
    }

    @ViewBuilder private func controlDetail(_ control: ControlBinding) -> some View {
        Text(control.name).font(.title2.bold())
        Text(control.targets.map(\.name).joined(separator: ", ")).font(.subheadline).foregroundStyle(.secondary)
        if let sideEffect = control.sideEffect {
            Label(sideEffect, systemImage: "exclamationmark.circle").font(.callout).foregroundStyle(.orange)
        }
        if !control.disabledReason.isEmpty {
            Label(control.disabledReason, systemImage: "lock").font(.callout).foregroundStyle(.secondary)
        }
        if control.writeOperation == "stockIntensity" {
            IntensityEditor(model: model)
        } else {
            ForEach(control.fields) { field in
                DisabledControlField(kind: control.kind, field: field)
            }
        }
        let observations = model.service?.observations.filter { control.readObservationIDs.contains($0.id) } ?? []
        observationDetails(observations)
        if let persistence = control.persistence {
            LabeledContent("Persistence", value: persistence.rawValue.capitalized).font(.callout)
        }
        if control.kind == .linkedNumbers || control.kind == .dropdown {
            GroupBox("December 1 · Skull-HQ save") {
                VStack(alignment: .leading, spacing: 6) {
                    LabeledContent("Inferred prediction", value: "3")
                    LabeledContent("Observed saved index", value: "1")
                    Text("The slider’s tick mapping and save behavior remain unresolved.")
                        .foregroundStyle(.secondary)
                }.font(.caption).padding(.vertical, 4)
            }
        }
    }

    private func observationDetails(_ observations: [ObservationState]) -> some View {
        ForEach(observations) { observation in
            let binding = model.catalog?.observations.first { $0.id == observation.id }
            ObservationDetail(observation: observation, name: binding?.name ?? observation.id,
                              note: binding?.note, raw: model.raw)
        }
    }

    @ViewBuilder private func nodeDetail(_ node: MapNode) -> some View {
        Text(node.title).font(.title2.bold())
        Text(node.id).font(.callout.monospaced()).foregroundStyle(.secondary)
        if let address = node.address {
            LabeledContent("Address", value: address.hex).font(.callout.monospaced())
        }
        if let target = node.target { LabeledContent("Chip", value: target.rawValue.capitalized).font(.callout) }
        if node.isRetired { Text("Retired").foregroundStyle(.secondary) }
        if let decision = model.selected?.decision {
            LabeledContent("Decision", value: decision.question).font(.callout)
            Text(decision.detail).font(.caption).foregroundStyle(.secondary)
            if let graph = model.layout {
                let branches = graph.edges.filter { $0.sourceOccurrenceID == model.selected?.id }
                ForEach(branches) { edge in
                    if let label = edge.branchLabel,
                       let occurrenceID = edge.destinationOccurrenceID,
                       let destination = graph.occurrence(id: occurrenceID) {
                        Button {
                            model.focusNode(destination.nodeID, in: destination.subsystemID)
                        } label: {
                            Text(label + " → " + destination.title)
                                .multilineTextAlignment(.leading)
                        }
                        .buttonStyle(.link)
                        .font(.callout)
                    }
                }
            }
        }
        let observations = model.observations(for: node.id)
        observationDetails(observations)
        if observations.isEmpty {
            let supported = model.catalog?.observations.contains { $0.mapID == node.id } == true
            Text(supported ? "Awaiting a supported read" : "No live observation binding for this element")
                .font(.callout).foregroundStyle(.secondary)
        }
        let predictions = model.service?.predictions.filter { $0.mapID == node.id } ?? []
        if !predictions.isEmpty {
            GroupBox("Predicted register values") {
                VStack(alignment: .leading, spacing: 7) {
                    ForEach(predictions) { prediction in
                        LabeledContent(String(format: "Register 0x%02X", prediction.register),
                                       value: prediction.value.map { String(format: "0x%02X", $0) + (prediction.stale ? " · stale" : "") } ?? "Unknown")
                        Text(prediction.basis).font(.caption).foregroundStyle(.secondary)
                        Text(prediction.timestamp.formatted(date: .omitted, time: .standard))
                            .font(.caption).foregroundStyle(.secondary)
                    }
                    Text("Register measurements unavailable").font(.caption).foregroundStyle(.secondary)
                }.font(.callout).padding(.vertical, 4)
            }
        }
        if let graph = model.layout, graph.locations(of: node.id).count > 1 {
            Divider()
            Text("Other Locations").font(.headline)
            ForEach(graph.locations(of: node.id).filter { $0.occurrenceID != model.graph.selected }) { location in
                Button(graph.region(id: location.subsystemID)?.title ?? location.subsystemID) {
                    model.focusNode(node.id, in: location.subsystemID)
                }.buttonStyle(.link).multilineTextAlignment(.leading)
            }
        }
        Divider()
        HStack {
            Button("Upstream") { model.highlight(node.id, upstream: true) }
            Button("Downstream") { model.highlight(node.id, upstream: false) }
        }
    }
}

private struct ObservationDetail: View {
    let observation: ObservationState
    let name: String
    let note: String?
    let raw: Bool

    var body: some View {
        VStack(alignment: .leading, spacing: 6) {
            HStack {
                Text(name).font(.callout.weight(.semibold))
                Spacer()
                Text(observation.target.name).font(.caption).foregroundStyle(.secondary)
            }
            if let sample = observation.latest {
                if raw {
                    Text(sample.raw?.hexBytes ?? "Unknown").font(.caption.monospaced())
                } else {
                    ForEach(sample.values, id: \.id) { value in
                        LabeledContent(value.name, value: value.display)
                    }
                }
                Text(sample.timestamp.formatted(date: .abbreviated, time: .standard)
                     + (observation.stale ? " · stale" : ""))
                    .foregroundStyle(.secondary)
            } else {
                Text("Awaiting observation").foregroundStyle(.secondary)
            }
            if let note {
                Text(note).font(.caption).foregroundStyle(.secondary).fixedSize(horizontal: false, vertical: true)
            }
            if observation.successCount > 0 || observation.failureCount > 0 {
                Text(String(format: "%.1f Hz · %d read errors", observation.sampleRateHz, observation.failureCount))
                    .font(.caption).foregroundStyle(.secondary)
            }
            if let error = observation.lastError { Text(error).foregroundStyle(.orange) }
        }
        .font(.callout)
        .padding(.vertical, 3)
        .accessibilityElement(children: .contain)
    }
}

private struct DisabledControlField: View {
    let kind: ControlKind
    let field: ControlField

    var body: some View {
        Group {
            switch kind {
            case .boolean:
                Toggle(field.name, isOn: .constant(false))
            case .number, .linkedNumbers:
                TextField(field.name, text: .constant("")).textFieldStyle(.roundedBorder)
            case .dropdown:
                Picker(field.name, selection: .constant("")) {
                    Text("Unavailable").tag("")
                    ForEach(field.options ?? [], id: \.self) { Text($0).tag($0) }
                }
            case .eqCurve:
                Label("Curve editing unavailable", systemImage: "chart.xyaxis.line")
            }
        }.disabled(true)
    }
}
