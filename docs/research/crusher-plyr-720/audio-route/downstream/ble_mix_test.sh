#!/bin/zsh
# User-approved state change (2026-11-12): sets the game/chat mix ratio to 19 over BLE, pauses so the user can
# listen to aux, then restores ratio 20 (the value before the test). Reads the ratio and the line-in gain words
# before and after each SET. Replies go to live/mix-test-ble/<step>.json.
# The dongle must be unplugged: while the dongle link is up, the headset stops aux (STREAM 187-189).
cd "${0:A:h}" || exit 1
out=live/mix-test-ble; mkdir -p $out

reads() {  # $1 = step prefix
  swift query_ram.swift app-conf:000B > $out/$1-ratio.json;      echo "$1 ratio GET: exit $?"
  swift query_ram.swift 0x0420F35C   > $out/$1-ratio-byte.json; echo "$1 ratio byte: exit $?"
  swift query_ram.swift 0x0423F364   > $out/$1-gain.json;       echo "$1 line-in gain word: exit $?"
  swift query_ram.swift 0x0423F360   > $out/$1-gain-offset.json; echo "$1 line-in gain offset: exit $?"
  swift query_ram.swift 0x042479C8   > $out/$1-route-gains.json; echo "$1 line_in record gains: exit $?"
  swift query_ram.swift 0x0420F4D8   > $out/$1-votes.json;      echo "$1 source votes: exit $?"
}

reads 0-before
swift query_ram.swift raw:055a0500822c0b0013 > $out/1-set-19.json; echo "SET ratio 19: exit $?"
reads 1-at-19
echo; echo "Ratio is 19 now. Listen to aux, then press Return to restore ratio 20."; read -r
swift query_ram.swift raw:055a0500822c0b0014 > $out/2-set-20.json; echo "SET ratio 20 (restore): exit $?"
reads 2-at-20
