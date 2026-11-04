> Archived 2026-11-04: the full pre-rewrite text of docs/matching-dashboard.md (layered history, R-numbered sections, validation narratives). The current guide is docs/matching-dashboard.md; read this only for historical detail.


# Local matching dashboard

A local web page showing matching progress, the queue, workers and runs,
attempts and hand matches. Matching controls are off by default; viewing needs
no build, compiler or account. The opt-in local Qwen launcher below requires the
matching toolchain and Ollama.

## Quick guide

**Needs:** macOS with Python 3.9 or newer (`python3 --version`). Nothing else is
installed. Everything stays on this Mac: the server listens on 127.0.0.1 only.

1. **Open:** double-click **Matching Dashboard.command** in the checkout folder in
   Finder. Terminal opens and your browser shows the dashboard. Keep that
   Terminal window open while you use it.
2. **Reopen:** double-click it again (or reload the tab). The running dashboard
   is reused; the second Terminal window can be closed.
3. **Read it:**
   - *Whole project*: game-code functions matched (headline), libraries kept as
     asm, and the whole ELF; *Session activity*: what happened in a time range.
   - *Workers and runs*: **Idle** means nothing is claimed; *stale* heartbeat
     means "no recent heartbeat", not "stopped"; *unknown* means not recorded.
   - Header: **Live** (updating), **Paused** (your choice), **Disconnected**
     (the server stopped; the last data stays on screen and it keeps retrying).
4. **Inspect a target:** search or sort *Nearest miss first* in the Pipeline tab's target grid,
   then click a row (or Tab to the table, use ↑/↓ and press Enter) to see
   best vs latest score, gates, reasons and the commit.
5. **Stop:** press Ctrl-C in the first Terminal window, close that window, or run
   `"…/Matching Dashboard.command" --stop`. `--status` shows whether it runs.

**If something goes wrong:**
- *"Python 3 was not found" / "3.9 or newer is required"*: install Python from
  python.org/downloads/macos, then double-click again.
- *Port 8765 busy*: nothing to do; another free port is chosen and opened
  automatically (the Terminal and `--status` show the real address).
- *Browser did not open*: copy the `http://127.0.0.1:…` address from Terminal.
- *"Owned dashboard is not responding"*: look at the first Terminal window; press
  Ctrl-C there and double-click again.
- *Disconnected in the browser*: the Terminal was closed or stopped; double-click
  the launcher again.
- *Numbers look old*: the whole-ELF figure reflects the last `ninja` build; queue
  and attempt data appear as soon as matching tools write them. History before
  logging began is shown as missing, not zero.

## Reference

Double-click **Matching Dashboard.command** in the checkout root in Finder.
It opens Terminal and opens your default browser once the dashboard responds.
Paths with spaces are supported. Equivalent command from any directory:

```sh
"/absolute/path/to/Capcom vs SNK 2/Matching Dashboard.command"
```

Python 3.9 or newer is required, with standard library only. Missing or
unsupported Python prints installation instructions and waits for Return in
an interactive terminal. Nothing is installed automatically. Viewing existing
telemetry needs no compiler, game build, model account or paid calls.

Keep the first launcher Terminal open; Ctrl-C stops its server. Closing that
Terminal sends a hangup and stops it too (confirm Terminal's close prompt).
Closing a browser tab leaves the server running. Reopening the launcher reuses
this checkout's server, opens its actual URL and exits; that second Terminal can
be closed without affecting the first. Browser failure prints the URL for manual
opening. No login service or detached background daemon is installed.

From any directory, use these commands to inspect or stop this checkout safely:

```sh
"/absolute/path/to/Capcom vs SNK 2/Matching Dashboard.command" --status
"/absolute/path/to/Capcom vs SNK 2/Matching Dashboard.command" --stop
```

Stop waits for ownership to be released; launch again normally to restart.
Stopping an already stopped checkout is harmless. The server also prints these
stop instructions in its Terminal. The page remains read-only: there is no HTTP
stop endpoint, so a browser cannot stop the process.

The default port is 8765. Append `--port 8766` to prefer another port, or
`--port 0` to request an automatically selected port. If the preferred port is
occupied by another checkout or an unrelated service, a free port is selected.
The actual bound URL is always printed and opened after HTTP readiness. Reopen
uses the existing checkout server even when a different preferred port is given.

Ownership uses the canonical checkout path, an exclusive OS file lock and a
private Unix socket under `/tmp/cvs2-dashboard-<uid>/`. Different checkouts have
different sockets; symlink paths to the same checkout share ownership. Control
commands use that socket, never PID files or process-name kills. Stale sockets
after a crash are replaced only while holding the checkout lock; lock files are
retained to avoid lock replacement races. An unresponsive owned server reports
an error and requires attention in its original Terminal; it is never forcibly
killed. These controls apply to servers started with this lifecycle version;
stop an older server with Ctrl-C in its original Terminal.

For diagnostics, `python3 tools/match_dashboard.py` serves without opening a
browser. `--snapshot` prints sanitized JSON without starting a server. The HTML
must be served by this command, not opened as a file or generic static server.

The dashboard polls every three seconds. Rows are updated in place by target
key, so polling never moves keyboard focus, the search caret, table scroll or
the inspected target. Search filters target/owner names; the state selector
filters queue status. Search, state filter and the selected target are kept in
this browser's localStorage and restored on reload (unavailable storage just
disables persistence). Click a row, or Tab into a table and use Up/Down/Home/End
then Enter/Space to inspect; attempt rows inspect their target. The selected row
is marked (`aria-current`); a selected target that leaves the queue stays
inspected with a "not in the current snapshot" note.

Header states: **Live** (last fetch succeeded), **Paused** (no fetches; shows
the time of the held snapshot; button has `aria-pressed`), **Disconnected**
(time of first failure and retry count; data shown is from the last success,
with its time). "Data from … (N s ago)" ticks every second. Heartbeat ages are
human-readable (`2 min 5 s ago`); rows say active or idle, and an empty
queue is distinguished from "no targets match" (with a Clear filters button).

## Views and navigation (R39)

- **Overview:** Now, recent matches and whole-project progress. At 1280 × 768 the
  current idle overview fits one screen; the match feed and multiple active cards
  scroll within their panels. Narrow screens stack the panels.
- **Targets:** queue counts/landscape, radar and inspection drawer. Inspecting from
  Now, a queue row, worker or attempt opens Targets and focuses the inspector.
  Close inspection clears selection and returns focus to Search.
- **Runs:** session filters, workers, recent runs, parking, attempts, tier statistics
  and queue events. Expand “About these records” for scope and counting details.
- **Notes:** hand matches, data sources, caveats, controls and server help.

The four tabs use standard tab/tablist/tabpanel roles, selected state and roving
focus; Left/Right/Home/End select and focus a view. The selected view persists
with existing filters and selection. URL hashes `#overview`, `#targets`, `#runs`
and `#notes` take precedence over saved view state; invalid values fall back to
saved state or Overview. Polling keeps all data current without switching views,
stealing focus or resetting hidden table scroll. The page remains read-only.

Validation: 199 offline matching tests; final dashboard suite 14 tests. Browser
checks: 1280 × 768 overview fits without document scroll, 375 px has no horizontal
overflow, keyboard tab activation, cross-tab inspection/focus, close/search focus,
reload persistence and Notes hash link. Accessible roles/labels and hidden panel
states checked; no VoiceOver, Safari or Firefox session performed.

## Headline numbers and pace (R40)

Overview has four cards: game-code percentage and net change today; committed game
matches over the last 24 hours with 24 hourly bars; working targets and owners;
and recorded spend today with known/unknown attempt counts. Whole-project,
session and queue cards remain available on Runs; queue landscape stays in Targets.
Headlines always cover all runs, independently of the Runs filters.

Game counts/percentage use the existing R31 inventory. Change and pace count
actual `INCLUDE_ASM(` lines removed minus lines added in committed `src/*.c`
patches on first-parent history, excluding library TUs using `candidates.LIB`.
This avoids guessing from commit titles or candidate scores. Daily change is
signed; pace sums positive net reductions per commit (regressions cannot produce
negative bars). Commit times place each reduction into a one-hour interval in
[24 hours ago, now], oldest first; the chart has a full text equivalent. This
measures committed source reductions, not a new build verification. The bounded
three-day history read is cached by HEAD/day and never serves patch text.
Unavailable git history yields unknown; available history with no reductions is 0.

