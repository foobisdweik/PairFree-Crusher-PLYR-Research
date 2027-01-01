#!/usr/bin/env python3
"""Watch the PLYR 720 boom mic path and report what each plug, mute or call does. Read-only.

  mic_watch.py run NAME [--seconds 900] [--deep] [--note TEXT]   record, show changes live, then write the report
  mic_watch.py mark NAME TEXT                                    add a note to a running capture from another shell
  mic_watch.py stop NAME                                         end a running capture from another shell
  mic_watch.py report DIR                                        analyse a capture folder again (old ones work too)

In `run`, type a line and press Enter to note what you did or heard ("sound gone"). A single q stops.
Output: docs/research/crusher-plyr-720/audio-route/mic-plug/live/NAME/ (plyr.jsonl, mac.jsonl, marks.jsonl, report.md).

It sends only RAM reads (RACE 0x1680) and setting reads (RACE 2C83), through ble.sh and plyr_watch.
Close the other owner of the headset's control link first: Workbench, or "Connect to headset" in PLYR Link.
"""
import argparse
import json
from pathlib import Path
import select
import signal
import statistics
import subprocess
import sys
import tempfile
import time

ROOT = Path(__file__).resolve().parents[2]
LIVE = ROOT / "docs/research/crusher-plyr-720/audio-route/mic-plug/live"
WORKBENCH = "/Applications/PLYR Workbench.app/Contents/MacOS/plyr-workbench"
PLYR = "CRUSHER PLYR 720 XBOX"

# {key: [(byte offset, name)]}. Every address is a FIRMWARE_MAP.md node or a field documented under one.
# FAST is read in every cycle. The jack dip at a mic plug can last only 0.7 s (STREAM 339), so keep it short.
FAST = {
    "ram:04247728": [(0, "mic (Master)"), (1, "mic detect mode")],
    "slave:14235ED4": [(2, "mic (Slave)")],
    "slave:14235ED0": [(3, "mic button toggle")],                     # act:3E, probably mic mute
    "ram:04247684": [(2, "jack detect")],
    "ram:0420F43C": [(1, "AUX path"), (2, "AUX level"), (3, "AUX gate")],
    "ram:0420F4D8": [(0, "call vote"), (1, "dongle vote"), (2, "AUX vote")],
}
SLOW = {
    "ram:042479DC": [(0, "line_in state")],
    "ram:042479EC": [(1, "line_in queued ops")],
    "ram:04247A20": [(0, "line_out state"), (1, "line_out op slot")],   # the slot keeps its last op: 1 = start
    "ram:04247A30": [(1, "line_out queued ops"), (3, "line_out byte +0x37")],
    "ram:04247A64": [(0, "usb_in A state")],
    "ram:04247AA8": [(0, "usb_in B state")],
    "ram:04247AEC": [(0, "usb_out state")],
    "ram:042479A0": [(0, "AUX vote hold"), (1, "line_out block")],     # the mute key flips byte 0 (STREAM 344)
    "ram:0420F4C4": [(0, "output chip mask")],
    "ram:042479A4": [(2, "mic restart guard")],
    "ram:04247C1C": [(1, "dongle active")],
    "ram:04247C2C": [(3, "pin levels seen")],                         # sticky bits, high byte of 0x04247C2E
}
# The transmitter table has 16 entries of 0x54 bytes (downstream/transmitter-init.c). Byte 0 is the state, byte 1
# the DSP stream, and the word at +0xC starts with the scenario type and sub-id. Only entries 3 (line_in) and
# 4 (line_out) are identified, so an entry that opens during a call is a lead on the microphone stream.
TRANSMITTERS = 0x0423F72C
for i in range(16):
    SLOW[f"ram:{TRANSMITTERS + i * 0x54:08X}"] = [(0, f"stream entry {i} state"), (1, f"stream entry {i} DSP stream")]
# Entries 5 and 6 ran during a call in mic-path-1. A re-read shows only changes, so read their type directly.
for i in (5, 6):
    SLOW[f"ram:{TRANSMITTERS + i * 0x54 + 0xC:08X}"] = [(0, f"stream entry {i} type"), (1, f"stream entry {i} sub-id")]
