import DeviceProtocol
import Foundation

@MainActor
public final class DeviceService {
    private struct Group {
        let operation: ReadOperation
        let bindings: [ObservationBinding]
    }

    private struct Measurement {
        var latest: ObservationSample?
        var session: ConnectedSession?
        var changedAt: Date?
        var successTimes: [Date] = []
        var successes = 0
        var failures = 0
        var error: String?
    }

    private enum Job {
        case snapshot([Group], CheckedContinuation<DeviceSnapshot, Never>)
        case intensity(StagedOperation, ConnectedSession, CheckedContinuation<ApplyResult, Never>)
        case rollback(UUID, ConnectedSession, CheckedContinuation<ApplyResult, Never>)
        case lineInGain(LineInGain, ConnectedSession, CheckedContinuation<ApplyResult, Never>)
    }

    private let transport: DeviceTransport
    private let engine: MutationEngine
    private let groups: [Group]
    private let clock = ContinuousClock()
    private var measurements: [String: Measurement] = [:]
    private var failedReads: [ReadOperation: (attempts: Int, retry: ContinuousClock.Instant)] = [:]
    private var jobs: [Job] = []
    private var loop: Task<Void, Never>?
    private var started = false
    private var guiVisible = false
    private var index = 0
    private var connectedSession: ConnectedSession?
    private var recording = RecordingArchive()
    private var lastApplyResult: ApplyResult?
    private var policy = AuxGuardPolicy()
    private var guardEnabled = false
    private var audioInterface: AudioInterface?
    private let outputGuard: MacOutputGuard?
    private var outputStatus: String?
    private var releaseTask: Task<Void, Never>?
    private var lineInGain: LineInGainState?
    private var lineInStatus: String?
    private var lineInReads = 0
    private var routeDevice: DeviceIdentity?
    private var transportSwitched = false
    private var routeAttempts = 0
    private var settledPolls = 0
    private var originalMix: UInt8?
    private var routePaused = false
    private var routeWriting = false
    private var guardRevision = UUID()
    private var guardStatus = "Disabled"
    private var guardRatio: UInt8 = 20
    private var pathChecks: [Date] = []
    private var nextGuardPoll: ContinuousClock.Instant?

    public let catalog: BindingCatalog

    public init(transport: DeviceTransport, catalog: BindingCatalog, backupDirectory: URL,
                manageMacOutputs: Bool = false) {
        outputGuard = manageMacOutputs ? MacOutputGuard() : nil
        self.transport = transport
        self.catalog = catalog
        engine = MutationEngine(transport: transport, backups: BackupStore(directory: backupDirectory))
        groups = Self.pollOrder(catalog.observations)
        recording.directory = backupDirectory.deletingLastPathComponent().appendingPathComponent("Recordings")
        finishRelease()
    }

    public func start() {
        guard !started else { return }
        started = true
        transport.start()
        ensureLoop()
    }

    public func stop() {
        guard started else { return }
        started = false
        if audioInterface != nil {
            outputGuard?.resetAttempts()
            outputStatus = outputGuard?.enforce(.factory)
            finishRelease()
            audioInterface = nil
            transportSwitched = false
            guardEnabled = false
            guardStatus = "Enforcement stopped. Saved values remain. Apply Factory automatic to release."
        }
        guardRevision = UUID()
        transport.stop()
        loop?.cancel()
        connectedSession = nil
        forgetLineInGain()
        failedReads.removeAll()
        if guardEnabled { guardStatus = "Waiting for a verified BLE session." }
        let remaining = jobs
        jobs.removeAll()
        for job in remaining {
            switch job {
            case .snapshot(_, let continuation):
                continuation.resume(returning: emptySnapshot("The BLE session stopped."))
            case .intensity(let op, _, let continuation):
                continuation.resume(returning: op.result(.rejected, "The BLE session stopped."))
            case .lineInGain(_, _, let continuation):
                continuation.resume(returning: ApplyResult(id: UUID(), timestamp: Date(), steps: []))
            case .rollback(_, _, let continuation):
                continuation.resume(returning: rollbackError("The BLE session stopped."))
            }
        }
    }