“Today” is the Europe/London calendar day, including daylight saving. Only timed
call/cpu records count towards spend; run summaries do not duplicate it. A known
CPU cost of zero stays zero; no known cost is unknown, and partial known spend is
shown alongside unknown-cost counts. Untimed attempts and a capped log window
are disclosed in Notes. No completion-time estimate is shown.

Validation: 201 offline matching tests, final 14 dashboard tests, coverage check;
fixtures cover library scope, cache/failure, hourly boundaries, regressions,
future timestamps, daylight saving, summary exclusion and unknown cost/history.
Browser checked live headline values, 24 bars, retained Runs details, 1280 × 768
and 375 px without horizontal overflow. At acceptance: 60.96%, +7 today, 11 in
24 h, 0 active, $0.2747 recorded today (14 known-cost attempts). No matching work
or paid calls were started.

## What the numbers mean

- The queue landscape covers the queue in `try/matching/matching.db`, not every game function.
- Active means claimed, running, integrating, or verified awaiting commit.
  A heartbeat older than 120 seconds is labelled stale only for active tasks;
  age does not establish whether a process is alive or allow recovery.
- Candidate matches are submitted tasks whose current result is `MATCH`.
  Verified means build gates passed; integrated means the queue recorded the
  final commit. The dashboard does not independently recheck commit ancestry.
- Near misses have a current `diff=1` through `diff=8` result and are neither
  integrated nor excluded. This is a display band, not model routing approval.
- Attempt stream shows the newest 200 records in append order, including call
  and summary records. Older work predating logging may have no attempt rows.
- Tier performance and `match_daemon.py report` share tools/match_telemetry.py
  (docs/matching-attempts.md "Counting"): call/cpu records are attempts, run
  summaries are listed but not counted, legacy/incomplete/unlinked records are
  disclosed. MATCH counts are candidate scores, not integrations. Known recorded
  costs are summed; null remains unknown. Telemetry, not a billing statement.
- At most the latest 4 MiB of attempts are read per refresh. When capped, the UI
  explicitly labels totals as windowed. Incomplete/malformed lines are skipped
  with a warning; missing queue/log files show an empty state with a warning.

## Resilience and limits (R33)

- **Bad data degrades per record:** malformed queue tasks and wrong-typed or
  non-object attempt records are skipped with a warning; list/dict/NaN values
  become strings or null; a failing panel computation shows a warning while the
  other panels stay current. A torn queue write shows "Queue unavailable".
- **Log reads are cached and incremental:** appends are parsed from the last
  offset; an unfinished final line is held (warning "Partial final attempt
  record") until its newline arrives; rotation, truncation or replacement (new
  inode, smaller size or changed first bytes) forces a full reread. Only the
  newest 4 MiB of records are kept (sliding window, labelled "windowed");
  `/api/target` uses the same window.
- **Bounded payloads:** 50 history events per task in `/api/status`
  (`history_total` gives the full count), 100 queue events, 200 attempts, 300
  timeline rows per target. A 3,000-task × 400-event queue and a 10 MB log
  stay bounded in tests.
- **HTTP:** GET only; requests whose Host is not `127.0.0.1:<port>` or
  `localhost:<port>`, or whose Origin differs, get 403 (DNS-rebinding guard).
  An unexpected handler error returns 503 JSON and the server keeps serving.
- **Polling:** one request at a time; after failures the page backs off
  3 → 6 → 12 → 24 → 30 s and keeps the last good data with the Disconnected
  label; hidden tabs and Pause stop polling, and showing the tab refreshes.

## Workers and runs (R30)

Read-only, from recorded events only (tools/match_runs.py). **Workers** are
active queue tasks: *active* (heartbeat under 2 min), *integrating* (verified or
integrating: build gates or awaiting commit), *stale* (older heartbeat; the
process may still be alive) or *unknown* (no heartbeat), with owner, elapsed
time since claim and last event. No active tasks = *idle*. **Recent runs**:
the newest 20 supervisor runs under `try/matching/supervisor/<run>/` are
*stopped* when `summary.json` or a final `done:` log line exists (stop reason,
duration, accepted count, per-target results, worker models, reported tokens),
*active* when the log changed within 2 min, else *unknown*; daemon runs are
grouped by R29 `run_id` (owner, targets, tiers, models, last outcome, parking).
Daemon stop reasons print to its terminal and are labelled not recorded.
**Parked targets** use the daemon rule (latest park, cleared by a later MATCH).
Inspection shows the gate trace claimed → submitted → verified → integrated with
times and commit for the latest claim cycle (earlier cycles are counted). Heartbeat age never proves a process stopped; no PIDs are
probed; worker logs, draft paths, claim tokens and manifests are not served,
and paths in stop reasons are redacted. The dashboard never dispatches or
recovers work. Validation 2026-10-28: fixtures cover every state; on real data
all 8 supervisor runs showed stopped with reasons and the queue was idle (no
live workers were started to observe active states).

## Target investigation (R32)

The target pipeline grid filters by search, state, TU and the step a function reached, and sorts by active-first,
nearest miss (smallest nonzero current or best diff) or name; all persist. Each
row shows the queue result plus best and latest scored log results. Inspecting
a target (click, or Enter/Space on a focused row) loads `/api/target?name=TU/FN`
(name must match `[\w.-]+/[\w.-]+` and exist in the queue or log, else 404):
best versus latest score, call/cpu attempts, tiers/models, known/unknown cost,
integration commits, block/exclude/recovery/park reasons and the full timeline
from first to latest record (latest 300 shown). Evidence is an availability
summary only (manifest recorded/present/missing, draft hash, worker log and
attempt evidence counts); manifests, drafts, logs, source, assembly, claim
tokens and nested recovery records are never returned. Local paths inside
free-text reasons and limitations are redacted to `[path]` everywhere.

## Whole-project and session progress (R31)

The **Whole project** panel is separate from the queue-only cards. Its headline
is **game code**: per-TU function counts (`# N funcs` comments written by
tools/find_files.py into `config/cvs2.yaml`) for TUs not matching
`tools/candidates.py` `LIB` (the `--game` rule), minus their `INCLUDE_ASM(`
lines in `src/*.c`. Libraries (SDK, CRI ADX, libc, network; kept as asm by
decision) are shown separately, and the whole-ELF figure (STT_FUNC symbols in
vram 0x100000–0x36B080 of the local `build/SLUS_202.46.elf`) is context only.
TUs without a per-TU count (currently `crt0`, 4 INCLUDE_ASM) are listed.

At 2026-10-28 (4047da8): game 7,331 of 12,028 matched (60.95%, 4,697
INCLUDE_ASM); libraries 28 of 1,874 (1,846 INCLUDE_ASM); whole ELF 7,362 of
13,909 (52.93%; splat comments sum to 13,902). CONTEXT's older "6,547 of
11,889" mixed whole-ELF INCLUDE_ASM with a denominator of unrecorded origin
(close to, but not, the game count) and is not used (UNVERIFIED). Scans are
cached by file mtime; the dashboard never runs ninja, a compiler or a model,
and the ELF figure is only as fresh as the last build.

**Session activity** filters by time range (all, 1 h, 24 h, 7 d; persisted) and
run id (R29 `run_id`; pre-R29 rows group as `legacy`). It shows scored attempts
(call/cpu only), distinct targets, recorded durations, cost/token coverage
(known of total; unknown never zero), queue commits (distinct targets with an
`integrated`/`hand-integrated` event, so repeated events never add) and the
INCLUDE_ASM change from `(N INCLUDE_ASM)` commit-message counts (cached by HEAD
via one read-only `git log`). Untimed records appear only in "all"; history
before attempt logging or without counts in commit messages is missing, not zero.
`/api/status?range=24h&run=<32 hex|legacy>` rejects other values with 400.

## Now (R36/R37)

