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
- Matching tooling: shared Codex/Claude queue and serial integration runner in tools/matching.py; common round prompt and recovery in docs/parallel-matching.md.
- Matching: byte-identical build. **6,585 INCLUDE_ASM left** of 11,889 functions (~44.5%; s85: automatch m2c-context fix + game-TU retry-changed +23; s85b proto fixes +6; shared queue rounds +9). Hand matches: STATUS.md; bulk: tools/automatch.py (NOTES "Batch matching").
- Mechanics/Data: s74b: all 146/146 +0x1A4 writers have demonstrated setting prefixes (B0 value gates + real callees incl. land_pos_ck2, pl_jump_sub, combo_calc, pshl26_set; synthetic char_set records); s75: PL_FRAME end flag is byte +1 (0x40 hold/0x80 jump, pl_char_move 0x1A3110), 20/20 B0 gates have shipped sources, gate = record index 1 in 19/20; s75d 60/60 stores fire via real spN0→spN1 for all strengths; s76 pl20 super: real com_ex_turn_ck (W+0x2F8 buf+5 window, C meter 0xA8) then real pl_main per frame, store W+0x1A4=1 on invocation 5; s76b natural 4646+K (60 back-charge frames, ≤11 frames per step) via real check_ok sets it from lever2/new-press input; s77 same in two-player player_move_main with raw pad through pl_lever_set, punch rejected; s78 real player_move (chr_dir_sub facing from W+0x3E, |dx|>8; Sys+0x124 skips input+move), store still kick+5, 4646+P → pl20_sp8; s79 Csw from real sw_data_conv_sub (Psw, cfg CS_Option_Work+0x20 synthetic), store still kick+5; Sys+0x124 = slow-motion skip (game_move_sub/slow_time_set), not the super freeze; s80 (static): super freeze = W+0x1A4 itself, game_move_sub lbu 0x193E44/0x193E4C skips stage_set_move/Hitck_move/Work_move 0x80,1,4,7 (not executed, UNVERIFIED); s81 freeze length: set call 70 → pl20_sp72 clear 0x232704 call 119 (50 calls, shipped anim 0x31 records 7×3+29 with B0 −1), super_time_set str 2 → W+0x141=18, opp+0x14D=6. s82: real game_move_sub run with W+0x1A4=1 skips stage_set_move, Hitck_move(a0 0x80), Work_move 1/4/7 (callees stubbed); W+0x141 18→0 by timer_dec_sub 0x26832C (call 137), opp+0x14D 6→0 by pl_move0 0x268698 (call 124), read by pl_special_ck 0x273E50. s83: opp+0x14D = post-super hitstop on P1 (all reads in P1's call; pl_special_ck 0x273E54 skips oricom/max/blocking/jd on calls 119..124; s83b special_req_ck 0x299BB0 = either player's +0x1A4, per-char special check 0x273E30 runs before both gates; P1 kick ignored call 122, normal on 130). s84: real Ryu fireball (pl00_sp11 → pshl00_set, real check → pshl_pl_check → vs_no_hit_ck) passes through the super user on calls 119..136 (bnez W+0x141 at 0x1467B8 taken, v0 0); Z141 control hits on 121 (pshl_pl_hit 0x14D070); s84b same via real game_move_sub (freeze read after player_move: call 70 frozen, 119 full); s84c same with real ScrollInit edges ±0xC0; s84d same with real pl_init (only W+0 writer 0x267710 =1; its W+5=7 cleared by hand); W+0 writer pl_init 0x267710 (=1); Synthetic mapped records, no stubs; setting functions/full frames not completed. s71 countdown is 50 invocations, not verified frames; collision/scheduler gates unchanged (docs/mechanics.md). Frame data: tools/framedata.py export --json, 2,804 moves.
- Port: s84r main runs under EeScheduler through flInitialize, CS_InitLoad, auto_load (scripted pad CVS2_PROBE_PAD answers the memcard prompt) and MainDemo demo_adx and the rank demo; s84r2 Start (pad 700:0008:6) -> TitleLogoDispInit 0x3583D0; s84r3 second Start (900:0008:6) -> main menu (Sys 3 3 0 0, cs_main_menu), 1608 flips in 200 s, no missing target, 1367 guest bodies/13 boundaries; s84r4 Cross presses run groove/character/ratio select to the wipe-out (Sys 2 1 1 1, 3910 flips in 300 s, 1522 bodies); rendered output unchecked; Tamsnd sid 0 unbound (TSNDDRV thmsgbx:4 import, UNVERIFIED); static recomp guest FMS/TmpBuff + scalar globals implemented; partial flInitialize stops at IOP continuation 0x106648 (s71r, READINESS 7.6); all native flib shims done; slice tests **10,312/10,312** (s71p check + oshi_move real in scheduler copy as serifu_check/serifu_oshi_move; all three s69 candidates done; s70p ScrollMainMove real; s66r: check/oshi_move/ScrollMainMove all asm, next real callee blocked on Match; s66q plt_move real in the scheduler copy; s66p plt_move closure, fade_col_set/calc_col_00 host bodies) (s60p matched game_move_sub contract: 624 explicit-double scenarios; s61p/q real SerifuMove/screen_fade_ck/fog_move, nine direct doubles + serifu_move_sub left; orchestration only). Countdown-only helper and generic 0..9 port_work_step unchanged. s58p nine direct asm holes/native initialization blockers remain; full frame not integrated. `make -C port test` OK. No boot path yet.
- Port 3D s83c: unfiltered dequeue 0x123CEC a1=0x01075188 -> Step 0x123CF0 s1=0x00FF1340 verified. Historical s81c descriptor insertion matching dequeue/start and conditional semantics remain UNVERIFIED. Broad/insertion/selection temporary gaps restored; final explicit AX all five original Write/three Execute enabled, conditions empty, padded disabled. Paused 0x123CF0; no wiring. Next: fresh ordered trace (FLIB).
- Last updated: 2026-10-27 (shared queue round 6: three SRD getters diff=4, compiler register choice, +0; shared queue round 5: AR_free_material_all/pl01_sp42_1/pl_spin_sd +3, full-byte/coverage verified; nine SDK stubs blocked; shared queue round 4: three SDK syscall stubs blocked, +0; r2 integrated exbs_set03/dt_etc_set +2; shared queue round 3: exbs_set07/exbs_set11/Acc_PatchInfomation +3, full-byte/coverage verified; shared queue round: cmd_236236p_check +1, full-byte/coverage verified; shared matching queue: 11 safety tests + real concurrent jobs/integration/rollback verified, +0; s85b Match: TU proto fixes, +6; s84r4 Port: menu -> character/ratio select, +0; s85 Match: m2c-context fix + retry-changed game TUs, +23; s84d RE: real pl_init W+0, +0; s83c Port: unfiltered dequeue/load validated, +0; s82c Port: bounded same-slot revisit, matching dequeue UNVERIFIED, +0; s84c RE: real ScrollInit edges, +0; s81c handoff: match slot 0x0107440C before reuse; operating manual: CPU-tab automation workaround; s84b RE: shell run via real game_move_sub, +0; s81c Port: descriptor insertion + dequeue/start links, +0; s84 RE: fireball vs super user W+0x141, +0; s80c Port: padded exact SDL passed, +0; s84j Match: read012/read0c permuter, +0; s83k RE: Work_move groups run, +0; s84i Match: pl08_nml_p00 permuter, +0; s83j RE: Work_move groups 1/4/7 static, +0; s84r2 Port: Start -> TitleLogoDispInit, +0; s83i RE: vs_no_hit_ck blocked by W+0x141, +0; s84h Match: diff 3-4 survey, +0; s83h RE: throw completes after W+0x141 window, +0; s84g Match: diff 5-8 variant sweep, +1; s83g RE: throw rejected by W+0x141, +0; s84r Port: demo_adx00 + rank demo, +0; s84f Match: diff-2 by hand, +1; s84e Match: pair_variants, +2; s83f RE: W+0x141 throw/shell inv timer (static), +0; s84d Match: proto-drop fixup + default_else_block, +2; s83e RE: normals dropped in hitstop, +0; s84c Match: proto-clash drafts, +2; s79c Port: bounded live reinspection, +0; s83d RE: hitstop skips routine dispatch, +0; s83c RE: special delayed by P1 hitstop, +0; s78c Port: padded/broad reinspection, +0; s84b Match: 3 new automatch variants, +1; s84 Match: assign_in_if sweep + 2 signedness fixes, +7; s83b RE: special_req_ck = freeze flag, +0; s83 RE: pl_special_ck +0x14D = P1 hitstop, +0; s77c Port: descriptor reinspection, +0; operating manual: added macOS automation shortcuts; s76c Port: accessible-menu survey blocked, +0; s75c Port: window-geometry recovery blocked, +0; s74c Port: bounded UI blocker, +0; s73c Port: custom-pane recovery blocked, +0; s83b Match: automatch assign_in_if, dm24_work_set, +1; s82 RE: game_move_sub freeze branch run, +0; s83 Match: efct_set_k/free_set_0027FF30 assign-in-if, +2; s81 RE: super-freeze length 50 calls, +0; s82 Match: tk_eff_mv_01/02, +2; s78 RE: real player_move frame, +0; s79 RE: Psw→Csw + Sys+0x124, +0; s80 RE: super freeze = W+0x1A4 gate, +0; s80r/r2 Port: probe flip counter + scripted pad, MainDemo state 9, +0; s79 Match: stage_set_move, +1; s81 Match: calc_col_03 parked, +0; s72c Port: padded monitor setup blocked before validation, +0). Detail archived in docs/HISTORY.md.

