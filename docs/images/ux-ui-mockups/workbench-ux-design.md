# PS2 Decompilation Workbench: UX Architecture & Wireframe Reference

This document records the architecture and workspace design for the unified Tauri v2 **PS2 Decompilation Workbench**, tracked under tickets **`R160`–`R166`** in `docs/matching-roadmap.js`. Interactive clickable wireframes are in `docs/workbench-wireframes.html`.

---

## 1. Core Architectural Decisions

1. **Unrestricted Code, ASM & Diff Access (`R162`):**
   - Lifts the legacy `R28`–`R33` telemetry-only restriction for the local Tauri desktop workbench so the app directly serves and edits C drafts (`try/matching/matching.db` and `src/<tu>.c`), `.s` target assembly (`asm/nonmatchings/<tu>/<fn>.s`), compiler diagnostics, and side-by-side `cmpfn.py` / `tucmp.py` instruction diffs.
2. **Zero Manual Seeding — Automatic Full Catalog Indexing (`R160`):**
   - Eliminates manual "Seed game targets" steps, UI buttons (`localseed`, `localseedcount`), and `/api/pipeline/seed` endpoints.
   - All `11,414` game functions (`13,909` total ELF functions) exist in the catalog automatically from `matching.db` initialization / status refresh; selecting or filtering any `unworked` or `needs_fix` function and running a stage operates on it directly.
3. **Integrated PCSX2 Runtime RE & MCP Studio (`R164`):**
   - Connects directly to the patched PCSX2 v2.8.2 JSON `DebugServer` (`127.0.0.1:21512`), PINE (`28011`), `tools/pcsx2dbg.py`, and the `pcsx2` MCP server.
   - Enforces the **Pause-Before-Read** safety rule (`PCSX2/pcsx2#14589`) and verifies that RAM-shifting patches (widescreen / full-frame) are disabled.
   - Allows setting entry breakpoints directly from a function in the Workbench to capture live R5900 `$a0`–`$a3` struct pointers, watching `PLW` offsets while paused, and recording `"traced (PCSX2, YYYY-MM-DD)"` citations.

---

## 2. Capability MatrixAcross the 8 Decompilation Pillars

| # | Pillar | Underlying CLI Tools & Services | Target Workspace & Ticket |
| :- | :--- | :--- | :--- |
| **1** | **Catalog & Pipeline Control** | `match_db.py`, `match_ladder.py`, `match_daemon.py`, `match_queue_integrate.py` | **View 1 & 2 (`R160`, `R163`):** Auto-indexed 11,414-function catalog, no seed step, multi-select batch runner (`t0`–`t4`) and 1-click integrate. |
| **2** | **Gate Triage & Auto-Fixers (`t_fix`)** | `rodata_split.py`, `fix_call_args.py`, `strip_c_data.py`, `promote_c_data.py`, `hand_matches.py` | **View 2 (`R161`):** 1-click and batch Gate Auto-Fixer drawer for `needs_fix` (`jtbl`, `undeclared`, `c_data`, `bad_type`). |
| **3** | **Interactive Function Workbench (`t4`/`t5`)** | `cmpfn.py`, `tucmp.py`, `permute.py`, `find_twins.py`, `hand_matches.py` | **View 3 (`R162`):** Split-pane C draft editor + live Target vs. Compiled ASM diff (`Cmd+Enter`), permuter trigger, twin reference tab, and 1-click promote to `src/`. |
| **4** | **PCSX2 Runtime & MCP Studio** | `pcsx2` MCP server, `pcsx2dbg.py` (`127.0.0.1:21512`), `pine.py` (`28011`), `ee_interp.py` | **View 3 & 5 (`R164`):** Live TCP `21512` connection pill, pause-before-read guard, entry breakpoint snapshot (`$a0`=`PLW*`), hardware watchpoints, and live `PLW` watcher. |
| **5** | **Structs, Symbols & Data Architecture** | `gen_struct.py`, `plw_fields.py`, `plw_type.py`, `symbol_addrs.py`, `rodata_split.py` | **View 4 (`R165`):** Visual `PLW.txt` offset map with ASM access-width conflict detection, `symbol_addrs.txt` renamer, and `.rodata`/`c_data.txt` manager. |
| **6** | **Multi-Game Manifest & App Shell** | `configure.py`, `elf_syms.py`, `find_files.py`, `scratch_status.py`, `backlog.mjs` | **View 1 & 6 (`R166`):** Root `decomp-project.json` manifest (removing hardcoded `SLUS_202.46` constants), 6-workspace IDE navigation rail, scratch GC, and embedded backlog view. |