The first panel shows one card per active target, with its owner, recorded phase,
numbered model call and tier/model when available, elapsed time, heartbeat state,
and recorded attempt cost. Unknown phase/heartbeat/cost stays explicit. The small
chart shows the latest 40 scored call/cpu results since the latest claim;
summary records do not duplicate scores or costs. A text equivalent describes
all plotted scores. Activate a target button with Enter/Space to open inspection.

When idle, it shows the last recorded daemon run's time, targets, candidate and
committed matches and spend, plus the five nearest current misses. Records with
`target-only paddub` skip evidence are excluded. This is based on the retained
log window and queue history, not routing approval; no daemon run data means
unknown history rather than an invented run. A last daemon run here is the R29
per-target run ID, consistent with Workers and runs.

Validation: 198 offline matching tests, desktop/375 px fixture layout, falling
scores 45 → 23 → 8 → 2, keyboard inspection and real recorded idle history checked.
User-approved real observation: hr/hr_scr_ok_check showed Tier 0 with a fresh
heartbeat and diff 8, then returned to idle with one target and $0 recorded spend.
The phase cleared on submission; zero model calls/tokens, no match or source commit.
The real score stayed at 8; falling scores were verified with the fixture.

## Recent matches (R38)

The overview lists the newest 20 recorded queue matches, distinguishing candidate
MATCH from committed integrations. Each row shows the function, matching attempt's
tier/model and recorded cost (unknown stays unknown), commit and relative time.
Integration events are deduplicated by target/commit; commits are reconciled with
the cached git INCLUDE_ASM history used by Session activity. Missing git evidence
is labelled explicitly; git dates fill missing queue dates. This is a queue feed,
not an inferred list of functions from commit subjects. Legacy hand annotations
remain in Hand matches. The log window can limit attempt metadata.

A polite live region displays new commit IDs for ten seconds. The first successful
snapshot establishes a baseline after every load; repeated polls and multiple
functions in the same commit produce no repeated notice. There is no sound.

