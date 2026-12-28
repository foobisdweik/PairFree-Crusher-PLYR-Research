import DeviceService
import SwiftUI
import WorkbenchIPC

struct AudioInterfaceSheet: View {
    @ObservedObject var model: WorkbenchModel
    @Environment(\.dismiss) private var dismiss
    @State private var mode = AudioInterface.factory
    @State private var session: UUID?
    @State private var submitting = false
    @State private var failure: String?

    var body: some View {
        VStack(alignment: .leading, spacing: 16) {
            Label("Audio Interface", systemImage: "headphones").font(.title2.bold())
            Picker("Use", selection: $mode) {
                ForEach(AudioInterface.allCases, id: \.self) { item in
                    Text(item.title).tag(item)
                }
            }.pickerStyle(.radioGroup)
            Text(mode.explanation).fixedSize(horizontal: false, vertical: true)
            if mode == .bluetooth, model.service?.bleOnly == true {
                Text(ServiceState.bleOnlyNoMacSound).foregroundStyle(.orange)
                    .fixedSize(horizontal: false, vertical: true)
            }
            Divider()
            LabeledContent("Helper", value: model.service?.audioInterface?.title ??
                           (model.service?.guardEnabled == true ? "Custom AUX mix" : "No forced route"))
            Text(model.service?.guardStatus ?? model.status).font(.callout).foregroundStyle(.secondary)
            if let output = model.service?.outputStatus, !output.isEmpty, output != ServiceState.bleOnlyNoMacSound {
                Label(output, systemImage: "speaker.slash").font(.callout)
            }
            Label(AudioInterface.notice, systemImage: "exclamationmark.triangle")
                .font(.callout).foregroundStyle(.orange).fixedSize(horizontal: false, vertical: true)
            if FileManager.default.fileExists(atPath: NSHomeDirectory() + "/Library/LaunchAgents/local.plyr.aux-guard.plist") {
                Text("Legacy Mac AUX Guard is installed. Remove that launch agent before connecting Workbench.")
                    .font(.callout).foregroundStyle(.orange)
            }
            if session == nil || session != model.service?.sessionID {
                Text("Connect the headset in the Device menu, then reopen this panel. Only one BLE guard can run at a time.")
                    .font(.callout)
            }
            if let failure { Text(failure).foregroundStyle(.red) }
            HStack {
                Spacer()
                Button("Cancel", role: .cancel) { dismiss() }
                Button("Apply") {
                    guard let session else { return }
                    submitting = true
                    Task {
                        defer { submitting = false }
                        do {
                            let _: Bool = try await model.send(WireRequest("interface", ids: [mode.rawValue, session.uuidString]))
                            dismiss()
                        } catch { failure = error.localizedDescription }
                    }
                }
                .buttonStyle(.borderedProminent)
                .disabled(submitting || session == nil || session != model.service?.sessionID)
            }
        }
        .onAppear {
            mode = model.service?.audioInterface ?? .factory
            session = model.service?.sessionID
        }
        .padding(24).frame(width: 445)
    }
}
