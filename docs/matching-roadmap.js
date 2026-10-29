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
   },
   {
    "id": "P10",
    "name": "Portable decompilation dashboard"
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
    "id": "R49",
    "order": 50,
    "phase": "P10",
    "title": "Dashboard: Firefox manual compatibility pass",
    "size": "S",
    "status": "Ready",
    "depends": [
     "R48"
    ],
    "row": "Live dashboard",
    "read": [
     "docs/matching-dashboard.md"
    ],
    "description": "Run the current read-only dashboard in Firefox with the user. Check polling and disconnected/reconnect behavior, themes, keyboard tab navigation, target inspection/close focus, source-unit text alternative, and desktop/narrow layout. Obtain installation approval if Firefox is not already available.",
    "done_when": "Dated Firefox/version and tested viewport evidence in the guide; failures become specific tickets; offline dashboard tests, backlog and diff checks pass.",
    "note": "2026-10-28: Split from R48. Native app lookup org.mozilla.firefox returned Invalid app. No install performed and no Firefox compatibility claim made."
   },
   {
    "id": "R50",
    "order": 51,
    "phase": "P10",
    "title": "Dashboard: investigate VoiceOver silence and complete spoken pass",
    "size": "S",
    "status": "Ready",
    "depends": [
     "R48"
    ],
    "row": "Live dashboard",
    "read": [
     "docs/matching-dashboard.md"
    ],
    "description": "Investigate the user-assisted R48 result: VoiceOver switch was on, the user heard setup audio but no subsequent dashboard speech. Establish whether onboarding, focus, audio or dashboard behavior caused it before assigning a cause. With the user, verify spoken tab/control labels, TU selector and function name/address/state, inspection/close focus, and polling without repetitive interruptions. Restore original accessibility settings; get permission before changes.",
    "done_when": "User confirms actual spoken navigation with dated evidence, or a reproducible cause/failure is documented and separately ticketed. Do not substitute AX trees for speech verification; offline dashboard tests, backlog and diff checks pass.",
    "note": "2026-10-28: Split from R48 after actual attempt. Enabled VoiceOver, expanded TU list, used VO Right navigation, opened crt0/func_00100000 and closed to Search; AX labels/focus present. User reported setup audio only. VoiceOver restored off, appearance restored Light. Cause UNVERIFIED; no dashboard screen-reader pass claimed."
   },
   {
    "id": "R51",
    "order": 52,
    "phase": "P10",
    "title": "Dashboard: capture a sustained real active CPU worker",
    "size": "S",
    "status": "Ready",
    "depends": [
     "R48"
    ],
    "row": "Live dashboard",
    "read": [
     "docs/matching-dashboard.md"
    ],
    "description": "Observe the read-only page while a real CPU-only matching worker is running long enough to cross multiple polls: fresh heartbeat, phase/owner, source/work overlay and text alternative, then idle with final result. Choose an eligible target from existing evidence before requesting a bounded run allowance. Never add artificial sleep or fake queue events and call them a real worker. No model calls or integration without explicit approval.",
    "done_when": "Dated live active and idle browser observations linked to a bounded CPU run, with final queue/process cleanup and source unchanged; tests/backlog/diff checks pass.",
    "note": "2026-10-28: Split from R48. User authorized one CPU-only pass <=60s, now consumed: hr/hr_scr_ok_check scored diff=8 in 1.57s; similarity .667 skipped permuting, shorter than 3s polling so active UI not captured. Existing tier0/heartbeat/phase/run helpers used; integration never invoked, zero models/tokens/$0; submitted phase null, zero active claims. Local log try/r48_cpu_check.log. Further matching work needs fresh authorization."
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
   "R35",
   "R36",
   "R37",
   "R38",
   "R39",
   "R40",
   "R41",
   "R42",
   "R43",
   "R44",
   "R45",
   "R46",
   "R47",
   "R48"
  ]
 },
 "archive": "archive/matching-roadmap-done.js"
};