CONFIG_WORDS = [TRANSMITTERS + i * 0x54 + 0xC for i in range(16) if i not in (5, 6)]
GETS = {"2C83:0C00": "mic volume", "2C83:0D00": "mic mute", "2C83:0600": "sidetone level", "2C83:0700": "sidetone"}
# --deep: ranges re-read after a change settles. Resource table: 25 slots of 0x38 bytes, first word of each.
DEEP = [(0x0423E790 + i * 0x38, 4) for i in range(25)] + [(0x0420F400, 0x100), (0x04247980, 0x40)]
SLOW_PER_CYCLE = 4
SETTLE = 12          # seconds of quiet before a re-read, because the second AUX cut comes 4-7 s after a plug
WINDOW = (-3.0, 12.0)  # a change this close to a mic edge is listed under it; polls can show it slightly early
STUCK = 15.0
MIC = ("mic (Master)", "mic (Slave)")
# Sound follows the route, not the jack or the vote. With AUX forced on it plays although the jack reads 0, and in
# mic-path-1 it kept playing while the mute key and a call changed the vote. So a cut means path 0 or line_in stopped.


def watch_args(seconds, stop, tee, deep=False):
    args = []
    for tier, prefix in ((FAST, ""), (SLOW, "slow-")):
        for key in tier:
            chip, address = key.split(":")
            args += [f"--{prefix}{'saddr' if chip == 'slave' else 'addr'}", "0x" + address]
    for get in GETS:
        args += ["--slow-get", get]
    for address, size in [(a, 4) for a in CONFIG_WORDS] + (DEEP if deep else []):
        args += ["--diff-block", f"0x{address:08X}:0x{size:X}"]
    for trigger in ("ram:04247728", "ram:0420F4D8", "ram:0423F", "slave:14235ED0"):
        args += ["--trigger", trigger]
    return args + ["--settle", str(SETTLE), "--slow-per-cycle", str(SLOW_PER_CYCLE), "--heartbeat", "5",
                   "--duration", str(seconds), "--stop-file", str(stop), "--tee", str(tee)]


def decode(key, value):
    """Named values in one reply. A GET reply for another setting id decodes to nothing."""
    data = bytes.fromhex(value)
    if key.startswith("get:"):
        get = key[4:]
        if get not in GETS or len(data) < 4 or data[0] != 0 or data[1:3] != bytes.fromhex(get[5:]):
            return {}
        return {GETS[get]: int.from_bytes(data[3:], "little", signed=len(data) > 4)}
    fields = FAST.get(key) or SLOW.get(key) or []
    return {name: data[offset] for offset, name in fields if offset < len(data)}


def read_lines(path):
    if not path.exists():
        return []
    rows = []
    for line in path.read_text(errors="replace").splitlines():
        try:
            row = json.loads(line)
        except ValueError:
            continue  # the last line of a live file can be half written
        if isinstance(row, dict):
            rows.append(row)
    return rows


def load(folder):
    """All streams on one clock. Captures made before "epoch" existed keep their own t, about 1 s apart."""
    streams = {}
    for name in ("plyr", "master", "slave", "mac"):
        rows = read_lines(folder / f"{name}.jsonl")
        if rows:
            streams[name] = (rows, next((r["epoch"] for r in rows if "epoch" in r), None))
    zero = next((e for n, (_, e) in streams.items() if n in ("plyr", "master") and e), None)
    out = []
    for name, (rows, epoch) in streams.items():
        shift = epoch - zero if epoch and zero else 0.0
        out += [dict(r, t=r["t"] + shift, stream=name) for r in rows if "t" in r]
    if zero:
        out += [{"stream": "marks", "t": m["epoch"] - zero, "text": m["text"]} for m in read_lines(folder / "marks.jsonl")]
    return sorted(out, key=lambda r: r["t"])


def mac_change(row):
    key = row["key"]
    if key in ("default_in", "default_out"):
        return f"Mac {'input' if key == 'default_in' else 'output'} device"
    if key in (f"dev[{PLYR}].{k}" for k in ("in_ch", "out_ch", "running", "alive")):
        return "Mac view of PLYR, " + key.rsplit(".", 1)[1]
    # Any other input counts too: a mic that reaches the AUX cable would appear as a new Mac input device.
    if key.startswith("dev[") and key.endswith(("].in_ch", "].in_volume", "].in_source")):
        return "Mac " + key[4:].replace("].in_", " input ").replace("input ch", "input channels")
    return None


