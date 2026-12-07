#!/bin/sh
# Run the PSP build on hardware over USB with PSPLink (testing).
#   port/psp/tools/psplink.sh host    start usbhostfs_pc on build/psplink/host (keep running)
#   port/psp/tools/psplink.sh run     (re)start build/port-psp/cvs2_psp.prx on the PSP
#   port/psp/tools/psplink.sh sh CMD  any pspsh command (reset, modlist, ...)
# host0: holds cvs2_psp.prx (the build), cvs2exc.prx (if built), DATA.PSAR /
# SLUS_202.46, and env.txt; logs and settings are written there too.
set -e
ROOT=$(cd "$(dirname "$0")/../../.." && pwd)
if [ -z "$PSPDEV" ]; then
    for cand in "$ROOT/tools/pspdev" "$HOME/Sites/mvc2-psp/private/toolchains/pspdev" /usr/local/pspdev /opt/pspdev; do
        if [ -x "$cand/bin/psp-gcc" ]; then
            PSPDEV="$cand"
            break
        fi
    done
fi
[ -n "$PSPDEV" ] || { echo "psplink.sh: PSPDEV not found" >&2; exit 1; }

H="$ROOT/build/psplink/host"
mkdir -p "$H"
ln -sf "$ROOT/build/port-psp/cvs2_psp.prx" "$H/cvs2_psp.prx"
[ ! -e "$ROOT/build/port-psp-exc/cvs2exc.prx" ] || ln -sf "$ROOT/build/port-psp-exc/cvs2exc.prx" "$H/cvs2exc.prx"
[ -e "$H/DATA.PSAR" ] || [ ! -e "$ROOT/build/port-psp/DATA.PSAR" ] || ln -sf "$ROOT/build/port-psp/DATA.PSAR" "$H/DATA.PSAR"
[ -e "$H/cvs2.iso" ] || [ ! -e "$ROOT/Capcom vs SNK 2 PS2.iso" ] || ln -sf "$ROOT/Capcom vs SNK 2 PS2.iso" "$H/cvs2.iso"
[ -e "$H/SLUS_202.46" ] || [ ! -e "$ROOT/disc/SLUS_202.46" ] || ln -sf "$ROOT/disc/SLUS_202.46" "$H/SLUS_202.46"
[ -e "$H/p68_fight.pad" ] || [ ! -e "$ROOT/port/tests/pads/p68_fight.pad" ] || ln -sf "$ROOT/port/tests/pads/p68_fight.pad" "$H/p68_fight.pad"
if [ ! -d "$H/save/mc0" ] && [ -d "$ROOT/port/tests/cards/mc0" ]; then
    mkdir -p "$H/save"
    cp -R "$ROOT/port/tests/cards/mc0" "$ROOT/port/tests/cards/mc1" "$H/save/"
fi
[ -e "$H/env.txt" ] || printf 'PROFILE=1\n' > "$H/env.txt"

case "$1" in
host) exec "$PSPDEV/bin/usbhostfs_pc" "$H" ;;
run)  "$PSPDEV/bin/pspsh" -n -e reset >/dev/null 2>&1 || true; sleep 3
      exec "$PSPDEV/bin/pspsh" -n -e "./cvs2_psp.prx" ;;
sh)   shift; exec "$PSPDEV/bin/pspsh" -n -e "$*" ;;
*)    sed -n 2,6p "$0"; exit 1 ;;
esac
