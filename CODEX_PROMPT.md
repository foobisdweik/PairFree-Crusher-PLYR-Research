# Codex CLI implementation prompt — Crusher PLYR 720 firmware workbench

Implement a separate macOS application inside the existing Skullcandy Crusher PLYR 720 Xbox firmware research repository. The application must become a replacement for the official headset controls and a tool for ongoing firmware research. The map already exists. Do not restart the research project or replace its source of truth.

Read and follow the root `AGENTS.md` and existing `CLAUDE.md`. Resume from SQLite project memory and retrieve relevant source records. Treat them as newer than examples in this prompt if the repository has progressed. Preserve the research workflow for Claude Code, Codex, and GitHub Copilot. All three agents may perform research and contribute code. Codex is the initial coordinating agent. Complete Stage 0 before beginning application implementation.

## 0. Prepare the three-agent development environment

Complete this stage inside the existing repository. Do not merely describe the setup. Create and verify the project-local configuration, scripts, and documentation that the following sections require. If an operation needs user authentication, payment settings, system permissions, or approval, report that specific blocker and continue with independent safe work. Do not alter unrelated user settings.

### 0.1. Inspect and verify prerequisites

- Find the actual repository root, current branch, worktrees, tracked and ignored files, and uncommitted changes. Do not initialize a nested repository, reset, stash, overwrite, or commit unrelated user changes.
- Inspect the installed Xcode, active SDK, Swift, Git, Python 3, Homebrew, Ghidra, Claude Code, Codex CLI, and Copilot CLI. Check `tmux`, `rg`, `jq`, and `gh` if the workflow needs them. Reuse existing tools. Verify current installation instructions before installing missing tools. Ask before installing system-wide software or changing the active Xcode selection.
- Inspect available Apple Development signing identities and existing helper signing settings. Do not export private keys or change the existing identity. Verify whether the new helper requires a separate Bluetooth grant.
- Run `python3 -I tools/firmware_map.py` and `python3 -I tools/firmware_map_graph.py` from the repository root. Preserve existing research and record any failures. Do not change research facts merely to make a check pass.
- Verify the installed Copilot CLI supports explicit model selection, non-interactive prompts, and credit limits. Inspect `copilot --help` and the installed version's documentation. Use current official documentation if necessary. Do not assume that a model ID or flag is available. Do not spend credits just to check whether a model is available.

### 0.2. Shared instructions and agent responsibilities

Update the existing root `AGENTS.md` with the durable coordination and budget rules below. Merge them into the existing instructions without deleting research, application, or hardware requirements. Preserve the existing `CLAUDE.md` and its hooks. Make Claude Code import `AGENTS.md` if its current configuration does not already do so. Create or update `.github/copilot-instructions.md` with concise Copilot-specific instructions. Inspect nested instructions and resolve contradictions explicitly. Do not assume one instruction file automatically overrides another.

- Codex coordinates application architecture, native graph implementation, integration, and complex development. It may also conduct firmware research.
- Claude Code concentrates on firmware tracing, interpretation, experiment planning, and maintaining the research records. It may also develop application code.
- Copilot concentrates on bounded implementation, mechanical research, tests, and independent review. It may conduct deeper research when assigned and when its budget permits. Prefer low-cost Copilot work for bulk Ghidra exports, address and cross-reference tables, parser fixtures, response decoding, snapshot comparison, build diagnosis, and focused code review.
- Preserve the existing Claude `mechanical` subagent workflow. Explicitly permit an approved, credit-limited Copilot worker as an alternative for suitable mechanical tasks. Do not launch both workers for the same task without a reason and approval. The coordinating agent verifies all results and retains responsibility for interpretation and acceptance of new research facts.
- All agents must use the existing evidence conventions, stable IDs, validation tools, and hardware safety rules. Delegated workers submit proposed findings with source locations. The assigned research integrator publishes sourced findings through the project memory API.
- No agent may claim that another agent completed or approved work without evidence. Do not launch recursive agent chains. No application runtime code may invoke an AI provider. Development-only delegation is separate from the application's local research interface.

