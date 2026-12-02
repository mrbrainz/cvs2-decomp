# CONTEXT.md — rules + current state (all tools/agents)

Keep this file short: rules and current state only. Recent handoffs and history index: docs/HISTORY.md; older detail: dated docs/archive/history-*.md (read only when relevant). Findings: NOTES.md / docs/.

## Start
Dashboard: double-click `Matching Dashboard.command` (native app only; Python dashboard: `python3 tools/match_dashboard.py`; docs/matching-dashboard.md). Matching workflow: docs/parallel-matching.md; scratch/cleanup: docs/scratch-lifecycle.md. All matching state is `try/matching/matching.db`.
1. Read the area doc you need: NOTES.md (build/compiler/splat/automatch), docs/mechanics.md, docs/chardata.md, docs/assets.md, port/README.md + FLIB.md + READINESS.md, docs/TECH_DEBT.md.
2. Claim an **Ownership** row before editing. 3. Pass **Verify**. 4. Append a **Handoff** to docs/HISTORY.md; update Status figures in place (rules in Status).

Local-only (gitignored): `disc/`, `asm/`, `build/`, `assets/`, `tools/compilers/`. Missing → you cannot build: say so, don't guess.

## Project
Study decomp of **Capcom vs. SNK 2 (PS2, SLUS-20246)** from the user's disc. Aims: game-logic RE; 1:1 matching decomp; native port (port/). Host macOS arm64; MWCC via wibo (`tools/mwcc.sh`); x86 extras via Docker amd64 (colima).

## Status (current state only)
Rules (keep it small): one bullet per area below plus one `Updated` line, each bullet at most ~3 lines. Edit figures **in place**; never append. No run logs, ticket narration, before/after chains or "done" lists here: those go in the docs/HISTORY.md handoff and the ticket's `note`. The `Updated` line is date + the ticket(s) last touched, nothing else. Detail belongs in the area doc the bullet points to.
- Match: byte-identical build (TUs after set_136DB0 compile seeded, tools/mwcc_seeded.py, D27). Game code **11,424 of 11,424 matched (100%, 0 INCLUDE_ASM)** incl. D37 reclassified mixed/demo TUs (`config/library_tus.txt` + per-function `fn` regexes in `match_progress.py`/`candidates.py`); library/SDK asm tracked separately (`python3 tools/match_progress.py`: 586/2,481 matched, 1,895+4 asm). Hand matches docs/hand-matches.json; swarm docs/matching-swarm.md.
- RE: D07/D08 done; super freeze W+0x1A4, W+0x141 throw/shell invuln, opp+0x14D P1 hitstop (docs/mechanics.md). Frame data `tools/framedata.py export --json` (2,804 moves: timings, inputs, names, damage, stun, meter, guard bar, per-record box geometry; docs/chardata.md); hitbox viewer in the dashboard app (`/hitbox/`, data from `framedata.py viewer`).
- Port runtime: recomp hybrid (PS2Recomp stock + our HLE overrides) runs from the user's ISO (`cvs2 --disc`, `tools/build_game.py --iso`): every mode to its exit, all stages and grooves, live match at 59.94 Hz, audio, saves, crash reports. P68 scripted fight is the parity reference (hashes identical). port/recomp/README.md.
- Port render: CPU GS raster (banded) is default; GS GPU backend (`CVS2_GS_GPU`, HAL + SDL3) matches it at 1x on every stage and mode (P142; groove edit outlier UNVERIFIED). `render_scale` 2-5/fit draws on the GPU alone and presents from it (P143): live fight 59.94 fps at 4x, 5.6 ms headroom a tick vs 1.1-1.8 CPU. Plugins are launcher-managed data (docs/plugins.md); the P141 4K plugin (2D Scale2x, 3D bilinear) holds 59.94 fps at 4x, 3.6-3.8 ms headroom. HD texture packs (P114/P144) draw live at 4x through the GS GPU backend (palettes live), +1.3-1.7 ms a frame. Native stays 448 progressive (user decision).
- Port native: 36 matched leaf bodies (`CVS2_NATIVE_BODIES=1`) and 9 VU1 microprograms (default) run native, 0 diffs (port/FLIB.md). Source port plan docs/native-port.md (Q11): wasm32 build links all 316 game TUs (P161) and reaches the title entry (frame 702; Psw matches P70, Sys 2 bytes off) under node and as arm64 via wasm2c, same dump (P151-P156); its textures load through matched C, equal to the recomp's (P164); `PORT_GPU=1` draws through port_hal on the host GPU (SDL3 window), equal to the module's CPU frame, first visible frames the CRI logo (P165); title path and the P68 fight (stage, fighters, HUD) draw natively, CPU = `PORT_GPU=1` byte for byte, fight 5.2-5.5 ms CPU a frame (P166, P175, P167); parity harness (P158, `make -C port paritytest`): title path equal to the recomp on all 701 flips; P68 script runs to 2600 with 0 holes, Sys mode, fight nodes, Sys and both PLW hashes equal on every flip (P176); every mode runs natively with 0 holes (P157, `port/tools/mode_sweep.sh`), 6 of 10 modes equal to the recomp; arcade, groove edit, survival and replay save differ only by host load/card latency (P177; aid P183). Port 3D: dequeue verified, insertion UNVERIFIED.
- Updated 2026-12-02 (D60).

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
- Game vs library split: `config/library_tus.txt` is the only list (tools/library.py, dashboard core/src/library.rs; test_library.py rejects copies); reclassify there.
- Libraries stay asm, including lobby/Acc_PubGraphHeader and network libraries (user reaffirmed 2026-10-29); lobby, send, request, lf classed library (user 2026-10-31). sprint (`__sprint`, `__sbprintf`: GCC-compiled newlib) classed library (user 2026-12-01; trials in tools/libmatch/libgcc/sprint/).; queue SDK files (matching.SDK_TUS: srd, dtr, dtx, supplement, init_11A580, pack, sprintf, kputchar) also library (user 2026-10-31). SDK/CRI ADX libs stay asm (ee-gcc 2.9 -O2 -G0 matches; no GCC rule planned).
- Port route: recommended hybrid EE static recomp + HLE overrides (READINESS 7.4/7.5); FPU rounding needs a patch.
- Native pointer width (P65, decided by user 2026-11-23): recomp hybrid. Matched C casts pointers to s32 and macOS arm64 cannot map game data below 4 GB, so the static recomp is the runtime; native matched bodies replace recompiled ones only where pointer-safe. The host-type boot_slice harness (make -C port bootslice) is parked at the Work_init truncation. **Target (user, 2026-11-24, restated 2026-11-26): a native source port**, the decompiled C built for the host with our own shims and no PS2Recomp, once the decompilation is complete; the recomp hybrid is the interim runtime. Port backlog phase Q11 "Native source port". Plan (P130, 2026-11-27, docs/native-port.md): build the game as ILP32, wasm32 first (macOS arm64 cannot map below 4 GB).
- Native render route (user, 2026-11-28): the native source port draws through `port_hal`, not GS packets into the recomp's `gs_gpu` (docs/native-port.md Native picture; P165).
- Game code inside library-classed TUs (user, 2026-11-27): reclassify as game and match it (main, CS_System_Init, Survival/Here/attract demos, sd*N and the like); real library code stays asm. Ticket D37.

