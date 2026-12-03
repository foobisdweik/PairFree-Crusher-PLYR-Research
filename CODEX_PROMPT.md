# Codex CLI implementation prompt — Crusher PLYR 720 firmware workbench

Implement a separate macOS application inside the existing Skullcandy Crusher PLYR 720 Xbox firmware research repository. The application must become a replacement for the official headset controls and a tool for ongoing firmware research. The map already exists. Do not restart the research project or replace its source of truth.

Read and follow the root `AGENTS.md` and existing `CLAUDE.md`. Read the current `FIRMWARE_MAP.md` and `STREAM.md` in full. Treat them as newer than examples in this prompt if the repository has progressed. Preserve the research workflow for both Claude Code and Codex. Both agents may perform research and contribute code.

## 1. Inspect the repository before implementation

- Inspect `git status`, existing project structure, and any applicable nested agent rules. Preserve uncommitted work.
- Inspect `tools/firmware_map.py`, `tools/firmware_map_graph.py`, `.claude/hooks/map_guard.py`, and the generated HTML view. Reuse the existing parser or extend it to export a versioned structured graph if appropriate. Do not use the HTML view as the new graph renderer.
- Inspect `tools/crusherble/`, its build and signing scripts, BLE protocol code, existing read/write tools, monitoring tools, and `aux_guard.swift`. Inspect relevant capture files and Ghidra integration if present.
- Record the supported read and write paths, message layouts, target routing, status handling, and known limitations. Do not invent command bytes or infer that a getter proves its corresponding setter works.
- Write a short implementation plan and identify blockers. Proceed with safe independent work rather than waiting for missing hardware or signing credentials.

## 2. Platform and architecture

Target ARM64 macOS on Apple Silicon. Prefer Swift for application logic, SwiftUI for the native window and controls, and AppKit for graph rendering or lower-level interaction where needed. Objective-C and native open-source libraries are acceptable when justified. Choose the implementation after inspecting existing code and the installed SDK. Document the choice and minimum macOS version.

Do not use a web-based graph renderer. This excludes React Flow, Cytoscape.js, a graph inside `WKWebView`, Electron, and any other browser-based graph UI. Do not require internet access for normal operation. Keep all data, research operations, and hardware communication local.

Separate these responsibilities into clear modules or targets:

- Research map loader, validator, and index.
- Canonical graph model and visual occurrence model.
- Native graph layout, rendering, interaction, and navigation.
- Typed control and observation definitions.
- Signed background helper, BLE transport, protocol codecs, and command scheduler.
- Operation validation, Apply transactions, verification, backups, and rollback.
- Recording, snapshots, history, export, and prediction comparison.
- `aux_guard` service and local agent-facing interface.

Use a native macOS application bundle and a separately managed signed helper. Prefer reusing existing Swift communication code as a shared library or module. Choose a supported macOS service lifecycle mechanism after checking the deployment target and signing requirements. A local process interface must prevent unauthorized clients from causing writes. Do not expose a network listener.

## 3. Existing research map integration

Keep `FIRMWARE_MAP.md` authoritative for research facts and `STREAM.md` authoritative for research history. On each GUI application launch, load a fresh snapshot of the map and validate it. No automatic refresh, file watcher, GUI map edits, or GUI writes to the research log. A restart loads changes made by the agents.

Import the entire map immediately. Preserve subsystem membership, stable IDs, titles, addresses, evidence tags, link directions, descriptions, provenance, retired status, and unknown values. Handle compound headings with multiple IDs, chip-specific ID prefixes, command ranges, and any valid existing identifiers. Do not assume every node has a memory address or can be sampled.

Keep executable control and observation bindings in a separate versioned data file or schema. Key the bindings by canonical map ID, with stable control IDs where one map element groups several commands. Bind a control to explicit validated operations, not to arbitrary code parsed from a Markdown fact. A binding specifies target, supported firmware, transport, data type, units, formatting, allowed values, dependencies, read/write operation references, persistence, and verification rules. Make future discoveries possible through new definitions rather than UI changes. Reject invalid bindings and disable unsupported controls with a reason. Never silently drop malformed map elements or links. Keep layout and app preferences separate from research facts.

## 4. Whole-system graph viewport

Build one zoomable native canvas that contains the entire system. Each subsystem has its own automatically arranged region and internal graph. Cross-subsystem connections remain navigable. Import all current subsystems, not only the first functional subsystem.

