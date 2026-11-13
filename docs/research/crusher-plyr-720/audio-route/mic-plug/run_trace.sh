#!/bin/zsh
# Read-only trace of the headset and the Mac while the user plugs in the PLYR boom mic.
# Usage: run_trace.sh <run-name> <headset-seconds>. Output: live/<run-name>/
#   plyr.jsonl  headset over BLE (tools/crusherble plyr_watch): RAM words + GETs polled, unsolicited frames, RAM block start/end
#   mac.jsonl   Core Audio devices, data sources, jack flags, default devices (mac_audio_watch)
#   syslog.txt  system log lines about jacks, microphones, headsets, HFP/SCO
#   bt-before.txt / bt-after.txt  system_profiler Bluetooth section for the PLYR
# Sends only READ_ADDRESS (0x1680) and GET frames to the headset.
cd "${0:A:h}" || exit 1
root=${0:A:h:h:h:h:h:h}; name=$1; secs=${2:-60}
out=live/$name; mkdir -p $out
bt() { system_profiler SPBluetoothDataType 2>/dev/null | awk '/CRUSHER|PLYR/{f=1} f&&/Not Connected|^ *$/{exit} f' ; }
bt > $out/bt-before.txt
macw=${TMPDIR:-/tmp}/mac_audio_watch.$$; swiftc -O -o $macw $root/tools/crusherble/tools/mac_audio_watch.swift 2>/dev/null
$macw --duration $((secs + 600)) > $out/mac.jsonl & macpid=$!
/usr/bin/log stream --style compact --predicate '(process == "coreaudiod" OR process == "bluetoothd" OR process == "audioaccessoryd" OR process == "audiomxd") AND (eventMessage CONTAINS[c] "jack" OR eventMessage CONTAINS[c] "microphone" OR eventMessage CONTAINS[c] "headset" OR eventMessage CONTAINS[c] "HFP" OR eventMessage CONTAINS " SCO" OR eventMessage CONTAINS[c] "input")' > $out/syslog.txt 2>&1 & logpid=$!
A=(0x04247684 0x04247C2C 0x04247C1C 0x0420F43C 0x0420F4D8 0x0420F4C4 0x042479C8 0x042479DC 0x04247A20 0x0423F828 0x0423F87C 0x0423E950 0x0420E6A0 0x0420F35C 0x0423F364)
G=(2C83:0C00 2C83:0D00 2C83:0600 2C83:0700 2C80)
args=(); for a in $A; do args+=(--addr $a); done; for g in $G; do args+=(--get $g); done
args+=(--block 0x04247600:0x700 --duration $secs)
echo "started (poll window starts after the ~35 s start block) $(date '+%H:%M:%S'); headset watch ${secs}s plus block reads"
open -W -n -g --stdout $PWD/$out/plyr.jsonl --stderr $PWD/$out/plyr.err -a $root/tools/crusherble/build/CrusherBLE.app --args plyr_watch $args
kill $macpid $logpid 2>/dev/null; rm -f $macw
bt > $out/bt-after.txt
echo "ended $(date '+%H:%M:%S')"; wc -l $out/*.jsonl $out/syslog.txt