    public func setGUIVisible(_ visible: Bool) {
        guiVisible = visible
        ensureLoop()
    }

    public func setBLEOnly(_ enabled: Bool) throws {
        guard guiVisible else {
            throw DeviceServiceError.conflict("BLE Only can only be changed from Workbench or its menu bar item.")
        }
        guard !routeWriting else { throw DeviceServiceError.conflict("Wait for route verification to finish.") }
        guard enabled != transport.bleOnly else { return }
        // macOS gives the same headset another identifier on the other transport.
        // Keep the user's audio choice for the first session after this switch.
        transportSwitched = audioInterface != nil
        guardRevision = UUID()
        nextGuardPoll = nil
        transport.setBLEOnly(enabled)
    }

    // Waits for a muted Mac output that was missing when the user released the mutes.
    private func finishRelease() {
        guard outputGuard?.releasePending == true, releaseTask == nil else { return }
        releaseTask = Task { [weak self] in
            defer { self?.releaseTask = nil }
            while !Task.isCancelled {
                do { try await Task.sleep(for: .seconds(5)) } catch { return }
                guard let self, let outputGuard = self.outputGuard, self.audioInterface == nil,
                      outputGuard.releasePending else { return }
                let message = outputGuard.enforce(.factory)
                self.outputStatus = message.isEmpty ? nil : message
            }
        }
    }

    public func setLineInBoost(_ enabled: Bool) async throws {
        guard guiVisible else {
            throw DeviceServiceError.conflict("The AUX gain can only be changed from Workbench or its menu bar item.")
        }
        guard started, let session = ConnectedSession(transport) else {
            throw DeviceServiceError.unavailable("Connect the headset before changing the AUX gain.")
        }
        guard jobs.count < 8 else { throw DeviceServiceError.conflict("The device operation queue is full.") }
        let result = await withCheckedContinuation { continuation in
            jobs.append(.lineInGain(enabled ? .boosted : .shipped, session, continuation))
            ensureLoop()
        }
        guard result.steps.count == 2, result.steps.allSatisfy({ $0.outcome == .verified || $0.outcome == .unchanged }) else {
            throw DeviceServiceError.unavailable(lineInStatus ?? "The BLE session stopped before the AUX gain was verified.")
        }
    }

    private func forgetLineInGain() {
        lineInGain = nil
        lineInStatus = nil
        lineInReads = 0
    }

    // Read once per session. The table changes only through a write, so it needs no polling.
    private var lineInUnread: Bool { lineInGain == nil && lineInReads < 3 }

    private func readLineInGain(_ session: ConnectedSession) async {
        lineInReads += 1
        do {
            let master = try await transport.read(.lineInGainTable(.master))
            let slave = try await transport.read(.lineInGainTable(.slave))
            guard ConnectedSession(transport) == session else { return }
            let state = LineInGainState(master: master, slave: slave)
            lineInGain = state
            lineInStatus = state == .custom ? "The headset holds another AUX gain. This switch replaces it." : nil
        } catch {
            if ConnectedSession(transport) == session { lineInStatus = "AUX gain unavailable. \(error.localizedDescription)" }
        }
    }

    public func setGuardEnabled(_ enabled: Bool, mixRatio: UInt8 = 20) throws {
        guard guiVisible else {
            throw DeviceServiceError.conflict("Aux Guard can only be changed from the open workbench.")
        }
        guard audioInterface == nil else {
            throw DeviceServiceError.conflict("Return to factory selection before using the separate AUX mix guard.")
        }
        guard mixRatio <= 20 else {
            throw DeviceServiceError.invalid("The Aux Guard mix ratio must be between 0 and 20.")
        }
        guard enabled != guardEnabled || (enabled && mixRatio != guardRatio) else { return }
        guardEnabled = enabled
        guardRatio = mixRatio
        guardRevision = UUID()
        policy = AuxGuardPolicy()
        guardStatus = enabled ? "Waiting for a verified BLE session." : "Disabled"
        nextGuardPoll = nil
        ensureLoop()
    }

