#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
xcodegen generate
args=(-project AuxGuard.xcodeproj -scheme AuxGuard -configuration Debug -derivedDataPath build SYMROOT="$PWD/build/Build/Products" OBJROOT="$PWD/build/Build/Intermediates.noindex")
if [[ ${1:-} == simulator ]]; then
  xcodebuild "${args[@]}" -destination 'generic/platform=iOS Simulator' CODE_SIGNING_ALLOWED=NO build
else
  xcodebuild "${args[@]}" -destination "generic/platform=iOS" -allowProvisioningUpdates build
  codesign --verify --deep --strict build/Build/Products/Debug-iphoneos/AuxGuard.app
fi