## Next (top 5; one line each, detail in the named doc)
1. Match: s85 fixed automatch m2c context (TU-local typedef broke every try since s74) and re-ran game TUs (+23). s85b fixed 6 of 7 TU failures (prototype hoisting; pls17_set parked). Next: prototype hoisting as an _apply_one fixup, retry-changed over non-game TUs per --tu glob, then s70-era `m2c` rows. Parked: em_184520 read012/read0c, camera_init, set_col_00, calc_col_03, nml_p00 family, type00_mov_002B79A0. HISTORY s85.
2. Port recomp: s84r4 select runs to the wipe-out (pad 150:4000:4,700:0008:6,900:0008:6 + 4000:6 every 200 flips 1100..2700, 300 s); next: post-wipe state toward the first match, frame dump only when asked (READINESS 7.6 s84r4).
3. Port: context-2 ramp order + mixed-scene depth (ids 1/6 weighted/toon unreachable from disc data, FLIB "Shader-key trace"; VU-reference checks only); set02_ef_move + ef_ikari type00/01 bodies so port_work_step runs spawned effects (READINESS s53c).
4. PLW cleanup after matching pauses: M2C_FIELD -> members, 0x3C0-0x3FF unions, byte-identical.
5. RE/Data: s75: all 20 B0-gated +0x1A4 writers have shipped gate-value records in their spN0 anim; s75d: 60/60 (20 × L/M/H) B0-gated stores fire after real spN0→spN1 hand-over from shipped records (try/session75_chain.py); s76: pl20 super from real com_ex_turn_ck through real pl_main → pl_mv08 → pl20_special, store on invocation 5 (try/session76_frame.py); s76b natural 4646+K via real charge state machine (try/session76b_motion.py); s77: two-player real player_move_main + real Sys + raw pad via pl_lever_set (Csw), store still kick+5, punch rejected (try/session77_two.py); s78: real player_move 0x266FC0, facing from chr_dir_sub/pl_turn_set, store kick+5, Sys+0x124 gate shown, punch → pl20_sp8 stops at get_2d_pan FPU (try/session78_move.py); s79: real sw_data_conv_sub Psw→Csw, store kick+5; Sys+0x124 = slow-motion skip from slow_time_set 0x1482D0 via game_move_sub 0x193DF4 (try/session79_conv.py); s80: freeze = W+0x1A4 gate in game_move_sub 0x193E54 (static, try/session80_writes.py); s80b: cleared by pl20_sp72 0x232704 when anim B0 ≥ 0 (+super_time_set); s81: freeze = 50 calls (set 70, clear 119) from shipped anim 0x31 records, super_time_set executed (try/session81_freeze.py, sound stubs get_2d_pan/pl_spcom_sd); s82: game_move_sub branch executed (Hitck_move a0 0x80, Work_move 1/4/7 skipped), timer readers logged (try/session82_gms.py, session82_timers.py); s83: opp+0x14D = P1 hitstop, pl_special_ck own-+0x14D gate (try/session83_gate.py); s83c: P1 4c6K (back = raw 4/8 by W+0x1B6, flipped as P0 crosses) pressed in hitstop calls 119..124 is accepted (pl20_special_ck 0x2312A0 = 1, W+0x200 = 1, routine 1/0/7) but W+7 advances only on call 125 (try/session83_gate.py BK1); s83d: pl_move0 0x268620 skips the routine dispatch (jalr 0x268770) while own +0x14D != 0, so pl20_sp00 0x231D4C runs first on 125; s83e: normals via pl_atck_ck only from call 125, kick pressed in hitstop dropped; s83f (static): W+0x141 = throw + shell invulnerability timer (vs_no_hit_ck 0x146780, catch_check 0x296290 family); s83g: executed: P1 throw rejected at catch_check 0x2962AC/0x2962B0 while P0 W+0x141 != 0 (calls 128..134), s83h: with the shipped hit file (0x16C from pl_type_set 0x272AB8) the throw completes on calls 137+ (pl_nage_set, P1 1/2, P0 1/3); s83i: real vs_no_hit_ck 0x146780 on a P0 copy returns 0 on calls 119..136, 1 after; next: s83j (static): Work_move group 7 = stage st*_pull_sub, 4 = ef_piyo_set/st08_01_set, 1 = efct_set_k etc. (Pull_work a1 = group); s83k executed: real Work_move skips nodes of groups 1/4/7 at W+0x1A4=1 (try/session83_work.py); s84: real Ryu fireball vs P0 W+0x141: rejected at vs_no_hit_ck 0x1467B8 on calls 119..136, Z141 control hits on 121 (try/session84_shell.py; synthetic scroll edges, player_check stub); next: natural input→move dispatch and full animation/effect lifetime (docs/mechanics.md). Then keep_pw consumers / 0B00 emitters and Kyo viewer inputs.

