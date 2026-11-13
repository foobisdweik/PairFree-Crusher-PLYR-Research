#!/bin/zsh
# Event-triggered run: every watcher starts now as its own process and runs until the coordinator
# sees the end event (or the timeout). The coordinator prompts the user with macOS notifications.
# Usage: ev_run.sh <run-name> <timeout-seconds>. Env: ADDRS (Master), SADDRS (Slave plyr_watch args), COORD (coordinator script in this folder, default ev_coord.py), MEXTRA (more Master plyr_watch args).
here=${0:A:h}; root=${here:h:h:h:h:h:h:h}; out=${here:h:h}/live/$1; tmo=${2:-1200}
mkdir -p $out; stop=$out/STOP; rm -f $stop
app=$root/tools/crusherble/build/CrusherBLE.app
A=(); for a in ${=ADDRS}; do A+=(--addr $a); done
open -W -n -g --stdout $out/master.jsonl --stderr $out/master.err -a $app --args plyr_watch $A ${=MEXTRA} --duration $tmo --stop-file $stop & p1=$!
sleep 0.5
open -W -n -g --stdout $out/slave.jsonl --stderr $out/slave.err -a $app --args plyr_watch ${=SADDRS} --duration $tmo --stop-file $stop & p2=$!
maw=${TMPDIR:-/tmp}/maw.$$; swiftc -O -o $maw $root/tools/crusherble/tools/mac_audio_watch.swift 2>/dev/null
$maw --duration $((tmo + 60)) > $out/mac.jsonl & p3=$!
/usr/bin/log stream --style compact --predicate '(process == "coreaudiod" OR process == "bluetoothd" OR process == "audioaccessoryd" OR process == "audiomxd") AND (eventMessage CONTAINS[c] "jack" OR eventMessage CONTAINS[c] "headphone" OR eventMessage CONTAINS[c] "route" OR eventMessage CONTAINS " SCO" OR eventMessage CONTAINS[c] "input")' > $out/syslog.txt 2>&1 & p4=$!
python3 -I $here/${COORD:-ev_coord.py} $out $tmo > $out/coord.txt 2>&1
touch $stop; kill $p3 $p4 2>/dev/null; wait $p1 $p2; rm -f $maw
wc -l $out/*.jsonl $out/syslog.txt; cat $out/coord.txt
