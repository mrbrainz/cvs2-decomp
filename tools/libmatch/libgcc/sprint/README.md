# sprint: `__sprint` and `__sbprintf` (newlib vfprintf helpers), both match with ee-gcc

TU `sprint` (0x11C640, 2 functions) is GCC-compiled newlib, not MWCC game code: the target saves with
`sd`/`ld`, moves with `daddu` and keeps s0 below ra, where MWCC emits `sq`/`lq` and `paddub`. It was classed
library (now `config/library_tus.txt`) on 2026-12-01 (user decision, D40) and stays INCLUDE_ASM in `src/sprint.c`.

These two files keep the C written from the asm during the D40 swarm (2026-12-01), so the work is not lost:

| File | What | Score |
|---|---|---|
| `__sprint_0011C640.c` | newlib `__sprint(fp, uio)`: early out on `uio_resid == 0`, else `__sfvwrite` | MATCH with ee-gcc 2.9 (20 lines off under MWCC) |
| `__sbprintf_0011C688.c` | newlib `__sbprintf`: local fake FILE with a 0x400 buffer at sp+0x60, `vfprintf`, `fflush` | MATCH with ee-gcc 2.9 (79 lines off under MWCC) |

Field offsets used for the fake FILE (from the stack offsets in the asm): `_p` 0x0, `_w` 0x8, `_flags` 0xC,
`_file` 0xE, `_bf` 0x10/0x14, `_lbfsize` 0x18, `_cookie` 0x1C, `_write` 0x24, `_data` 0x54.

2026-12-08 (D43): both compile to the target with ee-gcc2.9-991111 `-O2 -G0 -Wa,-mips4`. They needed newlib's statement
order: `uio_resid` cleared before `uio_iovcnt`, and `_data` copied first. From the repo root, with colima running:
`python3 tools/libmatch/gcccmp.py asm/nonmatchings/sprint/FN.s tools/libmatch/libgcc/sprint/FN.c ee-gcc2.9-991111 "-O2 -G0 -Wa,-mips4"`