## Token budget (all sessions; plan limits are shared across every session)
- Check usage at the start and after each milestone (Claude: `get_usage`). Context window: at >=70% commit and write the HISTORY handoff now, then continue; at >=85% finish the current step, hand off, stop. 5-hour plan limit (resets often, so run closer to it): at >=85% commit + handoff, then continue; at >=95% finish the current step, hand off, stop. Weekly limit: same as context. Don't start a new sub-task past a stop mark.
- Never print bulk data: pipe through `tail -20`, `grep -c`, `head`; `ninja 2>&1 | tail -5`. Read files with offset/limit. Don't re-read files you just edited or re-derive facts already in docs/.
- Long sweeps run in the background, logging to try/sNN_*.log; check summary lines only.
- Subagents may develop isolated matching candidates through tools/matching.py (docs/parallel-matching.md); shared-source integration stays serial. Other fan-out is read-only, with a short brief and a cheaper model. Mechanical work (sweeps, output-identical tooling) on a lighter model/effort.
- Prompts name exact files/sections to read and one milestone per session, so it commits before any limit.

## Open decisions (ask the user)
- SDK/CRI ADX libraries stay as asm for matching (ee-gcc 2.9-ee-991111 -O2 -G0 matches them; GCC ninja rule possible, not planned). Parked branches: claude/amazing-fermat-4f2dc5 (newlib/libgcc), claude/pensive-bohr-a48fc4 (ADX probe).
- Port route: finish decomp + 64-bit cleanup vs static recompilation vs i686 Docker build (needs an image pull: ask first). Recommendation (s67, READINESS 7.4): hybrid, EE static recomp with function-level HLE overrides (shim names via guest->host thunks) for boot/title; decomp swaps in recompiled bodies over time. s68: PS2Recomp built and translates all EE code (READINESS 7.5); recommendation unchanged, FPU rounding needs a patch.

