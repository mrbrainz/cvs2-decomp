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
- Matching: byte-identical build. **6,830 INCLUDE_ASM left** (`git grep -c INCLUDE_ASM -- src`, summed). Hand-matched list: STATUS.md. Bulk matching: tools/automatch.py (NOTES "Batch matching").
- Mechanics RE: hit/guard/stun pipeline, input words, grooves (complete), CPU AI script interpreter + difficulty, special/super gates (all 48 dump headers), meter conds, attack words, numbered evade classes, walk ops, screen-bound/throw fields (docs/mechanics.md; em_dump.py labels moves). Frame data: `tools/framedata.py export --json` (2,804 moves; DP handlers for 11 characters plus Terry Crack Shoot, Yuri/Orochi Iori super-freeze sims with explicit `freeze` records (own-clock timing, advantages null; session 45; session 49: pls1f objects have no attack boxes, no collision while 0x1A4 set, held 0x14D = hitstop overwritten on hit; session 50: block adv after resume, last-hit block Yuri -29/-40/-40, Iori -38/-46/-46, hit adv null = knockdown), executed box timelines, deepest-hit jump-normal model), viewer artifact (private v10, 2,804 moves with freeze + Kyo input_paths details; session 49). Session 34 traces super-freeze dispatch and Kyo follow-up gates; session 39 audits outer CPU throw dispatch and inherited normal-attack fields (no additional standard throw entry found; runtime 0223 behaviour UNVERIFIED). Session 44: synthetic original-ELF traces (tools/ee_interp.py) of stale attack fields through 0223, reaction-script replacement (em_eye_set/eye_reset) and em_readb throw-failure fallback (stub-conditional). No new numerical overrides. Session 48: interpreter runs of em_yoke_ck/yoke_reset (own-routine gate, block per opp class), pl_nage_set success path, walk ops 0100-0107 exit ticks (0101 no timeout; 0103 ignores walk_stop_check). Session 49: pl_nage_on gates run for real (opp state/protection fields, inclusive range), super thresholds confirmed at runtime, stale lever 0x206 picks Zangief's throw variant / Chun-Li's air-throw direction.
- Port: flib shims for memory/files/math/pad/memcard/render/textures/2D draw (+fog)/sprite sets/clay+VU1 (incl. weighted diffuse/specular ids 1/6; real weighted draws still unverified)/motion sets/audio are done and tested on real data. Native game C: `make -C port slicetest` runs src/dm.c + src/pl_266FC0.c + src/pl_2BD270.c on arm64 (dm_data_set + weak no_guard_set reaction body + weak effect/gauge-hole bodies, 3,638 checks; weak dizzy/combo/difficulty eligibility bodies; real hit-voice bodies, pl_counter_sd is empty in retail); `make -C port nativeall` compiles all 570 TUs natively (tools/live_args.py snapshots tracked TUs and fixes live-$a0 0-arg calls; 67 flagged sites audited). Session 44: real GS dump confirms fogged clay (PRIM 0x7C, F 0..255); specular key 0x106 is never selected by game code (static scan), so pass 2 cannot be captured. Session 50: GS FOGCOL decoded per stage and fog F proven affine in w (rms 0.3 quantisation) against real dumps. Session 51: PRIM 0x7D = clipper fan output tags (FGE baked into param_0030-0032), host equivalent. No boot path yet; ~7k functions are still asm (trap stubs in the port). See port/READINESS.md section 6.
- Last updated: 2026-10-25.

## Next (top 5)
1. Matching: ~79 fail rows remain after session 37 (tools/failfix.py, +60): 21 BYTE diffs, arity mismatches (pl_rate_add, pl09_jump_sub, gc_bound_set), pointer/array-required and char* conversions inside expressions. Logs try/s37_rest.log (NOTES Batch matching). Optional: hit_back_sub (22 diff lines), then flat diff 3-8 classes (top 18).
2. Port feasibility: static recompilation of the remaining MIPS (PS2Recomp-style) linked with the shims; map the boot call graph to a first title-screen frame. Read-only survey first.
3. Port: validate a real weighted/toon draw and context-2 ramp inheritance; resolve mixed-scene depth truncation/ordering (session 37: all 49 clay descriptors use XYZF2; flip resets TEST_2, shader setup is cached) (FLIB.md has addresses). Top-byte-0 weighted ids 1/6 done; next game slice: match hit_back_sub (stun 12/17/21), effect holes done as weak bodies (session 47, port/game/fx_holes.c); super gauge path (super_add/calc, damage_point_set, sp_gauge_up_sub) too; next holes: ef_hit_comn, hit_efct_set, ef_ikari_set.
4. PLW cleanup (after matching sweeps pause): M2C_FIELD -> PLW members, 0x3C0-0x3FF per-character scratch unions, byte-identical.
5. Mechanics/frame data: CPU jump kind 0xFF00 unconditional attack suppression disproved statically; unused 0223 has no additional standard throw entry in outer-dispatch audit and skips kick/strength/lever decoding (docs/mechanics.md sessions 35/39; runtime lifetime UNVERIFIED); ee_interp: keep_pw consumer + which scripts emit 0B00 after a lever attack word (pl_nage_on/super/stale-lever done, session 49); Kyo input-path viewer support, further airborne hit-rule audits (docs/chardata.md sessions 31/34/40).

## Open decisions (ask the user)
- SDK/CRI ADX libraries stay as asm for matching (ee-gcc 2.9-ee-991111 -O2 -G0 matches them; GCC ninja rule possible, not planned). Parked branches: claude/amazing-fermat-4f2dc5 (newlib/libgcc), claude/pensive-bohr-a48fc4 (ADX probe).
- Port route: finish decomp + 64-bit cleanup vs static recompilation vs i686 Docker build (needs an image pull: ask first).

## Ownership (claim before editing; one writer per row)
| Category | Area | Files | Owner | Status |
|---|---|---|---|---|
| Match | Matching / automatch | tools/automatch.py, try/am_bulk.py, src/*.c applies, tools/failfix.py | – | free |
| Match | Shared headers | include/fields/PLW.txt, include/plw.h | – | free (main/coordinator only) |
| RE | Mechanics docs | docs/mechanics.md | – | free |
| Data | Frame data | tools/framedata.py, docs/chardata.md | Claude Opus 5.5 s51 2026-10-25 | claimed |
| Port | Port render/draw | port/shims/host_draw.c, host_render.c, host_tex.c, host_ss.c | – | free |
| Port | Port 3D | port/shims/host_clay.c, host_motion.c | – | free |
| Port | Port audio | port/shims/host_snd.c | – | free |
| Port | Port game slice / build | port/game/, port/tools/, port/Makefile | – | free |
| Data | Assets tools | tools/melt.py, tex.py, snd.py, clay.py, ss.py, em_dump.py, docs/assets.md | – | free |
Set Owner to `model/session name + date`, Status to `claimed`; reset to `–`/`free` when committed. Read-only work needs no claim.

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
- Token hygiene (all LLMs): pipe long outputs through `tail`/`grep -c`; write analysis scripts to try/; prefer `framedata.py all` + `coverage.py` over re-dumping data; summarise findings into the docs instead of re-deriving them.
