#!/bin/sh
# Re-run every libgcc/newlib comparison; writes results.txt. Usage: tools/libmatch/libgcc/run_all.sh [asm/nonmatchings dir]
# Needs: the gitignored upstream sources (see tools/libmatch/README.md), Docker image eegcc, ~/.cache/eegcc/ee-gcc2.9-991111.
cd "$(dirname "$0")"
M="${1:-$(git rev-parse --path-format=absolute --git-common-dir)/../asm/nonmatchings}"
F="-O2 -G0 -Wa,-mips4"
I="-I/w/shim -I/w/newlib/libc/include -I/w/newlib/libm/common -I/w/newlib/libc/stdlib -I/w/newlib/libc/stdio"
c() { src=$1; shift; fl=$1; shift; LIBCMP_ROOT=. ./libcmp.py "$src" ee-gcc2.9-991111 "$F $fl" "$@" 2>&1 | grep -v '^ \|^In file' | sed "s|\$|   <- $src|"; }
{
c fp-bit.c "-DUS_SOFTWARE_GOFAST" "$M"/pack/*.s
c sf-bit.c "-DUS_SOFTWARE_GOFAST" "$M"/fpadd/*.s "$M"/fpcmp/__*.s "$M"/fpcmp/fp*.s "$M"/fpcmp/sitofp.s
for f in divdi3 moddi3 udivdi3 umoddi3 muldi3 fixunsdfdi floatdidf; do c libgcc2.c "-I/w -I/w/shim -DL_$f" "$M"/$f/*.s; done
./newlib_batch.py "$M" newlib "$F"
c newlib/libc/stdlib/mprec.c "$I" "$M"/balloc/*.s
c newlib/libc/stdlib/dtoa.c "$I" "$M"/quorem/*.s
c newlib/libc/stdio/vfprintf.c "$I" "$M"/vfprintf/*.s "$M"/sprint/*.s
c newlib/libc/stdio/vfprintf.c "$I -DINTEGER_ONLY" "$M"/vfiprintf/*.s
c newlib/libc/stdlib/mallocr.c "$I -DINTERNAL_NEWLIB -DDEFINE_FREE" "$M"/free_117340/*.s
c newlib/libc/stdlib/mallocr.c "$I -DINTERNAL_NEWLIB -DDEFINE_MALLOC" "$M"/malloc_118408/*.s
c newlib/libc/stdlib/mallocr.c "$I -DINTERNAL_NEWLIB -DDEFINE_CALLOC" "$M"/calloc/*.s
c newlib/libc/stdlib/malloc.c "$I" "$M"/malloc_1183D0/*.s
} > results.txt
grep -c ' MATCH' results.txt
