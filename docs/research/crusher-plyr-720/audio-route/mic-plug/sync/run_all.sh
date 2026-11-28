#!/bin/zsh
# Start the four watchers as separate processes that begin together at one macOS clock time.
# Usage: run_all.sh <run-name> <start HH:MM:SS> <seconds>. Output: ../live/<run-name>/
here=${0:A:h}; out=${here:h}/live/$1; mkdir -p $out
start=$(date -j -f '%H:%M:%S' "$2" +%s); secs=$3
for w in w_master w_slave w_mac w_log; do $here/$w.sh $start $secs $out > $out/$w.txt 2>&1 & done
wait; wc -l $out/*.jsonl $out/syslog.txt