## Auto-match panel (R102, R104)
The Runs tab opens with **Choose functions** (Targets, How many, and TU only for One TU), shared by Auto-match and local Qwen, with **Fresh game targets** and **Seed game targets** directly visible; then the **Auto-match** panel; then local Qwen collapsed under **Experimental**. The **Auto-match** panel (needs `--allow-local-run`, which `Matching Dashboard.command` passes) runs `tools/match_ladder.py` and shows its latest state file (`try/ladder/**/state.json`, command-line and dashboard runs alike). Page labels map to ladder tiers: Draft t0, Twin copy t1, Auto-fix t2, Shuffle t3 (permuter), Codex t4, Re-fix t5.
- Grid: one row per function, one column per step, then Best and **Next step** (Matched, Ready for / Tried with Codex, Too far off for Codex, Parked, Already tried with Codex, Free pass done). Cells: a green **✓ Match** pill where the step matched, a blue **before → after** pill where it improved, a grey number when unchanged, **—** when the step gave no usable result (hover or Tab to it for the reason, e.g. "No matched twin to copy", "Too far off to shuffle"; reasons come from `match_ladder.why`), **·** after the function already matched, a spinner for the running step, blank when not reached. No legend.
- Summary above the grid: three tiles (Matched N / M; Codex calls used, "/ cap" for dashboard runs, or "Not used"; Closest miss as the smallest remaining diff) and a "Matches by step" bar, hidden when no step matched.
- **Run free pass** (primary button) runs Draft to Shuffle (no model calls) on the functions chosen above.
- **Ask Codex to finish (N calls)** opens a confirm dialog ("Use up to N Codex calls on up to K functions? This uses your ChatGPT plan."); Cancel has focus and Escape cancels. Only **Use Codex** starts a run that also runs Codex and Re-fix. Calls are capped (1–100, default 20; plan-auth Codex reports no dollar cost); the server still rejects a Codex start without the confirmation or with a cap outside 1–100.
- **Advanced**: Shuffle seconds each (default 0 = off since R110: the permuter matched 0 of 226 in R68 and 0 in the ladder runs, and took most of the run time; when on, diff ≤ 3 gets at least 300 s), Send to Codex if diff ≤, Codex call limit (also shown on the Codex button).
- Start is refused while the Matching / automatch row is claimed ("Someone else is matching right now") or a local Qwen run is in progress. **Stop** sends an interrupt; state is saved after every step, so the next run resumes.
- Function choice (R109): both run panels skip library code (`candidates.LIB`, which includes lobby, send, request and lf since 2026-10-31, plus the queue's SDK list `matching.SDK_TUS`/`SDK_FN`, e.g. srd, dtr, `sce*`). Auto-match also skips parked functions and ones an earlier ladder run tried; Near misses are taken smallest diff first, only up to the Codex cut-off. When nothing is left it says so instead of starting. The chosen set is saved in the run settings.
- Matches are candidates; integrate them with the normal locked step.
- Page text never shows ticket ids (test `PlainLanguageTest`); they belong in this guide and commits.

## Hand matches (R35)

`docs/hand-matches.json` is the one editable source for hand-matched functions;
`STATUS.md` is generated from it and must not be edited. Add or update a record:

```sh
python3 tools/hand_matches.py set FN --address 0x... --status matched --tu src/x.c --note "..." [--commit SHA] [--date YYYY-MM-DD] [--verification full-elf-verified]
python3 tools/hand_matches.py check     # schema, unique ids, STATUS.md up to date
python3 tools/hand_matches.py report    # scopes, src evidence, symbol/queue reconciliation
```

Records use the stable id `function@address`; status is matched, close,
functional or unknown; scope is integrated (in `src/`), scratch (matched only
outside `src/`) or unknown. The 131 rows migrated from STATUS.md on 2026-10-28 are
`legacy-unverified` with null date, commit and usage (never inferred) and keep
their original STATUS.md line as provenance. The report checks each integrated
claim against its TU (defined, still INCLUDE_ASM or missing) and its address
against `config/symbol_addrs.txt`; at migration all 127 integrated rows were
defined in src and no addresses conflicted. Two records also appear in the
queue; they are listed as overlap and never added to queue or INCLUDE_ASM totals.
The dashboard's Hand matches panel shows these records and provenance; it serves
no source, JSON file or STATUS.md over HTTP.

The server binds only to 127.0.0.1 and serves exactly the page and sanitized JSON over HTTP.
It does not import the queue's mutation helpers, acquire locks, execute commands,
launch models, or serve source/assembly files, manifests, claim tokens, or raw
nested recovery history. State is read independently from the queue and attempt
log, so a refresh during a transition can briefly show different stages.

## Validation

```sh
python3 -m unittest discover -s tools -p 'test_*match*.py'   # 205 offline tests at R42 (2026-10-28)
```

Release walkthrough (R34, 2026-10-28, from `/` with `BROWSER=/usr/bin/true` so
no real tabs opened): `--status` stopped → launch served 127.0.0.1:8765 →
second launch reused it (rc 0) → page Live, Queue idle, game 7,331 headline,
Enter on a row showed best/latest/gates → foreign Host 403 → `--stop` stopped
it; a repeated stop is harmless → with 8765 held by another listener the
launcher chose 127.0.0.1:53296 and `--status`/`--stop` followed it → empty
PATH printed the Python install message (rc 1). Finder GUI check (user-approved,
computer use): Finder → File › Open on the launcher (same as double-click)
opened Terminal with the server on 8765 and one default-browser (Chrome) tab
showing Live, Queue idle and the 7,331 game-code headline; `--stop` ended the
Terminal process and the tab switched to "Disconnected … retrying every 3 s".

Offline tests simulate Finder executable invocation, paths with spaces, alternate
working directories, missing/unsupported Python and delayed HTTP readiness.
Lifecycle tests cover repeated launch, separate checkouts, occupied ports, safe stop/relaunch, hangup and stale-socket recovery after a forced exit. Unrelated listeners remain alive. HTTP mutation requests are refused.
A static page
test guards keyed (non-rebuild) table updates, keyboard keys, guarded storage and
heartbeat-age formatting (via node when present).

Browser checks for R28 (2026-10-28, built-in Chromium pane, fixture of 60 tasks
rewritten every 2 s, including a very long function and owner name), served with
`handler(fixture_root)` on loopback: focused row, inspection and table scroll
unchanged across three polls; search caret and focus kept while polling; search,
filter and selection restored after reload; empty-filter state and Clear
filters; pause holds snapshot with `aria-pressed=true`; stopping the server shows
Disconnected with retry count and keeps the last rows; reconnect returns to Live;
375 px and desktop widths have no page-level horizontal overflow and long names
wrap. Tests also cover missing state, token removal including nested history, unchanged
queue bytes/no new lock, partial JSONL writes, duplicate-summary exclusions,
unknown costs, and HTTP routes refusing arbitrary repository files.

Inspired by the local live-view approach in
[decomp.wtf](https://github.com/i12bp8/decomp.wtf); implemented independently
against this project's existing queue and attempt schema.

## Function map (R41)

Overview draws local ELF STT_FUNC symbols in address/ROM order, assigned to TUs
using splat code ranges (file offsets + 0xFFF80). No ELF bytes or source text are
served. Missing ELF/ranges disables the map with an explanation; missing names
or source mappings are unknown, never fabricated. Inventory scans cache by path,
mtime and size; queue state overlays refresh with polling.

Matched is green (no source INCLUDE_ASM), asm grey, and queued/active blue
(claimed/running/integrating/verified). Matched today adds an inset dot.
Libraries use the R31 LIB rule and are dimmed. Active cells pulse twice per second;
reduced-motion keeps them solid. Today uses dated queue integration events in
Europe/London, only for functions currently matched. Unlogged integrations cannot
be dated; candidate MATCH does not turn an asm cell green. Source state and last
built ELF metadata do not constitute a fresh byte-equality check.

Hover or arrow keys show TU, function, address and state; Home/End reach the ends.
Click/Enter opens Targets inspection with map metadata plus any queue evidence.
The expandable accessible TU alternative provides a native TU selector and named
function buttons with addresses/states, supporting keyboard inspection without
canvas.

The map has 13,909 real symbol cells. At acceptance, game maps exactly 12,028
functions / 4,696 asm; library maps 1,877 versus 1,874 YAML-counted functions,
with both reporting 1,846 asm. The three-symbol difference is in
scevu0applymatrix (ELF 45, YAML comment 42); it remains visible rather than
altering R31 counts. Four crt0 functions are outside the YAML-counted TU totals.
Whole-tree map asm is 6,546, matching source inventory.

A full paint draws at most 1,024 cells per animation frame (14 chunks for 13,909),
unchanged map payloads skip redraw, and resize cancels/restarts pending paint.
Pulse touches active cells only, twice per second, and stops in hidden views.
A 420px scroll viewport bounds map height; keyboard movement scrolls its selected
cell into view. The TU alternative renders only the selected TU. Desktop 1280px and narrow 375px,
keyboard Enter, TU-list inspection and source spot checks were exercised.
Offline fixtures cover live overlays, cache invalidation, missing evidence,
bounded drawing, unchanged polls, keyboard endpoints and reduced-motion pulse.

## Visual refresh (R42)

Theme defaults to **System** (`prefers-color-scheme`), with **Light** and **Dark**
overrides in the header. The choice persists with the other local preferences;
unavailable storage leaves the current page usable. System changes update the
page and canvas; manual choices ignore them. A theme change repaints the map
using its existing 1,024-cell frame bound; unchanged polls still skip repaint.

Matched/committed is green; all working stages and candidate MATCH are blue;
near misses and warnings amber; assembly/unworked states grey. Queue stages keep
their explicit labels. The map preserves its source/queue states, dim libraries,
keyboard marker and TU text alternative; today has an inset dot and active cells
retain their reduced-motion-aware pulse. State text, labelled legends, numeric
diffs and TU buttons provide alternatives to colour. Headline type is 40px;
prose, badges and inspection use the system font.

Activity timestamps display relative ages and expose exact local date/time plus
timezone in native hover titles. Semantic `time` elements retain ISO timestamps;
ages tick without fetching or replacing rows. Missing/invalid times stay unknown.
Heartbeat ages keep exact recorded times where available; elapsed durations,
calendar dates and historical source disclosures retain their original meaning.

Validation (2026-10-28): 205 full offline matching tests passed after a display
clock name was changed to avoid the existing network-polling assertion; final
17 dashboard tests pass. Palette fixtures check every text/status token against
panel, page, control, hover and selected backgrounds at >=4.5:1, including tab
text against its blue fill. Browser checked 1280x768 and 375x812, both themes,
manual reload persistence, current system-light fallback, exact timestamp title
with timezone, keyboard map End/Enter, close-to-search focus and TU inspection.
A narrow legend overflow found during acceptance was fixed with wrapping flex.
Map chunk/poll/pulse bounds and read-only HTTP boundaries remain covered offline.
The media listener/manual theme override logic is covered by fixtures. No source/build inputs changed; no compiler or build was needed.

## Portable contract (R43)

The proposed [portable v1 snapshot/detail contract](matching-dashboard.contract.md)
is specified and validated offline with wholly synthetic fixtures. The executable
allowlist/semantic validator is `tools/match_dashboard_contract.py`; it rejects
unsupported versions and isolates invalid panels. Current HTTP responses and UI
are unchanged. No second-project or external-tool integration is claimed.

## Adapter boundary (R44)

`tools/match_dashboard.py` is the generic part: loopback HTTP with the Host/Origin
checks, security headers, error isolation (503 keeps the server up), launcher
lifecycle and browser readiness. It imports no project parser and knows no project
paths. It calls one adapter object, by default `Cvs2Adapter` in
`tools/match_dashboard_cvs2.py`; `handler(root, adapter)` accepts any object with:

- `page`: path of the HTML page to serve at `/`.
- `status_query(query)`: validated keyword arguments for `snapshot` from the parsed
  `/api/status` query string, or `None` (HTTP 400).
- `snapshot(**args)`: the JSON-serializable status payload.
- `target_detail(target_id)`: bounded detail for a safe ID, or `None` (HTTP 404).
  The adapter owns ID validation; the server passes the raw `name` value.

All adapter calls are read-only except the backlog board write below. CVS2-owned modules are `match_dashboard_cvs2.py`
(queue and attempt-log reading, sanitization, scores, Now, Recent matches, target
detail), `match_progress.py` (INCLUDE_ASM/ELF/splat inventory, library scope,
function map, London-day pace, git history), `match_runs.py`, `match_phase.py`,
`match_telemetry.py` and `hand_matches.py`. Log and inventory caches are keyed by
absolute path, so separate checkouts do not share state. Its legacy methods
return the existing payload shape (contract records: R45 below); the old names
(`snapshot`, `target_detail`, `clean_task`, …) remain importable from
`match_dashboard`.

Parity (2026-10-28): the live checkout snapshot and a synthetic fixture (queue
with a malformed task, duplicate summary, unknown cost) produced identical output
before and after the extraction, apart from wall-clock fields. 216 offline
matching tests pass, including adapter tests for ID/query validation, a fake
second adapter served through the same handler, and a check that the server
imports no CVS2 module.

## Backlog board (TD-096)

The CVS2 adapter also serves the backlog board at `/backlog/` (linked from the
header as "Backlog board" when available). It serves only `docs/backlogs.html`,
the four active backlog files and their `docs/archive/*-done.js`; anything else
under `/backlog/` is 404. `GET /api/backlog` returns `{backlog key: sha256}` of each
active file, the `base` an edit must quote.

`POST /api/backlog` is the dashboard's only write and touches only backlog files,
never the matching queue. It needs the loopback Host, a same-origin `Origin`
header (absent or foreign: 403) and a JSON body of at most 1 MB (else 400). The
body is passed unchanged to `node tools/backlog.mjs save`, which remains the only
backlog writer (format in docs/backlog-workflow.md): 200 `{ok, hash}`, 409 stale
base, 400 invalid edit, 500 if save could not run. `GET /api/backlog/status` reports changed backlog files, branch, upstream,
commits ahead and the Backlog row owner (from CONTEXT.md). `POST /api/backlog/sync`
runs `backlog.mjs sync`; `POST /api/backlog/publish` syncs, commits only changed
backlog files by name and runs `git push` (TD-099): 409 while the Backlog row is
claimed, 400 with nothing to do or no upstream, 502 if the push fails after a local
commit. Both use the same Host/Origin/JSON guards and one git lock per server.
Other POSTs remain 501, and an
adapter without `backlog_save` (e.g. `--project-json`) offers none of these routes.

## Contract output and a second project (R45)

Both adapters now return contract 1.0 records through the same two methods,
`contract_snapshot()` and `contract_detail(target_id)`, each giving the
`validate()` result `{document, errors}`. The server exposes them read-only:

- `GET /api/v1/snapshot`: 200 with `{document, errors}`; a rejected panel is
  listed under `errors` and left out, other panels stay.
- `GET /api/v1/targets?id=<URL-encoded opaque ID>`: 200, or 404 for an unknown
  or over-long ID. CVS2 IDs are `cvs2:TU/function`.
- An envelope-level failure (bad JSON, unsupported version) is 503 with
  `{error: "ContractError", message}`; the message is validator text, at most
  300 characters, never a path.

The legacy `/api/status` and `/api/target` routes are unchanged. An adapter
without a legacy method gets 404 on that route (the page then uses contract mode,
R46 below).

**CVS2 mapping** (`tools/match_dashboard_cvs2_contract.py`, a pure function of the
legacy payload): progress has `game` and `library` scopes with one function-count
metric each (no INCLUDE_ASM = in C; not a byte-equality claim). Targets are the
queued targets only, with queue status mapped to workflow, source state
`unknown`, the latest line diff as a `line_diff` score, a `candidate` evidence
record for a recorded zero diff and an `integration` record for an integrated
commit. Attempts are the newest 200 rows (incomplete records dropped, parking as
`other`, costs in USD with unknown kept unknown); workers, runs and events come
from the same activity data. The evidence panel is `unsupported` because CVS2
attaches evidence to targets.

**Normalized-JSON adapter** (`tools/match_dashboard_json.py`) reads one local
export file chosen on the command line, never over HTTP:
`{"snapshot": <snapshot>, "details": {"<target id>": <detail>}}`. It parses
strictly (no duplicate keys or NaN, 16 MiB cap), rereads only when size or mtime
changes, looks IDs up without parsing them, and rejects a detail whose target or
project differs from the request. It imports no CVS2 module.

```sh
python3 tools/match_dashboard.py --snapshot --contract            # CVS2, contract form
python3 tools/match_dashboard.py --snapshot --project-json FILE   # validate an export
```

`--contract` works only with `--snapshot`; `--project-json FILE` without
`--snapshot` serves that project (R46 below).

**Second-project fixture** (`docs/matching-dashboard.second-project.json`) is
hand-written and wholly invented ("Lantern Shrine", an imaginary handheld). It
differs from CVS2 on purpose: byte metrics, arbitrary scopes (kernel, menu
overlay, an empty zero-of-zero scope), no addresses, a null source unit, two
targets with the same name and distinct IDs, similarity/byte-diff/custom scores,
known zeros next to unknown and unavailable values, workers `unsupported`,
events `unknown` and runs undeclared. Edit it by hand and rerun the tests to
reproduce.

**Writing an exporter for another project.** Keep the translation in that
project: read its own reports (for example objdiff's report output or a
decomp-toolkit progress file), and write the export file with public labels only.
Report bytes or functions exactly as measured, give every target a stable
opaque ID that survives renames, state each missing measurement as `unknown`,
`unavailable` or `unsupported` with a reason, and describe what each score
measures. Run `--snapshot --project-json` on the result (step-by-step: Adding another
project below). No objdiff or
decomp-toolkit export has been written or tested here; those need their own
tickets and evidence.

Tests (2026-10-28): `tools/test_match_dashboard_portable.py` covers both adapters
through one interface, fixture properties, malformed exports (bounded errors,
isolated panels, wrong version, mismatched detail), cross-project ID/cache
isolation and reload, the import boundary and the v1 HTTP routes. 222 offline
matching tests pass. The live CVS2 snapshot validates with no panel errors.

## Contract mode in the page (R46)

The page has two modes. **CVS2 mode** (default for this checkout) is the existing
page on the legacy routes. **Contract mode** renders any contract 1.0 project from
`/api/v1/snapshot` and `/api/v1/targets`. It starts when `/api/status` answers 404
(an adapter with no legacy routes, such as a JSON export), or for CVS2 with
`http://127.0.0.1:8765/?view=contract`. Serve a JSON export with:

```sh
python3 tools/match_dashboard.py --project-json FILE --open-browser
```

That instance has its own control identity (checkout plus export path), so it runs
beside the CVS2 dashboard; add `--port 0` if 8765 is taken. The launcher readiness
probe now requests `/`, which every adapter serves.

Static page text is neutral ("Matching dashboard"); CVS2 branding is applied only
by the CVS2 renderer, and contract mode takes name, platform, time zone and
revision from the project record. Contract mode shows:

- **Progress:** one card per scope with each metric's label, unit (functions or
  bytes), value, total, meaning and source. A percentage appears only when both
  numbers are known and the total is above zero; otherwise the card says why.
- **Targets:** search and source-unit filter, address order when every target has
  an address, otherwise grouped by source unit. Source state and workflow are
  separate badges with text; scores state kind, value with unit and direction.
  At most 500 rows are drawn, with a count of the rest.
- **Inspection:** click or ↑/↓/Home/End then Enter; shows source unit, address and
  size when given, source state, workflow, scores with meaning and tool, evidence,
  attempts and events from the detail record.
- **What this project provides:** every panel as available, available but empty,
  not provided (unsupported), unavailable, not established (unknown) or not
  declared. A panel rejected by the validator is named in the alert and shows its
  last good copy marked stale, or says there is none.
- **Activity:** newest 50 attempts, workers, runs, events and evidence records.

Search, source-unit filter and selection are stored per project ID; theme,
polling, pause and backoff are shared with CVS2 mode. No map or pace chart is drawn
in contract mode: the contract has no address map or signed pace metric.

Browser acceptance (2026-10-29, built-in Chromium pane, throwaway servers on
loopback for the R45 fixture and for CVS2): fixture at desktop in light and dark
and at 375 px light, CVS2 contract view at desktop and 375 px dark, CVS2 mode at
desktop. Checked: project header and scopes, byte and function units, unknown
and unavailable values, zero-of-zero scope, three score kinds with their meanings,
unsupported/unknown/undeclared panels, grouping by source unit with a null unit,
keyboard End/Enter inspection with focus moved to the detail, search focus kept
across polls, search/selection/theme restored after reload, no horizontal page
overflow at 375 px, no console errors in CVS2 mode. No CVS2 text appeared in the
fixture's rendered page. Acceptance found and fixed a startup ordering error
(contract state read before declaration), now guarded by a test. Not exercised in
the browser: a panel rejected live by the validator (covered offline), a live OS
theme switch, screen readers.

## Adding another project (R47)

The dashboard is a consumer: it never reads another project's source, build or
tools. The project writes one JSON export, and the dashboard serves it.

**1. Copy four files** into any folder, keeping this layout:

```text
tools/match_dashboard.py
tools/match_dashboard_contract.py
tools/match_dashboard_json.py
docs/matching-dashboard.html
```

Python 3.9 or newer, standard library only. No CVS2 code, data, build, compiler,
model account or install is needed; without an export the tool says
`pass --project-json FILE` instead of failing.

**2. Write the export** with a script in that project (the "exporter"):
`{"snapshot": <snapshot>, "details": {"<target id>": <target detail>}}`, both
documents in contract 1.0 ([contract](matching-dashboard.contract.md)). Start from
the invented example `docs/matching-dashboard.second-project.json`. Rules that
matter most:

- **Identity:** `project.id` is stable and unique; target IDs are opaque, stable
  across renames and moves, and never parsed. Prefix them with the project
  (`ls:…`) so two projects cannot collide.
- **Scopes and metrics:** scopes are whatever the project uses (overlays,
  engine, libraries). Report `functions` or `bytes` exactly as measured; never
  derive bytes from function counts. Do not add overlapping scopes together.
- **Unknown is not zero:** a value you did not measure is `unknown`, a measurement
  that failed is `unavailable`, a feature the project lacks is `unsupported`, each
  with a reason. A real zero is `available` with value 0.
- **Capabilities:** declare each panel you provide; leave out the ones you have no
  view on (the page says "not declared").
- **Scores:** pick `line_diff`, `byte_diff`, `similarity` or `custom`, and say in
  `meaning` what the number measures and what 0 or 100 means. Similarity 100 is not
  byte equality unless your comparator guarantees it.
- **Evidence and freshness:** each panel, metric, score and evidence record names
  its `source`, `measured_at` (or null) and `limitations`. Use `fresh` only for a
  recent measurement; it never means "correct".
- **Public text only:** no local paths, tokens, source, assembly or logs.

**3. Validate, then serve:**

```sh
python3 tools/match_dashboard.py --snapshot --project-json data/export.json
python3 tools/match_dashboard.py --project-json data/export.json --open-browser
python3 tools/match_dashboard.py --project-json data/export.json --status   # or --stop
```

Each folder plus export path is its own instance; port 8765 is used if free,
otherwise another port is chosen and printed. Rerun the exporter whenever you
like: the page rereads the file when its size or modification time changes.
Selection of the project is local and explicit (the command line); nothing over
HTTP can choose a file.

**Troubleshooting**

| Symptom | Meaning |
|---|---|
| `Invalid project data: …` on `--snapshot` | The export is malformed (bad JSON, NaN, duplicate key, wrong version, missing `snapshot`). Fix and rerun. |
| `errors` lists a panel; the page alert names it | That panel failed validation and is hidden (or shown stale); other panels are fine. |
| Page says "Disconnected" | Server stopped or the export became unreadable/invalid (HTTP 503 with a short message). |
| A card shows "—" and "no percentage" | One of the two numbers is not known, or the total is zero. Intended. |
| `pass --project-json FILE` | You ran without an export in a folder that has no CVS2 adapter. |

**What has been tested** (2026-10-29): a fresh scratch folder holding only the four
files and the invented export, with no CVS2 code or data, validated the export,
launched through the launcher path (`--open-browser` with the OS browser
suppressed), reused the instance on reopen, reported status and stopped. Over
HTTP: page and v1 snapshot 200, legacy route, export file and tool source 404,
POST 501, foreign Host 403. In the built-in Chromium pane: keyboard inspection,
375 px light and dark with no horizontal overflow, theme kept across reload, no
CVS2 text in the page. CVS2's own launcher, reopen and stop are unchanged
(existing lifecycle tests pass). `test_scratch_project_with_only_generic_files`
repeats the folder, launch, HTTP and stop checks offline. 224 offline matching
tests pass.

**Not tested or not provided:** no exporter exists for objdiff, decomp-toolkit or
any other real tool; such an exporter needs its own ticket and evidence. No
packaging, remote hosting, adapter discovery or plugin system. Contract mode has
no function map or pace chart. Screen readers, Safari/Firefox for contract mode
and a live OS theme switch were not exercised.

## Assisted manual acceptance (R48, 2026-10-28)

Safari native desktop smoke at 1512 × 886: Overview showed Live, 7,332/12,028
(60.96%) and the 13,909-symbol map while polling. The accessible TU disclosure
exposed the crt0 selector and named function/address/asm buttons. Activating
`crt0/func_00100000` opened map metadata in Targets; Close inspection returned
focus to Search. Right Arrow on the Overview tab selected Targets and changed
the URL hash. These are Safari interaction/AX observations, not spoken-output
verification or a complete cross-browser accessibility certification.

With user permission, the macOS Appearance pane changed from its original Light
to Dark and back to Light. With dashboard theme System, Safari's page, status
colours and map changed live in both directions without reloading. Appearance
was restored to Light, and the dashboard's prior Dark preference was restored.

Finder opened `Matching Dashboard.command` with the checkout server stopped.
After serving port 8765, the user pressed Ctrl-C in that launcher Terminal.
The checkout status command reported stopped and HTTP stopped accepting requests;
Safari showed Disconnected with retry backoff and retained the previous data.
Finder reopened the launcher; Safari returned to Live. Terminal GUI automation
was blocked by the computer-use tool, so the keypress was performed by the user.

VoiceOver's original off setting was temporarily enabled with permission. TU
list expansion, VoiceOver navigation keys, function activation and inspector close
were exercised; AX exposed names/states and close returned focus to Search. The
user reported hearing setup audio but no subsequent VoiceOver speech. This run
did not establish a spoken dashboard pass or a cause for the silence. VoiceOver
was restored off. Native Firefox lookup returned `Invalid app`; no installation
or Firefox browser session occurred.

The user authorized one CPU-only target pass, at most 60 seconds, with no models
or integration. Existing queue/phase/heartbeat/tier0/scoring helpers ran
`hr/hr_scr_ok_check`, capped by a separate process-group watchdog. It completed
in 1.57 seconds at diff 8; similarity 0.667 skipped permuting. Integration was
never invoked. The run was shorter than the three-second polling interval and
no active-worker browser state was captured. The final browser showed the new
idle run, one target, no matches and $0. Queue state was submitted with phase
null and zero active claims. Zero model calls/tokens, $0 recorded CPU cost;
local log `try/r48_cpu_check.log`. Source and INCLUDE_ASM remained unchanged.

Validation: 24 offline dashboard tests, coverage --check, backlog sync/check and
diff check pass. No runtime code or build inputs changed in this acceptance work.


## Local Qwen launcher (R84)

Stop an existing dashboard first (the launcher reuses its server), then enable:

```sh
python3 tools/match_dashboard.py --stop
"./Matching Dashboard.command" --allow-local-run
```

The **Run local Qwen** panel selects near misses (queue diff 1–8), a value-ranked
list (`match_classify.py --rank`, then library exclusion), or one TU's remaining
INCLUDE_ASM functions. Target count is 1–100; attempts per target are 1–10.
Set **Start work until** in the server's local clock (HH:MM; defaults to 15 minutes
ahead in the browser). The cutoff prevents new targets and model calls; in-flight
model calls and validation drain. **Stop after target** drains the current target,
while an in-flight deferred CPU repair stops promptly. This is a dispatch cutoff,
not a wall-clock kill deadline for the entire pipeline.
The only model is `local-qwen14b` / `qwen2.5-coder:14b`, with no cloud fallback.
Submitted misses may be retried, preserving the queue's best seed. Verified matches
use the existing full-build gate; **Commit verified matches** defaults unchecked.
Unchecked matches may leave verified source changes for review.

