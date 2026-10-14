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
- Gotcha: NEVER `pkill -f wibo` while other sessions/agents run - it kills their compiles (fake `compile` results). Worktrees symlink the shared asm/: a splat re-split from a worktree with newer src deletes .s files main still needs (re-run configure.py + ninja; avoid re-splitting from worktrees).
- Gotcha: compiling a TU by hand with mwccgap/wibo outside ninja often HANGS on compile errors (subprocess timeout leaves wibo orphaned). To read errors, apply the draft and run `ninja` (restore the file after); see try/am_diag2.py. Kill stragglers with `pkill -f wibo`.
- Next (priority): (1) results.txt has 270 `diff=3` (+29 diff=2, 22 diff=4) near misses - likely ONE systematic cause (prologue/epilogue/scheduling); diagnose a few with asm-differ and fix the draft generator. (2) `automatch.py try --max 20` then 30 on game TUs + apply, delegated to an agent in a worktree. (3) decomp-permuter (tools/decomp-permuter) for remaining near misses + hit_back_sub regswap. (4) If the goal is game understanding: M2C_FIELD -> PLW field names, Dhalsim/Honda command normals, frame data vs training mode.
