# Matching dashboard

A local page for matching progress, the queue, runs, attempts and hand matches, with an opt-in **Pipeline** tab that starts
matching runs and integrates matches. It runs two ways from the same pages (`docs/matching-dashboard.html`, `docs/backlogs.html`):

| | Native app (preferred) | Python server |
|---|---|---|
| Code | `tools/dashboard-tauri/` (Rust + Tauri v2) | `tools/match_dashboard.py` + `tools/match_dashboard_cvs2.py` |
| Needs | the built `.app` (below); Python, Node, git only for runs and board publishing | Python 3.9+ |
| Window | its own, no Terminal to keep open, one per session | your browser, Terminal stays open |
| Status | all routes ported (R148–R152) | reference implementation; started directly, kept for `--stop/--status/--snapshot` |

Everything is local: loopback (HTTP mode) or an in-process `cvs2://` origin (app); nothing is sent anywhere. Pre-rewrite
text of this guide: [archive](archive/matching-dashboard-2026-11-04.md) (view-by-view validation notes, R30–R48 acceptance).

## Start it

**Double-click `Matching Dashboard.command`.** It opens the built app
(`tools/dashboard-tauri/target/release/bundle/macos/*.app`), rebuilding it first when app sources are newer. It is app only
(user, 2026-11-04): with no built app it prints how to build one and exits; it never starts Python.
An app that is already open notices the same thing (R158): the build records a content hash of each app source and
`docs/matching-dashboard.html` (`core/src/fingerprint.rs`), and while any differ on disk the Pipeline tab shows
**Rebuild needed** and Run pipeline stays disabled (starts and integrations are refused) until the app is reopened through the launcher.
Run control (the Pipeline tab's buttons) is enabled by the launcher (`--allow-local-run`). Launching again focuses the running
window.

**Or open the app itself** (Finder, Dock, `open`): `tools/dashboard-tauri/target/release/bundle/macos/CVS2 Matching Dashboard.app`
(drag it to the Dock to keep it there). Opened directly, the app does what the launcher does:
- it finds the checkout above its own bundle;
- it takes the login shell's PATH, plus `/opt/homebrew/bin`, `/usr/local/bin` and `~/.cargo/bin`, so python3, node and cargo are found (a Finder-launched app otherwise gets only the system folders);
- run control is on, because the app is the checkout's own build;
- when its sources changed (the same fingerprint as **Rebuild needed**), it runs `cargo tauri build --bundles app` in the background (log: `try/dashboard-build.log`) and quits and reopens itself when the build is done. A failed build keeps the running app and says so in the Pipeline tab. `CVS2_DASHBOARD_NO_BUILD=1` turns this off.

A copy of the .app outside the checkout's build folder does neither: run control stays off unless `--allow-local-run`. Checked 2026-11-26: opened with `open` and no arguments, run control was on and the Pipeline tab loaded. After a source edit, a direct open rebuilt (about 10 s, incremental), quit and reopened the new build, and the new build did not rebuild again. The Python server is started directly: `python3 tools/match_dashboard.py --open-browser --allow-local-run`, plus
`--stop`, `--status`, `--snapshot`, `--contract`, `--port N` (the launcher refuses these flags and prints that command).

Build the app once (and after changing `tools/dashboard-tauri/`):

```sh
cargo install tauri-cli --locked --version "^2"          # once
cd tools/dashboard-tauri/app
cargo tauri icon icon-source.svg                          # icons/ is generated, not committed
cargo tauri build --bundles app                           # → ../target/release/bundle/macos/CVS2 Matching Dashboard.app
```

Run without bundling: `cargo run -p cvs2-dashboard-app` (window) or
`cargo run -p cvs2-dashboard-core --bin cvs2-dashboard -- --port 8766` (loopback server), both from `tools/dashboard-tauri/`.

**Flags** (app, `cvs2-dashboard` binary): `--root DIR` (checkout; default: the one above the working directory or the
executable), `--project-json FILE` (a standalone Contract 1.0 project, no checkout or Python needed, read-only),
`--allow-local-run`, `--no-local-run` (run control off even for the checkout's own build), `--local-row-owner NAME` (the
Matching-row owner the launcher acts for). Environment equivalents: `CVS2_ROOT`, `CVS2_ALLOW_LOCAL_RUN=1` (`=0` = off),
`CVS2_LOCAL_ROW_OWNER`, `CVS2_DASHBOARD_NO_BUILD=1` (no rebuild on open). The app keeps its first `--root` / `--project-json` until quit and
remembers window size and position.

**Python server details.** Default port 8765 (a busy port falls back to a free one; the real URL is printed and opened). One
server per checkout: ownership is the canonical path, an OS file lock and a private socket under `/tmp/cvs2-dashboard-<uid>/`;
reopening reuses it. Ctrl-C or closing the Terminal stops it. Never kill it by process name.

**Troubleshooting.** *Disconnected*: the server/app stopped; relaunch. *Numbers look old*: the whole-ELF figure is the last
`ninja` build; queue data appears as soon as tools write `matching.db`. *"Owned dashboard is not responding"* (Python): Ctrl-C in
its first Terminal, relaunch. Missing history is shown as missing, not zero.

## Reading it

Four tabs (`#overview`, `#targets` = Pipeline, `#runs`, `#notes`); arrow keys move between tabs; the selection, filters and tab
persist in this browser. The page polls every 3 s and updates rows in place (focus, search caret and scroll are kept).
Header: **Live**, **Paused** (your choice) or **Disconnected** (last data stays, retries continue).

- **Overview**: *Now* (active work), *Recent matches*, headline cards (game-code % and today's change, 24 h pace, working
  targets, recorded spend), whole-project numbers and the **function map** (ROM order, matched / working / asm / unknown).
- **Swarm** (Overview, only while a swarm run is active; every swarm run is also under Runs → Recent runs, expandable): one lane per
  worker (`swarm-TAG-wN` owners) with its current target (running claim, else the claim with the latest heartbeat), queued claims
  and done targets (result, attempts, scores), a done/total progress bar and staged/integrated counts from the run's
  `match_swarm.py` runs row (docs/matching-swarm.md). Scores are TU-context tucmp attempts when recorded (R232: workers run `tucmp.py --record`), otherwise the
  worker's `matching.py run` diffs, labelled "run diffs (not TU context)". A swarm worker's queued claims are not listed as
  workers (Now and Runs show one row per swarm worker). A live swarm owner without a runs row still gets lanes.
- **Pipeline**: queue landscape, the **Run pipeline** form, **Integrate matches (N)**, **Stop**, and the target grid (below).
- **Runs**: session filters, workers (idle / stale heartbeat / unknown), recent runs (swarm, permuter, supervisor, daemon), parking, attempts, tier statistics, queue
  events, Local Qwen result history.
- **Notes**: hand matches, data sources, caveats.

What the numbers mean:
- *Game code* = functions matched out of game INCLUDE_ASM + C (library TUs and function names per `config/library_tus.txt`, the one
  list Python and the native core both read, stay asm and are tracked separately); the whole-ELF figure comes from `build/SLUS_202.46.elf`. Today = Europe/London day.
- Pace and daily change count `INCLUDE_ASM(` lines removed minus added in committed `src/*.c` first-parent history, never guessed
  from commit titles. Spend counts only timed call/cpu records; unknown cost stays unknown.
- A queue **MATCH** is a candidate; it counts only after the integration gates (full build, byte-identical ELF, coverage) pass.

### Hand matches

`docs/hand-matches.json` is the one editable source (`STATUS.md` is generated; never edit it):

```sh
python3 tools/hand_matches.py set FN --address 0x... --status matched --tu src/x.c --note "..." [--commit SHA] [--date YYYY-MM-DD] [--verification full-elf-verified]
python3 tools/hand_matches.py check     # schema, unique ids, STATUS.md up to date
python3 tools/hand_matches.py report    # scopes, src evidence, symbol/queue reconciliation
```

Ids are `function@address`; status matched / close / functional / unknown; scope integrated / scratch / unknown. Legacy rows are
`legacy-unverified` with null date and commit.

## Pipeline tab

**Run pipeline…** opens the runner, a drawer on the right (Esc closes it). Pick **Targets** (Selected in the grid, Near misses, Value ranked, One TU, Compile-blocked, Retry tried misses for CPU + Model; compile-blocked functions have no draft, so only local Qwen can work on them), **How many**, and **Stages**:
*Free CPU pass* (Draft, Twin copy, Auto-fix, Shuffle = ladder tiers t0–t3) or *CPU + Model* (adds Model and Re-fix = t4–t5) with a
backend: Local Qwen 14B, Codex, Claude or Gemini CLI plus a model. A plan line previews the targets with no side effects
(`/api/pipeline/plan`). **Steps** picks which ones run, always in the order Draft → Repair compile errors → Twin copy → Auto-fix → Shuffle → Model + Re-fix
(`match_ladder.py run --tiers t0,t_fix,t1,...`). Repair is the Gate Auto-Fixer (below) as a step, only for drafts that do not compile. The Model step follows
CPU + Model. Local Qwen has its own fixed workflow, so it shows no steps. Advanced: shuffle seconds, diff gate (1–40), call limit, loop minutes and total calls, Qwen options.

**Selecting functions (R163).** Tick functions in the target grid (or press X on a row), or narrow the grid (state, TU, step, diff score, blocker) and use
*Select all shown*, for example for one whole TU. The selection stays while filters change, up to 300 functions. *Run selected (N)…* opens the runner on it.
Functions already matched and library code are left out, and the plan line says so. Steps that already ran on the same draft run again for selected functions
(`--rerun`), but an unchanged draft is never sent to a model twice. Local Qwen takes at most 100 of them.

**Live output (native app).** The runner shows the end of each worker's log while it works (`GET /api/pipeline/log`): the pipeline run (one line per
function and step), local Qwen and integration. The ladder works on one function at a time, so a run has one pipeline worker.

