import AppKit
import Charts
import DeviceService
import SwiftUI
import UniformTypeIdentifiers
import WorkbenchIPC

struct ResearchPanel: View {
    @ObservedObject var model: WorkbenchModel
    @Environment(\.dismiss) private var dismiss
    @State private var before: DeviceSnapshot?
    @State private var after: DeviceSnapshot?
    @State private var backups: [PersistentBackup] = []
    @State private var rollback: PersistentBackup?
    @State private var pending = false
    @State private var panelError: String?

    var body: some View {
        VStack(alignment: .leading, spacing: 16) {
            Text("Recording and Snapshots").font(.title2.bold())
            TabView {
                recording.tabItem { Label("Recording", systemImage: "waveform.path") }
                snapshots.tabItem { Label("Snapshots", systemImage: "square.on.square") }
                restore.tabItem { Label("Backups", systemImage: "clock.arrow.circlepath") }
            }
            if let panelError { Text(panelError).font(.callout).foregroundStyle(.red) }
            HStack {
                Spacer()
                Button("Done") { dismiss() }.keyboardShortcut(.defaultAction)
            }
        }
        .padding(20)
        .frame(width: 735, height: 605)
        .task {
            while !Task.isCancelled {
                await model.refreshHistory()
                do { try await Task.sleep(for: .seconds(1)) } catch { break }
            }
        }
        .confirmationDialog("Roll Back Saved Value", isPresented: Binding(
            get: { rollback != nil }, set: { if !$0 { rollback = nil } }
        ), titleVisibility: .visible, presenting: rollback) { item in
            Button("Roll Back", role: .destructive) {
                run {
                    let result: ApplyResult = try await model.send(WireRequest("rollback", ids: [item.id.uuidString]))
                    panelError = result.steps.map(\.message).joined(separator: "\n")
                }
            }
        } message: { item in
            Text("Restore \(String(format: "NVKEY 0x%04X", item.key)) on \(item.target.name) from \(item.timestamp.formatted()). The helper checks the current bytes and verifies this operation.")
        }
    }

    private var recording: some View {
        VStack(alignment: .leading, spacing: 12) {
            let selected = Set(model.service?.recordingIDs ?? [])
            Text(model.service?.recordingError ?? "Select the observations to record. Samples use their individual read timestamps.")
                .font(.caption).foregroundStyle(.secondary)
            ScrollView {
                LazyVGrid(columns: [GridItem(.adaptive(minimum: 235), alignment: .leading)], alignment: .leading, spacing: 9) {
                    ForEach(model.catalog?.observations ?? []) { binding in
                        Toggle("\(binding.name) · \(binding.target.name)", isOn: Binding(
                            get: { selected.contains(binding.id) },
                            set: { value in
                                var ids = selected
                                if value { ids.insert(binding.id) } else { ids.remove(binding.id) }
                                model.setRecording(ids.sorted())
                            }
                        )).disabled(model.service == nil)
                    }
                }.padding(4)
            }.frame(height: 116)
            Divider()
            let points = model.samples.suffix(600).sorted { $0.timestamp < $1.timestamp }.flatMap { sample in
                sample.values.map { SeriesPoint(id: "\(sample.id)-\($0.id)", time: sample.timestamp,
                                                series: "\(sample.target.name) · \($0.name) [\(sample.bindingID)]",
                                                unit: $0.unit ?? "Value", value: $0.value) }
            }
            if points.isEmpty {
                ContentUnavailableView("No recorded samples", systemImage: "waveform.path")
                    .frame(maxHeight: .infinity)
            } else {
                ScrollView {
                    ForEach(Set(points.map(\.unit)).sorted(), id: \.self) { unit in
                        Chart(points.filter { $0.unit == unit }) { point in
                            LineMark(x: .value("Time", point.time), y: .value(unit, point.value))
                                .foregroundStyle(by: .value("Observation", point.series))
                        }.chartYAxisLabel(unit).frame(minHeight: 150).padding(4)
                    }
                }
            }
            HStack {
                Button("Export CSV…") { exportRecording() }.disabled(model.samples.isEmpty)
                Button("Export Recording JSONL…") {
                    if let url = model.service?.recordingArchive { export("recording.jsonl", type: .plainText) { try Data(contentsOf: url) } }
                }.disabled(model.service?.recordingArchive == nil)
                Spacer()
            }
        }.padding()
    }

