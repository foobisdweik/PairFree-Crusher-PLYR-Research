#!/bin/zsh
# macOS system log lines from the audio and Bluetooth daemons.
source ${0:A:h}/common.sh "$@"
wait_start; echo "log start $(date '+%H:%M:%S')"
/usr/bin/log stream --style compact --predicate '(process == "coreaudiod" OR process == "bluetoothd" OR process == "audioaccessoryd" OR process == "audiomxd") AND (eventMessage CONTAINS[c] "jack" OR eventMessage CONTAINS[c] "microphone" OR eventMessage CONTAINS[c] "headset" OR eventMessage CONTAINS[c] "HFP" OR eventMessage CONTAINS " SCO" OR eventMessage CONTAINS[c] "input")' > $out/syslog.txt 2>&1 & p=$!
sleep $secs; kill $p
