#!/bin/bash
# P65: link the native cold-boot slice (port/tools/boot_slice.c), run from port/ by `make bootslice`.
#   - game C: the native TU objects of `make nativeall` listed in tools/boot_tus.txt (the TUs whose matched
#     bodies the recomp boot runs before the title entry; tools/recomp_boot_coverage.py)
#   - a TU defining a name the shim archive also defines is recompiled with -D<name>=<name>__matched:
#     the shim (host implementation) serves every caller, the matched copy stays under an explicit name
#   - asm-side data: tools/data_init.py from the ELF; remaining functions: tools/hole_stubs.py holes
# Usage: tools/boot_link.sh ELF OUT_DIR
set -euo pipefail
ELF=$1
OUT=$2
mkdir -p "$OUT"
export NCF="-std=gnu89 -w -Wno-error=int-conversion -Wno-return-mismatch -fno-builtin -fcommon -fwrapv -O1 -g -Ibuild/hostinc -I../include -Iinclude -include include/host_compat.h"
OBJS=$(OUT="$OUT" python3 - $(cat tools/boot_tus.txt) <<'PY'
import os, subprocess, sys
def defs(paths):
    lines = subprocess.run(['nm', '-gU', *paths], capture_output=True, text=True, check=True).stdout.splitlines()
    return {l.split()[-1][1:] for l in lines if len(l.split()) == 3 and l.split()[1] in 'TDS'}
shim = defs(['build/libport_shims.a'])
objs = []
for tu in sys.argv[1:]:
    obj = 'build/native/all/%s.o' % tu
    if not os.path.exists(obj):
        sys.exit('boot_link: %s missing: run make nativeall' % obj)
    clash = sorted(defs([obj]) & shim)
    guest = tu == 'flcreatetexturefrommemory'  # P153: holds the guest's main
    if clash or guest:
        obj = os.path.join(os.environ['OUT'], tu + '.o')
        flags = ['-D%s=%s__matched' % (n, n) for n in clash]
        if guest:
            flags.append('-include include/port_guest_renames.h')
        subprocess.run('cc $NCF %s -c build/native/all/%s.c -o "%s"' % (' '.join(flags), tu, obj), shell=True, check=True)
        if clash:
            print('boot_link: shim wins in %s: %s' % (tu, ' '.join(clash)), file=sys.stderr)
    objs.append(obj)
print(' '.join(objs))
PY
)
cc $NCF -c tools/boot_slice.c -o "$OUT/boot_slice.o"
cc $NCF -c game/live_arg.c -o "$OUT/live_arg.o"
cc $NCF -c game/guest_main.c -o "$OUT/guest_main.o"
EXTRA="$OUT/boot_slice.o $OUT/live_arg.o $OUT/guest_main.o"
python3 tools/hole_stubs.py ../config/symbol_addrs.txt "$OUT/holes0.c" $EXTRA $OBJS -L build/libport_shims.a
DATA=$(sed -nE 's/^unsigned char ([A-Za-z0-9_]+)\[.*/\1/p' "$OUT/holes0.c")
python3 tools/data_init.py "$ELF" ../config/symbol_addrs.txt "$OUT/boot_data.c" $DATA
cc -w -c "$OUT/boot_data.c" -o "$OUT/boot_data.o"
python3 tools/hole_stubs.py ../config/symbol_addrs.txt "$OUT/holes.c" $EXTRA "$OUT/boot_data.o" $OBJS -L build/libport_shims.a
cc -w -c "$OUT/holes.c" -o "$OUT/holes.o"
cc $EXTRA "$OUT/boot_data.o" $OBJS "$OUT/holes.o" build/libport_shims.a $(pkg-config --libs sdl3) -lm -o "$OUT/boot_slice"
echo "boot_link: $OUT/boot_slice"
