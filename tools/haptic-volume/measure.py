#!/usr/bin/env python3
"""Record and analyze the AUX haptic volume experiment."""
import argparse
from array import array
from functools import lru_cache
import json
import math
import os
from pathlib import Path
import queue
import re
import subprocess
import sys
import threading
import time

ROOT = Path(__file__).resolve().parents[2]
LEVEL, PRESET, MODE, GATE, RUN, DIGITAL, ANALOG = (
    "0420F4B0", "04247C34", "04247C50", "0420F4A0", "04247C14",
    "04211B84", "04211B98",
)
TABLE = tuple(f"{address:08X}" for address in range(0x04247C3C, 0x04247C50, 4))
ADDRESSES = (LEVEL, PRESET, MODE, GATE, RUN, DIGITAL, ANALOG, *TABLE)


def write_json(file, data):
    file.write(json.dumps(data, allow_nan=False) + "\n")
    file.flush()


def read_jsonl(path):
    with path.open() as file:
        return [json.loads(line) for line in file if line.strip()]


def assert_ble_idle():
    domain = f"gui/{os.getuid()}"
    for job in ("local.plyr.aux-guard", "local.plyr.workbench.helper"):
        if subprocess.run(["launchctl", "print", f"{domain}/{job}"],
                          capture_output=True).returncode == 0:
            raise SystemExit(f"Unload {job} through its normal controls before capture.")
    for process in ("aux_guard", "PLYRWorkbenchHelper", "plyr_watch", "CrusherBLE"):
        if subprocess.run(["pgrep", "-x", process], capture_output=True).returncode == 0:
            raise SystemExit(f"{process} is already running. Close it before capture.")


def capture(args):
    import sounddevice as sd

    if args.rate < args.tone * 8:
        raise SystemExit("Use a sample rate at least eight times the reference tone frequency.")
    sd.check_input_settings(device=args.device, channels=2, samplerate=args.rate, dtype="float32")
    assert_ble_idle()
    print("Use a fixed AUX route and a continuously playing, user-supplied steady reference tone.")
    print("Input 1 = mechanical vibration sensor. Input 2 = electrical playback reference.")
    print("Start at a normal listening level. Set each stage manually, then press Enter.")
    args.directory.mkdir(mode=0o700)
    directory = args.directory.resolve()
    stop_file = directory / "stop"
    ready_file = directory / "ready"
    metadata = {
        "rate_hz": args.rate, "tone_hz": args.tone, "route": "AUX",
        "device": str(sd.query_devices(args.device, "input")["name"]),
        "headset": args.headset, "peer": args.peer,
        "firmware": f"SG200X v{args.confirm_firmware} (operator confirmed)",
        "reference": args.reference, "boost": args.boost, "settle_s": args.settle,
        "created_unix_ns": time.time_ns(),
    }
    (directory / "metadata.json").write_text(json.dumps(metadata, indent=2) + "\n")
    blocks = queue.Queue(maxsize=128)

    def callback(data, frames, timing, status):
        offset = timing.inputBufferAdcTime - timing.currentTime
        stamp = time.monotonic_ns() + round(offset * 1e9)
        try:
            blocks.put_nowait((stamp, bytes(data), frames, str(status), offset))
        except queue.Full:
            raise sd.CallbackAbort

    command = [str(ROOT / "tools/crusherble/ble.sh"), "plyr_watch", "--samples",
               "--duration", "600", "--stop-file", str(stop_file), "--peer", args.peer,
               "--ready-file", str(ready_file)]
    for address in ADDRESSES:
        command.extend(("--addr", "0x" + address))

    with (directory / "input.f32le").open("wb") as raw, \
         (directory / "audio.jsonl").open("w") as audio, \
         (directory / "stages.jsonl").open("w") as markers, \
         (directory / "firmware.jsonl").open("w") as firmware, \
         (directory / "firmware.stderr").open("w") as errors:
        def save_audio():
            frame = 0
            for stamp, data, count, status, offset in iter(blocks.get, None):
                raw.write(data)
                write_json(audio, dict(monotonic_ns=stamp, frame=frame, frames=count,
                                       status=status, adc_offset_s=offset))
                frame += count

        with sd.RawInputStream(device=args.device, channels=2, samplerate=args.rate,
                               dtype="float32", blocksize=1024, callback=callback) as stream:
            writer = threading.Thread(target=save_audio)
            writer.start()
            try:
                watch = subprocess.Popen(command, cwd=ROOT, stdout=firmware, stderr=errors)
                try:
                    deadline = time.monotonic() + 40
                    while not ready_file.exists():
                        if watch.poll() is not None or not stream.active or time.monotonic() >= deadline:
                            raise RuntimeError("No complete firmware cycle at startup. Check the raw logs.")
                        time.sleep(0.1)
                    for index, label in enumerate(args.labels, 1):
                        input(f"Stage {index}: set {label}, then press Enter to hold for {args.hold:g}s. ")
                        if watch.poll() is not None or not stream.active:
                            raise RuntimeError("Capture stopped early. Check the raw logs.")
                        start = time.monotonic_ns()
                        time.sleep(args.hold)
                        write_json(markers, dict(index=index, label=label, start_ns=start,
                                                 end_ns=time.monotonic_ns()))
                finally:
                    stop_file.touch()
                    code = watch.wait(timeout=155)
                    (directory / "firmware.exit").write_text(f"{code}\n")
            finally:
                stream.stop()
                while writer.is_alive():
                    try:
                        blocks.put(None, timeout=0.25)
                        break
                    except queue.Full:
                        continue
                writer.join()
    return analyze(directory)


