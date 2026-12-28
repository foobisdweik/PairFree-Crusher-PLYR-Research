# Implementation plan

1. Validate the read-only SQLite graph snapshot at launch and index every canonical definition and documented edge. Keep executable bindings and viewport state outside the research records.
2. Present a SwiftUI window with an AppKit graph canvas, navigation, independent subsystem state, and a selection inspector. Target Apple Silicon and macOS 14.
3. Bundle a separately signed per-user launchd agent. Use two Mach XPC services for same-user inspection and code-signing-verified GUI operations. Register with Service Management. Initiate Bluetooth only on the user's Connect action. A helper restart keeps that choice until the user disconnects. Serialize all device traffic.
4. Bind the captured Crusher observations and AUX diagnostics. Only the Master intensity edit has a typed Apply path. Dynamic bass and gate remain read-only. Preserve the December 1 tuning discrepancy in the inspector.
5. Expose recording, snapshots and the versioned CLI. Offer a precise Ghidra descriptor when a compatible live navigation bridge cannot be verified. Keep the integrated AUX guard opt-in and preserve the current legacy service.
6. Test parser, graph, protocol and service fixtures, then install and smoke-test the signed bundle. The active legacy guard owns the BLE session. Service lifecycle tests can run without initiating Bluetooth.


## Canvas and version 1 coverage

The native SwiftUI window uses a subsystem sidebar, a central AppKit canvas, and a trailing inspector. NodeKit informed the visual treatment of glass nodes and curved wires. Its macOS 26 minimum exceeds the workbench’s macOS 14 target. SwiftFlow offers a SwiftUI editing canvas and custom nodes. The workbench keeps its AppKit renderer so the existing layout, canonical IDs, and cross-subsystem occurrences feed a single spatially indexed draw surface. The renderer uses cached translucent fills in settled detail views, switches to solid faces during gestures, batches geometry in the overview, and uses opaque faces with Reduce Transparency or Increase Contrast.

- **View → Focus Crusher Bass** opens the driver node. The 10 read bindings cover the Master getters, gate, level, boost, preset, and the Slave dial readings.
- **View → Focus AUX Route** opens jack detection. The nine AUX read bindings cover the live and saved path and mix, gate, gain, ULL active flag, arbiter votes, and MCU mask. The authoritative route, arbiter, boom-mic, and mix graph retains its documented links and evidence.
- Each subsystem’s color toggle works independently. The app opens in grayscale at system overview. The fixture renderer test exercises pan and zoom with 5,000 nodes at 2×, including light, dark, and Reduce Transparency.

