# D10 PLW cleanup: M2C_FIELD survey and passes 1-5 (2026-11-23, 2026-12-08)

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
- ge was fixed in pass 2 (below).
- Pitfall: MWCC emits one `.text` section per function, so `objcopy -j .text` compares only one of them. Compare `objdump -d/-s/-r` (or the linked ELF) instead.

## Pass 2: float types (commits 13d8b1bc, 673efe64)

Class C showed five PLW.txt fields typed `s32` that code reads and writes as `f32`: unk_054 (56 f32 accesses), unk_058 (62), and scale_x/y/z (17/16/16). Their existing named uses were all integer stores of float bit patterns, e.g. `scale_x = 0x3F800000` (1.0f), which compile to a plain `sw`. A plain retype would turn those into int-to-float conversions.

- PLW.txt now makes each field `f32` with a same-offset `s32 <name>_bits` overlay, and plw.h is regenerated. The 440 integer uses in 65 TUs were renamed to `*_bits`, keeping their type. Full ninja: byte-identical.
- Then the same-type swaps were rerun across all TUs except cs_151DB0, with the objdump check per TU. 18 TUs kept, M2C_FIELD 10,992 → 10,826 (−166), full ninja byte-identical, game INCLUDE_ASM 972 → 972.
- ge now passes in full. Its pass-1 failure came from mixing named members with raw `f32` M2C_FIELD stores at 0x54/0x58 in ge_model_020: once all of them are named, MWCC keeps the original constant-load order. Rewriting a function partly can break where rewriting it fully does not.
- dm06, pls1e and pls22 still change codegen and stay as M2C_FIELD.
- 0x30-0x50 and 0x60-0x78 (already `f32`) were handled in pass 3.

## Pass 3: `_bits` overlays on existing f32 fields (commit 760e0ea1)

- PLW.txt: unk_030/034/038/048/04C/050, alpha and unk_070/074/078 each get an `s32 <name>_bits` overlay for their raw float-bit stores. The header change alone builds byte-identical.
- The rewriter now also targets overlay members when exactly one member at that offset has the access type. That covers the new `_bits` views and existing unions such as pos_x/pos_y/pos_x_frac.
- 39 TUs kept, M2C_FIELD 10,826 → 10,719 (−107), full ninja byte-identical, game INCLUDE_ASM 972 → 972. dm06, pls1e and pls22 still change codegen; cs_151DB0 skipped.

## Pass 4: new fields at unnamed offsets (commit 6dcde023)

Candidates: offsets outside 0x3C0-0x3FF that no PLW.txt field covers but that M2C_FIELD reaches on a `PLW *` base. Script try/scratch/d10/gaps.py found 60. A field was added only when every access has one width. It takes the majority type, gets an `s32 _bits` overlay when an `f32` field also sees `s32` stores, and its comment cites the access counts and user functions with addresses (meaning UNVERIFIED).

- **Added (17):** unk_046 (s16), unk_05C / unk_07C / unk_080 / unk_084 (f32 + `_bits`), unk_1A5 (s8), unk_20C, unk_23A (s16), unk_388 / unk_38C / unk_390 (void *, rate tables), unk_394 (s32 *), unk_546 (s16). The header change builds byte-identical.
- Swaps in 27 TUs: M2C_FIELD 10,719 → 10,541 (−178), full ninja byte-identical. dm06, pls1e and pls22 stay raw; cs_151DB0 skipped.
- **Skipped (43):**
  - 0xA8 has mixed widths; 0xC2 overlaps the new 0xC0.
  - 41 fall inside a generated filler array (`s8 unk_XXX[n]`) that src/ indexes directly, e.g. `var_s1->unk_518[0x16]`. Adding a field splits and renames the filler, so those references stop compiling.
  - The fillers involved carry 1,826 constant-index references in 174 files, which a remap pass could rewrite to the new field or shifted filler. Another 25 use variable indexes (`unk_518[0xC + var_s1]`, `unk_558` decays), which pins the 0x518 and 0x558 fillers.

Running total for D10: 11,754 → 10,541 (−1,213).

## Drafts and parking (2026-11-23)

