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
command -v python3 >/dev/null 2>&1 || fail "Python 3 was not found."
python3 -c 'import sys; sys.exit(sys.version_info < (3, 9))' 2>/dev/null ||
    fail "Python 3.9 or newer is required; python3 could not run a supported runtime."
exec python3 "$ROOT/tools/match_dashboard.py" --open-browser --allow-local-run "$@"
