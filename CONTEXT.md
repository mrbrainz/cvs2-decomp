# CONTEXT.md — LLM handoff doc

Read this first in every new conversation. Keep it short; update "Current state" at the end of each session.

## Project
Personal study decompilation of **Capcom vs. SNK 2 (PS2)** from the user's own disc image.
- Aim 1: understand game logic (hitboxes, frame data, move state machines).
- Aim 2 (upgraded 2026-10-14): full 1:1 matching decomp, to enable future ports.
- Host: macOS, Apple Silicon (arm64). x86-only tools run in Docker `linux/amd64`.

## Hard rules
- Never commit the ISO, ELF, extracted assets, or anything derived byte-for-byte from them (splat asm/bin output, Ghidra DBs). Check `.gitignore` before every commit.
- Verify, don't guess. Unconfirmed names get a `_UNK`/`maybe_` prefix or `// UNVERIFIED` comment. Never invent struct layouts; record evidence (address + xref) for each field in NOTES.md.
- Ask the user before installing large tools, changing system settings, or deleting anything.
- On blockers (compiler unavailable, VU microcode, overlays), present options; don't silently work around.
- Small git commits per milestone.
- Session handoff: when the conversation gets long (heavy context/token usage, many long tool outputs, or after a major milestone), proactively offer a ready-to-paste handoff prompt for a new session. It must: point to CONTEXT.md/NOTES.md/STATUS.md, summarise current state and in-progress work, list the exact next steps, and note any uncommitted changes or running jobs. Update "Current state" below first.
- Token efficiency: prefer targeted commands (`grep`, `head`, `readelf` on specific sections) over dumping large outputs; summarise findings into NOTES.md rather than re-deriving them.

## Ghidra practices (community norms)
- Ghidra + `ghidra-emotionengine-reloaded` (match plugin release to Ghidra version).
- Shared truth lives in the repo as text (symbol_addrs.txt, NOTES.md), not in the .gpr; Ghidra project is local/ignored.
- Names: `snake_case` for functions in game code, keep original SDK names (`sceGsSyncV`, etc.) when identified by signature/ps2sdk. Prefix unknowns `func_XXXXXXXX` / `D_XXXXXXXX` (splat convention) until verified.
- Sync names Ghidra → `config/symbol_addrs.txt` so splat/m2c see them.

## Layout (planned)
```
config/        splat yaml, symbol_addrs.txt
tools/         configure.py, helper scripts, Dockerfile for EE-GCC
src/           decompiled C
include/       headers, structs
asm/ build/ disc/ assets/   (generated / user-supplied — gitignored)
NOTES.md       findings: compiler+flags, memory map, structs, conventions
STATUS.md      per-function tracking: matched | close | functional | unknown
```

## Per-function workflow
m2c → clean C (names/types) → compile with original compiler/flags → objdiff → iterate → log in STATUS.md.
Bulk: `tools/automatch.py try/apply` (NOTES "Batch matching") for small functions; STATUS.md lists hand-matched functions only.

