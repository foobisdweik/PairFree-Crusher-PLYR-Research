#!/bin/zsh
# Read-only: sends the Skull-HQ-only GET commands to the headset over BLE (relayed to the Master).
# No SET commands. Each reply goes to live/skullhq-get/<name>.json. Exit 0 = reply ok, 1 = rejected or
# session failed, 3 = no matching reply.
# Purpose: find out whether these Skull-HQ (dongle/USB) settings also answer over Bluetooth.
cd "${0:A:h}" || exit 1
ble="${0:A:h:h:h:h:h:h}/tools/crusherble/ble.sh"
mkdir -p live/skullhq-get
typeset -A q
q=(
  crusher-boost      get:2CD8
  crusher-volume     get:2CD1
  crusher-eq-preset  get:2CD9
  voice-prompts      get:2C81:02FF
  mic-volume         app-conf:000C
  mic-mute           app-conf:000D
  sidetone-level     app-conf:0006
  sidetone-on        app-conf:0007
  multipoint         app-conf:0010
  led-status-1       get:2C83:230001
)
for name in ${(ok)q}; do
  "$ble" query_ram "${q[$name]}" > "live/skullhq-get/$name.json"
  echo "$name (${q[$name]}): exit $?"
done
