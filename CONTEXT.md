# CONTEXT.md — rules + current state (all tools/agents)

Keep this file short: rules and current state only. Recent handoffs and history index: docs/HISTORY.md; older detail: dated docs/archive/history-*.md (read only when relevant). Findings: NOTES.md / docs/.

## Start
Dashboard: double-click `Matching Dashboard.command` (native app only; Python dashboard: `python3 tools/match_dashboard.py`; docs/matching-dashboard.md). Matching workflow: docs/parallel-matching.md; scratch/cleanup: docs/scratch-lifecycle.md. All matching state is `try/matching/matching.db`.
1. Read the area doc you need: NOTES.md (build/compiler/splat/automatch), docs/mechanics.md, docs/chardata.md, docs/assets.md, port/README.md + FLIB.md + READINESS.md, docs/TECH_DEBT.md.
2. Claim an **Ownership** row before editing. 3. Pass **Verify**. 4. Append a **Handoff** to docs/HISTORY.md; update Status.

Local-only (gitignored): `disc/`, `asm/`, `build/`, `assets/`, `tools/compilers/`. Missing → you cannot build: say so, don't guess.

## Project
Study decomp of **Capcom vs. SNK 2 (PS2, SLUS-20246)** from the user's disc. Aims: game-logic RE; 1:1 matching decomp; native port (port/). Host macOS arm64; MWCC via wibo (`tools/mwcc.sh`); x86 extras via Docker amd64 (colima).

