#!/bin/zsh
# Master route records over BLE (relayed READ_ADDRESS only). Record i = 0x042479B8 + i*0x44:
# +0x24 state, +0x25..+0x34 pending-op queue, +0x35 queue count. Also mic flag, seen bits, guard, votes.
source ${0:A:h}/common.sh "$@"
# ADDRS (space-separated) overrides the default list below.
A=(0x04247728 0x04247C2C 0x042479A4 0x0420F4D8 0x042479DC 0x042479EC 0x04247A20 0x04247A24 0x04247A30 0x04247A64 0x04247A74 0x04247AA8 0x04247AB8 0x04247AEC 0x04247AF0 0x04247AFC 0x04247B30)
[[ -n $ADDRS ]] && A=(${=ADDRS})
args=(); for a in $A; do args+=(--addr $a); done
wait_start; echo "master start $(date '+%H:%M:%S.%3N' 2>/dev/null || date '+%H:%M:%S')"
open -W -n -g --stdout $out/master.jsonl --stderr $out/master.err -a $app --args plyr_watch $args --duration $secs