Ollama must answer `/api/version` and list `qwen2.5-coder:14b` at
`http://127.0.0.1:11434`. The panel explains when the server is down, the model is
missing, or another owner holds Matching / automatch. A coordinator already
holding that row can explicitly supply `--local-row-owner 'exact row owner'`;
the page cannot choose or override an owner. A free row needs no owner flag.

Start/stop require same-origin JSON requests and a random server-session token.
Only one run can launch at a time, including across dashboard restarts (an
exclusive file lock is inherited by the daemon). Stop sends SIGINT only to the
tracked child PID and only once. After that child exits, the adapter inspects
queue claims owned by its unique run owner; it force-recovers only claimed/running
tasks with no surviving recorded worker PID. Verified/integrating tasks and
foreign claims are retained for manual inspection. Dashboard shutdown leaves a
running child to drain; a restarted dashboard reattaches using the persisted PID and exact manifest
command identity, refuses another launch until its lock releases, and preserves
claims if process death is uncertain. Logs and target lists live in an ephemeral `/private/tmp/cvs2-work-pipeline-<id>/` folder; the run record, plan and summary are rows in `matching.db` (`runs`).

Progress appears in the existing Now and Runs panels through daemon session IDs.
These controls use CVS2-only `/api/local-run/status`, `/plan`, `/start`, `/seed` and `/stop` routes;
contract 1.0 and other-project adapters remain read-only for matching.