def analyse(rows):
    """Turn raw rows into the timeline, AUX cuts, calls and problems. Live view and report both use this."""
    state, first, slow, changes, marks, words, gaps, problems = {}, {}, set(), [], [], [], [], []
    beats, errors, timeouts, ended = [], [], 0, False
    diff_from = None
    end = max((r["t"] for r in rows), default=0.0)
    for r in rows:
        kind, t, key = r.get("kind"), r["t"], r.get("key", "")
        if r["stream"] == "mac" and kind == "baseline" and r["state"].get(f"dev[{PLYR}].in_volume") == "0.00":
            problems.append((t, "Mac input muted", "The Mac's input volume for the headset was 0, so the Mac would not hear the mic."))
        if r["stream"] == "marks":
            marks.append((t, r["text"]))
        elif r["stream"] == "mac":
            name = mac_change(r) if kind == "change" else None
            if name:
                changes.append((t, name, r["from"], r["to"], ""))
        elif kind == "start":
            slow |= set(r.get("slow", []))
        elif kind in ("baseline", "change") and r.get("status", 0) == 0:
            for name, new in decode(key, r.get("value", r.get("to"))).items():
                old = state.get(name)
                state[name] = new
                if old is None:
                    first[name] = new
                elif old != new:
                    changes.append((t, name, old, new, "slow" if key in slow else ""))
        elif kind == "diff-start":
            diff_from = t
        elif kind == "block-diff":
            gaps.append((diff_from if diff_from is not None else t - r["read_s"], t))
            words += [(t, k, *v) for k, v in sorted(r["changed"].items())]
        elif kind == "alive":
            beats.append(r["slowest_cycle_s"])
        elif kind == "timeout":
            timeouts += 1
        elif kind == "error":
            errors.append((t, r["msg"]))
        elif kind == "end":
            ended = True
    changes.sort(key=lambda c: c[0])

    # A plug is one event, although the Slave and the Master each report it.
    edges = []
    for t, name, _, new, _ in changes:
        if name in MIC:
            if edges and edges[-1]["in"] == new and t - edges[-1]["t"] < 5:
                edges[-1]["seen"][name] = t
            else:
                edges.append({"t": t, "in": new, "seen": {name: t}})
    calls = spans(changes, first, lambda s: s.get("call vote") == 1)
    cuts = spans(changes, first, lambda s: s.get("AUX path") == 0 or s.get("line_in state", 4) not in (3, 4))
    for start, stop in spans(changes, first, lambda s: s.get("jack detect") == 0):
        edge = start is not None and next((e for e in reversed(edges) if WINDOW[0] <= start - e["t"] <= WINDOW[1]), None)
        if edge and not any(c[0] is not None and abs(c[0] - start) <= 3 for c in cuts):
            size = f"for about {stop - start:.1f} s" if stop is not None else "and did not see it again"
            problems.append((start, "Jack dip", f"The headset lost sight of the AUX cable close to a mic "
                             f"{'plug' if edge['in'] else 'unplug'} {size}, but no AUX cut was recorded."))
    for start, stop in cuts:
        if start is None:
            continue  # off since the start, so there was no cut to explain
        edge = next((e for e in reversed(edges) if WINDOW[0] <= start - e["t"] <= WINDOW[1]), None)
        call = next((c for c in calls if c[1] is not None and -2 <= start - c[1] <= 5), None)
        cause = (f"a mic {'plug' if edge['in'] else 'unplug'}" if edge else "the end of a call" if call else None)
        # The reads are not simultaneous, so the jack dip behind a cut can show just before or after it.
        lost = any(n == "jack detect" and new == 0 and -2 <= t - start <= 3 for t, n, _, new, _ in changes)
        jack = ("AUX cable detection was not recorded" if "jack detect" not in first
                else "The headset stopped detecting the AUX cable at about that time" if lost
                else "The headset did not report losing the AUX cable")
        length = (stop if stop is not None else end) - start
        if stop is None and length >= STUCK:
            problems.append((start, "AUX stayed off", f"AUX went off {near(cause)} and was still off {length:.0f} s later, "
                             f"at the last reading. {jack}."))
        elif cause:
            size = f"for about {length:.1f} s" if stop is not None else f"and had not returned {length:.1f} s later"
            problems.append((start, "AUX cut", f"AUX went off {near(cause)} {size}. {jack}."))
    both = all(n in first for n in MIC)
    for e in edges:
        # Compare the chips only if both were read, and only once the other chip had time to follow.
        if both and len(e["seen"]) == 1 and end - e["t"] > 5:
            problems.append((e["t"], "Chips disagree", f"Only the {next(iter(e['seen']))[5:-1]} chip reported this mic change."))
    for t, name, old, new, _ in changes:
        edge = next((e for e in edges if WINDOW[0] <= t - e["t"] <= WINDOW[1]), None)
        pressed = name == "mic mute" and any(n == "mic button toggle" and -8 <= u - t <= 1 for u, n, *_ in changes)
        if edge and name in GETS.values() and not pressed:
            problems.append((t, "Setting moved", f"{name} went {old} -> {new} near a mic {'plug' if edge['in'] else 'unplug'}."))
    for name in ("line_in queued ops", "line_out queued ops"):
        for start, stop in spans(changes, first, lambda s, n=name: s.get(n, 0) > 0):
            if (stop if stop is not None else end) - (start or 0) > STUCK:
                problems.append((start or 0, "Audio step stuck", f"{name} stayed above 0 for more than {STUCK:.0f} s."))
    for t, message in errors:
        problems.append((t, "Capture stopped", f"The watcher reported: {message}."))
    return {"first": first, "changes": changes, "edges": edges, "calls": calls, "cuts": cuts, "marks": sorted(marks),
            "words": words, "gaps": gaps, "problems": sorted(problems), "timeouts": timeouts, "end": end,
            "ended": ended, "cycle": statistics.median(beats) if beats else None, "slow": len(slow)}


