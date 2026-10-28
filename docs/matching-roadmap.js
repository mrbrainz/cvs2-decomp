// Active backlog. Models: read this file; completed_ids resolves Done dependencies without archive reads.
// Complete a ticket here, then run: node tools/backlog.mjs sync
(window.BACKLOGS ||= {})["matching"] = {
 "name": "Matching roadmap",
 "data": {
  "title": "Matching roadmap",
  "updated": "2026-10-28",
  "baseline": "6,561 INCLUDE_ASM of 11,889",
  "sizes": {
   "XS": "under 1 hour",
   "S": "half a day",
   "M": "1-2 days"
  },
  "columns": [
   "Backlog",
   "Ready",
   "In progress",
   "Blocked",
   "Done"
  ],
  "phases": [
   {
    "id": "P1",
    "name": "Measure"
   },
   {
    "id": "P2",
    "name": "Headless dispatcher"
   },
   {
    "id": "P3",
    "name": "Cheap tiers first"
   },
   {
    "id": "P4",
    "name": "Multi-model routing"
   },
   {
    "id": "P5",
    "name": "Budget-bounded runs"
   },
   {
    "id": "P6",
    "name": "Throughput"
   },
   {
    "id": "P7",
    "name": "Agent interface"
   },
   {
    "id": "P8",
    "name": "Live dashboard: usability and completeness"
   }
  ],
  "activities": [
   {
    "id": "R15",
    "order": 16,
    "phase": "P4",
    "title": "Learned routing",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "R14",
     "R02"
    ],
    "description": "After a few hundred attempts, route each failure class to the cheapest model that matches it.",
    "done_when": "Routing report from attempts.jsonl; router uses it.",
    "note": "2026-10-28 s92: tools/match_route.py report + match_daemon run --learned-routes built and tested offline on synthetic logs. Real log has 14 claude-haiku rows: no class reaches 20 targets, so no routes yet. Stays open until approved multi-model attempt data exists. 2026-10-28: user parked the capped data run (est. ~$50 haiku+sonnet, 150 targets) to save weekly usage; revisit when attempts accumulate from normal runs."
   },
   {
    "id": "R27",
    "order": 28,
    "phase": "P8",
    "title": "Dashboard: predictable start, reopen and stop",
    "size": "S",
    "status": "Backlog",
    "depends": [
     "R26"
    ],
    "row": "Live dashboard",
    "read": [
     "docs/matching-dashboard.md",
     "tools/match_dashboard.py",
     "docs/matching-dashboard.html",
     "tools/test_match_dashboard.py"
    ],
    "description": "Define ownership and lifecycle for the local server. Reopening the launcher should reuse a healthy dashboard for this checkout rather than create duplicates. Distinguish another checkout and unrelated services on the port; choose a free port and communicate the actual URL when needed. Provide an obvious safe stop action/status, document whether closing a tab stops the server, and clean up only processes this launcher owns. Do not make a persistent login service by default.",
    "done_when": "Repeated launches reuse one server; occupied-port and other-checkout scenarios open the right dashboard; a user can stop and relaunch without finding PIDs or killing unrelated Python processes; closing-tab and terminal behaviour are explicitly documented and tested."
   },
   {
    "id": "R28",
    "order": 29,
    "phase": "P8",
    "title": "Dashboard: stable refresh and accessible navigation",
    "size": "S",
    "status": "Backlog",
    "depends": [],
    "row": "Live dashboard",
    "read": [
     "docs/matching-dashboard.md",
     "tools/match_dashboard.py",
     "docs/matching-dashboard.html",
     "tools/test_match_dashboard.py"
    ],
    "description": "Replace full table/filter rebuilds on each poll with updates that preserve keyboard focus, selection, scroll position and inspection. Persist useful search, status and selected-target state across refresh/reload. Improve active versus idle wording, human-readable heartbeat ages and empty/error states; provide keyboard access to attempt inspection and accessible status indicators. Check narrow-window layout and long function/owner names.",
    "done_when": "While polling, a keyboard user can filter, move between rows and inspect targets without focus or scroll jumps; filters and selection survive refresh/reload; pause/resume and disconnection are unambiguous; desktop and narrow layouts pass documented browser and accessibility checks."
   },
   {
    "id": "R29",
    "order": 30,
    "phase": "P8",
    "title": "Dashboard: complete, consistent attempt telemetry",
    "size": "M",
    "status": "Backlog",
    "depends": [],
    "row": "Matching / automatch",
    "read": [
     "docs/matching-dashboard.md",
     "tools/match_dashboard.py",
     "docs/matching-dashboard.html",
     "tools/test_match_dashboard.py",
     "docs/matching-attempts.md",
     "tools/matching.py",
     "tools/match_daemon.py",
     "tools/match_supervisor.py"
    ],
    "description": "Audit daemon, supervisor, manual queue runs and CPU tiers for telemetry gaps before adding headline statistics. Define stable run/attempt identifiers, timestamps and call-versus-summary semantics shared by reports and dashboard. Reuse a common read-only aggregation layer instead of duplicating match_daemon.report exclusions. Preserve existing logs and disclose missing historical coverage; distinguish unknown usage/cost from zero and candidate matches from verified/committed results. Any changes to shared producers require the Matching / automatch ownership row and coordination with active work.",
    "done_when": "Offline fixtures for every supported producer agree between CLI report and dashboard without double-counting summaries, retries or repeated target matches; incomplete legacy records stay visible as incomplete; no historical costs/tokens are fabricated; required producer changes are separately verified without paid calls."
   },
   {
    "id": "R30",
    "order": 31,
    "phase": "P8",
    "title": "Dashboard: worker and run activity view",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "R29"
    ],
    "row": "Live dashboard",
    "read": [
     "docs/matching-dashboard.md",
     "tools/match_dashboard.py",
     "docs/matching-dashboard.html",
     "tools/test_match_dashboard.py",
     "docs/parallel-matching.md",
     "tools/match_supervisor.py",
     "tools/match_daemon.py"
    ],
    "description": "Show active runs/workers, owner/backend/model when recorded, current target, elapsed time, heartbeat freshness and last outcome. Surface supervisor/daemon stop reasons, parked targets and the candidate-to-integration gate stages using recorded events. Distinguish idle, stale/unknown and confirmed stopped; do not infer process death from heartbeat age. Keep the viewer read-only and avoid exposing claim tokens or raw logs.",
    "done_when": "Fixtures and an approved observation of existing activity demonstrate active, idle, stale, stopped and integrating states; a user can trace a target from attempt through gates to commit and see stop/parking reasons; absence of metadata is labelled unknown; dashboard never dispatches or recovers work."
   },
   {
    "id": "R31",
    "order": 32,
    "phase": "P8",
    "title": "Dashboard: trustworthy project and session progress",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "R29",
     "R35"
    ],
    "row": "Live dashboard",
    "read": [
     "docs/matching-dashboard.md",
     "tools/match_dashboard.py",
     "docs/matching-dashboard.html",
     "tools/test_match_dashboard.py",
     "tools/matching.py",
     "docs/matching-attempts.md"
    ],
    "description": "Add clearly labelled whole-project progress alongside the existing queue-only counts, using an established function inventory/INCLUDE_ASM count rather than the stale CONTEXT headline or queue size as denominator. Add time-range/run filters and committed matches over time; show attempt count, distinct targets, durations and known/unknown usage coverage separately. Historical rates require recorded timestamps; do not invent past coverage. Cache project scans so polling does not repeatedly traverse source or invoke builds.",
    "done_when": "Project totals reconcile with the chosen inventory at a documented revision/time; queue-only and project-wide measures cannot be confused; duplicate attempts do not inflate committed-match counts; range/run filters reconcile with fixture events; missing history and cost coverage are visible; no build or model invocation is needed."
   },
   {
    "id": "R32",
    "order": 33,
    "phase": "P8",
    "title": "Dashboard: target investigation and evidence summary",
    "size": "S",
    "status": "Backlog",
    "depends": [
     "R29",
     "R35"
    ],
    "row": "Live dashboard",
    "read": [
     "docs/matching-dashboard.md",
     "tools/match_dashboard.py",
     "docs/matching-dashboard.html",
     "tools/test_match_dashboard.py"
    ],
    "description": "Expand target inspection with chronological attempt/diff history, best versus latest result, tier/model and usage when available, parking/block reasons and integration commit. Add near-miss sorting and useful target/TU/owner/tier filters. Show a sanitized evidence-availability summary; do not turn the server into an arbitrary file browser or serve source, assembly, claim tokens, raw manifests or nested recovery records.",
    "done_when": "A near-miss target can be found, sorted and inspected from first attempt to latest result and commit where present; best and latest scores are distinct; missing evidence is explicit; keyboard interaction works and HTTP boundary tests prove repository/scratch files and secrets remain inaccessible."
   },
   {
    "id": "R33",
    "order": 34,
    "phase": "P8",
    "title": "Dashboard: resilient polling and bounded data access",
    "size": "M",
    "status": "Backlog",
    "depends": [],
    "row": "Live dashboard",
    "read": [
     "docs/matching-dashboard.md",
     "tools/match_dashboard.py",
     "docs/matching-dashboard.html",
     "tools/test_match_dashboard.py"
    ],
    "description": "Make malformed/unexpected queue and attempt data fail gracefully without blanking the page or crashing a handler. Bound history payloads and support pagination/incremental or cached log reads with explicit retention/window semantics. Handle log growth, truncation/rotation and queue replacement; prevent overlapping requests, back off on failure and reduce work for hidden/paused tabs. Keep loopback binding and restrict accepted host/origin behaviour as appropriate for a local viewer.",
    "done_when": "Offline cases cover wrong field types, partial append, malformed queue, replacement, log rotation and histories beyond a representative large fixture; handlers remain responsive with bounded payload/read costs; the UI retains the last good data with a clear stale indicator; HTTP routes remain read-only and expose no secrets."
   },
   {
    "id": "R34",
    "order": 35,
    "phase": "P8",
    "title": "Dashboard: user handoff and release checklist",
    "size": "S",
    "status": "Backlog",
    "depends": [
     "R26",
     "R27",
     "R28",
     "R30",
     "R31",
     "R32",
     "R33",
     "R35"
    ],
    "row": "Live dashboard",
    "read": [
     "docs/matching-dashboard.md",
     "tools/match_dashboard.py",
     "docs/matching-dashboard.html",
     "tools/test_match_dashboard.py",
     "CONTEXT.md",
     "docs/backlogs.html",
     "docs/parallel-matching.md"
    ],
    "description": "Finish the dashboard as a discoverable project tool: link launch instructions from the project entry point/backlog board and consolidate a short user guide for opening, stopping, troubleshooting and understanding metrics. Record macOS prerequisites, local-only behaviour, telemetry coverage and validation results. Perform an end-to-end walkthrough from Finder launch through viewing updates and stopping; do not require paid matching runs or cloud publication for acceptance.",
    "done_when": "A user following the short guide can launch, reopen, interpret idle/live data, inspect a target, handle a missing-runtime/occupied-port error and stop the dashboard without developer assistance; launcher/server/UI checks pass; links are discoverable and ownership/HISTORY handoff is complete."
   },
   {
    "id": "R35",
    "order": 36,
    "phase": "P8",
    "title": "Dashboard: migrate STATUS.md to structured hand-match records",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "R29"
    ],
    "row": "Live dashboard",
    "read": [
     "STATUS.md",
     "CONTEXT.md",
     "tools/coverage.py",
     "tools/matching.py",
     "docs/matching-attempts.md",
     "docs/matching-dashboard.md",
     "tools/match_dashboard.py",
     "docs/matching-dashboard.html",
     "tools/test_match_dashboard.py"
    ],
    "description": "Migrate the manually maintained STATUS.md table to versioned structured hand-match records and a single documented update workflow consumed read-only by the dashboard. Preserve every function, address, status, note and evidence reference. Distinguish scratch-only, integrated, close, functional, unknown and unverified legacy claims. Use stable target identities and reconcile overlaps with queue/attempt records without double-counting. Keep hand-match annotations separate from authoritative whole-project coverage. Retain STATUS.md as a reproducibly generated view or migration pointer; document one editable source and update entry-point instructions. Unknown dates, commits and usage stay unknown. Claim additional ownership rows before touching shared producers, coverage tools or instructions outside Live dashboard.",
    "done_when": "Offline fixtures and a reconciliation report account for all legacy rows and notes, duplicate names/addresses and scratch-only cases; migration/generation is deterministic and idempotent. One source and command for future updates are documented. Dashboard exposes sanitized records with provenance and explicit unknown evidence, without arbitrary file access, invented history or duplicate totals. STATUS.md stays discoverable with migration guidance. No build, model calls or installations required.",
    "note": "2026-10-28: User-requested separate ticket. Priority: R29 → R35 → R31/R32, enforced by dependencies while retaining existing IDs/order values. Independent usability, worker-view and resilience tickets remain eligible."
   }
  ],
  "completed_ids": [
   "R01",
   "R02",
   "R03",
   "R04",
   "R05",
   "R06",
   "R07",
   "R08",
   "R09",
   "R10",
   "R11",
   "R12",
   "R13",
   "R14",
   "R16",
   "R17",
   "R18",
   "R19",
   "R20",
   "R21",
   "R22",
   "R23",
   "R24",
   "R25",
   "R26"
  ]
 },
 "archive": "archive/matching-roadmap-done.js"
};