Pass 2 retyped scale_x/y/z, unk_054 and unk_058 to `f32`, which changed the meaning of saved drafts written against the old header: `wk->scale_x = 0x3F800000` became an int-to-float conversion. The renames were also applied to the drafts of the 55 still-unmatched functions that used them:
- 110 files in try/am (backups in try/scratch/d10/drafts_backup).
- Their best drafts in matching.db: a new `drafts` row, `best_draft_text`/`best_draft_sha` repointed, and a `draft_renamed` event on each target.
- Spot check with tucmp: pshl0e_000_int 4, pshl2c_00_int 8, pshl23_int 6 and pls2d_fr6_int 30 diff lines all compile. Stored best_diff values (4/8/10/28) come from isolated scoring.

D10 was then parked (status Backlog): the passes improve readability and header types but do not move game INCLUDE_ASM, and each needs the src/ row.


## Pass 5: proven PLW bases (2026-12-08)

`M2C_FIELD(` in src/*.c: 12,840 → 8,595 (pl/pls/pshl/pet/pit TUs) → 5,980 (other game TUs) → 5,756 (cs_151DB0, tk_306FE0, tk_329BE0, tk_32FD80). Full `ninja` is byte-identical after each step. PLW.txt and plw.h are unchanged.

A `void *`/`s32`/`u8 *` parameter or local became `PLW *` only when a fixed-point search over all of src/ proved it. No evidence came from the offsets used or from what the callee does with the pointer. The evidence classes, with the variables each one proved on the starting tree:

| Class | Variables | Evidence |
|---|---:|---|
| caller | 990 | a call passes a proven `PLW *`; no call passes a constant, another struct or an address |
| assigned (locals) | 426 | every assignment is 0 or a proven PLW: `wk->owner`/`opp`/`link`, another proven variable, a function that returns one, `Pull_work`/`Pull_hitck` (objects in the PLW layout, D16) |
| table | 85 | the function is in a dispatch table (asm/data `.word` lists) whose call passes a proven PLW |
| live table, live caller | 315 | the same, but the matched call has no arguments and the callee reads the caller's `$a0`, its proven first parameter (the rule `live_args.py` applies in the port) |
| move routine | 69 | stored in `move` (0x10) of a proven work; `Work_move`/`Hitck_move` (src/pull.c) call it with that work |

A live `$a0` is accepted at any argument-less call, also after another call, as in the port. A variable was rejected if it is stepped, subscripted, dereferenced, used in bit operations or has its address taken. Cross-check: no proven base reaches past 0x5D0. UI works reuse some 0x90-0xA8 fields at other widths; those uses stay raw.

Swaps: same type; same width with other signedness (a read gets the cast, `(u8) wk->dir`; a plain store needs none); `void *` against a pointer member; handlers whose type differs from `move` get a `(void (*)(PLW *))` cast. Prototypes in the same TU follow the definition. Byte arithmetic on a retyped `s32` keeps its cast: `(s32) arg0 + 0x2C8`.

- **Check per TU:** compile with the ninja rule, compare `objdump -dr` and `-s -r` with the old object. On a difference the function's lines are bisected, then the function is dropped.
- **Float constants again:** in cs_151DB0, tk_306FE0, tk_329BE0 and tk_32FD80 the whole-TU rewrite changed the object even with the differing function left raw (in the two tk TUs looked at, the order of float constant loads). Bisecting by function kept all but 9 functions.
- **64-bit slice:** `slicetest` caught `(s32) arg0` passed to the K&R `CpSnd_cm_vo_Req` (pl_2BD270), which truncates a host pointer; its prototypes now say `PLW *`.
- **Port:** `wasm_fix.py` `LAST_RESULTS` for pls1b and cmd (`CHG_CK_SHOT`) follow the new text.

Left on proven PLW bases (922): 397 at offsets without a field (0x100/0x104 f32, 0xC0, fillers; see pass 4), 262 with another type or width (96 of them 0x10 handlers stored as data pointers), 175 in 0x3C0-0x3FF (R99 keeps them raw, the user's decision), 87 that change codegen or sit in skipped functions, 1 variable offset. The other 4,800 or so are not proven PLW: `Sys` about 2,050, the rest command buffers, tables, other structs and library TUs.