Acceptance 2026-10-29: page launched one near-miss target, one Qwen 14B call
(9.9 s, 605/59 tokens, $0), diff 4; worker validation blocked the candidate,
no integration or commit, 6,414 INCLUDE_ASM unchanged. Runs showed the local tier
and blocked target. Offline tests cover fake Ollama HTTP, fake daemon start/stop,
origin/token guards, selection, restart locking and scoped stopped-claim recovery.


2026-10-29 R84 correction: launcher target sets now filter queue eligibility before
applying Target count: only available targets or submitted non-MATCH retries are
selected. Blocked, excluded, active, integrated, unseeded and submitted MATCH
records are not launched. An empty set explains that no claimable targets remain.
The control retains the last completed run's target outcome, model-call count,
stop reason and sanitized error instead of immediately reverting to Ready;
launch errors remain visible across polling. Regression reproduced a blocked
first near miss starving a one-target test. Fixed page acceptance selected
srd/srd_wait_dvd, made one Qwen call (6.3 s, 518/64 tokens, $0), reported diff 2
and worker validation blocked; no source changes or commits. 48 dashboard and
contract tests pass, including blocked-first selection and short-run feedback.

## Seed fresh game targets

With `--allow-local-run` enabled, **Seed game targets** in **Choose functions** prepares more work for
Auto-match or local Qwen without making a model call. Set **Fresh game targets** (1–100, default 10)
and click the button. The confirmation shows the actual number added and
selects **Value ranked** for the next run. Click **Run free pass** to use the ladder,
or set Attempts and Until and click **Run local Qwen** separately. Local smart pass
does the selected seeding automatically as part of Run.