At launch, fit the entire system in the viewport with every subsystem greyed out. Each subsystem can be independently toggled between colored and grey. Clicking its header or selector toggles its color state. Multiple subsystems can be colored at once. Coloring must not hide nodes, disconnect the headset, pause monitoring, or change any firmware value. Keep unselected subsystems visible as context. Preserve selection and evidence cues without making inactive regions look active.

Implement:

- Smooth zoom around the pointer or viewport center, trackpad zoom, and native zoom commands.
- Left-click hold-and-drag on empty canvas space to pan. Do not intercept clicks, drags, or typing inside source controls.
- Automatic layout within subsystems and automatic placement of subsystem regions. Handle cycles and long cross-subsystem links. Keep layout stable as live values change. No manual node placement required.
- Collapsible subsystem groups with summary headers and visible cross-group connection endpoints. Collapsing affects rendering, not polling.
- Search by human-readable name, address, RACE command, and stable ID. Selecting a result centers the viewport on its occurrence.
- Upstream and downstream highlighting. Traverse cycles safely and avoid treating a visual edge as a hardware operation.
- Undo and redo for staged control edits and reversible graph UI changes. Do not perform device writes through undo or redo. Hardware rollback is a separate explicit operation.
- A native macOS `View` menu with Fit Entire System, zoom actions, and a dynamically generated Focus Subsystem submenu. Focusing expands the selected region if necessary and centers it at a useful readable scale. Cap fit-to-region zoom when a subsystem is too large to read at once. Focus does not change independent color toggles.
- Efficient rendering as the graph grows. Cull offscreen rendering work and simplify detail at distant zoom levels. Do not reduce hardware observation coverage merely because a node is offscreen.

Each canonical node can have multiple visual occurrences. Use a visible shared-node marker and one shared state model per canonical identity and target. Do not duplicate device writes, polling, or history because the node appears more than once. Right-click any node to open a native context menu. Include other locations of that node, navigation to each occurrence with the node centered at a readable zoom, upstream/downstream highlighting, and Ghidra navigation where supported.

## 5. Nodes, edges, and interaction

There are two primary UI node roles. Keep these roles separate from the existing `race:`, `ram:`, `fn:`, `nv:`, and other research ID kinds.

**Source nodes** expose editable controls. They stage requested changes rather than transmitting commands immediately. Support boolean toggles, bounded numerical fields, multiple linked numerical inputs, interactive EQ curve editors, and dropdown menus. Support custom validation across fields and explicit one-to-many operations. A source node may update more than one firmware element or chip when the real operation requires it. Do not enable controls without an established safe binding.

**Dependency nodes** show measured values, predicted values, firmware functions, internal events, tables, hardware components, and other map elements. They do not accept direct value edits. They remain selectable for navigation, context menus, and recording.

Allow source-to-dependency directed edges and dependency-to-dependency directed edges in either direction. Two opposed dependency edges are allowed. The direction is visual and describes documented relationships. It does not imply an executable dataflow engine, a continuous feedback loop, or authorization to write. Preserve existing research edges even where the presentation layer needs separate control nodes to meet these UI rules. Never reverse or delete a documented relationship merely to fit a UI convention.

Animate relevant connections when a connected value actually changes. Distinguish directly observed changes from predicted effects. Do not animate an entire causal path as confirmed execution when only one endpoint was sampled. Preserve evidence distinctions, including mixed or unresolved tags.

Show human-readable names and relevant firmware addresses by default. Show human-readable values and units normally. While the user holds Tab, display raw values, such as hexadecimal bytes or unscaled integers. Release Tab to restore the normal display. Handle focus loss so raw mode cannot become stuck. Preserve normal keyboard navigation and text editing, and supply an accessible alternate raw-value action. Detailed provenance and research metadata belong in the agent interface, not on every node.

## 6. Live hardware communication

The first release supports Bluetooth Low Energy (BLE). Later releases may add Human Interface Device (HID) communication through the USB dongle. Design a transport boundary for later expansion, but do not implement HID in the first release.

Integrate the existing signed helper's communication logic into the new signed application/helper system. Maintain a persistent BLE session. Verify device identity and firmware. Choose the verified direct or relay path automatically for the selected chip. Use one logical control with a chip target selector for settings that support multiple targets. Do not merge genuinely different Master and Slave memory elements or pretend all targets support all operations.

Keep the helper running when the GUI closes or quits normally. Reopening the application must attach to the existing helper instead of creating a second competing session. Show helper and connection state. Preserve the existing agent CLI workflow during migration and document how agents connect to the helper without competing for the BLE session. Do not bypass macOS privacy controls or signing.