    public func selectInterface(_ mode: AudioInterface, sessionID: UUID) throws {
        guard guiVisible, started, let session = ConnectedSession(transport), session.id == sessionID else {
            throw DeviceServiceError.conflict("Audio routing requires the current verified connection.")
        }
        guard !routeWriting else { throw DeviceServiceError.conflict("Wait for route verification to finish.") }
        if routeDevice != session.device { originalMix = nil }
        routeDevice = session.device
        transportSwitched = false
        outputGuard?.resetAttempts()
        outputStatus = nil
        audioInterface = mode
        guardEnabled = true
        guardRevision = UUID()
        routeAttempts = 0
        settledPolls = 0
        routePaused = false
        guardStatus = "Checking \(mode.title)…"
        nextGuardPoll = nil
        ensureLoop()
    }

    public func state() -> ServiceState {
        let session = started ? ConnectedSession(transport) : nil
        let now = Date()
        let recent = pathChecks.filter { now.timeIntervalSince($0) <= 10 }
        let rate = session != nil && recent.count > 1 ?
            Double(recent.count - 1) / max(0.001, now.timeIntervalSince(recent[0])) : 0
        let output = transport.bleOnly && audioInterface == .bluetooth ? ServiceState.bleOnlyNoMacSound : outputStatus
        return ServiceState(routeHz: rate, status: started ? transport.status : "Disconnected", connected: session != nil,
                            bleOnly: transport.bleOnly, identity: session?.device, sessionID: session?.id,
                            audioInterface: audioInterface, outputStatus: output,
                            lineInGain: session == nil ? nil : lineInGain, lineInStatus: session == nil ? nil : lineInStatus,
                            guardEnabled: guardEnabled, guardStatus: guardStatus,
                            guardRatio: audioInterface == nil ? (guardEnabled ? guardRatio : nil) : audioInterface?.mix,
                            observations: catalog.observations.map { observation($0, session: session, now: now) },
                            predictions: predictions(session: session), recordingIDs: recording.bindingIDs.sorted(),
                            recordingArchive: recording.url, recordingError: recording.error, lastApplyResult: lastApplyResult)
    }

    public func setRecording(ids: [String]) throws {
        let bindings = try resolve(ids).flatMap(\.bindings)
        try recording.select(Set(bindings.map(\.id)))
    }

    public func history(ids: [String]? = nil, limit: Int = 2_000) -> [ObservationSample] {
        let allowed = ids.map(Set.init)
        return Array(recording.recent.reversed().lazy.filter {
            allowed == nil || allowed?.contains($0.bindingID) == true || allowed?.contains($0.mapID) == true
        }.prefix(max(0, min(limit, 16_384))).reversed())
    }

    public func backups() -> [PersistentBackup] {
        engine.backups.list()
    }

    public func captureSnapshot(ids: [String]? = nil) async -> DeviceSnapshot {
        let selected: [Group]
        do {
            selected = try resolve(ids)
        } catch {
            return emptySnapshot(error.localizedDescription)
        }
        guard started, ConnectedSession(transport) != nil else {
            return emptySnapshot("A verified headset connection is required for a new snapshot.")
        }
        guard jobs.count < 8 else { return emptySnapshot("The device operation queue is full.") }
        return await withCheckedContinuation { continuation in
            jobs.append(.snapshot(selected, continuation))
            ensureLoop()
        }
    }

    /// A catalog control is eligible only once this backend has a corresponding verified typed mutation.
    public func apply(_ operations: [StagedOperation]) async -> ApplyResult {
        if operations.count == 1, let op = operations.first, op.isIntensity,
           catalog.controls.contains(where: { $0.id == op.controlID && $0.writeOperation == "stockIntensity" }),
           started, guiVisible, jobs.count < 8, let session = ConnectedSession(transport), op.sessionID == session.id {
            return await withCheckedContinuation { continuation in
                jobs.append(.intensity(op, session, continuation))
                ensureLoop()
            }
        }
        let result = ApplyResult(id: UUID(), timestamp: Date(), steps: operations.map { operation in
            let message: String
            if guardEnabled, operation.target == .master, PersistentOperation(rawValue: operation.controlID) != nil {
                message = "Disable Aux Guard before applying an operation that overlaps its policy."
            } else {
                message = "Apply requires one valid Master intensity edit from the current verified session."
            }
            return ApplyStep(operationID: operation.id, controlID: operation.controlID, target: operation.target,
                             outcome: .rejected, message: message)
        })
        lastApplyResult = result
        return result
    }