    private var snapshots: some View {
        VStack(alignment: .leading, spacing: 12) {
            Text("Capture the mapped, readable observations before and after a change.")
                .foregroundStyle(.secondary)
            HStack {
                Button("Capture Before") { capture(first: true) }
                Button("Capture After") { capture(first: false) }
            }.disabled(pending || model.service?.connected != true)
            if let before { snapshotRow(before, label: "Before") }
            if let after { snapshotRow(after, label: "After") }
            if let before, let after {
                let changes = SnapshotComparison.compare(before, after)
                if changes.isEmpty { Text("No mapped bytes changed.").foregroundStyle(.secondary) }
                List(changes, id: \.bindingID) { change in
                    VStack(alignment: .leading, spacing: 3) {
                        Button(change.bindingID) {
                            dismiss()
                            model.focusNode(change.mapID)
                        }.buttonStyle(.link)
                        if change.comparable {
                            Text("Changed offsets \(change.changedByteOffsets.map(String.init).joined(separator: ", "))")
                            Text("\(display(change.before)) → \(display(change.after))").monospaced()
                        } else {
                            Text("Comparable samples unavailable").foregroundStyle(.secondary)
                        }
                    }
                    .font(.caption)
                }
            }
            Spacer(minLength: 0)
        }.padding()
    }

    private var restore: some View {
        VStack(alignment: .leading, spacing: 10) {
            Text("Persistent backups include the previous bytes for each affected chip.")
                .foregroundStyle(.secondary)
            Button("Refresh Backups") { run { backups = try await model.send(WireRequest("backups")) } }
                .disabled(pending || model.service == nil)
            List(backups) { item in
                HStack {
                    VStack(alignment: .leading, spacing: 4) {
                        Text("\(String(format: "NVKEY 0x%04X", item.key)) · \(item.target.name)")
                        Text("\(item.timestamp.formatted()) · \(item.length) bytes")
                            .font(.caption).foregroundStyle(.secondary)
                    }
                    Spacer()
                    Button("Roll Back…") { rollback = item }
                        .disabled(pending || model.service?.connected != true || model.service?.guardEnabled == true)
                }
            }.overlay {
                if backups.isEmpty { ContentUnavailableView("No backups shown", systemImage: "clock.arrow.circlepath") }
            }
        }.padding()
    }

    private func snapshotRow(_ snapshot: DeviceSnapshot, label: String) -> some View {
        HStack {
            Text("\(label) · \(snapshot.completedAt.formatted())")
            Spacer()
            Button("Export JSON…") {
                export("\(label.lowercased())-snapshot.json", type: .json) {
                    try WorkbenchWire.encoder().encode(snapshot)
                }
            }
        }
    }

    private func capture(first: Bool) {
        run {
            let snapshot: DeviceSnapshot = try await model.send(WireRequest("snapshot"))
            if first { before = snapshot } else { after = snapshot }
            panelError = snapshot.error
        }
    }

    private func display(_ sample: ObservationSample?) -> String {
        guard let sample else { return "Unavailable" }
        let values = sample.values.map(\.display).joined(separator: ", ")
        return "\(sample.raw?.hexBytes ?? "—")  \(values)"
    }

    private func run(_ action: @escaping () async throws -> Void) {
        pending = true
        panelError = nil
        Task {
            defer { pending = false }
            do { try await action() }
            catch { panelError = error.localizedDescription }
        }
    }

    private func exportRecording() {
        let fallback = model.samples
        let archive = model.service?.recordingArchive
        export("observations.csv", type: .commaSeparatedText) {
            var samples = fallback
            if let archive {
                let file = try String(contentsOf: archive, encoding: .utf8)
                let decoder = JSONDecoder()
                decoder.dateDecodingStrategy = .millisecondsSince1970
                samples = try file.split(separator: "\n").dropFirst().map { try decoder.decode(ObservationSample.self, from: Data($0.utf8)) }
            }
            let clock = ISO8601DateFormatter()
            clock.formatOptions = [.withInternetDateTime, .withFractionalSeconds]
            func csv(_ fields: [String]) -> String {
                fields.map { "\"" + $0.replacingOccurrences(of: "\"", with: "\"\"") + "\"" }.joined(separator: ",")
            }
            var lines = ["timestamp,binding_id,map_id,target,raw,component,decoded,unit,error"]
            for sample in samples.sorted(by: { $0.timestamp < $1.timestamp }) {
                let prefix = [clock.string(from: sample.timestamp), sample.bindingID, sample.mapID,
                              sample.target.rawValue, sample.raw?.hexBytes ?? ""]
                if sample.values.isEmpty { lines.append(csv(prefix + ["", "", "", sample.error ?? ""])) }
                for field in sample.values {
                    lines.append(csv(prefix + [field.id, String(field.value), field.unit ?? "", sample.error ?? ""]))
                }
            }
            return Data((lines.joined(separator: "\r\n") + "\r\n").utf8)
        }
    }

    private func export(_ name: String, type: UTType, data: @escaping () throws -> Data) {
        let panel = NSSavePanel()
        panel.nameFieldStringValue = name
        panel.allowedContentTypes = [type]
        panel.begin { response in
            guard response == .OK, let url = panel.url else { return }
            do { try data().write(to: url, options: .atomic) }
            catch { panelError = error.localizedDescription }
        }
    }

    private struct SeriesPoint: Identifiable {
        let id: String
        let time: Date
        let series: String
        let unit: String
        let value: Int64
    }
}
