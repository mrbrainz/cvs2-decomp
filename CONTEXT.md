# CONTEXT.md — handoff doc for any LLM or human

Read this first. It is tool-neutral: Claude Code, other LLM agents and humans follow the same rules. Keep it short. Per-session detail goes in docs/HISTORY.md, not here.

## Start here
1. Read this file, then NOTES.md for the area you work on (build, compiler, splat, automatch). Mechanics: docs/mechanics.md, character data: docs/chardata.md, assets: docs/assets.md, port: port/README.md + port/FLIB.md + port/READINESS.md.
2. Check the **Ownership** table. Claim a row before editing; don't edit files another row owns.
3. Know what "done" means: see **Verify**.
4. End with the **Handoff template** (append to docs/HISTORY.md, update **Status** here).

Local-only inputs: `disc/` (the user's own disc image + ELF), `asm/`, `build/`, `assets/`, `tools/compilers/` are gitignored and exist only on the user's machine. Without them you cannot build: say so and ask; don't guess results.

## Project
Personal study decompilation of **Capcom vs. SNK 2 (PS2, NTSC-U SLUS-20246)** from the user's own disc.
- Aim 1: understand game logic (hitboxes, frame data, move state machines, grooves, CPU AI).
- Aim 2: full 1:1 matching decomp, then a native port (port/).
- Host: macOS, Apple Silicon. MWCC runs via wibo (`tools/mwcc.sh`); x86-only extras via Docker `linux/amd64` (colima).

## Status (update at the end of every session)
- Keep this section to ~5 short lines of current state. Per-session findings go in docs/HISTORY.md and the area docs, not here.
- Matching: byte-identical build. **6,665 INCLUDE_ASM left** of 11,889 functions (~43.9%; s69 ScrollMainMove, check, oshi_move). Hand matches: STATUS.md; bulk: tools/automatch.py (NOTES "Batch matching").
- Mechanics/Data: s70 RE: hit-stop +0x14D=10 at tick 798 (P countdown 799–808, Q 800–809); +0x1A4 stays zero through 859, same with plt_move/camera_move and sw_set fed Psw (docs/mechanics.md). Hit/guard/stun, inputs, grooves, CPU AI, special/super gates, throws, walk ops documented (docs/mechanics.md, docs/chardata.md). Frame data: `tools/framedata.py export --json`, 2,804 moves (Yuri/Iori super last-hit adv incl. Safe Fall / Tactical Recovery, session 52); viewer artifact private v13 (Safe Fall / Tactical Recovery, session 52d). Runtime traces via tools/ee_interp.py; s60r: real player_move + pl_lever_set; Q jumping from a fed pad word is airborne at P's cond 4 → Honda act23 at update 757 (no-input/late-press controls: none). Hooks Rnd + memset; frame/game trace UNVERIFIED.
- Port: static recomp ABI/probe stops at flInitialize 0x134D00 (s70r, READINESS 7.6); all native flib shims done; slice tests **6,716/6,716** (s70p ScrollMainMove real in scheduler copy, check/oshi_move next; s66r: check/oshi_move/ScrollMainMove all asm, next real callee blocked on Match; s66q plt_move real in the scheduler copy; s66p plt_move closure, fade_col_set/calc_col_00 host bodies) (s60p matched game_move_sub contract: 624 explicit-double scenarios; s61p/q real SerifuMove/screen_fade_ck/fog_move, nine direct doubles + serifu_move_sub left; orchestration only). Countdown-only helper and generic 0..9 port_work_step unchanged. s58p nine direct asm holes/native initialization blockers remain; full frame not integrated. `make -C port test` OK. No boot path yet.
- Port 3D s66c: independent orphan A/B and descriptor-table write watches configured enabled (Write+Log, no Change); paused 0x10258C unchanged. Same-value/alias/width coverage, queue provenance and orphan ownership unverified; roots 0x00F71340 / 0x00FF1340 remain distinct END/QWC2 snapshots. No wiring (port/FLIB.md).
- Last updated: 2026-10-26 (s66: +31 via switch-sort/ternary-flip variants, calc_col_00). Detail archived in docs/HISTORY.md "Status archive 2026-10-25".

## Next (top 5; one line each, detail in the named doc)
1. Match: s66 +31; fade_col_set 30-line regalloc (permute with includes), calc_col_01..03/set_col_* still asm (HISTORY s66). Then regroup diff 3–8 classes (try/s59_groups.txt), check draft call arity/prototypes vs TU first. NOTES "Batch matching" session 61. Parked: em_read603/629, rate_add_sub, hit_back_sub.
2. Port recomp: ABI + 6/30 init thunks, 423 guest bodies linked (s70r); main stops at flInitialize 0x134D00 (guest heap/global bootstrap missing), title 0x3583D0 not reached. Next: guest FMS/TmpBuff + global sync (READINESS 7.6, port/recomp/ABI.md).
3. Port: context-2 ramp order + mixed-scene depth (ids 1/6 weighted/toon unreachable from disc data, FLIB "Shader-key trace"; VU-reference checks only); set02_ef_move + ef_ikari type00/01 bodies so port_work_step runs spawned effects (READINESS s53c).
4. PLW cleanup after matching pauses: M2C_FIELD -> members, 0x3C0-0x3FF unions, byte-identical.
5. RE/Data: ee_interp keep_pw consumer + 0B00 emitters, 0223 runtime lifetime, Kyo input paths in viewer (docs/mechanics.md, docs/chardata.md).

## Token budget (all sessions; plan limits are shared across every session)
- Check usage at the start and after each milestone (Claude: `get_usage`). At >=70% of the 5-hour limit or context: commit and write the HISTORY handoff now, then continue. At >=85%: finish the current step, hand off, stop. Don't start a new sub-task.
- Never print bulk data: pipe through `tail -20`, `grep -c`, `head`; `ninja 2>&1 | tail -5`. Read files with offset/limit. Don't re-read files you just edited or re-derive facts already in docs/.
- Long sweeps run in the background, logging to try/sNN_*.log; check summary lines only.
- Subagents only for read-only fan-out, with a short brief and a cheaper model. Mechanical work (sweeps, output-identical tooling) on a lighter model/effort.
- Prompts name exact files/sections to read and one milestone per session, so it commits before any limit.

## Open decisions (ask the user)
- SDK/CRI ADX libraries stay as asm for matching (ee-gcc 2.9-ee-991111 -O2 -G0 matches them; GCC ninja rule possible, not planned). Parked branches: claude/amazing-fermat-4f2dc5 (newlib/libgcc), claude/pensive-bohr-a48fc4 (ADX probe).
- Port route: finish decomp + 64-bit cleanup vs static recompilation vs i686 Docker build (needs an image pull: ask first). Recommendation (s67, READINESS 7.4): hybrid, EE static recomp with function-level HLE overrides (shim names via guest->host thunks) for boot/title; decomp swaps in recompiled bodies over time. s68: PS2Recomp built and translates all EE code (READINESS 7.5); recommendation unchanged, FPU rounding needs a patch.

## Ownership (claim before editing; one writer per row)
| Category | Area | Files | Owner | Status |
|---|---|---|---|---|
| Match | Matching / automatch | tools/automatch.py, try/am_bulk.py, src/*.c applies, tools/failfix.py | Codex/session 70 2026-10-26 | claimed |
| Match | Shared headers | include/fields/PLW.txt, include/plw.h | – | free (main/coordinator only) |
| RE | Mechanics docs | docs/mechanics.md | Codex/session 71 2026-10-26 | claimed |
| Data | Frame data | tools/framedata.py, docs/chardata.md | – | free |
| Port | Port render/draw | port/shims/host_draw.c, host_render.c, host_tex.c, host_ss.c | – | free |
| Port | Port 3D | port/shims/host_clay.c, host_motion.c | Codex/session 67c 2026-10-26 | claimed |
| Port | Port audio | port/shims/host_snd.c | – | free |
| Port | Port game slice / build | port/game/, port/tools/, port/Makefile | Claude/session 71p 2026-10-26 | claimed |
| Port | Static recomp | port/recomp/ (new dir), tools/recomp_*.py | Codex/session 71r 2026-10-26 | claimed |
| Data | Assets tools | tools/melt.py, tex.py, snd.py, clay.py, ss.py, em_dump.py, docs/assets.md | – | free |
Set Owner to `model/session name + date`, Status to `claimed`; reset to `–`/`free` when committed. Read-only work needs no claim.
Claim protocol (avoids clashes): one session per row, ever; `src/` and `ninja` runs on it belong only to the Match row. Commit the claim alone, path-limited: `git commit -m "CONTEXT: claim ..." -- CONTEXT.md`. On index.lock/commit failure wait 15 s and retry (never delete the lock). If the row is already claimed, stop and tell the user.

## Hard rules
- **Never commit** the ISO/ELF, extracted assets, splat asm/bin output, `.s` files, Ghidra DBs, or anything derived byte-for-byte from the disc. Run `tools/check_commit.sh` before committing (installed as a pre-commit hook: `git config core.hooksPath .githooks`). Never `git add -A` / `git add .` (asm/, disc/, .venv are symlinks in worktrees): add files by name.
- **Verify, don't guess.** Unconfirmed names get `maybe_`/`_UNK` or `UNVERIFIED`. Never invent struct layouts; record evidence (address + xref) for each field (PLW.txt comments, NOTES.md, docs/*).
- Ask the user before: installing large tools, pulling Docker images, changing system settings, deleting anything, rewriting git history, pushing.
- On blockers (compiler, VU microcode, overlays) present options; don't silently work around.
- Small commits per milestone.

## Verify (acceptance tests)
- `ninja` -> build ends with tools/check.py OK (byte-identical to the disc ELF). Full build ~48 s.
- `python3 tools/coverage.py --check` (baseline tools/coverage_baseline.json).
- INCLUDE_ASM count must not go up; state before/after numbers in the commit message.
- Port: `make -C port test` style targets for the shims you touched (smoke, spritetest, sndtest, setest, claytest, motiontest, slicetest).
- Docs-only/RE work: every claim has an address; guesses are marked UNVERIFIED.

## Do not
1. Never `pkill -f wibo` (or kill wibo broadly): it kills other agents' compiles. Kill only a specific orphaned PID.
2. Don't re-split with splat from a worktree: worktrees share the symlinked asm/, and a re-split deletes .s files main needs.
3. Don't compile a TU by hand with mwccgap/wibo on code with errors: it often hangs. Apply the draft, run `ninja`, restore the file (try/am_diag3.py does this in bulk).
4. Run MWCC with `</dev/null` in ad-hoc scripts (wibo hangs on an inherited tty/pipe).
5. Don't wait with `while pgrep -f name.py`: the loop matches itself. Use a tracked background job.
6. Never write `*/` in PLW.txt comments (they become C comments).
7. `try/` is gitignored scratch: tools that matter go in tools/.

## Conventions
- Session titles: start with the work category, then the topic: `Match: regroup diff 3-8`, `Port: VU1 specular + fog`, `RE: CPU AI opcodes`, `Data: framedata landing model`. Categories: **Match** (matching/automatch/src, shared headers), **Port** (port/), **RE** (read-only reverse engineering, docs/mechanics.md), **Data** (framedata, asset tools, extracted-data docs). Claude Code: set the session title; other tools: use it as the session/branch name. Use the same `Category: topic` in the HISTORY.md handoff entry.
- Names: `snake_case` game functions; keep SDK names (`sceGsSyncV`, `ADXT_*`, `fl*`). Unknowns: `func_XXXXXXXX` / `D_XXXXXXXX` (splat), PLW fields `unk_XXX` until named.
- Ghidra (local, ignored) is never the source of truth: sync names to config/symbol_addrs.txt.
- PLW.txt syntax: `OFF TYPE NAME  # comment`; types may contain spaces (name = last token); `(*)` = function pointer; an offset written `0x03E+` overlays the previous field (anonymous union). Regenerate plw.h with tools/gen_struct.py; rewrite accesses with tools/plw_fields.py / tools/plw_type.py.
- Commits: `area: what changed, +N matched (X INCLUDE_ASM)`. End with a co-author trailer naming the model that did the work (e.g. `Co-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>`, or the other model's equivalent).
- Compiler: MWCC 2.4.1.01, flags `-O3,p` (NOTES "Compiler flags").

## Per-function workflow
m2c -> clean C (names/types) -> compile with MWCC `-O3,p` -> compare (tools/cmpfn.py, tools/tucmp.py TU FN DRAFT.c, objdiff) -> iterate -> log hand matches in STATUS.md. Bulk: `tools/automatch.py try`/`apply`/`retry-changed` (NOTES "Batch matching").

## Glossary
- **PLW** player/object work struct (include/fields/PLW.txt -> include/plw.h); **wk** the usual `PLW *` variable; shells/effects are PLWs too.
- **lever / lever2** input words relative to own facing / to the opponent side (docs/mechanics.md "Input words"). 0x700 punches, 0x070 kicks.
- **Grooves** C/A/P/S/N/K fighting styles (docs/mechanics.md "Groove system").
- **TU** translation unit = one src/*.c file (570, inferred by tools/find_files.py).
- **INCLUDE_ASM** a function still in asm, spliced into the C build.
- **M2C_FIELD(x, T *, off)** m2c's raw field access; replaced by named PLW members when typed.
- **automatch** results: `MATCH`, `diff N` (N differing insns), `compile` (MWCC error), `m2c` (decompiler failure), `fail` (matched alone, failed in its TU). A **variant** is a code->code transform tried on a draft; a **draft** is m2c output + fixups.
- **shim** host (macOS) reimplementation of a PS2 library/flib function in port/shims/.
- **flib** the game's own framework layer (`fl*` functions) between game code and the SDK.

## Handoff template (append to docs/HISTORY.md; update Status + Ownership here)
```
- YYYY-MM-DD (session N, area; model): what was done (commits). Numbers before -> after (INCLUDE_ASM, matches, tests). Uncommitted: files or "none". Running jobs: none / what + how to check. Next: 1-3 concrete steps. Released claims: rows.
```
Offer a ready-to-paste handoff prompt when a session gets long or after a milestone: point to CONTEXT.md/NOTES.md/STATUS.md, current state, exact next steps, uncommitted changes, running jobs.

## Tool-specific notes
- Claude Code: CLAUDE.md includes this file. Parallel work = separate sessions or worktrees under .claude/worktrees/; one writer per Ownership row. Delegate grunt work (batch sweeps, tooling with an output-identical check, read-only surveys) with a brief naming allowed files, verification and expected numbers.
- Other agents: AGENTS.md points here. Same rules; claim rows in the Ownership table by editing and committing it.
- Token hygiene: see "Token budget" above.