## Delegation & token economy
Main session = decisions, reverse-engineering insight, reviewing results. Hand self-contained grunt work to agents (own worktree, cheaper model where possible) with a written brief: files allowed to touch, how to verify, what to report. Good candidates:
- Tooling with an objective check: speedups/refactors of tools/*.py verified by "output identical to baseline" (the framedata cache agent did this in ~5 min, 5% of session tokens).
- Batch runs: `automatch.py try/apply` sweeps, framedata/coverage regeneration, re-splits + rebuild checks. Run in background; read only the summary lines (counts, FAIL list), never full logs.
- Mechanical matching: register-swap / near-miss functions (permuter in tools/decomp-permuter), cleanup of applied m2c drafts (M2C_FIELD -> named PLW fields) per TU, verified by `ninja` byte-identical.
- Survey/inventory work: "which TUs/functions use X", call-site tables, struct-field evidence gathering into NOTES (read-only agents; ask for a short table back).
Keep in main session: interpreting game mechanics, struct/field naming decisions, anything that edits shared headers (include/plw.h, PLW.txt) unless one agent owns them.
Rules: one writer per set of files (agents in worktrees, merge after reviewing the diff stat); agents must not `git add -A` (symlinked asm/disc/.venv); briefs say the expected numbers so regressions are obvious; `tools/coverage.py --check` and `ninja` are the acceptance tests.
Token hygiene: pipe long outputs through `tail`/`grep -c`/summaries; write analysis scripts to try/ or the scratchpad instead of pasting big heredocs repeatedly; prefer `framedata.py all` + `coverage.py` over re-dumping characters; start a new session (handoff prompt) after each major milestone — long sessions re-read their whole history every step.

## Current state
- 2026-10-14 (session 2): byte-identical, flags -O3,p. ~1,040 functions matched: hand-matched in src/dm.c, src/pl22.c, src/pl_266FC0.c (STATUS.md) + 986 via tools/automatch.py (NOTES "Batch matching"; raw m2c style, cleanup pending). Hit/guard/stun pipeline decoded (NOTES "Hitstun / blockstun / pushback", reaction dispatch, counter hit). framedata.py: startup/active/recovery/advantage, specials/projectiles/effects/command normals labelled; `framedata.py all` + `tools/coverage.py --check` (baseline in tools/coverage_baseline.json). Remaining game-code candidates: ~11,000 (`tools/candidates.py --game`).
- 2026-10-14 (session 3): +691 via automatch apply (7b2514f, aa35497) -> ~1,730 matched, ~12,150 INCLUDE_ASM left. `_apply_one` fixes: needed decls go directly above the draft (some TUs define M2C typedefs mid-file); fn-pointer decl names read from "(*name"; stale placeholder protos ("s32 fn();") replaced by the draft's; inlined m2c.h #defines carried over. 48 drafts still fail (one-offs, e.g. dm_down call/signature clash) - leave for permuter/manual.
- 2026-10-14 (session 4): +2,264 matched -> 9887 INCLUDE_ASM left. Fixes: gp-relative tables/globals declared sized (.sdata, 262 diff=3 near misses); pass-through variant re-declares weak draft protos; void* arithmetic -> u8*. automatch is now fast: `try --jobs N` (parallel, ~7x; default cpu-2) and `apply` batches per TU with bisection (one ninja per TU). Sweeps done to --max 30. Left: ~500 `compile` + ~440 diff at <=30 instrs; 8 PLW s8 fields read with lbu (field signedness, plw.h).
- 2026-10-14 (session 5): +200 at <=30 (e2fcd30): automatch ctx_decls (cross-TU externs), NULL, s64 sign-extension casts (NOTES "Batch matching"). PLW 0x3C4/0x3C7/0x3C9/0x4A5/0x4B2 split out of the unk_3C2 gap as u8 (e18239c); per-character scratch: pl0c/pls1e read them signed via `(s8)` casts. Rebase pad refs after splitting a gap with try/rebase_pad.py. Sweep --max 50: +749 -> 8,938 INCLUDE_ASM left. Game near misses <= 30 are a long tail now (NOTES).
- 2026-10-15 (session 6): +436 via automatch (try --max 100, all game TUs) -> 8,479 INCLUDE_ASM left. Fixups: `compound()` variant (`X = (T)(X op Y)` -> `X op= Y`; float operand order, u8 lb/lbu), uninitialized-local for m2c "Read from unset register" (m2c failures 547 -> 28), s64 sign-extended params -> narrow types, $f0 returns. Remaining classes + per-bucket counts in NOTES "Batch matching" (session 6 lines).
- 2026-10-15 (session 7): +9 -> 8,470 INCLUDE_ASM left. `automatch.py retry-changed --max N [--tu G] [--dry]`: regenerates drafts (m2c+fixups, no MWCC, ~45 min for all 5.3k non-MATCH) and re-scores only functions whose saved draft would change; `try --only FILE` re-tries a list. m2c IPA patch (tools/m2c-call-clobbers.patch, apply to tools/m2c with `git apply`): env M2C_CALL_CLOBBERS=try/am/call_clobbers.json (built by tools/call_clobbers.py: transitive written temps for 5,080 asm functions) keeps unclobbered regs live across `jal`. Used only as a 2nd m2c run when the first has "Read from unset register" (blanket use made 450 drafts worse: live $aN leak as extra call args). Result was small: 11 MATCH of 1,033 changed drafts; ~230 stale drafts scored worse under the current pipeline (old drafts predate PLW/context changes; not kept).
- 2026-10-15 (session 8): +0 (8,470 INCLUDE_ASM left). fixup trims call args to the callee's real param count on clobber-map drafts (`trim_call_args`: C prototype, else try/am/call_params.json = highest $aN read before written up to the first call, None if $f12-15 read). call_clobbers.py also disassembles build/SLUS_202.46.elf (C-matched functions): 6,857 known clobber sets (was 5,080), params for 13,814. `f64` -> `s64` fixup (m2c types 64-bit ld/sd copies f64; 54 compile errors). retry-changed: 118 then 660 changed drafts, 0 MATCH (493 diff, 167 compile). NOTE: `try --only` is NOT a CLI flag (only internal); try/am_diag3.py ignores args and splices ALL `compile` drafts into src/ + ninja (restore src with git checkout if interrupted).
- 2026-10-15 (session 9): +61 applied (8,409 INCLUDE_ASM left; 96 new MATCH in results, 35 failed in their TU). Diagnosed the 1,033 `compile` drafts (try/am_compile_diag.py -> try/am_compile_diag.txt, first MWCC error per draft): 519 illegal implicit conversion (282 int->void*, mostly undeclared callees like Pull_work returning implicit int; ptr+n into another pointer type), 71 `second half of s64` + 43 `sp` (m2c failures, unfixable by fixup), 59 illegal operand, 45 pointer/array required, 38 illegal type, 36 `s64` undefined (variant without m2c.h), 17 tk_eff_dummy, 12 saved_reg_s0. New in automatch `_score`: add m2c.h when s64/u64 used; `cast_repair` loop (<= 6 rounds) reads cmpfn's MWCC output (cmpfn now prints it on failure) and casts the assigned/returned value to `(void *)`/`(s32)`, or prototypes `void f();` for a TU function stored as a callback before its definition. fixup: `M2C_FIELD(x, s32 *, N) == wk` -> `PLW **` field (59 `illegal operand`); cast_repair also prototypes undefined identifiers typed `type:func` in config/symbol_addrs.txt and never called (draw_dm23, tk_eff_dummy, draw_wipe...; ~25). The `*_die` family (pshl19_03_die etc.) then compiles at diff=4 = the 'address CSE into delay slot' class (owner->[0x14] compare + store; 0x14 is inside PLW.unk_008[]). `retry-changed --recompile` re-scores `compile` rows whose first error cast_repair handles (pre-check: one compile per draft). retry-changed prints progress (the draft-check phase used to be silent for ~30 min). Sweeps: `retry-changed --max 100 --recompile` 84 MATCH (compile 1,033 -> 619), then `--recompile --compile-only` (only checks `compile` rows: ~3 min instead of ~40) +12 MATCH (compile -> 515). CRI ADX: built with EE-GCC and an older library than the RE4 GC decomp's sources -> keep as library asm (side-session notes adx-re4-feasibility.md).
- Gotcha: NEVER `pkill -f wibo` while other sessions/agents run - it kills their compiles (fake `compile` results). Worktrees symlink the shared asm/: a splat re-split from a worktree with newer src deletes .s files main still needs (re-run configure.py + ninja; avoid re-splitting from worktrees).
- Gotcha: compiling a TU by hand with mwccgap/wibo outside ninja often HANGS on compile errors (subprocess timeout leaves wibo orphaned). To read errors, apply the draft and run `ninja` (restore the file after); see try/am_diag3.py (whole `compile` list). Never `pkill -f wibo` (see above); kill only a specific orphaned PID.
- Gotcha: waiting on a script with `while pgrep -f name.py` never ends - the wait loop's own command line matches. Run long jobs as tracked background tasks instead of `&`.
- Next (priority): (1) the IPA/arg-trim line is exhausted (0 MATCH): move on. (2) "address CSE into delay slot" near-miss class (NOTES). (3) remaining compile classes (try/am_compile_diag.txt; re-run try/am_compile_diag.py after a sweep): illegal operand, pointer/array required, illegal type, tk_eff_dummy/saved_reg_* undefined; or declare pointer-returning callees at draft time in ctx_decls() instead of cast_repair. (4) permuter on diff<=5 (1,045 game functions). (5) M2C_FIELD -> PLW names.
- TODO (cross-session, 2026-10-15):
  - [ ] automatch session 10 (draft-time `void *f();` in ctx_decls) raised `compile` 515 -> 665: parked on branch wip/session10-ptr-protos (not on main). Only revisit if limited to callees whose return value is used as a pointer.
  - (parked) ee-gcc library matching: newlib/libgcc 142 funcs match (branch claude/amazing-fermat-4f2dc5 @ daeca76, try/libgcc), ADX probe tooling on claude/pensive-bohr-a48fc4. Not merged: libraries stay as asm.
  - (optional, low priority) Decision: SDK/CRI ADX libraries stay as asm for the matching decomp (the port replaces them with shims). ee-gcc 2.9-ee-991111 -O2 -G0 is known to match them (NOTES "CRI ADX: EE-GCC match"), so a GCC ninja rule is possible later, but it is not planned.
  - [ ] Port: port/ has the shim scaffold + real timing/pad (SDL2)/ADXF/AFS/fileio/memcard shims. fl* survey in port/FLIB.md (222 funcs, 0 decompiled; groups + shim order). Done: flib File (flFileWrite/flFileAppend, tested). Next: flib Memory (frame heap + TmpBuff ring; read fms* asm first), then Math, Pad decode.
  - [ ] Assets: tools/melt.py, tex.py, snd.py, clay.py extract LZ/TIM2/PIC/Tamsoft/ADX/AMO (NOTES "Asset formats"); nothing consumes them yet (port renderer).
  - [ ] Matching: "address CSE into delay slot" near-miss class; permuter on diff<=5; M2C_FIELD -> PLW names (see Next).
