# CONTEXT.md — rules + current state (all tools/agents)

Loaded into every session: keep it short (rules and current state only; target under 12 KB). History: docs/HISTORY.md (older: docs/archive/history-*.md, read only when relevant). Findings: NOTES.md / docs/.

## Start
Dashboard: open `tools/dashboard-tauri/target/release/bundle/macos/CVS2 Matching Dashboard.app` (Python: `python3 tools/match_dashboard.py`; docs/matching-dashboard.md). Matching: docs/parallel-matching.md; scratch: docs/scratch-lifecycle.md. Matching state: `try/matching/matching.db`.
1. Read only the area doc you need: NOTES.md (build/compiler/splat/automatch), docs/mechanics.md, docs/chardata.md, docs/assets.md, port/README.md + FLIB.md, docs/TECH_DEBT.md.
2. Claim an **Ownership** row before editing. 3. Pass **Verify**. 4. Append a **Handoff** to docs/HISTORY.md; update Status in place.

Local-only (gitignored): `disc/`, `asm/`, `build/`, `assets/`, `tools/compilers/`. Missing → you cannot build: say so, don't guess.

## Project
Study decomp of **Capcom vs. SNK 2 (PS2, SLUS-20246)** from the user's disc: game-logic RE, 1:1 matching decomp, native port (port/). Host macOS arm64; MWCC via wibo (`tools/mwcc.sh`); x86 extras via Docker amd64 (colima).

## Status (current state only)
Rules: one bullet per area, at most ~3 lines each, plus one `Updated` line (date + last ticket). Edit figures **in place**; no logs, narration or done lists (those go to the HISTORY handoff / ticket `note`; detail to the area doc).
- Match: byte-identical build (TUs after set_136DB0 compile seeded, tools/mwcc_seeded.py). Game code **11,424/11,424 matched (100%, 0 INCLUDE_ASM)**; library/SDK: 1,003/2,481 in src/ (`python3 tools/match_progress.py`), 2,238 (90.2%) counting ee-gcc matches kept in tools/libmatch; the rest is hand asm or D84. Hand matches docs/hand-matches.json; swarm docs/matching-swarm.md.
- RE: mechanics in docs/mechanics.md. Frame data `tools/framedata.py export --json` (4,131 moves incl. box geometry and projectiles linked to their throwers with spawn positions and their own boxes, D85/D86; docs/chardata.md); every move measured on the native harness by `make -C port fdmeasure` (D64).
- Port runtime: the native source port (below) is the only runtime; the recomp hybrid (PS2Recomp + our HLE) was removed 2026-12-06 (P202; last tree 0069085d). P68 fight and the mode sweep compare against frozen baselines (try/parity_baseline, P200; docs/native-port.md "Parity baselines").
- Port render: native draws through `port_hal` (CPU raster or SDL3 GPU). Window options from game.ini (P205). Picture accepted against the baselines (P154). Render scale and filters are Options, VIDEO (P199; `make -C port videotest`). HD texture packs draw above 1X (P198). Plugins launcher-managed (docs/plugins.md). Native stays 448 progressive (user).
- Port native: source port (Q11, docs/native-port.md): wasm32 links all 316 TUs, draws title and P68 fight via `port_hal`; parity harness `make -C port paritytest` equal on title + P68; all modes run, equal to the baselines apart from allow-listed load/card latency; sound out via the host (P155, requests equal to the baselines); reads every game file from the ISO alone (P189) and checks the disc as the recomp did (P206); the staff roll opens with the port credit (P207); live input records as a pad script (P209); live keyboard and gamepads (P190), keys and buttons set in the launcher (P100); sprites clip at the screen edge (P195); sound keeps real time when flips are slow (P196); windowed 1x GPU fights at 16.7 ms (P197, shader blends by level). Runs as a player with `--disc`/`--save`/game.ini and writes trap/freeze reports (P160) that `port/tools/report_replay.py` replays (P208). Gameplay plugins carry rule code as wasm rule modules the port interprets at 13 rule hooks (P188; docs/plugins.md); cvs2-pro plays PRO that way, no PRO code here. macOS CvS2.app (`make -C port app`, P105): Tauri launcher (disc, mods, Play) with the native game inside. Port 3D insertion UNVERIFIED. `tools/build_game.py` builds it and CvS2.app with no disc or MWCC (P217; `--matching` adds the matching build); the data block comes from the disc at start (P216).
- Port PSP: clang o32 + PSPSDK PRX toolchain (`port/cmake/psp-clang.cmake`, `port/psp/`). P180 on a real PSP-2003 (32-bit colour, 333 MHz): all nine stages draw right in VS; fights near 60 fps, London and Shanghai included; loads and music read on their own threads. Sleep/wake, HOME -> Exit and a smooth Survival London confirmed by the user. PSP-1000 supported (P233/P234, its own memory profile; arcade, 3v3, sleep and autosave confirmed). 16:9 widescreen on by default (P242). Released psp-v0.2.0 for both models. PPSSPP ignores bad reads: only hardware finds bad pointers. Numbers: port/psp/README.md.
- Port Linux/Windows: Linux x86-64 runs P68 equal to macOS (container under Rosetta, CPU and Vulkan); launcher packages build on both (P146, `port/tools/make_package.sh`); Linux plays a fight from the launcher, Windows starts in CI and builds locally without Visual Studio (llvm-mingw), no fight there yet; GPU is Vulkan (SPIR-V) on both. x86 under emulation is good enough (user 2026-12-07). Open: P103 (docs/native-port.md "Linux and Windows").
- Updated 2026-12-12 (P242 PSP widescreen; D86 projectile boxes; P100, P226, R164 need the user).