**Retries** defaults to **Only on progress** (R88 `--retry-policy progress`): Attempts
is the upper limit, but a target gets another call only after a better score or one
repair of a non-compiling/rejected reply; repeated C stops it. A target that stops
without a match is parked and skipped on later clicks until its source, seed drafts,
prompt context or policy version changes. **Every attempt** runs the earlier baseline
loop (all Attempts are used) for paired comparison.

Seeding uses the classifier's value ranking and the shared queue lock. It excludes
all existing queue targets (including blocked or previously attempted records),
known libraries/SDK functions, lobby, handwritten assembly and functions already
implemented in source. It never reopens an existing attempt. It needs no running
Ollama/model; the launcher opt-in, same-origin JSON, session token and ownership
checks still apply. Seeding is refused while a local run is active, another
dashboard holds its run lock, or another owner holds Matching / automatch. A
second row-ownership check runs after ranking before adding targets. There is no
integration, Git commit or source change. CLI equivalent:

```sh
python3 tools/matching.py seed --fresh-game --limit 10
```

The CLI emits JSON containing the actual new target count and IDs. Existing seed
modes are unchanged. Seed confirmations have their own status text, separate from
launch errors and previous-run results.

2026-10-30 page acceptance: seeded one fresh pl1d game target; confirmation showed
1 added, Value ranked selected, no daemon/model call started. 51 dashboard and
38 matching tests passed; source and 6,414 INCLUDE_ASM unchanged.

Now distinguishes recent reported work phases from queue claims without a fresh
phase report. Only recent active/integrating records with a phase get individual
work cards; remaining claims are counted separately with an explicit concurrency
limitation. Overview and Runs label claim counts as Queue claims. A recent
heartbeat alone does not prove execution. Local Qwen processes one target at a
time; earlier failed submissions may retain claims until terminal cleanup.


## One-click Local smart pass (R90)

Select **Workflow → Local smart pass (opt-in)**, choose Near misses, Value ranked
or One TU, review **Run plan**, and click **Run local Qwen** once. Baseline pass
remains the default. Smart selects eligible remaining game targets (fresh inputs
before submitted retries), seeds only missing selected queue entries, runs the
existing CPU preflight, then uses local Qwen with rich source context and progress
retries, repairs the best retained draft, and follows normal worker/TU/full-byte/
coverage gates. **Commit verified matches** remains unchecked by default; source
may be left verified for review. No cloud backend, model download or parallel
model dispatch is introduced.

The read-only plan preview shows the actual target list, missing seeds, stage
sequence, all skip reasons and limits. Foreign/blocked/active/excluded/library/
handwritten/already-matched targets are excluded before applying count. Unchanged
parked fingerprints are excluded in rich/progress mode; an unavailable fingerprint
keeps parked targets out rather than treating them as fresh. Launch re-resolves
and revalidates the plan under the existing one-run lock and row-authority checks.
Seeding errors stop before model dispatch and remain visible across polls/restart.

The page exposes target count (default 1), proposal cap per target (default 1),
global model-call cap (default 10), repair subprocess seconds per target (default
30), total repair seconds per run (default 120), and the dispatch cutoff. Repair
is at most 12 directed variants per target. These CPU limits cover deferred repair;
initial preflight and integration have their existing separate limits. The daemon
also checks the dispatch cutoff before another model call. Advanced baseline
retains the earlier context/retry controls and does not automatically seed.

The run folder's `run.json` (mirrored into the `runs` table) records the resolved plan, explicit session,
owner, source fingerprint, seeded targets and lifecycle; `process.json` stores the
PID separately so a short-lived child cannot overwrite its terminal state.
`summary.json` is reconstructed from all matching attempt records scoped by
session, owner and selected targets, with duplicate attempt IDs ignored. Raw
claim tokens and model/source payloads are not served.

## Local run yield and comparison (R91)

**Local run results → Recorded run** shows the latest or one of the ten most
recent durable summaries. Counts distinguish selected/seeded/skipped/finished
and without-result targets, preflight matches, model calls/strict improvements,
repair improvements/MATCHes, exact candidates, integrations, parked targets and
failures. Verified source without a commit is not counted as integrated. Nearest
retained misses include stage, attempt provenance and stop/review reason. Elapsed
time, integrations/hour and calls/integration are reported; a missing denominator
stays unknown. Interrupted, resumed and integration-rejected records retain their
meaning. Counts do not come from the last 64 KiB of daemon output. Legacy runs
without a launcher manifest retain compatibility feedback from their complete log.

`tools/match_local_bench.py` prepares verified frozen retained seeds and a source/
compiler/context fingerprint, then reuses R86 report/identical-input comparison.
Inference requires the explicit `run --execute --max-calls N --seconds S` command.
It verifies seed hashes and context before/between arms and refuses incomplete
pairs or changed inputs. Both arms use the same targets, seeds, model options and
retained-best CPU repair; context/retry policy differs. The report records actual
calls, tokens, timing, candidate matches/hour and all options. It never writes the
queue or integrates: integrated yield is explicitly unknown, not inferred from a
standalone MATCH. Interrupted/blocked preparations preserve their reason.

2026-10-30 approved live comparison completed in `try/r91-local-pair-ready/`:
baseline eight calls/115.224 s, smart four calls/58.253 s. Neither found an exact
match or a model improvement; both got the same CPU-only pl00_sp53 diff 2 -> 1.
Actual 12 of the approved <=16 calls, within the 900-second dispatch allowance;
no integration or production queue/source changes. These selected near misses
are not a representative hit-rate sample. Smart remains opt-in. Full findings
and report limitations: [local paired experiment](matching-qwen-local-pair.md).

2026-10-30 acceptance: isolated browser fixture launched four unseeded targets in
one click with a fake backend: one preflight match, two model calls producing a
progress MATCH, a retained-best repair MATCH, and one parked near miss. The funnel
showed four calls, three exact candidates, zero integrations and one parked target,
then survived a fresh page. Unit/HTTP tests cover caps, launch/seeding errors,
restart/PID identity, scoped recovery, foreign/library/blocked exclusions, >64 KiB
logs, resumed/deduplicated records, frozen input refusal and integration failure.
No real model calls, production queue changes or game-source edits were made.

## Permuter batches (R73)

**Workers and runs** lists CPU permuter batches (`tools/permute_batch.py`) from their scratch
manifests (`try/runs/*_permuter-batch_*/run.json`): running (process alive), finished, or
ended without a final record; functions done out of the total, MATCH count, time cap and the
latest per-function results from the batch summary file. A missing summary is shown as
unknown, not zero. permute_batch also appends one `cpu` attempt row per function to
the `attempts` table in `try/matching/matching.db` (tier `permuter`, model `none`, cost 0, diff before/after,
wall time, batch session), so target scores and session totals include permuter results;
these rows are not duplicated as daemon runs. Batches started before this change appear
once their manifest records `settings.total`/`out`.

2026-10-30 acceptance: the running R68 batch (226 near misses) showed live as 33/226 done,
0 MATCH, with its latest results, after a dashboard restart; 60 runs/dashboard/contract/
adapter tests pass, including permuter-row contract validation.