### 0.3. Git worktrees and shared resources

Use the existing repository as the integration repository. Create separate Git worktrees for Claude Code, Codex, and Copilot, using `agents/claude`, `agents/codex`, and `agents/copilot` if these names are available. Reuse compatible existing worktrees rather than creating duplicates. Derive paths from the actual repository root. Place the worktrees outside that root, for example in a sibling directory named `<repository>-worktrees`.

- Establish a reviewed, committed baseline before creating worktrees. Do not silently commit existing user changes. If necessary, ask the user to approve the baseline or continue in the current checkout until it exists.
- Preserve large firmware images, captures, and Ghidra projects. Determine whether each asset is tracked, ignored, or outside Git. Worktrees share Git history, not uncommitted files. Document how each worktree accesses required research assets without unnecessary copies. Do not delete or move assets without approval. Do not allow concurrent modification of a shared Ghidra project.
- Make task boundaries explicit. Assign file ownership for each active task. Agents must check their branch, status, and assigned paths before editing. Use separate branches or worktrees for concurrent edits. Do not force checkout, reset, or merge another agent's changes.
- Preserve evidence and stable IDs through the shared SQLite project memory API. Keep imported Markdown frozen.
- Review commits and test results before integrating them. Never automatically merge a worker branch. Refresh a worktree from the reviewed integration branch before assigning a dependent task. Do not pretend that commits or local edits appear instantly in other worktrees.
- Maintain one hardware session owner across every worktree. Until the new backend works, coordinate use of the existing signed helper and `aux_guard` manually. Do not start a competing BLE process, change guard state, or perform hardware writes during environment setup. The new backend must serialize hardware access for all agents.

### 0.4. Copilot Pro budget and delegation policy

The user has a total allowance of 1,500 GitHub AI credits per month across Copilot surfaces. Treat this as a shared spending limit, not an allowance per agent or per CLI invocation. The user must retain control of that allowance. Do not assume that all 1,500 credits remain available.

Use a provisional project allocation of 450 credits for focused implementation, 300 for independent review, 300 for mechanical work and tests, 150 for debugging, and 300 reserved for exceptional tasks. This is a planning allocation, not a claim about remaining credits. The user may change it. Never spend the reserve without approval.

- Default to an available, inexpensive coding model. Evaluate GPT-6 Luna or MAI Code 2 Flash if available and economical. Use the model identifier reported by the installed CLI. Do not use automatic model selection or silently substitute a more expensive model. Verify current model pricing and availability before configuring the default. Keep the chosen model configurable by the user rather than hardcoding an unverified ID.
- Use a soft limit of 30 AI credits for a routine delegated CLI response. A larger limit (50 for complex implementation, 75 for difficult debugging, or at most 100 for exceptional research) requires explicit user approval. These are ceilings, not fixed charges. Verify the current minimum and semantics. GitHub documents `--max-ai-credits` as a soft limit, so usage may exceed it. It is not a hard monthly or session-wide spending guarantee.
- Use one bounded non-interactive prompt per approved worker invocation. Do not enable Autopilot, automatic retries, parallel worker launches, or nested AI delegation. Stop when the task is complete or when blocked. Do not start another invocation without a fresh budget check and authorization.
- Give the worker exact inputs, relevant file ranges, permitted edits, output locations, validation commands, and acceptance criteria. Tell it which parts of the repository it must not inspect. Use targeted searches before reading large files. Do not require a mechanical worker to read the entire firmware map, log, or disassembly. It must still follow applicable project instructions.
- Prefer deterministic scripts and existing tools for mechanical operations that require no AI judgment. Do not spend model credits to run a command whose result the coordinating agent can inspect directly.
- Grant only task-specific tool permissions. Never use `--allow-all`, `--allow-all-tools`, `--yolo`, or automatic approval as a workaround. If an operation requires approval, stop and report it. Copilot does not receive independent authorization to write to the headset.
- Do not launch a paid Copilot task during bootstrap. Obtain explicit user approval for actual credit consumption. Before approved work, check the user-provided or verified remaining monthly credits. Record the requested cap, model, task ID, timestamps, completion status, and actual credits when the CLI provides them. Track outstanding reservations conservatively. If actual usage is unavailable, mark it unknown and retain the reservation until reconciled. Do not invent a billing API or estimate actual usage from token counts alone. Do not expose authentication tokens in logs.
- Recommend that the user configure GitHub billing to prevent additional paid usage. The user must confirm this setting and remaining credits. A local ledger cannot see every desktop, CLI, or GitHub.com session and cannot guarantee an account-wide limit. Do not change billing settings or initiate purchases.