Poll every supported bound observation continuously while the GUI is open. Do not expose per-node polling interval settings. Measure the maximum sustainable sampling rate rather than promising an arbitrary frequency. Batch contiguous reads where verified, deduplicate common reads, schedule fairly across chips, and serialize requests when required by the protocol. Prioritize explicit Apply operations and verification without starving reads. Apply backpressure and error recovery. Show timestamps, effective sampling rates, and missed or failed samples. Do not poll functions, physical pins, unknown memory layouts, or unverified addresses as though every graph element were readable.

On disconnect, retain the last successful values and mark them stale. On reconnect, refresh current state before enabling writes. Never replay staged or failed writes automatically. A historical sample is not a current observation. Do not offer a user-facing simulation mode.

## 7. State, history, and research tools

Show requested, stored, predicted, and measured values whenever each is applicable and independently available. Represent missing, pending, stale, and unknown values explicitly. Keep the last verified sample separate from a new prediction. Show a discrepancy when the observed state differs from the documented prediction. Allow for asynchronous application and known ramping behavior.

Support simultaneous recording of selected dependency nodes with per-sample timestamps, target, raw and decoded values, and read status. Record the actual sampling time rather than claiming all readings are simultaneous. Provide time-series charts and export. Use CSV for tabular series and a versioned JSON format for richer snapshots and metadata unless the existing project has a suitable format. Record before/after snapshots of mapped and verified readable regions. Compare changed bytes and decoded values and link changes to known map elements. Do not add an arbitrary memory inspector to the GUI.

No GUI raw RACE console, no automatic `STREAM.md` entry generation, no clickable STREAM line navigation requirement, and no GUI editor for research facts. The agents retain those responsibilities using the repository and local backend.

Implement Ghidra navigation from node context menus where the map contains an address tied to a known firmware image. Validate the target program and address space before navigating. Detect whether a supported existing Ghidra bridge is present and integrate it rather than inventing an API. If unavailable, report the missing integration and provide a copyable target/image/address descriptor. Do not open an address in the wrong firmware image.

Provide a documented local agent interface, preferably a CLI with versioned JSON input/output backed by the same service. It must allow agents to inspect the loaded graph, look up canonical IDs and occurrences, retrieve observations, evidence and history, capture before/after snapshots, compare values, and request Ghidra navigation. Provide a controlled route for an agent to prepare and run explicitly authorized research operations. No automatic launch of Codex, Claude Code, or Copilot, and no agent-provider-specific dependency. Do not expose arbitrary write access through the GUI or unrestricted IPC. The user will alert their active agent when a command or relationship requires research. Unknown commands remain disabled until that agent researches and validates them.

## 8. Apply, persistence, safety, and rollback

A normal source control edit only changes staged state. Provide an Apply button and a way to discard pending changes. Present affected targets, old and requested values, validation errors, and persistence before Apply. Apply only the staged operations that the user authorizes. Check the actual device state before committing if a value changed externally. Validate again in the backend.

Preserve all hardware constraints in `AGENTS.md`. Back up exact bytes before persistent writes. Track operation IDs and results for each chip. Read back after every supported write. Do not claim atomic multi-chip changes or applied audio behavior from an acknowledgment alone. Distinguish stored and effective values. Stop on partial failure, report the actual state, and allow a separately authorized rollback that obeys current constraints. Never roll back to a prohibited historical value.

For the line-in analog gain `E021`, enforce the user's explicit maximum of `600` (+6.00 dB) on every entry on both chips, across all write paths. Historical +800 writes are not permissible. The research records a later applied value of +500 (+5.00 dB), but read the device before treating any value as current. Do not modify analog gain as part of implementing the Crusher subsystem.

## 9. Integrate aux_guard

Reuse the verified existing `aux_guard` policy rather than reconstructing its behavior from memory. Inspect its present code, current limits, targets, retries, and state reconciliation. The integrated guard must default to disabled on first use and on a fresh helper start. Only a user action in the open GUI may enable or disable it. It continues running after the GUI closes when enabled. Reopening the GUI displays the actual guard state and does not silently change it.

Run guard reads and writes through the same scheduler and validation layer as the UI and agent operations. Preserve its known safeguards, including refusal to create missing keys or change key lengths, and bounded writes. The user's Apply workflow must not silently conflict with the guard's targets. Show the conflict and require explicit resolution, such as disabling the guard or deliberately updating its policy through the open UI if that capability is implemented. Never silently restore an obsolete gain target. Keep the guard disabled during development and tests unless the user specifically authorizes an actual hardware experiment.

## 10. First functional subsystem: Crusher bass driver (chip 0x11)

Import the complete map but implement live control bindings for the Crusher subsystem first. Use the current firmware map, existing code, and capture evidence. These are documented starting points, not permission to send commands:

