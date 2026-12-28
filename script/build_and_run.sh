#!/bin/bash
set -euo pipefail

# An inherited override can outlive a removed Xcode installation.
if [[ -n "${DEVELOPER_DIR:-}" && ! -d "$DEVELOPER_DIR" ]]; then
    unset DEVELOPER_DIR
fi

root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
package="$root/workbench"
dist="$package/dist"
app="$dist/PLYR Workbench.app"
installed="/Applications/PLYR Workbench.app"
mode="${1:-run}"

case "$mode" in
    run|--build-only|--install-only|--launch-only|--verify|--debug|--logs|--telemetry) ;;
    *) echo "Usage: $0 [--build-only|--install-only|--launch-only|--verify|--debug|--logs|--telemetry]" >&2; exit 64 ;;
esac

if [[ "$mode" != --install-only && "$mode" != --launch-only ]]; then
    [[ "$(uname -m)" == arm64 ]] || { echo "Apple Silicon is required" >&2; exit 1; }
    python3 -I "$root/tools/memory.py" status >/dev/null
    build_args=(--package-path "$package" --arch arm64 -c "${PLYR_BUILD_CONFIGURATION:-debug}")
    swift build "${build_args[@]}"
    bin="$(swift build "${build_args[@]}" --show-bin-path)"
    mkdir -p "$dist"
    stage="$(mktemp -d "$dist/stage.XXXXXX")"
    trap 'rmdir "$stage" 2>/dev/null || true' EXIT
    bundle="$stage/PLYR Workbench.app"
    contents="$bundle/Contents"
    helper="$contents/Library/LoginItems/PLYRWorkbenchHelper.app"
    mkdir -p "$contents/"{MacOS,Resources,Library/LaunchAgents} "$helper/Contents/"{MacOS,Resources}
    cp "$package/Support/Info.plist" "$contents/Info.plist"
    cp "$package/Support/Helper-Info.plist" "$helper/Contents/Info.plist"
    cp "$package/Support/local.plyr.workbench.helper.plist" "$contents/Library/LaunchAgents/"
    cp "$bin/PLYRWorkbench" "$bin/plyr-workbench" "$bin/aux_status_bar" "$contents/MacOS/"
    cp "$bin/PLYRWorkbenchHelper" "$helper/Contents/MacOS/"
    for resource in "$bin"/*.bundle; do
        [[ -d "$resource" ]] || continue
        ditto "$resource" "$contents/Resources/$(basename "$resource")"
        ditto "$resource" "$helper/Contents/Resources/$(basename "$resource")"
    done

    /usr/libexec/PlistBuddy -c "Add :ResearchRepository string $root" "$contents/Info.plist"
    /usr/libexec/PlistBuddy -c "Add :ResearchRepository string $root" "$helper/Contents/Info.plist"
    identity="${PLYR_SIGN_IDENTITY:-}"
    if [[ -z "$identity" ]]; then
        identity="$(security find-identity -v -p codesigning | awk '/Apple Development|Developer ID Application/ && !found {print $2; found=1}')"
    fi
    identity="${identity:--}"
    sign=(/usr/bin/codesign --force --sign "$identity" --timestamp=none --options runtime)
    "${sign[@]}" --identifier local.plyr.workbench.menu "$contents/MacOS/aux_status_bar"
    "${sign[@]}" --identifier local.plyr.workbench.cli "$contents/MacOS/plyr-workbench"
    team="$(/usr/bin/codesign -dv "$contents/MacOS/plyr-workbench" 2>&1 | sed -n 's/^TeamIdentifier=//p')"
    if [[ "$team" =~ ^[A-Z0-9]{10}$ ]]; then
        /usr/libexec/PlistBuddy -c "Add :WorkbenchSigningTeam string $team" "$contents/Info.plist"
        /usr/libexec/PlistBuddy -c "Add :WorkbenchSigningTeam string $team" "$helper/Contents/Info.plist"
    else
        echo "No Apple signing identity available. This build opens the graph with the helper disabled." >&2
    fi
    "${sign[@]}" "$helper"
    "${sign[@]}" "$bundle"
    codesign --verify --deep --strict "$bundle"
    file "$contents/MacOS/PLYRWorkbench" "$helper/Contents/MacOS/PLYRWorkbenchHelper"
    if [[ -d "$app" ]]; then
        mv "$app" "$stage/previous.app"
    fi
    mv "$bundle" "$app"
    if [[ -d "$stage/previous.app" ]]; then
        /bin/rm -rf "$stage/previous.app"
    fi
fi

if [[ "$mode" != --launch-only ]]; then
    codesign --verify --deep --strict "$app"
    if [[ -e "$installed" ]]; then
        installed_id="$(/usr/libexec/PlistBuddy -c 'Print :CFBundleIdentifier' "$installed/Contents/Info.plist")"
        [[ "$installed_id" == local.plyr.workbench ]] || { echo "Unexpected bundle at $installed" >&2; exit 1; }
        for path in "$installed" "$app"; do
            /usr/bin/codesign --verify --deep --strict "$path"
        done
        signing_team() {
            /usr/bin/codesign -dv "$1" 2>&1 | sed -n 's/^TeamIdentifier=//p'
        }
        [[ "$(signing_team "$installed")" == "$(signing_team "$app")" ]] || {
            echo "Signing team changed. Keeping the existing installation." >&2
            exit 1
        }
        if ! diff -qr "$app" "$installed"; then
            # Replacing the bundle invalidates the running helper's XPC code identity.
            helper_job="gui/$(id -u)/local.plyr.workbench.helper"
            helper_pid="$(launchctl print "$helper_job" 2>/dev/null | awk '$1 == "pid" && $2 == "=" {print $3; exit}' || true)"
            if [[ -n "$helper_pid" ]]; then
                state="$("$installed/Contents/MacOS/plyr-workbench" status)" || state=""
                if [[ "$(plutil -extract result.status raw -o - - <<< "$state")" != Disconnected ||
                      "$(plutil -extract result.guardEnabled raw -o - - <<< "$state")" != false ]]; then
                    echo "Stop and unregister the workbench helper before installing this update." >&2
                    exit 1
                fi
            fi
            previous="$(mktemp -d /Applications/.plyr-previous.XXXXXX)"
            mv "$installed" "$previous/PLYR Workbench.app"
            if ! ditto "$app" "$installed" || ! diff -qr "$app" "$installed"; then
                [[ ! -e "$installed" ]] || mv "$installed" "$previous/failed.app"
                mv "$previous/PLYR Workbench.app" "$installed"
                exit 1
            fi
            /bin/rm -rf "$previous"
            if [[ -n "$helper_pid" ]]; then
                launchctl kill SIGTERM "$helper_job"
            fi
            # The helper refuses a menu item whose bundle was replaced. launchd restarts it.
            menu_job="gui/$(id -u)/local.plyr.aux-status-bar"
            if launchctl print "$menu_job" >/dev/null 2>&1; then
                launchctl kill SIGTERM "$menu_job" || echo "Restart the PLYR menu bar item by hand." >&2
            fi
        fi
    else
        ditto "$app" "$installed"
    fi
    diff -qr "$app" "$installed"
    codesign --verify --deep --strict "$installed"
    echo "Verified installed bundle matches $app"
fi
# Every packaged build installs. Build-only skips launching the UI.
[[ "$mode" != --install-only && "$mode" != --build-only ]] || exit 0

# The GUI exits independently of its background helper.
pkill -x PLYRWorkbench >/dev/null 2>&1 || true
for ((attempt = 0; attempt < 30; attempt++)); do
    pgrep -x PLYRWorkbench >/dev/null || break
    sleep 0.1
done
if pgrep -x PLYRWorkbench >/dev/null; then
    echo "The previous workbench process is still running." >&2
    exit 1
fi
if [[ "$mode" == --debug ]]; then
    exec lldb -- "$installed/Contents/MacOS/PLYRWorkbench"
fi
/usr/bin/open -n -a "$installed"
case "$mode" in
    --verify) sleep 1; pgrep -x PLYRWorkbench ;;
    --logs) /usr/bin/log stream --info --predicate 'process == "PLYRWorkbench" OR process == "PLYRWorkbenchHelper"' ;;
    --telemetry) /usr/bin/log stream --info --predicate 'subsystem == "local.plyr.workbench"' ;;
esac