Official references for current CLI behavior: `https://docs.github.com/en/copilot/how-tos/copilot-cli/use-copilot-cli/set-session-limit`, `https://docs.github.com/en/copilot/reference/copilot-cli-reference/cli-command-reference`, and `https://docs.github.com/en/copilot/how-tos/copilot-cli/customize-copilot/add-custom-instructions`.

### 0.5. Create the environment tooling

Inspect existing naming conventions before adding files. Reuse equivalent scripts rather than duplicate them. Create and document the following project-local artifacts unless an existing equivalent fulfills the same requirements:

| Artifact | Required behavior |
| --- | --- |
| `DEVELOPMENT.md` | Exact verified setup, authentication, signing, workspace paths, worktree management, task handoffs, merge procedures, budget policy, and hardware ownership. |
| `scripts/setup-workspace.sh` | Repeatable prerequisite checks and worktree setup. Default to a check or dry-run mode. Require explicit execution for changes. Detect dirty trees, branch conflicts, missing dependencies, and missing research assets. Never delete or reset a worktree. |
| `scripts/copilot-worker.sh` | Run one approved bounded task in the assigned Copilot worktree. Verify the selected model and supported credit flag. Default to a 30-credit soft limit. Reject unapproved overrides and missing budget confirmation. Log the task and result. Fail safely if permissions or limits cannot be enforced. Do not grant unrestricted tools. |
| `scripts/launch-workspace.sh` | Create or attach to a `tmux` session with separate Claude, Codex, and Copilot windows rooted in their worktrees. Do not automatically send prompts or invoke paid AI sessions. Reuse an existing session safely. |
| `coordination/tasks/` | Versioned task templates and assignments with unique IDs, owner, baseline commit, exact paths, permitted changes, expected outputs, credit ceiling, acceptance tests, and hardware restrictions. |
| `coordination/results/` | Versioned reviewed result reports with commit IDs, evidence, test outcomes, limitations, and follow-up actions. |

Keep mutable task locks, active reservations, raw worker logs, and other live coordination state in one shared local directory outside the worktrees. Document its exact path, access permissions, and recovery procedure. Do not use three independent copies of a ledger or lock file. Use a reliable exclusive lock for budget reservations and hardware ownership, with a documented way to recover stale locks. A lock protects only participants that obey it. Do not claim it controls legacy tools or external desktop sessions unless verified. Keep credentials, sensitive logs, and device backups out of tracked files.

The coordinating agent may invoke the launcher for user-approved development tasks after setup. Use the actual Copilot command syntax discovered locally. A typical invocation is `copilot --model MODEL_ID --max-ai-credits 30 -p TASK_TEXT`; it is not a license to bypass tool approvals. The launcher must not interpret arbitrary task text as shell commands. Verify its argument handling with a fake CLI or dry-run tests, not a billable model call.

### 0.6. Bootstrap acceptance criteria