## Status (≤5 lines; update each session)
- Match: byte-identical build (TUs after set_136DB0 compile seeded via tools/mwcc_seeded.py, D27); game code **10,740 of 11,264 matched (95.35%, 524 INCLUDE_ASM)**; whole tree 2,880 = 524 game + 2,356 library/SDK (crt0 incl.); **game INCLUDE_ASM is the count we track**. Library classification follows candidates.LIB (network/SDK/CRI/rfu000 syscall stubs/setresult usbkb kept asm); `python3 tools/match_progress.py`. Hand matches docs/hand-matches.json; bulk tools/automatch.py; bounded runs docs/parallel-matching.md; orchestrator + lean subagent swarm docs/matching-swarm.md.
- RE: D07 done (Ryu intro exit 0x1C2BCC, training 0x2726D4; real player_check harness validated 2026-11-23); D08 done (keep_pw[3] never read, no CPU 0B00 uses a stale lever); super freeze = W+0x1A4 (50 calls), W+0x141 throw/shell invuln, opp+0x14D P1 hitstop; executed traces s74–s84 (docs/mechanics.md, HISTORY). Frame data: `tools/framedata.py export --json` (2,804 moves).
- Port: PS2Recomp stock (never edited); P51 restores fight colours, frame-buffer layout and a banded GS raster backend of our own (fight 30-34 flips/s); field weave + bilinear present; P07 EE FPU rounding (chop, guest float libm, 10/10 PCSX2 cases). Static recomp GS DMA routed to host window & PNG export (P03); 12,815 bodies, title frame verified; slice 10,312/10,312 (Hitck_move real in scheduler copy, P09). Native renderer: HAL `PortHalGpu` + SDL3 GPU (P23); `PORT_GPU=1` draws the native slice through it, sprite set byte-identical to the CPU path (P60, docs/port_hal_spike.md). P64/P70/P76/P71/P77/P72/P73/P74/P75 native title entry and same-state comparison done; P78 mesh/material routing, P79 fade/legal text, P81 title visual placement, P82 AMO vertex colors/GS draw state, and P80 high-alpha boundary done (docs/port_hal_spike.md); P83 GS pixel parity done (Gouraud, additive draw, triangle Z, bilinear, GS raster constant-Gouraud and fog rules; GPU blend rounding unsupported; native stays 448 progressive by user decision, guest 224 field difference intentional). P69 mixed CPU/HAL frames done (pre-draw upload and clear-only RGBA readback fixed; above-0x80 Ad blend explicitly unsupported and bounded); P65 cold boot done on the recomp-hybrid route (deterministic Sys/Psw/PLW title entry, boot log 730 bodies incl. 22 HLE overrides, 43 game asm = D25); P66 matched native title-to-menu selection done (Right/Cross, stable 51 menu frames; menu resources/models bounded for P84); P67 game-driven title effects and first-menu BGM/effects done (guest sound options, stable 90,400-frame PCM; title BGM wording corrected to actual game timing); P27 VM work paused; native x86-64 validation P63.
- Port fight (P68): P98 one-command build from the user's ISO (`python3 tools/build_game.py --iso PATH`, port/README.md; disc-ELF relocations hidden; clean build P68 hashes identical). Recomp hybrid runs a scripted fight deterministically (Ryu vs Ryo, training, st05; 2,600 flips state and frame identical on two runs); fight-phase coverage 660 bodies, 80 game asm, 12 HLE overrides, no Unimplemented. P90 blank cards, per-user save path, option and secret-flag persistence, and corrupt-card error verified (port/recomp/README.md). P93/P109: idle vsync wait and no IOP modules after boot (our code only), menus 43 -> 59 and fight 29 -> 47 flips/s with P68 hashes unchanged; IOP 4.7% of the fight, VU1 path about 60% (P92); P91: 49 flib VU1 microprograms inventoried (7 run on the P68 path, all started from flPS2DmaInterrupt), VU1 execution trace/replay harness 0 differences (port/FLIB.md).
- Port native bodies (P85): 36 pointer-safe matched leaf bodies run natively in the recomp fight (CVS2_NATIVE_BODIES=1), shadow check 0 differences, P68 hashes identical (port/recomp/README.md). P92: six flib VU1 microprograms run as generated native code at MSCAL/MSCNT (default on, CVS2_VU1_NATIVE=0 stock), replay/diff 0 differences, P68 hashes identical; VU1 58% -> 4.3% of the fight main thread. P112: GS raster runs span CLUT loads (96% of fight draws banded), fight 49.5 -> 60 flips/s, hashes identical. P87: stage and groove sweep, nine VS fights (every selectable stage, all six grooves) with super and groove mechanics to the end of round 1, A/B hashes identical, merged fight coverage 1,458 bodies (port/recomp/README.md); stages 8/9 locked in VS (P129). P94: guest vsync paced to the host clock (59.94 NTSC from sceGsResetGraph; locks to a 60.00 Hz display), host vsync, P68 hashes identical, audio bounded; 10-min hold unverified under load.
- Port 3D: dequeue 0x123CEC→0x123CF0 verified (s83c); insertion semantics UNVERIFIED (FLIB).
- Last updated 2026-11-25 (D31 done: all four hascall-blocked targets landed via scratch local-heap tracer, 528 -> 524 game INCLUDE_ASM; Data: SeedVR2 sprite 433/0000 trial re-indexed to palette 0, gallery format error cleared; Data: 18 rejected Imagegen crops removed from HD gallery; two SeedVR2 portrait edge rims corrected in pack; Data SeedVR2 FP16 gallery pilot: five colour-corrected 4x samples placed in assets/hd/pack; D30: MWCC float-literal hascall garbage root cause in NOTES.md, no match yet; P98 done: tools/build_game.py one-command game build from the ISO; D29 leftovers by hand: 8 integrated, 536 -> 528 game INCLUDE_ASM, four nfDisp constant-order parks -> D30, TD-107; D29 six waves: Opus closer swarms d29-1..6 over seeded diff 51-150, 656 -> 536 game INCLUDE_ASM, 120 integrated, 62 originally blocked targets left unchecked; P87 done: stage and groove sweep, P129 opened; D26 done: run 7 wave 5 d26-7f, 676 -> 657; D26 run 7 waves 2-4: Opus closer swarms d26-7b/c/d, 739 -> 676 game INCLUDE_ASM, PLW unk_4EC + s32 pl_char_move, 33 pool targets left; P94 done with caveat: frame pacing, display lock, audio stats; D26 run 7 wave 1: Hydrogen closer swarm d26-7, 17 integrated + 5 TU preps, 756 -> 739 game INCLUDE_ASM, stopped at Gemini quota 3%; P112 done: GS raster CLUT run spanning, fight 60.2 flips/s; R199 done: matching.py rescore, matching.db best_diff holds seeded scores; P92 done: native VU1 microprograms, P110-P112 opened; D26 run 6: seeded rescore of 1,072 stored drafts + Opus swarm d26-6, 772 -> 756, D28/TD-105 opened; D27 done: seeded multi-file mwccps2 build, 60/61 register-shift targets matched, 832 -> 772; P109 done: no IOP modules, fight 47 flips/s, IOP 4.7%; P93 done: idle vsync wait; D26 runs 1-5: 70 hidden near misses, 832 game INCLUDE_ASM; D25 run 9: load_sub; P90 done: blank-card save path and persistence; P86 done: complete below-cutoff recomp link, 13,915 bodies + nine HLE forwarders, P68 parity; P96 done: separate player executable; P85 done: 36 native bodies; P68 done: scripted fight; see HISTORY).