**Guards** (enforced server-side in both implementations):
- *Token*: every POST must carry the per-process token from `/api/pipeline/status` (absent unless run control is enabled; a restart
  changes it). Same-origin `Origin` and a JSON body of 1–1,000,000 bytes are required.
- *Spend confirmation*: CLI-model modes need `confirm: "spend"` (the page asks, naming backend, model, count and call cap).
  Free pass and local Qwen start directly. Call cap 1–100 per run; loops 1–720 minutes, 1–1000 total calls.
- *Row ownership*: nothing starts while someone else holds the **Matching / automatch** row in `CONTEXT.md` (the launcher's
  `--local-row-owner` is the one owner it may act for), while another run is active, or while integration runs.
- *Local Qwen* also needs Ollama on `127.0.0.1:11434` with `qwen2.5-coder:14b`, and the OS lock `try/matching/pipeline.lock`
  (held by the daemon, so it outlives the dashboard). Stop sends SIGINT to the run's process group (Windows: `taskkill /T`,
  UNVERIFIED); in-flight work drains. Never `pkill -f wibo`.

**Integrate matches (N).** Runs `tools/match_queue_integrate.py integrate` (never pushes): the locked full-build ladder integration, then
the queue's `submitted` MATCH tasks (left by daemon/supervisor runs) through `matching.py integrate-batch`, a path-limited commit and
`finish`. N counts both: best-score-0 ladder drafts and submitted MATCH queue tasks (unparked, still INCLUDE_ASM), excluding library/SDK
code; drafts integration already rejected show as **Needs fix** until the draft or its TU source changes.