- Report installed tool versions, missing prerequisites, selected SDK, signing availability, actual repository and worktree paths, and map validation results.
- Confirm that all agent instructions are consistent and preserve existing project rules. Review the diff before committing. Never auto-commit unrelated research or user work.
- Verify script syntax, repeatability, safe failure on dirty worktrees, budget reservation handling, and task-path handling. Use fixtures or a fake CLI for tests. Do not start hardware experiments or spend Copilot credits during these checks.
- Report what remains for the user to authenticate, approve, or configure, including billing settings. Document how to launch each agent manually. Do not claim all three agents are active unless verified.
- Once the environment is ready, proceed with Sections 1–11 in the appropriate Codex worktree. If the current session cannot change its working directory, document the exact launch command and preserve completed bootstrap work. Do not build in an unassigned worktree. Continue safe independent work when a prerequisite blocks only one stage.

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

Use SQLite for research facts and history. On each GUI application launch, load a fresh snapshot of the map and validate it. No automatic refresh, file watcher, GUI map edits, or GUI writes to the research log. A restart loads changes made by the agents.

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

Provide a documented local agent interface, preferably a CLI with versioned JSON input/output backed by the same service. It must allow agents to inspect the loaded graph, look up canonical IDs and occurrences, retrieve observations, evidence and history, capture before/after snapshots, compare values, and request Ghidra navigation. Provide a controlled route for an agent to prepare and run explicitly authorized research operations. No automatic launch of Codex, Claude Code, or Copilot from the application or helper, and no agent-provider-specific runtime dependency. Approved development-only Copilot delegation under Section 0 is permitted. Do not expose arbitrary write access through the GUI or unrestricted IPC. The user will alert their active agent when a command or relationship requires research. Unknown commands remain disabled until that agent researches and validates them.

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

Publish each new discovery through project memory. Do not run exploratory writes simply to satisfy this milestone. Use agent-supervised research with explicit user approval when hardware writes are necessary.

## 11. Development stages and acceptance criteria

Work in small, testable stages. Keep the project buildable. Do not stop after creating a design document or mock UI.

0. **Development environment:** Complete the bootstrap and coordination requirements in Section 0. Verify the worktrees, instructions, scripts, and credit controls without spending Copilot credits or writing to the headset.
1. **Repository and model:** Inspect existing code. Establish the application target and data definitions. Import the real map, validate canonical IDs and links, and retain all subsystems. Add fixture tests against the actual map grammar.
2. **Native graph:** Implement system-wide canvas, automatic layout, independent coloring, focus menu, search, collapsing, cross-links, shared occurrences, context menus, Tab display, and undo/redo. Verify navigation with the real map and a large synthetic test graph. Synthetic data is for tests only.
3. **BLE helper:** Reuse protocol implementations. Sign and launch the helper on the target Mac. Validate persistent connection, automatic routing, stale state, fair sampling, and helper survival across GUI closure and reopening. No hardware writes required for this stage.
4. **Crusher controls:** Add verified observation bindings and staged controls. Implement Apply, range checks, backup and verification, failure handling, and explicit rollback. Use recorded fixtures or test doubles until user-authorized hardware tests are possible.
5. **Research tools:** Implement recording, charting, export, mapped snapshots, discrepancy comparison, Ghidra navigation, and documented local agent interface. Integrate the guard with disabled-by-default behavior and lifecycle tests.
6. **Validation and documentation:** Run builds, unit tests, and native UI smoke tests. Test control gestures against canvas pan, cycle handling, duplicate node consistency, focus at readable scale, keyboard handling, disconnects, target routing, malformed responses, partial writes, prohibited `E021` values, rollback, and guard conflicts. Run the existing map validator and generator when research changes. Provide a build/run script and document signing, helper registration, shutdown, logs, and recovery.

Add a concise README for the new application. Include exact build and launch commands after verifying them. Document the control schema, agent API, helper lifecycle, supported firmware versions, all known unsupported operations, and how a new research discovery becomes a validated binding after a restart.

Do not claim that the application replaces every official control when unsupported controls remain. At the end of each stage, report what is implemented, tests actually run, whether the target Mac and headset were available, and any limitations or assumptions. Continue with safe implementation when hardware is unavailable, but do not claim live verification from static analysis or test fixtures.
