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
    "id": "D13",
    "order": 13,
    "phase": "T1",
    "size": "L",
    "status": "Ready",
    "depends": [],
    "row": "Matching / automatch",
    "read": [
     "src/cs_151DB0.c",
     "docs/port-backlog.js P66",
     "docs/matching-swarm.md"
    ],
    "title": "Match the MainMenu input path so the native port can enter the menu (P66)",
    "description": "P66 reaches MainMenu (Sys mode 3, main_loop_jmp__50[3] = MainMenu, src/cs_151DB0.c) natively from a host-pad Start press, but the native slice runs only matched C and MainMenu state 03 onward is still asm in cs_151DB0. Queue status 2026-11-23 (instructions, best diff): cs_main_menu03 212/29 (menu input state, reached after matched cs_main_menu00-02), cs_menu_000 44/40, cs_menu_004 76/73, cs_menu_001 180/154, mode_enable_sub 128/199, menu_model_set01 168/200, cs_main_menu31 264/206, mode_cover_set 208/257, menu_model_set00 212/342 (menu_model_set*/mode_* called from the matched cs_main_menu01/02 setup). Match whatever the first menu and one selection reach; check reached callees outside the TU (draw_dm23, Work_move(5/3) chains, CS_SoftResetCheck) at the same time. Good swarm or closer targets (TU-grouped).",
    "done_when": "cs_main_menu00..03 and every function they reach for one menu selection are matched (byte-identical ninja), or the remaining blockers are listed with diffs; P66 can run them natively."
   }
  ],
  "completed_ids": [
   "D01",
   "D02",
   "D03",
   "D04",
   "D05",
   "D06",
   "D11",
   "D12"
  ]
 },
 "archive": "archive/research-backlog-done.js"
};
