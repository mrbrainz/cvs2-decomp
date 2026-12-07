// Active backlog. Models: read this file; completed_ids resolves Done dependencies without archive reads.
// Complete a ticket here, then run: node tools/backlog.mjs sync
(window.BACKLOGS ||= {})["port"] = {
 "name": "Port",
 "data": {
  "title": "Port backlog",
  "updated": "2026-12-07",
  "baseline": "native source port plays every mode on macOS; active tickets ordered for a public release",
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
    "id": "P131",
    "order": 25,
    "phase": "Q9",
    "size": "S",
    "status": "Backlog",
    "depends": [
     "P206"
    ],
    "row": "Port / Disc, files and plugins",
    "read": [
     "port/shims/host_iso.c and the native disc check from P206",
     "docs/cvs2-pro-survey.md",
     "the recomp's check, removed in P202: git show d4da66e3:port/recomp/disc_image.cpp"
    ],
    "title": "Recognise a CvS2 Pro patched image as a known variant",
    "description": "P206 identifies the retail Redump image natively and refuses any other SLUS_202.46. The CvS2 Pro patch (CvS2PRO/Capcom vs SNK 2 Pro.xdelta, P28) changes both the ELF and 41 AFS02 entries, so a Pro image gets the generic refusal. Apply the patch to the user's ISO in gitignored scratch (needs xdelta3: ask the user before installing), record the Pro ELF, AFS02 and image SHA-256 in the native disc check (player and launcher), and give a Pro image its own message (the native game runs the retail code; Pro play is the cvs2-pro gameplay plugin, P188). Delete the patched image afterwards.",
    "done_when": "A Pro patched image is named as CvS2 Pro in the native player's log and the launcher; the hashes are recorded with their source; no patched data is kept or committed.",
    "note": "2026-11-26: moved from Ready to Backlog by the user (P89 first). 2026-12-06 (P203): rescoped from the recomp's disc_image.cpp (P97) to the native check (depends P206)."
   },
   {
    "id": "P100",
    "order": 7,
    "phase": "Q9",
    "size": "M",
    "status": "Ready",
    "depends": [
     "P190"
    ],
    "row": "Port / Game slice / build",
    "read": [
     "port/shims/host_pad.c",
     "port/tools/wasm_host_hal.c",
     "git show d4da66e3:port/recomp/README.md \"Live input (P06)\""
    ],
    "title": "Controller and keyboard input: gamepads, six-button layout, remapping, hot-plug",
    "description": "Native program (user 2026-12-04: new features native only). After P190's basic keyboard and gamepad input: SDL gamepads (Xbox, PlayStation, Switch Pro, arcade sticks via the SDL mapping DB) with hot-plug and port reassignment, a default six-button layout (LP/MP/HP/LK/MK/HK on face and shoulder buttons as the PS2 default does, address of the game's button config required), keyboard bindings for both players, per-player remapping stored in the native settings file (P160), and analog stick as d-pad. P201 (2026-12-06): also the input=both|keyboard|gamepad choice the recomp kept in game.ini (natively only the PORT_INPUT variable today); the recomp's audio=on|off key is dropped.",
    "done_when": "In the native program, two different gamepads and a keyboard drive P1/P2 in menus and a fight with every button verified, a remap survives relaunch, unplug/replug mid-match resumes input, and scripted pad replays (paritytest, fdtest) are unchanged.",
    "note": "2026-12-04: rescoped from the recomp player to the native program (was depends P96). 2026-12-06 (P203): recomp ref points at d4da66e3."
   },
   {
    "id": "P88",
    "order": 10,
    "phase": "Q9",
    "size": "L",
    "status": "Ready",
    "depends": [
     "P86",
     "P87"
    ],
    "row": "Port / Game slice / build",
    "read": [
     "docs/chardata.md",
     "tools/framedata.py export --json",
     "port/tools/boot_slice.c (PORT_BOOT_PAD, PORT_BOOT_STATE_HASH)",
     "port/tests/pads/sweep/",
     "docs/native-port.md \"Native player config and reports (P160)\""
    ],
    "title": "Character sweep: every selectable fighter performs its specials and supers",
    "description": "Drive every selectable character (roster size from the character-select table, address required; hidden/EX characters included once unlocked by the save) through walk, jumps, normals, every special and every super level, as P1 and as P2, on the native game with PORT_BOOT_PAD scripts built from tools/framedata.py move lists (pads beside port/tests/pads/sweep). This catches missing projectile/effect handlers like P52 and sprite cache faults like P54 before players hit them. Split into Capcom side and SNK side tickets if it exceeds L.",
    "done_when": "Each character's script runs to completion natively with no trap or freeze report and identical PORT_BOOT_STATE_HASH traces on two runs; any wrong sprite, effect or sound is filed as a ticket with the pad script attached.",
    "note": "2026-12-06 (P203): rescoped from the recomp sweep harness (P87) to the native game.",
    "category": "Testing"
   },
   {
    "id": "P105",
    "order": 3,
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
    "note": "2026-12-04: rescoped from the recomp game target to the native program (was depends P96, P97, P99, P100). 2026-12-05: started before P191 was Done (user). The user chose a launcher over a one-time ISO picker, so the bundle is the P146 Tauri launcher with the game inside: `make -C port app` (port/tools/make_app.sh) writes build/app/CvS2.app: the launcher (port/launcher: disc picker with the SLUS-20246 check, mods import/enable/disable/remove, Play) with cvs2-game, SDL3 bundled and relinked, Info.plist controller keys and an ad-hoc signature. launchertest, playertest on the bundled game and make -C port test pass (2235ec30); docs/native-port.md section 3 \"macOS app and launcher\". Left: the user double-clicks the bundle: picks the disc, plays with sound and a controller, saves persist. 2026-12-07 (release approach A, user): stays the local macOS app and the play check; the downloadable app is P219."
   },
   {
    "id": "P103",
    "order": 17,
    "phase": "Q9",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "P155",
     "P190",
     "P216",
     "P217"
    ],
    "row": "Port / Game slice / build",
    "read": [
     "docs/native-port.md section 3",
     "port/tools/wasm_native.sh",
     "docs/archive/port-backlog-done.js P24 note"
    ],
    "title": "Build and run the native game on Windows and Linux x86-64",
    "description": "CI (P24) builds the shims and headless tests on three OSes, but the game has only run on macOS arm64. Build the native program (wasm32 module from the user's disc, translated by wasm2c, plus port/tools/wasm_host*.c and SDL3) with MSVC or clang-cl on Windows and GCC/Clang on Linux; the translated C needs no sse2neon or PS2Recomp. Determinism on x86-64 is P63; this ticket is the playable build. On Windows the SDL3 GPU backend has never run (D3D12 with DXIL shaders, or Vulkan with SPIR-V): check it here (from P61).",
    "done_when": "The native game reaches a fight with sound and pad input on Windows x86-64 and Linux x86-64, and the P68 script's state hashes match macOS on both. The Windows GPU backend used is recorded and a title and a fight frame are compared with macOS, differences explained.",
    "note": "2026-12-04: rescoped from the recomp game to the native program (was depends P98). 2026-12-07 (backlog triage): took over P61. 2026-12-07 (release approach A, user): waits for P216 and P217, so Windows and Linux builds need no disc data, MW compiler or wibo."
   },
   {
    "id": "P129",
    "order": 11,
    "phase": "Q9",
    "size": "S",
    "status": "Ready",
    "depends": [
     "P87",
     "P89"
    ],
    "row": "Port / Game slice / build",
    "read": [
     "port/tests/pads/sweep/",
     "port/tools/boot_slice.c (PORT_BOOT_PAD, PORT_BOOT_STATE_HASH)",
     "tools/recomp_sweep_pads.py checks, removed in P202 (git show d4da66e3:tools/recomp_sweep_pads.py)"
    ],
    "title": "Sweep stages 8 and 9 (locked in VS)",
    "description": "The P87 sweep covers the nine stages VS mode offers. esel_sel_stg 0x2E5970 adds stage 8 only with Sys+0x179 bit 0 and stage 9 only with bit 1 (mask at 0x2E59A8..0x2E59C0); this save has neither, so they cannot be picked. Reach them through the unlock or the arcade boss path P89 opens (find which flags set those bits, address required), then add a pad for each to port/tests/pads/sweep and run it on the native game.",
    "done_when": "Stages 8 and 9 each have a sweep pad that runs natively twice with identical PORT_BOOT_STATE_HASH traces and reaches round 1 over, a super and the groove markers (the checks recomp_sweep_pads.py made), with the unlock route documented.",
    "note": "2026-12-06 (P203): rescoped from tools/recomp_sweep_pads.py (removed) to native runs.",
    "category": "Testing"
   },
   {
    "id": "P63",
    "order": 19,
    "phase": "Q8",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "P103",
     "P210"
    ],
    "row": "Port / Game slice / build",
    "read": [
     "docs/native-port.md (Parity baselines, Every mode)",
     "port/tools/parity.py",
     "try/parity_baseline"
    ],
    "title": "Native x86-64 Linux and Windows determinism validation",
    "description": "Replay the P68 script and the mode sweep (port/tools/mode_sweep.sh) with the native program on real Linux and Windows x86-64 hosts or x86-64 CI runners with the disc data available locally. Compare per-flip Sys, PLW and fight-node hashes (PORT_BOOT_STATE_HASH) against the macOS arm64 native run.",
    "done_when": "Native Linux x86-64 and Windows x86-64 runs reach the fight and match the macOS state hashes over the full scripted loop and the mode sweep; frame differences are measured and explained; reproducible CI runs where the disc is locally available.",
    "note": "2026-12-04: rescoped from recomp probe builds to the native program. 2026-12-06 (P203): read ref points at the Parity baselines section. 2026-12-07 (backlog triage): took over P27 (paused by the user 2026-11-20): its Windows 11 ARM and Debian 13 ARM VMware guests with x64 translation may serve as a first check, recording guest and translator versions, but do not replace the real x86-64 hosts. Needs the P103 builds and the P210 recorder.",
    "category": "Testing"
   },
   {
    "id": "P106",
    "order": 15,
    "phase": "Q9",
    "size": "S",
    "status": "Backlog",
    "depends": [
     "P208",
     "P209",
     "P213"
    ],
    "row": "Port / Game slice / build",
    "read": [
     "docs/archive/port-backlog-done.js P54 note",
     "docs/native-port.md \"Native player config and reports (P160)\""
    ],
    "title": "Recorded playtest sessions and bug triage",
    "description": "Scripted sweeps miss timing-dependent bugs (P54 was found live). Hold recorded user playtests on the native player at full speed (arcade runs, versus with two pads, long sessions) with PORT_PAD_RECORD (P209); every glitch becomes a ticket with its native report (P208), fixes are checked by replaying the recording.",
    "done_when": "At least three hours of recorded play are triaged, every defect found has a ticket, and no open defect blocks finishing an arcade run.",
    "note": "2026-12-06 (P203): rescoped from the recomp game target to the native player; depends P208, P209 in place of P95, P96, P102. 2026-12-07 (backlog triage): waits for P213 (known crash).",
    "category": "Testing"
   },
   {
    "id": "P107",
    "order": 22,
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
     "P191",
     "P100",
     "P106",
     "P146",
     "P213",
     "P214",
     "P219"
    ],
    "row": "Port / Game slice / build",
    "read": [
     "docs/native-port.md"
    ],
    "title": "Playable desktop acceptance",
    "description": "Milestone check for 'properly ported and playable on desktop': on a machine with no developer tools a player downloads the app, picks their own ISO, plays arcade to the ending and a two-player versus with gamepads at full speed with sound, and saves persist, on macOS, Windows and Linux.",
    "done_when": "The user signs off the checklist with the P219 packages on macOS, Windows and Linux, installing nothing but the app; results recorded in docs/native-port.md.",
    "note": "2026-12-04: rescoped from the recomp player to the native program (was row Static recomp, depends P88, P89, P90, P95, P101, P103, P105, P106). 2026-12-07 (backlog triage): final check before going public, so it also waits for input remapping, the recorded playtests, the Windows/Linux launcher and the Rolento crash. 2026-12-07 (release approach A, user): acceptance is now one app plus the ISO, not a build from source.",
    "category": "Testing"
   },
   {
    "id": "P04",
    "order": 27,
    "phase": "Q4",
    "size": "M",
    "status": "Backlog",
    "depends": [],
    "row": "Port / Render/draw",
    "read": [
     "tools/pcsx2_frames.py",
     "tools/state_diff.py",
     "docs/native-port.md \"Parity baselines\" (PORT_BOOT_SHOTS, PORT_BOOT_RAMDUMP)",
     "port/FLIB.md render sections"
    ],
    "title": "Frame compare against PCSX2",
    "description": "Compare native frames (title, menu, char select) with PCSX2 screenshots at the same state, synced by the rule in the note (k flips after Sys[1..3] first equals a,b,c), the native side from PORT_BOOT_SHOTS. tools/pcsx2_frames.py and tools/state_diff.py still describe the recomp probe (CVS2_PROBE_PNG_AFTER, its RAM dumps): point their native side at the native game (PORT_BOOT_SHOTS, PORT_BOOT_RAMDUMP[_FRAMES]); state_diff.py compares native dumps with PCSX2 RAM. Native need not match the PS2 where it does better (448 progressive): report differences, don't force them.",
    "done_when": "pcsx2_frames.py and state_diff.py name only the native game; a per-screen diff report (title, menu, char select) native vs PCSX2, each mismatch listed with the responsible shim or marked intended.",
    "note": "2026-11-09 PAUSED (user), 1372d3b4: sync rule = k flips after Sys[1..3] first equals a,b,c (title 1,1,0 at recomp flip 568). Recomp side done and deterministic: CVS2_PROBE_PNG_AFTER=1,1,0:46,150,400 (two runs byte-identical). PCSX2 side: tools/pcsx2_frames.py --sys 1,1,0 --k 46 (conditional flFlip breakpoints; ~8 min to the title under the debugger), then PCSX2 F8 with ScreenshotSize = 2 (internal res, aspect uncorrected; restore to 0 after). Boot differs: the PCSX2 memory card has no CvS2 system file, so the game waits at a create-system-file prompt (answer NO with Cross = K; needs PCSX2 in front, background keys are ignored) while the recomp mc0 autoloads its file (options may differ). PCSX2 applies 1 built-in game patch (EnablePatches; widescreen/no-interlace off). No PCSX2 frame captured yet: both PCSX2 sessions shut down after 10-14 min before the screenshot. Next: capture title k=46/150/400 on PCSX2 (try k-1 too), then menu/char select with pad input on both sides, diff report. 2026-12-06 (P203): rescoped from recomp frames to the native game (P03 dependency dropped: it was the recomp side). The PCSX2 capture steps above still apply. 2026-12-07 (backlog triage): moved from the recomp phase to Accuracy; still paused by the user.",
    "category": "Testing"
   },
   {
    "id": "P146",
    "order": 18,
    "phase": "Q9",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "P141",
     "P105",
     "P103"
    ],
    "row": "Port / Game slice / build",
    "read": [
     "docs/plugins.md",
     "docs/native-port.md",
     "docs/matching-dashboard.md (Tauri build)"
    ],
    "title": "Launcher (Tauri) on Windows and Linux",
    "description": "The launcher (port/launcher: disc check, plugin import from zip or folder, enable, disable, remove, conflicts, Play) was built in P105 for macOS. Build and package it with the native game on Windows and Linux x86-64, finding the save dir as port_save_dir() does on each OS.",
    "done_when": "On Windows and Linux the launcher accepts the disc, installs, enables, disables and removes a fixture plugin from a zip, refuses a wrong-game manifest with a message and starts the native game from P103; launchertest passes on both.",
    "note": "2026-12-04: launches the native program instead of the recomp player; needs P154 for render plugins at the HAL. 2026-12-05: built in P105 (port/launcher, the front of CvS2.app): disc, import from zip/folder with the game's manifest checks, enable/disable/remove, conflicts, Play; fixture tests in make -C port launchertest. Left for this ticket: the 4K render plugin applied natively (P198 texture packs and P199 render settings, dependencies in place of P154; the launcher marks render and texture-pack plugins as not applied natively yet) and a Linux or Windows build. 2026-12-07 (backlog triage): rescoped to what only this ticket covers. The HD texture pack through the launcher is in P198's done_when and the retired render plugin refusal in P199's, so those dependencies are dropped and the launcher no longer waits for HD work. 2026-12-07 (release approach A, user): the launcher is all the player installs: it ships with the game inside (P216) and never asks for a compiler or other tool.",
    "origin": "User 2026-11-27: wrapper app for plugin install/remove/activate before launch, cross-platform, Tauri."
   },
   {
    "id": "P133",
    "order": 35,
    "phase": "Q10",
    "size": "S",
    "status": "Ready",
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
    "order": 34,
    "phase": "Q10",
    "size": "S",
    "status": "Ready",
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
    "order": 38,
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
    "order": 39,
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
    "order": 40,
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
    "order": 41,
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
    "order": 36,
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
    "order": 37,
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
    "description": "Run every catalogue key through the pipeline once (enqueue --dedup: about 1,050 unique textures; character sprites are out of scope). Needs: recipes and ladders per class per the approved SPEC.md; workers that run unattended as login services, with macOS Local Network permission granted to their python (a detached nohup worker gets No route to host, P132 pilot); cancelling the ComfyUI prompt of a lost lease; a retention rule for raw candidates (31 MB per 66 candidates in the pilot); a progress view (hd_coord.py report / status or the P134 gallery).",
    "done_when": "Every catalogue key has a candidate or is quarantined with a reason, the run survived at least one worker and one coordinator restart without duplicate keys, throughput and failure rate per class are recorded in docs/hd-pipeline.md, and storage use is within the retention rule.",
    "note": "2026-12-07 (backlog triage): sprite chars removed (out of HD scope, user 2026-12-04).",
    "origin": "P132 close 2026-11-25: pilot projection 5-8 h textures, 35-40 h SeedVR2 sprite chars on two Macs."
   },
   {
    "id": "P125",
    "order": 42,
    "phase": "Q10",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "P113",
     "P114",
     "P132",
     "P198"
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
    "note": "2026-12-07 (backlog triage): depends on P198: done_when needs the game to load the pack.",
    "origin": "User 2026-11-24: HD textures as a separately provided plugin; generate locally so no derived art is distributed."
   },
   {
    "id": "P124",
    "order": 43,
    "phase": "Q10",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "P120",
     "P121",
     "P122",
     "P123",
     "P198",
     "P199"
    ],
    "row": "Port / Render/draw",
    "read": [
     "assets/hd/catalogue.json",
     "port/tests/pads/sweep/ and port/tests/pads/modes/",
     "docs/plugins.md (texture packs)"
    ],
    "title": "4K acceptance: full HD pack in every mode",
    "description": "Run the stage, character and game-mode sweeps (P87, P88, P89 pads, port/tests/pads) on the native game at 4K with the full HD pack (P198) and the 4K CRISP video setting (P199, which replaced the retired 4K upscale render plugin; character sprites are not in the pack and draw with its nearest filter), log a coverage report (catalogue texture keys drawn versus replaced) and every visual defect as image-work fixes against P120-P123.",
    "done_when": "Coverage report shows every drawn texture key replaced (char_sprite keys excluded); no open visual defects; 4K holds full rate on the reference Mac; pack off and 1X/NATIVE still match the P68 baseline.",
    "note": "2026-12-04: P116-P119 dropped from depends: character sprites (catalogue class char_sprite, which also holds the shells and sprite effects drawn from the fighters' sets) are out of HD scope: the 4K upscale plugin (cvs2-4k-upscale, nearest) draws them well enough (user). The HD pack covers menu, portrait, stage, hud_font, effect and other. 2026-12-06 (P203): rescoped to the native game with P198/P199 (render plugin retired); P144 dropped from depends (Done, recomp pack path).",
    "category": "Testing",
    "origin": "User 2026-11-24: plan a 4K version; image tickets meant to be handed to an image-capable model."
   },
   {
    "id": "P150",
    "order": 26,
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
    "note": "2026-12-02 (D46 pilot on efct_286EF0.c): void* -> PLW*, pls24_set s32 -> PLW* return, full ANSI prototypes, and passing explicit wk to Push_work(wk)/ef_char_move(wk) where $a0 already holds wk are all 0-diff byte-identical in MWCC and directly eliminate live_args.py/wasm_fix.py workarounds. Keep s8/u8 signedness unchanged (s8->u8 changed lb to lbu, 20 diff lines) and keep V3f/V4f struct copies intact (field-by-field broke 221 diff lines). See docs/matching/readability.md.",
    "origin": "P130 native source port plan (2026-11-27)"
   },
   {
    "id": "P163",
    "order": 8,
    "phase": "Q11",
    "size": "S",
    "status": "Ready",
    "depends": [
     "P162",
     "D37"
    ],
    "row": "Port / Game slice / build",
    "read": [
     "docs/native-port.md section 5"
    ],
    "title": "Here-come and attract demo paths run natively",
    "description": "Drive the native build into the here-come (HereDemoMain) and attract demo (AdDemoMain) paths with pad scripts under strict holes. Survival is covered by mode_sweep.sh survival (its CPU Rolento trap is P213).",
    "done_when": "Scripted runs enter and leave the here-come and attract demo paths with strict holes and reach none.",
    "note": "2026-12-07 (backlog triage): survival part dropped as a duplicate of the mode sweep; D37 and P162 are done.",
    "origin": "Split from P153 (2026-11-27)"
   },
   {
    "id": "P198",
    "order": 24,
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
     "the recomp's pack loader and PNG reader, removed in P202: git show d4da66e3:port/recomp/texpack.cpp (also texpack.h, png_read.cpp, png_read.h, test_texpack.cpp, gs_gpu.cpp scale2x and tile hash)"
    ],
    "title": "Native game applies HD texture packs",
    "description": "The native player reads only gameplay plugins (port/shims/host_gameplay.c); texture packs (P113/P114/P144 format) were read only by the recomp player (texpack.cpp, removed in P202), so the launcher marks them 'not applied by the native game yet'. The pack only shows above 1x, so this follows P199's render scale (user 2026-12-05). The pack loader and PNG reader are rewritten in the native host as C from the recomp's (git show d4da66e3, see read refs). Bring them to the native program: read the enabled texture-pack plugin from <save dir>/plugins.json with the same rules (one active, first by id); its textures replace the game's at upload by the pack's keys, with pack PNGs decoded off the frame thread (the recomp's P148 hitch: about 12-16 ms per 1024x1024 decode on first use). Then the launcher drops the 'not applied' note for texture packs. Split from P154 on 2026-12-05; render scale and filters moved to P199 (game settings). P201 (2026-12-06): tools/hd_pack_index.py and hd_test_pack.py name the recomp's tile hash and scale2x (texpack.cpp, gs_gpu.cpp): point them at the native copy; test_plugins.cpp and test_texpack.cpp move with the loader.",
    "done_when": "With the launcher, enabling the HD texture pack at 4X in Options > VIDEO (P199) draws its textures in menus and the st00 fight of the native game, with no frame late by more than one period from pack decodes; a refused or second pack is logged and skipped as in docs/plugins.md; make -C port test, paritytest (plugins off) and launchertest pass.",
    "note": "2026-12-06 (P203): recomp paths point at d4da66e3.",
    "origin": "User 2026-12-05 (P105): asked why render and texture-pack mods are not applied natively; split from P154."
   },
   {
    "id": "P199",
    "order": 16,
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
     "the recomp's render_scale fit rule, removed in P202: git show d4da66e3:port/recomp/game_config.cpp"
    ],
    "title": "Render scale and texture filters in the game's Options (VIDEO); the render plugin kind is retired",
    "description": "User 2026-12-05: plugins must be self-contained (gameplay: their own rule code and data; texture packs: their own images). cvs2-4k-upscale carries nothing of its own (a plugin.json setting render_scale fit and texture_filter sprite=nearest,poly=bilinear on engine features that are always in the game), so these become settings, set in the game's own Options menu, not the launcher (user). Native port only, done like P191 by overriding game functions from shims, never src/; desktop flow only (PORT_SAVE_FLOW=card or a PORT_BOOT_PAD script keeps the PS2 Options, so parity scripts are unchanged). (1) Options gets a VIDEO entry in the game font, as RESET SAVE DATA does. First list the Options entries and where VIDEO can go; if it can only replace an entry, ask the user which. (2) The VIDEO screen, in the game font and the game's cursor style: RENDER SCALE 1X-5X and FIT (smallest whole multiple of 448 lines covering the display, as the recomp's fit), SPRITES and 3D filters (NATIVE, NEAREST, BILINEAR, SCALE2X, SCALE4X), and a '4K CRISP' choice equal to the old plugin (FIT, NEAREST, BILINEAR); LEFT/RIGHT change a value, the game's cancel leaves. A change applies at once if the HAL target can be resized between frames; otherwise it applies at the next start and the screen says so (find out which and record it). (3) Stored in game.ini (render_scale auto|1-5|fit, existing key; texture_filter sprite=MODE,poly=MODE, new), written on leaving VIDEO, keeping every other line; read at start by the native player, which applies render_scale at the HAL target (nh_hal_create takes a scale) and texture_filter in the HAL sampling; defaults 1x/NATIVE (the vanilla reference); --render-scale for one run and CVS2_GS_TEXFILTER stay as dev overrides. (4) Retire the render kind: the native player and the launcher refuse render manifests with 'render plugins are retired: set VIDEO in the game's Options'; the launcher shows it on the installed plugin with its Remove button and has no video controls. (5) docs/plugins.md: the render section becomes these settings; plugin kinds are gameplay and texture-pack.",
    "done_when": "In a native desktop boot, Options shows VIDEO; on headless frames (PORT_BOOT_SHOTS) the VIDEO screen draws in the game font with no wording outside it; a pad script sets 4X (and 4K CRISP), leaves, and game.ini holds render_scale and texture_filter; the same or next start draws at that scale with those filters (boot log names scale, filters and their source), and resetting to 1X/NATIVE returns to the vanilla picture; a render plugin is refused by the native player and the launcher with the retirement message; tests: launchertest (refusal), the VIDEO round trip headless; make -C port test, savetest and paritytest (card flow, defaults) pass; then the user sets 4K CRISP in a windowed run and confirms it.",
    "note": "2026-12-06 (P203): recomp ref points at d4da66e3.",
    "origin": "User 2026-12-05 (P105): the 4K plugin is only a switch; make render scale a game setting in the Options menu, planned as a ticket first."
   },
   {
    "id": "P159",
    "order": 9,
    "phase": "Q11",
    "size": "S",
    "status": "Ready",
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
    "id": "P179",
    "order": 30,
    "phase": "Q7",
    "size": "S",
    "status": "In progress",
    "depends": [
     "P17",
     "P18",
     "P178"
    ],
    "row": "Port / PSP",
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
    "order": 29,
    "phase": "Q7",
    "size": "M",
    "status": "In progress",
    "depends": [
     "P17",
     "P18",
     "P20",
     "P21",
     "P178",
     "P157"
    ],
    "row": "Port / PSP",
    "read": [
     "docs/native-port.md \"Parity baselines\"",
     "docs/native-port.md Every mode (P157)",
     "port/tools/mode_sweep.sh",
     "try/parity_baseline"
    ],
    "title": "PSP: PPSSPP mode_sweep + P68 fight parity suite against the native wasm32 traces",
    "description": "Real-hardware bring-up and profiling split to P180. Wire Q11's state-hash and RAM-dump parity hooks (PORT_BOOT_STATE_HASH, parity.py, P158/P176) into env.txt on the PSP runner and execute P68 (2,600 flips) plus all 10 port/tools/mode_sweep.sh mode scripts (training, color_edit, option, option_then_vs, vs, vs_replay_save, replay, arcade, groove_edit, survival) in headless PPSSPP (NO_FRAME_SKIP=1), comparing Sys mode, fight nodes, Sys hash and PLW hashes against the native wasm32 traces and the P200 baselines (accounting for FCSR div.s RZ vs EE nearest div.s if any float ULP appears, as in mvc2-psp P42).",
    "done_when": "Automated PPSSPP regression script runs P68 and all 10 mode_sweep scripts end-to-end with 0 crashes/holes, holds 59.94 fps in PPSSPP, and matches reference traces (or documents any single-ULP Allegrex div.s difference).",
    "note": "2026-12-02: replaced old 3-TU slicetest reference with Q11's full-game P68 + 10-mode mode_sweep.sh parity harness; split real PSP-2000+ hardware bring-up/profiling into P180. 2026-12-06 (P203): reference is the native wasm32 run and the frozen baselines (recomp removed).",
    "category": "Testing",
    "origin": "User 2026-11-02: plan PSP target tickets for post-decomp"
   },
   {
    "id": "P180",
    "order": 31,
    "phase": "Q7",
    "size": "L",
    "status": "Backlog",
    "depends": [
     "P22",
     "P179"
    ],
    "row": "Port / PSP",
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
    "order": 32,
    "phase": "Q7",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "P16",
     "P178",
     "P22"
    ],
    "row": "Port / PSP",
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
    "order": 33,
    "phase": "Q7",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "P181"
    ],
    "row": "Port / PSP",
    "read": [
     "port/launcher/Cargo.toml",
     "port/launcher/tauri.conf.json",
     "port/README.md Build the game from your disc (P98)"
    ],
    "title": "PSP: Cross-platform Tauri EBOOT Builder app (Windows/macOS/Linux) and release CI",
    "description": "Build a cross-platform Tauri v2 + Rust desktop EBOOT Builder app under port/psp/builder/ (reusing CvS2's Tauri v2 setup from port/launcher/ and the local-build UX of ~/Sites/mvc2-psp/port/psp/builder/: zero external runtime dependencies for end users, drag-and-drop / file-picker GUI plus headless CLI mode). Bundles the copyright-clean -DCVS2_RELEASE=ON base EBOOT.PBP and cvs2-snd0 helper (0 disc bytes). Lets the user drop or select their own USA SLUS-20246 disc image (.iso, .bin/.cue, .cso/.zso, .zip), verifies SLUS_202.46 SHA-1/SHA-256, extracts XMB ICON0.PNG (144x80) and PIC1.PNG (480x272) + encodes looped SND0.AT3, and packs /SLUS_202.46 + /PS2/AFS00..03.AFS into DATA.PSAR to write a self-contained PSP/GAME/CVS2/EBOOT.PBP locally (byte-identical to psp_pack.py). Add port/psp/release/package.sh + draft.sh (macOS .app/.dmg, Windows .exe/.msi, Linux AppImage/tarball + pypack zip) and .github/workflows/psp-release.yml (tag-triggered draft GitHub release + user README installation and unsigned-binary instructions).",
    "done_when": "cargo test passes in port/psp/builder/; draft.sh / Tauri build produces working builder packages containing 0 copyrighted game data (verified by check_release_eboot.py); running the Tauri builder against the local SLUS-20246 ISO outputs CVS2/EBOOT.PBP byte-identical to psp_pack.py, and .github/workflows/psp-release.yml lints/validates cleanly.",
    "note": "2026-12-07: course-corrected from Go builder (mvc2-psp) to a cross-platform Tauri v2 + Rust EBOOT Builder app (matching port/launcher/) per user request so users build EBOOT.PBP locally from their own disc with a Tauri app.",
    "origin": "Added from mvc2-psp P51/P70-P72/P81/P127-P128 release pipeline (2026-12-02)"
   },
   {
    "id": "P145",
    "order": 28,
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
    "order": 13,
    "phase": "Q11",
    "size": "S",
    "status": "Ready",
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
    "order": 2,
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
    "order": 12,
    "phase": "Q11",
    "size": "S",
    "status": "Ready",
    "depends": [],
    "row": "Port / Game slice / build",
    "read": [
     "docs/native-port.md section 5 (Host C runtime)",
     "port/tools/wasm_libm.sh",
     "git log 4c8ab66f (P212: undeclared variadic sprintf in replay.c)"
    ],
    "title": "Native C library group: text and float formatting equal to the guest's newlib",
    "description": "The newlib stdio/string group is replaced by the host C library (Emscripten musl in the module). Log every sprintf/printf output the game builds natively over the P68 script and the mode sweep, with its call site and format, and check each format the game uses against newlib's behaviour (Shift-JIS strings, float rounding, %g/%e, field widths, padding) in a test that runs the same formats through musl and through newlib semantics; also check that every call site has the varargs prototype (P212 found one that lost arguments). Fix differences at the call site's host body. Split from P155 on 2026-12-04.",
    "done_when": "A script lists every format the game uses over the P68 script and the mode sweep; the test passes for each (or each difference is explained in docs/native-port.md); no variadic call site lacks a prototype.",
    "note": "2026-12-06 (P203): rescoped: no recomp log to compare with; native log plus a newlib-semantics test.",
    "category": "Testing",
    "origin": "P155 split (2026-12-04)"
   },
   {
    "id": "P210",
    "order": 14,
    "phase": "Q11",
    "size": "S",
    "status": "Ready",
    "depends": [],
    "row": "Port / Game slice / build",
    "read": [
     "port/tools/determinism.py",
     "port/tools/test_determinism.py",
     "docs/native-port.md \"Parity baselines\""
    ],
    "title": "determinism.py records and compares the native build",
    "description": "port/tools/determinism.py record ran only the recomp probe, and that recording side went with it in P202; only comparison is left. Give it a native record mode (the native game with PORT_BOOT_PAD and PORT_BOOT_STATE_HASH, saves from port/tests) so P27 and P63 (cross-host determinism) can run.",
    "done_when": "determinism.py record --native twice on one host compares equal over the P68 script; test_determinism.py covers the native command line; no default path names port/recomp.",
    "note": "2026-12-06 (P203): description updated: P202 already removed the probe mode.",
    "category": "Testing",
    "origin": "P201 (2026-12-06): the recomp is being removed (P202); this is a gap the audit found."
   },
   {
    "id": "P213",
    "order": 1,
    "phase": "Q11",
    "size": "S",
    "status": "In progress",
    "depends": [],
    "row": "Port / Game slice / build",
    "read": [
     "src/pl2f.c em2f_sp_move (2759)",
     "port/tools/live_args.py",
     "port/tools/wasm_fix.py"
    ],
    "title": "CPU Rolento crashes the native game: functions that return the callee's $v0 without a return statement trap",
    "description": "mode_sweep survival traps at flip 27865 (\"Unreachable instruction executed\"): em2f_special -> pl2f_sp3 -> pl2f_sp31 -> sp3_cmd_check -> em2f_sp_move. em2f_sp_move is declared s32 but only calls em2f_sp_move_jmp__1591[lever_act & 0xF]() with no return; on the PS2 the callee's $v0 passes through, clang emits unreachable once the caller uses the value. clang -Wreturn-type over the generated sources lists 83 warnings in 41 TUs (try/scratch/p154/acc/noret.log); which of them have a caller that uses the value is not checked. Rewrite the pattern in the native copy (return the last call's result), not in src/.",
    "done_when": "mode_sweep survival runs to flip 54600 with strict holes; every function in the list whose value a caller uses returns the last call's result natively or is shown harmless; a test covers the rewrite.",
    "category": "Bug",
    "origin": "P154 mode sweep (2026-12-06); the build before P154 traps at the same flip with the same trace. The last full survival run was 2026-12-02."
   },
   {
    "id": "P214",
    "order": 21,
    "phase": "Q9",
    "size": "S",
    "status": "Backlog",
    "depends": [
     "P100",
     "P199",
     "P219"
    ],
    "row": "Docs / Operating manual",
    "read": [
     "README.md",
     "tools/build_game.py",
     "docs/native-port.md section 3",
     "docs/plugins.md"
    ],
    "title": "Player guide: download, pick your ISO and play",
    "description": "README.md never mentions the native game. Write a player guide for the release: what you need (your own SLUS-20246 ISO, nothing else), download per OS and any first-open warning, picking the ISO, controls and remapping, video settings, where saves live, plugins, and how to send a trap/freeze report. Building from source goes in a short separate section; D49 is the contributor guide.",
    "done_when": "Guide linked from README.md and docs/README.md; following it alone with a P219 package on each supported OS ends in a playable game.",
    "note": "2026-12-07 (release approach A, user): rewritten: players download the app, they do not build.",
    "origin": "Backlog triage 2026-12-07 (user: order the work for a public-ready native port); no ticket covered this step."
   },
   {
    "id": "P215",
    "order": 23,
    "phase": "Q9",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "P107",
     "P214",
     "D49"
    ],
    "row": "Docs / Operating manual",
    "read": [
     "README.md (Scope and licence)",
     "LICENSE",
     "tools/check_commit.sh",
     "CONTEXT.md Hard rules"
    ],
    "title": "Go public: history audit and release checklist",
    "description": "The GitHub repository is private. Decided (user 2026-12-07): release prebuilt apps without disc data (approach A, as mvc2-psp), which publishes the reconstructed game code in compiled form; the rights position is in README.md Scope and licence. (1) Audit the full git history and tracked files for disc-derived bytes, secrets and personal paths or data, and check third-party licences. (2) Report findings; any history rewrite needs the user's approval. (3) Run P218 on the final packages. (4) The user makes the repository public and publishes the draft release.",
    "done_when": "The audit of every reachable commit is clean or each finding is resolved with the user; the final packages pass P218; the user has made the repository public and published the release.",
    "note": "2026-12-07 (release approach A, user): distribution decision made.",
    "origin": "Backlog triage 2026-12-07 (user: order the work for a public-ready native port); no ticket covered this step."
   },
   {
    "id": "P216",
    "order": 4,
    "phase": "Q9",
    "size": "M",
    "status": "Ready",
    "depends": [],
    "row": "Port / Game slice / build",
    "read": [
     "port/tools/guest_image.py",
     "port/tools/wasm_link.py",
     "port/psp/tools/psp_build.py (emit_bss_guest_image_s, emit_psp_guest_fixups)",
     "port/shims/host_iso.c (port_elf_read)"
    ],
    "title": "Native game holds no disc data: load the data image from the ISO at start",
    "description": "The desktop build bakes the ELF's data block (guest_image.py, from 0x37C780) into the wasm module, so the binary is disc-derived. Do as the PSP build does: leave the block zero in the module, read it from SLUS_202.46 in the player's checked ISO before main, then apply the function-pointer and moved-data fixups from generated address lists. Keep the PS2 addresses (P152). Look for any other disc data the build embeds (data_init.py and generated tables).",
    "done_when": "The wasm module and the native executable contain no block read from the disc at build time; the game starts from an ISO alone and from a disc folder; a missing or wrong disc gives the P206 message; make -C port test, playertest, savetest, strict paritytest and parityfight pass; start-up time before and after recorded.",
    "origin": "User 2026-12-07: the Tauri app plus the player's ISO must be all a player needs; approach A (prebuilt game without disc data, data read from the ISO), as released for mvc2-psp."
   },
   {
    "id": "P217",
    "order": 5,
    "phase": "Q9",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "P216"
    ],
    "row": "Port / Game slice / build",
    "read": [
     "port/tools/guest_image.py relocations()",
     "port/tools/wasm_boot.sh",
     "port/tools/hole_report.py",
     "tools/build_game.py",
     "config/symbol_addrs.txt"
    ],
    "title": "Build the native game without the disc or the MW compiler",
    "description": "The native build reads the matching build (relinked with --emit-relocs, and its map) to learn which data words are pointers, so it needs the disc, splat, MWCC and wibo. Generate that knowledge once on a machine with the matching build into a tracked file of addresses and symbol names only (like config/symbol_addrs.txt, no data words), with a check that it is current when a matching build exists. Find and replace every other read of build/, asm/ and disc/ in the native build.",
    "done_when": "A clean checkout with no disc/, asm/, build/ or tools/compilers/ builds the native game; its module is identical to one built beside the matching build; the tracked file holds no disc bytes and tools/check_commit.sh accepts it; a test covers staleness.",
    "origin": "User 2026-12-07: the Tauri app plus the player's ISO must be all a player needs; approach A (prebuilt game without disc data, data read from the ISO), as released for mvc2-psp."
   },
   {
    "id": "P218",
    "order": 6,
    "phase": "Q9",
    "size": "S",
    "status": "Backlog",
    "depends": [
     "P216"
    ],
    "row": "Port / Game slice / build",
    "read": [
     "~/Sites/mvc2-psp/port/psp/tools/check_release_eboot.py",
     "port/tools/guest_image.py",
     "P181"
    ],
    "title": "Release check: no disc data in the shipped files",
    "description": "A tool that compares every file of a release package, unpacked, with the user's disc (ELF data segments and AFS contents) and reports byte runs in common above a set length. mvc2-psp's check only tests that the EBOOT sections are empty. Strings and tables written in src/ will show up: list them and let the user decide the allowed ones. The scan needs the disc, so it runs locally before publishing; a part without the disc (data block is zero, no disc file names packed) runs in CI. Usable for the PSP base EBOOT (P181) too.",
    "done_when": "The check passes on the P216 game and fails on a pre-P216 one; matches from src/ are listed and the user's decision on them is recorded; a test uses synthetic data.",
    "origin": "User 2026-12-07: the Tauri app plus the player's ISO must be all a player needs; approach A (prebuilt game without disc data, data read from the ISO), as released for mvc2-psp."
   },
   {
    "id": "P219",
    "order": 20,
    "phase": "Q9",
    "size": "L",
    "status": "Backlog",
    "depends": [
     "P217",
     "P218",
     "P103",
     "P146"
    ],
    "row": "Port / Game slice / build",
    "read": [
     "~/Sites/mvc2-psp/.github/workflows/psp-release.yml",
     "~/Sites/mvc2-psp/port/psp/release/package.sh",
     "port/tools/make_app.sh",
     ".github/workflows/port-ci.yml"
    ],
    "title": "Release packages for macOS, Windows and Linux, built in CI as a draft",
    "description": "Package the launcher, the game (P216) and SDL3 for macOS, Windows x86-64 and Linux x86-64, built on GitHub runners without a disc (P217) and attached to a draft release on a tag, as mvc2-psp does. Include licences and checksums. Replace make_app.sh's not-for-distribution text for this build. Ask the user whether to sign and notarise (needs a paid Apple developer account, and a certificate on Windows) or ship unsigned with instructions as mvc2-psp did. Publishing is the user's step.",
    "done_when": "A tag makes a draft with all three packages; each passes P218; on a machine with no developer tools each package opens, accepts the user's ISO and plays; the signing decision is recorded.",
    "origin": "User 2026-12-07: the Tauri app plus the player's ISO must be all a player needs; approach A (prebuilt game without disc data, data read from the ISO), as released for mvc2-psp."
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
   "P13",
   "P130",
   "P132",
   "P134",
   "P136",
   "P137",
   "P139",
   "P14",
   "P140",
   "P141",
   "P142",
   "P143",
   "P144",
   "P147",
   "P149",
   "P15",
   "P151",
   "P152",
   "P153",
   "P154",
   "P155",
   "P156",
   "P157",
   "P158",
   "P16",
   "P160",
   "P161",
   "P162",
   "P164",
   "P165",
   "P166",
   "P167",
   "P168",
   "P169",
   "P17",
   "P170",
   "P171",
   "P172",
   "P173",
   "P174",
   "P175",
   "P176",
   "P177",
   "P178",
   "P18",
   "P184",
   "P185",
   "P186",
   "P187",
   "P188",
   "P189",
   "P19",
   "P190",
   "P193",
   "P195",
   "P196",
   "P197",
   "P20",
   "P200",
   "P201",
   "P202",
   "P203",
   "P204",
   "P205",
   "P206",
   "P207",
   "P208",
   "P209",
   "P21",
   "P211",
   "P212",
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
