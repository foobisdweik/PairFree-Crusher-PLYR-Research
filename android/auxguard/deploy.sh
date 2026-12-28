#!/bin/bash
set -eu
cd "$(dirname "$0")"
: "${ANDROID_SERIAL:?select the target A17 first}"
./build.sh
adb install --no-incremental -r -g build/AuxGuard.apk
adb shell am start -n local.plyr.guard/.Main
