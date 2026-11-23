# D10 PLW cleanup: M2C_FIELD survey and pass 1 (2026-11-23)

Scripts (scratch, gitignored): try/scratch/d10/survey.py (classify), plw_cmp2.py (PLW.txt compare),
pilot.py (rewrite a TU copy), recheck.py (HEAD vs rewrite object check). Counts are occurrences of
`M2C_FIELD(` in src/*.c.

## Survey (HEAD before pass 1: 11,754 occurrences)

Base expression, by its declared type in the enclosing function (crude C parse; params and locals):

| Base | Uses | Notes |
|---|---:|---|
| `void *` | 5,417 | 1,054 in plNN, 568 plsNN, 370 dm, 327 st, 300 ef, 247 efct, the rest other |
| `s32` (pointer held in an int temp) | 2,411 | 2,192 in plNN files |
| `PLW *` | 1,798 | constant offset in all of them |
| undeclared (globals such as `Sys`, `kb`) | 1,337 | exbs, key, mc, his, dm, cs_151DB0 |
| other (`u8 *`, `expr`, members) | ~760 | |

In plNN/plsNN files, 3,688 `void *`/`s32` uses sit at PLW offsets (0x200, 0x1AF, 0xA4, 0x1B6, 0x202, 0x142, 0x7). They come from 779 base variables in 697 functions, 623 of them `arg0`. Naming those needs the parameter retyped to `PLW *` first, which changes prototypes. That is a separate pass with its own byte check.

The 1,798 direct `PLW *` uses against include/fields/PLW.txt:

| Class | Uses | What it needs |
|---|---:|---|
| A: same-type field at that offset | 930 | mechanical swap (pass 1) |
| B: same width, other signedness | 164 | a cast or a type decision; lb vs lbu can change codegen |
| C: same width, float vs int vs pointer | 256 | mostly PLW.txt typed s32 where code uses f32: 0x54 ×56, 0x58 ×62, 0x64/0x68/0x6C ×17/16/16 |
| D: different width at a named offset | 60 | union overlay; 47 of them in 0x3C0-0x3FF |
| F: no field covers the offset | 388 | new fields: 0x7C f32 ×49, 0x5C ×41, 0x80 ×40, 0x100 ×18, 0x104 ×17, 0x46 s16 ×14; 53 in 0x3C0-0x3FF |

0x3C0-0x3FF: 166 uses in 24 files (pl2f 34, pet1e 20, pl0c_1E9D90 15, pl1e 14, pl06/pl07 12, pl02 11, …), with different widths at the same offsets per character. docs/chardata.md "PLW 0x3C0-0x3D7 per-character scratch" (R99) decided to keep these as M2C_FIELD; this survey does not change that.

## Pass 1 (commit b3be6640)

Class A swaps on bases declared `PLW *`, using only non-overlay, non-array PLW.txt fields: `M2C_FIELD(wk, T *, OFF)` → `wk->name`. Each TU's rewrite was kept only if its object matched the HEAD object (ninja cc command, then `objdump -d`, `-s` and `-r` agree after normalising local `@N` label numbers).

- 127 TUs rewritten, 762 occurrences removed (11,754 → 10,992). Full `ninja`: byte-identical. Game INCLUDE_ASM 972 → 972.
- Not byte-safe, so left as M2C_FIELD: **dm06, ge, pls1e, pls22**. In ge_model_020 the swap changes the order of two float constant loads (`lui 0x43EB/0x43A8` into $f12/$f13), so a named member is not always a no-op for MWCC.
- cs_151DB0 was skipped (D14 was editing it).
- Pitfall: MWCC emits one `.text` section per function, so `objcopy -j .text` compares only one of them. Compare `objdump -d/-s/-r` (or the linked ELF) instead.
