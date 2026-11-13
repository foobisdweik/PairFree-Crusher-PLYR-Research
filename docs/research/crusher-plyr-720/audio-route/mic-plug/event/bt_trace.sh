#!/bin/zsh
# Open-ended Mac-side Bluetooth trace. It only reads logs and system state.
# It streams every bluetoothd, audioaccessoryd, and com.apple.bluetooth log line at
# debug level, and it snapshots Bluetooth and audio state at the start and the end.
# It runs until the file live/<name>/STOP appears.
# Usage: bt_trace.sh <name>
name=${1:?name}
out=${0:A:h:h}/live/$name
mkdir -p $out
rm -f $out/STOP
system_profiler SPBluetoothDataType > $out/bt-before.txt 2>&1
system_profiler SPAudioDataType > $out/audio-before.txt 2>&1
/usr/bin/log stream --style compact --level debug \
  --predicate 'process == "bluetoothd" OR process == "audioaccessoryd" OR subsystem BEGINSWITH "com.apple.bluetooth" OR subsystem == "com.apple.BTAudio"' \
  > $out/btlog.txt 2>&1 &
p=$!
echo "trace start $(date '+%H:%M:%S') pid $p"
while [[ ! -e $out/STOP ]]; do sleep 1; done
kill $p
system_profiler SPBluetoothDataType > $out/bt-after.txt 2>&1
system_profiler SPAudioDataType > $out/audio-after.txt 2>&1
echo "trace end $(date '+%H:%M:%S') lines $(wc -l < $out/btlog.txt)"