    public func rollback(backupID: UUID) async -> ApplyResult {
        guard guiVisible else { return rollbackError("Rollback requires authorization from the open workbench.") }
        guard !guardEnabled else { return rollbackError("Disable Aux Guard before rolling back its writes.") }
        guard started, let session = ConnectedSession(transport) else {
            return rollbackError("A verified headset connection is required for rollback.")
        }
        guard jobs.count < 8 else { return rollbackError("The device operation queue is full.") }
        return await withCheckedContinuation { continuation in
            jobs.append(.rollback(backupID, session, continuation))
            ensureLoop()
        }
    }

    private func ensureLoop() {
        guard started, loop == nil, guiVisible || guardEnabled || !jobs.isEmpty || lineInUnread else { return }
        loop = Task { [weak self] in await self?.run() }
    }

    private func run() async {
        defer {
            loop = nil
            ensureLoop()
        }
        var priorityStreak = 0
        while started && !Task.isCancelled && (guiVisible || guardEnabled || !jobs.isEmpty || lineInUnread) {
            let session = ConnectedSession(transport)
            if connectedSession != session {
                if connectedSession != nil && audioInterface == .factory {
                    routePaused = true
                    guardStatus = "Route update interrupted. Apply again after reconnecting."
                }
                pathChecks.removeAll()
                connectedSession = session
                forgetLineInGain()
                failedReads.removeAll()
                nextGuardPoll = nil
            }
            if !jobs.isEmpty && (priorityStreak < 2 || !guiVisible || session == nil || groups.isEmpty) {
                priorityStreak += 1
                await process(jobs.removeFirst())
                continue
            }
            guard let session else {
                if guardEnabled && !routePaused { guardStatus = "Waiting for a verified BLE session." }
                try? await Task.sleep(for: .milliseconds(200))
                continue
            }
            if lineInUnread {
                await readLineInGain(session)
                continue
            }
            // Interleave the path flag with ordinary graph reads. A mismatch
            // advances the complete preflight, never directly triggering a write.
            if let mode = audioInterface, mode != .factory,
               let path = groups.first(where: { $0.operation == .guardAuxPath }),
               failedReads[path.operation].map({ $0.retry <= clock.now }) ?? true {
                let check = await sample(path, session: session).first
                guard ConnectedSession(transport) == session, mode == audioInterface else { continue }
                if let check, check.error == nil, let raw = check.raw,
                   let value = AuxGuardReading.flag(raw, byteIndex: 1),
                   value != (mode == .aux ? 1 : 0), !routePaused {
                    nextGuardPoll = nil
                }
            }
            if guardEnabled && (nextGuardPoll.map { $0 <= clock.now } ?? true) {
                let revision = guardRevision
                let before = routeAttempts
                await pollGuard(session)
                guard revision == guardRevision else { continue }
                nextGuardPoll = before == routeAttempts ? clock.now.advanced(by: .seconds(3)) : nil
            }
            if guiVisible, let group = nextGroup() {
                priorityStreak = 0
                _ = await sample(group, session: session)
                continue
            }
            priorityStreak = 0
            if audioInterface != nil && failedReads[.guardAuxPath] == nil {
                try? await Task.sleep(for: .milliseconds(10))
            } else {
                try? await Task.sleep(for: .milliseconds(100))
            }
        }
    }

