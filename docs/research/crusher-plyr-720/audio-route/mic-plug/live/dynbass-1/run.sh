#!/bin/zsh
# Retry plyr_watch until the headset's BLE link is up, then watch read-only until the stop file appears.
cd "$(git -C "${0:A:h}" rev-parse --show-toplevel)" || exit 1
d=docs/research/crusher-plyr-720/audio-route/mic-plug/live/dynbass-1
args=(); for a in 0x0420F4B0 0x0420F4A0 0x04247C14 0x0420F35C 0x0420F43C 0x0420F4D8 0x0423F364 0x0423F35C; do args+=(--addr $a); done
for a in 0x14235EE4 0x14235EE8 0x142028C0 0x14202824; do args+=(--saddr $a); done
args+=(--get 2CD1 --get 2C83:0B00 --block 0x0420F4A0:0x80 --block 0x04247C00:0x40 --diff-block 0x0420F4A0:0x80 --diff-block 0x04247C00:0x40 --settle 2 --duration 1800 --stop-file $d/stop)
until [[ -e $d/stop ]]; do
  tools/crusherble/ble.sh plyr_watch $args > $d/watch.jsonl 2> $d/watch.err
  grep -q "no connected or advertising" $d/watch.jsonl || break
  sleep 3
done
