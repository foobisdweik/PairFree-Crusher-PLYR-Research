# PLYR AUX Guard for the A17

This is a standalone local Android app. It requires Android 13 or later and targets Android 16. It uses the system BLE stack, local storage and a connected-device foreground service. It has no network permission. The build is tied to this particular headset's public BLE address, model, firmware and Master setter signature.

## Operation

Open **PLYR AUX Guard** and select **Enable automatic guard**. Approve Nearby Devices and pairing with BLE-CRUSHER PLYR 720 on first use. The notification shows which guard is responsible. **Monitor only** disables phone setters. **Stop phone guard** stops the service and clears automatic startup. Neither action changes the Mac's policy or restores previous headset settings.

The enabled service starts again after Android boot completion or app replacement. Force-stopping the package or removing Bluetooth permissions can prevent recovery. Samsung background restrictions and loss of Bluetooth coverage can delay takeover. The audio source can be a different phone. No USB, Wi-Fi, root, Shizuku or ADB connection is required during use.

## Handoff

Use the matching Mac login agent installed by tools/crusherble/aux_guard_agent.sh. Original Mac builds and manual BLE tools don't participate. Pause both guards before separate hardware research.

- The Mac advertises a request on startup and when polls stall for 15 seconds. Android yields one 40-second window per request visit. Complete Mac polls switch to the active beacon. Android waits for 24 seconds of active beacon silence before attempting takeover.
- Android advertises a claim while connected. The Mac continues reading and waits until the claim has been absent for 12 seconds. Both sides delay setters for at least eight seconds on a new connection. Read sessions can overlap briefly.
- These local BLE signals contain no headset state or commands. They coordinate nearby devices on a best-effort basis. They are neither authenticated nor a distributed lock. If both controllers can reach the headset but cannot hear each other, stop one guard manually. A matching beacon can delay service.
- The phone validates the Master route, call and dongle flags, activation gate and F323. It sends only AUX ON and freeze, with a private app backup in files/backups.log before either operation. It checks the next full readback, retains a verification interlock across reconnects and limits attempts. A failed verification pauses writes until the expected or healthy state is observed. Keep the app installed to retain backups.
- The phone shows the mix ratio. It leaves gain tables and mix settings to the Mac guard. Stopping while frozen can leave AUX off at next headset boot until a guard is available.

## Development

Run ./test.sh for JVM fixtures. Set PLYR_BLE_ADDRESS or use the ignored peer.local file for the verified uppercase public BLE address. Run ./build.sh with Android SDK platform 36, build tools 36.0.0, JDK 21 and the local Android debug keystore. Set ANDROID_HOME or GUARD_JAVA_HOME for nonstandard paths. The APK is in build/AuxGuard.apk. With ANDROID_SERIAL set to the authorized A17, ./deploy.sh builds, grants runtime permissions, installs and opens the app. Updates must use the same signing key. Filter logcat by PlyrAux for live diagnostics.