---

## 3. Multi-Game Manifest Schema (`decomp-project.json` — `R166`)

```json
{
  "schema_version": 1,
  "project": {
    "name": "Capcom vs. SNK 2: Mark of the Millennium 2001",
    "short_name": "CvS2",
    "serial": "SLUS-20246",
    "elf_path": "orig/SLUS_202.46",
    "expected_sha1": "d88856d23b3b9f565ba31a5abbe8ebe9b6eb3ef1",
    "build_target": "build/SLUS_202.46"
  },
  "memory_map": {
    "text_start": "0x00100000",
    "text_end": "0x00334400",
    "game_code_start": "0x00100108",
    "sdk_start": "0x002B8480",
    "gp_value": "0x00383DF0"
  },
  "toolchain": {
    "compiler_cmd": "tools/mwcc.sh -O3,p",
    "m2c_cmd": "python3 -m m2c.main --target mipsel-ps2-mwcc"
  },
  "runtime": {
    "pcsx2_app": "~/Sites/PCSX2-MCP-macOS/pcsx2-build/src/build/pcsx2-qt/PCSX2.app",
    "debug_host": "127.0.0.1",
    "debug_port": 21512,
    "pine_slot": 28011,
    "mcp_server": "pcsx2",
    "frame_heartbeat_bp": "0x001359D4",
    "pause_before_read": true,
    "disable_game_patches": true
  },
  "domain_structs": [
    {
      "name": "PLW",
      "spec_file": "include/fields/PLW.txt",
      "header_out": "include/plw.h",
      "base_vram": "0x0045D640",
      "stride": "0x700"
    }
  ]
}
```

---

## 4. Workspace Wireframe Summary

See `docs/workbench-wireframes.html` for the interactive prototype of all 6 workspaces:
1. **Overview & Interactive ROM Map (`R166`):** 4 headline cards (Matched, Ready to Integrate, Gate Blocked, Close Diffs), interactive ELF memory strip (`0x00100000`–`0x00334400`), and clickable stage funnel.
2. **Functions & Pipeline + Gate Auto-Fixer (`R160`, `R161`, `R163`):** Full 11,414-function catalog with zero manual seeding, checkbox multi-select batch pipeline runner (`t0`–`t4`), and 1-click Gate Auto-Fixer slide-over drawer (`jtbl`, `undeclared`, `c_data`).
3. **Function Workbench IDE (`R162`):** Editable C draft pane on the left, live `cmpfn.py` / `tucmp.py` side-by-side Target vs. Compiled R5900 assembly diff on the right, `<1s` compile (`Cmd+Enter`), permuter trigger, PCSX2 entry breakpoint snapshot, and 1-click promote to `src/`.
4. **Structs, Symbols & Data (`R165`):** `PLW.txt` offset table with ASM access-width conflict detector, `symbol_addrs.txt` xref renamer, and `.rodata` jump-table / `c_data.txt` tools.
5. **PCSX2 Runtime & MCP Studio (`R164`):** Live TCP `127.0.0.1:21512` transport bar (`Pause`, `Resume`, `Step Frame @ 0x1359D4`, `Save State`), Pause-Before-Read safety banner, hardware breakpoints/watchpoints, R5900 register snapshot, and live P1 vs. P2 `PLW` struct watcher.
6. **Project, Hygiene & Backlog (`R166`):** `decomp-project.json` editor, New PS2 Game Onboarding Wizard, `matching.db` / `try/` garbage collection, and embedded roadmap backlog view.