    private func nextGroup() -> Group? {
        for _ in groups.indices {
            let candidate = groups[index]
            index = (index + 1) % groups.count
            if audioInterface != nil && candidate.operation == .guardAuxPath { continue }
            if failedReads[candidate.operation].map({ $0.retry <= clock.now }) ?? true { return candidate }
        }
        return nil
    }

    private func process(_ job: Job) async {
        switch job {
        case .snapshot(let selected, let continuation):
            continuation.resume(returning: await capture(selected))
        case .intensity(let op, let session, let continuation):
            let result = await engine.applyIntensity(op, session: session) { self.started && self.guiVisible }
            lastApplyResult = result
            continuation.resume(returning: result)
        case .lineInGain(let gain, let session, let continuation):
            let writer = LineInGainWriter(transport: transport, backups: engine.backups, session: session) { self.started }
            routeWriting = true
            let (result, status) = await writer.run(gain)
            routeWriting = false
            lastApplyResult = result
            if ConnectedSession(transport) == session {
                forgetLineInGain()
                await readLineInGain(session)
                lineInStatus = status
            }
            continuation.resume(returning: result)
        case .rollback(let id, let session, let continuation):
            do {
                let change = try engine.rollbackPlan(id, session: session)
                let result = await engine.run([change], session: session) {
                    self.started && self.guiVisible && !self.guardEnabled
                }
                lastApplyResult = result
                continuation.resume(returning: result)
            } catch {
                continuation.resume(returning: rollbackError(error.localizedDescription))
            }
        }
    }

    private func capture(_ selected: [Group]) async -> DeviceSnapshot {
        guard let session = ConnectedSession(transport) else {
            return emptySnapshot("The verified BLE session is unavailable.")
        }
        let start = Date()
        var samples: [ObservationSample] = []
        for group in selected {
            samples += await sample(group, session: session)
        }
        return DeviceSnapshot(schemaVersion: 1, id: UUID(), startedAt: start, completedAt: Date(),
                              device: session.device, samples: samples,
                              error: ConnectedSession(transport) == session ? nil : "The BLE session changed during capture.")
    }

    private func emptySnapshot(_ reason: String) -> DeviceSnapshot {
        let time = Date()
        return DeviceSnapshot(schemaVersion: 1, id: UUID(), startedAt: time, completedAt: time,
                              device: nil, samples: [], error: reason)
    }

    private func rollbackError(_ reason: String) -> ApplyResult {
        let step = ApplyStep(operationID: UUID(), controlID: "rollback", target: .master, outcome: .rejected,
                             message: reason)
        let result = ApplyResult(id: UUID(), timestamp: Date(), steps: [step])
        lastApplyResult = result
        return result
    }

    private func sample(_ group: Group, session: ConnectedSession) async -> [ObservationSample] {
        let result: Result<Data, Error>
        do {
            guard ConnectedSession(transport) == session else {
                throw DeviceServiceError.unavailable("The verified BLE session changed.")
            }
            let bytes = try await transport.read(group.operation)
            guard ConnectedSession(transport) == session else {
                throw DeviceServiceError.unavailable("The verified BLE session changed during the reading.")
            }
            result = .success(bytes)
        } catch {
            result = .failure(error)
        }
        let time = Date()
        let samples = group.bindings.map { binding in
            let raw = try? result.get()
            let values: [DecodedValue]
            let reason: String?
            do {
                values = try binding.decode(result.get())
                reason = nil
            } catch {
                values = []
                reason = error.localizedDescription
            }
            return ObservationSample(id: UUID(), bindingID: binding.id, mapID: binding.mapID, target: binding.target,
                                     timestamp: time, raw: raw, values: values, error: reason)
        }
        if samples.contains(where: { $0.error == nil }) {
            if group.operation == .guardAuxPath {
                pathChecks.append(time)
                pathChecks.removeAll { time.timeIntervalSince($0) > 10 }
            }
            failedReads.removeValue(forKey: group.operation)
        } else {
            let attempts = min(5, (failedReads[group.operation]?.attempts ?? 0) + 1)
            failedReads[group.operation] = (attempts, clock.now.advanced(by: .milliseconds(100 * (1 << attempts))))
        }
        for sample in samples {
            var measurement = measurements[sample.bindingID] ?? Measurement()
            if let error = sample.error {
                measurement.failures += 1
                measurement.error = error
            } else {
                if measurement.session == session,
                   measurement.latest?.values.map(\.value) != sample.values.map(\.value) {
                    measurement.changedAt = time
                }
                if measurement.session != session {
                    measurement.changedAt = nil
                    measurement.successTimes.removeAll()
                }
                measurement.latest = sample
                measurement.session = session
                measurement.successes += 1
                measurement.error = nil
                measurement.successTimes.append(time)
                measurement.successTimes.removeAll { time.timeIntervalSince($0) > 5 }
            }
            measurements[sample.bindingID] = measurement
            recording.record(sample)
        }
        return samples
    }

