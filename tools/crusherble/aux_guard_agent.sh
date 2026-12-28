#!/bin/zsh
# Install, remove, or check the aux guard LaunchAgent (tools/crusherble/tools/aux_guard.swift).
# The agent starts aux_guard at login through `open`, so the guard runs under CrusherBLE.app's Bluetooth grant.
# launchd restarts it if it exits. Log: ~/Library/Logs/crusher-aux-guard.log (JSON lines, one per state change).
# Usage: tools/crusherble/aux_guard_agent.sh install [RATIO 0..20] [ANALOG_GAIN_CENTIDB]|stop|uninstall|status
set -e
here=${0:A:h}; app=/Applications/CrusherBLE.app
label=local.plyr.aux-guard
plist=~/Library/LaunchAgents/$label.plist
log=~/Library/Logs/crusher-aux-guard.log
stop_guard() {
  launchctl bootout gui/$UID/$label 2>/dev/null || true
  # `open -W` ends with the agent, but the app instance it started keeps running; stop that too.
  pkill -f "$here/build/CrusherBLE.app/Contents/Helpers/aux_guard" 2>/dev/null || true
  pkill -f "$here/build/CrusherBLE.app/Contents/MacOS/CrusherBLE aux_guard" 2>/dev/null || true
  pkill -f "$app/Contents/Helpers/aux_guard" 2>/dev/null || true
  pkill -f "$app/Contents/MacOS/CrusherBLE aux_guard" 2>/dev/null || true
}
case $1 in
  install)
    [[ -x $app/Contents/Helpers/aux_guard ]] || { echo "build first: $here/build.sh"; exit 1 }
    ratio=${2:-10}
    [[ $ratio == <0-20> ]] || { echo "ratio must be 0..20"; exit 64 }
    analog_gain=${3:-500}
    [[ $analog_gain == <0-600> ]] || { echo "analog gain must be 0..600 centidB"; exit 64 }
    stop_guard
    cat > $plist <<EOF
<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd">
<plist version="1.0">
<dict>
  <key>Label</key><string>$label</string>
  <key>ProgramArguments</key>
  <array>
    <string>/usr/bin/open</string><string>-W</string><string>-n</string><string>-g</string>
    <string>-a</string><string>$app</string>
    <string>--args</string><string>aux_guard</string><string>--log</string><string>$log</string><string>--ratio</string><string>$ratio</string>
    <string>--always-on</string><string>--handoff</string>
    <string>--analog-gain</string><string>$analog_gain</string>
  </array>
  <key>RunAtLoad</key><true/>
  <key>KeepAlive</key><true/>
  <key>ThrottleInterval</key><integer>30</integer>
  <key>ProcessType</key><string>Background</string>
</dict>
</plist>
EOF
    launchctl bootstrap gui/$UID $plist
    echo "installed $plist (ratio $ratio, analog gain $analog_gain centidB); log $log" ;;
  stop)
    stop_guard ;;
  uninstall)
    stop_guard; rm -f $plist; echo "removed $label" ;;
  status)
    launchctl print gui/$UID/$label 2>/dev/null | grep -E "state =|pid =|last exit" || echo "not loaded"
    pgrep -fl "CrusherBLE.app/Contents/Helpers/aux_guard" || echo "no aux_guard process"
    tail -5 $log 2>/dev/null || true ;;
  *) echo "usage: $0 install [RATIO] [ANALOG_GAIN_CENTIDB]|stop|uninstall|status"; exit 64 ;;
esac
