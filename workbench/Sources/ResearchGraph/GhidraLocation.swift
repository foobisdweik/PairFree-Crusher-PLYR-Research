import Foundation

extension GhidraLocation {
    static func knownLocation(for address: FirmwareAddress, markdown: String) -> GhidraLocation? {
        guard markdown.contains("Master `SG200X v1.0.0.35`"), let target = address.target else { return nil }
        let root = "docs/research/crusher-plyr-720/audio-route"
        let project: String
        let program: String
        let base: UInt32
        let imageLength: UInt32

        // These names and image bases are the raw import identities saved in the project logs.
        // RAM outside the imported file still needs a memory-block check in the attached program.
        switch target {
        case .master:
            guard markdown.contains("file offset + `0x0806B000`.") else { return nil }
            project = root + "/crusher-dial/ghidra/Crusher-35.gpr"
            program = "/SG200X_Master_Headset_DFU_v1.0.0.35.decoded.bin"
            base = 0x0806B000
            imageLength = 3_280_896
        case .slave:
            guard markdown.contains("file offset + `0x08015000`") else { return nil }
            project = root + "/crusher-dial/ghidra/Crusher-35.gpr"
            program = "/SG200X_Slave_Headset_DFU_v1.0.0.35.decoded.bin"
            base = 0x08015000
            imageLength = 2_289_664
        case .dongle:
            project = "docs/research/crusher-plyr-720/firmware/dongle/ghidra/Dongle-35.gpr"
            program = "/SG200X_Dongle_DFU_v1.0.0.35.decoded.bin"
            base = 0x0804D000
            imageLength = 2_072_576
        }
        return GhidraLocation(address: address, firmware: "SG200X v1.0.0.35", projectPath: project,
                              programPath: program, imageBase: base, addressSpace: "ram",
                              isImageBacked: (base..<(base + imageLength)).contains(address.value))
    }
}