    // Share the existing operation queue. Only one persistent correction per fresh
    // observation, with a hard stop after a failed verification or repeated drift.
    private func pollInterface(_ mode: AudioInterface, session: ConnectedSession) async {
        guard !routePaused else { return }
        if transportSwitched {
            transportSwitched = false
            routeDevice = session.device
        }
        guard session.device == routeDevice else {
            guardStatus = "Different headset. Reapply to authorize this device."
            return
        }
        let revision = guardRevision
        let allowed = { self.started && self.guardEnabled && self.guardRevision == revision &&
            ConnectedSession(self.transport) == session }
        do {
            let reading = try await RouteReading.read(using: transport)
            guard allowed() else { return }
            if reading.votes[0] == 0 || mode == .factory {
                let message = outputGuard?.enforce(mode)
                if let message, !message.isEmpty { outputStatus = message }
                else if mode != .factory { outputStatus = nil }
            }
            switch reading.decide(mode, restoreMix: originalMix) {
            case .wait(let reason):
                guardStatus = reason
                settledPolls = 0
            case .settled(let status):
                guardStatus = status
                settledPolls += 1
                if settledPolls >= 5 { routeAttempts = 0 }
                if mode == .factory {
                    audioInterface = nil
                    finishRelease()
                    guardEnabled = false
                    originalMix = nil
                    routeDevice = nil
                }
            case .change(let mutation):
                settledPolls = 0
                guard routeAttempts < 4 else {
                    routePaused = true
                    guardStatus = "Frequent route changes. Guard paused. Review and reapply."
                    return
                }
                routeAttempts += 1
                routeWriting = true
                defer { routeWriting = false }
                let result = await engine.run([mutation], session: session, allowed: allowed)
                lastApplyResult = result
                guard guardRevision == revision, let step = result.steps.first else { return }
                if mutation.operation == .auxMix, originalMix == nil, step.backupID != nil {
                    originalMix = reading.storedMix
                }
                guardStatus = "\(mode.title) · \(step.message)"
                if step.outcome != .verified {
                    routePaused = true
                    guardStatus += " Guard paused. Review and reapply."
                }
            }
        } catch {
            if allowed() { guardStatus = error.localizedDescription }
        }
    }

    private func pollGuard(_ session: ConnectedSession) async {
        if let mode = audioInterface {
            await pollInterface(mode, session: session)
            return
        }
        let revision = guardRevision
        let allowed = { self.started && self.guardEnabled && self.guardRevision == revision }
        do {
            let reading = try await AuxGuardReading.read(using: transport)
            guard allowed(), ConnectedSession(transport) == session else { return }
            let decision = policy.evaluate(reading, target: guardRatio)
            guardStatus = decision.status
            guard let operation = decision.operation, let requested = decision.request else { return }
            policy.countAttempt(operation)
            let expected: Data
            if operation == .auxFreeze, let saved = reading.savedPath {
                expected = saved
            } else {
                expected = try await transport.read(.guardMixStored)
            }
            let mutation = PersistentMutation(id: UUID(), operation: operation, expectedStored: expected,
                                              requested: requested, expectedMixRatio: operation == .auxMix ? reading.ratio : nil,
                                              guardWitness: .init(jack: reading.jack,
                                                                  path: operation == .auxFreeze ? reading.path : nil,
                                                                  gain: operation == .auxMix ? reading.gain : nil))
            let result = await engine.run([mutation], session: session, allowed: allowed)
            lastApplyResult = result
            if allowed(), let step = result.steps.first {
                guardStatus = "\(decision.status) \(step.message)"
            }
        } catch {
            if allowed() { guardStatus = error.localizedDescription }
        }
    }

