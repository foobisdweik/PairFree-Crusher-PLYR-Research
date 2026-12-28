#!/bin/bash
# Save full command output privately and print a bounded byte excerpt.
set -eu
if [[ $# -lt 2 || $1 != -- ]]; then
  echo "Usage: $0 -- command [arguments...]" >&2
  exit 64
fi
shift
umask 077
log=$(mktemp "${TMPDIR:-/tmp}/plyr-command.XXXXXX")
status=0
"$@" >"$log" 2>&1 || status=$?
printf 'Exit %s. Full output: %s\n' "$status" "$log"
bytes=$(wc -c <"$log")
if (( bytes <= 6000 )); then
  cat "$log"
else
  head -c 2000 "$log"
  printf '\n[... %s bytes omitted ...]\n' "$((bytes - 6000))"
  tail -c 4000 "$log"
  printf '\n'
fi
exit "$status"
