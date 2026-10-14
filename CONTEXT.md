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
- 2026-10-14: byte-identical; flags -O3,p. Phase 2: hit detection + damage fully matched in src/dm.c (hit_range_ck, pl_ck_sub, hit_checker, hit_check_sub, dm_data_set, damage_set, calc_main, atck_calc, def_calc, kezuri_calc, total_calc, grd_enable_ck, no_guard_sub, hs_timer_set, at_shl_ck, hit_mark_set/sub/head/body/foot); src/pl22.c (pl22_win*, cmd_sp_upper_ck). Compiler tables anywhere in a section can live in C (config/c_data.txt). PLW (0x5D0 bytes)/SYS generated from include/fields/*.txt. Character data files decoded (NOTES "Character data files"): tools/afs.py + tools/framedata.py dump per-character frames/hurtboxes/attack boxes from AFS02 into assets/. Character names (up_name) and animation kinds mapped (NOTES; framedata.py labels moves; tools/charset_calls.py). Special numbers resolved (74% of special animations labelled). Next: unlabelled specials (throws/supers started from tables or shared code), command normals (kind 3 >= 30), kinds 0/1 details; hurt-set bytes 3..7 and box table 3, remaining ATKBOX bytes; keep matching dm/pl code.
