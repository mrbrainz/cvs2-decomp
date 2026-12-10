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
    "name": "Matching targets"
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
   },
   {
    "id": "T5",
    "name": "Open-source readiness"
   }
  ],
  "activities": [
   {
    "id": "D85",
    "order": 1,
    "phase": "T3",
    "size": "M",
    "status": "In progress",
    "depends": [],
    "row": "Frame data",
    "read": [
     "tools/fd_export.py",
     "tools/fd_timing.py (frame_numbers)",
     "port/tools/fd_harness.c",
     "docs/chardata.md \"Frame data schema v1 (D51)\""
    ],
    "title": "Frame data export: projectile moves and every projectile, linked both ways",
    "description": "tools/framedata.py export --json drops any animation whose own records have no attack box (fd_timing.frame_numbers: 'if not act ... return None'; fd_export.dump then skips it). Moves whose hit comes from a projectile or an object attached to the character are missing: Ryu's Hadouken, Guile's Sonic Boom and (to confirm) Bison's Psycho Crusher; Ryu exports 41 animations, his only specials Shouryuken and Shinku Tatsumaki. Projectile animations (the 'proj' list, header u32[2], pshlNN shell_char_set) are exported only when their records have an attack box, so most are missing (Ryu has none), and the few exported (Guile proj 7-9, Bison proj 1) are not linked to the move that throws them. Wanted: (1) export those animations with records/geometry and whatever timing applies: startup runs to the frame the projectile spawns; hit and block advantage stay null unless the projectile's own numbers give them; (2) export every projectile animation with its records and attack boxes; (3) link each projectile to its spawning move in both directions (move: proj no and spawn frame; projectile: its spawning moves) so a consumer can play the two together; (4) document the new fields in docs/chardata.md and bump the schema version (minor: fields added).",
    "done_when": "The export has Ryu's Hadouken, Guile's Sonic Boom and Bison's Psycho Crusher, each with its projectile linked and that projectile's attack boxes present; tests pass; schema version bumped and the fields documented.",
    "origin": "User 2026-12-10: frame data export leaves out projectile moves and most projectiles.",
    "note": ""
   },
   {
    "id": "D53",
    "order": 6,
    "phase": "T5",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "D46"
    ],
    "row": "Matching / automatch",
    "read": [
     "docs/matching/readability.md (from D46)",
     "docs/research-backlog.js D42",
     "port/tools/wasm_fix.py"
    ],
    "title": "Selective NON_MATCHING readable variants for the hardest-to-read functions",
    "description": "Where the matching shape is unreadable (goto chains, hand-spelled compiler steps; 1,102 gotos in src/ on 2026-12-02) and D42-style respelling cannot fix it, consider an #ifdef NON_MATCHING readable version beside the matching one. Ask the user first whether the project adopts this convention, since two copies can drift. Keep it to a short list chosen from D46's findings. Port check (2026-12-02): src/ is also compiled by the native source port, whose port/tools/wasm_fix.py patches TU copies by exact text and stops with 'stale fix' when a patched string changes, and port/game/*_holes.c, frame_state.c, shims/host_motion.c, tools/title_slice.c and boot_slice.c use unk_ field names. Update those in the same commit (needs the Port / Game slice / build row as well), and run the native build, `make -C port paritytest` and port/tools/mode_sweep.sh. Start only when P177 (port backlog) is Done and the Port / Game slice / build row is free: the sweep and the in-flight port work edit the same patch tables.",
    "done_when": "The user's decision on the convention recorded; if adopted, the chosen functions have variants that compile and pass the native port's parity checks. The native build compiles, `make -C port paritytest` and port/tools/mode_sweep.sh pass, and any wasm_fix.py or holes-file updates are in the same commit.",
    "origin": "Open-source readiness, user 2026-12-02: game code is 100% matched; the work now is making the decomp readable and usable by others."
   },
   {
    "id": "D54",
    "order": 2,
    "phase": "T5",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "D49"
    ],
    "row": "Matching tools",
    "read": [
     ".github/workflows/port-ci.yml",
     "tools/check.py",
     "CONTEXT.md (Hard rules: never commit disc-derived bytes)"
    ],
    "title": "Matching gate on pull requests: byte-identical build checked for every change",
    "description": "P05 (done) runs the port tests in CI; nothing checks the matching build on a pull request, so outside readability changes rely on the contributor running ninja. Hosted CI cannot hold the disc. Put the options to the user: a self-hosted runner on the user's Mac that builds with the local disc, asm and compilers and reports only pass/fail (never uploads disc-derived files or logs that contain them), or a documented maintainer-verifies step. Implement the chosen one.",
    "done_when": "The user's choice recorded; a pull request touching src/ gets a byte-identical pass/fail result (or the documented manual step) and no disc-derived bytes leave the machine.",
    "origin": "Open-source readiness, user 2026-12-02: game code is 100% matched; the work now is making the decomp readable and usable by others."
   },
   {
    "id": "D84",
    "order": 3,
    "phase": "T5",
    "size": "M",
    "status": "Ready",
    "depends": [],
    "row": "Matching / automatch",
    "read": [
     "try/scratch/swarm_lib1/STATE.md (if still present)",
     "tools/libmatch/README.md",
     "docs/matching-swarm.md (Runs, 2026-12-09 library swarm)"
    ],
    "title": "Library code: the last compiled-C near misses after the 2026-12-09 swarm",
    "description": "The overnight library swarm (2026-12-09) left these compiled-C library functions unmatched (best TU-context diff in brackets). MWCC (src/): free_34CE70/fl_check [4: loaded value and -1 swapped v1/a0], lobby/DispTourLobbyString [4: nfDisp float-argument order, D30; rewrite the victim function, not the spliced one], apiask/trans_roman [4 with TU sub `u16 to_zenkaku(s32);=>u16 to_zenkaku(u16);`: `ori 0xFF00` + register `and`], makebuff/SdrDmaLoadReq [6], modem_19ADC0/match_IO_read_out [12], makebuff/SdrSeChg [19], flps2setmaterialdata/flPS2ConvClayData [20: 0.5f load order around u32->float], makebuff/sdr_dmaadr_set [24], flps2setmaterialdata/flPS2ClayMakeTextureList [142], makebuff/sending_req [177], fpcmp/flTransSS [374, 880 insns, spill layout]. ee-gcc (tools/libmatch/): scefs/sceFsInit [6: address formed after sceSifInitRpc whatever the source], scefs/_sceFs_Rcv_Intr [10: `long sema` copy, bne operand order], adx_2EDA88/ADX_DecodeSteFloatAsMono [18] and ADX_DecodeSteFloatAsSte [22: dly_l[0]/dly_r[0] lh/sll order]. scefs/sceIoctl [0 only with an always-true `int wait = 1; if (wait) WaitSema(sema);`; the target keeps a constant 1 in s5 from the prologue]: user 2026-12-09 rejected that flag as a fake match, so it stays a near miss until a form without it matches. Not compiled C and left as asm by the user's decision (2026-12-09): 212 hand-asm functions (syscall/mfc0/ei/sync/VU0 lqc2 macro/MMI str* code) plus flSqrt, sceVu0CopyVector/Matrix, sceVpu0Reset, sceGsSyncPath, sceGsResetPath, the nop wait loops (flPS2DmaWait, flPS2IopModuleLoad, flFlip, flInitialize, flPS2GIFSetDma, flReloadTexture, ps2McSync), the `sync; ei` endings (flps2vraminit/interrupt, flPS2DmaInterrupt, makebuff/wait_alarm), fpcmp/calc_vertex (needs VU0 apply_mat), and memcpy/memmove (compiled C, but by a compiler build we lack).",
    "done_when": "Each listed compiled-C function is matched (MWCC in src/, ee-gcc in tools/libmatch/ with gccscore byte-exact) or recorded with its cause in tools/libmatch/README.md or docs/.",
    "origin": "Overnight library swarm, user 2026-12-08: finish matching all library code not yet matched (GCC matches stay in tools/libmatch; hand asm stays asm, listed)."
   }
  ],
  "completed_ids": [
   "D01",
   "D02",
   "D03",
   "D04",
   "D05",
   "D06",
   "D07",
   "D08",
   "D09",
   "D10",
   "D11",
   "D12",
   "D13",
   "D14",
   "D15",
   "D16",
   "D17",
   "D18",
   "D19",
   "D20",
   "D21",
   "D22",
   "D23",
   "D24",
   "D25",
   "D26",
   "D27",
   "D28",
   "D29",
   "D30",
   "D31",
   "D32",
   "D33",
   "D34",
   "D35",
   "D36",
   "D37",
   "D38",
   "D39",
   "D40",
   "D41",
   "D42",
   "D43",
   "D44",
   "D45",
   "D46",
   "D47",
   "D48",
   "D49",
   "D50",
   "D51",
   "D52",
   "D55",
   "D56",
   "D57",
   "D58",
   "D59",
   "D60",
   "D61",
   "D62",
   "D63",
   "D64",
   "D65",
   "D66",
   "D67",
   "D68",
   "D69",
   "D70",
   "D71",
   "D72",
   "D73",
   "D74",
   "D75",
   "D76",
   "D77",
   "D78",
   "D79",
   "D80",
   "D81",
   "D82",
   "D83"
  ]
 },
 "archive": "archive/research-backlog-done.js"
};
