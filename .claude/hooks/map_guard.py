#!/usr/bin/env python3
"""Stop hook: block the end of a turn while STREAM.md is newer than FIRMWARE_MAP.md.

Every new fact goes to STREAM.md, so a newer STREAM.md means the map may be stale.
The hook fires once per stop attempt; stop_hook_active prevents an endless loop.
On any internal error it allows the stop.
"""
import json, os, sys

try:
    data = json.load(sys.stdin)
    if data.get("stop_hook_active"):
        sys.exit(0)
    root = os.environ.get("CLAUDE_PROJECT_DIR") or os.getcwd()
    stream = os.path.join(root, "STREAM.md")
    fmap = os.path.join(root, "FIRMWARE_MAP.md")
    if not os.path.exists(stream):
        sys.exit(0)
    if os.path.exists(fmap) and os.path.getmtime(fmap) >= os.path.getmtime(stream):
        # The map is current; also run the structure checker (tools/firmware_map.py):
        # dangling link ends, duplicate ids, STREAM refs past the end, missing tags, sync line.
        sys.path.insert(0, os.path.join(root, "tools"))
        import firmware_map
        from pathlib import Path
        problems = firmware_map.check(Path(root))
        if problems:
            print(json.dumps({"decision": "block", "reason":
                "FIRMWARE_MAP.md fails tools/firmware_map.py. Fix these, then finish:\n"
                + "\n".join(problems[:15])
                + (f"\n... and {len(problems) - 15} more" if len(problems) > 15 else "")}))
        sys.exit(0)
    print(json.dumps({"decision": "block", "reason":
        "STREAM.md is newer than FIRMWARE_MAP.md. Add each new link, memory address, "
        "and accepted value (type, range, default, seen) to FIRMWARE_MAP.md, following its "
        "Conventions section. If no new fact belongs in the map, update only its "
        "'Last synced with STREAM.md' line. Then finish."}))
except Exception:
    sys.exit(0)