## Ownership (claim before editing; one writer per row)
| Category | Area | Files | Owner | Status |
|---|---|---|---|---|
| Docs | Operating manual | CONTEXT.md tool-specific notes, docs/parallel-matching.md, docs/HISTORY.md handoff | Codex r8 2026-10-27 | claimed |
| Match | Matching / automatch | tools/matching.py, tools/test_matching.py, tools/automatch.py, tools/match_worker.py, tools/cmpfn.py, tools/tucmp.py, tools/test_match_isolation.py, try/am_bulk.py, src/*.c applies, tools/failfix.py | – | free |
| Match | Shared headers | include/fields/PLW.txt, include/plw.h | – | free (main/coordinator only) |
| RE | Mechanics docs | docs/mechanics.md | – | free |
| Data | Frame data | tools/framedata.py, docs/chardata.md | – | free |
| Port | Port render/draw | port/shims/host_draw.c, host_render.c, host_tex.c, host_ss.c | – | free |
| Port | Port 3D | port/shims/host_clay.c, host_motion.c | – | free |
| Port | Port audio | port/shims/host_snd.c | – | free |
| Port | Port game slice / build | port/game/, port/tools/, port/Makefile | – | free |
| Port | Static recomp | port/recomp/ (new dir), tools/recomp_*.py | – | free |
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
3. Workers may compile isolated TU copies with tools/tucmp.py (docs/parallel-matching.md). Don't compile a shared TU by hand with mwccgap/wibo on code with errors: it often hangs. Apply the draft, run `ninja`, restore the file (try/am_diag3.py does this in bulk).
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

## Parallel matching

Codex and Claude use the same round prompt and atomic queue in docs/parallel-matching.md. Any number of isolated workers may claim distinct tasks through `tools/matching.py`; either model may integrate through its exclusive context/integration lock. Queue integration requires a free legacy Match row; the lock replaces that row only for runner integration. Legacy source/ninja work still requires its row and a quiet queue. Never change shared matching inputs while queue workers run. Function MATCH is provisional; full executable byte equality remains the acceptance gate.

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
- PCSX2 automation possible workaround (s81c): if custom-pane context menus/AX rows are unavailable, switch **R5900 (EE) -> R3000 (IOP) -> R5900 (EE)**, then fetch a fresh AX snapshot. This exposed the breakpoint table rows; element right-click on the intended description cell, **Down twice, Return** opened Edit repeatedly, even when the menu itself was absent from AX. Verify the dialog address before editing. This is an observed workaround, not a guaranteed fix; availability in Memory/Disassembly/Assemble panes remains UNVERIFIED. Detail: port/FLIB.md, Session 81c.
- macOS automation shortcuts (user-provided): **Control + Click** opens the context menu, with the same effect as right-clicking. **Fn + Control + F2** focuses the top menu bar. Use these when automating menu access.
- Claude Code: CLAUDE.md includes this file. Parallel work = separate sessions or worktrees under .claude/worktrees/; one writer per Ownership row. Delegate grunt work (batch sweeps, tooling with an output-identical check, read-only surveys) with a brief naming allowed files, verification and expected numbers.
- Other agents: AGENTS.md points here. Same rules; claim rows in the Ownership table by editing and committing it.
- Token hygiene: see "Token budget" above.
