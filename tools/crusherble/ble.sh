#!/bin/zsh
# Preserve the signed launcher's stdout, stderr and exit code. The run directory
# survives even if this shell dies before the helper returns.
here=${0:A:h}
app=/Applications/CrusherBLE.app
[[ -d $app ]] || { echo "build first: $here/build.sh" >&2; exit 1; }
memory=$here/../memory.py
t=$(python3 -I "$memory" begin "$@") || exit 125
open -W -n -g --stdout "$t/out" --stderr "$t/err" --env "PLYR_RUN=$t" \
  --env "CRUSHERBLE_STATUS=$t/status" --env "CRUSHERBLE_CWD=$PWD" -a "$app" --args "$@"
code=$(cat "$t/status" 2>/dev/null || echo 125)
cat "$t/out"; cat "$t/err" >&2
if [[ $1 == dump_ram && $code == 0 && -f $4 ]]; then
  cp -- "$4" "$t/dump.bin"
fi
python3 -I "$memory" finish "$t" "$code" || echo "Memory import deferred: $t" >&2
exit "$code"
