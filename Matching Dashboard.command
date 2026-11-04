#!/bin/sh
# Reopen reuses this checkout; --status reports its URL; --stop stops it safely.
# Finder starts .command files in Terminal with an arbitrary working directory.
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd) || exit 1
fail() {
    printf '\n%s\n' "$1" >&2
    printf 'Install Python 3.9 or newer from https://www.python.org/downloads/macos/ and retry.\n' >&2
    if [ -t 0 ]; then
        printf 'Press Return to close. '
        read -r reply
    fi
    exit 1
}
# R151: prefer the native app when it has been built (cargo tauri build in tools/dashboard-tauri/app).
# It needs no Terminal window and no Python to browse; the Python flags below keep the Python dashboard.
# Set CVS2_DASHBOARD_PYTHON=1 to force the Python dashboard.
APP=$(ls -d "$ROOT"/tools/dashboard-tauri/target/release/bundle/macos/*.app 2>/dev/null | head -n 1)
python_only=0
for arg in "$@"; do
    case $arg in --stop|--status|--snapshot|--contract|--open-browser|--port|--port=*) python_only=1 ;; esac
done
if [ -n "$APP" ] && [ "$python_only" = 0 ] && [ "${CVS2_DASHBOARD_PYTHON:-}" != 1 ]; then
    exec open -a "$APP" --args --root "$ROOT" --allow-local-run "$@"
fi
#command -v python3 >/dev/null 2>&1 || fail "Python 3 was not found."
#python3 -c 'import sys; sys.exit(sys.version_info < (3, 9))' 2>/dev/null ||
#    fail "Python 3.9 or newer is required; python3 could not run a supported runtime."
#exec python3 "$ROOT/tools/match_dashboard.py" --open-browser --allow-local-run "$@"
