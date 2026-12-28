# Measure Crusher vibration versus playback level

Use one PLYR 720 Xbox on SG200X v1.0.0.35, playing only over AUX. This procedure measures relative single-tone vibration with the cup held in a repeatable fixture. Repeat separately for Boost off and on.

## Setup

- Connect a cup-mounted analog accelerometer or calibrated vibration pickup to input 1 of a two-channel audio interface. Keep its mount, orientation, cup loading and input gain fixed. A contact pickup without calibration gives relative sensor voltage in dB, with results specific to that mounting. Avoid an airborne microphone.
- Connect a properly attenuated, high-impedance line-level reference from the AUX feed at the headset to input 2. Use the same tone in both playback channels so the reference represents the stimulus for the cup under test. Set the interface to capture both channels together with fixed gain and no processing. Verify both inputs have headroom.
- Use a steady user-supplied tone within the haptic band, such as 60 Hz. Start it manually and use normal listening levels. Keep Crusher level, preset, route and headset gain fixed within a run. Change source level at one point in the chain. For the phenomenon reported above 100% software volume, repeat with smaller source signal amplitude so the actual AUX level stays controlled.
- Close competing headset-control sessions, including the Mac or Android AUX guard, mobile control apps and the Workbench helper. Obtain the CoreBluetooth peer UUID from an existing capture or the signed discovery tool. Confirm model and firmware before capture. The recorder does not alter the audio or headset configuration.

## Capture

Run from the repository root. The signed `/Applications/CrusherBLE.app` must include the updated `plyr_watch`. For source checkouts, build it with `tools/crusherble/build.sh`.

```sh
uv venv "$HOME/.local/share/plyr-haptic/venv"
uv pip install --python "$HOME/.local/share/plyr-haptic/venv/bin/python" sounddevice==0.5.2
"$HOME/.local/share/plyr-haptic/venv/bin/python" tools/haptic-volume/measure.py devices
```

The capture environment is already installed on the research Mac. For subsequent runs, start by listing devices with the last command above. Choose the device number and replace the example peer, reference description, and run path. The output directory must be new and its parent must exist. Use an absolute path under the existing local research log directory if desired.

```sh
"$HOME/.local/share/plyr-haptic/venv/bin/python" tools/haptic-volume/measure.py capture ./haptic-boost-off \
  --device 2 --peer DEADBEEF --headset 'PLYR 720 Xbox' --confirm-firmware 1.0.0.35 \
  --reference '60 Hz, AUX input tap through line attenuator' --boost 0 --tone 60 \
  --labels low medium high low-repeat
```

Allow microphone/input access to the terminal if macOS prompts. After firmware and audio are ready, change the source level for each label, press Enter, then leave the setup alone for the hold. Default stages hold for 15 seconds and discard the first 3. The final low stage measures return to baseline. Repeat with `--boost 1` and a different directory. If a run is interrupted, raw input, audio timestamps, stage markers and watcher output remain on disk.

## Read the result

`summary.json` contains tone RMS as a fraction of ADC full scale, dB relative to stage one when that baseline passes the quality checks, and all complete firmware cycles wholly inside each stage's measurement window. The raw two-channel file is interleaved float32 little-endian. `audio.jsonl` maps frame ranges to ADC times estimated from the PortAudio callback clock pair and the host monotonic clock. `firmware.jsonl` holds host monotonic request and reply times, values, and status for each Master relay read. A cycle spans multiple serialized requests. This is stage alignment, with timing bounded by the ADC timestamp estimate and the observed BLE request/reply intervals. Evaluate steady-state windows, not sub-millisecond ordering.

Check that reference RMS increases as intended and that the final low reference and sensor levels return near baseline. Compare sensor RMS and telemetry across stages. The `predicted_gain_code` field gives the byte the firmware would select on a gain write using the sampled current level and table. The table can change before the next gain write. The `run_flag` field is the Master lifecycle byte at `0x04247C14`. The firmware can change that byte and driver register `0x45` independently. Both fields describe firmware state and leave the current driver register values and output unmeasured.

Check raw signal shape and upstream clipping independently of the ADC rail flag. Keep EQ controls idle during a run because the `2CD4` getter requests standby before reading the driver and requests run after the read attempt. A pickup measuring relative voltage requires calibration for acceleration units. See project memory records 127186, 127187 and 127199 for the firmware evidence.

To regenerate the summary:

```sh
"$HOME/.local/share/plyr-haptic/venv/bin/python" tools/haptic-volume/measure.py analyze ./haptic-boost-off
```