**Messages.** Every refused or failed action (a start with no eligible targets, a bad token, a spend refusal, a run that exits
failed, integration refusals) is shown in the Pipeline tab's **Messages** list (opens when a new one arrives) and appended to
`try/matching/dashboard-errors.jsonl` (`{time, source, status, message}`; identical repeats collapse; trimmed at 512 KB). The list is
`GET /api/pipeline/errors` (native app only).

**Gate Auto-Fixer (R161, native app only).** The Pipeline tab's *Gate Auto-Fixer* drawer lists ladder targets stuck at the compile gate
(`tools/match_gate_fix.py list`, static classes: already matched, compile error, m2c stack locals, m2c float move, no draft). *Repair*
(one function) or *Repair all fixable* (10 per click, `POST /api/pipeline/gatefix` `{action: list|fix, targets|class, limit}`) runs
`match_gate_fix.py fix`: functions already out of INCLUDE_ASM are closed in the ladder and queue; the rest are compiled with `tools/tucmp.py`,
call-argument-count errors are fixed (pad with 0 or drop trailing arguments), scalar PLW members that m2c indexed like arrays are rewritten as `(*(&wk->unk_025 + N))` (R167) and `uninit_aN` locals become parameters, re-compiled up to six rounds, and a draft that compiles
replaces `try/am/FN.c` (old copy `FN.c.orig`) and gets its diff as the ladder record's best score, so Retry and the model pool pick it up.
Refused while a ladder or Qwen run is active. Progress is the status `gatefix` field. Stack/float classes need a hand fix or the model.

