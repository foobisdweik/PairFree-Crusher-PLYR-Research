# Shared by the w_*.sh watchers. Each watcher is its own process; all of them wait for one macOS clock time.
# Usage inside a watcher: source common.sh <start-epoch> <seconds> <out-dir>
start=$1; secs=$2; out=$3; root=${0:A:h:h:h:h:h:h:h}; mkdir -p $out
app=$root/tools/crusherble/build/CrusherBLE.app
wait_start() { while (( $(date +%s) < start )); do sleep 0.1; done; }
