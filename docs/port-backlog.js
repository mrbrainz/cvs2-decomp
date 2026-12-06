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
    "done_when": "The user confirms two live controllers drive P1 and P2 in menus and a fight on the default build, or the failure is recorded with CVS2_IOP_MODULES=all as the comparison.",
    "category": "Testing"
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
     "P190"
    ],
    "row": "Port / Game slice / build",
    "read": [
     "port/shims/host_pad.c",
     "port/tools/wasm_host_hal.c",
     "port/recomp/README.md Live input (P06)"
    ],
    "title": "Controller and keyboard input: gamepads, six-button layout, remapping, hot-plug",
    "description": "Native program (user 2026-12-04: new features native only). After P190's basic keyboard and gamepad input: SDL gamepads (Xbox, PlayStation, Switch Pro, arcade sticks via the SDL mapping DB) with hot-plug and port reassignment, a default six-button layout (LP/MP/HP/LK/MK/HK on face and shoulder buttons as the PS2 default does, address of the game's button config required), keyboard bindings for both players, per-player remapping stored in the native settings file (P160), and analog stick as d-pad. P201 (2026-12-06): also the input=both|keyboard|gamepad choice the recomp kept in game.ini (natively only the PORT_INPUT variable today); the recomp's audio=on|off key is dropped.",
    "done_when": "In the native program, two different gamepads and a keyboard drive P1/P2 in menus and a fight with every button verified, a remap survives relaunch, unplug/replug mid-match resumes input, and scripted pad replays (paritytest, fdtest) are unchanged.",
    "note": "2026-12-04: rescoped from the recomp player to the native program (was depends P96)."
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
    "done_when": "Each character's script runs to completion without Unimplemented or STALL with identical hashes on two runs; any wrong sprite, effect or sound is filed as a ticket with the replay attached.",
    "category": "Testing"
   },
   {
    "id": "P105",
    "order": 53.5,
    "phase": "Q9",
    "size": "S",
    "status": "In progress",
    "depends": [
     "P155",
     "P160",
     "P189",
     "P190",
     "P191"
    ],
    "row": "Port / Game slice / build",
    "read": [
     "docs/native-port.md section 3",
     "port/tools/wasm_native.sh"
    ],
    "title": "macOS app bundle for the locally built native game",
    "description": "Wrap the locally built native program (wasm32 module translated to C, built from the user's own disc) in a .app (Info.plist, icon of our own, Game Controller usage, saves in Application Support) produced by one build command. The bundle contains disc-derived code, so it is for the user's own machine only and is never published or committed; the build says so.",
    "done_when": "Double-clicking the bundle starts the native game from the configured ISO with sound, controllers and saves working, and the bundle is gitignored and outside tracked paths.",
    "note": "2026-12-04: rescoped from the recomp game target to the native program (was depends P96, P97, P99, P100). 2026-12-05: started before P191 was Done (user). The user chose a launcher over a one-time ISO picker, so the bundle is the P146 Tauri launcher with the game inside: `make -C port app` (port/tools/make_app.sh) writes build/app/CvS2.app: the launcher (port/launcher: disc picker with the SLUS-20246 check, mods import/enable/disable/remove, Play) with cvs2-game, SDL3 bundled and relinked, Info.plist controller keys and an ad-hoc signature. launchertest, playertest on the bundled game and make -C port test pass (2235ec30); docs/native-port.md section 3 \"macOS app and launcher\". Left: the user double-clicks the bundle: picks the disc, plays with sound and a controller, saves persist."
   },
   {
    "id": "P103",
    "order": 55,
    "phase": "Q9",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "P155",
     "P190"
    ],
    "row": "Port / Game slice / build",
    "read": [
     "docs/native-port.md section 3",
     "port/tools/wasm_native.sh",
     "docs/archive/port-backlog-done.js P24 note"
    ],
    "title": "Build and run the native game on Windows and Linux x86-64",
    "description": "CI (P24) builds the shims and headless tests on three OSes, but the game has only run on macOS arm64. Build the native program (wasm32 module from the user's disc, translated by wasm2c, plus port/tools/wasm_host*.c and SDL3) with MSVC or clang-cl on Windows and GCC/Clang on Linux; the translated C needs no sse2neon or PS2Recomp. Determinism on x86-64 is P63; this ticket is the playable build.",
    "done_when": "The native game reaches a fight with sound and pad input on Windows x86-64 and Linux x86-64, and the P68 script's state hashes match macOS on both.",
    "note": "2026-12-04: rescoped from the recomp game to the native program (was depends P98)."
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
    "done_when": "Stages 8 and 9 each have a sweep pad that passes tools/recomp_sweep_pads.py --report (A/B hashes identical, round 1 over, super, groove markers), with the unlock route documented.",
    "category": "Testing"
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
     "docs/native-port.md (Parity with the recomp, Every mode)",
     "port/tools/parity.py"
    ],
    "title": "Native x86-64 Linux and Windows determinism validation",
    "description": "Replay the P68 script and the mode sweep (port/tools/mode_sweep.sh) with the native program on real Linux and Windows x86-64 hosts or x86-64 CI runners with the disc data available locally. Compare per-flip Sys, PLW and fight-node hashes (PORT_BOOT_STATE_HASH) against the macOS arm64 native run.",
    "done_when": "Native Linux x86-64 and Windows x86-64 runs reach the fight and match the macOS state hashes over the full scripted loop and the mode sweep; frame differences are measured and explained; reproducible CI runs where the disc is locally available.",
    "note": "2026-12-04: rescoped from recomp probe builds to the native program.",
    "category": "Testing"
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
    "done_when": "Title capture replays on Windows with the same diff summary as macOS/Linux (25 px >8 or explained); numbers added to docs/port_hal_spike.md.",
    "category": "Testing"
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
    "done_when": "At least three hours of recorded play are triaged, every defect found has a ticket, and no open defect blocks finishing an arcade run.",
    "category": "Testing"
   },
   {
    "id": "P107",
    "order": 60.3,
    "phase": "Q9",
    "size": "S",
    "status": "Backlog",
    "depends": [
     "P103",
     "P105",
     "P154",
     "P155",
     "P160",
     "P189",
     "P190",
     "P191"
    ],
    "row": "Port / Game slice / build",
    "read": [
     "docs/native-port.md"
    ],
    "title": "Playable desktop acceptance",
    "description": "Milestone check for 'properly ported and playable on desktop', on the native program: a player builds from their own disc with one command, starts the app, plays arcade to the ending and a two-player versus with gamepads at full speed with sound, saves persist, and the same works on Windows and Linux builds.",
    "done_when": "The user signs off the checklist on macOS with the native program, and the Windows and Linux native builds from P103 pass the same checklist; results recorded in docs/native-port.md.",
    "note": "2026-12-04: rescoped from the recomp player to the native program (was row Static recomp, depends P88, P89, P90, P95, P101, P103, P105, P106).",
    "category": "Testing"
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
    "note": "2026-11-09 PAUSED (user), 1372d3b4: sync rule = k flips after Sys[1..3] first equals a,b,c (title 1,1,0 at recomp flip 568). Recomp side done and deterministic: CVS2_PROBE_PNG_AFTER=1,1,0:46,150,400 (two runs byte-identical). PCSX2 side: tools/pcsx2_frames.py --sys 1,1,0 --k 46 (conditional flFlip breakpoints; ~8 min to the title under the debugger), then PCSX2 F8 with ScreenshotSize = 2 (internal res, aspect uncorrected; restore to 0 after). Boot differs: the PCSX2 memory card has no CvS2 system file, so the game waits at a create-system-file prompt (answer NO with Cross = K; needs PCSX2 in front, background keys are ignored) while the recomp mc0 autoloads its file (options may differ). PCSX2 applies 1 built-in game patch (EnablePatches; widescreen/no-interlace off). No PCSX2 frame captured yet: both PCSX2 sessions shut down after 10-14 min before the screenshot. Next: capture title k=46/150/400 on PCSX2 (try k-1 too), then menu/char select with pad input on both sides, diff report.",
    "category": "Testing"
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
    "note": "2026-11-20 PAUSED (user): probe records per-flip Sys, both PLW and reference frame hashes; deterministic boot-to-fight pad script and comparator added. Two macOS arm64 runs matched all 2100 flips and frame hashes; fight at flip 1773. Scope changed to the two ARM VMs with x64 user-mode translation; native x86-64 validation moved to P63. VM work stopped after guest toolchain inventory (Debian had no translator/compiler; Windows had Python and Git only).",
    "category": "Testing",
    "origin": "User 2026-11-05: cross-platform (Windows/Mac/Linux) + plugin architecture + PSP sharing"
   },
   {
    "id": "P146",
    "order": 66.7,
    "phase": "Q10",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "P141",
     "P198",
     "P199"
    ],
    "row": "Port / Game slice / build",
    "read": [
     "docs/plugins.md",
     "docs/native-port.md",
     "docs/matching-dashboard.md (Tauri build)"
    ],
    "title": "Launcher app (Tauri, cross-platform): install, remove, enable and disable plugins, then launch",
    "description": "User 2026-11-27: plugins (4K upscale, 4K sprite and texture pack, CvS2 PRO pack) must install and remove without manual steps, from a cross-platform wrapper app; Tauri like the matching dashboard. Launches the native program (user 2026-12-04: new features native only). The launcher finds or remembers the disc image, lists installed plugins from <save dir>/plugins/*/plugin.json (docs/plugins.md) with name, version, kind and the player's own refusal reasons, installs a plugin from a folder or a .cvs2plugin zip (drag-drop or file picker; checks game, format, id and folder before copying), removes one, toggles it in <save dir>/plugins.json, warns on conflicts (one active texture pack or gameplay plugin; manifest conflicts list), and launches the native game. The game stays the only reader of its settings; the launcher may expose render_scale and the plugin's options later. It finds the save dir the way port_save_dir() does (SDL pref dir per OS, PORT_SAVE_DIR, portable save/).",
    "done_when": "On macOS (and a Linux or Windows CI build) the launcher installs the HD texture pack from a zip, enables it, launches the native game with it, disables it (vanilla textures), removes it, refuses a retired render plugin with the P199 message pointing at the game's Options, and refuses a wrong-game manifest with a message; nothing is edited by hand; tests cover the install/remove/toggle file operations on fixture plugins.",
    "note": "2026-12-04: launches the native program instead of the recomp player; needs P154 for render plugins at the HAL. 2026-12-05: built in P105 (port/launcher, the front of CvS2.app): disc, import from zip/folder with the game's manifest checks, enable/disable/remove, conflicts, Play; fixture tests in make -C port launchertest. Left for this ticket: the 4K render plugin applied natively (P198 texture packs and P199 render settings, dependencies in place of P154; the launcher marks render and texture-pack plugins as not applied natively yet) and a Linux or Windows build.",
    "origin": "User 2026-11-27: wrapper app for plugin install/remove/activate before launch, cross-platform, Tauri."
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
    "title": "HD catalogue: identify the unclassified entries and texture wrap modes",
    "description": "Find the loaders of the 18 AFS02 entries left as other (0, 1, 10, 200, 203, 227, 231, 234, 237, 243, 246, 275, 292, and 494, 496, 500, 502, 506 inside the stage range but not in stg_bin_eng) with an address or capture, and record whether a texture tiles (GS CLAMP/REPEAT at its draw) for the seam checks of P132.",
    "done_when": "Every AFS02 texture entry has a class with an address or capture (or is shown unused), textures carry a wrap mode where known, tools/test_hd_catalogue.py covers the new fields, and docs/assets.md counts are updated.",
    "note": "2026-12-04: per-char shell/effect tagging inside the character sets dropped: character sprites (catalogue class char_sprite, which also holds the shells and sprite effects drawn from the fighters' sets) are out of HD scope: the 4K upscale plugin (cvs2-4k-upscale, nearest) draws them well enough (user). The HD pack covers menu, portrait, stage, hud_font, effect and other.",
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
    "title": "HD art spec (image work)",
    "description": "Agree with the user the art direction (faithful clean-up versus redraw), the scale factor (4x is the working assumption; P114 renders 4K from it), the file rules, and the distribution rule, and write them to assets/hd/SPEC.md: HD art is disc-derived or derivative of Capcom/SNK art, so it is never committed or bundled with the engine; it ships only as a separate P114 plugin pack, and the user decides whether any pack is shared. Each image records whether it is machine-generated (reproducible by a P125 recipe from the user's own disc) or hand-made (only as a separately installed art pack). Character sprites are out of scope (2026-12-04, user), so the spec covers textures only. Output is disc-derived: it lives only under gitignored assets/hd/ and is never committed (CONTEXT Hard rules).",
    "done_when": "SPEC.md exists and the user approved it, including the distribution rule and the per-image machine/hand flag, for texture classes (menu, portrait, stage, hud_font, effect, other).",
    "note": "2026-11-25 (P132 pilot): with index 0 fixed per 4x4 block, sprite silhouettes keep the original 4-pixel steps even when the interior is upscaled (SeedVR2 + reindex, set 433 frame 0); smoother sprite edges need this rule relaxed in SPEC.md, e.g. index 0 free within one source pixel of the original edge. Decide it here. 2026-12-04: pilot character and the sprite index-0 rule dropped: character sprites (catalogue class char_sprite, which also holds the shells and sprite effects drawn from the fighters' sets) are out of HD scope: the 4K upscale plugin (cvs2-4k-upscale, nearest) draws them well enough (user). The HD pack covers menu, portrait, stage, hud_font, effect and other.",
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
    "title": "HD shared 3D effect textures (image work)",
    "description": "Upscale the shared 3D fight effect textures (catalogue class effect: load id 2, AFS02 297/298 -> load_set 0x141230 case 2 -> load_tex_effect 0x1414E0). Sprite effects (hit sparks, fireballs and other shells drawn from the fighters' sprite sets) are out of scope with the character sprites (2026-12-04, user). Many draw with additive or semi-transparent blending, so keep soft edges inside the original alpha rules rather than adding hard outlines. Texture replacements keep their format class (indexed stays indexed, direct stays direct) at exactly N x the original size (assets/hd/SPEC.md). Output is disc-derived: it lives only under gitignored assets/hd/ and is never committed (CONTEXT Hard rules).",
    "done_when": "Every effect-class key passes the validator; additive effects checked in game over a dark and a bright stage show no halo or box edges.",
    "note": "2026-12-04: rescoped to the 3D effect textures: character sprites (catalogue class char_sprite, which also holds the shells and sprite effects drawn from the fighters' sets) are out of HD scope: the 4K upscale plugin (cvs2-4k-upscale, nearest) draws them well enough (user). The HD pack covers menu, portrait, stage, hud_font, effect and other.",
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
    "title": "HD gallery: outlier and audit queues",
    "description": "Review in the gallery becomes queue-driven. Add filters 'outliers' (in-review candidates ordered by how far they miss the P137 thresholds, worst first, with the failing metric shown) and 'audit sample' (P137's random auto-approvals), and keyboard approve/reject with next-card advance. The gallery still never writes coord.db.",
    "done_when": "A reviewer can work through the outlier and audit queues from the keyboard, and the dashboard Rust tests cover the new queues.",
    "note": "2026-12-04: frame-level review of sprite sets dropped: character sprites (catalogue class char_sprite, which also holds the shells and sprite effects drawn from the fighters' sets) are out of HD scope: the 4K upscale plugin (cvs2-4k-upscale, nearest) draws them well enough (user). The HD pack covers menu, portrait, stage, hud_font, effect and other.",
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
    "description": "Run the stage, character and game-mode sweeps (P87, P88, P89 scripts) at 4K with the full HD pack plus the 4K upscale render plugin (character sprites are not in the pack; they draw through the plugin's nearest filter), log a coverage report (catalogue texture keys drawn versus replaced) and every visual defect as image-work fixes against P120-P123.",
    "done_when": "Coverage report shows every drawn texture key replaced (char_sprite keys excluded); no open visual defects; 4K holds full rate on the reference Mac; pack off still matches P68.",
    "note": "2026-12-04: P116-P119 dropped from depends: character sprites (catalogue class char_sprite, which also holds the shells and sprite effects drawn from the fighters' sets) are out of HD scope: the 4K upscale plugin (cvs2-4k-upscale, nearest) draws them well enough (user). The HD pack covers menu, portrait, stage, hud_font, effect and other.",
    "category": "Testing",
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
     "port/README.md",
     "docs/plugins.md",
     "docs/archive/port-backlog-done.js P144 note"
    ],
    "title": "Native picture acceptance: title, menus and a fight against recomp frames",
    "description": "Compare native title, menu and fight frames with the recomp's, and close any remaining fl*/pl* stub or hole the game calls. Then rerun the P158 parity on the P68 script (docs/native-port.md Parity with the recomp): the first difference should move past character select into the fight, where fight float state (host_math.c op order against the VU0 code, unreviewed) gets compared.",
    "done_when": "Title, menus and a fight draw natively and are compared with recomp frames; no game-called fl*/pl* function is a stub or a hole.",
    "note": "2026-12-04: texture packs, render plugins and off-thread pack decode (from P148, Won't fix for the recomp) added; user: new features target the native port only. 2026-12-04 (P195): native vs recomp fight frames differ by about 34k pixels, sprite edges only, across the whole frame and before any wall; no 1-pixel shift removes it (colour/filter, UNVERIFIED); also thin tile-seam lines and a slightly paler Ryu at P195 walk frame 2650. 2026-12-05: render plugins and texture packs split out to P198 (user asked for their own ticket).",
    "origin": "P130 native source port plan (2026-11-27)"
   },
   {
    "id": "P198",
    "order": 78.65,
    "phase": "Q11",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "P165",
     "P199"
    ],
    "row": "Port / Render/draw",
    "read": [
     "docs/plugins.md (texture packs)",
     "docs/native-port.md section 3 (Native frames on the host renderer; macOS app and launcher)",
     "port/tools/wasm_host_hal.c",
     "port/recomp/texpack.cpp"
    ],
    "title": "Native game applies HD texture packs",
    "description": "The native player reads only gameplay plugins (port/shims/host_gameplay.c); texture packs (P113/P114/P144 format) are read only by the recomp player (port/recomp/texpack.cpp), so the launcher marks them 'not applied by the native game yet'. The pack only shows above 1x, so this follows P199's render scale (user 2026-12-05). The pack loader and PNG reader move from port/recomp (texpack.cpp, png_read.cpp) into the native host as C, the only copy once the recomp is removed (P202). Bring them to the native program: read the enabled texture-pack plugin from <save dir>/plugins.json with the same rules (one active, first by id); its textures replace the game's at upload by the pack's keys, with pack PNGs decoded off the frame thread (the recomp's P148 hitch: about 12-16 ms per 1024x1024 decode on first use). Then the launcher drops the 'not applied' note for texture packs. Split from P154 on 2026-12-05; render scale and filters moved to P199 (game settings). P201 (2026-12-06): tools/hd_pack_index.py and hd_test_pack.py name the recomp's tile hash and scale2x (texpack.cpp, gs_gpu.cpp): point them at the native copy; test_plugins.cpp and test_texpack.cpp move with the loader.",
    "done_when": "With the launcher, enabling the HD texture pack at 4X in Options > VIDEO (P199) draws its textures in menus and the st00 fight of the native game, with no frame late by more than one period from pack decodes; a refused or second pack is logged and skipped as in docs/plugins.md; make -C port test, paritytest (plugins off) and launchertest pass.",
    "origin": "User 2026-12-05 (P105): asked why render and texture-pack mods are not applied natively; split from P154."
   },
   {
    "id": "P199",
    "order": 78.66,
    "phase": "Q11",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "P191",
     "P105"
    ],
    "row": "Port / Game slice / build",
    "read": [
     "docs/native-port.md section 3 (Saves like a desktop app: the Options entry; Native player config and reports)",
     "port/shims/host_save.c (Options entry override, yes/no screen in the game font)",
     "port/tools/wasm_host_hal.c",
     "docs/plugins.md (render: render_scale, texture_filter modes)",
     "port/launcher/src/lib.rs",
     "port/recomp/game_config.cpp (render_scale fit rule, to move native)"
    ],
    "title": "Render scale and texture filters in the game's Options (VIDEO); the render plugin kind is retired",
    "description": "User 2026-12-05: plugins must be self-contained (gameplay: their own rule code and data; texture packs: their own images). cvs2-4k-upscale carries nothing of its own (a plugin.json setting render_scale fit and texture_filter sprite=nearest,poly=bilinear on engine features that are always in the game), so these become settings, set in the game's own Options menu, not the launcher (user). Native port only, done like P191 by overriding game functions from shims, never src/; desktop flow only (PORT_SAVE_FLOW=card or a PORT_BOOT_PAD script keeps the PS2 Options, so parity scripts are unchanged). (1) Options gets a VIDEO entry in the game font, as RESET SAVE DATA does. First list the Options entries and where VIDEO can go; if it can only replace an entry, ask the user which. (2) The VIDEO screen, in the game font and the game's cursor style: RENDER SCALE 1X-5X and FIT (smallest whole multiple of 448 lines covering the display, as the recomp's fit), SPRITES and 3D filters (NATIVE, NEAREST, BILINEAR, SCALE2X, SCALE4X), and a '4K CRISP' choice equal to the old plugin (FIT, NEAREST, BILINEAR); LEFT/RIGHT change a value, the game's cancel leaves. A change applies at once if the HAL target can be resized between frames; otherwise it applies at the next start and the screen says so (find out which and record it). (3) Stored in game.ini (render_scale auto|1-5|fit, existing key; texture_filter sprite=MODE,poly=MODE, new), written on leaving VIDEO, keeping every other line; read at start by the native player, which applies render_scale at the HAL target (nh_hal_create takes a scale) and texture_filter in the HAL sampling; defaults 1x/NATIVE (the vanilla reference); --render-scale for one run and CVS2_GS_TEXFILTER stay as dev overrides. (4) Retire the render kind: the native player and the launcher refuse render manifests with 'render plugins are retired: set VIDEO in the game's Options'; the launcher shows it on the installed plugin with its Remove button and has no video controls. The recomp is not changed (it is being removed, P202). (5) docs/plugins.md: the render section becomes these settings; plugin kinds are gameplay and texture-pack.",
    "done_when": "In a native desktop boot, Options shows VIDEO; on headless frames (PORT_BOOT_SHOTS) the VIDEO screen draws in the game font with no wording outside it; a pad script sets 4X (and 4K CRISP), leaves, and game.ini holds render_scale and texture_filter; the same or next start draws at that scale with those filters (boot log names scale, filters and their source), and resetting to 1X/NATIVE returns to the vanilla picture; a render plugin is refused by the native player and the launcher with the retirement message; tests: launchertest (refusal), the VIDEO round trip headless; make -C port test, savetest and paritytest (card flow, defaults) pass; then the user sets 4K CRISP in a windowed run and confirms it.",
    "origin": "User 2026-12-05 (P105): the 4K plugin is only a switch; make render scale a game setting in the Options menu, planned as a ticket first."
   },
   {
    "id": "P202",
    "order": 78.72,
    "phase": "Q11",
    "size": "L",
    "status": "Backlog",
    "depends": [
     "P200",
     "P201",
     "P204"
    ],
    "row": "Port / Static recomp",
    "read": [
     "CONTEXT.md (Status, Open decisions, Hard rules, Ownership)",
     "docs/ownership.md",
     "port/recomp/README.md",
     "tools/build_game.py",
     "port/Makefile"
    ],
    "title": "Remove the recomp",
    "description": "the user decided 2026-12-05 to remove the recomp: the project is a decomp with a native port. Delete port/recomp/, tools/recomp_*.py and their tests, the recomp path of tools/build_game.py (and its --iso use), Makefile targets and scripts that build or run it, and recomp-only docs; move what the native port still uses out of port/recomp first (texture pack loader and PNG reader go with P198). Update CONTEXT (Status runtime bullet, the interim-runtime open decision, the never-edit-PS2Recomp hard rule, the Static recomp ownership row), docs/ownership.md, docs/README.md, docs/plugins.md and native-port.md section 4, and the agent memory notes about PS2Recomp. The local PS2Recomp checkout (tools/compilers/ps2recomp, gitignored) is deleted only with the user's approval. Needs the P200 baselines and the P201 gaps the user marked blocking. P201 (2026-12-06), moved before deleting: modes/*.pad, p68_fight.pad and sweep/*.pad (mode_sweep.sh, parityfight, save_roundtrip.sh, fd_harness.py) to a port/tests folder; the local mc0/mc1 start cards (also in try/parity_baseline/inputs); fpu_cases.txt; stb_image_write.h (hal_replay.c; its LICENSE line); test_ee_float.py / test_ee_float.cpp compare against ee_fpu.h and the ps2recomp headers: freeze their expected results as a fixture first. Dropped (user 2026-12-06): GS capture, VU1 trace/replay, GS GPU dumps, title_compare.py, recomp_boot_coverage and the other recomp_* tools; hal_replay keeps the captures already recorded.",
    "done_when": "git grep finds no recomp code, build path or live doc reference (history and archives excepted); make -C port test, paritytest (baselines) and the launcher/app build pass; ninja and tools/check.py still pass; CONTEXT and ownership describe a decomp with a native port only.",
    "origin": "User 2026-12-05: the recomp needs to go."
   },
   {
    "id": "P203",
    "order": 78.73,
    "phase": "Q11",
    "size": "S",
    "status": "Backlog",
    "depends": [
     "P201"
    ],
    "row": "Port / Game slice / build",
    "read": [
     "docs/port-backlog.js, docs/research-backlog.js D50, docs/tech-debt.js TD-113 (tickets naming the recomp)"
    ],
    "title": "Rescope or close the tickets that depend on the recomp",
    "description": "the user decided 2026-12-05 to remove the recomp: the project is a decomp with a native port. On 2026-12-05 these open tickets named the recomp: P04, P15, P22, P63, P88, P100, P103, P105, P106, P107, P108, P124, P129, P131, P145, P146, P154, P183, P191, P192, P193, P198, P199, D50, TD-113. Rescope each to the native port and the P200 baselines, or close it Won't fix when it only served the recomp (for example P183, aligning native load latency to the recomp); the user confirms closures.",
    "done_when": "No open ticket depends on the recomp running; each changed ticket has a dated note; backlog check passes.",
    "origin": "User 2026-12-05: remove the recomp."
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
    "category": "Testing",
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
    "category": "Testing",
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
     "P154"
    ],
    "row": "Port / Render/draw",
    "read": [
     "docs/native-port.md",
     "port/include/port_hal.h",
     "docs/mechanics.md (camera and stage RE)"
    ],
    "title": "16:9 widescreen mode (wider frame, not stretch)",
    "description": "The game draws a 4:3 frame; stretch distorts. A true 16:9 option for the native program draws a wider frame: widen the 3D projection and scissor so more of the stage shows, keep the 2D HUD, menus and text at their aspect and anchor edge elements to the new frame edges, and check what the wider view exposes (stage edges, effects, off-screen spawns, transitions). Needs runtime RE of the camera/projection and 2D layout code, done at the fl*/port_hal layer of the native port (no PS2Recomp or GS-packet solution). Off by default; a settings option next to the aspect setting.",
    "done_when": "In the native program with the option on, title, menus and the fight on every P87 stage show a 16:9 frame with undistorted 3D and 2D, the HUD at the frame edges, and no missing or exposed-garbage areas on the stage set; with it off, paritytest and the P68 hashes are unchanged.",
    "note": "2026-12-04: rescoped to the native port's HAL (was depends P143, the recomp GS GPU backend).",
    "origin": "User 2026-11-27: asked whether a 16:9 setting ticket existed (none did); file it, deprioritised."
   },
   {
    "id": "P194",
    "order": 78.72,
    "phase": "Q11",
    "size": "S",
    "status": "Backlog",
    "depends": [],
    "row": "Port / Game slice / build",
    "read": [
     "docs/native-port.md Native disc image (P189)",
     "port/shims/host_time.c",
     "port/tools/mode_sweep.sh"
    ],
    "title": "Native run-to-run determinism after the arcade ending (state hashes vary from flip 34786)",
    "description": "Two native arcade sweeps with the same binary, pad, cards and disc source are equal on flips 0-34785 and then differ in sys_hash (from 34786) and plw hashes (from about 36722), so state-hash comparisons past the ending are meaningless. Likely cause UNVERIFIED: sceCdReadClock / flMISCGetDate (host_time.c) read the wall clock. Find the input that varies; if it is the clock, add an off-by-default fixed-clock test aid (PORT_* env) used by mode_sweep.sh, without changing default behaviour.",
    "done_when": "Two native arcade sweeps (port/tools/mode_sweep.sh arcade, NATIVE_ONLY=1) give byte-identical trace.csv to flip 37000, or the remaining varying input is named with its address and filed.",
    "category": "Testing",
    "origin": "P189 (2026-12-04): found comparing ISO and directory arcade runs."
   },
   {
    "id": "P191",
    "order": 78.73,
    "phase": "Q11",
    "size": "L",
    "status": "In progress",
    "depends": [],
    "row": "Port / Game slice / build",
    "read": [
     "port/shims/host_mcglue.c",
     "port/shims/stubs_mc.c",
     "docs/native-port.md section 4"
    ],
    "title": "Native saves like a desktop app: silent autosave, reset in Options, no memory cards",
    "description": "The user decided (2026-12-05) that native saves must not mimic the PS2 memory card. Saves live in a per-user desktop folder (macOS ~/Library/Application Support, Windows %APPDATA%, Linux XDG data; PORT_SAVE_DIR still overrides for tests) as plain files, not a card image. The game loads silently at boot and autosaves silently whenever it would have saved (no auto-save window, no auto-save toggle). Options: the MEMORY CARD entry becomes RESET SAVE DATA with a yes/no confirm in the game font. Colour and groove edits save silently on leaving the editor and load at boot; replays keep the game save-replay choice and its 10 slots without the card picker or card messages. No memory-card wording anywhere in the native game. Recomp card sharing is dropped (the recomp keeps its own mc0/mc1). Done in port/ by overriding game functions from shims (shim wins), never src/. Split from P155 on 2026-12-04.",
    "done_when": "Options and unlocks saved in one native boot load silently in the next with no card screen or message; RESET SAVE DATA in Options clears them after a confirm; colour/groove edits and replays persist across boots; no frame of a native boot, options, edit or replay flow shows memory-card text (checked on PORT_BOOT_SHOTS frames); a headless round-trip test covers save, reload and reset; make -C port test and paritytest pass.",
    "note": "2026-12-05: re-scoped with the user (desktop save flow, see description). First milestone 8dca30f6 (port/shims/host_save.c, native wasm32 only; PORT_SAVE_FLOW=card or any PORT_BOOT_PAD keeps the PS2 flow for parity/sweeps): storage is plain files in port_save_dir() (system.sav 0x13A0, replay0-9.sav, network.sav), written via .tmp + rename (wasm host gained renameat); boot loads or creates system.sav in one frame, no card warning or prompt; AutoSave writes at once with no window, always on, unlock notices kept; Options item 4 draws RESET SAVE DATA (GTrPrint) instead of the MEMORY CARD art and opens a yes/no screen that restores the boot-defaults image (make_savedata before the first load) and deletes the files; memory_card_move for system data and colour/groove edits saves/loads at once; replays skip the card picker (slot headers read, the replay mode slot screen is unchanged and has no card wording). Checked headless: boot frames, Options list and reset screens, VS replay save (replay0.sav) and replay load/play; make -C port savetest (autosave on leaving Options, reload, RESET YES, reload: OK) and make -C port test pass. Left: (1) check the last build visuals (label grey when not selected, yellow title, YES/NO highlight now follows the cursor: flag 0 = YES in yes_no_disp_yu); (2) mode select EDIT description still says a System File must exist on a Memory Card (menu_mes0e_tbl: anon_60_003CB2C0/anon_61_003CB2F0/anon_62_003CB320) - replace at boot in desktop mode; (3) edits save on leaving: ce_exit/ce_ccng route to ce_save (Sys[5]=4) when color_edit_work.bytes[9] is set, then exit from ce_menu; groove edit exit (groove_edit03 prompt ge_chg_mes) to run mode_save for Sys[6] then exit; (4) paritytest; docs/native-port.md section; (5) the user plays: boot, Options reset, an edit, a replay save/load, and confirms no card wording. 2026-12-05 (second milestone, 55a66759): (1) checked on headless frames: label grey off the cursor and white on it, yellow title, NO first, highlight follows LEFT to YES, 'SAVE DATA HAS BEEN RESET.' then back to the list (the label is the small game font, not the large art of the other entries); (2) done: menu_mes_tbl[14] repointed at boot (desktop) to 'Your edits are saved automatically / when you leave the editor.', seen on mode select; (3) done: colour edit EXIT/CHARACTER CHANGE with changes run ce_save then leave (checked headless: NAME confirmed, EXIT, fade, system.sav written, the game's 'colour and name can be used' note, back to mode select, no prompt); groove edit state 1 (the exit prompt) stores both grooves into CS_Groove_Work/gr_diff_w and writes system.sav, then leaves as YES - NOT checked headless (groove edit is locked on a fresh save and port/recomp/modes/groove_edit.pad desyncs in desktop flow); (4) done: paritytest equal (701 flips), make -C port test and savetest pass, docs/native-port.md section 3 'Saves like a desktop app'. Left: (5) the user plays: boot, Options reset, a colour edit and a groove edit left with changes (both kept next boot), a replay save/load, no card wording.",
    "category": "Testing",
    "origin": "P155 split (2026-12-04)"
   },
   {
    "id": "P192",
    "order": 78.74,
    "phase": "Q11",
    "size": "S",
    "status": "Backlog",
    "depends": [],
    "row": "Port / Game slice / build",
    "read": [
     "docs/native-port.md section 5 (Host C runtime)",
     "port/tools/wasm_libm.sh"
    ],
    "title": "Native C library group: text and float formatting equal to the guest's newlib",
    "description": "The newlib stdio/string group is replaced by the host C library (Emscripten musl in the module). Log the sprintf/printf output the game produces over the mode sweep in the recomp and natively and compare, Shift-JIS strings and float formatting included; fix differences at the call site's host body. Split from P155 on 2026-12-04.",
    "done_when": "Over the P68 script and the mode sweep every formatted string the game builds is byte-equal between the recomp and the native slice (logged, compared by a script), or each difference is explained in docs/native-port.md.",
    "category": "Testing",
    "origin": "P155 split (2026-12-04)"
   },
   {
    "id": "P204",
    "order": 78.715,
    "phase": "Q11",
    "size": "M",
    "status": "Backlog",
    "depends": [],
    "row": "Port / Game slice / build",
    "read": [
     "tools/build_game.py",
     "tools/test_build_game.py",
     "port/Makefile (bootslice-native, app)",
     "port/tools/make_app.sh",
     "NOTES.md (build, splat)"
    ],
    "title": "Build the native game from the user's ISO in one command",
    "description": "tools/build_game.py --iso builds only the recomp player (PS2Recomp regen + recomp_build.py); the native game needs disc/ extracted, splat, ninja, make -C port bootslice-native and make -C port app run by hand. Make build_game.py build the native game instead: vendor check (no PS2Recomp), extract the ISO with bsdtar as today, check the ELF hashes (move the expected SHA-256 out of port/recomp/disc_image.cpp into build_game.py or config/, since P202 deletes it), split, ninja, bootslice-native and the macOS app, printing the runnable path. Must close before P202 (user 2026-12-06): removing the recomp would otherwise leave players no one-command build.",
    "done_when": "From a checkout with no disc/, asm/ or build/ and no PS2Recomp, python3 tools/build_game.py --iso PATH ends with a runnable native game (and CvS2.app on macOS) and a second run skips done steps; test_build_game.py covers the native steps; nothing reads port/recomp.",
    "origin": "P201 (2026-12-06): the recomp is being removed (P202); this is a gap the audit found."
   },
   {
    "id": "P205",
    "order": 78.75,
    "phase": "Q11",
    "size": "M",
    "status": "Backlog",
    "depends": [],
    "row": "Port / Game slice / build",
    "read": [
     "port/recomp/README.md \"Video options (P99)\" (git show 4c8de3b9:port/recomp/README.md after P202)",
     "port/shims/host_render.c (port_gfx_fit_rect, PORT_* keys)",
     "port/shims/host_gpu_sdl3.c (window creation)",
     "port/tools/wasm_host_player.c (game.ini)"
    ],
    "title": "Native window options: size, fullscreen, aspect, integer scale, filter, vsync, HiDPI",
    "description": "The recomp player has P99 video options in game.ini with command-line overrides: window=WxH (size on exit saved), fullscreen on|off with F11 / Cmd+Ctrl+F live, aspect 4:3|stretch, scale fit|integer, filter linear|nearest, vsync on|off, hidpi on|off. The native window has a fixed size and no flags (host_gpu_sdl3.c SDL_CreateWindow flags 0) and the native player reads only disc= and save=. Bring these keys to the native player and HAL present (reuse port_gfx_fit_rect). Deinterlace is dropped (native stays 448 progressive). Render scale and texture filters are P199, which touches the same host files: do not work on both at once.",
    "done_when": "A windowed native run honours each key from game.ini and its command-line override, F11 / Cmd+Ctrl+F toggles fullscreen live, size and fullscreen state on exit are saved, other game.ini lines are kept; headless frames and paritytest unchanged (presentation only); make -C port test and playertest pass; the user checks fullscreen and integer scale on a windowed run.",
    "origin": "P201 (2026-12-06): the recomp is being removed (P202); this is a gap the audit found."
   },
   {
    "id": "P206",
    "order": 78.76,
    "phase": "Q11",
    "size": "S",
    "status": "Backlog",
    "depends": [],
    "row": "Port / Game slice / build",
    "read": [
     "port/recomp/disc_image.cpp check_disc_image (git show 4c8de3b9 after P202)",
     "port/tools/wasm_host_player.c",
     "port/shims/host_iso.c",
     "port/launcher/src/lib.rs (disc check)"
    ],
    "title": "Native disc check: retail ELF hash and Redump image recognition",
    "description": "The recomp refuses a disc whose SLUS_202.46 SHA-256 is not the retail SLUS-20246 one, or with no PS2/AFS00..03.AFS, and hashes the whole image to log \"SLUS-20246 retail image (Redump)\" or \"unrecognised\". The native player only checks that the disc exists; the launcher only looks for the name SLUS_202.46 in the image's first MiB. Do the same checks natively (player, with the launcher using the same rule) for images and folders. P131 (Pro image as a known variant) builds on this.",
    "done_when": "A Redump image and the extracted folder are accepted and the image logged as retail; a zero-filled file, an ISO with another SLUS_202.46 and one without AFS files are refused with a message (exit 2, launcher Play disabled); playertest and launchertest cover the cases with synthetic images.",
    "origin": "P201 (2026-12-06): the recomp is being removed (P202); this is a gap the audit found."
   },
   {
    "id": "P207",
    "order": 78.77,
    "phase": "Q11",
    "size": "S",
    "status": "Backlog",
    "depends": [],
    "row": "Port / Game slice / build",
    "read": [
     "port/recomp/README.md \"Port credit in the staff roll (P140)\"",
     "port/recomp/probe.cpp install_staff_credit (git show 4c8de3b9 after P202)",
     "src/staff.c",
     "port/shims/host_save.c (how P191 overrides game functions)"
    ],
    "title": "Port credit in the staff roll (native)",
    "description": "The recomp opens the ending staff roll with DECOMP & PORT (red heading) over MR BRAINZ and LLM VIBES (white names), drawn by the game itself (P140, CVS2_STAFF_CREDIT=0 turns it off); the native game has no credit. Add it natively by overriding game functions or data from a shim as P191 does, never src/, with PORT_STAFF_CREDIT=0 to turn it off; the disc data stays untouched.",
    "done_when": "Headless frames (PORT_BOOT_SHOTS) of the arcade ending show the credit before the game's own roll, in the same layout as the recomp's; with PORT_STAFF_CREDIT=0 the roll is the game's; paritytest unchanged.",
    "origin": "P201 (2026-12-06): the recomp is being removed (P202); this is a gap the audit found."
   },
   {
    "id": "P209",
    "order": 78.79,
    "phase": "Q11",
    "size": "S",
    "status": "Backlog",
    "depends": [],
    "row": "Port / Game slice / build",
    "read": [
     "port/tools/boot_slice.c (PORT_BOOT_PAD syntax)",
     "port/tools/wasm_host_pad.c",
     "port/recomp/probe.cpp CVS2_PROBE_PAD_RECORD (git show 4c8de3b9 after P202)"
    ],
    "title": "Record live pad input as a PORT_BOOT_PAD script",
    "description": "The recomp records live keyboard and gamepad input as a pad script (CVS2_PROBE_PAD_RECORD, flip:buttons:frames:port); the native game can replay PORT_BOOT_PAD scripts but cannot record one. Add PORT_PAD_RECORD=file to the native player: every run since frame 0, both ports, written on exit and readable by PORT_BOOT_PAD. Needed by P106 playtest sessions and P208 reports.",
    "done_when": "A windowed session recorded with PORT_PAD_RECORD replays headless to the same state-hash trace (PORT_BOOT_STATE_HASH) as the recorded run; a unit test round-trips the syntax.",
    "origin": "P201 (2026-12-06): the recomp is being removed (P202); this is a gap the audit found."
   },
   {
    "id": "P208",
    "order": 78.78,
    "phase": "Q11",
    "size": "S",
    "status": "Backlog",
    "depends": [
     "P209"
    ],
    "row": "Port / Game slice / build",
    "read": [
     "port/recomp/README.md \"Crash and freeze reports (P102)\"",
     "tools/recomp_report_replay.py (git show 4c8de3b9 after P202)",
     "docs/native-port.md \"Native player config and reports (P160)\"",
     "port/tools/wasm_host_player.c"
    ],
    "title": "Native crash reports carry pad input, start saves and last frame, with a replay tool",
    "description": "P160 native reports hold report.txt and game.ini only. The recomp's also hold the session's pad script from boot, the cards as they were at start and the last frame, and tools/recomp_report_replay.py replays a report to the same failure. Add to native reports: the pad script (P209's recording), a copy of the save files at start, the last presented frame as PNG and a game.log tail; and a replay tool that boots the native game headless with them and compares kind and frame.",
    "done_when": "PORT_FORCE_FAIL=trap@N and freeze@N with live input give reports holding pad.txt, the start saves and last_frame.png; the replay tool reproduces kind and frame twice; playertest covers it.",
    "origin": "P201 (2026-12-06): the recomp is being removed (P202); this is a gap the audit found."
   },
   {
    "id": "P210",
    "order": 78.8,
    "phase": "Q11",
    "size": "S",
    "status": "Backlog",
    "depends": [],
    "row": "Port / Game slice / build",
    "read": [
     "port/tools/determinism.py",
     "port/tools/test_determinism.py",
     "docs/native-port.md \"Frozen baselines\""
    ],
    "title": "determinism.py records and compares the native build",
    "description": "port/tools/determinism.py record runs only the recomp probe (port/build/recomp-O1/probe, cards from port/recomp/mc0, mc1). Give it a native record mode (the native game with PORT_BOOT_PAD and PORT_BOOT_STATE_HASH, cards from where P202 moves them) so P27 and P63 (cross-host determinism) can run once the recomp is gone; drop the probe mode in P202.",
    "done_when": "determinism.py record --native twice on one host compares equal over the P68 script; test_determinism.py covers the native command line; no default path names port/recomp.",
    "category": "Testing",
    "origin": "P201 (2026-12-06): the recomp is being removed (P202); this is a gap the audit found."
   },
   {
    "id": "P211",
    "order": 79,
    "phase": "Q11",
    "size": "M",
    "status": "Backlog",
    "depends": [],
    "row": "Port / Game slice / build",
    "read": [
     "docs/chardata.md (Coverage gaps closed (D72))",
     "port/tools/fd_harness.c",
     "src/pl15.c (pl15_sp12)"
    ],
    "title": "Native slice: Kim (21) never returns to neutral",
    "description": "On the native slice (try/scratch/p151/wasm2c/boot_slice, framedata_measure D72) Kim mostly never reaches neutral: in 7 of 8 boots the harness skips his first move 900 flips after the fight starts (try/fd_measure/21_hit_*/run.log, `[fd] skip move 1 ... state 0`), and after hangetu 214K he stays in pl15_sp12 (routine 7, step 2) with x frozen, frame flags 0xFF and timer 3 until the round resets. The native pl_jump_sub -> pl_rate_add -> land_pos_ck path reads correctly. Log P1 pos_y, velocity and ground_y per flip in the harness to find where landing fails, fix it in the native port, and compare with the PS2 (PCSX2) where unclear.",
    "done_when": "A Kim boot of framedata_measure plays every move without a skip, 214K and 21416K have a total; the cause is written in docs/native-port.md or docs/chardata.md with an address.",
    "category": "Bug",
    "origin": "D72 (2026-12-06): 12 hit / 13 block Kim sides not started, 214K / 21416K have no total."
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
   "P155",
   "P156",
   "P157",
   "P158",
   "P160",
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
   "P184",
   "P185",
   "P186",
   "P187",
   "P188",
   "P189",
   "P190",
   "P193",
   "P195",
   "P196",
   "P197",
   "P200",
   "P201",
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
