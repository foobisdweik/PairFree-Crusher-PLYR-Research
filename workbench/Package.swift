// swift-tools-version: 5.10
import PackageDescription

let package = Package(
    name: "PLYRWorkbench",
    platforms: [.macOS(.v14)],
    products: [
        .executable(name: "PLYRWorkbench", targets: ["WorkbenchApp"]),
        .executable(name: "PLYRWorkbenchHelper", targets: ["WorkbenchHelper"]),
        .executable(name: "plyr-workbench", targets: ["WorkbenchCLI"])
    ],
    targets: [
        .target(name: "ResearchGraph"),
        .target(name: "DeviceProtocol", resources: [.process("Resources")]),
        .target(name: "DeviceService", dependencies: ["DeviceProtocol"]),
        .target(name: "WorkbenchIPC", dependencies: ["ResearchGraph", "DeviceProtocol", "DeviceService"]),
        .executableTarget(name: "WorkbenchApp", dependencies: ["WorkbenchIPC", "ResearchGraph", "DeviceProtocol", "DeviceService"]),
        .executableTarget(name: "WorkbenchHelper", dependencies: ["WorkbenchIPC", "ResearchGraph", "DeviceProtocol", "DeviceService"]),
        .executableTarget(name: "aux_status_bar", dependencies: ["WorkbenchIPC", "DeviceService"],
                          swiftSettings: [.define("PLYR_MENU")]),
        .executableTarget(name: "WorkbenchCLI", dependencies: ["WorkbenchIPC", "ResearchGraph", "DeviceProtocol", "DeviceService"]),
        .testTarget(name: "WorkbenchAppTests", dependencies: ["WorkbenchApp", "WorkbenchIPC"]),
        .testTarget(name: "ResearchGraphTests", dependencies: ["ResearchGraph"]),
        .testTarget(name: "DeviceProtocolTests", dependencies: ["DeviceProtocol"]),
        .testTarget(name: "DeviceServiceTests", dependencies: ["DeviceService", "DeviceProtocol"])
    ]
)
