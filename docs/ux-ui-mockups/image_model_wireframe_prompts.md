# Image Generation Prompts & Visual Treatments for the PS2 Decompilation Workbench

Use these prompts in **Ideogram**, **Flux.1 Pro**, **Midjourney v6.1**, **GPT-4o / Nano Banana**, or **ControlNet / img2img** (by attaching a screenshot of [docs/workbench-wireframes.html](file:///Users/mrbrainz/Sites/Capcom%20vs%20SNK%202/docs/workbench-wireframes.html) as a structure/canny reference) to generate high-resolution UI treatments.

---

## 1. Choose a Visual Treatment Prefix (Prepend to Any Screen Prompt)

### Treatment A: "Precision Reverse-Engineering IDE" (Linear / Zed / ImHex Dark — Recommended)
> **Style Prefix:**
> `High-resolution native macOS desktop IDE application UI design, Tauri v2 desktop window, ultra-crisp dark mode interface (#0B0F17 background, #111827 elevated cards, 1px #2D3748 hairline borders), inspired by Zed Editor, Linear, ImHex, and Binary Ninja. JetBrains Mono for assembly/hex registers and Inter for UI labels. Semantic syntax accents: Emerald (#10B981) for byte-identical matches, Amber (#F59E0B) for gate blockers, Sky Blue (#38BDF8) for live PCSX2 hardware debug telemetry. Flat vector UI screenshot, 16:10 aspect ratio, 4K, pixel-sharp text, no 3D perspective tilt, no laptop mockup frame.`

### Treatment B: "Sony PS2 DTL-T10000 DevKit Industrial" (Retro-Technical Hardware Aesthetic)
> **Style Prefix:**
> `High-resolution desktop engineering software UI inspired by Sony PlayStation 2 DTL-T10000 Development Tool workstation and Tektronix logic analyzers. Matte carbon-slate background (#0D0E12), anodized brushed-graphite panels (#161820), PlayStation 2 Emotion Engine Cobalt Blue (#2563EB) active highlights, phosphor-green (#22C55E) verified SHA1 indicators, and amber (#F59E0B) register diff warnings. Tabular monospace hex dumps, precision micro-borders, flat 2D UI screenshot, 16:10 aspect ratio, 4K.`

### Treatment C: "Millennium 2001 Arcade Technical" (Subtle CvS2 Gold & Carbon Nod)
> **Style Prefix:**
> `High-resolution desktop developer workbench UI with a subtle nod to 2001 Capcom vs. SNK 2 broadcast graphics: deep obsidian background (#0A0C10), crisp dark-gunmetal cards (#131722), sharp geometric header pills, Championship Gold (#EAB308) match badges, Electric Cyan (#06B6D4) PCSX2 runtime traces, and Crimson (#EF4444) instruction mismatch highlights. Clean developer typography, flat 2D screen capture, 16:10 aspect ratio, 4K.`

---

## 2. Screen-by-Screen Prompts (All 6 Workspaces)

````carousel
### Screen 1: Overview & Interactive ELF Memory Map
```text
[Insert Chosen Style Prefix]

A reverse-engineering dashboard screen titled "PS2 Decompilation Workbench — Overview & ELF Memory Map".
Top global status bar with project selector "Capcom vs. SNK 2 (SLUS-20246)", progress bar "1,923 / 11,414 Matched (16.8%)", green pill "SHA1 Verified (d88856d)", and cyan pill "PCSX2: Paused @ 0x1359D4 | MCP Ready".
Left vertical navigation rail with 6 icons and labels: "1. Overview & ROM Map" (active), "2. Functions & Pipeline", "3. Function Workbench", "4. Structs & Symbols", "5. PCSX2 & MCP Studio", "6. Project & Backlog".
Main canvas contains:
1. Top row of 4 compact KPI metric cards: "GAME FUNCTIONS MATCHED: 1,923 / 11,414", "READY TO INTEGRATE: 14 functions [Integrate Now]", "BLOCKED AT GATE (NEEDS_FIX): 1,750 functions", "CLOSE DIFFS (<=5 INSNS): 312 functions".
2. Center wide panel: "INTERACTIVE ELF MEMORY MAP (0x00100000 - 0x00334400)", showing a dense horizontal barcode/heatmap strip of memory blocks colored emerald green (matched), sky blue (in progress), amber (jump table blocked), and dark gray (unworked), with a hover callout for "game_001C18B0.c (35.6% matched)".
3. Bottom two-column split: Left card shows a 5-stage horizontal progress funnel ("Unworked t0", "Gate t_fix: Jump Table", "Gate t_fix: Undeclared", "Automated t1-t3", "Matched src/"); Right card shows a clean data table "High-Yield Translation Units".
```
<!-- slide -->
### Screen 2: Unified Function Catalog & Gate Auto-Fixer Drawer (`t_fix`)
```text
[Insert Chosen Style Prefix]

A developer data-table and batch-pipeline screen titled "Unified Function Catalog & Gate Triage (11,414 Game Functions)".
Top filter bar with search input "func_001C...", dropdown filters "State: needs_fix (1,750)", "Gate Blocker: jtbl — Jump Table (1,091)", "TU: game_001C18B0.c", and primary action buttons "Gate Auto-Fixer Drawer" and "Run Unified Pipeline".
Main center area is a high-density monospace data table with checkboxes, columns: "Function / VRAM", "Translation Unit", "Size", "Stage", "Status", "Best Diff", "Diagnostic", and "Direct Actions". Rows show MIPS functions like "func_001C3490 (0x001C3490)" with amber status badge "needs_fix (jtbl)", "func_001C3588" with blue badge "20 (2 insns)", and "func_001C35F8" with green badge "0 (Match)".
Docked on the right side is an open slide-over inspector drawer titled "GATE AUTO-FIXER (t_fix)" containing 3 action cards with amber repair buttons: "1. Jump Tables (jtbl - 1,091 fns): Extract .rodata & re-run m2c", "2. Missing Prototypes (undeclared - 468 fns): Infer $a0-$a3 args", and "3. Data Symbol Collisions (c_data - 124 fns)".
```
<!-- slide -->
### Screen 3: Interactive Function Workbench IDE (C Editor + Side-by-Side MIPS ASM Diff)
```text
[Insert Chosen Style Prefix]

A split-screen C and MIPS R5900 assembly decompilation IDE workspace for function "func_001C3588 (game_001C18B0.c | 112B | Diff Score: 20)".
Sub-header action toolbar with buttons: "Compile & Diff (Cmd+Enter)", "Run Permuter (Fix Reg Swap)", "Break on Entry in PCSX2", and green primary button "Promote Match to src/".
Center split-pane view:
- Left pane titled "C Draft Editor (Attempt #4)": syntax-highlighted C code editor showing `s32 func_001C3588(PLW *wk, s32 move_id)` accessing `wk->active_hit_flag`.
- Right pane titled "Live Instruction Diff (cmpfn.py / tucmp.py)": two-column side-by-side MIPS assembly comparison ("TARGET ASM" vs "COMPILED ASM"). Matching instructions (`addiu $sp, $sp, -0x10`, `sd $s0, 0($sp)`, `move $s0, $a0`) have green `=` markers; two mismatched lines at offset `0c:` (`lw $v1, 0x540($s0)` vs `lw $v0, 0x540($s0)`) and `10:` (`bnez $v1` vs `bnez $v0`) are highlighted in glowing amber with an `r` register-swap indicator.
Bottom docked panel titled "Live PCSX2 Entry Snapshot (Port 21512 / MCP)" displaying 3 dark telemetry cards: "$a0 (wk) = 0x0045D640 (P1 PLW: Ryu)", "wk->active_hit_flag = 0x00000001", and "Call Stack Backtrace".
```
<!-- slide -->
### Screen 4: Structs, Symbols & Data Architecture (`PLW.txt` & Width-Conflict Detector)
```text
[Insert Chosen Style Prefix]

A reverse-engineering struct layout and symbol management screen titled "Structs, Symbols & Data Architecture".
Left two-thirds panel is a detailed table titled "Struct Offset Map: PLW (Player Work — 0x700 bytes, Base 0x0045D640)" with columns: "Offset", "Type", "Field Name", "ASM Access Instructions", "Evidence / Citation".
Rows show:
- `+0x140 | u8 | hitstop_frames | lb/lbu (64) | ✓ traced (PCSX2, 2026-10-29)`
- `+0x141 | u8 | throw_invuln_timer | lbu (19) | ✓ traced (PCSX2, 2026-10-30)`
- `+0x1A4 | s16 | super_freeze_timer | lh (31) | ✓ traced (PCSX2, 2026-11-01)`
- `+0x540 | s32 | active_hit_flag | lw (45), lhu (2) | ⚠ Width conflict (+0x540)` highlighted in amber.
Right one-third panel contains a "Global Symbol Renamer (symbol_addrs.txt)" form and a diagnostic card "ASM Width Conflict Details (PLW + 0x540)" showing cross-referenced MIPS instructions (`lw $v0, 0x540($s0)` vs `lhu $v0, 0x540($a0)`).
```
<!-- slide -->
### Screen 5: PCSX2 Runtime & MCP Studio (Port `21512` Debugger + Live Struct Watch)
```text
[Insert Chosen Style Prefix]

A low-level PlayStation 2 emulator hardware debugger and AI MCP trace studio screen titled "PCSX2 Runtime & MCP Studio (127.0.0.1:21512 JSON DebugServer + PINE 28011)".
Top transport toolbar with buttons: "Resume Emulator", "Step 1 Frame (BP 0x1359D4)", "Step Insn", "Save State (Slot 1)", and a green safety banner: "PCSX2 Safety Guards Active: Pause-Before-Read Enforced (#14589) • Widescreen/RAM Patches OFF".
Middle two-column grid:
- Left card: "Active Breakpoints & Memory Watchpoints" listing `Exec BP 0x001359D4 (flFlip)`, `Exec BP 0x001C3588 ($a0 == 0x45D640)`, and `Write WP 0x0045DB80 (P1 PLW+0x540)`.
- Right card: "R5900 Emotion Engine Registers (Paused Snapshot — Frame #4,812)" showing a 3x3 grid of monospace register pills (`PC: 0x001C3588`, `RA: 0x001C2110`, `SP: 0x01FFFA90`, `$a0: 0x0045D640`, `$a1: 0x00000006`, `$gp: 0x00383DF0`).
Bottom wide card: "Live Struct Memory Inspector (P1 Ryu @ 0x0045D640 vs P2 Ken @ 0x0045DD40)" comparing live RAM values side-by-side with a sky-blue button "Run MCP Trace Agent on Selected Offset (+0x540)".
```
<!-- slide -->
### Screen 6: Multi-Game Project Config (`decomp-project.json`), Scratch Hygiene & Backlog
```text
[Insert Chosen Style Prefix]

A project configuration and workspace maintenance screen titled "Multi-Game Project Config (decomp-project.json), Scratch GC & Backlog".
Left card: "Multi-Game Project Manifest (decomp-project.json)" with clean dark form inputs for "Game Title: Capcom vs. SNK 2 (SLUS-20246)", "Original ELF Path: orig/SLUS_202.46", ".text Start/End VRAM: 0x00100000 .. 0x00334400", "SDK Boundary: 0x002B8480 / $gp=0x00383DF0", and "Patched PCSX2 Binary & DebugServer Endpoint: 127.0.0.1:21512", plus buttons "Save Manifest" and "Re-Scan ELF & Sync Catalog".
Right card: "Scratch Hygiene (try/matching/matching.db) & Active Claims" showing 3 metric boxes ("Active Claims: 2", "Stale Locks (>2h): 0", "Orphan Scratch Dirs: 3"), action buttons "Preview GC Dry-Run" and "Prune Orphans & Vacuum DB", and an embedded "Roadmap Backlog" status list showing `R160` through `R166`.
```
````

---

## 3. Wireframe-to-UI (`img2img` / ControlNet) Prompt

If you take a screenshot of any tab in [docs/workbench-wireframes.html](file:///Users/mrbrainz/Sites/Capcom%20vs%20SNK%202/docs/workbench-wireframes.html) and feed it into an image model as an **Image Reference / ControlNet Canny / Depth input** (strength `0.65`–`0.75`), use this concise prompt:

> `Transform this wireframe layout into a polished, production-grade macOS Tauri v2 desktop IDE interface for PlayStation 2 reverse engineering. Preserve the exact panel layout, table columns, and button placement. Apply a sleek obsidian dark theme (#0B0F17 canvas, #111827 cards, subtle 1px #2D3748 borders, crisp Inter and JetBrains Mono typography, subtle glassmorphic active badges in emerald #10B981, amber #F59E0B, and cyan #38BDF8). Ultra-sharp 4K UI design render.`
