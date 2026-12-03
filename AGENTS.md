# AGENTS.md — PLYR 720 firmware research and macOS workbench

## Scope and priorities

This repository researches the Skullcandy Crusher PLYR 720 Xbox and develops a native macOS firmware workbench. Codex, Claude Code, and Copilot may contribute to the research and implementation. Preserve existing research, tools, captures, and user changes. Do not assume that the attached research snapshot is current. Read the repository's current files before making changes.

`FIRMWARE_MAP.md` and `STREAM.md` are the authoritative research records. The application consumes them. It does not edit them. Keep executable device-control definitions, application state, and UI layout separate from research facts. A graph link does not authorize a hardware operation.

## Research workflow (required)

1. Read `FIRMWARE_MAP.md`, `STREAM.md`, `CLAUDE.md` if present, and relevant subsystem documentation before tracing or testing a path.
2. Record each new research fact in `STREAM.md` first. Append the evidence and the source or capture location. Distinguish observations, user reports, static analysis, and inferences.
3. Update `FIRMWARE_MAP.md` in the same turn when you discover a link, memory address, type, range, default, or observed value. Follow the map's Conventions section.
4. Preserve stable element IDs. Rename titles, not IDs. Retire an element with `status: retired`, rather than deleting it.
5. Use one fact per line. Preserve `[live]`, `[static]`, `[inferred]`, and `[open]` tags, including multiple tags and qualifiers when applicable. Do not promote an inference to an observation.
6. Put links in the Links section. Follow the existing `from -> to : what flows [tag] (source)` format. Both endpoints must have definitions. Preserve the cited STREAM line references.
7. Update the map's `Last synced with STREAM.md` line. Run the validator and regenerate the existing HTML graph after each map change:

```sh
python3 -I tools/firmware_map.py && python3 -I tools/firmware_map_graph.py
```

Do not edit generated HTML directly. The generated view is under `docs/research/crusher-plyr-720/map-view/`. Preserve `.claude/hooks/map_guard.py` and the existing Claude Code workflow. Codex must perform the same checks even if the Claude Stop hook does not run in its environment. Fix validation failures before reporting the work complete.

## Concurrent agent work

- Inspect `git status`, current diffs, and relevant files before editing. Never revert another agent's work or overwrite an unexpected change.
- Coordinate edits to the shared research records. Re-read them immediately before writing or assigning STREAM references. Avoid concurrent writes to the same files. If a conflict occurs, reconcile the evidence and references without discarding either agent's work.
- Use the `mechanical` Sonnet subagent for bulk Ghidra exports, address and cross-reference tables, diagram generation, and verifier runs when that subagent is available. Otherwise use an available equivalent or perform the mechanical work directly.
- Keep interpretation, hardware experiments, and acceptance of research facts under the main agent's control. Give delegated workers exact paths, commands, and expected outputs. Verify their results.
- Do not claim that another agent is running, available, or has approved anything unless verified.

## Hardware identity and evidence

The documented firmware is `SG200X v1.0.0.35` on the Master and Slave AB1585 chips, with a separate AB1571D dongle. Confirm the actual connected device and firmware before enabling a write. The map records distinct address bases and target-specific addresses. Never resolve an address or command without its chip target and transport context.

Historical readings are not current hardware readings. Keep requested, stored, predicted, and measured values distinct. A successful command reply does not prove that the device applied the value. A static relationship is not a live measurement. An unresolved link must remain unresolved.

## Bluetooth and local tools

The existing Claude agent shell cannot call CoreBluetooth directly because its bundle lacks the Bluetooth usage description required by macOS privacy controls. Use the signed helper for existing shell operations:

```sh
tools/crusherble/ble.sh <tool> [args]
```

Existing tools include `query_ram`, `dump_ram`, `query_state`, `monitor_state`, and Swift tools under `tools/crusherble/tools/`. Inspect their current implementation and arguments before use. Rebuild modified tools with `tools/crusherble/build.sh`. Preserve the existing signing identity and grants. Do not assume a new app automatically inherits those grants.

The new app must integrate the existing communication code into a signed native background helper and reuse verified protocol behavior. Keep one coordinated owner of the BLE session and write queue. Do not run legacy helpers concurrently if doing so would compete for the connection or change device state. Preserve legacy workflows until replacement and compatibility are verified.

## Hardware write rules (mandatory)

- Start with read-only inspection. Never use a write merely to discover whether an unknown command works.
- Only send supported, validated operations for the identified device, firmware, and target. Require explicit user approval for research writes. For normal app operations, a validated Apply action authorizes only the staged changes shown to the user.
- Enforce all ranges, data types, payload lengths, chip restrictions, and cross-field rules in the backend. UI limits are not sufficient. Reject unknown or unverified write encodings.
- For `E021`, enforce an absolute upper bound of `600` (+6.00 dB) on every signed 32-bit entry on either chip. The user reports that values above this limit cause damage. Never write `800` again, including through `aux_guard`, rollback, restored backups, imports, agent tools, or any other write path. Do not treat historical +800 writes as permission or as a safe default.
- Do not infer a safe lower bound, gain-table shape, register write range, or filter range from the storage type alone. Require documented validation for each operation.
- Before a persistent write, read and store the exact previous bytes, chip, firmware, key, length, and timestamp. Never create a missing NVKEY or change its length unless separately researched and explicitly authorized. Preserve unrelated bytes.
- Read back each supported write. Track each chip independently. Do not label a multi-chip operation atomic unless the protocol guarantees it. If a partial write fails, stop further writes and report the actual result. Do not silently roll back.
- Rollback is a separate, explicit operation. Revalidate restored values against current safety constraints. Verify the result and show any partial failures.
- Avoid blind retries, write loops, arbitrary RAM writes, firmware flashing, and unverified commands. Do not automatically replay pending writes after a connection loss.
- Treat `aux_guard` as an explicit, user-enabled exception to Apply-only writes. Its documented policy must obey the same backend validation, bounded retry limits, and target rules. Serialize its writes with user and agent operations. Expose conflicts rather than silently overwriting pending settings.
- Use normal listening levels for audio tests. Do not play test audio or change gain without the user's knowledge.

