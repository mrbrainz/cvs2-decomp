#!/bin/sh
# Pack the game data from your own CvS2 PS2 disc image into the PSP EBOOT.PBP
# (psp_pack.py; needs Python 3). Defaults: the ISO in the project root,
# build/port-psp-release/EBOOT.PBP in, build/port-psp-release/packed/EBOOT.PBP out.
#   usage: pack_eboot.sh [your disc image: .iso .bin .cue .cso .zso .zip] [EBOOT.PBP in] [EBOOT.PBP out]
set -e
here=$(cd "$(dirname "$0")" && pwd)
root=$(cd "$here/../../.." && pwd)
iso=${1:-"$root/Capcom vs SNK 2 PS2.iso"}
in=${2:-"$root/build/port-psp-release/EBOOT.PBP"}
out=${3:-"$root/build/port-psp-release/packed/EBOOT.PBP"}
mkdir -p "$(dirname "$out")"
py=python3; command -v $py >/dev/null 2>&1 || py=python
exec $py "$here/psp_pack.py" "$iso" "$in" "$out"
