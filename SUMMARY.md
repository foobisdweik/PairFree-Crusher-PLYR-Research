# Crusher PLYR 720: project summary for a new engineer

This project studies the software inside one headset, the Skullcandy Crusher PLYR 720 Xbox.
It also builds Mac and phone tools that keep the headset's wired audio working.

State of this page: 2027-01-02, `main` at `d248654`. Dates are in Pacific time.
This page is an introduction, not a record of evidence. If it disagrees with the sources in [Where the facts live](#where-the-facts-live), the sources win.

## Read this first

Five facts prevent most mistakes:

1. **Never write a value above `600` to setting `E021`.** `E021` sets the analog gain of the wired input. `600` means +6.00 dB. The owner reports that higher values damage the headset. Old logs show writes of `800`. Those writes are history, not permission.
2. **Only one program may hold the headset's control connection.** Two programs compete for the link and can undo each other's settings.
3. **A "success" reply does not prove that a setting took effect.** Read the value back, then check the state that it should change.
4. **Every memory address belongs to one chip and one firmware version.** The headset has two main chips, and the same address means different things on each.
5. **Most of this repository is a different product.** It is a public fork of [PairFree](https://github.com/Omega-Destroyer/PairFree), an app for many earbud brands. The root `README.md` describes that app, not this project.

[AGENTS.md](AGENTS.md) holds the full rules for hardware writes. Read it before you send anything to a headset.

## Why the project exists

The headset can play sound from four sources: Bluetooth, a 2.4 GHz USB dongle, a USB-C cable and a 3.5 mm cable. This project calls the 3.5 mm input **AUX**.

AUX went silent in several situations while the cable was plugged in and the headset was powered on. The maker's apps gave no explanation. The project therefore read the firmware, watched the live headset memory, and found several separate causes.

| Symptom | Cause | Remedy |
| --- | --- | --- |
| AUX was always silent, even after a restart. | The saved game/chat mix was `0`. At `0`, the firmware sets the AUX gain to -100 dB. | Set the mix to 10 or more. At 10 to 20, this gain is 0 dB. |
| AUX cut out twice when the boom mic was plugged in or out. | The cable detection signal drops for about a second. The firmware then closes the AUX path. | Save `"0"` in setting `F323` while AUX works. The firmware then ignores the signal. This project calls that **freezing** the path. |
| AUX is silent after a restart with a frozen path. | At start-up, `"0"` in `F323` means "AUX off". | Send the AUX-on command, or write `"1"` and reseat the cable. |
| AUX is silent while the dongle is linked. | The firmware ranks the dongle above AUX. | Unlink the dongle. No setting that changes this ranking is known. |
| AUX stayed off after a Bluetooth call (seen in November). | Cable detection dropped about 1.5 seconds after the call closed. The reason is unknown. | Reseat the cable. |

The guard programs described below exist because these faults return. A guard watches the AUX state and repairs it.

## The hardware

| Part | Role |
| --- | --- |
| Master chip (AB1585) | Runs the AUX path, the mix, the bass driver and most settings. |
| Slave chip (AB1585) | Reads the Crusher dial. The Bluetooth LE control link ends here. |
| Dongle (AB1571D) | Carries 2.4 GHz audio. It is a USB device with ID `34F0:5320`. |
| Crusher bass driver | Drives the vibration that you feel. It is at I2C address `0x11`. Its part number is unknown. |
| Companion controller | A small chip at I2C address `0x58` that switches output pins. |

The documented firmware is `SG200X v1.0.0.35`, and the tested model reports `S6PXW-T964`. Confirm both before you rely on an address.

The firmware files use different base addresses. To get a runtime address, add the base to the offset in the decoded file:

| Image | Base |
| --- | --- |
| Master | `0x0806B000` |
| Slave | `0x08015000` |
| Dongle | `0x0804D000` |

## How a command reaches the headset

The commands use **RACE**, the chip maker's command format. The Mac normally sends them over Bluetooth LE.

1. The Mac finds the LE device named `BLE-CRUSHER PLYR 720`.
2. It subscribes to replies, then writes a RACE command.
3. The Slave chip receives the command, because the link ends there.
4. If the command is for the Master, it is wrapped in relay command `0x0D01`. The Slave forwards the inner command.
5. The headset first acknowledges the relay. The real answer arrives in a later message.

If you forget the relay, you can read the Slave's memory with a Master address. The reply looks valid, but its bytes mean something else.

| Command | Purpose | Effect |
| --- | --- | --- |
| `0x1680` | Read four bytes of memory | Read only |
| `0x0A0C` | Read a saved setting | Read only |
| `0x0A0D` | Write a whole saved setting | Survives a restart |
| `0x2C83` | Read a headset option, such as the mix | Read only |
| `0x2C82` | Change a headset option, such as the mix | The mix survives a restart |
| `0x2CD0` / `0x2CD1` | Set / read the Crusher bass level | Workbench treats the set command as temporary |

The firmware calls a saved setting an **NVKEY**. The map writes it as `nv:`, so `nv:E021` is setting `E021`. [The Bluetooth query notes](docs/research/crusher-plyr-720/bluetooth-query/README.md) contain worked examples of the frames.

## How AUX works

AUX sound needs every step in this chain:

1. **Detection.** The cable detection byte at `0x04247686` becomes 1. Some sources never trigger it, such as one tested headphone amplifier.
2. **Path.** The byte at `0x0420F43D` becomes 1, which means that the path is open.
3. **Priority.** Each active source sets a vote byte at `0x0420F4D8`. The lowest active position wins: 0 is probably a Bluetooth call, 1 is the dongle and 2 is AUX.
4. **Streams.** The firmware starts the audio streams for the wired input.
5. **Mix gain.** The game/chat mix, from 0 to 20, sets an offset. AUX is at 0 dB from 10 upward and silent at 0.
6. **Level gain.** Setting `E011` holds the digital gain for each volume level, and `E021` holds the analog gain.

The AUX-on command can open the path even when detection reads 0. This is called **forced AUX**. A linked dongle or an active call still has priority.

Two details mislead people:

- **The AUX vote does not show whether you can hear AUX.** Muting the mic clears the vote while AUX keeps playing.
- **A new `E021` value is not applied at once.** The headset applies it at the next volume step or mix command. The word at `0x04211B98` shows the gain in use.

At the shipped values, every `E021` entry is -200 (-2.00 dB) on the Master and -100 (-1.00 dB) on the Slave.

## How the Crusher bass works

1. The Slave measures the dial and converts it to a level from 0 to 100 in steps of 5.
2. It sends each change to the Master.
3. The Master looks up a gain byte and writes it to the bass driver.

The dial, the phone app and Workbench change the same level. At level 0 the vibration stops, but the speakers still play bass.

Bass Boost changes one register in the driver. The effect of that register inside the chip is unknown.

## The tools

| Tool | Location | Use |
| --- | --- | --- |
| **PLYR Workbench** | `workbench/` | A Mac app that shows the firmware map with live values. |
| Workbench helper | `workbench/Sources/WorkbenchHelper/` | A background program that owns the Bluetooth link and runs the AUX guard. |
| Menu bar item | `workbench/Sources/aux_status_bar/` | Shows and changes the helper's state. It never connects to the headset itself. |
| `plyr-workbench` | `workbench/Sources/WorkbenchCLI/` | Command line access to the map, status, history and snapshots. |
| CrusherBLE tools | `tools/crusherble/` | Small signed tools for research, run through `ble.sh`. |
| Boom mic watcher | `tools/crusherble/mic_watch.py` | Records mic, AUX and call state together. It sends no settings. |
| Older Mac guard | `tools/crusherble/tools/aux_guard.swift` | The guard used before Workbench. Workbench refuses to connect while its login agent is installed. |
| Phone guards | `ios/AuxGuard/`, `android/auxguard/` | Keep AUX working when the Mac is not nearby. |
| Research memory | `tools/memory.py` | Searches and records the findings. |

The Workbench code keeps five jobs in separate modules:

- `ResearchGraph` reads the map.
- `DeviceProtocol` builds and checks frames.
- `DeviceService` holds the rules for writes, backups and the guard.
- `WorkbenchIPC` connects the app to the helper.
- `WorkbenchApp` draws the window.

[Bindings.json](workbench/Sources/DeviceProtocol/Resources/Bindings.json) lists every value that Workbench may read and every control it may offer. On `main` it has 30 readings and 6 map controls. Only Crusher intensity can be applied. The other five are disabled, and the file gives the reason for each.

Three more settings are in the **Device** menu or the window:

- **Audio Interface** selects AUX, Bluetooth, dongle, USB-C or the factory behavior, and enforces that choice.
- **BLE Only** closes the normal Bluetooth link and keeps the LE control link. The Mac then has no Bluetooth sound output to the headset.
- **AUX Gain +5 dB** switches `E021` between +500 and the shipped values.

[The implementation notes](workbench/IMPLEMENTATION.md) explain each one in detail.

## Where the facts live

| Source | What it holds | May you edit it? |
| --- | --- | --- |
| Research database, `~/Library/Application Support/PLYRMemory/memory.sqlite3` | The current map, findings and open questions. This is the authority. | Only through `tools/memory.py` |
| [FIRMWARE_MAP.md](FIRMWARE_MAP.md) | The map as imported, last synced on 2026-12-06 | No, it is frozen |
| [STREAM.md](STREAM.md) | The dated research log, cited as "STREAM" plus a line number | No, it is frozen |
| [docs/research/crusher-plyr-720/](docs/research/crusher-plyr-720/README.md) | Captures, scripts and decompiled excerpts | Add new evidence |
| [AGENTS.md](AGENTS.md) | Project rules | With the owner's agreement |

**The database is not in Git.** It exists on the owner's Mac. On another machine, `tools/memory.py` builds a new one from the two frozen files, so it lacks every later finding. Ask the owner for a copy before you start new research.

Each fact in the map has a tag for its strength:

| Tag | Meaning |
| --- | --- |
| `[live]` | Read from the real headset |
| `[static]` | Read in the firmware file |
| `[inferred]` | Reasoned, but not observed |
| `[open]` | Not resolved |

Keep these apart. Code that could do something is not proof that the headset did it.

## Set up your machine

You need an Apple Silicon Mac for Workbench. [DEVELOPMENT.md](DEVELOPMENT.md) lists the exact tool versions in use, including Xcode 27.2. The offline Python checks also run on Linux.

**1. Check the clone.** These commands do not contact a headset:

```sh
python3 -I tools/firmware_map.py
python3 tools/test_mic_watch.py
PLYR_MEMORY_HOME="$(mktemp -d)" python3 -I tools/test_plyr_memory.py
```

The first command should print `ok: 122 elements, 126 links`.

**2. Test Workbench** on the Mac:

```sh
swift test --package-path workbench
```

With a new database, expect `testStagingUndoAndReconnectClearHistory` to fail. The controls need map entries `ram:0423B074` and `ram:0423D524`, which exist only in the owner's database. For the same reason, the app cannot load its controls.

**3. Build and install Workbench:**

```sh
script/build_and_run.sh --build-only
```

This replaces `/Applications/PLYR Workbench.app`. Without an Apple signing identity, the app opens the map but disables the helper, so it cannot reach the headset.

> **On the owner's Mac, do not install from `main`.** The installed app contains PLYR Link, which is not on `main`. Installing from `main` removes it.

**4. Explore the map:**

```sh
python3 -I tools/memory.py resume 'boom mic'
python3 -I tools/memory.py node nv:F323
python3 -I tools/memory.py open
```

You can also open `docs/research/crusher-plyr-720/map-view/firmware-map.html` in a browser.

Firmware images and Ghidra projects are not in Git, because they contain the maker's code. [The iOS and firmware findings](docs/research/crusher-plyr-720/IOS_FINDINGS.md) and the Bluetooth query notes say where the images came from and give their hashes.

GitHub's automatic checks do not build or test the Swift code. Run the Swift tests on a Mac before you ask for a review.

## Work with the headset safely

1. Find out which program holds the control link: Workbench, PLYR Link, a phone guard, the older Mac guard or a research tool.
2. Disconnect that program. Its AUX guard stops, so AUX may go silent.
3. Confirm the model and the firmware version.
4. Start with a read. Run research tools through `tools/crusherble/ble.sh`, which saves the request, the reply and any error.
5. Get the owner's explicit approval before a research write.
6. Before a lasting write, save the old bytes. Afterwards, read the value back on each chip.
7. If one chip fails, stop and report it. Do not retry in a loop or undo it silently.
8. Reconnect the program from step 1.

macOS blocks Bluetooth for programs without the right permission. That is why the research tools run inside the signed `CrusherBLE.app`.

## Current state

**On `main` and tried on the headset**

- Workbench reads live values and controls the audio interface.
- BLE Only can be turned on, and it survived one headset power cycle.
- The AUX gain switch works on both chips.
- The boom mic watcher made two recordings on 2027-01-01 with no read errors.

**On `main`, but not yet confirmed on the headset**

- Workbench has three boom mic readings: mic plugged in, mic muted and call mode active. They have not been read from the real headset through Workbench.

**Not on `main`**

- **PLYR Link** is an iPhone app that takes over the headset's Bluetooth link, so that Workbench can work through the phone. The owner says it seems to work as intended. Its code was uncommitted on the owner's Mac when last checked on 2027-01-01. It needs an update before it can pass on the "mic plugged in" and "mic muted" readings.
- The two boom mic recordings and the related firmware exports are also only on that Mac.

**What the boom mic recordings showed**

- Mic detection, mute and call mode worked.
- The mic reached the Mac over Bluetooth.
- With forced AUX, the AUX path stayed open during each mic plug, even when cable detection dropped for about 0.6 seconds.
- The Mac did not recognise a mic on the AUX cable. This does not prove that the headset sends none.

## Open questions

These points are unproven. Do not build on them as facts.

- **Which stream carries your voice in a Bluetooth call?** Two streams start during a call. They probably belong to the firmware module `mic_user_hfp_dual_chip`. Which one carries the voice is unknown.
- **What does the `line_out` stream do?** It may feed the AUX cable, or it may link the two chips. Neither idea is proven.
- **Why does the control link drop?** One overnight session counted 116 drops. The cause is unknown.
- **Does AUX return by itself after a call or a dongle session?** This needs a check with both the iPhone and the Android phone.
- **How does the boom mic behave with automatic AUX or the dongle?** Neither was tested with the watcher.
- **Why does Bluetooth stay audible at mix 20?** The firmware sets a Bluetooth gain to -100 dB there, but the sound continues.
- **Why does the joystick not change the volume normally during Bluetooth playback?** It works with AUX.
- **What do the bass driver's registers mean, and what are its safe limits?** The chip is not identified.

These BLE Only cases were listed as untested when the feature merged: turning it off again, headset sleep and long sessions.

The full list is at the end of `FIRMWARE_MAP.md`. Use `python3 -I tools/memory.py open` for the current one.

## How the project got here

| Date | Step |
| --- | --- |
| 2026-11-11 | Found that the saved mix of `0` silenced AUX ([pull request 1](https://github.com/foobisdweik/PairFree-Crusher-PLYR-Research/pull/1)). |
| 2026-11-28 | Traced the Crusher dial to the bass driver ([2](https://github.com/foobisdweik/PairFree-Crusher-PLYR-Research/pull/2)). |
| 2026-12-03 | Merged the fix for the boom mic cuts and set the `E021` limit ([3](https://github.com/foobisdweik/PairFree-Crusher-PLYR-Research/pull/3)). |
| 2026-12-27 | Merged Workbench, the research database, the phone guards and BLE Only ([6](https://github.com/foobisdweik/PairFree-Crusher-PLYR-Research/pull/6)). |
| 2026-12-28 | Merged the AUX gain switch ([7](https://github.com/foobisdweik/PairFree-Crusher-PLYR-Research/pull/7)). |
| 2027-01-01 | Merged the boom mic watcher ([8](https://github.com/foobisdweik/PairFree-Crusher-PLYR-Research/pull/8)). |
| 2027-01-02 | Merged the boom mic readings in Workbench ([9](https://github.com/foobisdweik/PairFree-Crusher-PLYR-Research/pull/9)). |

## Your first day

1. Read the hardware write rules in [AGENTS.md](AGENTS.md).
2. Run the offline checks above.
3. Look up `nv:F323` and `ram:0420F43C` in the map. Follow their links to see how the AUX path opens and closes.
4. Read [the implementation notes](workbench/IMPLEMENTATION.md), then `Bindings.json`.
5. Read [the memory guide](docs/PROJECT_MEMORY.md) before you record a finding.
6. Ask the owner for three things: a copy of the research database, the state of PLYR Link, and which program now controls the headset.