## Application requirements

- Build a separate Apple Silicon macOS application. Prefer Swift, SwiftUI, and AppKit, with Objective-C where useful. Native third-party libraries are acceptable. No web-based graph renderer, embedded browser graph, or required network service.
- Load a validated snapshot of the whole firmware map at application launch only. Do not watch the map, reload it automatically, or write research facts from the GUI. Relaunch to load a revised map.
- Preserve all canonical element IDs, links, evidence, and chip identities, including compound headings and identifiers not covered by the common prefixes. Import every subsystem, even if its nodes have no executable bindings.
- Use one zoomable, pannable system canvas containing automatically arranged subsystem graphs. Grey out all subsystems at launch. Each subsystem has an independent coloring toggle. Multiple subsystems may be colored at once. Retain context across subsystem boundaries.
- Use left-button drag on empty canvas space to pan. Preserve node-control interaction and text selection. Provide native `View` menu commands that focus each subsystem at a readable zoom and offer Fit Entire System.
- Keep repeated visual occurrences tied to one canonical node identity and mark them visibly. A node context menu must list other occurrences and center the viewport on a selected occurrence. Support collapsible groups, search by name/address/command/ID, upstream/downstream highlighting, and undo/redo.
- Source nodes stage controls. Dependency nodes report values and relationships without accepting direct value edits. Permit directed links from sources to dependencies and either direction between dependencies. Do not treat edge direction as an executable rule or trigger writes during propagation.
- Support boolean toggles, bounded numerical inputs, linked numerical inputs, EQ curve editing, and dropdowns. Only enable a control when its backend binding, valid ranges, and target are established. Show readable values by default and raw values while Tab is held. Preserve keyboard navigation and accessibility through a separate accessible raw-value action.
- Show human-readable names and relevant firmware addresses on nodes. Keep detailed evidence available through the agent backend rather than crowding the graph. Never invent an address for a conceptual node.
- Poll supported observations continuously while the workbench is open, at the maximum sustainable rate for the verified transport. Batch and deduplicate reads when supported. Measure the rate, serialize operations, and back off on errors. Do not poll unknown addresses merely because they appear in the map.
- Keep a persistent BLE session in a signed helper. Closing the UI leaves the helper running. Version one supports BLE only. Keep HID transport extensibility separate. Select the verified BLE path automatically for each chosen chip target.
- Display applicable requested, stored, predicted, and measured values separately. Preserve last observations with timestamps and stale status on disconnect. Animate graph links for observed changes without implying that an unobserved function or signal executed.
- Allow multi-node recording, timestamped histories, export, before/after snapshots, and predicted-versus-observed comparison. No simulation mode, raw command console, arbitrary memory inspector, automatic research-log generation, or GUI research editing.
- Require Apply for ordinary hardware writes. Distinguish volatile and persistent writes, back up persistent writes, and support explicit rollback. Undo/redo changes staged edits and UI state, not hardware automatically.
- Integrate `aux_guard` into the helper. It is disabled on first use. The user can enable or disable it only in the open application. Its enabled state survives UI closure while the helper continues running. On reopening, show the actual helper state. Do not silently enable it on a fresh helper start.
- Provide local agent-facing interfaces for inspection, snapshots, Ghidra navigation, and explicitly authorized research. No automatic invocation of agent sessions and no raw experimental commands from the GUI. Keep exact Ghidra program/image identity with the address. No forced dependency on a particular agent provider.
- First implement the Crusher bass driver. Import all other subsystems as read-only or unsupported until their bindings are established. Preserve future scope for HID and broader official-app replacement.

## Implementation and testing

Inspect the existing parser, generator, Swift tools, signing workflow, and project structure before choosing implementation details. Reuse verified behavior. Keep the application source in a separate directory or target without breaking existing research tooling. Keep graph rendering, graph models, device transport, operation validation, persistence, and agent interfaces separate.

Use a versioned, declarative control and observation schema keyed by stable map IDs. Keep the research map authoritative for facts. Keep a single source of truth for executable bindings. Validate these definitions on startup. Unrecognized or unvalidated operations must fail closed.

Test without connected hardware where possible using protocol fixtures, recorded captures, and test doubles. These are developer tests, not a user-facing simulation mode. Build and run the application on the actual target Mac before claiming runtime success. Include tests for parser integrity, duplicate occurrences, graph cycles, chip routing, read/write framing, bounds, stale values, backup and rollback, partial failures, helper lifecycle, and guard conflicts.

At the end of a task, report what changed, the evidence for new facts, tests actually run, hardware operations actually performed, failures, unresolved assumptions, and remaining work. Do not claim hardware verification from fixture tests or static analysis.
