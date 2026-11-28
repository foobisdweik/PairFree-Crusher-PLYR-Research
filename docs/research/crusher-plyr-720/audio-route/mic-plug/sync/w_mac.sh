#!/bin/zsh
# Mac Core Audio watcher (no headset traffic).
source ${0:A:h}/common.sh "$@"
bin=${TMPDIR:-/tmp}/maw.$$; swiftc -O -o $bin $root/tools/crusherble/tools/mac_audio_watch.swift 2>/dev/null
wait_start; echo "mac start $(date '+%H:%M:%S')"
$bin --duration $secs > $out/mac.jsonl; rm -f $bin
