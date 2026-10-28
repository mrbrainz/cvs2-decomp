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
   },
   {
    "id": "P9",
    "name": "Live dashboard: live view"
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
    "id": "R36",
    "order": 37,
    "phase": "P9",
    "title": "Daemon: record the current phase of each claimed target",
    "size": "S",
    "status": "Backlog",
    "depends": [],
    "row": "Matching / automatch",
    "read": [
     "tools/match_daemon.py",
     "tools/matching.py",
     "tools/match_runs.py",
     "docs/parallel-matching.md"
    ],
    "description": "Let the daemon record what it is doing for each claimed target alongside the heartbeat it already sends: tier 0 (automatch/permuter), model call n of m with tier and model, build gates, committing. Keep it a small whitelisted queue field, written only by the claim owner; no logs, prompts, paths or tokens. Expose it read-only through match_runs.",
    "done_when": "Offline tests show the phase changing through tier 0, each model call, gates and commit, and cleared on submit/recover/error; the dashboard can read it; absent phase (older runs, manual workers) is labelled unknown; no paid calls needed for verification.",
    "note": "2026-10-28: from a user review of the decomp.wtf dashboard (overview with function map, live \"now\" cards with falling-score sparklines, recent matches, pace, tabs). User feedback: current dashboard is dull, overloaded with low-value information and does not show clearly what is happening right now. Dashboard stays read-only: no start/stop controls or editor."
   },
   {
    "id": "R37",
    "order": 38,
    "phase": "P9",
    "title": "Dashboard: \"Now\" area at the top of the overview",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "R36"
    ],
    "row": "Live dashboard",
    "read": [
     "docs/matching-dashboard.md",
     "tools/match_dashboard.py",
     "docs/matching-dashboard.html",
     "tools/test_match_dashboard.py",
     "tools/match_runs.py"
    ],
    "description": "Put what is happening right now first. While running: one card per active target with function/TU, owner, tier/model, current phase (R36), a small sparkline of diff across its scored records, elapsed time and cost so far; stale/unknown heartbeats stay clearly labelled. When idle: one line summarising the last run (when, targets, matches, recorded spend) and the best next candidates (nearest misses, excluding skipped rules such as target-only paddub).",
    "done_when": "With a fixture run and an approved observation of a real run, the top of the page shows each active target, its phase and falling diff without scrolling; idle shows the last run summary; keyboard opens the inspector from a card; desktop and narrow layouts checked.",
    "note": "2026-10-28: from a user review of the decomp.wtf dashboard (overview with function map, live \"now\" cards with falling-score sparklines, recent matches, pace, tabs). User feedback: current dashboard is dull, overloaded with low-value information and does not show clearly what is happening right now. Dashboard stays read-only: no start/stop controls or editor."
   },
   {
    "id": "R38",
    "order": 39,
    "phase": "P9",
    "title": "Dashboard: recent matches feed and new-match notice",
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
    "description": "Show a short Recent matches list (function, tier/model, recorded cost, commit, relative time) from queue integration events and commit history, distinguishing candidate MATCH from committed. When a new committed match appears while the page is open, show a brief, accessible notice (polite live region, no sound, no repeat on reload).",
    "done_when": "Fixtures cover new match, repeated polling, reload and candidate-vs-committed; the notice appears once per new commit; list reconciles with queue history and git log.",
    "note": "2026-10-28: from a user review of the decomp.wtf dashboard (overview with function map, live \"now\" cards with falling-score sparklines, recent matches, pace, tabs). User feedback: current dashboard is dull, overloaded with low-value information and does not show clearly what is happening right now. Dashboard stays read-only: no start/stop controls or editor."
   },
   {
    "id": "R39",
    "order": 40,
    "phase": "P9",
    "title": "Dashboard: tabs and decluttered overview",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "R37",
     "R38"
    ],
    "row": "Live dashboard",
    "read": [
     "docs/matching-dashboard.md",
     "tools/match_dashboard.py",
     "docs/matching-dashboard.html",
     "tools/test_match_dashboard.py"
    ],
    "description": "Split the single long page into tabs: Overview (Now, headline numbers, recent matches, map when built), Targets (radar table + inspector drawer), Runs (workers, runs, parked, attempt stream, tier stats) and Notes (hand matches, what the numbers mean). Move caveat paragraphs into short hints/info popovers and the Notes tab without losing any disclosure. Preserve R28 persistence, keyboard navigation and deep links (tab in URL hash).",
    "done_when": "Overview fits one desktop screen with no explanatory paragraphs; every previous disclosure is reachable from a hint or Notes; tabs are keyboard and screen-reader navigable; selected tab persists; existing dashboard tests still pass.",
    "note": "2026-10-28: from a user review of the decomp.wtf dashboard (overview with function map, live \"now\" cards with falling-score sparklines, recent matches, pace, tabs). User feedback: current dashboard is dull, overloaded with low-value information and does not show clearly what is happening right now. Dashboard stays read-only: no start/stop controls or editor."
   },
   {
    "id": "R40",
    "order": 41,
    "phase": "P9",
    "title": "Dashboard: four headline numbers with pace",
    "size": "S",
    "status": "Backlog",
    "depends": [
     "R39"
    ],
    "row": "Live dashboard",
    "read": [
     "docs/matching-dashboard.md",
     "tools/match_dashboard.py",
     "docs/matching-dashboard.html",
     "tools/test_match_dashboard.py",
     "tools/match_progress.py"
    ],
    "description": "Replace the twelve project/session/queue cards on the overview with four: game code matched (% and change today), pace (committed matches in the last 24 h with hourly bars from commit history), working now (count and owners) and spend today (recorded, with unknown-cost count). Keep the detailed figures on the Runs tab. No time-to-finish estimate until a steady logged pace exists.",
    "done_when": "Numbers reconcile with match_progress/telemetry fixtures; hourly bars match commit-series fixtures; unknown spend stays unknown; detailed figures remain available on Runs.",
    "note": "2026-10-28: from a user review of the decomp.wtf dashboard (overview with function map, live \"now\" cards with falling-score sparklines, recent matches, pace, tabs). User feedback: current dashboard is dull, overloaded with low-value information and does not show clearly what is happening right now. Dashboard stays read-only: no start/stop controls or editor."
   },
   {
    "id": "R41",
    "order": 42,
    "phase": "P9",
    "title": "Dashboard: function map",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "R39"
    ],
    "row": "Live dashboard",
    "read": [
     "docs/matching-dashboard.md",
     "tools/match_dashboard.py",
     "docs/matching-dashboard.html",
     "tools/test_match_dashboard.py",
     "tools/match_progress.py",
     "config/cvs2.yaml"
    ],
    "description": "Draw every game-code function in ROM order as a small square coloured by state: matched, still INCLUDE_ASM, in the queue, being worked on (pulsing), matched today (highlighted), with library TUs dimmed. Build per-function state from the build ELF symbols / splat TU ranges and src INCLUDE_ASM lines, cached by mtime. Hover/focus shows name and state; click or Enter opens the inspector. Canvas drawn incrementally so polling stays cheap.",
    "done_when": "Map counts reconcile with the R31 game/library inventory; per-function states verified on fixtures and spot-checked against src; keyboard and screen-reader alternative (TU list) provided; redraw cost bounded for ~14k cells.",
    "note": "2026-10-28: from a user review of the decomp.wtf dashboard (overview with function map, live \"now\" cards with falling-score sparklines, recent matches, pace, tabs). User feedback: current dashboard is dull, overloaded with low-value information and does not show clearly what is happening right now. Dashboard stays read-only: no start/stop controls or editor."
   },
   {
    "id": "R42",
    "order": 43,
    "phase": "P9",
    "title": "Dashboard: visual refresh",
    "size": "S",
    "status": "Backlog",
    "depends": [
     "R39"
    ],
    "row": "Live dashboard",
    "read": [
     "docs/matching-dashboard.md",
     "tools/match_dashboard.py",
     "docs/matching-dashboard.html",
     "tools/test_match_dashboard.py"
    ],
    "description": "Consistent status colours everywhere (matched green, working blue, near miss amber, asm grey), larger headline type, relative times (\"3 min ago\") with exact time on hover, less monospace in prose, and a light theme following the system setting with a manual toggle. Keep contrast accessible.",
    "done_when": "Desktop, narrow, light and dark checked in the browser; text and status colours meet WCAG AA contrast; no information conveyed by colour alone.",
    "note": "2026-10-28: from a user review of the decomp.wtf dashboard (overview with function map, live \"now\" cards with falling-score sparklines, recent matches, pace, tabs). User feedback: current dashboard is dull, overloaded with low-value information and does not show clearly what is happening right now. Dashboard stays read-only: no start/stop controls or editor."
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
   "R26",
   "R27",
   "R28",
   "R29",
   "R30",
   "R31",
   "R32",
   "R33",
   "R34",
   "R35"
  ]
 },
 "archive": "archive/matching-roadmap-done.js"
};