There is no seed step (R160): every game-code function still in asm is queued as unworked in matching.db automatically (`tools/matching.py index-catalog`, run by the app and adapter at start; free when nothing changed; library code and lobby are skipped).

**Target grid.** Every queued function with Draft → Twin copy → Auto-fix → Shuffle → Model → Re-fix cells and an Integration
column (*Ready to integrate*, *Integrated <commit>*, *Needs fix*, or git evidence such as `committed abc1234`). Filters: search,
state (default *Open*), TU, step reached, diff score (`max_diff=`), blocker (`blocker=compile|diff|unchanged|parked|rejected`); sorts: active, nearest miss, name. At most 300 rows plus the total. A row shows its queue owner
only while it is claimed, running or integrating (R233; a submitted or integrated row keeps no old owner).

Work folders live in `/private/tmp/cvs2-work-pipeline-<id>/` (targets, logs, manifest); the durable record is the `runs` row.

## Data and routes

Reads only: `try/matching/matching.db` (SQLite WAL, read-only connections), `build/SLUS_202.46.elf`, `config/cvs2.yaml`,
`src/*.c`, `docs/hand-matches.json`, `config/symbol_addrs.txt`, `CONTEXT.md` (row owners), `git log`. The server serves the page
and sanitized JSON only, never manifests, tokens or raw recovery history. C source and assembly leave only through
`POST /api/workbench`, `/api/structs` and `/api/runtime` (below), which need the page's run-control token; nothing is exported. A draft may include
only project headers: other includes, `INCLUDE_ASM` and `.incbin` are refused before anything is compiled.

| Route | Purpose |
|---|---|
| `GET /api/status?range=&run=` , `GET /api/target?name=` | snapshot, target detail |
| `GET /api/v1/snapshot`, `GET /api/v1/targets?id=` | Contract 1.0 (below) |
| `GET /api/pipeline/status` | live controller state, grid rows, report, pending / needs_fix, loop, Qwen block, runs |
| `GET /api/pipeline/errors` | last 50 logged refusals and run failures (native app) |
| `GET /api/pipeline/targets?status=&sort=&stage=&tu=&q=&max_diff=&blocker=` | filterable target grid |
| `GET /api/pipeline/log?lines=` | the end of each worker's output (native app) |
| `POST /api/pipeline/plan|start|stop|integrate|seed` | run control (guards above) |
| `GET /api/backlog`, `/api/backlog/status`, `/backlog/…` | board data hashes, git state, board page |
| `POST /api/backlog`, `/api/backlog/sync`, `/api/backlog/publish` | board writes (below) |

The legacy `/api/local-run/*` and `/api/ladder/*` aliases exist only in the Python server (the native app answers 501).

**Backlog board** (`/backlog/`, `docs/backlogs.html`): serves only the four active backlogs and their archives. `POST /api/backlog`
is `tools/backlog.mjs save` semantics: `{backlog, base: sha256 of the file as loaded, op: upsert|reorder, …}` → 200 `{ok, hash}`,
409 stale base, 400 invalid (schema, duplicate id, missing dependency). `sync` archives Done / Won't fix tickets and regenerates
`completed_ids`. `publish` syncs, commits only the changed backlog files by name and pushes: 409 while the Backlog row is claimed,
400 with nothing to do or no upstream, 502 if the push fails after the local commit. The native writer is byte-identical to the
Node one (tested). Format: [backlog-workflow.md](backlog-workflow.md).

