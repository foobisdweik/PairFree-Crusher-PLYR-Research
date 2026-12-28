#!/bin/zsh
# Build and sign CrusherBLE.app. Tools: the BLE scripts listed below, compiled into Contents/Helpers.
# Signing uses the first "Apple Development" identity, so the Bluetooth grant (keyed to the team and the
# bundle id) survives rebuilds. An ad-hoc signature would change on every build and lose the grant.
set -e
here=${0:A:h}; root=${here:h:h}; R=$root/docs/research/crusher-plyr-720
mkdir -p $here/build
stage=$(mktemp -d "$here/build/stage.XXXXXX")
trap 'rm -rf "$stage"' EXIT
app=$stage/CrusherBLE.app
typeset -A tools
tools=(
  query_ram   $R/audio-route/downstream/query_ram.swift
  dump_ram    $R/audio-route/downstream/dump_ram.swift
  query_state $R/bluetooth-query/query_state.swift
  monitor_state $R/bluetooth-query/monitor_state.swift
  discover    $R/bluetooth-query/discover.swift
)
for extra in $here/tools/*.swift(N); do tools[${extra:t:r}]=$extra; done
mkdir -p $app/Contents/MacOS $app/Contents/Helpers
cp $here/Info.plist $app/Contents/Info.plist
swiftc -O -o $app/Contents/MacOS/CrusherBLE $here/launcher.swift
for name src in ${(kv)tools}; do echo "compile $name"; cp "$src" "$stage/main.swift"; swiftc -D PLYR_TRACE -O -o $app/Contents/Helpers/$name "$stage/main.swift" "$here/Wire.swift"; done
id=$(security find-identity -v -p codesigning | awk -F'"' '/Apple Development/{print $2; exit}')
[[ -n $id ]] || { echo "no Apple Development identity"; exit 1; }
for f in $app/Contents/Helpers/*(N); do codesign -f -s "$id" -i local.plyr.crusherble.${f:t} --timestamp=none $f; done
codesign -f -s "$id" --timestamp=none $app
codesign -v --strict $app && echo "built and signed: $app"

# Keep the old login agent's executable intact while it owns Bluetooth.
installed=/Applications/CrusherBLE.app
if [[ -e $installed ]]; then
  [[ $(plutil -extract CFBundleIdentifier raw "$installed/Contents/Info.plist") == local.plyr.crusherble ]] || exit 1
  previous="$here/build/previous-$(uuidgen).app"
  mv "$installed" "$previous"
fi
if ! ditto "$app" "$installed" || ! diff -qr "$app" "$installed" || ! codesign -v --deep --strict "$installed"; then
  [[ ! -e $installed ]] || mv "$installed" "$here/build/failed-$(uuidgen).app"
  [[ -z $previous ]] || mv "$previous" "$installed"
  exit 1
fi
mv "$app" "$here/build/recording-$(uuidgen).app"
[[ -e "$here/build/CrusherBLE.app" ]] || ln -s "$installed" "$here/build/CrusherBLE.app"