## Next (to-dos live in backlogs, not here)
Open docs/backlogs.html (tabs) or read the data files directly. Pick the lowest-order `Ready` item whose depends are Done and whose `row` is free; read only its `read` refs; on finish set status Done + dated `note`, then run `node tools/backlog.mjs sync`.
- docs/port-backlog.js (P*): recomp to a fight, picture, sound/input, accuracy, native slice, Port 3D, PSP target (post-decomp).
- docs/research-backlog.js (D*): matching targets (hand matches, near-miss clusters, swarm runs; tickets moved from the matching roadmap 2026-11-23 were renumbered D15-D22, old R IDs in their notes), runtime RE (pcsx2 MCP), mechanics follow-ups, PLW cleanup.
- docs/matching-roadmap.js (R*): matching tooling and the dashboard only; new target tickets go to the research backlog. docs/tech-debt.js (TD-*): tech debt.
Active files contain only unfinished work plus compact `completed_ids` for dependency checks. Use `node tools/backlog.mjs list [matching|tech-debt|port|research]` for a compact list, or `node tools/backlog.mjs show ID` for one active/archived ticket. Listing does not check ownership: check the table before claiming work. Do not read completed archives by default. Full closed tickets: docs/archive/*-done.js; board loads them only via Show completed. `sync` moves Done/Won't fix tickets to archives, regenerates completed IDs and validates IDs/dependencies; `check` verifies without writing. Won't fix does not satisfy Done dependencies. See docs/backlog-workflow.md.
**Rule: every to-do lives in a backlog file (shown on docs/backlogs.html), nowhere else** — not in guides, area docs, NOTES, HISTORY "Next:" lines or code comments. Docs record what exists and what was tested; open work is a ticket. If it is unclear which backlog a to-do belongs in, ask the user. New to-dos go into the right file as an item using the shared schema in docs/backlog-workflow.md (id, order, phase, size, status, depends, row, read, title, description, done_when), not into Next or HISTORY "Next:" lines alone.

## Token budget (limits are shared by all sessions)
- Check usage at start and per milestone (Max plan, user 2026-11-23). Context, weekly or 5-hour ≥90%: commit + handoff, continue; ≥97%: finish step, hand off, stop. No new sub-task past a stop mark.
- Never print bulk output (`| tail -20`, `grep -c`, `ninja 2>&1 | tail -5`); read with offset/limit; don't re-read edited files.
- Long sweeps: background, log to try/sNN_*.log, read summaries. Fan-out: read-only or tools/matching.py candidates, cheaper model, short brief.

## Open decisions (ask the user)
- Libraries stay asm, including lobby/Acc_PubGraphHeader and network libraries (user reaffirmed 2026-10-29); lobby, send, request, lf classed library in candidates.LIB (user 2026-10-31).; queue SDK files (matching.SDK_TUS: srd, dtr, dtx, supplement, init_11A580, pack, sprintf, kputchar) also library in LIB (user 2026-10-31). SDK/CRI ADX libs stay asm (ee-gcc 2.9 -O2 -G0 matches; no GCC rule planned).
- Port route: recommended hybrid EE static recomp + HLE overrides (READINESS 7.4/7.5); FPU rounding needs a patch.
- Native pointer width (P65, decided by user 2026-11-23): recomp hybrid. Matched C casts pointers to s32 and macOS arm64 cannot map game data below 4 GB, so the static recomp is the runtime; native matched bodies replace recompiled ones only where pointer-safe. The host-type boot_slice harness (make -C port bootslice) is parked at the Work_init truncation. **End goal (user, 2026-11-24): drop the PS2Recomp dependency once the decompilation is complete**; the recomp hybrid is the interim runtime. The exit plan is ticket P130.

## Ownership (one writer per row)
| Category | Area | Files | Owner | Status |
|---|---|---|---|---|
| Docs | Operating manual | AGENTS.md, CONTEXT.md, docs/README.md, docs/parallel-matching.md, docs/HISTORY.md, docs/archive/history-*.md, docs/TECH_DEBT.md, docs/scratch-lifecycle.md, NOTES.md | – | free |
| Backlog | Board and ticket data | docs/backlogs.html, docs/port-backlog.js, docs/research-backlog.js, docs/matching-roadmap.js, docs/tech-debt.js, docs/archive/*-done.js, docs/backlog-workflow.md, tools/backlog.mjs, tools/test_backlog.mjs | – | free |
| Match | Live dashboard | tools/match_dashboard.py, tools/match_dashboard_contract.py, tools/test_match_dashboard_contract.py, tools/match_dashboard_cvs2.py, tools/test_match_dashboard_adapter.py, tools/match_dashboard_cvs2_contract.py, tools/match_dashboard_json.py, tools/test_match_dashboard_portable.py, tools/test_match_dashboard.py, docs/matching-dashboard.*, docs/hd-gallery.html, docs/workbench-*, tools/hand_matches.py, tools/test_hand_matches.py, docs/hand-matches.json, STATUS.md, tools/match_progress.py, tools/test_match_progress.py, tools/match_runs.py, tools/test_match_runs.py, tools/test_match_resilience.py, tools/dashboard-tauri/, Matching Dashboard.command, .github/workflows/dashboard-tauri.yml | – | free |
| Match | Matching / automatch | src/*.c, config/c_data.txt, `ninja`, queue integration | opus-5.5/d16 2026-11-25 | claimed |
| Match | Matching tools | tools/{strip_c_data,test_strip_c_data,match_ladder,match_ladder_integrate,test_match_ladder,test_match_ladder_integrate,scratch_*,test_scratch_*,matching_survey,match_bundle,match_daemon,matching,test_matching,automatch,automatch_variants,match_worker,cmpfn,tucmp,match_normalize,test_cmpfn,test_match_isolation,test_match_isolation_contract,failfix,plw_fields,gen_struct,fix_call_args,fix_uninit_args,match_supervisor,test_match_supervisor,match_results,test_match_results,permute_splice,permute,permute_batch,call_clobbers,plw_type,test_call_clobbers_plw_type,atomic_write,test_atomic_write,match_baseline,test_match_baseline,test_match_bundle,match_repair,test_match_repair,match_gate_fix,test_match_gate_fix,match_local,match_local_bench,test_match_local,match_db,test_match_db,xplat,test_xplat,match_queue_integrate,test_match_queue_integrate,match_twins,test_match_twins,match_twin_repair,test_match_twin_repair,match_callee_order,test_match_callee_order,draft_gate,test_draft_gate,match_digest,test_match_digest,match_autopilot,test_match_autopilot,diff_causes,test_diff_causes,match_tu_repair,test_match_tu_repair,match_permute_db,test_match_permute_db,match_prep,test_match_prep,match_swarm,test_match_swarm,mwcc_seeded,test_mwcc_seeded}.py, try/am_bulk.py | opus-5.5/d16 2026-11-25 | claimed |
| Match | Shared headers | include/fields/PLW.txt, include/plw.h | opus-5.5/d16 2026-11-25 | claimed |
| RE | Mechanics docs | docs/mechanics.md | – | free |
| Data | Frame data | tools/framedata.py, tools/framedata_diff.py, tools/test_framedata_diff.py, tools/charset_calls.py, tools/test_framedata.py, tools/test_charset_calls.py, tools/symbol_addrs.py, tools/test_symbol_addrs.py, docs/chardata.md | – | free |
| Port | Render/draw | port/shims/host_{draw,render,tex,ss,pad}.c, port/shims/host_{hal_batch,gpu_front,gpu_sdl3,gpu_gl}.c, port/shims/host_gpu_bgfx.cpp, port/shims/port_hal_shaders.h, port/include/port_{hal,gscap}.h, port/tools/{hal_replay.c,hal_linux.sh}, port/tests/test_host_gpu_mixed.c, docs/port_hal_spike.md | – | free |
| Port | 3D | port/shims/host_{clay,motion}.c, port/tests/test_host_clay.c | – | free |
| Port | Audio | port/shims/host_snd.c, port/tests/test_host_snd.c | – | free |
| Port | Game slice / build | port/game/, port/tools/, port/Makefile, tools/build_game.py, tools/test_build_game.py | – | free |
| Port | Static recomp | port/recomp/, tools/recomp_*.py, tools/test_recomp_switch_labels.py, tools/test_recomp_boot_coverage.py, tools/test_recomp_native_bodies.py, tools/test_recomp_vu1_inventory.py, tools/test_recomp_vu1_native.py, tools/test_recomp_sweep_pads.py, tools/find_files.py, tools/test_find_files.py | – | free |
| Data | Asset tools | tools/{melt,tex,snd,clay,ss,em_dump,vudis,ee_interp,afs,pine,pcsx2dbg,pcsx2_frames,pcsx2_timeline}.py, tools/test_assets.py, tools/test_pcsx2_frames.py, tools/test_pcsx2_timeline.py, tools/pcsx2-debugserver/, docs/assets.md, docs/hd-art-gallery.md | – | free |
| Data | HD art (image work, P115-P123) | assets/hd/ (gitignored, never committed) | – | free |
| Match | Library GCC trials (not built) | tools/libmatch/, tools/test_libmatch.py | – | free |

Match rows: **Matching / automatch** covers changing src/ (ninja, integration); `matching.py run` refuses to score while it is claimed by someone else. **Matching tools** covers editing the matching tools. A swarm orchestrator claims Matching / automatch for its run (docs/matching-swarm.md).
Claim: set Owner `model/session + date`, Status `claimed`; commit alone: `git commit -m "CONTEXT: claim ..." -- CONTEXT.md`. Release on commit. Row taken → stop only work that needs that row; continue independent work. For Docs and Backlog, apply the short-claim rules below. index.lock → wait 15 s, retry, never delete. `src/` + `ninja` = Match row only. Read-only work needs no claim.

### Docs and Backlog: claim only while editing
- Claim these rows immediately before modifying their files, including Status, HISTORY and ticket updates. Do not reserve them during research, implementation, runtime experiments or while waiting.
- Hold the claim only through the edit, verification and commit; release in that commit. If pausing without WIP, release immediately.
- A claim without WIP does not block another agent. Before editing, re-read the ownership table and check the row's files for staged or unstaged changes. With no WIP, replace the idle claim and commit the new claim before editing. Never overwrite another agent's changes; if WIP exists, defer that row's edits and continue independent work.
- Keep Docs/Backlog updates small and re-read the affected files before applying them. Other rows retain their existing claim rules.

## Layout rules (where things go)
- **Repo root**: only README/CONTEXT/AGENTS/CLAUDE/NOTES/STATUS, configure.py, requirements.txt, dotfiles, `Matching Dashboard.command`, and the dirs `config include src tools port docs` (+ gitignored local ones). `tools/check_commit.sh` rejects new root files. Index: docs/README.md.
- **Docs**: prose in `docs/` (matching write-ups `docs/matching/`, images `docs/images/`). New doc → add one line to docs/README.md. Tool-read data (backlog `.js`, `hand-matches.json`) stays where its tool expects.
- **Scratch/logs/drafts/one-off scripts**: `try/scratch/<topic>/` only (never `try/` top level, root, `tools/` or `port/`). `try/` top level holds only tool-managed state: `matching` (DB, durable), `am` (drafts, durable), `cache`, `baselines`, `reports`, `runs`, `ladder`, `legacy`, `dashboard-local`. Details: docs/scratch-lifecycle.md. A script used twice becomes `tools/` + a test + an ownership-row entry.
- **tools/**: index and placement rules in tools/README.md. New reusable tool = `tools/` + test + ownership row; one-off = `try/scratch/`.
- **Third-party code and local installs**: gitignored (`tools/compilers|bin|m2c|decomp-permuter`) or a submodule; never copy upstream source into tracked paths.
- **Worktrees**: one per active task in `.claude/worktrees/`; remove when the branch is merged or abandoned (`git worktree remove`, then `git worktree list` must show only live ones). Never create sibling project copies under `~/Sites`.
- **Moving or renaming a file**: `git mv`, then `git grep` the old path (code, docs, ownership table, JSON) and fix every hit in the same commit.
- **Debris**: tool output at root or in a source dir is a bug; fix the tool's output path or `.gitignore` it. Quarantine unknowns in gitignored `trash/`; delete only with user approval.

## Hard rules
- **Never commit** ISO/ELF, extracted assets, splat asm/bin, `.s`, Ghidra DBs, or anything byte-derived from the disc. Pre-commit hook: `tools/check_commit.sh` (`git config core.hooksPath .githooks`). Add files by name; never `git add -A`/`.`.
- **Verify, don't guess.** Unconfirmed → `maybe_`/`_UNK`/`UNVERIFIED`. Struct fields need evidence (address + xref).
- Ask first: large installs, Docker pulls, system settings, deleting, history rewrites, pushing.
- **Never edit PS2Recomp** (`tools/compilers/ps2recomp`, incl. ps2xRuntime): no source edits, no new `tools/ps2recomp-*.patch`, no probes built into it. Implement in our code (port/, tools/) through its public API; if a fix needs the library, stop and ask the user (user, 2026-11-08). Existing patches predate this rule; change or remove them only on the user's request.
- Blockers (compiler, VU microcode, overlays): present options, don't silently work around. Small commits per milestone.

## Verify
- `ninja` ends with tools/check.py OK (byte-identical, ~48 s); `python3 tools/coverage.py --check`.
- Game INCLUDE_ASM (library/SDK TUs per candidates.LIB excluded) must not rise; before/after in the commit message.
- Port: `make -C port <test>` for touched shims (smoke, spritetest, sndtest, setest, claytest, motiontest, parsetest, slicetest).
- RE/docs: every claim has an address; guesses UNVERIFIED.

## Do not
- `pkill -f wibo` / broad wibo kills (kill a specific PID only).
- Re-split with splat from a worktree (shared asm/ symlink).
- Hand-compile a shared TU with errors via mwccgap/wibo (hangs): use tools/tucmp.py on a copy, or apply → `ninja` → restore.
- Use `fcntl`, `os.killpg`, `os.kill(pid, 0)`, `start_new_session` or `signal.SIGKILL` directly in matching tools: use `tools/xplat.py`.
- Run MWCC without `</dev/null`. Wait with `while pgrep -f` (matches itself).
- Write `*/` in PLW.txt comments. Put lasting tools in try/ (gitignored scratch; use tools/).

## Conventions
- Session/branch/HISTORY title: `Category: topic`; categories Match, Port, RE, Data, Docs.
- Names: snake_case game fns; SDK names kept (`sceGsSyncV`, `ADXT_*`, `fl*`); unknowns `func_XXXXXXXX`/`D_XXXXXXXX`, PLW `unk_XXX`. Names sync to config/symbol_addrs.txt (Ghidra is not the source of truth).
- PLW.txt: `OFF TYPE NAME  # comment`; name = last token; `(*)` fn ptr; `0x03E+` = union overlay. Regenerate with tools/gen_struct.py; rewrite with tools/plw_fields.py / plw_type.py.
- Commits: `area: what, +N matched (X game INCLUDE_ASM)` + model co-author trailer. X = game code only (`python3 tools/match_progress.py`: game.include_asm + uncounted_asm.game); library/SDK/crt0 are tracked separately and not in X.
- Compiler MWCC 2.4.1.01 `-O3,p`. Workflow: m2c → clean C → compile → tools/cmpfn.py / tucmp.py / objdiff → `tools/hand_matches.py set` (never hand-edit STATUS.md).
- Parallel matching: shared queue tools/matching.py (docs/parallel-matching.md). Integration needs the lock and a free Match row; don't change shared inputs while workers run; full-ELF byte equality is the gate.

