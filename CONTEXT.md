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

## Current state
- 2026-10-14: byte-identical rebuild; flags -O3,p; re-split path verified (c_data.txt strip works). Phase 2 started: hit detection model decoded (NOTES "Hit detection model"): HITBOX/ATKBOX/HITPOS/PL_FRAME + PLW fields in include/plw.h with offset asserts. Matched: pl22_win*, cmd_sp_upper_ck (src/pl22.c); hit_range_ck, hit_mark_head/body/foot (src/dm.c). Next: pl_ck_sub (name the pre-check fields), hit_mark_set/sub, dm_data_set (damage/hitstun from ATKBOX), then where hurt_tbl/atk_tbl/frame are loaded (pl_char_set / animation → frame data).