## Next (to-dos live in backlogs, not here)
Board: docs/backlogs.html. Pick the lowest-order `Ready` item whose depends are Done and whose `row` is free; read only its `read` refs; on finish set Done + dated `note`, run `node tools/backlog.mjs sync`.
- Files: docs/port-backlog.js (P*), docs/research-backlog.js (D*: matching targets, runtime RE, mechanics), docs/matching-roadmap.js (R*: matching tooling/dashboard only), docs/tech-debt.js (TD-*).
- `node tools/backlog.mjs list [matching|tech-debt|port|research]` / `show ID`; `check` validates. Listing doesn't check ownership. Don't read docs/archive/*-done.js by default. Workflow + schema: docs/backlog-workflow.md.
**Rule: every to-do is a backlog item, nowhere else** (not guides, NOTES, HISTORY "Next:" or code comments). README.md shows match progress but no milestone tables (user 2026-12-08). Unsure which backlog → ask the user.

## Token budget (shared by all sessions)
- Check usage at start and per milestone. Context/weekly/5-hour ≥90%: commit + handoff, continue; ≥97%: finish step, hand off, stop.
- Never print bulk output; read with offset/limit; don't re-read edited files. Long sweeps: background, log to try/scratch, read summaries. Fan-out: read-only, cheaper model, short brief.

## Open decisions (user's; ask before changing)
- Game vs library split: `config/library_tus.txt` is the only list (tests reject copies). Libraries stay asm: lobby/network, send/request/lf, sprint (GCC newlib), SDK queue TUs (matching.SDK_TUS), CRI ADX. Game code inside library TUs is reclassified as game and matched (D37).
- Port: **the recomp was removed** (user 2026-12-05; P200 baselines, P201 gap audit, P202 removal done; P203 ticket sweep open): no recomp work. Native need not match the PS2 where it can do better; parity baselines are a regression aid. **Target: native source port** of the decompiled C, built ILP32/wasm32 (Q11, docs/native-port.md); it draws through `port_hal`, not GS packets (P165).
- Release (user 2026-12-07): **prebuilt app without disc data; the game reads its data from the player's ISO** (as mvc2-psp). Players install only the Tauri app: no compiler or tools (P216-P219). The game holds no disc data block since P216; the user accepted the remaining matches for the desktop packages (P218, port/tools/release_allow.txt; not the PSP EBOOT). Every package must pass `port/tools/release_check.py`; publishing is the user's step.

## Ownership (one writer per row)
Full file lists per row: **docs/ownership.md**. Tools parse the last two cells (Owner, Status): keep 5 columns.
| Category | Area | Files | Owner | Status |
|---|---|---|---|---|
| Docs | Operating manual | AGENTS/CONTEXT/NOTES.md, docs/README.md, HISTORY, parallel-matching, TECH_DEBT, scratch-lifecycle, ownership.md | – | free |
| Backlog | Board and ticket data | docs/backlogs.html, docs/*backlog*.js, matching-roadmap.js, tech-debt.js, archive/*-done.js, tools/backlog.mjs, README progress, .githooks/ | – | free |
| Match | Live dashboard | tools/match_dashboard*.py, dashboard-tauri/, hand_matches, match_progress, match_runs, STATUS.md, docs/matching-dashboard.* | – | free |
| Match | Matching / automatch | src/*.c, config/c_data.txt, `ninja`, queue integration | – | free |
| Match | Matching tools | tools/ matching, automatch, match_*, scratch_*, permute*, cmpfn, tucmp, mwcc_seeded, library.py, find_files, config/library_tus.txt | – | free |
| Match | Shared headers | include/fields/PLW.txt, include/plw.h, include/{groove,input,states,anim,chars,sp_ids}.h | – | free (coordinator only) |
| RE | Mechanics docs | docs/mechanics.md | – | free |
| Data | Frame data | tools/framedata*.py, fd_*.py, coverage*, charset_calls, symbol_addrs, docs/chardata.md | – | free |
| Port | Render/draw | port/shims/host_{draw,render,fit,tex,ss,pad,image,hal_batch,gpu_*}, port_hal headers, hal tools/tests | opus-5.5/P234 2026-12-10 | claimed |
| Port | 3D | port/shims/host_{amo,clay,motion}.c, port/tests/test_host_clay.c | – | free |
| Port | Audio | port/shims/host_snd.c, port/tests/test_host_snd.c | – | free |
| Port | Game slice / build | port/game/, port/tools/, port/Makefile, tools/build_game.py, ee_float, port_{guest_main,guest_renames,os}.h, newlib | opus-5.5/P242 2026-12-12 | claimed |
| Port | Disc, files and plugins | docs/plugins.md, host_iso/host_disc_check/host_file, host_plugin/host_gameplay/host_rules/host_wasm, pro-rules.md | – | free |
| Port | PSP | port/psp/, port/cmake/psp-clang.cmake | opus-5.5/P234 2026-12-10 | claimed |
| Data | Asset tools | tools/{melt,tex,snd,clay,ss,afs,pine,pcsx2*,hd_*}.py, pcsx2-debugserver/, docs/assets.md, docs/hd-*.md | – | free |
| Data | HD art (image work, P115-P123) | assets/hd/ (gitignored, never committed) | – | free |
| Match | Library GCC trials (not built) | tools/libmatch/, tools/test_libmatch.py | – | free |

Tests (`tools/test_*`) belong to their tool's row. **Matching / automatch** = changing src/ (`matching.py run` refuses while someone else holds it; a swarm orchestrator claims it for its run). **Matching tools** = editing those tools.
Claim: Owner `model/session + date`, Status `claimed`; commit alone (`git commit -m "CONTEXT: claim ..." -- CONTEXT.md`); release in your commit. Row taken → stop only work needing it. index.lock → wait 15 s, retry, never delete. Read-only work needs no claim.
**Docs and Backlog**: claim only immediately before editing; hold through edit, verify, commit; release in that commit. An idle claim (no WIP in its files) can be replaced (commit the new claim first); never overwrite others' WIP: defer that row and continue.

## Layout rules
- **Root**: only README/CONTEXT/AGENTS/CLAUDE/NOTES/STATUS/LICENSE, configure.py, requirements.txt, dotfiles, dirs `config include src tools port docs` (+ gitignored). `tools/check_commit.sh` rejects new root files.
- **Docs**: prose in docs/ (matching write-ups docs/matching/, images docs/images/); new doc → one line in docs/README.md. Tool-read data stays where its tool expects.
- **Scratch/logs/one-offs**: `try/scratch/<topic>/` only; `try/` top level is tool-managed state (docs/scratch-lifecycle.md). A script used twice → `tools/` + test + docs/ownership.md entry (tools/README.md).
- **Third-party**: gitignored local installs or submodules; never copy upstream source into tracked paths.
- **Worktrees**: `.claude/worktrees/`, one per task; `git worktree remove` when merged/abandoned. No sibling copies under `~/Sites`.
- **Move/rename**: `git mv`, then `git grep` the old path and fix every hit in the same commit.
- **Debris**: tool output at root/source dirs is a bug (fix path or .gitignore). Unknowns → gitignored `trash/`; delete only with user approval.

## Hard rules
- **Never commit** ISO/ELF, extracted assets, splat asm/bin, `.s`, Ghidra DBs, or anything byte-derived from the disc. Hook: `git config core.hooksPath .githooks`. Add files by name; never `git add -A`/`.`.
- **Verify, don't guess.** Unconfirmed → `maybe_`/`_UNK`/`UNVERIFIED`. Struct fields need evidence (address + xref).
- Ask first: large installs, Docker pulls, system settings, deleting, history rewrites, pushing, starting a CI run (Port CI is manual only: `gh workflow run port-ci.yml --ref <branch>`).
- **No PS2Recomp**: the recomp was removed (P202); don't rebuild it, link it or add code against it. Old behaviour is in git (0069085d) for reference only.
- Blockers (compiler, VU microcode, overlays): present options, don't silently work around. Small commits per milestone.

## Verify
- `ninja` ends with tools/check.py OK (~48 s); `python3 tools/coverage.py --check`. Game INCLUDE_ASM must not rise (before/after in the commit message).
- Port: `make -C port <test>` for touched shims (smoke, spritetest, sndtest, setest, claytest, motiontest, parsetest, slicetest).
- RE/docs: every claim has an address; guesses UNVERIFIED.

## Do not
- Broad wibo kills (`pkill -f wibo`): kill a specific PID. Run MWCC without `</dev/null`. Wait with `while pgrep -f` (matches itself).
- Re-split with splat from a worktree (shared asm/ symlink). Hand-compile a shared TU with errors via mwccgap/wibo (hangs): use tools/tucmp.py on a copy.
- Use `fcntl`, `os.killpg`, `os.kill(pid, 0)`, `start_new_session` or `SIGKILL` in matching tools: use `tools/xplat.py`.
- Write `*/` in PLW.txt comments. Put lasting tools in try/.

## Conventions
- Session/branch/HISTORY title `Category: topic` (Match, Port, RE, Data, Docs). Names: snake_case game fns; SDK names kept (`sceGsSyncV`, `ADXT_*`, `fl*`); unknowns `func_XXXXXXXX`/`D_XXXXXXXX`, PLW `unk_XXX`; synced to config/symbol_addrs.txt.
- PLW.txt: `OFF TYPE NAME  # comment`; `(*)` fn ptr; `0x03E+` union overlay; edit via tools/gen_struct.py, plw_fields.py, plw_type.py.
- Commits: `area: what, +N matched (X game INCLUDE_ASM)` + co-author trailer; X = game only (match_progress.py).
- MWCC 2.4.1.01 `-O3,p`. Workflow: m2c → clean C → compile → cmpfn/tucmp/objdiff → `tools/hand_matches.py set` (never hand-edit STATUS.md). Parallel: queue tools/matching.py; integration needs the lock and a free Match row; full-ELF equality is the gate.

## Glossary
PLW player/object work struct (wk = `PLW *`). lever/lever2 = input relative to facing/opponent (0x700 P, 0x070 K). Grooves C/A/P/S/N/K. TU = one src/*.c. INCLUDE_ASM = function still asm. shim = host reimplementation in port/shims/. flib = game framework (`fl*`).

## Handoff (append to docs/HISTORY.md)
`- YYYY-MM-DD (Category: topic; model): done (commits). Before → after (INCLUDE_ASM, tests). Uncommitted: … Running: … Next: 1–3 steps. Released: rows.`

## Tool notes
- PCSX2 runtime RE: `pcsx2` MCP (127.0.0.1:21512, patched PCSX2 from mrbrainz/PCSX2-MCP-macOS); how-to at the top of docs/mechanics.md; CLI fallbacks `tools/pcsx2dbg.py`, `tools/pine.py`. AX workaround: port/FLIB.md.
- Native dashboard tests: `cargo test --manifest-path tools/dashboard-tauri/Cargo.toml` (≈80 s); build per docs/matching-dashboard.md.
- CLAUDE.md includes this file; AGENTS.md points here.