## Glossary
PLW player/object work struct (wk = `PLW *`; shells/effects too). lever/lever2 = input relative to facing/opponent (0x700 P, 0x070 K). Grooves C/A/P/S/N/K. TU = one src/*.c (570). INCLUDE_ASM = function still asm. M2C_FIELD = raw m2c field access. automatch results: MATCH, diff N, compile, m2c, fail (variant = transform; draft = m2c + fixups). shim = host reimplementation in port/shims/. flib = game framework (`fl*`).

## Handoff (append to docs/HISTORY.md)
`- YYYY-MM-DD (Category: topic; model): done (commits). Before → after (INCLUDE_ASM, tests). Uncommitted: … Running: … Next: 1–3 steps. Released: rows.`

## Tool notes
- PCSX2 runtime RE: `pcsx2` MCP server (breakpoints, watchpoints, step, regs, memory) against patched PCSX2 from mrbrainz/PCSX2-MCP-macOS (checkout anywhere; default `~/Sites/PCSX2-MCP-macOS`; no repo code uses the path, tools talk to 127.0.0.1:21512 and the MCP server command lives in your agent's MCP config, not here); how-to and rules at the top of docs/mechanics.md. CLI fallbacks: `tools/pcsx2dbg.py`, `tools/pine.py` (memory only, PINE on).
- PCSX2 AX workaround (s81c, not guaranteed): toggle EE→IOP→EE, re-snapshot; right-click cell, Down×2, Return opens Edit (port/FLIB.md).
- macOS: Control+Click = right-click; Fn+Control+F2 = menu bar.
- Native dashboard: `cargo test --manifest-path tools/dashboard-tauri/Cargo.toml` (≈80 s); build the app per docs/matching-dashboard.md. Run control needs python3, node, git on PATH.
- Claude: CLAUDE.md includes this file. Others: AGENTS.md points here. Worktrees: see Layout rules.
