# Crusher dial path (Master and Slave v1.0.0.35)

The bass dial is read on the Slave chip. The Slave sends the level to the Master, and the Master writes it to the bass driver chip `0x11`. This folder holds the static trace of that path. Facts are recorded in `STREAM.md` lines 313-322 and in `FIRMWARE_MAP.md`, subsystem "Crusher bass driver".

## Evidence files

- `static/slave-dial.txt`: Slave listings of the poll, the sender, the init, and the event post.
- `static/master-crusher.txt`: Master listings of the event case, the level setter, the gate setter, and the RACE cases, plus a direct-caller scan.
- `static/literal-pool-hits.txt`: literal-pool loads of the Crusher RAM addresses (from `scripts/literal_scan.py`).
- `scripts/thumb_dis.py <image> <base> <start> <end>`: a Thumb-2 listing at runtime addresses. It uses Homebrew LLVM (`/opt/homebrew/opt/llvm/bin`) and prints each literal word that an `ldr` loads.
- `scripts/bl_scan.py <image> <base> <target>...`: finds `bl`, `b.w` and `blx` instructions that reach each target, plus 4-byte pointers to `target | 1`.
- `ghidra/Crusher-35.gpr`: Ghidra 12.2 project with both images. REA (its Ghidra provider) was used for the listings in this trace.

Address mapping: Master runtime = file offset + `0x0806B000`. Slave runtime = file offset + `0x08015000`.

## Path, step by step

1. The Slave timer "ADC_WHEEL" runs `0x0814D278` every 50 ticks (50 ms if the tick is 1 ms; tick length not checked).
2. `0x0814D278` reads ADC channel 6 (the wiper) and channel 0 (the reference). It smooths each one as `v = (3 * v + sample) / 4`. Channel 6 goes to `0x14235EE4`, and channel 0 goes to `0x14235EE8`.
3. The position is `100 * ch6 / ch0`, truncated. It is 0 when either channel is near zero, and 100 when ch6 > ch0. It is stored in byte `0x142028C0`.
4. The level byte `0x142028C1` changes only when the position leaves level +/- 4. The new level is the position rounded to the nearest 5.
5. On a level change, `0x0814D234` sends `{u32 level, u8 notify = 1}` as module 1, event `0x89`. The message goes as chip-to-chip packet `0x110F` (`0x081430EE` -> `0x080F8038`).
6. On the Master, the dispatcher `0x0824A870` handles group 1, event `0x89` at `0x0824AE66`. The Slave message arriving here is inferred from the matching numbers and payload. The Master receive path of `0x110F` was not traced.
7. If the gate byte `0x0420F4A0` is nonzero, the case calls the setter `0x0824CC5C(level)`. If notify is nonzero, it sends a `2CD0` notify `{0, level}` (probably to the app).
8. The setter writes target `0x0420F4B1`. If target - current > 49 and the target is higher, the `CRUSHER_VOL` timer ramps current upward. Otherwise current = target, and `0x0824D104` writes the gain at once.
9. `0x0824D104` clamps the level to 100. It writes `0x80` for levels 0-4, or else table entry `min((level - 4) / 5, 19)`. It writes that byte to chip `0x11` regs `0x2C` and `0x2D`.
10. The setter then echoes the target to the Slave as module `0x23`, event `0x0F`. What the Slave does with it is open.

## Other ways into the same path

- RACE `2CD0` posts the same group 1 event `0x89` with notify 0. So the app and the dial share one path.
- RACE `0x0003` sub 1 calls the setter directly with min(value, 100).
- The gate is set by RACE `2CD2`, RACE `0x0003` sub 2, and the dispatcher case `0x0824A658` (`0x2CD2`). Gate 0 forces level 0, and the dial is then ignored. Gate 1 does not restore a level.
- RACE `0x0003` sub 4 writes the 20-byte gain table to NVKEY `0xF5FD`. That makes it a firmware write, so it is not part of any test here.

## What this predicts for the 0% / 100% A/B runs

- 100 -> 0: the dial passes through steps of 5, so several sends are likely during one motion. Each fall applies at once, with no ramp. The final write is `0x80` to regs `0x2C` and `0x2D`.
- 0 -> 100: steps come in as the dial moves. Only a single jump of 50 or more ramps. With fast motion the Slave may send fewer, larger steps, so a ramp is possible. With slow motion each step is 5, and none ramps.
- The Master level reads `00 00` at 0 and `64 64` at 100 (seen before, STREAM 225 and 227). The Slave filter needs a few polls to settle, so the last step can lag the knob by about 4 polls (inferred from the 3/4 weight).

## Live result: `crusher-ab-1` (2026-11-28, STREAM 323-327)

Data: `audio-route/mic-plug/live/crusher-ab-1/`, settings `audio-route/mic-plug/sync/crusher_ab.env`. The run was read-only.

- 100 -> 0: the Master read 95, 40, then 0, with current = target at every read. So each fall applied at once, as predicted.
- 0 -> 100: the Master read 55, then 95, with current = target at every read. The largest step between Slave reads was 25, so no ramp was expected or seen. The ramp path is still untested.
- End state: the dial at its physical maximum left position 99 and level 95, not 100, for at least 10 s. The dead band holds 95 until the position reads 100. So a by-ear test at "100" must read the level first, because level 95 uses gain table entry 18, not 19.
- `0x142028BD` is not a same-moment copy of the Slave level. Its writer is open.

## Live result: `crusher-ab-2` (2026-11-28, STREAM 329-330)

Data: `audio-route/mic-plug/live/crusher-ab-2/` (`plays.txt` holds the play times). Source: Mac over Bluetooth at volume 100%. Test file: `scripts/make_bass_test.py` (six 60 Hz pulses, then 440 Hz).

- At level 95 (the dial at its maximum) the user counted six bass pulses and the 440 Hz tone.
- At level 0 the user also counted six bass pulses and the tone, but felt no haptic.
- So chip `0x11` drives only the felt (haptic) bass. The audible bass plays through the speakers at any dial level, and level 0 (`0x80`) stops the haptic.

## Live result: `crusher-ab-3` (2026-11-28, STREAM 331-332)

Data: `audio-route/mic-plug/live/crusher-ab-3/`, settings `audio-route/mic-plug/sync/crusher_ab3.env`. Source: Mac "External Headphones" over the aux cable at volume 100%, mix ratio 10, aux path on (`05 01 1E 01`).

- At level 100 the user counted six bass pulses and the tone, with the haptic present.
- At level 0 the user counted six bass pulses and the tone, with no haptic.
- No gate, mix, aux path, vote or gain word changed during the run.
- So the dial controls the haptic over aux exactly as over Bluetooth. No source gate shows up for these two sources, which agrees with the static trace. Dongle and USB sources are untested.
