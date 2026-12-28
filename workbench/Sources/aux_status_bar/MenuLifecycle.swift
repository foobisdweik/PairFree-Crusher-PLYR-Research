import Foundation

// launchd keeps this menu item running (KeepAlive). Exiting is therefore a restart,
// and quitting needs launchd to unload the job. It loads again at the next login.
// Neither action touches the BLE helper or the AUX guard.
enum MenuLifecycle {
    static var job: String? {
        guard getppid() == 1, let label = ProcessInfo.processInfo.environment["XPC_SERVICE_NAME"],
              label.hasPrefix("local.plyr.") else { return nil }
        return label
    }

    static func restart() throws {
        if job == nil {
            guard let executable = Bundle.main.executableURL else { throw CocoaError(.fileNoSuchFile) }
            try Process.run(executable, arguments: [])
        }
        exit(0)
    }

    static func quit() throws {
        guard let job else { exit(0) }
        // launchd stops this process while it unloads the job.
        try Process.run(URL(fileURLWithPath: "/bin/launchctl"), arguments: ["bootout", "gui/\(getuid())/\(job)"])
    }
}