def near(cause):
    return f"close to {cause}" if cause else "with no mic change or call near it"


def spans(changes, first, test):
    """[start, stop] while test holds. start None: already true at the first read. stop None: still true at the end."""
    now, out = dict(first), []
    if test(now):
        out.append([None, None])
    for t, name, _, new, _ in changes:
        now[name] = new
        if test(now) and (not out or out[-1][1] is not None):
            out.append([t, None])
        elif not test(now) and out and out[-1][1] is None:
            out[-1][1] = t
    return out


def report(name, a):
    late = a["cycle"] * (a["slow"] / SLOW_PER_CYCLE) if a["cycle"] and a["slow"] else None
    out = [f"# Boom mic capture {name}", "",
           "Live readings. A cause named here is a guess from timing until static evidence supports it.", "", "## Problems", ""]
    out += [f"- {t:.1f} s, **{kind}:** {text}" for t, kind, text in a["problems"]] or ["- None of the built-in checks fired."]
    out += ["", "## What followed each mic change", ""]
    if not a["edges"]:
        out += ["No plug or unplug was seen.", ""]
    for i, e in enumerate(a["edges"]):
        stop = a["edges"][i + 1]["t"] - 1 if i + 1 < len(a["edges"]) else float("inf")
        begin = a["edges"][i - 1]["t"] + WINDOW[1] if i else float("-inf")
        out += [f"### {e['t']:.1f} s: mic {'plugged in' if e['in'] else 'unplugged'}", "", "| Offset | Value | Change |", "|---|---|---|"]
        for t, n, old, new, tier in a["changes"]:
            if max(e["t"] + WINDOW[0], begin) <= t <= min(e["t"] + WINDOW[1], stop) or t in e["seen"].values():
                out.append(f"| {t - e['t']:+.1f} s | {n}{' (slow)' if tier else ''} | {old} -> {new} |")
        out.append("")
    out += ["## Calls", ""]
    out += [f"- {'start' if s is None else f'{s:.1f} s'} to {'end' if p is None else f'{p:.1f} s'}" for s, p in a["calls"]] \
        or ["- The headset did not open its call source."]
    out += ["", "## Changed memory words without a name yet", ""]
    out += [f"- {t:.1f} s: `{k}` `{old}` -> `{new}`" for t, k, old, new in a["words"]] or ["- None, or not recorded."]
    out += ["", "## Your notes", ""] + ([f"- {t:.1f} s: {text}" for t, text in a["marks"]] or ["- None."])
    out += ["", "## Full timeline", "", "| Time | Value | Change |", "|---|---|---|"]
    out += [f"| {t:.1f} s | {n}{' (slow)' if tier else ''} | {old} -> {new} |" for t, n, old, new, tier in a["changes"]]
    out += ["", "## Limits of this capture", ""]
    out.append(f"- One reading cycle took about {a['cycle']:.2f} s. A shorter change can be missed." if a["cycle"]
               else "- The cycle time was not recorded. Short changes can be missed.")
    if a["first"].get("jack detect") == 0 and a["first"].get("AUX path") == 1:
        out.append("- AUX was forced on at the start: the path was open although the headset did not detect the cable. "
                   "So jack detection probably could not cause cuts here, and a quiet result says nothing about automatic AUX.")
    if late:
        out.append(f"- Values marked slow are read in turns, so they can appear up to about {late:.0f} s late.")
    if a["gaps"]:
        out.append(f"- Nothing was watched during {len(a['gaps'])} memory re-reads, {sum(y - x for x, y in a['gaps']):.0f} s in total.")
    out.append(f"- Unanswered reads: {a['timeouts']}.")
    if not a["ended"]:
        out.append("- The capture did not end normally, so it may be incomplete.")
    missing = [n for fields in FAST.values() for _, n in fields if n not in a["first"]]
    if missing:
        out.append(f"- Never read: {', '.join(missing)}. The checks that need them did not run.")
    return "\n".join(out) + "\n"


