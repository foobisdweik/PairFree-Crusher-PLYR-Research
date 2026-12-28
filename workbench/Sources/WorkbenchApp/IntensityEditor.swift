import SwiftUI
import DeviceService

struct IntensityEditor: View {
    @ObservedObject var model: WorkbenchModel
    @State private var drag: Double?

    var body: some View {
        let draft = model.graph.intensity
        let baseline = model.intensityBaseline
        let value = drag.map { Int($0) } ?? draft?.requested ?? baseline
        GroupBox {
            VStack(alignment: .leading, spacing: 10) {
                HStack(alignment: .firstTextBaseline) {
                    Text(value.map { model.raw ? String(format: "0x%02X", $0) : "\($0)%" } ?? "—")
                        .font(.system(.largeTitle, design: .rounded).weight(.semibold)).monospacedDigit()
                    Spacer()
                    Text(draft == nil && drag == nil ? "Measured" : "Requested")
                        .font(.caption).foregroundStyle(.secondary)
                }
                HStack {
                    Slider(value: Binding(get: { Double(value ?? 0) }, set: { drag = $0 }),
                           in: 0...100, step: 1, onEditingChanged: { editing in
                        if !editing, let drag {
                            model.stageIntensity(Int(drag))
                            self.drag = nil
                        }
                    }).accessibilityLabel("Crusher intensity")
                    Stepper("Intensity", value: Binding(get: { value ?? 0 }, set: model.stageIntensity),
                            in: 0...100).labelsHidden()
                }.disabled(baseline == nil || model.applying || (draft != nil && draft?.expected != baseline))
                if let draft {
                    Text("Master · \(draft.expected)% → \(draft.requested)% · Volatile")
                        .font(.callout).monospacedDigit()
                    if baseline != draft.expected {
                        Text("The level or connection changed. Discard and stage again.").foregroundStyle(.orange)
                    }
                } else if baseline == nil {
                    Text("Requires a verified Master connection, an open Crusher gate and matching level readings.")
                        .foregroundStyle(.secondary)
                }
                HStack {
                    Button("Discard", action: model.discardIntensity).disabled(draft == nil || model.applying)
                    Spacer()
                    Button(model.applying ? "Checking…" : "Apply", action: model.applyIntensity)
                        .buttonStyle(.borderedProminent)
                        .disabled(draft == nil || draft?.expected != baseline || model.applying || drag != nil)
                }
                if let step = model.intensityResult {
                    let ok = step.outcome == .verified || step.outcome == .unchanged
                    Label(step.message, systemImage: ok ? "checkmark.circle" : "exclamationmark.triangle")
                        .foregroundStyle(ok ? Color.green : .orange)
                }
            }.padding(5)
        }
        .onChange(of: model.service?.sessionID) { _, _ in drag = nil }
    }
}
