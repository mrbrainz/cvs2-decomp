// Active backlog. Models: read this file; completed_ids resolves Done dependencies without archive reads.
// Complete a ticket here, then run: node tools/backlog.mjs sync
(window.BACKLOGS ||= {})["port"] = {
 "name": "Port",
 "data": {
  "title": "Port backlog",
  "updated": "2026-11-02",
  "baseline": "recomp boots to versus screen demo (s84r5); slice 10,312/10,312",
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
   },
   {
    "id": "Q11",
    "name": "Native source port (target: no PS2Recomp)"
   },
   {
    "id": "Q7",
    "name": "PSP target (post-decomp)"
   },
   {
    "id": "Q8",
    "name": "Cross-platform desktop + plugins"
   },
   {
    "id": "Q9",
    "name": "Playable desktop game"
   },
   {
    "id": "Q10",
    "name": "4K presentation and HD art"
   }
  ],
  "activities": [
   {
    "id": "P108",
    "order": 11,
    "phase": "Q9",
    "size": "XS",
    "status": "Backlog",
    "depends": [
     "P93"
    ],
    "row": "Port / Static recomp",
    "read": [
     "port/recomp/README.md Idle vsync wait (P93) and no IOP modules (P109)"
    ],
    "title": "Live pad check with no IOP modules loaded",
    "description": "P109 made the default run load no pad or memory-card IRX modules (PADMAN, SIO2MAN, MCMAN, MCSERV skipped). Scripted input and the card create/load path were verified (port/recomp/README.md), but nobody has played with real controllers on this build. Run the cvs2 player with two controllers and the keyboard.",
    "done_when": "The user confirms two live controllers drive P1 and P2 in menus and a fight on the default build, or the failure is recorded with CVS2_IOP_MODULES=all as the comparison."
   },
   {
    "id": "P131",
    "order": 21,
    "phase": "Q9",
    "size": "S",
    "status": "Backlog",
    "depends": [
     "P97"
    ],
    "row": "Port / Static recomp",
    "read": [
     "port/recomp/README.md Disc image (P97)",
     "docs/cvs2-pro-survey.md"
    ],
    "title": "Recognise a CvS2 Pro patched image as a known variant",
    "description": "P97 identifies the retail Redump image by SHA-256 and refuses any other SLUS_202.46. The CvS2 Pro patch (CvS2PRO/Capcom vs SNK 2 Pro.xdelta, P28) changes both the ELF and 41 AFS02 entries, so a Pro image gets the generic 'not the retail executable' error. Apply the patch to the user's ISO in gitignored scratch (needs xdelta3: ask the user before installing), record the Pro ELF, AFS02 and image SHA-256 in port/recomp/disc_image.cpp, and give a Pro image its own message (the build runs the retail code only; behaviour of Pro data on retail code UNVERIFIED). Delete the patched image afterwards.",
    "done_when": "A Pro patched image is named as CvS2 Pro in the error dialog or log; the hashes are recorded with their source; no patched data is kept or committed.",
    "note": "2026-11-26: moved from Ready to Backlog by the user (P89 first)."
   },
   {
    "id": "P100",
    "order": 22,
    "phase": "Q9",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "P96"
    ],
    "row": "Port / Game slice / build",
    "read": [
     "port/shims/host_pad.c",
     "port/recomp/README.md Live input (P06)",
     "docs/archive/port-backlog-done.js P38 note"
    ],
    "title": "Controller and keyboard input: gamepads, six-button layout, remapping, hot-plug",
    "description": "P06/P38 verified keyboard arrows and Z and two controllers on separate ports; other keys, gamepad types and remapping are untested. Support SDL gamepads (Xbox, PlayStation, Switch Pro, arcade sticks via the SDL mapping DB) with hot-plug and port reassignment, a default six-button layout (LP/MP/HP/LK/MK/HK on face and shoulder buttons as the PS2 default does, address of the game's button config required), keyboard bindings for both players, per-player remapping stored in the settings file, and analog stick as d-pad.",
    "done_when": "Two different gamepads and a keyboard drive P1/P2 in menus and a fight with every button verified, a remap survives relaunch, unplug/replug mid-match resumes input, and scripted pad replays are unchanged.",
    "note": "2026-11-26: moved from Ready to Backlog by the user (P89 first)."
   },
   {
    "id": "P129",
    "order": 55.5,
    "phase": "Q9",
    "size": "S",
    "status": "Backlog",
    "depends": [
     "P87",
     "P89"
    ],
    "row": "Port / Static recomp",
    "read": [
     "port/recomp/README.md Stage and groove sweep (P87)",
     "tools/recomp_sweep_pads.py"
    ],
    "title": "Sweep stages 8 and 9 (locked in VS)",
    "description": "The P87 sweep covers the nine stages VS mode offers. esel_sel_stg 0x2E5970 adds stage 8 only with Sys+0x179 bit 0 and stage 9 only with bit 1 (mask at 0x2E59A8..0x2E59C0); this save has neither, so they cannot be picked. Reach them through the unlock or the arcade boss path P89 opens (find which flags set those bits, address required), then add a pad for each to the sweep.",
    "done_when": "Stages 8 and 9 each have a sweep pad that passes tools/recomp_sweep_pads.py --report (A/B hashes identical, round 1 over, super, groove markers), with the unlock route documented."
   },
   {
    "id": "P88",
    "order": 24,
    "phase": "Q9",
    "size": "L",
    "status": "Backlog",
    "depends": [
     "P86",
     "P87"
    ],
    "row": "Port / Static recomp",
    "read": [
     "docs/chardata.md",
     "tools/framedata.py export --json",
     "port/recomp/README.md First fight loop (P68)"
    ],
    "title": "Character sweep: every selectable fighter performs its specials and supers",
    "description": "Use the P87 harness and tools/framedata.py move lists to drive every selectable character (roster size from the character-select table, address required; hidden/EX characters included once unlocked by the save) through walk, jumps, normals, every special and every super level, as P1 and as P2. This catches missing projectile/effect handlers like P52 and sprite cache faults like P54 before players hit them. Split into Capcom side and SNK side tickets if it exceeds L.",
    "done_when": "Each character's script runs to completion without Unimplemented or STALL with identical hashes on two runs; any wrong sprite, effect or sound is filed as a ticket with the replay attached."
   },
   {
    "id": "P140",
    "order": 25.5,
    "phase": "Q9",
    "size": "S",
    "status": "Backlog",
    "depends": [
     "P89"
    ],
    "row": "Port / Static recomp",
    "read": [
     "port/recomp/README.md Game-mode sweep (P89, in progress)"
    ],
    "title": "Port credit as the first entry of the staff roll: Decomp & Port - Mr Brainz and LLM Vibes",
    "description": "User request 2026-11-26: the ending staff roll (reached at about flip 29000 of the P89 arcade run, try/scratch/p89/arcade_mash.pad with the one-hit test aid) should open with a heading DECOMP & PORT and the names MR BRAINZ and LLM VIBES, before the game's first entry. Find how the staff roll stores and draws its entries (table address and draw function required), then add the entry from our code at runtime (an override or a host-side insert); the disc image and its data stay untouched and nothing byte-derived from the disc is committed. The existing entries keep their order and timing after the new one; the roll grows by one entry rather than overlapping. Uses the game's own staff-roll font and colours (red heading, white names).",
    "done_when": "A PNG of the arcade staff roll in the cvs2 player shows DECOMP & PORT / MR BRAINZ / LLM VIBES as the first entry in the game's style, followed by the unchanged original roll; P68 parity unchanged; table and draw addresses recorded in port/recomp/README.md."
   },
   {
    "id": "P105",
    "order": 53.5,
    "phase": "Q9",
    "size": "S",
    "status": "Backlog",
    "depends": [
     "P96",
     "P97",
     "P99",
     "P100"
    ],
    "row": "Port / Game slice / build",
    "read": [
     "port/README.md",
     "docs/archive/port-backlog-done.js P30 note"
    ],
    "title": "macOS app bundle for the locally built game",
    "description": "Wrap the locally built game target in a .app (Info.plist, icon of our own, Game Controller usage, saves in Application Support) produced by the P98 command. The bundle contains disc-derived code, so it is for the user's own machine only and is never published or committed; the build says so.",
    "done_when": "Double-clicking the bundle starts the game from the configured ISO with controllers working, and the bundle is gitignored and outside tracked paths."
   },
   {
    "id": "P103",
    "order": 55,
    "phase": "Q9",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "P98"
    ],
    "row": "Port / Game slice / build",
    "read": [
     "port/README.md Build Systems",
     "docs/archive/port-backlog-done.js P24 note",
     "port/tests/"
    ],
    "title": "Build and run the recomp game on Windows and Linux x86-64",
    "description": "CI (P24) builds the shims and headless tests on three OSes, but the recomp game itself has only run on macOS arm64. Build PS2Recomp's runtime and the generated code with MSVC or clang-cl on Windows and GCC/Clang on Linux (sse2neon is arm64-only, P25), using the P98 command with the user's disc locally. Native x86-64 determinism is P63; this ticket is the playable build.",
    "done_when": "The game target reaches a fight with sound and pad input on Windows x86-64 and Linux x86-64, and the P68 loop's state hashes match macOS on both."
   },
   {
    "id": "P63",
    "order": 56,
    "phase": "Q8",
    "size": "M",
    "status": "Backlog",
    "depends": [],
    "row": "Port / Game slice / build",
    "read": [
     "port/recomp/README.md Determinism replay",
     "port/tools/determinism.py",
     "docs/port-backlog.js P27"
    ],
    "title": "Native x86-64 Linux and Windows determinism validation",
    "description": "Replay P27's recorded boot-to-fight input with native x86-64 probe builds on real Linux and Windows x86-64 hosts or native x86-64 CI runners with the disc data available locally. Compare per-flip Sys, PLW and reference-renderer frame hashes against the macOS arm64 baseline and the translated-VM results.",
    "done_when": "Native Linux x86-64 and Windows x86-64 replays reach the fight and match the baseline state hashes over the full scripted loop; frame differences are measured and explained; reproducible CI runs where the disc is locally available.",
    "note": "2026-11-23: dropped the P27 dependency (user): P63 needs only P27's recorded boot-to-fight pad script and comparator, which exist (P27 note); P27 stays paused for the translated-VM part."
   },
   {
    "id": "P61",
    "order": 57,
    "phase": "Q8",
    "size": "S",
    "status": "Backlog",
    "depends": [
     "P23"
    ],
    "row": "Port / Render/draw",
    "read": [
     "docs/port_hal_spike.md Reproduce"
    ],
    "title": "HAL replay of the title capture on Windows (SDL3 GPU, D3D12)",
    "description": "P23 ran SDL3 GPU on macOS Metal and Linux Vulkan only. Build port/build/hal_replay on Windows (SDL3, DXIL shaders via SDL_shadercross or SPIR-V on Vulkan) and replay the title capture.",
    "done_when": "Title capture replays on Windows with the same diff summary as macOS/Linux (25 px >8 or explained); numbers added to docs/port_hal_spike.md."
   },
   {
    "id": "P106",
    "order": 60.2,
    "phase": "Q9",
    "size": "S",
    "status": "Backlog",
    "depends": [
     "P95",
     "P96",
     "P102"
    ],
    "row": "Port / Static recomp",
    "read": [
     "docs/archive/port-backlog-done.js P54 note"
    ],
    "title": "Recorded playtest sessions and bug triage",
    "description": "Scripted sweeps miss timing-dependent bugs (P54 was found live). Hold recorded user playtests on the game target at full speed (arcade runs, versus with two pads, long sessions); every glitch becomes a ticket with its P102 report, fixes are checked by replaying the recording.",
    "done_when": "At least three hours of recorded play are triaged, every defect found has a ticket, and no open defect blocks finishing an arcade run."
   },
   {
    "id": "P107",
    "order": 60.3,
    "phase": "Q9",
    "size": "S",
    "status": "Backlog",
    "depends": [
     "P88",
     "P89",
     "P90",
     "P95",
     "P101",
     "P103",
     "P105",
     "P106"
    ],
    "row": "Port / Static recomp",
    "read": [
     "port/recomp/README.md"
    ],
    "title": "Playable desktop acceptance",
    "description": "Milestone check for 'properly ported and playable on desktop': a player builds from their own disc with one command, starts the app, plays arcade to the ending and a two-player versus with gamepads at full speed with sound, saves persist, and the same works on Windows and Linux builds.",
    "done_when": "The user signs off the checklist on macOS, and the Windows and Linux runs from P103 pass the same checklist; results recorded in port/recomp/README.md."
   },
   {
    "id": "P84",
    "order": 61.5,
    "phase": "Q5",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "P66",
     "D13"
    ],
    "row": "Port / Game slice / build",
    "read": [
     "port/tools/title_slice.c menu middleware boundaries",
     "src/cs_151DB0.c menu_model_set00/menu_model_set01",
     "src/draw_1788B0.c draw_dm23",
     "port/FLIB.md render sections"
    ],
    "title": "Native menu assets and model drawing",
    "description": "Replace P66's counted menu resource requests, Work_move passes and model draw passes with native resource loading, menu work animation and CPU/HAL model drawing. Keep the matched MainMenu input and draw callbacks.",
    "done_when": "The first menu renders its loaded 3D models and text through the native draw path after Start; Right and Cross still select item 1 on two runs with stable menu frame hashes, and no counted menu resource/model boundaries remain.",
    "note": "2026-11-23 (Codex): read-only dependency check: menu_model_set00 iterates menu_model_set00_tbl at 0x381A18; its third five-byte row is {state 7, model 14, kind 0, id 2, pos 0}. Work_move(3) therefore reaches unmatched cs_menu_007 when the real menu work chain runs. D13 must finish before P84 can remove the counted Work_move boundary.",
    "origin": "P66 closeout 2026-11-23: bounded menu middleware visual work"
   },
   {
    "id": "P04",
    "order": 63,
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
    "done_when": "Per-screen diff report; mismatches listed with the responsible shim.",
    "note": "2026-11-09 PAUSED (user), 1372d3b4: sync rule = k flips after Sys[1..3] first equals a,b,c (title 1,1,0 at recomp flip 568). Recomp side done and deterministic: CVS2_PROBE_PNG_AFTER=1,1,0:46,150,400 (two runs byte-identical). PCSX2 side: tools/pcsx2_frames.py --sys 1,1,0 --k 46 (conditional flFlip breakpoints; ~8 min to the title under the debugger), then PCSX2 F8 with ScreenshotSize = 2 (internal res, aspect uncorrected; restore to 0 after). Boot differs: the PCSX2 memory card has no CvS2 system file, so the game waits at a create-system-file prompt (answer NO with Cross = K; needs PCSX2 in front, background keys are ignored) while the recomp mc0 autoloads its file (options may differ). PCSX2 applies 1 built-in game patch (EnablePatches; widescreen/no-interlace off). No PCSX2 frame captured yet: both PCSX2 sessions shut down after 10-14 min before the screenshot. Next: capture title k=46/150/400 on PCSX2 (try k-1 too), then menu/char select with pad input on both sides, diff report."
   },
   {
    "id": "P27",
    "order": 65,
    "phase": "Q8",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "P07",
     "P24"
    ],
    "row": "Port / Game slice / build",
    "read": [
     "tools/pcsx2dbg.py",
     "port/tests"
    ],
    "title": "Cross-host determinism on translated x64 VMs",
    "description": "Replay the same recorded input on macOS arm64 and x64 user-mode probe builds in the Windows 11 ARM and Debian 13 ARM VMware Fusion guests. Use Windows built-in x64 emulation and a documented Debian x86-64 user-mode translator. Compare per-flip PLW/Sys state hashes and reference-renderer frame hashes; record executable, translator, guest OS and input identities.",
    "done_when": "The same scripted boot-to-fight loop produces identical Sys and both PLW hashes on macOS arm64, Windows 11 ARM with x64 translation, and Debian 13 ARM with x86-64 translation. Frame hashes are compared and any differences explained. Record the guest/translator versions and reproducible run commands.",
    "origin": "User 2026-11-05: cross-platform (Windows/Mac/Linux) + plugin architecture + PSP sharing",
    "note": "2026-11-20 PAUSED (user): probe records per-flip Sys, both PLW and reference frame hashes; deterministic boot-to-fight pad script and comparator added. Two macOS arm64 runs matched all 2100 flips and frame hashes; fight at flip 1773. Scope changed to the two ARM VMs with x64 user-mode translation; native x86-64 validation moved to P63. VM work stopped after guest toolchain inventory (Debian had no translator/compiler; Windows had Python and Git only)."
   },
   {
    "id": "P146",
    "order": 66.7,
    "phase": "Q10",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "P141"
    ],
    "row": "Port / Game slice / build",
    "read": [
     "docs/plugins.md",
     "port/recomp/README.md Video options (P99)",
     "docs/matching-dashboard.md (Tauri build)"
    ],
    "title": "Launcher app (Tauri, cross-platform): install, remove, enable and disable plugins, then launch",
    "description": "User 2026-11-27: plugins (4K upscale, 4K sprite and texture pack, CvS2 PRO pack) must install and remove without manual steps, from a cross-platform wrapper app; Tauri like the matching dashboard. The launcher finds or remembers the disc image, lists installed plugins from <save dir>/plugins/*/plugin.json (docs/plugins.md) with name, version, kind and the player's own refusal reasons (cvs2 --plugins list), installs a plugin from a folder or a .cvs2plugin zip (drag-drop or file picker; checks game, format, id and folder before copying), removes one, toggles it in <save dir>/plugins.json, warns on conflicts (one active render plugin; manifest conflicts list), and launches cvs2 --disc. The player stays the only reader of game.ini settings; the launcher may expose render_scale and the plugin's options later. It finds the save dir the way port_save_dir() does (SDL pref dir per OS, PORT_SAVE_DIR, portable save/).",
    "done_when": "On macOS (and a Linux or Windows CI build) the launcher installs the shipped port/plugins/cvs2-4k-upscale from a zip, enables it, launches the game at 4x, disables it (game at 1x), removes it, and refuses a wrong-game manifest with a message; nothing is edited by hand; tests cover the install/remove/toggle file operations on fixture plugins.",
    "origin": "User 2026-11-27: wrapper app for plugin install/remove/activate before launch, cross-platform, Tauri."
   },
   {
    "id": "P147",
    "order": 66.8,
    "phase": "Q10",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "P141"
    ],
    "row": "Port / Static recomp",
    "read": [
     "docs/plugins.md"
    ],
    "title": "Gameplay plugins (kind gameplay): loader for the CvS2 PRO pack",
    "description": "User 2026-11-27 named a CvS2 PRO pack as a third plugin. The loader already validates and lists kind gameplay manifests but applies nothing. Define with the user what the PRO pack changes (rules, balance, frame data, unlocks, UI), then the patch format it needs (guest data patches by address, file overlays ahead of the disc, HLE overrides of named functions) and load it in the player. Plugins need not keep P68 parity (user 2026-11-27); the vanilla port with no plugins keeps it.",
    "done_when": "The PRO pack's contents are agreed with the user and recorded; a gameplay plugin of that format loads from <save dir>/plugins and its change is visible in play; with it off the P68 hashes are unchanged.",
    "origin": "User 2026-11-27: plugins include a CvS2 PRO pack."
   },
   {
    "id": "P148",
    "order": 66.9,
    "phase": "Q10",
    "size": "S",
    "status": "Backlog",
    "depends": [
     "P144"
    ],
    "row": "Port / Static recomp",
    "read": [
     "port/recomp/README.md HD texture packs in the GS GPU backend (P114, P144)",
     "docs/plugins.md Finding pack images in GS memory (P144)"
    ],
    "title": "HD pack hitches: decode pack PNGs off the GS thread",
    "description": "P144 decodes each pack PNG on the GS worker the first time a matched tile needs it (TexturePack::image, png_read.cpp): about 12-16 ms for a 1024 x 1024 image. In the st00 4x fight that dropped some windows to 59.0-59.2 fps with ticks up to 40-88 ms late, and the user's live run decoded 112 images in 1.36 s, felt as hitches when new screens load. Decode on a background thread instead: on a miss, queue the key and draw the original (or the class filter) for that tile; when the image is ready, drop the texture cache entries that fell back for it so the next draw composes the HD tile. Keep the 768 MiB image cache cap and its LRU; consider prefetching all tiles of a texture together so a screen does not fill in piecemeal.",
    "done_when": "With the real pack at 4x the st00 fight and the P68 menus show no tick late by more than one frame period from pack decodes (paced headless runs, one probe at a time, compared with the P144 table); HD images still appear (a frame or two later at most) with palettes live; no pack, pack off and a wrong-game pack keep the P68 hashes; tests cover the pending/ready path.",
    "origin": "User 2026-11-27: create a ticket for the HD pack hitches found in P144."
   },
   {
    "id": "P133",
    "order": 67.5,
    "phase": "Q10",
    "size": "S",
    "status": "Backlog",
    "depends": [
     "P113"
    ],
    "row": "Data / Asset tools",
    "read": [
     "docs/assets.md HD art catalogue",
     "tools/hd_catalogue.py",
     "port/FLIB.md Sprite sets (flTransSS)"
    ],
    "title": "HD catalogue: separate shell/effect chars inside character sets and identify the unclassified entries",
    "description": "P113 classes every sprite char as char_sprite because shells and effects draw from their owner's set (flMeltTrans 0x1452F0 with pl_mt + slot, cptrans_sub 0x13DF90). Tag the chars that only shell/effect frames use (frame -> char references from the anim and shell tables, docs/chardata.md) as effect so recipes can treat them apart. Find the loaders of the 18 AFS02 entries left as other (0, 1, 10, 200, 203, 227, 231, 234, 237, 243, 246, 275, 292, and 494, 496, 500, 502, 506 inside the stage range but not in stg_bin_eng) with an address or capture, and record whether a texture tiles (GS CLAMP/REPEAT at its draw) for the seam checks of P132.",
    "done_when": "The catalogue has a per-char effect flag or class with evidence, every AFS02 texture entry has a class with an address or capture (or is shown unused), textures carry a wrap mode where known, tools/test_hd_catalogue.py covers the new fields, and docs/assets.md counts are updated.",
    "origin": "P113 close 2026-11-25: parts of the catalogue left UNVERIFIED."
   },
   {
    "id": "P115",
    "order": 68,
    "phase": "Q10",
    "size": "S",
    "status": "Backlog",
    "depends": [
     "P113"
    ],
    "row": "Data / HD art",
    "read": [
     "assets/hd/catalogue.json",
     "docs/assets.md Sprite sets",
     "port/FLIB.md Sprite sets (flTransSS)"
    ],
    "title": "HD art spec and pilot character (image work)",
    "description": "Agree with the user the art direction (faithful clean-up versus redraw), the scale factor (4x is the working assumption; P114 renders 4K from it), the file rules, and the distribution rule, and write them to assets/hd/SPEC.md: HD art is disc-derived or derivative of Capcom/SNK art, so it is never committed or bundled with the engine; it ships only as a separate P114 plugin pack, and the user decides whether any pack is shared. Each image records whether it is machine-generated (reproducible by a P125 recipe from the user's own disc) or hand-made (only as a separately installed art pack). Then prove it on one character: idle, walk, one special, one super and the win pose at 4x, including the effect sprites they use. Check every frame against the original composite (ss.py frames/) for part seams (frames are built from several chars with offsets and flips), silhouette and hitbox-relevant outline staying in place. Output is disc-derived: it lives only under gitignored assets/hd/ and is never committed (CONTEXT Hard rules).",
    "done_when": "SPEC.md exists and the user approved it, including the distribution rule and per-image machine/hand flag; the pilot set is a valid P114 pack (manifest + keys), passes a validator (size = N x original, indexed with original palette indices, index 0 only where the original is 0 at block level), and looks right in game in all 16 palettes once P114 is available.",
    "note": "2026-11-25 (P132 pilot): with index 0 fixed per 4x4 block, sprite silhouettes keep the original 4-pixel steps even when the interior is upscaled (SeedVR2 + reindex, set 433 frame 0); smoother sprite edges need this rule relaxed in SPEC.md, e.g. index 0 free within one source pixel of the original edge. Decide it here.",
    "origin": "User 2026-11-24: plan a 4K version; image tickets meant to be handed to an image-capable model."
   },
   {
    "id": "P116",
    "order": 69,
    "phase": "Q10",
    "size": "L",
    "status": "Backlog",
    "depends": [
     "P115"
    ],
    "row": "Data / HD art",
    "read": [
     "assets/hd/SPEC.md",
     "assets/hd/catalogue.json (character sprite class)"
    ],
    "title": "HD character sprites, batch A (image work)",
    "description": "Upscale every char of the character sprite sets in catalogue batch A (the catalogue splits the named fighters into four equal batches A-D; a large set has about 2,700 chars and 600 frames). Follow the P115 art spec (assets/hd/SPEC.md): 4bpp sprite chars stay 16-colour indexed PNGs using the original palette indices (index 0 transparent, no new indices, no anti-aliasing into index 0) so all 16 palettes, colour selects and flash effects still work; texture replacements keep their format class (indexed stays indexed, direct stays direct) at exactly N x the original size. Re-check composited frames for seams between parts and flipped parts. Output is disc-derived: it lives only under gitignored assets/hd/ and is never committed (CONTEXT Hard rules).",
    "done_when": "Every batch A char key has a pack file that passes the P115 validator; composited frame sheets for each fighter show no seams or offsets; one fighter per batch is checked in game in two palettes.",
    "origin": "User 2026-11-24: plan a 4K version; image tickets meant to be handed to an image-capable model."
   },
   {
    "id": "P117",
    "order": 70,
    "phase": "Q10",
    "size": "L",
    "status": "Backlog",
    "depends": [
     "P115"
    ],
    "row": "Data / HD art",
    "read": [
     "assets/hd/SPEC.md",
     "assets/hd/catalogue.json (character sprite class)"
    ],
    "title": "HD character sprites, batch B (image work)",
    "description": "Upscale every char of the character sprite sets in catalogue batch B (the catalogue splits the named fighters into four equal batches A-D; a large set has about 2,700 chars and 600 frames). Follow the P115 art spec (assets/hd/SPEC.md): 4bpp sprite chars stay 16-colour indexed PNGs using the original palette indices (index 0 transparent, no new indices, no anti-aliasing into index 0) so all 16 palettes, colour selects and flash effects still work; texture replacements keep their format class (indexed stays indexed, direct stays direct) at exactly N x the original size. Re-check composited frames for seams between parts and flipped parts. Output is disc-derived: it lives only under gitignored assets/hd/ and is never committed (CONTEXT Hard rules).",
    "done_when": "Every batch B char key has a pack file that passes the P115 validator; composited frame sheets for each fighter show no seams or offsets; one fighter per batch is checked in game in two palettes.",
    "origin": "User 2026-11-24: plan a 4K version; image tickets meant to be handed to an image-capable model."
   },
   {
    "id": "P118",
    "order": 71,
    "phase": "Q10",
    "size": "L",
    "status": "Backlog",
    "depends": [
     "P115"
    ],
    "row": "Data / HD art",
    "read": [
     "assets/hd/SPEC.md",
     "assets/hd/catalogue.json (character sprite class)"
    ],
    "title": "HD character sprites, batch C (image work)",
    "description": "Upscale every char of the character sprite sets in catalogue batch C (the catalogue splits the named fighters into four equal batches A-D; a large set has about 2,700 chars and 600 frames). Follow the P115 art spec (assets/hd/SPEC.md): 4bpp sprite chars stay 16-colour indexed PNGs using the original palette indices (index 0 transparent, no new indices, no anti-aliasing into index 0) so all 16 palettes, colour selects and flash effects still work; texture replacements keep their format class (indexed stays indexed, direct stays direct) at exactly N x the original size. Re-check composited frames for seams between parts and flipped parts. Output is disc-derived: it lives only under gitignored assets/hd/ and is never committed (CONTEXT Hard rules).",
    "done_when": "Every batch C char key has a pack file that passes the P115 validator; composited frame sheets for each fighter show no seams or offsets; one fighter per batch is checked in game in two palettes.",
    "origin": "User 2026-11-24: plan a 4K version; image tickets meant to be handed to an image-capable model."
   },
   {
    "id": "P119",
    "order": 72,
    "phase": "Q10",
    "size": "L",
    "status": "Backlog",
    "depends": [
     "P115"
    ],
    "row": "Data / HD art",
    "read": [
     "assets/hd/SPEC.md",
     "assets/hd/catalogue.json (character sprite class)"
    ],
    "title": "HD character sprites, batch D (image work)",
    "description": "Upscale every char of the character sprite sets in catalogue batch D (the catalogue splits the named fighters into four equal batches A-D; a large set has about 2,700 chars and 600 frames). Follow the P115 art spec (assets/hd/SPEC.md): 4bpp sprite chars stay 16-colour indexed PNGs using the original palette indices (index 0 transparent, no new indices, no anti-aliasing into index 0) so all 16 palettes, colour selects and flash effects still work; texture replacements keep their format class (indexed stays indexed, direct stays direct) at exactly N x the original size. Re-check composited frames for seams between parts and flipped parts. Output is disc-derived: it lives only under gitignored assets/hd/ and is never committed (CONTEXT Hard rules).",
    "done_when": "Every batch D char key has a pack file that passes the P115 validator; composited frame sheets for each fighter show no seams or offsets; one fighter per batch is checked in game in two palettes.",
    "origin": "User 2026-11-24: plan a 4K version; image tickets meant to be handed to an image-capable model."
   },
   {
    "id": "P120",
    "order": 73,
    "phase": "Q10",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "P115"
    ],
    "row": "Data / HD art",
    "read": [
     "assets/hd/SPEC.md",
     "assets/hd/catalogue.json (effect/shell class)"
    ],
    "title": "HD effect and shell sprites (image work)",
    "description": "Upscale the effect sprites and textures found by the P113 catalogue (not the 303..343 scan hits, which are not sprite sets): hit sparks, guard sparks, fireballs and other shells, super flashes, groove effects, dust. Many draw with additive or semi-transparent blending, so keep soft edges inside the original alpha/palette rules rather than adding hard outlines. Follow the P115 art spec (assets/hd/SPEC.md): 4bpp sprite chars stay 16-colour indexed PNGs using the original palette indices (index 0 transparent, no new indices, no anti-aliasing into index 0) so all 16 palettes, colour selects and flash effects still work; texture replacements keep their format class (indexed stays indexed, direct stays direct) at exactly N x the original size. Output is disc-derived: it lives only under gitignored assets/hd/ and is never committed (CONTEXT Hard rules).",
    "done_when": "Every effect key passes the validator; additive effects checked in game over a dark and a bright stage show no halo or box edges.",
    "origin": "User 2026-11-24: plan a 4K version; image tickets meant to be handed to an image-capable model."
   },
   {
    "id": "P121",
    "order": 74,
    "phase": "Q10",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "P115"
    ],
    "row": "Data / HD art",
    "read": [
     "assets/hd/SPEC.md",
     "assets/hd/catalogue.json (HUD/font class)"
    ],
    "title": "HD HUD, fonts and in-fight text (image work)",
    "description": "Redraw at N x: life bars, groove and super gauges, timer digits, combo and damage counters, KO/round/fight banners, menu and system fonts, button icons. Glyphs must keep their cell size and baseline times N so the game's layout code places them unchanged; clean vector-style redraws are preferred to upscaling for text. Follow the P115 art spec (assets/hd/SPEC.md): 4bpp sprite chars stay 16-colour indexed PNGs using the original palette indices (index 0 transparent, no new indices, no anti-aliasing into index 0) so all 16 palettes, colour selects and flash effects still work; texture replacements keep their format class (indexed stays indexed, direct stays direct) at exactly N x the original size. Output is disc-derived: it lives only under gitignored assets/hd/ and is never committed (CONTEXT Hard rules).",
    "done_when": "Every HUD/font key passes the validator; a 4K fight and the options menu show sharp text with no clipped glyphs or shifted gauges.",
    "origin": "User 2026-11-24: plan a 4K version; image tickets meant to be handed to an image-capable model."
   },
   {
    "id": "P122",
    "order": 75,
    "phase": "Q10",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "P115"
    ],
    "row": "Data / HD art",
    "read": [
     "assets/hd/SPEC.md",
     "assets/hd/catalogue.json (portrait/menu class)",
     "docs/assets.md (entry 17: face TIM2s)"
    ],
    "title": "HD portraits, character select and menu art (image work)",
    "description": "Upscale or redraw character select faces, versus and win portraits, title logo, menu backgrounds and mode artwork, ending and attract stills found by the catalogue. These are mostly 8-bit indexed or direct-colour TIM2s and the biggest visible win at 4K. Follow the P115 art spec (assets/hd/SPEC.md): 4bpp sprite chars stay 16-colour indexed PNGs using the original palette indices (index 0 transparent, no new indices, no anti-aliasing into index 0) so all 16 palettes, colour selects and flash effects still work; texture replacements keep their format class (indexed stays indexed, direct stays direct) at exactly N x the original size. Output is disc-derived: it lives only under gitignored assets/hd/ and is never committed (CONTEXT Hard rules).",
    "done_when": "Every portrait/menu key passes the validator; title, mode select, character select, versus and win screens checked at 4K.",
    "origin": "User 2026-11-24: plan a 4K version; image tickets meant to be handed to an image-capable model."
   },
   {
    "id": "P123",
    "order": 75.6,
    "phase": "Q10",
    "size": "L",
    "status": "Backlog",
    "depends": [
     "P115"
    ],
    "row": "Data / HD art",
    "read": [
     "assets/hd/SPEC.md",
     "assets/hd/catalogue.json (stage texture class)",
     "docs/assets.md AMO models"
    ],
    "title": "HD stage textures (image work)",
    "description": "Upscale the stage model textures and backdrops (AMO stage entries, docs/assets.md). UVs are unchanged, so each texture is exactly N x and tiling textures must stay seamless across their wrap edges; animated or palette-cycled textures keep every frame/palette. Follow the P115 art spec (assets/hd/SPEC.md): 4bpp sprite chars stay 16-colour indexed PNGs using the original palette indices (index 0 transparent, no new indices, no anti-aliasing into index 0) so all 16 palettes, colour selects and flash effects still work; texture replacements keep their format class (indexed stays indexed, direct stays direct) at exactly N x the original size. Output is disc-derived: it lives only under gitignored assets/hd/ and is never committed (CONTEXT Hard rules).",
    "done_when": "Every stage texture key passes the validator and a wrap-seam check; every stage is checked at 4K in the P87 sweep with no seams, wrong tiles or missing layers.",
    "origin": "User 2026-11-24: plan a 4K version; image tickets meant to be handed to an image-capable model."
   },
   {
    "id": "P125",
    "order": 77,
    "phase": "Q10",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "P113",
     "P114",
     "P132"
    ],
    "row": "Data / Asset tools",
    "read": [
     "assets/hd/SPEC.md (P115)",
     "pack format doc (P114)",
     "tools/tex.py",
     "tools/ss.py"
    ],
    "title": "Recipe packs: build an HD pack locally from the user's own disc",
    "description": "A recipe is a small tracked-or-shareable text file with no pixels: upscaler command and version, model name, parameters, per-class and per-key settings, and the post-processing that enforces the P115 rules (re-index to the original palette, clamp index 0, exact N x size, wrap-seam fix). A tools/ command reads the user's disc (P97/P98 style), exports the originals via the P113 catalogue, runs the recipe and writes a P114 plugin pack with kind recipe-built into the plugins directory. Hand-made art cannot be a recipe and stays a separate art pack. The upscaler itself is a user-installed dependency, not bundled.",
    "done_when": "On a clean checkout plus the disc, one command builds a pack from a sample recipe that the game loads; two builds with the same recipe and upscaler version give identical pack hashes or the differences are explained; the recipe file contains no disc-derived bytes; a tools/ test covers recipe parsing and the post-processing rules.",
    "origin": "User 2026-11-24: HD textures as a separately provided plugin; generate locally so no derived art is distributed."
   },
   {
    "id": "P124",
    "order": 78,
    "phase": "Q10",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "P144",
     "P116",
     "P117",
     "P118",
     "P119",
     "P120",
     "P121",
     "P122",
     "P123"
    ],
    "row": "Port / Render/draw",
    "read": [
     "assets/hd/catalogue.json",
     "port/recomp/README.md (P87-P89 sweeps)"
    ],
    "title": "4K acceptance: full HD pack in every mode",
    "description": "Run the stage, character and game-mode sweeps (P87, P88, P89 scripts) at 4K with the full pack, log a coverage report (catalogue keys drawn versus replaced) and every visual defect as image-work fixes against P116-P123.",
    "done_when": "Coverage report shows every drawn key replaced; no open visual defects; 4K holds full rate on the reference Mac; pack off still matches P68.",
    "origin": "User 2026-11-24: plan a 4K version; image tickets meant to be handed to an image-capable model."
   },
   {
    "id": "P13",
    "order": 79,
    "phase": "Q7",
    "size": "M",
    "status": "Backlog",
    "depends": [],
    "row": "Port / Game slice / build",
    "read": [
     "port/README.md",
     "port/READINESS.md 0-2, 6"
    ],
    "title": "PSP: PSPSDK toolchain, ILP32 TU build and EBOOT.PBP bootstrap",
    "description": "Once game decomp is complete, compile all 570 game TUs with psp-gcc (MIPS32r2 Allegrex, 32-bit ILP32 so PLW_CHECK 0x5D0 and M2C_FIELD offsets need no 64-bit shim; apply live_args.py for any remaining 0-arg $a0 calls). Add PSP module macros (PSP_MODULE_INFO, PSP_MAIN_THREAD_ATTR with THREAD_ATTR_USER|THREAD_ATTR_VFPU, PSP_LARGE_MEMORY=1), link against port/shims stubs, and pack EBOOT.PBP.",
    "done_when": "make -C port psp builds EBOOT.PBP cleanly with 0 undefined symbols and boots into main (0x1450E0) under PPSSPP headless.",
    "origin": "User 2026-11-02: plan PSP target tickets for post-decomp"
   },
   {
    "id": "P14",
    "order": 80,
    "phase": "Q7",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "P13"
    ],
    "row": "Port / Game slice / build",
    "read": [
     "port/READINESS.md 0-1",
     "port/FLIB.md Memory"
    ],
    "title": "PSP: RAM budget, flFMS frame heap sizing and dead net/lobby strip",
    "description": "Profile peak allocations across flFMS (default 23 MB on PS2), mfl*/plmem* system handles, and TmpBuff (2x 512 KB at flPs2State+0x3D4..0x3E8) from boot through a 3v3 fight. Strip dead online/modem TUs (Com*, lobby, sock/tcp/ppp/adns/dialing) and right-size flFMS + TmpBuff to fit within PSP-2000+ large memory (~52 MB user RAM) and document PSP-1000 (24 MB user RAM) asset/heap constraints.",
    "done_when": "Peak heap report recorded; EBOOT.PBP initializes flFMS, TmpBuff and system handles on PSP without OOM through a full match loop.",
    "origin": "User 2026-11-02: plan PSP target tickets for post-decomp"
   },
   {
    "id": "P15",
    "order": 81,
    "phase": "Q7",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "P13",
     "P07"
    ],
    "row": "Port / Game slice / build",
    "read": [
     "port/FLIB.md Math conventions",
     "port/READINESS.md 2, 7.5"
    ],
    "title": "PSP: Allegrex FPU rounding mode and VFPU flmat/flvec math backend",
    "description": "Configure Allegrex FCSR rounding mode to round-toward-zero (RM=1) to match PS2 R5900 COP1 behavior, and implement the ~40 flib math entry points (flmatMul, flmatMul33, flvecApplyMat[33], flvecNormalize, flvecOuterProduct, flSqrt, flvecrRotTransPers, projection/viewport builders) using PSP VFPU instructions.",
    "done_when": "test_host_math and P07 float rounding cases pass on PPSSPP matching PS2 reference outputs.",
    "origin": "User 2026-11-02: plan PSP target tickets for post-decomp"
   },
   {
    "id": "P16",
    "order": 82,
    "phase": "Q7",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "P13"
    ],
    "row": "Port / Game slice / build",
    "read": [
     "port/README.md host_file/host_mcglue",
     "port/FLIB.md File, Memcard glue"
    ],
    "title": "PSP: sceIo AFS partition reader and sceUtilitySavedata memcard backend",
    "description": "Back ADXF_Open/OpenAfs/ReadNw/Close/GetStat/GetFsizeSct/LoadPartitionNw and sceOpen/Lseek/Write/Close with PSP sceIo* over disc0:/PSP_GAME/USRDIR/ or ms0:/ AFS00..AFS03 archives (2048-byte sector reads). Map sceMc* and Ps2_card_work (ps2McInit/ps2McSync) to sceUtilitySavedata so save/load screens work natively on Memory Stick.",
    "done_when": "AFS00..AFS03 loads and save/load round-trips pass test_host_io equivalents under PPSSPP and auto_load advances past memcard checks.",
    "origin": "User 2026-11-02: plan PSP target tickets for post-decomp"
   },
   {
    "id": "P17",
    "order": 83,
    "phase": "Q7",
    "size": "S",
    "status": "Backlog",
    "depends": [
     "P13"
    ],
    "row": "Port / Game slice / build",
    "read": [
     "port/FLIB.md Pad decode",
     "port/README.md host_pad/host_time"
    ],
    "title": "PSP: sceCtrl 6-button fighting layout and 60 Hz sceDisplay VBlank timing",
    "description": "Feed tarpad_root / flpad_root from sceCtrlReadBufferPositive (D-pad, analog nub -> left stick, face buttons + L/R triggers, with configurable L/R or nub shortcuts for 6-button LP/MP/HP/LK/MK/HK since PSP lacks L2/R2). Implement sceGsSyncV, sceGsSyncVCallback (interrupt 0x1357C0), ADXM_WaitVsync and flMISCGet* using sceDisplayWaitVblankStart and sceRtc/sceKernelGetSystemTime.",
    "done_when": "test_host_pad passes on PSP pad backend, 60 Hz frame pacing holds steady, and menus/char select are navigable in PPSSPP.",
    "origin": "User 2026-11-02: plan PSP target tickets for post-decomp"
   },
   {
    "id": "P19",
    "order": 84,
    "phase": "Q7",
    "size": "L",
    "status": "Backlog",
    "depends": [
     "P14",
     "P23"
    ],
    "row": "Port / Render/draw",
    "read": [
     "port/FLIB.md Render state, Draw path",
     "port/README.md host_tex"
    ],
    "title": "PSP: Texture/CLUT handles, GE 8-bit/4-bit swizzle and 2 MB EDRAM cache",
    "description": "Implement flCreateTextureFromMemory/TIM2_2/PIC_2/BMP_2, flReloadTexture, flLock/UnlockTexture, flLock/UnlockPalette and flUpdateSSPalette for PSP GU (GU_PSM_T4, GU_PSM_T8, GU_PSM_8888, sceGuClutLoad with CSM1 unswizzle and PS2 0x80->0xFF alpha scaling). Manage the 2 MB GE EDRAM budget (frame/depth buffers + LRU texture cache in EDRAM with GE-swizzled system RAM fallback and dcache writeback).",
    "done_when": "Character sprite sheets, palette swaps (cpChangePaletteFromMemory / flUpdateSSPalette) and UI textures load and display without corruption or EDRAM thrashing.",
    "origin": "User 2026-11-02: plan PSP target tickets for post-decomp"
   },
   {
    "id": "P18",
    "order": 85,
    "phase": "Q7",
    "size": "L",
    "status": "Backlog",
    "depends": [
     "P14",
     "P15",
     "P19",
     "P23"
    ],
    "row": "Port / Render/draw",
    "read": [
     "port/FLIB.md Render state, Draw path",
     "port/READINESS.md 3"
    ],
    "title": "PSP: sceGu render state, 480x272 viewport scaling and 2D sprite/quad draw path",
    "description": "Implement flInitialize, flBegin/EndRender, flClear, flFlip, flSet/GetRenderState and the 2D primitives (flps0F00 sprites, flps0D00 flat quads, flps0600 triangles, flTransSS) on PSP sceGu. Map PS2 640x448 / 640x224 coordinates to PSP 480x272 (4:3 pillarboxed 362x272 and optional 16:9 full-screen), translate GS ALPHA blend modes (0x32 standard, 0x12 additive, GU_FIX fixed-alpha) and TEST depth/alpha functions (flPs2ZOpe 0/1/3/7).",
    "done_when": "test_host_gfx 2D cases, title screen, menus and 2D character/HUD sprites render accurately in PPSSPP.",
    "origin": "User 2026-11-02: plan PSP target tickets for post-decomp"
   },
   {
    "id": "P21",
    "order": 86,
    "phase": "Q7",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "P05",
     "P16"
    ],
    "row": "Port / Audio",
    "read": [
     "port/READINESS.md 1 (CRI ADX, sd*N)",
     "port/README.md host_snd"
    ],
    "title": "PSP: sceAudio mixer for Tamsoft sd*N voice/SE packs and ADXT BGM streams",
    "description": "Implement the 24 sd*N entry points (sdRequestN, sd*VoiceLoadN, sdStream*N, sdVolumeSet2N, sdPanSetN) and ADXT_* stream player on PSP using a dedicated audio thread feeding sceAudioOutputPannedBlocking. Decode PS2 SPU2 ADPCM (VAG) voice/SE banks and CRI ADX BGM streams from AFS archives.",
    "done_when": "sndtest and setest pass on PSP audio backend; BGM streams, announcer calls and hit/voice SE play in sync during a match.",
    "origin": "User 2026-11-02: plan PSP target tickets for post-decomp"
   },
   {
    "id": "P20",
    "order": 87,
    "phase": "Q7",
    "size": "L",
    "status": "Backlog",
    "depends": [
     "P12",
     "P15",
     "P18",
     "P19"
    ],
    "row": "Port / 3D",
    "read": [
     "port/FLIB.md Clay pipeline, Hierarchy and motion sets"
    ],
    "title": "PSP: flExecuteClay 3D stage pipeline and material shaders on sceGu/VFPU",
    "description": "Port flCreateClayHandle, flExecuteClay, flReleaseClayHandle (host_clay.c) and flGetHierarchy*/motion-set builders (host_motion.c) to PSP GU. Lower MLCLAY triangle strips, directional/ambient lighting, environment/specular UV generation and context-2 ramp passes to sceGu hardware T&L / VFPU transforms.",
    "done_when": "claytest and motiontest pass on PSP backend and 3D stage backgrounds render with correct depth ordering behind 2D fighters.",
    "origin": "User 2026-11-02: plan PSP target tickets for post-decomp"
   },
   {
    "id": "P22",
    "order": 88,
    "phase": "Q7",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "P16",
     "P17",
     "P18",
     "P20",
     "P21"
    ],
    "row": "Port / Game slice / build",
    "read": [
     "port/READINESS.md 6-7"
    ],
    "title": "PSP: Full 60 fps fight validation, slicetest parity and PPSSPP regression suite",
    "description": "Run slicetest (10,312+ checks) and a scripted boot-to-fight loop in headless PPSSPP, comparing game state (PLW/Sys) and rendered frames against PS2/host references. Profile GU display list + CPU frame times on 3D stages with 6-groove effects and optimize hot paths to sustain 60 fps at 222/333 MHz.",
    "done_when": "slicetest passes 100% on Allegrex, PPSSPP automated boot-to-fight test completes with 0 state diffs vs PS2, and fights hold 60 fps.",
    "origin": "User 2026-11-02: plan PSP target tickets for post-decomp"
   },
   {
    "id": "P138",
    "order": 76.67,
    "phase": "Q10",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "P137",
     "P133"
    ],
    "row": "Match / Live dashboard",
    "read": [
     "docs/hd-art-gallery.md",
     "docs/hd-gallery.html",
     "tools/dashboard-tauri/core/src/gallery.rs",
     "docs/assets.md Sprite sets"
    ],
    "title": "HD gallery: outlier and audit queues, and frame-level review of sprite sets",
    "description": "Review in the gallery becomes queue-driven. Add filters 'outliers' (in-review candidates ordered by how far they miss the P137 thresholds, worst first, with the failing metric shown) and 'audit sample' (P137's random auto-approvals), and keyboard approve/reject with next-card advance. Sprite chars are reviewed as composited animation frames (original frame vs the frame rebuilt from candidate chars, from the ss frames data), and a decision applies to every char of the frame, cutting the about 156,000 unique chars to frames. Rejecting a frame names the chars or the whole frame. The gallery still never writes coord.db: a coordinator route accepts frame-level decisions.",
    "done_when": "A reviewer can work through the outlier and audit queues from the keyboard, approve or reject a whole sprite frame (all its chars updated by the coordinator), and the dashboard Rust tests cover the new queues and the frame call.",
    "origin": "User 2026-11-25 after run 2: check the outliers; per-char review of sprite sets is not feasible."
   },
   {
    "id": "P135",
    "order": 76.7,
    "phase": "Q10",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "P132",
     "P115",
     "P136",
     "P137",
     "P139"
    ],
    "row": "Data / Asset tools",
    "read": [
     "docs/hd-pipeline.md",
     "assets/hd/SPEC.md (P115)",
     "tools/hd_coord.py",
     "tools/hd_worker.py"
    ],
    "title": "HD pipeline: unattended full-catalogue run on both Macs",
    "description": "Run every catalogue key through the pipeline once (enqueue --dedup: 156,278 unique sprite chars, about 1,050 unique textures). Needs: recipes and ladders per class per the approved SPEC.md; workers that run unattended as login services, with macOS Local Network permission granted to their python (a detached nohup worker gets No route to host, P132 pilot); cancelling the ComfyUI prompt of a lost lease; a retention rule for raw candidates (31 MB per 66 candidates in the pilot); batching sprite chars per set to cut per-job overhead; a progress view (hd_coord.py report / status or the P134 gallery).",
    "done_when": "Every catalogue key has a candidate or is quarantined with a reason, the run survived at least one worker and one coordinator restart without duplicate keys, throughput and failure rate per class are recorded in docs/hd-pipeline.md, and storage use is within the retention rule.",
    "origin": "P132 close 2026-11-25: pilot projection 5-8 h textures, 35-40 h SeedVR2 sprite chars on two Macs."
   },
   {
    "id": "P145",
    "order": 999,
    "phase": "Q10",
    "size": "L",
    "status": "Backlog",
    "depends": [
     "P143"
    ],
    "row": "Port / Render/draw",
    "read": [
     "port/recomp/README.md Video options (P99)",
     "port/recomp/README.md GS GPU backend at 1x (P104, P142)",
     "docs/mechanics.md (camera and stage RE)"
    ],
    "title": "16:9 widescreen mode (wider frame, not stretch)",
    "description": "The game draws a 4:3 frame; P99 offers 4:3 with pillarboxing or stretch, and stretch distorts. A true 16:9 option draws a wider frame: widen the 3D projection and scissor so more of the stage shows, keep the 2D HUD, menus and text at their aspect and anchor edge elements to the new frame edges, and check what the wider view exposes (stage edges, effects, off-screen spawns, transitions). Needs runtime RE of the camera/projection and 2D layout code, our hooks or overrides (PS2Recomp unedited), and the GS GPU backend drawing a wider target (P143). Off by default; a game.ini option next to the P99 aspect setting.",
    "done_when": "With the option on, title, menus and the fight on every P87 stage show a 16:9 frame with undistorted 3D and 2D, the HUD at the frame edges, and no missing or exposed-garbage areas on the stage set; with it off, P68 hashes are unchanged.",
    "note": "2026-11-27 filed and deprioritised by the user (order 999): do after the GS GPU render scale work, not now.",
    "origin": "User 2026-11-27: asked whether a 16:9 setting ticket existed (none did); file it, deprioritised."
   },
   {
    "id": "P150",
    "order": 78.2,
    "phase": "Q11",
    "size": "L",
    "status": "Backlog",
    "depends": [
     "P130"
    ],
    "row": "Match / Matching / automatch",
    "read": [
     "docs/native-port.md section 2"
    ],
    "title": "ILP32-clean source: every TU compiles for wasm32 with agreeing prototypes",
    "description": "Replace the spike fixups (port/tools/wasm_fix.py, wasm_link.py adapters) with source fixes that keep the build byte-identical: clashing redeclarations (check_310540, key), MWCC asm functions (cs_2DACE0 and others), functions declared as data, static functions named by asm jump tables, dispatchers calling table[i]() with no argument, wrappers matched void whose callers read the result (bup* in vms; other TUs not audited), and the call signature mismatches (about 194 in the 37 boot TUs; unmeasured over all 570). Add a host compile gate over every TU. Split before starting.",
    "done_when": "All 570 TUs compile for wasm32 without wasm_fix.py edits, the link reports no signature mismatch between game TUs, indirect calls run without EMULATE_FUNCTION_POINTER_CASTS, and ninja stays byte-identical.",
    "origin": "P130 native source port plan (2026-11-27)"
   },
   {
    "id": "P154",
    "order": 78.6,
    "phase": "Q11",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "P149",
     "P164",
     "P165",
     "P166",
     "P167"
    ],
    "row": "Port / Render/draw",
    "read": [
     "docs/native-port.md sections 4 and 5",
     "port/FLIB.md",
     "port/README.md"
    ],
    "title": "Native picture acceptance: title, menus and a fight against recomp frames",
    "description": "Compare native title, menu and fight frames with the recomp's, and close any remaining fl*/pl* stub or hole the game calls. Then rerun the P158 parity on the P68 script (docs/native-port.md Parity with the recomp): the first difference should move past character select into the fight, where fight float state (host_math.c op order against the VU0 code, unreviewed) gets compared.",
    "done_when": "Title, menus and a fight draw natively and are compared with recomp frames; no game-called fl*/pl* function is a stub or a hole.",
    "origin": "P130 native source port plan (2026-11-27)",
    "note": "2026-11-28: split into P164-P167. PORT_BOOT_SHOTS added (commit in docs/HISTORY.md); all 500 frames sampled over 1500 are black. docs/native-port.md Native picture."
   },
   {
    "id": "P166",
    "order": 78.56,
    "phase": "Q11",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "P164",
     "D38"
    ],
    "row": "Port / Game slice / build",
    "read": [
     "docs/native-port.md Native picture"
    ],
    "title": "Native 2D draws that are still asm (nfDisp_Sprite, FontPut and the rest on the menu path)",
    "description": "These game functions are INCLUDE_ASM, so the title path draws nothing through them. Needs the user's choice per function: wait for the match (research backlog) or write a host body in port/game checked against the recomp. List every asm draw function reached on title, menus and a fight first.",
    "done_when": "Every 2D draw function reached on title, menus and a fight runs from matched C or a checked host body.",
    "note": "2026-11-28 (Opus 5.5, 90d7718b): title path done. Weak host bodies in port/game/draw2d_holes.c for FontPut, nfDisp_Sprite and ExpandFont, from the queue's best drafts (diff 38, 54, 6; tucmp: register names and independent-instruction order only); wasm_fix.py gives check_19A440's nfDisp the x, y, z it leaves in $f12-$f14. Holes reached on the title path 10 -> 8, dump.txt unchanged, node = wasm2c. Frame-100 text and the title's PRESS START BUTTON draw on CPU and GPU (docs/native-port.md Native 2D text). Left: list the asm 2D draws reached on menus and a fight; the boot slice stops at the title entry and has no pad script past it. Found on the way: P170, P171. 2026-11-28 (Opus 5.5): menus and fight listed. p68_fight.pad + port/recomp cards drive the native slice through the recomp's mode changes to character select (frame 793), where it stays: the character-select code is asm (esel_init_sub, esel_work_mov0e holes; esel_ewait exit never reached). Recomp P68 coverage, flips 702-2600: 35 game asm, grouped with tucmp scores of the best drafts in docs/native-port.md Native 2D text. Only esel_work_mov13_01 is register/order-only so far; most have no near-miss draft: user decision 2026-11-28: wait for the matches, ticket D38; P166 depends on it.",
    "origin": "Split from P154 (2026-11-28)"
   },
   {
    "id": "P167",
    "order": 78.57,
    "phase": "Q11",
    "size": "L",
    "status": "Backlog",
    "depends": [
     "P164"
    ],
    "row": "Port / 3D",
    "read": [
     "docs/native-port.md Native picture",
     "port/FLIB.md Clay pipeline"
    ],
    "title": "Native models and stages: AMO parsing and flExecuteClay",
    "description": "Replace the draw_work_model_sub stand-in: host plAMO* parsing, plVertexGetSize, clay creation and flExecuteClay on stages and characters. Split before starting.",
    "done_when": "A fight draws its stage and fighters natively with no stand-in, stub or hole on the model path.",
    "origin": "Split from P154 (2026-11-28)"
   },
   {
    "id": "P169",
    "order": 78.59,
    "phase": "Q11",
    "size": "S",
    "status": "Ready",
    "depends": [],
    "row": "Port / Game slice / build",
    "read": [
     "port/Makefile titlegputest"
    ],
    "title": "titlegputest no longer builds: title_menu_matched.c member errors",
    "description": "make -C port titlegputest fails compiling build/native/title_menu_matched.c (8 errors, member reference on s8[]): the P74 title slice's extracted source no longer fits current src/. Found 2026-11-28, before and after the P165 changes.",
    "done_when": "make -C port titlegputest PORT_TITLE_ENTRY=<P70 capture> builds and passes.",
    "origin": "P165 regression check (2026-11-28)"
   },
   {
    "id": "P155",
    "order": 78.7,
    "phase": "Q11",
    "size": "L",
    "status": "Backlog",
    "depends": [
     "P149"
    ],
    "row": "Port / Game slice / build",
    "read": [
     "docs/native-port.md sections 4 and 5",
     "port/recomp/sound_hle.cpp"
    ],
    "title": "Native sound, files, pad and memory card through the existing shims",
    "description": "Bind sd*N (port sound_hle.cpp glue to C), ADXT/ADXF, sceCd and the ISO reader, scePad/flupdate glue and sceMc to host_snd, host_file/host_iso, host_pad and host_mcglue; use the host C library for the newlib group and check text and float formatting. Split before starting.",
    "done_when": "A native fight has sound from the user disc image, takes live input, and saves and loads a memory card.",
    "origin": "P130 native source port plan (2026-11-27)"
   },
   {
    "id": "P157",
    "order": 78.9,
    "phase": "Q11",
    "size": "XL",
    "status": "Blocked",
    "depends": [
     "P153",
     "P161"
    ],
    "row": "Port / Game slice / build",
    "read": [
     "docs/native-port.md section 6",
     "CONTEXT.md Status"
    ],
    "title": "Native full game: no holes once the decompilation is complete",
    "description": "Blocked on the research backlog matching targets: 190 game functions are still INCLUDE_ASM (2026-11-27; 55 of them ran in the P65/P68/P87 coverage). Any that stays unmatched needs a written host body checked against the recomp.",
    "done_when": "A strict-hole native run plays every mode with no hole reached.",
    "origin": "P130 native source port plan (2026-11-27)"
   },
   {
    "id": "P172",
    "order": 78.955,
    "phase": "Q11",
    "size": "S",
    "status": "Backlog",
    "depends": [],
    "row": "Port / Game slice / build",
    "read": [
     "docs/native-port.md Parity with the recomp (P158)",
     "src/check_310540.c nwInit_UserProfile"
    ],
    "title": "Native network-init state: CS_Network_init and nwInit_WorkReset holes leave Sys+0x54, tmp_age and CS_net_* unset",
    "description": "P158 parity: the only title-path game data the native build gets wrong apart from the camera and model holes. nwInit_WorkReset (library TU lobby, asm) is a hole, so nwInit_UserProfile (check_310540.c:813, matched) never runs: Sys+0x54 stays 0 (recomp 2, from net_rule_set) and tmp_age stays 0 (recomp \"0\"). CS_Network_init (hole) never sets the CS_net_vsconf and CS_net_rule pointers. Libraries stay asm (user decision), so this needs host bodies for the offline part of the two functions (what they set when no network is present), with P159's refusals for the rest. The P68 run re-initialises Sys by flip 790, so the effect after the title is UNVERIFIED.",
    "done_when": "make -C port paritytest shows no Sys+0x54, tmp_age, CS_net_vsconf or CS_net_rule difference at any dumped flip, and the per-flip sys_hash equals the recomp's on the title path.",
    "origin": "P158 parity harness (2026-11-28)"
   },
   {
    "id": "P173",
    "order": 78.956,
    "phase": "Q11",
    "size": "S",
    "status": "Backlog",
    "depends": [],
    "row": "Port / Game slice / build",
    "read": [
     "docs/native-port.md Parity with the recomp (P158)",
     "port/shims/host_paddec.c Set_Interface_Type"
    ],
    "title": "Pad model: host pad answers DualShock 2 pressure mode (id 0x79, kind 0x73), the recomp's pad 0x73 (kind 0x60)",
    "description": "P158 parity: flpad_root/flpad_conf kind differs on every flip (native 0x73, recomp 0x60), the only pad-state difference left. host_paddec.c reports pad id 0x79 (pressure buttons), PS2Recomp's pad id 0x73 (analog, no pressure). Which one the game sees on hardware with a DualShock 2, and whether it reads the pressure values anywhere (kind bits 0x01/0x02/0x10), is UNVERIFIED: check in PCSX2 (pcsx2 MCP: ps2slot id and flpad_root+0x01 after boot) and pick the host default from that.",
    "done_when": "The PS2 value is recorded with its address and source, the host shim answers it by default, and the title-path parity dumps show no flpad kind difference (or the reason it must differ is written down).",
    "origin": "P158 parity harness (2026-11-28)"
   },
   {
    "id": "P159",
    "order": 78.97,
    "phase": "Q11",
    "size": "S",
    "status": "Backlog",
    "depends": [
     "P153"
    ],
    "row": "Port / Game slice / build",
    "read": [
     "docs/native-port.md section 5"
    ],
    "title": "Native refusals: network, modem, lobby, USB keyboard and dictionary",
    "description": "Provide failing or empty entry points for the hidden groups and kernel/SIF calls, and confirm by a strict run that no offline path reaches the kana-kanji dictionary or sceSifCallRpc (UNVERIFIED).",
    "done_when": "The full link needs no object from the hidden groups and an offline mode sweep logs no refused call.",
    "origin": "P130 native source port plan (2026-11-27)"
   },
   {
    "id": "P160",
    "order": 78.51,
    "phase": "Q11",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "P153"
    ],
    "row": "Port / Game slice / build",
    "read": [
     "docs/native-port.md section 3",
     "port/recomp/README.md Player executable (P96)"
    ],
    "title": "Native player config and crash reports",
    "description": "Give the native host the player settings the recomp has where they apply without a picture (disc and save directories, game.ini, command line) and crash and freeze reports naming the build and frame (a wasm trap currently prints one line). Video options belong with P154, input and audio with P155.",
    "done_when": "The native executable takes disc and save directories from game.ini or the command line, and a forced trap and a forced freeze each write a report naming build and frame; both tested.",
    "origin": "Split from P153 (2026-11-27)"
   },
   {
    "id": "P162",
    "order": 78.53,
    "phase": "Q11",
    "size": "S",
    "status": "Backlog",
    "depends": [
     "P161"
    ],
    "row": "Port / Game slice / build",
    "read": [
     "docs/native-port.md section 5"
    ],
    "title": "Native build: the game code inside library-classed TUs",
    "description": "Link the matched C of the game functions in library-classed TUs (svm, here, sceusbkbsetreadmode sd*N, the ad_* demo TUs; flcreatetexturefrommemory is done in P153) beside the host shims for their library functions. List every game function still asm there against D37.",
    "done_when": "Every matched game function in those TUs runs from its C in the native build, and each one still asm is listed against D37.",
    "origin": "Split from P153 (2026-11-27)"
   },
   {
    "id": "P163",
    "order": 78.54,
    "phase": "Q11",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "P162",
     "D37"
    ],
    "row": "Port / Game slice / build",
    "read": [
     "docs/native-port.md section 5"
    ],
    "title": "Survival, here-come and attract demo paths run natively",
    "description": "Drive the native build into the survival, here-come and attract demo paths with pad scripts, once D37 has matched their game code (or noted interim host bodies against it).",
    "done_when": "Scripted runs enter and leave the survival, here-come and attract demo paths without reaching a hole in their game code.",
    "origin": "Split from P153 (2026-11-27)"
   }
  ],
  "completed_ids": [
   "P01",
   "P02",
   "P03",
   "P05",
   "P06",
   "P07",
   "P08",
   "P09",
   "P10",
   "P101",
   "P102",
   "P104",
   "P109",
   "P11",
   "P110",
   "P111",
   "P112",
   "P113",
   "P114",
   "P12",
   "P126",
   "P127",
   "P128",
   "P130",
   "P132",
   "P134",
   "P136",
   "P137",
   "P139",
   "P141",
   "P142",
   "P143",
   "P144",
   "P149",
   "P151",
   "P152",
   "P153",
   "P156",
   "P158",
   "P161",
   "P164",
   "P165",
   "P168",
   "P170",
   "P171",
   "P23",
   "P24",
   "P25",
   "P26",
   "P28",
   "P29",
   "P30",
   "P31",
   "P32",
   "P33",
   "P34",
   "P35",
   "P36",
   "P37",
   "P38",
   "P40",
   "P41",
   "P42",
   "P43",
   "P44",
   "P45",
   "P46",
   "P47",
   "P48",
   "P51",
   "P52",
   "P53",
   "P54",
   "P55",
   "P57",
   "P58",
   "P60",
   "P62",
   "P64",
   "P65",
   "P66",
   "P67",
   "P68",
   "P69",
   "P70",
   "P71",
   "P72",
   "P73",
   "P74",
   "P75",
   "P76",
   "P77",
   "P78",
   "P79",
   "P80",
   "P81",
   "P82",
   "P83",
   "P85",
   "P86",
   "P87",
   "P89",
   "P90",
   "P91",
   "P92",
   "P93",
   "P94",
   "P95",
   "P96",
   "P97",
   "P98",
   "P99"
  ]
 },
 "archive": "archive/port-backlog-done.js"
};
