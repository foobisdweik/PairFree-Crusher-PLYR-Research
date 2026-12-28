# PLYR Workbench handoff

- Active workstream: native Workbench UX and renderer. See [PLYR-001](PLYR-001.md).
- Checkout: Codex worktree, `agents/codex`. Workbench changes are local.
- [MetalOverview.swift](../../workbench/Sources/WorkbenchApp/MetalOverview.swift) caches topology geometry in a Metal buffer.
- [GraphCanvas.swift](../../workbench/Sources/WorkbenchApp/GraphCanvas.swift) retains the detailed AppKit renderer and overview fallback.
- [WorkbenchApp.swift](../../workbench/Sources/WorkbenchApp/WorkbenchApp.swift) and the window implement keyboard search and inspector visibility.
- The Swift suite covers offscreen Metal rendering and camera translation, dotted hypotheses, graph fixtures, protocol and service behavior.
- The signed install uses `script/build_and_run.sh --build-only`. The canvas logs the first completed Metal frame.
- Crusher intensity has staged Apply, stock direct BLE capture replay and relayed Master checks. Memory 127520 corrects the ATT opcode. No combined live test.
- Workbench and the signed menu item use the helper's single interface guard. See workbench/IMPLEMENTATION.md for the supported overrides, factory release and ownership handoff. Radio exclusivity remains unverified.
- The signed Workbench helper owns BLE. The legacy Mac LaunchAgent is retired and backed up. Memory 127547 covers the stopped line states and 127551 covers live AUX activation and freeze. The guard also mutes competing PLYR outputs on this Mac.
- The offline haptic findings are in project memory records 127185–127187 and 127199. The physical trial remains outside the current scope.