| Element | Relevant behavior |
| --- | --- |
| `race:2CD0..2CD9` | Grouped commands. `2CD0` sets level through event `0x89`; `2CD1` reads level; `2CD2` controls the gate; `2CD7` controls mode in the traced handler; `2CD8` reads boost mode; `2CD9` reads the tuning preset index. Verify actual setter framing and behavior before enabling each control. |
| `ram:0420F4B0` | Current and target level bytes; documented range 0..100. The two values can differ during a ramp. |
| `ram:0420F4A0` | Crusher gate. Setting it to zero forces the level to zero and blocks the documented level event path. |
| `ram:04247C50` | Boost mode cache. `0` selects register `0x27` value `0x20`; `1` selects `0x30`. The cache changes when dynamic bass is toggled in Skull-HQ. |
| `dev:11` | Crusher bass driver, bus address `0x11`. Registers `0x2C` and `0x2D` receive the mapped gain byte. Distinguish predicted register values from actual register reads. |
| `fn:0824D104` | Level 0..4 maps to `0x80`; other levels map through the documented gain table. Do not claim that `0x80` is definitively a mute code. |
| `ram:04247C36` | Tuning preset/dropoff pair index. The inferred low/high formula and UI tick mapping remain unresolved. |
| `ram:Slave:14235EE4`, `ram:Slave:14235EE8`, `ram:Slave:142028C0` | Filtered dial measurements, position, and level on the Slave. Sample only using verified read definitions. |
| `race:0003` | Alternate traced Crusher operations. A static writer for the gain table is not sufficient proof of safe editable gain values. |

Start with verified getters and RAM observations. Implement the intensity control, dynamic bass control, and gate control only as their actual writes and verification become established. The gate-off side effect must be shown before Apply. Use linked numeric controls for low/high dropoff only after resolving their valid mapping and actual device operation. Implement reusable EQ curve editing support, but do not bind curve points to unsupported filter operations or invent frequency/gain limits. Leave incomplete controls visibly disabled with a reason. Preserve research tasks for unresolved Crusher Tuning behavior, including the December 1 discrepancy between the predicted index and saved index.

Record each new discovery in `STREAM.md`, then update `FIRMWARE_MAP.md` and regenerate the existing view. Do not run exploratory writes simply to satisfy this milestone. Use agent-supervised research with explicit user approval when hardware writes are necessary.

## 11. Development stages and acceptance criteria

Work in small, testable stages. Keep the project buildable. Do not stop after creating a design document or mock UI.

1. **Repository and model:** Inspect existing code. Establish the application target and data definitions. Import the real map, validate canonical IDs and links, and retain all subsystems. Add fixture tests against the actual map grammar.
2. **Native graph:** Implement system-wide canvas, automatic layout, independent coloring, focus menu, search, collapsing, cross-links, shared occurrences, context menus, Tab display, and undo/redo. Verify navigation with the real map and a large synthetic test graph. Synthetic data is for tests only.
3. **BLE helper:** Reuse protocol implementations. Sign and launch the helper on the target Mac. Validate persistent connection, automatic routing, stale state, fair sampling, and helper survival across GUI closure and reopening. No hardware writes required for this stage.
4. **Crusher controls:** Add verified observation bindings and staged controls. Implement Apply, range checks, backup and verification, failure handling, and explicit rollback. Use recorded fixtures or test doubles until user-authorized hardware tests are possible.
5. **Research tools:** Implement recording, charting, export, mapped snapshots, discrepancy comparison, Ghidra navigation, and documented local agent interface. Integrate the guard with disabled-by-default behavior and lifecycle tests.
6. **Validation and documentation:** Run builds, unit tests, and native UI smoke tests. Test control gestures against canvas pan, cycle handling, duplicate node consistency, focus at readable scale, keyboard handling, disconnects, target routing, malformed responses, partial writes, prohibited `E021` values, rollback, and guard conflicts. Run the existing map validator and generator when research changes. Provide a build/run script and document signing, helper registration, shutdown, logs, and recovery.

Add a concise README for the new application. Include exact build and launch commands after verifying them. Document the control schema, agent API, helper lifecycle, supported firmware versions, all known unsupported operations, and how a new research discovery becomes a validated binding after a restart.

Do not claim that the application replaces every official control when unsupported controls remain. At the end of each stage, report what is implemented, tests actually run, whether the target Mac and headset were available, and any limitations or assumptions. Continue with safe implementation when hardware is unavailable, but do not claim live verification from static analysis or test fixtures.