    private func observation(_ binding: ObservationBinding, session: ConnectedSession?, now: Date) -> ObservationState {
        let result = measurements[binding.id] ?? Measurement()
        let stale = result.latest == nil || session == nil || result.session != session || result.error != nil
        let times = result.successTimes.filter { now.timeIntervalSince($0) <= 5 }
        let span = times.first.map { now.timeIntervalSince($0) } ?? 0
        let rate = !stale && span > 0 && times.count > 1 ? Double(times.count - 1) / span : 0
        return ObservationState(id: binding.id, mapID: binding.mapID, target: binding.target, latest: result.latest,
                                stale: stale, sampleRateHz: rate, successCount: result.successes,
                                failureCount: result.failures, lastError: result.error, changedAt: result.changedAt)
    }

    private func predictions(session: ConnectedSession?) -> [RegisterPrediction] {
        var results: [RegisterPrediction] = []
        for binding in catalog.observations where binding.target == .master {
            guard let result = measurements[binding.id], let sample = result.latest, let byte = sample.raw?.first else { continue }
            let stale = session == nil || result.session != session || result.error != nil
            switch binding.mapID {
            case "ram:04247C50" where byte <= 1:
                results.append(RegisterPrediction(id: "crusher-register-27", mapID: "dev:11", target: .master,
                                                  register: 0x27, value: byte == 0 ? 0x20 : 0x30,
                                                  timestamp: sample.timestamp, stale: stale,
                                                  basis: "Predicted from the Master boost-mode cache. STREAM 32."))
            case "ram:0420F4B0" where byte <= 100:
                let basis = byte <= 4 ? "Predicted from the current level. STREAM 313." :
                    "Uses gain table entry \(min((byte - 4) / 5, 19)). The table is not sampled. STREAM 313."
                for register: UInt8 in [0x2C, 0x2D] {
                    results.append(RegisterPrediction(id: "crusher-register-\(register)", mapID: "dev:11", target: .master,
                                                      register: register, value: byte <= 4 ? 0x80 : nil,
                                                      timestamp: sample.timestamp, stale: stale, basis: basis))
                }
            default:
                break
            }
        }
        return results
    }

    private func resolve(_ ids: [String]?) throws -> [Group] {
        guard let ids else { return groups }
        let selection = Set(ids)
        let selected = groups.compactMap { group -> Group? in
            let bindings = group.bindings.filter { selection.contains($0.id) || selection.contains($0.mapID) }
            return bindings.isEmpty ? nil : Group(operation: group.operation, bindings: bindings)
        }
        let matches = Set(selected.flatMap(\.bindings).flatMap { [$0.id, $0.mapID] })
        let missing = selection.subtracting(matches)
        guard missing.isEmpty else {
            throw DeviceServiceError.invalid("No readable binding for \(missing.sorted().joined(separator: ", ")).")
        }
        return selected
    }

    private static func pollOrder(_ bindings: [ObservationBinding]) -> [Group] {
        let byOperation = Dictionary(grouping: bindings, by: \.operation)
        let operations = bindings.map(\.operation)
        var seen: Set<ReadOperation> = []
        let distinct = operations.filter { seen.insert($0).inserted }
        let master = distinct.filter { $0.target == .master }
        let slave = distinct.filter { $0.target == .slave }
        return (0..<max(master.count, slave.count)).flatMap { index in
            [master.indices.contains(index) ? master[index] : nil, slave.indices.contains(index) ? slave[index] : nil]
                .compactMap { $0 }
        }.compactMap { operation in
            byOperation[operation].map { Group(operation: operation, bindings: $0) }
        }
    }
}
