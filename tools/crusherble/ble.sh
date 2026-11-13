#!/bin/zsh
# Run one CrusherBLE tool so that it has the app's Bluetooth grant. Prints the tool's stdout, then its stderr
# on stderr, and exits with the tool's exit status. Example: tools/crusherble/ble.sh query_ram mmi-state
here=${0:A:h}; app=$here/build/CrusherBLE.app
[[ -d $app ]] || { echo "build first: $here/build.sh" >&2; exit 1; }
t=$(mktemp -d); trap 'rm -rf $t' EXIT
# -W waits for the app to quit, -n starts a new instance each time, -g keeps it in the background.
open -W -n -g --stdout $t/out --stderr $t/err --env CRUSHERBLE_STATUS=$t/status --env CRUSHERBLE_CWD=$PWD -a $app --args "$@"
cat $t/out; cat $t/err >&2
exit $(cat $t/status 2>/dev/null || echo 125)
