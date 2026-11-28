#!/bin/zsh
# Slave over BLE (direct READ_ADDRESS, no relay). 0x14235ED6 = mic flag copy written by module 0x23 event 10.
source ${0:A:h}/common.sh "$@"
wait_start; sleep 0.5; echo "slave start $(date '+%H:%M:%S')"
open -W -n -g --stdout $out/slave.jsonl --stderr $out/slave.err -a $app --args plyr_watch ${=${SADDRS:---saddr 0x14235ED4 --saddr 0x14235ED0}} --duration $secs
