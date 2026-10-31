// Active backlog. Models: read this file; completed_ids resolves Done dependencies without archive reads.
// Complete a ticket here, then run: node tools/backlog.mjs sync
(window.BACKLOGS ||= {})["research"] = {
 "name": "RE, data + targets",
 "data": {
  "title": "RE, data and decomp targets",
  "updated": "2026-10-28",
  "baseline": "6,547 INCLUDE_ASM of 11,889; 2,804 frame-data moves",
  "sizes": {
   "XS": "under 1 hour",
   "S": "half a day",
   "M": "1-2 days",
   "L": "several days",
   "XL": "split it first"
  },
  "columns": [
   "Backlog",
   "Ready",
   "In progress",
   "Blocked",
   "Done",
   "Won't fix"
  ],
  "phases": [
   {
    "id": "T1",
    "name": "Hand-match targets"
   },
   {
    "id": "T2",
    "name": "Runtime RE (pcsx2 MCP)"
   },
   {
    "id": "T3",
    "name": "Mechanics follow-ups"
   },
   {
    "id": "T4",
    "name": "Cleanup"
   }
  ],
  "activities": [
   {
    "id": "D01",
    "order": 1,
    "phase": "T1",
    "size": "S",
    "status": "Ready",
    "depends": [],
    "row": "Match / Matching / automatch",
    "read": [
     "docs/HISTORY.md last Match entry naming USER_ID"
    ],
    "title": "Acc_UserRegistResult USER_ID conflict",
    "description": "Separate USER_ID scalar/array declaration conflict in the lobby TU blocks Acc_UserRegistResult. Classify, then fix the declaration.",
    "done_when": "Matched, or parked with the exact conflict recorded."
   },
   {
    "id": "D02",
    "order": 2,
    "phase": "T1",
    "size": "S",
    "status": "Ready",
    "depends": [],
    "row": "Match / Matching / automatch",
    "read": [
     "docs/HISTORY.md Match: R09 permuter none diagnosis"
    ],
    "title": "Which C makes MWCC emit paddub",
    "description": "Permuter returns none on if_read7-style targets; MWCC paddub probably from a 64-bit/u128 arg (UNVERIFIED).",
    "done_when": "Minimal C that emits paddub recorded in NOTES.md, or disproved."
   },
   {
    "id": "D03",
    "order": 3,
    "phase": "T1",
    "size": "S",
    "status": "Backlog",
    "depends": [],
    "row": "Match / Matching / automatch",
    "read": [
     "docs/HISTORY.md Match entries mentioning pls*_set"
    ],
    "title": "Repeated four-line pls*_set difference",
    "description": "Same four-line diff across the pls*_set family; one fix may match several.",
    "done_when": "Cause found; family matched or parked with reason."
   },
   {
    "id": "D04",
    "order": 4,
    "phase": "T1",
    "size": "M",
    "status": "Backlog",
    "depends": [],
    "row": "Match / Matching / automatch",
    "read": [
     "docs/HISTORY.md s74-s79 Match entries"
    ],
    "title": "Close calls: camera_init, set_col_00, calc_col_03",
    "description": "camera_init 28 lines (fov div register, try/s74/v1.c), set_col_00 26 (try/s78/kt_s32_u32.c), calc_col_03 4 (a0 vs a2). Unblocks port P09 via camera_move.",
    "done_when": "Each matched or parked with the remaining diff."
   },
   {
    "id": "D05",
    "order": 5,
    "phase": "T2",
    "size": "M",
    "status": "Ready",
    "depends": [],
    "row": "RE / Mechanics docs",
    "read": [
     "docs/mechanics.md top (pcsx2 MCP how-to) + latest session section"
    ],
    "title": "Natural input -> move dispatch trace",
    "description": "Use pcsx2 MCP breakpoints on pl_lever_set -> player_move -> special check to trace a real input to a move start in a live match.",
    "done_when": "Ordered call/field trace with addresses for one special and one normal."
   },
   {
    "id": "D06",
    "order": 6,
    "phase": "T2",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "D05"
    ],
    "row": "RE / Mechanics docs",
    "read": [
     "docs/mechanics.md latest session section"
    ],
    "title": "Full animation/effect lifetime",
    "description": "From move start to recovery: anim records, effect spawns, hitstop, W+0x1A4 freeze, until the neutral state.",
    "done_when": "Timeline per frame with field writes and addresses."
   },
   {
    "id": "D07",
    "order": 7,
    "phase": "T2",
    "size": "S",
    "status": "In progress",
    "depends": [],
    "row": "RE / Mechanics docs",
    "read": [
     "docs/HISTORY.md session 84d"
    ],
    "title": "What ends W+5=7 at round start",
    "description": "Natural round start: which writer clears W+5=7; replace the player_check stub with the real function.",
    "done_when": "Writer address + condition recorded.",
    "note": "2026-10-28: Runtime writer/condition verified: Ryu arcade pl00_appear2 0x1C2BCC on signed W+0xB3<0; training pl_init calls pl_to_normal 0x2726D4 when Sys+0x13D!=0. docs/mechanics.md D07 has evidence. Real-player_check harness follow-up pending: legacy session77 runpy loader fails KeyError syms after ee_interp lazy-load change; scratch log try/d07_training.log. No synthetic W5Z clear used in runtime traces."
   },
   {
    "id": "D08",
    "order": 8,
    "phase": "T3",
    "size": "S",
    "status": "Backlog",
    "depends": [],
    "row": "RE / Mechanics docs",
    "read": [
     "docs/mechanics.md sessions 49-53"
    ],
    "title": "keep_pw consumers and 0B00 emitters",
    "description": "Who reads keep_pw 0x3F24F0 after ok_catch 0x296808; which CPU scripts emit 0B00 after a lever attack word.",
    "done_when": "Consumers listed with addresses; effect of stale 0x142 stated."
   },
   {
    "id": "D09",
    "order": 9,
    "phase": "T3",
    "size": "S",
    "status": "Backlog",
    "depends": [],
    "row": "Data / Frame data",
    "read": [
     "docs/chardata.md Kyo input_paths"
    ],
    "title": "Kyo input paths in the viewer",
    "description": "Show Kyo follow-up input paths in the frame-data viewer artifact.",
    "done_when": "Viewer republished with input paths."
   },
   {
    "id": "D10",
    "order": 10,
    "phase": "T4",
    "size": "L",
    "status": "Backlog",
    "depends": [],
    "row": "Match / Shared headers (coordinator)",
    "read": [
     "CONTEXT.md Conventions (PLW.txt)"
    ],
    "title": "PLW cleanup",
    "description": "M2C_FIELD -> named PLW members, 0x3C0-0x3FF per-character scratch unions. Only when matching pauses (touches src/).",
    "done_when": "Byte-identical build, M2C_FIELD count reduced, numbers in the commit."
   },
   {
    "id": "D11",
    "order": 11,
    "phase": "T1",
    "size": "S",
    "status": "Ready",
    "depends": [],
    "row": "Match / Matching / automatch",
    "read": [
     "src/dm.c lines 79, 121, 128",
     "try/runs/20261031-102044_ladder_09q_af3b/operations/20261031-102212_model-attempts_ig3041g0/targets/dm/na_check/attempts/1/na_check.c"
    ],
    "title": "Hand-match dm/na_check: return type conflicts with caller check()",
    "description": "Ladder draft MATCHes on its own but cannot integrate. As s32 na_check(void), the body matches but check() (src/dm.c:121, na_check() == 1) loses its s8 sign-extension (build 0x10 bytes short). As s8, check() matches but the body gains dsll32/dsra32 at the return (18 bytes differ at 0x1462C4). Find a declaration/definition pair that gives both, e.g. a different prototype seen by check() or a body whose result needs no extension.",
    "done_when": "na_check integrated with ninja byte-identical and coverage --check OK, or parked with the remaining diff and the variants tried.",
    "note": "2026-10-31: diagnosed in dashboard session; outstanding-matches integration failed with Apply did not pass."
   }
  ],
  "completed_ids": []
 },
 "archive": "archive/research-backlog-done.js"
};
