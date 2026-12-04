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
     "docs/native-port.md section 2",
     "docs/research-backlog.js D46"
    ],
    "title": "ILP32-clean source: every TU compiles for wasm32 with agreeing prototypes",
    "description": "Replace the spike fixups (port/tools/wasm_fix.py, wasm_link.py adapters) with source fixes that keep the build byte-identical: clashing redeclarations (check_310540, key), MWCC asm functions (cs_2DACE0 and others), functions declared as data, static functions named by asm jump tables, dispatchers calling table[i]() with no argument, wrappers matched void whose callers read the result (bup* in vms; other TUs not audited), and the call signature mismatches (about 194 in the 37 boot TUs; unmeasured over all 570). Add a host compile gate over every TU. Split before starting. 2026-12-02: research T5 (D10, D46-D48, D53) also edits src/ for readability under the same byte-identical rule; D46's pilot findings on pointer retyping apply here. Every wasm_fix.py edit this ticket replaces with a source fix also removes a 'stale fix' clash for those sweeps.",
    "done_when": "All 570 TUs compile for wasm32 without wasm_fix.py edits, the link reports no signature mismatch between game TUs, indirect calls run without EMULATE_FUNCTION_POINTER_CASTS, and ninja stays byte-identical.",
    "origin": "P130 native source port plan (2026-11-27)",
    "note": "2026-12-02 (D46 pilot on efct_286EF0.c): void* -> PLW*, pls24_set s32 -> PLW* return, full ANSI prototypes, and passing explicit wk to Push_work(wk)/ef_char_move(wk) where $a0 already holds wk are all 0-diff byte-identical in MWCC and directly eliminate live_args.py/wasm_fix.py workarounds. Keep s8/u8 signedness unchanged (s8->u8 changed lb to lbu, 20 diff lines) and keep V3f/V4f struct copies intact (field-by-field broke 221 diff lines). See docs/matching/readability.md."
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
    "id": "P183",
    "order": 78.96,
    "phase": "Q11",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "P177"
    ],
    "row": "Port / Game slice / build",
    "read": [
     "docs/native-port.md Every mode (P157), After loads (P177)",
     "port/tools/mode_sweep.sh"
    ],
    "title": "Parity aid: native load and card latency follow the recomp so mode traces stay aligned past loads",
    "description": "After P177 the native run differs from the recomp only by I/O latency: host reads and card writes finish at once, the recomp's CRI ADXF/sceCd HLE takes frames (arcade/groove_edit from 17134, survival every fight from 1103, vs_replay_save 5639-5646). The frame-timed pad scripts then play different fights, so parity checks nothing after the first load. Add an off-by-default test aid (like PORT_BOOT_ONE_HP) that keeps the native load queue (load_w busy, 0x470450+5) and card save busy for the recomp's frame count, e.g. from a per-flip busy column the probe writes to its trace. It must not change the default native timing.",
    "done_when": "With the aid, mode_sweep.sh reports arcade, groove_edit, survival and vs_replay_save equal on every flip, or each new difference is a game difference filed as its own ticket.",
    "origin": "P177 (2026-12-02, user: close and file)"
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
    "id": "P13",
    "order": 79,
    "phase": "Q7",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "P161"
    ],
    "row": "Port / Game slice / build",
    "read": [
     "docs/native-port.md sections 1-2",
     "port/README.md",
     "port/tools/guest_image.py"
    ],
    "title": "PSP: clang o32 + PSPSDK PRX toolchain, o32/EABI32 bridge and headless boot",
    "description": "Compile the native game TUs (tools/game_tus.py, plus P162 mixed-TU game functions) and port/shims/ with LLVM clang (--target=mipsel-unknown-elf, o32 ABI: -O2 -mips2 -mfp32 -msingle-float -mhard-float -G0 -mno-gpopt -mno-abicalls -fno-pic -mno-check-zero-division, reusing Q11's live_args.py + wasm_fix.py + wasm_sig.py adapters; -mno-check-zero-division avoids clang teq traps that freeze real PSP hardware). Link as a relocatable PRX via psp-gcc (-Wl,--no-warn-mismatch -fno-use-linker-plugin -G0 -specs=prxspecs, psp-fixup-imports, psp-prxgen, mksfoex -d MEMSIZE=1, PSP_HEAP_SIZE_KB(-1024); static ELF at 0x08804000 fails with 800200D9 on PSP-2000+ CFW). Reuse MIT ~/Sites/mvc2-psp (port/cmake/psp-clang.cmake, port/psp/abi_test/, port/psp/host/psp_entry.c, libc_o32.c) for the o32/EABI32 call boundary. Link the EE data block (0x37C780-0x56B300, 1.93 MB) zero-initialised with symbol aliases (0 disc bytes in base EBOOT.PBP), fill it at boot from /SLUS_202.46, and relocate both function pointers and R_MIPS_32 data words (excluding guest_image.NOT_POINTERS) to the PRX load address.",
    "done_when": "abi_test passes; PSP CMake/Ninja build produces a relocatable PRX EBOOT.PBP (0 disc bytes in base binary) that fills EE data from /SLUS_202.46, relocates 0x37C780-0x56B300, and reaches demo_wait00 (frame 701) in headless PPSSPP (FRAMES=705 in env.txt).",
    "note": "2026-12-02: updated against Q11 (100% game decomp, P152/P161) and mvc2-psp hardware lessons (P01/P02/P05/P82: clang o32 + psp-gcc EABI32 PRX, -mno-check-zero-division, EE data relocation).",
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
     "port/FLIB.md Memory",
     "port/shims/host_mem.c",
     "docs/native-port.md Native fight (P167)"
    ],
    "title": "PSP: PSP-2000+ RAM budget, PRX image trim and flFMS/handle high-water marks",
    "description": "Profile memory across .text/.data/.bss PRX sections (llvm-readelf -S; avoid --gc-sections dropping symbol-aliased EE data, size FLTexture/FLPalette/FLClay tables tightly), kernel free (sceKernelTotalFreeMemSize / sceKernelMaxFreeMemSize), newlib mallinfo(), flFMS bottom+top frame heap (0x1700000 = 23 MB on PS2 + 0x680 ADX cache from P176), host_mem.c system-memory handles (0x3000 slots, 686 live in P68 incl. P175 MLCLAY copies), and TmpBuff (2x 512 KB) over an arcade/survival/3v3 run (reusing ~/Sites/mvc2-psp psp_memprofile.c, psp_ee_hwm.c, psp_heapmap.c). Right-size flFMS and TmpBuff so PSP-2000+ (MEMSIZE=1, ~52 MB user RAM) keeps >= 6 MB largest free block for renderer/audio allocations, and record the measured live arena floor showing why PSP-1000 (~15.7 MB free user heap after image) is unsupported.",
    "done_when": "[mem] and [hwm] logs record PRX image, flFMS bottom/top peaks, handle-byte peak and largest free block across arcade + 3v3 fights in PPSSPP (MEMSIZE=1), with 0 OOMs and >= 6 MB contiguous free headroom.",
    "note": "2026-12-02: updated with mvc2-psp P04/P53-P55/P73-P80 lessons; dead net/lobby TUs are already excluded by tools/game_tus.py (P161/P159).",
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
     "P07",
     "P156"
    ],
    "row": "Port / Game slice / build",
    "read": [
     "docs/native-port.md EE float behaviour (P156)",
     "port/FLIB.md Math conventions",
     "port/shims/host_math.c"
    ],
    "title": "PSP: Native Allegrex FPU rounding, strict-FP IR pass, o32 libm and VFPU math",
    "description": "Run guest float arithmetic directly on the Allegrex hardware FPU instead of ee_float_ir.py double soft-float helpers (which cost 6-38 ms/frame on PSP): configure FCSR RM=1 (round toward zero) + FS=1 (flush denormals) and clear FPU exception trap enables (0x1F80 | 0x3F000) on every thread via psp_fpu_init() (PSP threads start with traps enabled and freeze real hardware). Reuse ~/Sites/mvc2-psp/port/psp/cmake/psp-fp-cc.pl (C_COMPILER_LAUNCHER converting float ops to constrained round.dynamic strictfp LLVM IR so clang -O2 never constant-folds toward-zero expressions to nearest) and psp_fpu.c's __wrap___truncdfsf2. Compile port/third_party/newlib float libm (tanf, atanf, sinf, cosf, powf, sqrtf, _XOPEN_MODE) as o32 + host_impl.c fptosi/fptoui (avoiding EABI $f13/$f14 ABI mismatches and PSPSDK newlib's broken powf(10, -x) -> NaN). Reuse ~/Sites/mvc2-psp/port/psp/host/psp_vfpu.S (assembled via psp-gcc) for flmat*/flvec* row-major matrix and bounding/clip math.",
    "done_when": "fputest (all 13 port/recomp/fpu_cases.txt checks) and test_host_math pass on PPSSPP matching PS2/wasm32 bit-for-bit, powf(10.0f, -0.355f) is finite, and VFPU vs C flmat* checks report 0 disagreements.",
    "note": "2026-12-02: updated with mvc2-psp P09/P10/P42/P82/P93/P122/P124 findings (FCSR trap clear, psp-fp-cc.pl IR launcher, __truncdfsf2 wrap, broken PSPSDK powf, reusable psp_vfpu.S).",
    "origin": "User 2026-11-02: plan PSP target tickets for post-decomp"
   },
   {
    "id": "P16",
    "order": 82,
    "phase": "Q7",
    "size": "S",
    "status": "Backlog",
    "depends": [
     "P13",
     "P97"
    ],
    "row": "Port / Game slice / build",
    "read": [
     "port/README.md host_file/host_iso",
     "port/shims/host_iso.c",
     "port/shims/host_file.c"
    ],
    "title": "PSP: sceIo disc intake from EBOOT DATA.PSAR, Memory Stick ISO and host0:",
    "description": "Savedata split to P178. Reuse ~/Sites/mvc2-psp/port/psp/host/psp_disc.c and psp_disc_io.c (EABI sceIoOpen/sceIoLseek/sceIoRead shim for 64-bit SceOff offsets) beneath host_iso.c / host_file.c (ADXF_* 2048-byte sector reads over /PS2/AFS00..AFS03.AFS and /SLUS_202.46). Probe sources in order: DISC= in env.txt (host0: over PSPLink), minimal ISO9660 packed inside the running EBOOT.PBP's DATA.PSAR section (pbp_psar), <game_dir>/cvs2.iso, and ms0:/ISO/cvs2.iso, validating SLUS-20246 before mounting and logging [disc] KB/s throughput.",
    "done_when": "AFS00..AFS03 and /SLUS_202.46 open and read identically from both a standalone .iso and a DATA.PSAR-packed EBOOT.PBP in PPSSPP (test_host_iso / test_host_io AFS checks pass).",
    "note": "2026-12-02: split sceUtilitySavedata backend into P178; replaced UMD disc0: assumption with mvc2-psp P13/P33 DATA.PSAR + ms0:/host0: ISO intake.",
    "origin": "User 2026-11-02: plan PSP target tickets for post-decomp"
   },
   {
    "id": "P178",
    "order": 82.5,
    "phase": "Q7",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "P16",
     "P18"
    ],
    "row": "Port / Game slice / build",
    "read": [
     "port/README.md host_file/host_mcglue",
     "port/FLIB.md Memcard glue",
     "src/vms.c"
    ],
    "title": "PSP: sceUtilitySavedata backend for SYS and RD0-RD9 replay slots",
    "description": "Map CvS2's vms.c / ps2Mc* memory-card operations (mc_data_name 0x3BB4F0: BASLUS-20246SYS 5,024-byte system save plus the 10 replay slots BASLUS-20246RD0..RD9; NET unused offline) to PSP sceUtilitySavedata (ms0:/PSP/SAVEDATA/CVS2PSP00*/), adapting ~/Sites/mvc2-psp/port/psp/host/psp_save.c, psp_saveui.c and port/psp/tools/make_icon0.py. Enforce p->base.size = 1480 (FW 2.x struct size: SDK sizeof 1536 fails every save on real PSP-2003 hardware with 0x80110388), read the save icon at runtime from the running EBOOT.PBP's ICON0.PNG with a non-copyrighted fallback icon, run boot AUTOLOAD / AUTOSAVE without blocking prompts where appropriate, and drive LISTSAVE/LISTLOAD from the sceGu present path with EDRAM caches paused while the utility dialog owns VRAM.",
    "done_when": "Boot autoload, option/groove/colour-edit save+load (SYS), and replay save+load (RD0-RD9, vs_replay_save -> replay) round-trip cleanly in PPSSPP with base.size == 1480 and runtime ICON0.",
    "origin": "Split from P16 after mvc2-psp comparison (2026-12-02)"
   },
   {
    "id": "P17",
    "order": 83,
    "phase": "Q7",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "P13"
    ],
    "row": "Port / Game slice / build",
    "read": [
     "port/FLIB.md Pad decode",
     "src/cs_13B5A0.c",
     "port/README.md host_pad/host_time"
    ],
    "title": "PSP: Platform lifecycle (333 MHz, HOME/sleep, vblank frame-skip) and 6-button sceCtrl",
    "description": "Reuse ~/Sites/mvc2-psp/port/platform/platform_psp.c and psp_entry.c for the PSP shell: scePowerSetClockFrequency(333, 333, 166), HOME -> Exit callback, power_cb suspend/resume (PSP_POWER_CB_SUSPENDING / RESUME_COMPLETE), env.txt test runner (FRAMES=N, QUIT_AFTER=N, PAD=, PROFILE=1), sceRtc/sceKernelGetSystemTime RTC, and 59.94 Hz sceDisplayWaitVblankStart pacing that advances missed logic steps (VBlankInIrq) while discarding overrun render frames so fights never run in slow motion (mvc2-psp P100). Feed tarpad_root / flpad_root (CS_IORead 0x13B5A0) from sceCtrlReadBufferPositive: D-pad + analog nub -> movement; map PSP Square/Triangle/R/Cross/Circle/L to PS2 Square/Triangle/R1/Cross/Circle/R2 (0x100/0x200/0x400/0x10/0x20/0x40) so stock option_init_tbl (0x39A5B0) puts all 6 attacks (LP/MP/HP/LK/MK/HK) on physical buttons out of the box, with CvS2 Key Config + optional settings.txt 3P/3K macro presets and L+R+Select reserved for live stretch/fit toggle (without triggering Select+Start CS_SoftResetCheck).",
    "done_when": "test_host_pad passes, all 6 attacks (LP/MP/HP/LK/MK/HK) trigger from default buttons in Training mode, QUIT_AFTER exits cleanly, and vblank frame-skip holds 59.94 logic steps/s under forced render load.",
    "note": "2026-12-02: updated with mvc2-psp P11/P12/P100 lifecycle + frame-skip design and verified CvS2 option_init_tbl (0x39A5B0) R2=HK 6-button physical mapping.",
    "origin": "User 2026-11-02: plan PSP target tickets for post-decomp"
   },
   {
    "id": "P19",
    "order": 84,
    "phase": "Q7",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "P14",
     "P23",
     "P164",
     "P170"
    ],
    "row": "Port / Render/draw",
    "read": [
     "docs/native-port.md Native textures (P164)",
     "port/shims/host_tex.c",
     "port/shims/host_ss.c"
    ],
    "title": "PSP: GE swizzled textures, CSM1 CLUT upload and epoch-based 2 MB EDRAM cache",
    "description": "Keep Q11's matched TIM2/PIC/BMP loaders (src/esel.c, host_image.c, P164) and host_ss.c (SeqSpHandle 48x 128x128 T4 sprite-set cache) and implement PSP GE texture/CLUT backing (reusing ~/Sites/mvc2-psp/port/render/r_gu.c P85/P87/P88/P108/P109). Store GU_PSM_T4, GU_PSM_T8, GU_PSM_5551 and GU_PSM_8888 textures in GE 16x8-byte swizzled layout (sceKernelDcacheWritebackRange), upload 16-byte-aligned CLUTs via sceGuClutLoad with T8 CSM1 bit-3/4 index swap (P170) and PS2 0x00..0x80 -> 0x00..0xFF alpha expansion, and key dirty checks off host_tex.c's port_tex_epoch (P167, never per-draw byte hashing). Partition the 2 MB GE EDRAM into 512x272 draw/display buffers (8888 or 5650 color=16) + 16-bit Z buffer + top-of-VRAM static mesh vertex/index pool (~256 KB) + epoch-retained texture cache (~430-980 KB, kept across frames while >=50% used so fights never recopy 690 KB/frame).",
    "done_when": "UI TIM2s, stage textures, fighter T4 sprite-set tiles and live palette edits (Color Edit / cpChangePaletteFromMemory) render without corruption or per-frame EDRAM cache thrashing (DRAWLOG counters verified).",
    "note": "2026-12-02: updated against P164/P167/P170 and mvc2-psp P87/P88/P108/P109 VRAM retention + 16x8 GE swizzle.",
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
     "P23",
     "P165"
    ],
    "row": "Port / Render/draw",
    "read": [
     "port/include/port_hal.h",
     "docs/native-port.md Native frames on the host renderer (P165)",
     "port/FLIB.md Render state, Draw path"
    ],
    "title": "PSP: sceGu 2D backend, 480x272 fit/stretch scaling, blend/Z rules and region-clamp tiles",
    "description": "Implement the PSP sceGu renderer (PortHalGpu / r_gu.c from ~/Sites/mvc2-psp, calling >4-arg sceGu* entry points through psp_gu_shim.c EABI wrappers and writing an uncached GU_DIRECT display list). Scale virtual 640x448 coordinates directly into 480x272 (screen=stretch 480x272 default, screen=fit 4:3 362x272 pillarboxed, color=32|16 dithered GU_PSM_5650). Reproduce CvS2's exact flClear semantics (P165: mode 0 clears Z only, mode 1 clears colour+Z), 16-bit GS Z direction (0 far .. 65535 near, GU_GEQUAL), GS ALPHA modes (0x44 standard alpha, 0x48/0x29 additive, GU_FIX fixed alpha, ATST NOTEQUAL 0), and flTransSS sub-tile REGION_CLAMP (P167: half-texel UV inset or point sampling on 128x128 16-tile T4 pages so neighbouring fighter tiles never bleed under GU_LINEAR).",
    "done_when": "test_host_gfx / test_host_hal 2D cases pass; CRI logo, memory-card box, FontPut/nfDisp_Sprite text, menus, HUD and 2D fighters render cleanly at 480x272 (stretch and fit) in PPSSPP with no tile-edge bleed or flClear overwrites.",
    "note": "2026-12-02: updated with P165 flClear Z-only rule, P167 REGION_CLAMP tile seams, and mvc2-psp r_gu.c / psp_gu_shim.c direct 480x272 + color=16 architecture.",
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
     "P16",
     "P155"
    ],
    "row": "Port / Audio",
    "read": [
     "port/shims/host_snd.c",
     "docs/native-port.md sections 4 and 5"
    ],
    "title": "PSP: Streaming ADX BGM, lazy-ADPCM VAG voice/SE mixer and sceAudio output",
    "description": "Adapt host_snd.c + P155's C sd*N/ADXT_* bindings for PSP using ~/Sites/mvc2-psp's psp_audio_hw.c, audio_psp.c, mix_psp.c and vag_psp.c. Replace host_snd.c's whole-file port_adx_decode calloc (up to 14.8 MB PCM for a single AFS00 track) with streaming 18-byte ADX block decode from a small sector ring buffer, and replace upfront port_pack_vag PCM expansion (~3.5x RAM) with lazy in-place SPU2 VAG 16-byte block decoding inside a fixed-point linear-interpolating mixer on a dedicated sceAudioOutputPannedBlocking thread (calling psp_fpu_init() on thread start). Compute dB gains via expf / o32 libm (avoiding PSPSDK newlib's powf -> NaN hardware bug, mvc2-psp P124) and apply a -2.5 dBFS soft-knee limiter (mvc2-psp P125, verified via PCM_CAPTURE).",
    "done_when": "sndtest and setest pass; BGM loops seamlessly without whole-track PCM allocation (<256 KB stream RAM), announcer/fighter VAG voices and SE play with 0 underruns and 0 clipped samples in PCM_CAPTURE during a 3v3 fight.",
    "note": "2026-12-02: updated to fix host_snd.c's 14.8 MB whole-track ADX decode + 3.5x VAG PCM RAM blowups and incorporate mvc2-psp P53/P92/P124/P125 fixes.",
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
     "P19",
     "P174",
     "P175"
    ],
    "row": "Port / 3D",
    "read": [
     "port/FLIB.md Clay pipeline",
     "port/shims/host_clay.c",
     "docs/native-port.md Native 3D on the title (P175)"
    ],
    "title": "PSP: Hardware-T&L flExecuteClay 3D stage/model pipeline on sceGu and VFPU",
    "description": "Bypass host_clay.c's CPU triangle rasteriser (P68 fights call flExecuteClay ~110 times/frame; software vertex projection + PortHalGpu triangles is too heavy on 333 MHz Allegrex) by porting ~/Sites/mvc2-psp/port/render/r_gu_mesh.c, r_gu_me.c (gume_build main-CPU direct GE command writer; skip Media Engine offload, which gave 0 ms gain and broke PSP sleep in mvc2-psp P116/P117) and psp_vfpu.S onto CvS2's FLClay / host_amo.c / host_motion.c. Build indexed GE vertex buffers at flCreateClayHandle (caching static unlit stage vertices + indices in the top-of-EDRAM 256 KB pool to avoid GE main-RAM bus stalls), run vfpu_mesh_mats + vfpu_bbox_inside/vfpu_clip_any for VU1 ADC trivial reject and near-plane clipping (keeping GE hardware clip planes off for clip-space z < 0), merge contiguous same-material strip ranges, and support the active NormalModel/NormalModel2 shader families (0x102/0x100/0x002/0x000 + fade 0x20000, fog 0x8000, tex-matrix 0x4000, clipper 0x40, specular 0x4, sphere-map 0x0100; weighted/toon ids 1/6/49 are confirmed unreachable on disc).",
    "done_when": "claytest and motiontest pass; title/ranking 3D scenes, cpExecuteClay 3D fight effects, and all stages (st00-st09, incl. locked stages 8/9) render with accurate lighting, fog/specular/fade and 2D/3D depth ordering in PPSSPP.",
    "note": "2026-12-02: updated with mvc2-psp r_gu_mesh.c / gume_build / EDRAM mesh pool / VFPU culling architecture and P174/P175 host AMO findings.",
    "origin": "User 2026-11-02: plan PSP target tickets for post-decomp"
   },
   {
    "id": "P179",
    "order": 87.5,
    "phase": "Q7",
    "size": "S",
    "status": "Backlog",
    "depends": [
     "P17",
     "P18",
     "P178"
    ],
    "row": "Port / Game slice / build",
    "read": [
     "src/cs_13B5A0.c",
     "src/cs_151DB0.c",
     "docs/native-port.md section 5"
    ],
    "title": "PSP: Single-player handheld UX, settings.txt options and P140 staff credit",
    "description": "Polish player-facing handheld surfaces following ~/Sites/mvc2-psp (psp_1p.c, settings.c, P60-P65, P119, P129): keep port 2 disconnected (CS_PadInfo), hide or disable unreachable 2P-only menu/option surfaces (2P VS, P2 Key Config column, P2 join-in prompts; verify Network/Lobby stays hidden per P159), and carry over the P140 staff-roll port credit. Add ms0:/PSP/GAME/CVS2/settings.txt created with sensible defaults on first boot (screen=stretch|fit, color=32|16, unlock=stock|all for Shin Akuma / Ultimate Rugal / EX grooves / stages 8-9, buttons=... macro preset, log=off|on writing line-closed cvs2_psp.log + cvs2_psp.prev.log so hardware freezes never lose the last line).",
    "done_when": "settings.txt is generated on first run and honoured on boot (stretch/fit, color=16, unlock=all, log=on), no dead 2P/network prompt or menu item can trap the player, and the ending staff roll shows the port credit.",
    "origin": "Added from mvc2-psp P60-P65/P119/P129 comparison (2026-12-02)"
   },
   {
    "id": "P22",
    "order": 88,
    "phase": "Q7",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "P17",
     "P18",
     "P20",
     "P21",
     "P178",
     "P157"
    ],
    "row": "Port / Game slice / build",
    "read": [
     "docs/native-port.md Parity with the recomp (P158)",
     "docs/native-port.md Every mode (P157)",
     "port/tools/mode_sweep.sh"
    ],
    "title": "PSP: PPSSPP mode_sweep + P68 fight parity suite against wasm32/recomp",
    "description": "Real-hardware bring-up and profiling split to P180. Wire Q11's state-hash and RAM-dump parity hooks (PORT_BOOT_STATE_HASH, parity.py, P158/P176) into env.txt on the PSP runner and execute P68 (2,600 flips) plus all 10 port/tools/mode_sweep.sh mode scripts (training, color_edit, option, option_then_vs, vs, vs_replay_save, replay, arcade, groove_edit, survival) in headless PPSSPP (NO_FRAME_SKIP=1), comparing Sys mode, fight nodes, Sys hash and PLW hashes against the wasm32/recomp reference traces (accounting for FCSR div.s RZ vs EE nearest div.s if any float ULP appears, as in mvc2-psp P42).",
    "done_when": "Automated PPSSPP regression script runs P68 and all 10 mode_sweep scripts end-to-end with 0 crashes/holes, holds 59.94 fps in PPSSPP, and matches reference traces (or documents any single-ULP Allegrex div.s difference).",
    "note": "2026-12-02: replaced old 3-TU slicetest reference with Q11's full-game P68 + 10-mode mode_sweep.sh parity harness; split real PSP-2000+ hardware bring-up/profiling into P180.",
    "origin": "User 2026-11-02: plan PSP target tickets for post-decomp"
   },
   {
    "id": "P180",
    "order": 89,
    "phase": "Q7",
    "size": "L",
    "status": "Backlog",
    "depends": [
     "P22",
     "P179"
    ],
    "row": "Port / Game slice / build",
    "read": [
     "docs/native-port.md Native fight (P167)"
    ],
    "title": "PSP: Real PSP-2000/3000 hardware bring-up, crash watchdog and 60 fps profiling",
    "description": "Bring up and profile the port on real PSP-2000+ hardware (CFW / ARK-4) over USB PSPLink (host0:), reusing ~/Sites/mvc2-psp's port/psp/tools/psplink.sh, port/psp/exc/ (cvs2exc.prx hardware exception / 1s main-thread watchdog + on-screen crash reporter), port/psp/debug/psp_crumbs.S, psp_prof.c (per-stage frame timers excluding audio-thread preemption), and port/psp/tools/hot_order.py (-ffunction-sections + --section-ordering-file=hot_order.ld with 8 KB I-cache way phase alignment from mvc2-psp P101/P112). Profile character select and heavy 3D-stage 3v3 fights (NO_FRAME_SKIP=1), trim per-draw draw_work_model/flExecuteClay overhead (skipping unused PS2 packet/upload bookkeeping and memoising unchanged node/blend state as in mvc2-psp P84/P96/P98/P99), and verify hardware sleep/wake (PSP_POWER_CB_SUSPENDING -> RESUME_COMPLETE) and HOME -> Exit.",
    "done_when": "Boots and plays through menus, character select and multi-stage 3v3 fights on real PSP-2000+ hardware; sleep/wake and HOME -> Exit work cleanly; hardware [prof] timings are recorded and hot paths tuned toward 60 fps at 333 MHz.",
    "origin": "Added from mvc2-psp P82/P86-P116 hardware bring-up and speed work (2026-12-02)"
   },
   {
    "id": "P181",
    "order": 90,
    "phase": "Q7",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "P16",
     "P178",
     "P22"
    ],
    "row": "Port / Game slice / build",
    "read": [
     "tools/tex.py",
     "tools/snd.py",
     "tools/build_game.py"
    ],
    "title": "PSP: Copyright-clean base EBOOT, DATA.PSAR disc packer, XMB art and SND0.AT3",
    "description": "Add -DCVS2_RELEASE=ON to build a redistributable base EBOOT.PBP that never reads the user's ISO and embeds 0 disc bytes (verified by a check_release_eboot.py gate). Adapt ~/Sites/mvc2-psp's port/psp/pack/psp_pack.py, port/psp/tools/xmb_art.py (using CvS2's TIM2/PTX format decoders in tools/tex.py), and port/psp/snd0/ (atracdenc ADX -> 44.1 kHz looped ATRAC3 SND0.AT3) to validate the user's USA SLUS-20246 disc (.iso, .bin/.cue, .cso/.zso, .zip), extract ICON0.PNG (144x80), PIC1.PNG (480x272) and looped XMB BGM from the user's disc, and pack /SLUS_202.46 + /PS2/AFS00..03.AFS into DATA.PSAR as a single self-contained PSP/GAME/CVS2/EBOOT.PBP.",
    "done_when": "check_release_eboot.py passes on the -DCVS2_RELEASE=ON base EBOOT; psp_pack.py packs .iso, .bin/.cue, .cso/.zso and .zip inputs into byte-identical EBOOT.PBP files with working XMB ICON0, PIC1 and looped SND0.AT3 in PPSSPP/PSP XMB.",
    "origin": "Added from mvc2-psp P33/P66-P69/P126/P130 packaging pipeline (2026-12-02)"
   },
   {
    "id": "P182",
    "order": 91,
    "phase": "Q7",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "P181"
    ],
    "row": "Port / Game slice / build",
    "read": [
     "port/README.md Build the game from your disc (P98)"
    ],
    "title": "PSP: Cross-platform Go EBOOT Builder app (Windows/macOS/Linux) and release CI",
    "description": "Adapt ~/Sites/mvc2-psp's MIT-licensed port/psp/builder/ (zero-runtime Go GUI/drag-and-drop/CLI CvS2 EBOOT Builder supporting .iso, .bin/.cue, .cso/.zso and .zip, with SLUS-20246 SHA-1/SHA-256 verification, ICON0/PIC1 extraction and cvs2-snd0 invocation), port/psp/release/package.sh + draft.sh (macOS universal .app with rounded tile icon, Windows .exe with embedded icon, Linux x64/arm64 + pypack zip), and .github/workflows/psp-release.yml (tag-triggered draft GitHub release + user README installation and unsigned-binary instructions).",
    "done_when": "draft.sh produces working builder packages containing no copyrighted game data; running the builder against the local SLUS-20246 ISO outputs CVS2/EBOOT.PBP byte-identical to psp_pack.py, and CI workflow lints/builds cleanly.",
    "origin": "Added from mvc2-psp P51/P70-P72/P81/P127-P128 release pipeline (2026-12-02)"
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
    "id": "P184",
    "order": 66.9,
    "phase": "Q10",
    "size": "L",
    "status": "Ready",
    "depends": [
     "P147"
    ],
    "row": "Port / Game slice / build",
    "read": [
     "docs/pro-rules.md",
     "docs/plugins.md",
     "port/include/port_gameplay.h",
     "docs/native-port.md"
    ],
    "title": "PRO rules in the native port: C variants, data patches at start-up, plugin load, PCSX2 check",
    "description": "P147 decoded the CvS2 PRO patch (docs/pro-rules.md) and added the gameplay plugin reader, AFS overlay and data-patch applier (port_gameplay.h). Here: call port_gameplay_load at native start-up and port_gameplay_apply_patches over the guest image after port_guest_image_init (check no patched word is a P152 pointer fix-up); write PRO C variants of the 14 changed functions in port/ (not src/, which stays byte-matching), copied from the matched C with the decoded change, selected by port_rules_pro() through a per-TU rename like port_guest_renames.h; the pl_ism_set jump-table change becomes a case change. Verify against the PRO ISO in PCSX2 (pcsx2 MCP): parry window 7, roll-cancel guard cost 18 and refusal under 15, P/K guard crush, P super cancel, the +/-5% damage (decoded: Vice nets x0.9975, not the readme's +5%), corner fixes, FINEST KO voice; and that callers of pl_special_set/pl_super_set hold wk in s2 (the cave assumes it).",
    "done_when": "With cvs2-pro enabled the native port plays PRO rules and each item in docs/pro-rules.md is confirmed against PCSX2 running the PRO ISO (results recorded there); with it off make -C port paritytest is unchanged; make -C port test passes.",
    "origin": "P147 2026-12-03: split off; needs the Game slice row (held by D64 at the time)."
   },
   {
    "id": "P185",
    "order": 67,
    "phase": "Q11",
    "size": "M",
    "status": "Ready",
    "depends": [],
    "row": "Port / Game slice / build",
    "read": [
     "docs/chardata.md (Every exported move on the harness (D64))",
     "port/tools/fd_harness.py",
     "docs/native-port.md"
    ],
    "title": "Native slice stops before the fight for Dhalsim, Nakoruru, Kyosuke, Athena and Chang (write below 0x1000 at 0x5)",
    "description": "With fd_harness.py run --p1 5 / 30 / 37 / 38 / 39 (Kyo P2, training) the wasm2c native slice (make -C port bootslice-native) exits with \"[boot] frame N: write below 0x1000 at 0x5\" at frames 1779-1845, before the fight starts; the other 43 characters run. Likely a per-character load or init path that dereferences a null pointer + 5 on the native build (the recomp runtime runs these characters). Find the writing function (trace the store), fix it in the port without touching src/ or PS2Recomp, and confirm each character reaches the fight.",
    "done_when": "All five characters reach the fight in the native slice (fd_harness.py run --p1 ID prints the move start line with their char_id); make -C port paritytest unchanged.",
    "origin": "D64 close-out, 2026-12-04: the runner lists these characters' moves with this reason."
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
   "P140",
   "P141",
   "P142",
   "P143",
   "P144",
   "P147",
   "P149",
   "P151",
   "P152",
   "P153",
   "P156",
   "P157",
   "P158",
   "P161",
   "P164",
   "P165",
   "P166",
   "P167",
   "P168",
   "P169",
   "P170",
   "P171",
   "P172",
   "P173",
   "P174",
   "P175",
   "P176",
   "P177",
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