def assert_link_free():
    """One owner of the control link at a time (AGENTS.md). The Workbench helper may run if it holds no headset."""
    for process in ("aux_guard", "plyr_watch", "CrusherBLE"):
        if subprocess.run(["pgrep", "-x", process], capture_output=True).returncode == 0:
            raise SystemExit(f"{process} is already using the headset. Stop it first.")
    if subprocess.run(["pgrep", "-x", "PLYRWorkbenchHelper"], capture_output=True).returncode != 0:
        return
    try:
        reply = subprocess.run([WORKBENCH, "status"], capture_output=True, text=True, timeout=10)
        connected = json.loads(reply.stdout)["result"]["connected"]
    except (OSError, subprocess.TimeoutExpired, ValueError, KeyError, TypeError):
        raise SystemExit("The Workbench helper is running, but it did not say if it holds the headset. "
                         "Choose Stop and Unregister Helper in Workbench, then try again.")
    if connected:
        raise SystemExit("Workbench holds the headset, directly or through PLYR Link. Disconnect it there first.")


def notify(text):
    subprocess.run(["osascript", "-e", f"display notification {json.dumps(text)} with title \"PLYR boom mic\" sound name \"Ping\""],
                   capture_output=True)


def add_mark(folder, text):
    with (folder / "marks.jsonl").open("a") as file:
        file.write(json.dumps({"epoch": time.time(), "text": text}) + "\n")


def write_report(folder):
    a = analyse(load(folder))
    (folder / "report.md").write_text(report(folder.name, a))
    return a


