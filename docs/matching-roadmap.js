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
    "id": "R43",
    "order": 44,
    "phase": "P10",
    "title": "Dashboard portability: versioned data contract",
    "size": "S",
    "status": "Ready",
    "depends": [
     "R42"
    ],
    "row": "Live dashboard",
    "read": [
     "docs/matching-dashboard.md",
     "tools/match_dashboard.py",
     "tools/match_progress.py",
     "tools/match_runs.py",
     "tools/test_match_dashboard.py"
    ],
    "description": "Specify a project-neutral dashboard snapshot and target-detail contract before extraction. Include project identity/platform/revision/timezone/links, named progress scopes and metrics with units/denominators, stable function IDs and source units, optional address/size, attempts, workers/runs/events, and capability availability. Separate source matching state from workflow activity and verification evidence: assembly can be working, candidate MATCH can await integration, and source implementation is not object/full-build verification. Preserve raw scores with kind/unit/direction and tool meaning rather than equating line diffs with similarity percentages. Measurements carry source, measured-at/freshness, verification level and limitations; unknown/missing differs from zero, empty and unsupported. Define version validation, safe public fields and compatibility policy for current HTTP consumers.",
    "done_when": "Documented schema and small hand-authored valid/invalid fixtures cover function/byte metrics, arbitrary scopes, separate match/work states, optional addresses/costs, unknown totals, freshness and evidence. Validation rejects unsupported versions and invalid metric/score combinations without discarding other valid panels. Identify every CVS2-specific assumption in the current snapshot/detail/UI and map it to an adapter or presentation configuration; no implementation migration required in this ticket.",
    "note": "2026-10-28: user requested dashboard reuse across decompilations. Scope is read-only local tooling; no game source changes, model calls, matching runs, installs or disc-derived fixtures. Work incrementally in this repository; defer a plugin framework or separate distribution until the second-project acceptance gate passes."
   },
   {
    "id": "R44",
    "order": 45,
    "phase": "P10",
    "title": "Dashboard portability: extract the CVS2 adapter",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "R43"
    ],
    "row": "Live dashboard",
    "read": [
     "docs/matching-dashboard.md",
     "tools/match_dashboard.py",
     "tools/match_progress.py",
     "tools/match_runs.py",
     "tools/test_match_dashboard.py"
    ],
    "description": "Move CVS2-specific INCLUDE_ASM scanning, ELF/splat mapping, library scope classification, queue/attempt/hand-match interpretation and committed-source pace into a CVS2 adapter implementing R43. Keep generic serving, validation and presentation independent of src layout, PS2 addresses, game/library naming and this queue format. Establish explicit read-only adapter entry points for snapshot and bounded target detail, using per-project caches and safe target IDs. Preserve existing launcher defaults, endpoints/compatibility policy, accounting semantics, bounded payloads, sanitization and loopback/Origin protections; no telemetry-producer rewrite.",
    "done_when": "CVS2 parity fixtures compare current project/scope totals, map reconciliation, queue/attempt deduplication, cost unknowns, London-day pace, evidence and detail across the extraction. Existing HTTP/launcher/resilience tests and relevant offline matching suite pass; missing ELF or telemetry degrades explicitly. No source/assembly/paths/tokens leak, no queue writes/compiler/model dispatch, and current dashboard remains usable. Document adapter API and which modules remain CVS2-owned.",
    "note": "2026-10-28: user requested dashboard reuse across decompilations. Scope is read-only local tooling; no game source changes, model calls, matching runs, installs or disc-derived fixtures. Work incrementally in this repository; defer a plugin framework or separate distribution until the second-project acceptance gate passes."
   },
   {
    "id": "R45",
    "order": 46,
    "phase": "P10",
    "title": "Dashboard portability: second-project JSON adapter and fixtures",
    "size": "S",
    "status": "Backlog",
    "depends": [
     "R44"
    ],
    "row": "Live dashboard",
    "read": [
     "docs/matching-dashboard.md",
     "tools/match_dashboard.py",
     "tools/match_progress.py",
     "tools/match_runs.py",
     "tools/test_match_dashboard.py"
    ],
    "description": "Prove the adapter boundary with a minimal read-only normalized-JSON adapter and an invented second decompilation fixture, without importing another repository or supporting a particular external tool by assertion. The fixture must differ meaningfully from CVS2: byte progress, differently named scopes/source units, no ROM addresses, no workers or model costs, unknown measurements, and a score kind other than differing lines. Document how a project-side exporter can translate objdiff/decomp-toolkit or its own reports into the contract; actual integrations require separate evidence/tickets. Keep project selection/configuration local and explicit rather than accepting arbitrary filesystem paths over HTTP.",
    "done_when": "Both adapters produce validated R43 snapshot/detail records through the same interface. Hand-authored fixtures exercise missing capabilities, zero versus unknown, stable IDs, non-line scores, missing addresses and arbitrary scopes; conflicting/malformed data yields useful bounded errors. Generic modules do not import CVS2 parsers to load the second fixture; cross-project cache/ID isolation is tested. Fixture data is wholly synthetic, documented and reproducible.",
    "note": "2026-10-28: user requested dashboard reuse across decompilations. Scope is read-only local tooling; no game source changes, model calls, matching runs, installs or disc-derived fixtures. Work incrementally in this repository; defer a plugin framework or separate distribution until the second-project acceptance gate passes."
   },
   {
    "id": "R46",
    "order": 47,
    "phase": "P10",
    "title": "Dashboard portability: render metrics and capabilities generically",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "R44",
     "R45"
    ],
    "row": "Live dashboard",
    "read": [
     "docs/matching-dashboard.md",
     "tools/match_dashboard.py",
     "tools/match_progress.py",
     "tools/match_runs.py",
     "tools/test_match_dashboard.py",
     "docs/matching-dashboard.html"
    ],
    "description": "Render the common contract through the existing dashboard: project branding and scope labels come from data/configuration; progress and pace state their units and matching evidence; scores use supplied kind/direction/format. Hide unsupported panels with concise explanations where useful, distinguish unavailable from supported-but-empty, and retain unknowns. Use address ordering only where supported; provide source-unit grouping/list inspection when addresses are absent. Separate match colour/state from work overlays, retaining candidate/integrated distinctions. Preserve R39-R42 themes, AA contrast, non-colour alternatives, keyboard/TU inspection, stable polling/focus, bounded redraw, read-only behavior and CVS2 default launcher usability. Follow R43 endpoint compatibility policy.",
    "done_when": "Browser acceptance on both CVS2 and the R45 fixture at desktop/narrow widths in light/dark covers project/scopes, function versus byte units, unknown values, distinct score meanings, hidden/empty capabilities, address-free navigation, target inspection, focus persistence and theme persistence. No CVS2 title/count/queue terminology leaks into the second project. Offline fixtures guard capability combinations and existing map/network/payload bounds; no information relies only on colour.",
    "note": "2026-10-28: user requested dashboard reuse across decompilations. Scope is read-only local tooling; no game source changes, model calls, matching runs, installs or disc-derived fixtures. Work incrementally in this repository; defer a plugin framework or separate distribution until the second-project acceptance gate passes."
   },
   {
    "id": "R47",
    "order": 48,
    "phase": "P10",
    "title": "Dashboard portability: acceptance and project onboarding guide",
    "size": "S",
    "status": "Backlog",
    "depends": [
     "R46"
    ],
    "row": "Live dashboard",
    "read": [
     "docs/matching-dashboard.md",
     "tools/match_dashboard.py",
     "tools/match_progress.py",
     "tools/match_runs.py",
     "tools/test_match_dashboard.py"
    ],
    "description": "Complete an end-to-end portability gate and document adding a project: adapter/exporter interface, normalized JSON example, project identity/root/config selection, metric/scoping conventions, evidence/freshness, capabilities, score semantics and troubleshooting. Explain how existing project tools generate input; the dashboard itself remains a consumer. Keep setup dependency-light and local. Record parity evidence and limitations before considering packaging, remote hosting, adapter discovery or a plugin framework; those are outside this milestone.",
    "done_when": "A fresh local scratch project using only synthetic R45 data launches by documented steps without CVS2 game/build inputs, compiler, model account or new installs; snapshot and target inspection work through the same frontend. CVS2 launcher/reopen/stop remains compatible and live dashboard usable. Relevant/full offline matching suite, coverage --check, backlog check and diff check pass; desktop/narrow light/dark, keyboard, capability fallback, read-only boundaries and redraw bounds have dated evidence. Guide names what was actually tested and avoids claiming support for unimplemented external tools.",
    "note": "2026-10-28: user requested dashboard reuse across decompilations. Scope is read-only local tooling; no game source changes, model calls, matching runs, installs or disc-derived fixtures. Work incrementally in this repository; defer a plugin framework or separate distribution until the second-project acceptance gate passes."
   },
   {
    "id": "R48",
    "order": 49,
    "phase": "P10",
    "title": "Dashboard: outstanding manual checks, and remove them from the guide",
    "size": "S",
    "status": "Ready",
    "depends": [],
    "row": "Live dashboard",
    "read": [
     "docs/matching-dashboard.md"
    ],
    "description": "Open checks currently recorded as prose in docs/matching-dashboard.md (Validation, Function map and Visual refresh sections): screen-reader (VoiceOver) pass incl. the map's TU text alternative; Safari and Firefox; Ctrl-C stop typed in the launcher Terminal; a live OS light/dark change; the page with a live matching worker running. First remove these not-done/not-checked statements from the guide (it should describe what exists and what was tested, not open work), then run the checks with the user where GUI access is needed.",
    "done_when": "Guide contains no open to-dos or not-yet-checked lists. Each check above has dated evidence in the guide or is split into its own ticket; failures become tickets. Offline dashboard tests, backlog check and diff check pass.",
    "note": "2026-10-28: user asked that all to-dos live in backlogs. Guide edit deferred because Live dashboard row was claimed for R43."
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
   "R42"
  ]
 },
 "archive": "archive/matching-roadmap-done.js"
};