def decode_cycle(cycle):
    words = {row["key"][4:]: bytes.fromhex(row["value"]) for row in cycle
             if row["status"] == 0 and row["key"].startswith("ram:")}
    if len(cycle) != len(ADDRESSES) or any(len(words.get(key, b"")) != 4 for key in ADDRESSES):
        return None
    current, target = words[LEVEL][:2]
    if current > 100 or target > 100:
        return None
    table = b"".join(words[key] for key in TABLE)
    return dict(current=current, target=target, boost_cache=words[MODE][0],
                preset_cache=words[PRESET][2], gate=words[GATE][0],
                run_flag=words[RUN][0], gain_table_hex=table.hex(),
                predicted_gain_code=128 if current <= 4 else table[(current - 4) // 5],
                aux_digital_word=int.from_bytes(words[DIGITAL], "little", signed=True),
                aux_analog_word=int.from_bytes(words[ANALOG], "little", signed=True))


@lru_cache(maxsize=8)
def tone_basis(rate, tone, count):
    phase = [2 * math.pi * tone * index / rate for index in range(count)]
    sine, cosine = [math.sin(p) for p in phase], [math.cos(p) for p in phase]
    mean_s, mean_c = sum(sine) / count, sum(cosine) / count
    sine = [x - mean_s for x in sine]
    cosine = [x - mean_c for x in cosine]
    ss, cc, sc = sum(x*x for x in sine), sum(x*x for x in cosine), sum(map(float.__mul__, sine, cosine))
    determinant = ss * cc - sc * sc
    return ([(cc*s - sc*c) / determinant for s, c in zip(sine, cosine)],
            [(ss*c - sc*s) / determinant for s, c in zip(sine, cosine)])


def analyze(directory):

    metadata = json.loads((directory / "metadata.json").read_text())
    rate, tone = metadata["rate_hz"], metadata["tone_hz"]
    audio = array("f")
    audio.frombytes((directory / "input.f32le").read_bytes())
    if sys.byteorder != "little":
        audio.byteswap()
    blocks = read_jsonl(directory / "audio.jsonl")
    firmware = read_jsonl(directory / "firmware.jsonl")
    cycles = {}
    for row in firmware:
        if row["kind"] == "sample":
            cycles.setdefault(row["cycle"], []).append(row)
    if not cycles:
        raise SystemExit("No timestamped firmware samples. Check firmware.stderr and the installed watcher.")
    report = []
    for stage in read_jsonl(directory / "stages.jsonl"):
        start = stage["start_ns"] + round(metadata["settle_s"] * 1e9)
        end = stage["end_ns"]
        # Fit within each ADC block, so host callback jitter cannot shift the tone phase.
        power, frames, clipped, invalid, peak = [0.0, 0.0], 0, False, False, 0.0
        previous_end = None
        for block in blocks:
            stamp, count = block["monotonic_ns"], block["frames"]
            block_end = stamp + round(count / rate * 1e9)
            if stamp < start or block_end > end:
                continue
            if previous_end is not None and abs(stamp - previous_end) > 5_000_000:
                invalid = True
            previous_end = block_end
            first = block["frame"] * 2
            samples = audio[first:first + count * 2]
            if (block["status"] or not -1 < block["adc_offset_s"] < 0
                    or count < 4 or len(samples) != count * 2 or not all(map(math.isfinite, samples))):
                invalid = True
                continue
            sine, cosine = tone_basis(rate, tone, count)
            for channel in range(2):
                signal = samples[channel::2]
                s = sum(value * weight for value, weight in zip(signal, sine))
                c = sum(value * weight for value, weight in zip(signal, cosine))
                power[channel] += count * (s*s + c*c) / 2
            peak = max(peak, max(map(abs, samples)))
            clipped |= peak >= 0.999
            frames += count
        readings = []
        for number, cycle in cycles.items():
            low = min(row["request_ns"] for row in cycle)
            high = max(row["monotonic_ns"] for row in cycle)
            if low >= start and high <= end:
                decoded = decode_cycle(cycle)
                if decoded:
                    readings.append(dict(cycle=number, start_ns=low, end_ns=high, **decoded))
        problems = []
        if frames < 0.9 * (end - start) * rate / 1e9 or invalid:
            problems.append("missing or discontinuous ADC samples")
        if clipped:
            problems.append("ADC clipping")
        if len(readings) < 2:
            problems.append("fewer than two complete firmware cycles")
        if any(row["kind"] in {"timeout", "write_error", "error"}
               and start <= row.get("monotonic_ns", 0) <= end for row in firmware):
            problems.append("firmware transport error")
        if any(r["boost_cache"] != metadata["boost"] for r in readings):
            problems.append("Boost cache differs from requested test condition")
        rms = [math.sqrt(p / frames) for p in power] if frames else (None, None)
        if not frames or rms[1] < 1e-5:
            problems.append("electrical reference tone missing or too weak")
        report.append(dict(**stage, analysis_start_ns=start, audio_frames=frames,
                           sensor_rms_fs=rms[0], reference_rms_fs=rms[1],
                           adc_peak_fs=peak, firmware=readings, problems=problems))
    if report and not report[0]["problems"]:
        for row in report:
            for channel in ("sensor", "reference"):
                key = f"{channel}_rms_fs"
                base, value = report[0][key], row[key]
                row[f"{channel}_db_vs_first"] = (
                    20 * math.log10(value / base) if not row["problems"] and base and value else None
                )
    (directory / "summary.json").write_text(json.dumps(report, indent=2, allow_nan=False) + "\n")
    for row in report:
        print(f'{row["index"]} {row["label"]}  sensor={row["sensor_rms_fs"]}  '
              f'reference={row["reference_rms_fs"]}  firmware cycles={len(row["firmware"])}  '
              + (", ".join(row["problems"]) or "usable"))
    return bool(not report or any(row["problems"] for row in report))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    sub = parser.add_subparsers(dest="command", required=True)
    sub.add_parser("devices")
    sub.add_parser("analyze").add_argument("directory", type=Path)
    run = sub.add_parser("capture")
    run.add_argument("directory", type=Path)
    run.add_argument("--device", type=int, required=True)
    run.add_argument("--peer", required=True, help="CoreBluetooth UUID or known prefix")
    run.add_argument("--headset", required=True, help="Headset identity for the run record")
    run.add_argument("--confirm-firmware", required=True, choices=["1.0.0.35"])
    run.add_argument("--reference", required=True, help="Signal and electrical tap description")
    run.add_argument("--boost", type=int, choices=[0, 1], required=True)
    run.add_argument("--tone", type=float, required=True)
    run.add_argument("--rate", type=int, default=48000)
    run.add_argument("--settle", type=float, default=3)
    run.add_argument("--hold", type=float, default=15)
    run.add_argument("--labels", nargs="+", required=True)
    args = parser.parse_args()
    if args.command == "devices":
        import sounddevice as sd
        print(sd.query_devices())
    elif args.command == "analyze":
        return analyze(args.directory)
    else:
        if not re.fullmatch(r"[0-9a-fA-F]{8}(?:-[0-9a-fA-F-]{1,27})?", args.peer):
            parser.error("Supply a CoreBluetooth UUID or at least its first eight hex digits.")
        if not (math.isfinite(args.tone) and 20 <= args.tone <= 200
                and 0 < args.settle <= 10 and args.settle + 8 <= args.hold <= 60
                and 3 <= len(args.labels) and len(args.labels) * args.hold <= 480):
            parser.error("Use a 20–200 Hz tone and at least three stages with eight usable seconds each.")
        return capture(args)


if __name__ == "__main__":
    raise SystemExit(main())
