"""Advise on large tool results without logging payloads or blocking commands."""
import json
import sys

BUDGET_BYTES = 16 * 1024
SESSION_GUIDANCE = (
    "Start with the task's exact files and evidence ranges. Keep raw captures and build output "
    "on disk; use scripts/report-command.sh for noisy commands. Load a short task handoff for "
    "resumed work. Preserve research evidence and record only new findings or corrections."
)


def advisory(event):
    name = event.get("hook_event_name")
    if name == "SessionStart":
        message = SESSION_GUIDANCE
    elif name == "PostToolUse":
        result = event.get("tool_response")
        size = len(json.dumps(result, ensure_ascii=False).encode("utf-8"))
        if size <= BUDGET_BYTES:
            return None
        message = (
            f"Tool output was {size // 1024} KiB. Narrow the next read to the relevant time, "
            "addresses, errors, or line range. Save full output locally with scripts/report-command.sh."
        )
    else:
        return None
    return {"hookSpecificOutput": {"hookEventName": name, "additionalContext": message}}


if __name__ == "__main__":
    try:
        result = advisory(json.load(sys.stdin))
        if result:
            print(json.dumps(result))
    except (ValueError, TypeError, AttributeError):
        pass