def run(args):
    folder = LIVE / args.name
    if folder.exists():
        raise SystemExit(f"{folder} exists. Choose a new name, so an old capture is never overwritten.")
    assert_link_free()
    with tempfile.TemporaryDirectory() as build:
        mac_tool = Path(build) / "mac_audio_watch"
        subprocess.run(["swiftc", "-O", "-o", str(mac_tool), str(ROOT / "tools/crusherble/tools/mac_audio_watch.swift")], check=True)
        folder.mkdir(parents=True)
        stop = folder / "STOP"
        (folder / "run.json").write_text(json.dumps({"note": args.note, "deep": args.deep, "started": time.time()}) + "\n")
        command = [str(ROOT / "tools/crusherble/ble.sh"), "plyr_watch",
                   *watch_args(args.seconds, stop, folder / "plyr.jsonl", args.deep)]
        with (folder / "mac.jsonl").open("w") as mac_out, (folder / "plyr.err").open("w") as err:
            mac = subprocess.Popen([str(mac_tool), "--duration", str(args.seconds + 200)], stdout=mac_out)
            # A new process group, so Ctrl-C reaches only this script and the watcher can still end cleanly.
            watch = subprocess.Popen(command, cwd=ROOT, stdout=subprocess.DEVNULL, stderr=err, start_new_session=True)
            signal.signal(signal.SIGTERM, lambda *_: stop.touch())
            try:
                follow(folder, watch, stop)
            finally:
                stop.touch()
                try:
                    watch.wait(timeout=60)
                finally:
                    mac.terminate()
                    mac.wait()
    a = write_report(folder)
    print(f"\n{len(a['edges'])} mic changes, {len(a['problems'])} problems. Report: {folder / 'report.md'}")
    if watch.returncode:
        raise SystemExit(f"The watcher ended with code {watch.returncode}: {(folder / 'plyr.err').read_text().strip()}")


def follow(folder, watch, stop):
    """Print new changes and problems once a second until the watcher ends."""
    shown, told, ready, typing = 0, set(), False, sys.stdin.isatty()
    while watch.poll() is None:
        try:
            if typing and select.select([sys.stdin], [], [], 1)[0]:
                text = sys.stdin.readline().strip()
                if text == "q":
                    stop.touch()
                elif text:
                    add_mark(folder, text)
            elif not typing:
                time.sleep(1)
        except KeyboardInterrupt:
            print("Stopping after the current read.")
            stop.touch()
        rows = load(folder)
        if not ready:
            wanted = {k for r in rows for k in r.get("addrs", [])}
            if wanted and wanted <= {r.get("key") for r in rows if r.get("kind") == "baseline"}:
                ready = True
                print("Every value has been read once. Start now.", flush=True)
                notify("Ready. Plug the boom mic in.")
        a = analyse(rows)
        # The streams arrive with small delays, so wait until a change is 2 s old before it is printed in order.
        settled = [c for c in a["changes"] if c[0] <= a["end"] - 2]
        for t, name, old, new, _ in settled[shown:]:
            print(f"{t:8.1f} s  {name}: {old} -> {new}", flush=True)
        shown = len(settled)
        for t, kind, text in a["problems"]:
            # A cut can still turn into a lasting loss, so tell each kind once per start time.
            if (round(t, 1), kind) not in told and (kind != "AUX cut" or a["end"] - t > STUCK):
                told.add((round(t, 1), kind))
                print(f"{t:8.1f} s  PROBLEM, {kind}: {text}", flush=True)
                if kind in ("AUX stayed off", "Capture stopped"):
                    notify(f"{kind} at {t:.0f} s")


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = parser.add_subparsers(dest="command", required=True)
    p = sub.add_parser("run")
    p.add_argument("name")
    p.add_argument("--seconds", type=int, default=900)
    p.add_argument("--deep", action="store_true", help="also re-read wider memory ranges after each change (about 7 s blind)")
    p.add_argument("--note", default="")
    p = sub.add_parser("mark")
    p.add_argument("name")
    p.add_argument("text")
    sub.add_parser("stop").add_argument("name")
    sub.add_parser("report").add_argument("folder", type=Path)
    args = parser.parse_args()
    if "name" in args and (not args.name or Path(args.name).name != args.name or args.name.startswith(".")):
        raise SystemExit("NAME must be a plain folder name.")
    if args.command == "run":
        run(args)
    elif args.command == "report":
        if not args.folder.is_dir():
            raise SystemExit(f"No capture folder at {args.folder}.")
        print(report(args.folder.resolve().name, analyse(load(args.folder))), end="")
    else:
        folder = LIVE / args.name
        if not folder.is_dir():
            raise SystemExit(f"No capture named {args.name}.")
        if args.command == "mark":
            add_mark(folder, args.text)
        else:
            (folder / "STOP").touch()


if __name__ == "__main__":
    main()