## Native backend and parity

`tools/dashboard-tauri/README.md` has the crate layout, routes and known differences. In short: `core/src/server.rs` is the single
router; `control.rs` runs the pipeline (target *selection* still calls the Python helpers through
`tools/dashboard-tauri/helpers/control_helper.py`); `backlog.rs` writes the board; `pipeline.rs`/`snapshot.rs`/`progress.rs` read
the store. `cargo test --manifest-path tools/dashboard-tauri/Cargo.toml` compares the native payloads field by field with the
Python server on a synthetic fixture and the live checkout (≈80 s), and checks guards, refusals, run records, process-group
cleanup and byte-identical backlog output against Node. CI: `.github/workflows/dashboard-tauri.yml` (manual or `dashboard-v*`
tag) builds macOS, Windows and Linux bundles; only the macOS app has been exercised.

## Portable contract and other projects

The page also renders any project that exports a normalized snapshot: [Contract 1.0](matching-dashboard.contract.md)
(`contract_version`, project, capabilities, six panels). `tools/match_dashboard_contract.py` is the validator,
`tools/match_dashboard_json.py` the JSON adapter, `tools/match_dashboard_cvs2_contract.py` the CVS2 exporter. Serve or validate a
project: `python3 tools/match_dashboard.py --snapshot --project-json FILE` (add `--contract` for this checkout), or open the app with
`--project-json FILE`. The synthetic second project is `docs/matching-dashboard.second-project.json` (R45/R47 fixture). The
adapter interface (`page`, `status_query`, `snapshot`, `target_detail`, optional contract/backlog methods), the step-by-step
"adding another project" onboarding and the assisted acceptance checklist (R44–R48) are in the
[archive](archive/matching-dashboard-2026-11-04.md#adapter-boundary-r44).

## Tests

```sh
python3 -m unittest discover -s tools -p 'test_*.py'      # all Python tests; test_match_dashboard*.py cover the server
cargo test --manifest-path tools/dashboard-tauri/Cargo.toml
```

Known failure: `test_match_dashboard.py::test_backlog_board_routes_and_save`. Dashboard tests copy a fixed list of tool modules
into a temp checkout (`test_checkout_lifecycle`): add new shared modules (like `xplat.py`) there.

## Function workbench (R162)

**Open IDE** in the target inspection, or **Workbench…** in the Pipeline tab with any `TU/function` typed in. App only: the
Python server has no `/api/workbench`. Backend `tools/match_workbench.py`; source always means git HEAD.

- **Draft**: the committed definition for a function already in C, and the drafts `matching.db` holds. Edits stay in the open
  page (also when you switch functions); nothing is saved until Promote.
- **Cmd/Ctrl+Enter** compiles the whole TU with the draft in place through `tucmp.py` and shows original and compiled
  instructions side by side. Amber rows differ. Violet rows score as equal but name another symbol or `lui` constant, which only
  the build check catches.
- **Original column**: the splat `.s` for a function that is still `INCLUDE_ASM`. A function already in C has none, so its
  committed code is used, and only if every word equals `disc/SLUS_202.46` (linker-filled fields skipped).
- **Look-alikes / Callees**: C of functions with the same instruction shape in the original executable; signatures of direct calls.
- **Try permuter**: two minutes of `permute.py` for a function that is still assembly. It compiles the draft on its own, so the
  draft needs its includes and declarations. Stop keeps the best result so far.
- **Promote to src/**: only for game code still in assembly, with a draft that just compiled to 0 differences. It runs
  `match_queue_integrate.py` for that one target (draft gate, tucmp, queue lock, free Match row, full build, byte comparison,
  commit) behind the same guards as Integrate matches.

Measured 2026-12-08 on the host with a load average of 12 to 20: 445 matched functions picked at random all compiled back to 0 differences;
compile and diff took 0.45 s median, 0.62 s at the 90th percentile, 2.7 s worst. Promotion in a separate clone with one function
put back to assembly took 56 s and stayed byte-identical. Tests: `tools/test_match_workbench.py`, `core/tests/control.rs`.

## Structs and symbols (R165)

**Structs and symbols…** in the Pipeline tab; app only, backend `tools/match_structs.py`.

- **PLW fields**: `include/fields/PLW.txt` beside the loads and stores the original executable makes through each field. Accesses
  come from functions whose C definition takes `PLW *` (8,072 on 2026-12-08); a register counts only while it holds that argument on every
  path, so pointers reached another way (`wk->owner`, globals) are not covered. Conflicts: `width`, `sign`, `float`, and accesses
  outside every field (`unnamed`). A conflict is a lead, not proof: `swc1` at 0x03C in `bat_100_init` is a 12-byte position copy,
  and some functions reuse the struct for something else.
- **Save, add or remove a field** edits `PLW.txt`, runs `gen_struct.py`, and for one named file also `plw_type.py` and `plw_fields.py`.
  Changing a name rewrites its `->name` uses in `src/`; it is refused when another struct or the port and tools use that name.
- **Symbols**: search `config/symbol_addrs.txt` by name or address and rename. The name changes in `symbol_addrs.txt`, `c_data.txt`,
  `guest_pointers.txt` (then `guest_image.py check`), `src/` and `include/` (not in strings or prose), and the assembly is split again. Names the port, tools or other data files use are
  refused, and so is a rename that changes the frame-data export, whose labels are published.

Every change is one transaction: integration lock, free ownership rows (Matching / automatch, Shared headers; Frame data and Game slice / build
for a rename), committed inputs, then `ninja`, `check.py` and `coverage.py --check`, then a commit of just those files. A failure or
interrupt puts every file back and rebuilds. After a hard kill the journal `try/matching/struct-edit.json` makes the next change undo
it first, unless someone has edited those files since. Tests: `tools/test_match_structs.py`, `core/tests/control.rs`.

## PCSX2 runtime (R164)

App only, with run control on. The page asks `127.0.0.1:21512` (the patched PCSX2's DebugServer, `tools/pcsx2-debugserver/`) for its
state every 5 s, every second while the view is open or an entry breakpoint waits. The top bar then shows the state with **Pause/Resume**,
**Step**, **Next frame** (to 0x001359D4 in `flFlip`) and save states; the state button opens the view. Backend `core/src/runtime.rs`,
one route `POST /api/runtime`; it starts no emulator, writes no emulator memory or registers, and never clears breakpoints in bulk.

- **Pause before read** (PCSX2/pcsx2#14589) is enforced in the backend. PCSX2 reports "paused" before its CPU thread stops, so a read
  needs pc and cycle count unchanged for 80 ms, checks again before every single read and at the end, and otherwise returns nothing.
- **Break on entry in PCSX2** in the workbench sets a breakpoint and resumes a paused game. When the game calls the function, `a0`-`a3` are
  shown with the types of its C definition, and `PLW *` arguments with their main fields. The breakpoint stays until removed.
- **View**: both players' PLW fields (`PLW.txt`), changes since the last stop, "stop when written" watchpoints, breakpoints with a PCSX2
  condition, registers and call stack. Picking a field gives a `traced (PCSX2, date)` citation to copy into docs/mechanics.md.
- **Patched game**: code 0x100000-0x37C77F is compared with `disc/SLUS_202.46` at the first stop, the places PCSX2's Full Frame Mode changes
  at every stop. A difference, or a missing ELF, shows a warning and gives no citation. Patches that change only data are not seen.
- **Step** treats a branch and its delay slot as one step and removes its temporary breakpoints. One that is not reached (2 s, frame 3 s)
  ends paused with a note.
- **Save/Load state** asks first, uses PINE (slot 28011, one client at a time) and only for SLUS-20246.

Checked 2026-12-08 against a mock DebugServer only, also one holding real memory from two save states (clean: no difference; PRO
disc: 83 changed instructions). UNVERIFIED with a running PCSX2. Tests: `core/tests/runtime.rs`, `tools/test_match_runtime.py`.