[NodeKit](https://github.com/itspolly/NodeKit) · [SwiftFlow](https://github.com/aaurelions/SwiftFlow)

## Version 1.1 flowchart

The canvas lays out documented links from top to bottom, aligns forks and joins, and routes feedback back around their stages. Diamond labels summarize documented conditions in the map. Their branch labels link to the same canonical nodes in the inspector. Use **View → Focus Decision** to jump to one and **Color All Subsystems** to apply the full palette. Individual color toggles still work independently.

The native canvas draws opaque tinted faces with Reduce Transparency. It simplifies the scene while panning and zooming, then restores the shaded glass. Focus and selection have brief transitions, and Reduce Motion makes both immediate. Live observation changes can briefly emphasize their connected edges.

The system overview renders topology tiles and wires using Metal. The renderer uploads world-space geometry when layout or styling changes, and pan and zoom update the camera uniforms. AppKit draws subsystem headers and the detailed canvas, and provides the overview fallback when Metal is unavailable. Hypothesis wires remain dotted on both paths.

Use Command-F to focus map search, Option-Command-I to toggle the inspector, or double-click a node to center and magnify it. Resizing the canvas preserves the center of a manual view or refits the system overview.

## Crusher intensity and audio routing

The dial toolbar button opens **Crusher Intensity**. A verified Master session, open gate and matching getter, current and target levels are required. The slider and stepper stage one 0–100% edit. Undo, redo and discard affect local state. Apply rechecks the baseline, sends one volatile 2CD0, then checks the direct 2CD1 and relayed Master current, target and gate. An interrupted write is never replayed. A match establishes firmware state only.

Memory 127520 identifies the direct ATT Write Command and notification frames in four stock PacketLogger traces. Set `PLYR_CAPTURE_DIR="$HOME/Library/Logs/plyr-crusher-persistence"` when running `swift test --package-path workbench` to compare the fixtures against those original files. The RAM and route state transitions in the service tests use offline doubles.

**Audio Interface** in the window and the signed menu item controls one opt-in helper policy. It backs up existing F323 and F601 values before writes, checks the MMI callback and route gate, and verifies route changes against the path, AUX vote, line, stream and saved value. Memory 123273 documents the observed ON and OFF sequences. The helper connects independently of the audio selection after checking for a legacy owner. Forced modes interleave Master AUX path reads with graph observations. The UI reports successful scheduled path checks over ten seconds. A mismatch triggers full preflight. The helper also checks the route, mix and competing Mac outputs every three seconds plus BLE processing time. It mutes only recognized competing PLYR Core Audio outputs and tracks owned mutes by UID for release. Other hosts can still send audio. The guard checks again after each correction, waits through calls, and pauses after failed verification or repeated drift. Closing the window leaves enforcement running. Disconnecting stops enforcement and leaves saved values in place.

| Choice | Enforced policy | Limit |
| --- | --- | --- |
| Factory automatic | Follow jack state, release the freeze, restore the mix saved by the current helper when available, then stop | No factory reset. Previous helper sessions may require explicit backup restoration. |
| AUX | Request line-in, freeze the working route, hold mix 20 | Calls and the dongle have priority. Bluetooth may remain audible at 20. |
| Bluetooth | Turn AUX off, freeze it and hold mix 0 | Cannot force pairing or displace the linked dongle. |
| 2.4 GHz dongle | Turn AUX off, freeze it and hold mix 10 | Requires a dongle link. Bluetooth may mix. |
| Wired USB-C | Turn AUX off and keep it off, releasing a previous guard mix | Normal USB selection still depends on firmware flags and dongle status. No F600 override. |

Mix targets are policy choices. The arbiter priorities and mix limits are documented in FIRMWARE_MAP.md lines 21–34 and 541–550 and STREAM.md line 358. The normal USB selector is documented in memory 122307. None of these readings measures audible exclusivity.

### Switching owners

Keep the Android guard disabled while Workbench controls the route. The legacy Mac BLE LaunchAgent is separate from the menu display. The helper refuses to connect while that agent is installed or another CrusherBLE tool is active. When ready to switch, preserve the exact plist, then use the existing uninstall command from the repository root. This stops the legacy process and removes its login entry. The command does not clear saved headset settings.

```sh
mkdir -p "$HOME/Library/Application Support/PLYR Workbench" &&
cp -p "$HOME/Library/LaunchAgents/local.plyr.aux-guard.plist" "$HOME/Library/Application Support/PLYR Workbench/legacy-guard-$(date +%Y%m%d-%H%M%S).plist" &&
tools/crusherble/aux_guard_agent.sh uninstall
```

Connect in **Device → Connect Headset**, choose one interface and review the changes before Apply. Restore factory picking before switching back. To return to the older owner, disconnect Workbench, restore the backed-up plist to its original location and bootstrap that LaunchAgent. The menu item only communicates through signed XPC and never connects to the headset directly.

**BLE Only** in the Device menu and the menu bar item controls one helper setting, saved as `BLEOnly`. Both show the state the helper reports. When it is on, the helper opens the classic link if needed, scans for the Low Energy advertisement, verifies the headset over Low Energy and then closes classic. It checks every five seconds and closes a returning classic link up to three times per session. If the Low Energy session drops, classic opens again for discovery. Failed attempts back off to 64 seconds. Turning the setting off reopens classic.

Memory 128520 records the evidence on v1.0.0.35: a Low Energy session kept working for 60 seconds with classic down, but no advertisement was seen without classic. Memory 128522 tracks what is still open. Low Energy uses a separate macOS pairing and identifier. The audio choice carries over to the first verified session after a switch. A backup can only be rolled back in the mode that created it. `tools/crusherble/tools/le_test.swift` repeats the measurement.

With **BLE Only** on, the **Bluetooth** interface stays available because a phone can still play over its own link. Workbench and the menu bar item both say that this Mac has no Bluetooth sound output. When the user releases the Mac mutes while a muted output is missing, the helper saves that request and unmutes the output when it returns.

**AUX Gain +5 dB** in the Device menu and the menu bar item writes NVKEY `E021`. On sets all 101 entries to +500 on both chips. Off restores the shipped tables, -200 on the Master and -100 on the Slave. The headset stores the setting, and both controls show the tables that the helper read at the start of the session. No other `E021` value can be sent, and the +600 limit is checked again before each write. The helper backs up each table, reads it back, and stops after a failure.

The headset recalculates the line-in gain on a volume step and after a mix SET. On v1.0.0.35 both paths call `0x08247848` with the handle at `0x04247994` and the level at `0x0420F43E` (static evidence). The helper therefore sends the current mix value again, then reads the applied word `0x04211B98`. It reports the new gain as active only when that word matches. At mix 0, 10 or 20 the headset also plays its mix tone.
