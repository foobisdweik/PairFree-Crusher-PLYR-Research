#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
export JAVA_HOME=${GUARD_JAVA_HOME:-/opt/homebrew/opt/openjdk@21/libexec/openjdk.jdk/Contents/Home}
sdk=${ANDROID_HOME:-$HOME/Library/Android/sdk}
export PATH="$JAVA_HOME/bin:$sdk/build-tools/36.0.0:$PATH"
jar="$sdk/platforms/android-36/android.jar"
mkdir -p build
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
mkdir "$tmp/classes"
peer=${PLYR_BLE_ADDRESS:-$(cat peer.local)}
[[ $peer =~ ^([0-9A-F]{2}:){5}[0-9A-F]{2}$ ]] || { echo "Set PLYR_BLE_ADDRESS to the verified public BLE address" >&2; exit 1; }
printf 'package local.plyr.guard; final class Peer {static final String ADDRESS="%s";}\n' "$peer" > "$tmp/Peer.java"
javac --release 17 -classpath "$jar" -d "$tmp/classes" src/*.java "$tmp/Peer.java"
d8 --min-api 33 --lib "$jar" --output "$tmp" "$tmp"/classes/local/plyr/guard/*.class
aapt2 compile --dir res -o "$tmp/resources.zip"
aapt2 link "$tmp/resources.zip" -I "$jar" --manifest AndroidManifest.xml -o "$tmp/base.apk" --min-sdk-version 33 --target-sdk-version 36
(cd "$tmp"; zip -q base.apk classes.dex)
zipalign -f 4 "$tmp/base.apk" "$tmp/aligned.apk"
apksigner sign --ks "$HOME/.android/debug.keystore" --ks-pass pass:android --out build/AuxGuard.apk "$tmp/aligned.apk"
apksigner verify build/AuxGuard.apk
