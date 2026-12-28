#!/bin/zsh
# Read-only: four-byte RAM reads at the given hex addresses. No writes.
cd "${0:A:h}" || exit 1
ble="${0:A:h:h:h:h:h:h}/tools/crusherble/ble.sh"
mkdir -p live
for a in "$@"; do "$ble" query_ram "$a" > "live/ram-$a.json"; echo "$a: exit $?"; done
