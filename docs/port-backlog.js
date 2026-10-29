// Active backlog. Models: read this file; completed_ids resolves Done dependencies without archive reads.
// Complete a ticket here, then run: node tools/backlog.mjs sync
(window.BACKLOGS ||= {})["port"] = {
 "name": "Port",
 "data": {
  "title": "Port backlog",
  "updated": "2026-10-28",
  "baseline": "recomp boots to ratio select (s84r4); slice 10,312/10,312",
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
    "id": "Q1",
    "name": "Recomp: reach a fight"
   },
   {
    "id": "Q2",
    "name": "Recomp: picture on screen"
   },
   {
    "id": "Q3",
    "name": "Recomp: sound + input"
   },
   {
    "id": "Q4",
    "name": "Accuracy"
   },
   {
    "id": "Q5",
    "name": "Native slice"
   },
   {
    "id": "Q6",
    "name": "Port 3D"
   }
  ],
  "activities": [
   {
    "id": "P01",
    "order": 1,
    "phase": "Q1",
    "size": "M",
    "status": "Ready",
    "depends": [],
    "row": "Port / Static recomp",
    "read": [
     "port/READINESS.md 7.6 sessions 84r3-84r4"
    ],
    "title": "Post-wipe state after ratio select",
    "description": "Probe (300 s, CVS2_PROBE_PAD script) stays at Sys 2 1 1 1 after screen_wipe_out. Identify the next state (order select / versus screen), add its INDIRECT targets from the dispatcher tables, keep pressing.",
    "done_when": "Probe leaves Sys 2 1 1 1 into the next named state with no missing target; state named with addresses."
   },
   {
    "id": "P02",
    "order": 2,
    "phase": "Q1",
    "size": "L",
    "status": "Backlog",
    "depends": [
     "P01"
    ],
    "row": "Port / Static recomp",
    "read": [
     "port/READINESS.md 7.6 (latest session)"
    ],
    "title": "First fight loop runs headless",
    "description": "From versus screen into round start and game_move_sub frames in the recomp build. Expect new jump-table targets per step.",
    "done_when": "Probe runs N fight frames with player_move/Hitck_move executing, no missing target; Sys values logged."
   },
   {
    "id": "P03",
    "order": 3,
    "phase": "Q2",
    "size": "L",
    "status": "Backlog",
    "depends": [],
    "row": "Port / Static recomp (+ Render/draw for shim edits)",
    "read": [
     "port/READINESS.md 7.6 s79r-s79r2 (flFlip), port/FLIB.md render sections"
    ],
    "title": "Route recomp GS DMA to host render + window",
    "description": "flFlip 0x1358F0 / flPS2DmaSend output is stubbed (headless). Decide guest DMA drain vs host override (open since s79r), feed the tested host_draw/host_render shims, open a window.",
    "done_when": "Title screen frame visible in a host window and saved as a PNG for comparison with PCSX2."
   },
   {
    "id": "P04",
    "order": 4,
    "phase": "Q2",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "P03"
    ],
    "row": "Port / Render/draw",
    "read": [
     "port/FLIB.md render sections"
    ],
    "title": "Frame compare against PCSX2",
    "description": "Compare recomp frames (title, menu, char select) with PCSX2 screenshots/GS dumps at the same state.",
    "done_when": "Per-screen diff report; mismatches listed with the responsible shim."
   },
   {
    "id": "P05",
    "order": 5,
    "phase": "Q3",
    "size": "M",
    "status": "Blocked",
    "depends": [],
    "row": "Port / Static recomp + Audio",
    "read": [
     "port/READINESS.md 7.6 s79r (Tamsnd)"
    ],
    "title": "Sound in the recomp build",
    "description": "Tamsnd sid 0 unbound: TSNDDRV thmsgbx:4 import gap is in PS2Recomp (UNVERIFIED). Blocked on user decision (patch PS2Recomp vs HLE override with host_snd).",
    "done_when": "Title/menu sound plays through host_snd."
   },
   {
    "id": "P06",
    "order": 6,
    "phase": "Q3",
    "size": "S",
    "status": "Backlog",
    "depends": [
     "P03"
    ],
    "row": "Port / Static recomp",
    "read": [
     "port/READINESS.md 7.6 (CVS2_PROBE_PAD)"
    ],
    "title": "Real controller input",
    "description": "Replace the scripted CVS2_PROBE_PAD presses with host keyboard/gamepad via the existing pad shim.",
    "done_when": "Menus navigable by hand in the window."
   },
   {
    "id": "P07",
    "order": 7,
    "phase": "Q4",
    "size": "M",
    "status": "Backlog",
    "depends": [],
    "row": "Port / Static recomp",
    "read": [
     "port/READINESS.md 7.5"
    ],
    "title": "PS2 FPU rounding patch",
    "description": "PS2 FPU rounds toward zero, no denormals/inf; PS2Recomp emits IEEE. Patch or wrap float ops.",
    "done_when": "Known float cases (fog F, flTan/flPow) match PS2 bit-for-bit in a test."
   },
   {
    "id": "P08",
    "order": 8,
    "phase": "Q4",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "P02"
    ],
    "row": "Data / Asset tools (read-only for recomp)",
    "read": [
     "docs/HISTORY.md Data: PINE spike, Data: PCSX2 DebugServer"
    ],
    "title": "Recomp vs live RAM state diff",
    "description": "Dump PLW/Sys from PCSX2 (pcsx2 MCP / tools/pine.py) and from the recomp at the same frame; diff.",
    "done_when": "Diff tool + first report at a fight frame."
   },
   {
    "id": "P09",
    "order": 9,
    "phase": "Q5",
    "size": "S",
    "status": "Blocked",
    "depends": [],
    "row": "Port / Game slice / build",
    "read": [
     "port/READINESS.md section 6 s66r"
    ],
    "title": "Next real game_move_sub callee",
    "description": "player_move, camera_move, Hitck_move are still INCLUDE_ASM. Blocked on Match; make each real in the scheduler copy (66q pattern) once matched.",
    "done_when": "One more callee real in game_move_sub_serifu_real, slicetest passing."
   },
   {
    "id": "P10",
    "order": 10,
    "phase": "Q5",
    "size": "M",
    "status": "Ready",
    "depends": [],
    "row": "Port / Game slice / build",
    "read": [
     "port/READINESS.md s53c, s54p, s55p"
    ],
    "title": "ef_ikari type00/01 bodies",
    "description": "Weak host bodies for type00_move 0x2C54D0 / type01_move 0x2C56F0 so port_work_step runs spawned effects.",
    "done_when": "Bodies with addresses + slice checks; make -C port slicetest passes."
   },
   {
    "id": "P11",
    "order": 11,
    "phase": "Q6",
    "size": "M",
    "status": "Ready",
    "depends": [],
    "row": "Port / 3D",
    "read": [
     "port/FLIB.md Port 3D s81c-s83c"
    ],
    "title": "Context-2 descriptor insertion order",
    "description": "Dequeue 0x123CEC -> 0x123CF0 verified (s83c); insertion semantics UNVERIFIED. Fresh ordered trace with the pcsx2 MCP (watchpoints, no AX clicking).",
    "done_when": "Insertion slot/value -> dequeue -> VIF1 start traced with addresses."
   },
   {
    "id": "P12",
    "order": 12,
    "phase": "Q6",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "P11"
    ],
    "row": "Port / 3D",
    "read": [
     "port/FLIB.md Clay pipeline"
    ],
    "title": "Context-2 ramp + mixed-scene depth",
    "description": "Apply the traced order to host_clay; resolve mixed-scene depth truncation/ordering. Weighted ids 1/6 are unreachable from disc data (VU-reference checks only).",
    "done_when": "claytest case for a mixed scene matches a GS dump."
   }
  ],
  "completed_ids": []
 },
 "archive": "archive/port-backlog-done.js"
};