## Integrate Auto-match candidates

On Runs → Auto-match, **Run free pass** runs the deterministic CPU steps (`t0`–`t3`).
For the optional LLM step (`t4`), choose **LLM provider** (`Codex CLI`, `Claude CLI`
or `Gemini CLI`) and **Model** (curated presets per provider such as `Terra (low)`,
`Sol (low)`, `Sonnet 5.5 (low)`, `Opus 5.5 (low)`, `Gemini 2.5 Pro`, `Gemini 2.5 Flash`,
or **Custom…** to enter a specific model ID) before clicking **Ask `<Provider>` to finish**
or **Loop with `<Provider>`**. CLI equivalent:

```sh
python3 tools/match_ladder.py run TARGETS.txt --codex --codex-calls 20 --llm-provider claude --llm-model claude-sonnet-5-5
```

**Integrate matches (N)** applies matches from the latest
run that are still assembly in `src/`. Wait for the run to finish first. The
button runs without model calls, re-scores every draft inside the current TU,
backs up existing `try/am` drafts/results and affected source files, then runs
`automatch.py apply --only`. A full byte-identical ELF and `coverage.py --check`
are required before the source commit. A failed final gate restores source and
scratch files; apply/re-score failures are listed for manual follow-up. Logs and
backups stay under `try/ladder/integration/`. Switch-table migrations require
manual integration. No prototype repairs are guessed.

The command is also available from the checkout root:

```sh
python3 tools/match_ladder.py integrate
python3 tools/match_ladder.py integrate [--all | --targets FILE]   # ladder records come from matching.db
```

Integration requires clean tracked files and free Matching / automatch and Docs
ownership rows. It takes the queue integration and local Qwen locks, refuses
active/pending queue work and live legacy ladder manifests, claims Matching before applying, and claims Docs only
for the final HISTORY/Status handoff. It commits ownership claims/releases and
verified source changes, marks integrated functions in the run state, and never
pushes. Ladder runs now hold the shared queue context lock until finished.

**Commit outstanding matches (N)** gathers candidates from every ladder run,
including CLI runs. The displayed count deduplicates functions and excludes
library code and functions already replaced in `src/`. The newest run's draft
wins for duplicates. It uses the same integration transaction in one batch and
marks every originating run after the commit. Every draft is re-scored against
the current TU before applying, including older records without a source hash;
stale or incompatible candidates are listed instead of applied.

```sh
python3 tools/match_ladder.py integrate --all
```


## Pipeline API and store (R146)

All panels and the Contract 1.0 snapshot read `try/matching/matching.db` (queue, attempts, ladder tiers, runs)
through read-only SQLite connections; no `queue.json`, `attempts.jsonl`, ladder `state.json`, `try/runs` or
`try/dashboard-local` file is parsed. One controller drives every run (same token, same-origin and spend rules):

| Route | Purpose |
|---|---|
| `GET /api/pipeline/status` | grid rows (t0..t5), report, pending matches, integration result, loop, Qwen block, recent runs |
| `POST /api/pipeline/plan` | `mode` `cpu` (t0-t3) / `qwen` (local Ollama) / `llm` (codex, claude, gemini; needs `confirm: "spend"`) -> target list, no side effects |
| `POST /api/pipeline/start` | start that mode (add `minutes` + `total_calls` for a loop) |
| `POST /api/pipeline/stop` | stop whichever run is active |
| `POST /api/pipeline/integrate` | locked full-ELF integration (`all: true` for every ladder match, else this run's) |
| `POST /api/pipeline/seed` | seed fresh game targets |

`/api/ladder/*` and `/api/local-run/*` still answer as aliases of the same methods until the R147 page uses the pipeline routes.


## Pipeline tab (single run launcher and target grid)

The old Target radar, Auto-match panel and Experimental local Qwen panel are one **Pipeline** tab. The earlier
sections of this guide describe the same controls under their old names; where they differ, this section wins.

- **Run pipeline** - choose **Targets** (Near misses, Value ranked, One TU, Compile-blocked), **How many**, and
  **Stages**: *Free CPU pass* (Draft, Twin copy, Auto-fix, Shuffle) or *CPU + Model* (adds Model and Re-fix, then
  pick **Model backend**: Local Qwen 14B, Antigravity/Gemini CLI, Claude CLI or Codex CLI, plus a model name).
  The plan line under the form previews the targets without side effects. Advanced holds shuffle seconds, the diff
  gate, the call limit, loop minutes and the Qwen options (workflow, attempts, retries, repair seconds, until, commit).
- **Spend confirmation** - CLI model runs open a dialog naming the backend, model, function count and call cap;
  Cancel has the focus, and only *Spend … calls* starts the run. Local Qwen and the free pass start directly.
  Retry-with-model remains an API option (`set: retry`) but has no button.
- **Integrate matches (N)** - one button for every ready match from any run (the grid's *Ready to integrate*); it runs the
  locked full-build integration. **Stop** stops whichever run is active.
- **Target pipeline grid** - every queued function with its Draft → Twin copy → Auto-fix → Shuffle → Model → Re-fix
  cells and an Integration column (*Ready to integrate*, *Integrated <commit>*, *Needs fix*), whichever tool produced
  the attempts (ladder tiers first, otherwise recorded attempts). Filters: search, state (default *Open*), TU, step
  reached, sort. The server returns at most 300 rows plus the total. ↑/↓/Home/End move, Enter or Space inspects; the
  3-second refresh keeps focus, selection and scroll position. The grid is `GET /api/pipeline/targets`.
- The Runs tab keeps the session telemetry and the **Local Qwen results** history.

The page calls only `/api/pipeline/*`; the `/api/ladder/*` and `/api/local-run/*` aliases remain for old scripts.

## Native app (R148–R151)

`tools/dashboard-tauri/` builds the same dashboard as a desktop app (Tauri v2, Rust backend, no Python needed to browse). It serves the
unmodified `docs/matching-dashboard.html` and `docs/backlogs.html` (Backlog board button / `/backlog/`) from an in-process `cvs2://` origin.

**Build (macOS, once):**

```sh
cargo install tauri-cli --locked --version "^2"
cd tools/dashboard-tauri/app
cargo tauri icon icon-source.svg      # icons/ is generated, not committed
cargo tauri build --bundles app
```

This produces `tools/dashboard-tauri/target/release/bundle/macos/CVS2 Matching Dashboard.app`. **Matching Dashboard.command** opens it when it
exists (no dashboard Terminal window to keep open) and otherwise falls back to `python3 tools/match_dashboard.py`. `--stop`, `--status`,
`--snapshot`, `--contract`, `--open-browser` and `--port` always use the Python dashboard; `CVS2_DASHBOARD_PYTHON=1` forces it.

**Flags** (the app, the `cvs2-dashboard` binary and the `.command` pass them on): `--root DIR` (checkout; default: the checkout above the
app or the working directory), `--project-json FILE` (a standalone Contract 1.0 project such as the R47 fixture: no checkout and no Python,
the page is embedded in the binary), `--allow-local-run` (enable Run / Integrate / Seed; the `.command` adds it), `--local-row-owner NAME`.

**Behaviour:** one window per user session — launching again focuses the running window (it keeps its first `--root` / `--project-json`;
quit it to switch); size and position are remembered (window-state plugin). Run control and the Backlog board's *Commit & push* work like the
Python dashboard (tokens, spend confirmation, row ownership, `try/matching/pipeline.lock`); they need `python3`, `node` and `git` on `PATH`
and a CVS2 checkout. A standalone `--project-json` window is read-only.

**CI:** `.github/workflows/dashboard-tauri.yml` (manual *Run workflow*, or a pushed tag `dashboard-v*`) builds macOS `.app`/`.dmg`,
Windows `.msi`/NSIS `.exe` and Linux `.AppImage`/`.deb` and uploads them as workflow artifacts. UNVERIFIED until the first run: Windows and
Linux bundles (no such host here). Unsigned builds: macOS Gatekeeper asks for right-click > Open once.

See `tools/dashboard-tauri/README.md` for routes, parity tests and known differences from the Python server.
