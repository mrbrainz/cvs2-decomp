# sprint: `__sprint` and `__sbprintf` (newlib vfprintf helpers), unmatched trials

TU `sprint` (0x11C640, 2 functions) is GCC-compiled newlib, not MWCC game code: the target saves with
`sd`/`ld`, moves with `daddu` and keeps s0 below ra, where MWCC emits `sq`/`lq` and `paddub`. It was classed
library (now `config/library_tus.txt`) on 2026-12-01 (user decision, D40) and stays INCLUDE_ASM in `src/sprint.c`.

These two files keep the C written from the asm during the D40 swarm (2026-12-01), so the work is not lost:

| File | What | Score |
|---|---|---|
| `__sprint_0011C640.c` | newlib `__sprint(fp, uio)`: early out on `uio_resid == 0`, else `__sfvwrite` | 20 lines off under MWCC (codegen differences only) |
| `__sbprintf_0011C688.c` | newlib `__sbprintf`: local fake FILE with a 0x400 buffer at sp+0x60, `vfprintf`, `fflush` | 79 lines off under MWCC |

Field offsets used for the fake FILE (from the stack offsets in the asm): `_p` 0x0, `_w` 0x8, `_flags` 0xC,
`_file` 0xE, `_bf` 0x10/0x14, `_lbfsize` 0x18, `_cookie` 0x1C, `_write` 0x24, `_data` 0x54.

Not tried with ee-gcc: both were only scored with MWCC (`tools/tucmp.py`). The route that matched the other
newlib functions is `../newlib_batch.py` / `../libcmp.py` with ee-gcc 2.9 `-O2 -G0` against newlib-1.8.2's
`vfprintf.c`; neither is in `../../matched.txt`.
