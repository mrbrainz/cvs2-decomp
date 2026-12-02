# D46 Readability Pilot: `src/efct_286EF0.c` (2026-12-02)

Pilot before the D10, D47, and D48 readability sweeps: take one mid-sized game TU (`src/efct_286EF0.c`, 15 functions, 242 → 255 lines, not patched by `port/tools/wasm_fix.py`) and apply every class of readability change, checking `ninja` (full ELF byte identity) and `mipsel-linux-gnu-objdump -dr -s` against the HEAD object after each class.

## Per-class results on `src/efct_286EF0.c`

| Class | Changes applied | Object diff (`objdump -dr -s`) | Full `ninja` | Notes |
|---|---|---:|---|---|
| 1a. Pointer retyping | `void *` → `PLW *` (params & locals), `M2C_UNK` → `s32`, `pls24_set` return `s32` → `PLW *` | 0 lines | OK: byte-identical | Safe when byte-offset arithmetic is unchanged |
| 1b. Prototypes & implicit `$a0` | Full ANSI prototypes (`(PLW *)`, `(PLW *, s32)`), `Push_work(wk)`, `ef_char_move(wk)` | 0 lines | OK: byte-identical | Safe when `$a0` already holds `wk` at the call site |
| 2. `M2C_FIELD` → named members | 40 `M2C_FIELD` uses → `PLW` members + `((s32 *)anim)[3]`; removed `m2c.h` | 0 lines | OK: byte-identical | See D10 caveat below (~2% TU break rate) |
| 3. Local & parameter names | `arg0`/`arg1`/`temp_*` → `owner`, `wk`, `kind`, `anim`, `eff_anim` | 0 lines | OK: byte-identical | Purely lexical; MWCC ignores identifier names |
| 4. `#define`s & `enum`s | `#define` constants + `enum { EFCT24_INACTIVE, EFCT24_ACTIVE }` | 0 lines | OK: byte-identical | Both `#define` and `enum` lower to the same literals |
| 5. Struct copies & cast cleanup | Unified `V3f`/`V4f` copies (`*(V3f *)&wk->pos_fx_x = ...`), dropped redundant `(s8)`/`(s32)` casts | 0 lines | OK: byte-identical | Must preserve `V3f`/`V4f` struct-copy idiom |

## Codegen-breaking probes (scratch)

To measure what breaks byte identity, three intentionally unsafe edits were compiled against `base.o` in `try/scratch/d46/`:

| Probe | Change | Diff lines | Cause |
|---|---|---:|---|
| `var_explicit_args` | `Push_work(wk)` & `ef_char_move(wk)` with `PLW *` prototypes | 0 | `$a0` already held `wk`; no extra `move $a0` emitted |
| `var_field_copy` | Replace `*(V3f *)&wk->pos_fx_x = ...` with 3 field assignments | 221 | MWCC switches from `lwc1`/`swc1` (3×4-byte struct copy) to `lw`/`sw` + `lh`/`sh` |
| `var_signedness` | `(u8)wk->unk_022 == owner->frame->eff_no` (`s8` → `u8`) | 20 | Load width/sign changes from `lb` (`80830022`) to `lbu` (`90830022`) |

Combined with D10 (`docs/matching/plw-cleanup.md`):
- **Mixed raw/named `f32` accesses**: `ge` broke in Pass 1 because mixing named `f32` members with raw `M2C_FIELD` stores changed float constant load order; Pass 2 fixed it by naming all of them. `dm06`, `pls1e`, and `pls22` still change codegen on `M2C_FIELD` → `PLW` member swaps and stay raw.
- **Float bit patterns**: storing `0x3F800000` into an `f32` field emits `cvt.s.w` unless routed through the `s32 <name>_bits` union overlay.

## Rules for D10, D47, D48 sweeps

1. **Verify per TU, not just in bulk**: run `ninja` (and compare `objdump -dr -s` against HEAD `.o` when batching) after each class; revert any TU/function where codegen changes.
2. **Preserve struct copies**: keep `V3f`/`V4f` struct assignments (`*(V3f *)&...`) intact; never expand them to field-by-field copies.
3. **Preserve signedness and float-bit views**: never flip `s8`↔`u8` or `s16`↔`u16` without verifying `lb`/`lbu` and `lh`/`lhu`; keep `*_bits` overlays for raw float-bit integer stores.
4. **Lexical and constant cleanups are free**: renaming locals/parameters, adding `#define`s/`enum`s, and adding full ANSI prototypes are 100% byte-safe when types match.
5. **Native port coordination (`P150`, `wasm_fix.py`)**:
   - Before editing a TU, check `port/tools/wasm_fix.py` (`REDECL`, `ALIASES`, `SHORT_CALLS`, `TAIL_RESULTS`) — it patches TU copies by exact text and fails with `stale fix` if a matched line changes. Also check `port/game/*_holes.c`, `frame_state.c`, `shims/host_motion.c`, `tools/title_slice.c`, and `boot_slice.c` before renaming `unk_` fields in `PLW.txt`.
   - **P150 takeaway**: retyping `void *` → `PLW *`, giving `Push_work(PLW *)` / `ef_char_move(PLW *)` full prototypes, and passing explicit `wk` arguments where `$a0` already holds `wk` are byte-identical in MWCC and directly eliminate `live_args.py` / `wasm_fix.py` workarounds in the native port.
