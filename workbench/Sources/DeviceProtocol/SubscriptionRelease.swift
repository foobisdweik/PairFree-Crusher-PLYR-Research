import Foundation

// The headset can stay connected to macOS after an app session ends. Its RACE
// notification subscription then stays on, and it rejects the next one with ATT
// error 13. Turn the subscription off first, then disconnect exactly once.
@MainActor
final class SubscriptionRelease {
    private var disconnect: (() -> Void)?
    private var timeout: Task<Void, Never>?

    func begin(limit: Duration = .seconds(5), unsubscribe: () -> Void, disconnect: @escaping () -> Void) {
        cancel()
        self.disconnect = disconnect
        timeout = Task { [weak self] in
            do { try await Task.sleep(for: limit) } catch { return }
            self?.finish()
        }
        unsubscribe()
    }

    func finish() {
        guard let action = disconnect else { return }
        cancel()
        action()
    }

    func cancel() {
        timeout?.cancel()
        timeout = nil
        disconnect = nil
    }
}
