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
    "id": "D05",
    "order": 11,
    "phase": "T2",
    "size": "S",
    "status": "In progress",
    "depends": [],
    "row": "RE / Mechanics docs",
    "read": [
     "docs/mechanics.md top (pcsx2 MCP how-to)",
     "docs/mechanics.md Session 60 (pl_lever_set input path), line ~659 (+0x4F0 writer not found), Session 83 s83c/s83d (charge special traced)"
    ],
    "title": "Live pad -> PLW+0x4F0 source, plus one normal and one 236P to move start",
    "description": "Rescoped 2026-11-23: harness traces (s60, s83c/s83d) already cover pl_lever_set and a charge special end to end; do not repeat them. In live PCSX2: (1) find what fills the pad word that PLW+0x4F0 points at (Csw 0x49D580 in the harness) from the real controller, and the chain from the pad library to it; (2) trace one normal and one motion special (Ryu 236P, cmd_236p_tbl 0x3F10E0) from pad word to move start, confirming the harness path holds without stubs.",
    "done_when": "Writer address(es) of the +0x4F0 pad word with the call chain from the pad read; ordered call/field trace with addresses for one normal and Ryu 236P in a live match; recorded in docs/mechanics.md."
   }
  ],
  "completed_ids": [
   "D01",
   "D02",
   "D03",
   "D04",
   "D11"
  ]
 },
 "archive": "archive/research-backlog-done.js"
};