## Ownership (one writer per row)
| Category | Area | Files | Owner | Status |
|---|---|---|---|---|
| Docs | Operating manual | AGENTS.md, CONTEXT.md, docs/README.md, docs/parallel-matching.md, docs/HISTORY.md, docs/archive/history-*.md, docs/TECH_DEBT.md, docs/scratch-lifecycle.md, NOTES.md | Opus 5.5 D60 import 2026-12-02 | claimed |
| Backlog | Board and ticket data | docs/backlogs.html, docs/port-backlog.js, docs/research-backlog.js, docs/matching-roadmap.js, docs/tech-debt.js, docs/archive/*-done.js, docs/backlog-workflow.md, tools/backlog.mjs, tools/test_backlog.mjs, tools/readme_progress.mjs, tools/test_readme_progress.mjs, README.md (generated progress block), docs/progress/, .githooks/ | Opus 5.5 D60 import 2026-12-02 | claimed |
| Match | Live dashboard | tools/match_dashboard.py, tools/match_dashboard_contract.py, tools/test_match_dashboard_contract.py, tools/match_dashboard_cvs2.py, tools/test_match_dashboard_adapter.py, tools/match_dashboard_cvs2_contract.py, tools/match_dashboard_json.py, tools/test_match_dashboard_portable.py, tools/test_match_dashboard.py, docs/matching-dashboard.*, docs/hd-gallery.html, docs/workbench-*, tools/hand_matches.py, tools/test_hand_matches.py, docs/hand-matches.json, STATUS.md, tools/match_progress.py, tools/test_match_progress.py, tools/match_runs.py, tools/test_match_runs.py, tools/test_match_resilience.py, tools/dashboard-tauri/, Matching Dashboard.command, .github/workflows/dashboard-tauri.yml | Opus 5.5 D60 import 2026-12-02 | claimed |
| Match | Matching / automatch | src/*.c, config/c_data.txt, `ninja`, queue integration | coordinator 2026-12-02 | claimed |
| Match | Matching tools | tools/{strip_c_data,test_strip_c_data,match_ladder,match_ladder_integrate,test_match_ladder,test_match_ladder_integrate,scratch_*,test_scratch_*,matching_survey,match_bundle,match_daemon,matching,test_matching,automatch,automatch_variants,match_worker,cmpfn,tucmp,match_normalize,test_cmpfn,test_match_isolation,test_match_isolation_contract,failfix,plw_fields,gen_struct,fix_call_args,fix_uninit_args,match_supervisor,test_match_supervisor,match_results,test_match_results,permute_splice,permute,permute_batch,call_clobbers,plw_type,test_call_clobbers_plw_type,atomic_write,test_atomic_write,match_baseline,test_match_baseline,test_match_bundle,match_repair,test_match_repair,match_gate_fix,test_match_gate_fix,match_local,match_local_bench,test_match_local,match_db,test_match_db,xplat,test_xplat,match_queue_integrate,test_match_queue_integrate,match_twins,test_match_twins,match_twin_repair,test_match_twin_repair,match_callee_order,test_match_callee_order,draft_gate,test_draft_gate,match_digest,test_match_digest,match_autopilot,test_match_autopilot,diff_causes,test_diff_causes,match_tu_repair,test_match_tu_repair,match_permute_db,test_match_permute_db,match_prep,test_match_prep,match_swarm,test_match_swarm,mwcc_seeded,test_mwcc_seeded,candidates,library,test_library}.py, config/library_tus.txt, try/am_bulk.py | – | free |
| Match | Shared headers | include/fields/PLW.txt, include/plw.h | coordinator 2026-12-02 | claimed |
| RE | Mechanics docs | docs/mechanics.md | – | free |
| Data | Frame data | tools/framedata.py, tools/coverage.py, tools/coverage_baseline.json, tools/fd_disc.py, tools/fd_labels.py, tools/fd_timing.py, tools/fd_export.py, tools/framedata_names.json, tools/framedata_diff.py, tools/test_framedata_diff.py, tools/charset_calls.py, tools/test_framedata.py, tools/test_charset_calls.py, tools/symbol_addrs.py, tools/test_symbol_addrs.py, docs/chardata.md | Opus 5.5 D60 import 2026-12-02 | claimed |
| Port | Render/draw | port/shims/host_{draw,render,tex,ss,pad,image}.c, port/shims/host_{hal_batch,gpu_front,gpu_sdl3,gpu_gl,gpu_import}.c, port/shims/host_gpu_bgfx.cpp, port/shims/port_hal_shaders.h, port/include/port_{hal,gscap,gscap_hal,hal_rtz}.h, port/tools/{hal_replay.c,hal_linux.sh}, port/tests/test_host_gpu_mixed.c, port/tests/test_hal_rtz.c, docs/port_hal_spike.md | – | free |
| Port | 3D | port/shims/host_{amo,clay,motion}.c, port/tests/test_host_clay.c | – | free |
| Port | Audio | port/shims/host_snd.c, port/tests/test_host_snd.c | – | free |
| Port | Game slice / build | port/game/, port/tools/, port/Makefile, tools/build_game.py, tools/test_build_game.py, port/include/ee_float.h, port/include/port_{guest_main,guest_renames,os}.h, port/tests/test_ee_float.cpp, port/shims/host_impl.c, port/third_party/newlib (submodule) | coordinator 2026-12-02 | claimed |
| Port | Static recomp | port/recomp/, tools/recomp_*.py, tools/test_recomp_switch_labels.py, tools/test_recomp_boot_coverage.py, tools/test_recomp_native_bodies.py, tools/test_recomp_vu1_inventory.py, tools/test_recomp_vu1_native.py, tools/test_recomp_sweep_pads.py, tools/test_recomp_report_replay.py, tools/test_recomp_plugins.py, port/recomp/texpack.*, port/recomp/sha256.*, port/recomp/png_read.*, port/plugins/, docs/plugins.md, tools/find_files.py, tools/test_find_files.py, port/shims/host_iso.c, port/shims/host_file.c, port/include/port_iso.h, port/tests/test_host_iso.c | – | free |
| Data | Asset tools | tools/{melt,tex,snd,clay,ss,em_dump,vudis,ee_interp,afs,pine,pcsx2dbg,pcsx2_frames,pcsx2_timeline}.py, tools/test_assets.py, tools/hd_catalogue.py, tools/hd_pack_index.py, tools/hd_test_pack.py, tools/test_hd_pack_index.py, tools/test_hd_catalogue.py, tools/hd_{coord,worker,post,recipes}.py, tools/hd_pipeline.sh, tools/test_hd_pipeline.py, tools/hd_recipes/, docs/hd-pipeline.md, tools/test_pcsx2_frames.py, tools/test_pcsx2_timeline.py, tools/pcsx2-debugserver/, docs/assets.md, docs/hd-art-gallery.md | – | free |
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
- **Repo root**: only README/CONTEXT/AGENTS/CLAUDE/NOTES/STATUS/LICENSE, configure.py, requirements.txt, dotfiles, `Matching Dashboard.command`, and the dirs `config include src tools port docs` (+ gitignored local ones). `tools/check_commit.sh` rejects new root files. Index: docs/README.md.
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
- Game INCLUDE_ASM (library TUs per config/library_tus.txt excluded) must not rise; before/after in the commit message.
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
