#!/bin/sh
# Opens the native dashboard app (single instance; reopening focuses it). The Python dashboard is started
# directly: python3 tools/match_dashboard.py [--status|--stop|--port N ...].
# Finder starts .command files in Terminal with an arbitrary working directory.
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd) || exit 1
# R151: prefer the native app when it has been built (cargo tauri build in tools/dashboard-tauri/app).
# It needs no Terminal window and no Python to browse. Python-dashboard flags (and CVS2_DASHBOARD_PYTHON=1)
# only print the tools/match_dashboard.py command to run instead.
APP=$(ls -d "$ROOT"/tools/dashboard-tauri/target/release/bundle/macos/*.app 2>/dev/null | head -n 1)
python_only=0
for arg in "$@"; do
    case $arg in --stop|--status|--snapshot|--contract|--open-browser|--port|--port=*) python_only=1 ;; esac
done
# R157: the app is a prebuilt binary but runs tools/ scripts live, so a stale binary breaks runs. Rebuild it
# when any app source (or the page it embeds) is newer than the binary; a failed build keeps the old app.
if [ "$python_only" = 0 ] && [ "${CVS2_DASHBOARD_NO_BUILD:-}" != 1 ] && command -v cargo >/dev/null 2>&1; then
    BIN=$(ls "$ROOT"/tools/dashboard-tauri/target/release/bundle/macos/*.app/Contents/MacOS/* 2>/dev/null | head -n 1)
    if [ -z "$BIN" ] || [ -n "$(find "$ROOT/tools/dashboard-tauri" -path '*/target' -prune -o -type f \( -name '*.rs' -o -name 'Cargo.*' -o -name 'tauri.conf.json' \) -newer "$BIN" -print -quit; find "$ROOT/docs/matching-dashboard.html" -newer "$BIN" -print -quit)" ]; then
        echo "Rebuilding the dashboard app (source changed)..."
        if (cd "$ROOT/tools/dashboard-tauri" && cargo tauri build --bundles app </dev/null >"$ROOT/try/dashboard-build.log" 2>&1); then
            APP=$(ls -d "$ROOT"/tools/dashboard-tauri/target/release/bundle/macos/*.app 2>/dev/null | head -n 1)
        else
            echo "App rebuild failed (see try/dashboard-build.log); opening the existing build." >&2
        fi
    fi
fi
if [ -n "$APP" ] && [ "$python_only" = 0 ] && [ "${CVS2_DASHBOARD_PYTHON:-}" != 1 ]; then
    exec open -a "$APP" --args --root "$ROOT" --allow-local-run "$@"
fi
# App only (user, 2026-11-04): the launcher no longer starts the Python dashboard. Say what to do instead of
# exiting silently (R237).
if [ "$python_only" = 1 ] || [ "${CVS2_DASHBOARD_PYTHON:-}" = 1 ]; then
    printf '%s\n' "The launcher opens only the dashboard app; for the Python dashboard (--stop, --status, --snapshot," \
        "--contract, --open-browser, --port) run: python3 tools/match_dashboard.py $*" >&2
else
    printf '%s\n' "No dashboard app is built in tools/dashboard-tauri/target/release/bundle/macos/." \
        "Build it: cd tools/dashboard-tauri/app && cargo tauri build --bundles app (docs/matching-dashboard.md)" \
        "or run the Python dashboard: python3 tools/match_dashboard.py --open-browser --allow-local-run" >&2
fi
if [ -t 0 ]; then
    printf 'Press Return to close. '
    read -r reply
fi
exit 1
