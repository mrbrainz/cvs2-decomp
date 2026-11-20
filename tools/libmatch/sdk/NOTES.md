# Sony SCE SDK libraries — compiler identification

**Verdict: ee-gcc 2.9-ee-991111 (decomp.me `ee-gcc2.9-991111`; `-991111-01` identical), `-O2 -G0`** — same compiler as CRI ADX.

| func (lib) | 991111 -O2 -G0 | -O3 -G0 | -O2 -G8 | ee-gcc 2.96 |
|---|---|---|---|---|
| sceDmaGetChan (libdma) | MATCH | MATCH | MATCH | 16 diff |
| sceMcMkdir (libmc) | MATCH | MATCH | 9 diff | 8 diff |
| scePadGetSlotMax (libpad) | MATCH | MATCH | MATCH | 20 diff |
| sceGsSetHalfOffset (libgraph) | MATCH | — | — | 46 diff |

- `-G0` settled by sceMcMkdir: `mcRunCmdNo` is accessed via lui/%lo; `-G8` emits gp_rel.
- `-O2` vs `-O3` not discriminated (no inlining candidates); -O2 assumed (Sony's makefiles use -O2, matches ADX).
- ee-gcc2.95.2-273a dir is broken in Docker (`ee-gcc: not found`); not needed.
- sceGsSetHalfOffset needs u_long (64-bit) arithmetic as in SCE_GS_SET_XYOFFSET and the OFY calc before OFX; see .c.
- `gcc2_compiled.` marker present in ELF. No explicit SDK release string found; lib messages present ("libmc: too old release of mcman.irx", "libpad: Module version mismatch").
- Kernel syscall stubs remain hand asm.

Repro (repo root): `python3 tools/libmatch/gcccmp.py asm/nonmatchings/<tu>/sceMcMkdir.s tools/libmatch/sdk/sceMcMkdir.c ee-gcc2.9-991111 "-O2 -G0" -v`
(needs Docker image `eegcc` from tools/libmatch/Dockerfile and compilers in ~/.cache/eegcc).
