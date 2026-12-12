// Active backlog. Models: read this file; completed_ids resolves Done dependencies without archive reads.
// Complete a ticket here, then run: node tools/backlog.mjs sync
(window.BACKLOGS ||= {})["port"] = {
 "name": "Port",
 "data": {
  "title": "Port backlog",
  "updated": "2026-12-10",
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
    "id": "P232",
    "order": 99,
    "phase": "Q9",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "P219"
    ],
    "row": "Port / Game slice / build",
    "read": [
     "port/tools/make_package.sh",
     "docs/native-port.md",
     "port/launcher/"
    ],
    "title": "Steam Deck install: one step to a game in the Steam library",
    "description": "On a Steam Deck today the player switches to Desktop Mode, unpacks the Linux package, starts game/cvs2-game --disc from Konsole (the launcher needs WebKitGTK 4.1, which SteamOS lacks and its read-only system makes hard to add) and adds the game to Steam as a non-Steam game by hand. Launched from Konsole, Steam's desktop layout sends keys instead of a gamepad (B and Menu = Escape, d-pad = player 2's arrow keys); added to Steam with the Gamepad layout, controls, EXIT GAME and widescreen work (user, 2026-12-09, P231). Wanted: an install that ends with the game in the Steam library and plays from Game Mode with the gamepad, choosing the ISO without the WebKitGTK launcher.",
    "done_when": "On a Steam Deck a player goes from the downloaded package to the game in the Steam library, playable from Game Mode with the Deck's controls as a gamepad and their own ISO, without a terminal command or installing system packages; the steps are written in the player guide (P214).",
    "origin": "User 2026-12-09, after the first Steam Deck run: adding the game as a non-Steam game fixed the controls; 'not an ideal install workflow but it will do for now'. File it, don't work on it yet."
   },
   {
    "id": "P100",
    "order": 7,
    "phase": "Q9",
    "size": "M",
    "status": "In progress",
    "depends": [
     "P190"
    ],
    "row": "Port / Game slice / build",
    "read": [
     "port/shims/host_pad.c",
     "port/tools/wasm_host_hal.c",
     "git show 0069085d:port/recomp/README.md \"Live input (P06)\""
    ],
    "title": "Controller and keyboard input: gamepads, six-button layout, remapping, hot-plug",
    "description": "Native program (user 2026-12-04: new features native only). After P190's basic keyboard and gamepad input: SDL gamepads (Xbox, PlayStation, Switch Pro, arcade sticks via the SDL mapping DB) with hot-plug and port reassignment, a default six-button layout (LP/MP/HP/LK/MK/HK on face and shoulder buttons as the PS2 default does, address of the game's button config required), keyboard bindings for both players, per-player remapping stored in the native settings file (P160), and analog stick as d-pad. P201 (2026-12-06): also the input=both|keyboard|gamepad choice the recomp kept in game.ini (natively only the PORT_INPUT variable today); the recomp's audio=on|off key is dropped.",
    "done_when": "In the native program, two different gamepads and a keyboard drive P1/P2 in menus and a fight with every button verified, a remap survives relaunch, unplug/replug mid-match resumes input, and scripted pad replays (paritytest, fdtest) are unchanged.",
    "note": "2026-12-04: rescoped from the recomp player to the native program (was depends P96). 2026-12-06 (P203): recomp ref points at 0069085d. 2026-12-07 (f3da58c2, night swarm): code done; game.ini input=, p1_/p2_ pad_ and key_ bindings, p1_/p2_gamepad, hot-plug, gamecontrollerdb.txt, default P2 keys (docs/native-port.md \"Controllers and keyboard\"). SDL virtual-pad tests, playertest, paritytest, parityfight, fdtest and padrecordtest pass. Left: the user's check with two real gamepads (every button in menus and a fight, unplug/replug mid-match, a remap kept over a relaunch), and the user's answers: a remapping screen (launcher or Options)?, P2 keys on by default?, a tidier P1 six-button keyboard layout?, should an unplug pause the match? 2026-12-08 (user: build it in the launcher, keys for P1 and P2): launcher 'Keyboard controls' page; default keys P1 WASD + UIO/JKL, P2 arrows + keypad; lplk/mpmk/hphk actions; opposite directions cancel. Remapping screen, P2 keys and P1 layout answered. Not done: attack keys unaffected by the game's Button Config (menus read the raw pad word). 2026-12-09 (user): launcher tabs Play, Plugins, Controls; controls named by PS2 button with the default move; gamepad binding (cvs2-game --pads reads the presses; tested with SDL virtual pads and a stand-in, no real gamepad yet). Left: the user's check with two real gamepads, and should an unplug pause the match?"
   },
   {
    "id": "P103",
    "order": 17,
    "phase": "Q9",
    "size": "M",
    "status": "In progress",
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
    "note": "2026-12-04: rescoped from the recomp game to the native program (was depends P98). 2026-12-07 (backlog triage): took over P61. 2026-12-07 (release approach A, user): waits for P216 and P217, so Windows and Linux builds need no disc data, MW compiler or wibo. 2026-12-07 (opus-5.5): Linux x86-64 GCC and Clang builds run P68 with state hashes, sound PCM and title and fight frames equal to macOS, also through Vulkan on Mesa lavapipe (Debian container under Rosetta). Windows host layer (wasm_host_win.c) written, GPU backend Vulkan with tracked SPIR-V, no DXIL; CI jobs game-linux and game-windows pass (run 47930256717): on Windows the host layer test passes and the full game builds, starts and reports a missing disc. The user has only ARM machines and accepts emulation for x86-64 (2026-12-07), so this no longer waits for a real x86 PC. Open: a fight on Windows (P68 hashes, sound, pad, title and fight frames; a Windows 11 ARM VM could run it), and a gamepad on Linux. 2026-12-08 (P146): on Linux a live fight ran from the launcher with sound and keyboard. docs/native-port.md \"Linux and Windows\"."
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
    "note": "2026-11-09 PAUSED (user), 03522b2d: sync rule = k flips after Sys[1..3] first equals a,b,c (title 1,1,0 at recomp flip 568). Recomp side done and deterministic: CVS2_PROBE_PNG_AFTER=1,1,0:46,150,400 (two runs byte-identical). PCSX2 side: tools/pcsx2_frames.py --sys 1,1,0 --k 46 (conditional flFlip breakpoints; ~8 min to the title under the debugger), then PCSX2 F8 with ScreenshotSize = 2 (internal res, aspect uncorrected; restore to 0 after). Boot differs: the PCSX2 memory card has no CvS2 system file, so the game waits at a create-system-file prompt (answer NO with Cross = K; needs PCSX2 in front, background keys are ignored) while the recomp mc0 autoloads its file (options may differ). PCSX2 applies 1 built-in game patch (EnablePatches; widescreen/no-interlace off). No PCSX2 frame captured yet: both PCSX2 sessions shut down after 10-14 min before the screenshot. Next: capture title k=46/150/400 on PCSX2 (try k-1 too), then menu/char select with pad input on both sides, diff report. 2026-12-06 (P203): rescoped from recomp frames to the native game (P03 dependency dropped: it was the recomp side). The PCSX2 capture steps above still apply. 2026-12-07 (backlog triage): moved from the recomp phase to Accuracy; still paused by the user.",
    "category": "Testing"
   },
   {
    "id": "P146",
    "order": 18,
    "phase": "Q9",
    "size": "M",
    "status": "In progress",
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
    "note": "2026-12-04: launches the native program instead of the recomp player; needs P154 for render plugins at the HAL. 2026-12-05: built in P105 (port/launcher, the front of CvS2.app): disc, import from zip/folder with the game's manifest checks, enable/disable/remove, conflicts, Play; fixture tests in make -C port launchertest. Left for this ticket: the 4K render plugin applied natively (P198 texture packs and P199 render settings, dependencies in place of P154; the launcher marks render and texture-pack plugins as not applied natively yet) and a Linux or Windows build. 2026-12-07 (backlog triage): rescoped to what only this ticket covers. The HD texture pack through the launcher is in P198's done_when and the retired render plugin refusal in P199's, so those dependencies are dropped and the launcher no longer waits for HD work. 2026-12-07 (release approach A, user): the launcher is all the player installs: it ships with the game inside (P216) and never asks for a compiler or other tool. 2026-12-08 (opus-5.5): launcher ported, make_package.sh packages it with the game on both, sdl3_linux.sh builds the SDL3 to ship. launchertest passes on Windows and Linux in CI (run 47942619226), where the packaged game starts and the window opens. Linux x86-64 under Rosetta: the launcher accepts the real disc and Play reaches a fight with sound and keyboard. Open: the launcher with the real disc on Windows (with P103, a Windows 11 ARM VM). For P219: the launcher footer still says not to share the app.",
    "origin": "User 2026-11-27: wrapper app for plugin install/remove/activate before launch, cross-platform, Tauri."
   },
   {
    "id": "P150",
    "order": 26,
    "phase": "Q11",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "P130"
    ],
    "row": "Match / Matching / automatch",
    "read": [
     "docs/native-port.md section 2 (Signature adapters) and \"Parity baselines\" (Adapters on the path)",
     "port/tools/wasm_link.py",
     "port/tools/adapter_scan.py",
     "port/tools/parity.py (adapters)",
     "docs/matching/readability.md"
    ],
    "title": "Audit the signature adapters that fill in 0 for an argument or result",
    "description": "Where a caller and a definition disagree, port/tools/wasm_link.py generates an adapter (port/build/game/wasm/adapters.txt) that passes 0 for a missing argument or returns 0 for a missing result, where the PS2 used whatever the register held. Of the 759 adapters in the 2026-12-08 build, 584 return 0 and 52 pass 0 (23 do both, so 613 to check; text count). Most are harmless: the caller drops the result or the callee ignores the argument. P158 reviewed the 92 adapters called on the title path; P211 (Kim's jump ran on address 0) shows what a missed one does. Check the rest: for each, does a caller use the result, or does the callee read the argument? Where one does, read the original instructions and fix the prototype, call or return in src/, keeping the build byte-identical. If no byte-identical source form exists, fix it in live_args.py or wasm_fix.py and say why. Fixes outside src/ also need the Port / Game slice row.",
    "done_when": "Every adapter in adapters.txt that passes or returns 0 is listed as harmless (result unused or argument unread) or fixed, with the PS2 address for each fix; a check fails the build or a test when a new unreviewed one appears; ninja stays byte-identical and make -C port paritytest passes.",
    "note": "2026-12-08 (user): rescoped from \"ILP32-clean source: every TU compiles for wasm32 with agreeing prototypes\" (size L). Dropped: removing every wasm_fix.py edit and all adapters, and building without EMULATE_FUNCTION_POINTER_CASTS. The workarounds run all modes equal to the baselines, and the plugin rule hooks (port/shims/host_rules.c) now rely on the cast emulation. Prototype and pointer cleanup can come with readability edits to src/. Where docs/native-port.md names P150 as the source fix for those workarounds, they now stay. 2026-12-02 (D46 pilot on efct_286EF0.c): void* -> PLW*, pls24_set s32 -> PLW* return, full ANSI prototypes, and passing explicit wk to Push_work(wk)/ef_char_move(wk) where $a0 already holds wk are all 0-diff byte-identical in MWCC and directly eliminate live_args.py/wasm_fix.py workarounds. Keep s8/u8 signedness unchanged (s8->u8 changed lb to lbu, 20 diff lines) and keep V3f/V4f struct copies intact (field-by-field broke 221 diff lines). See docs/matching/readability.md.",
    "origin": "P130 native source port plan (2026-11-27)"
   },
   {
    "id": "P227",
    "order": 95,
    "phase": "Q7",
    "size": "S",
    "status": "Ready",
    "depends": [
     "P180"
    ],
    "row": "Port / PSP",
    "read": [
     "port/psp/README.md"
    ],
    "title": "PSP: link gu2dtest and claytest again; one frame of wrong depth range on a 3D scene cut",
    "description": "Two leftovers from P180. (1) port/psp/tests gu2dtest and claytest do not link: psp_gu_tex_map_mode and psp_gu_2d_zfar are missing from their sources. (2) A cut to a nearer 3D scene can show one frame with a wrong depth range.",
    "done_when": "Both tests link and run in PPSSPP or on the PSP; a scene cut to a nearer 3D scene draws its first frame with the right depth range, or the note says why it stays.",
    "origin": "Split from P180 when it closed (2026-12-08)"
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
    "id": "P229",
    "order": 24,
    "phase": "Q9",
    "size": "XS",
    "status": "Backlog",
    "depends": [
     "P219"
    ],
    "row": "Docs / Operating manual",
    "read": [
     "docs/site/index.html",
     ".github/workflows/pages.yml",
     ".github/workflows/psp-release.yml"
    ],
    "title": "Project page: real download links for Windows, Linux, macOS and PSP",
    "description": "docs/site/index.html (the github.io page) has four download buttons with href=\"#\" and data-placeholder=windows|linux|macos|psp. Point each at its release asset (desktop packages from P219, the PSP EBOOT package from psp-release.yml), drop the 'links are placeholders' line, and update each card's status tag (Windows says Preview until a fight is played there, P103). Refresh the progress figures from README.md while there.",
    "done_when": "No data-placeholder or href=\"#\" left in docs/site/index.html; each button downloads its package from the published release; the pages workflow has deployed the page (running it is the user's step).",
    "origin": "User 2026-12-09, when the project page was added with placeholder links."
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
    "note": "2026-12-07 (release approach A, user): distribution decision made. 2026-12-09 (steps 1-2, audit; opus-5.5): GitHub holds only main (no PR refs, no other branches); every blob reachable from main (7,053 commits, 23,351 blobs, 2,823 paths) was scanned. Clean: no disc-type paths ever (.s/.bin/.elf/.iso/asm/disc/assets); only 9 binary blobs in history (8 PNGs, one PCSX2 gzip index of the compiler tarball, header and zeros, removed 2026-11-06), and release_check.py finds 0 runs of 24+ bytes against the disc in them; no hex dumps (long hex strings are SHA-256 hashes); no large numeric arrays in tracked C; no keys or tokens (AWS, GitHub, Anthropic, OpenAI, Slack, Google, private keys) in blobs or messages; every commit identity is a noreply address. For the user: (a) docs/images/app-icon.png (the app and PSP builder icon) is drawn art of Ryu and Chun-Li, Capcom's characters, and docs/images/port-architecture-flowchart.png carries the official CvS2 logo, PlayStation, PSP and Apple logos and character art (and shows the removed recomp): keep, replace or drop; the history copies stay unless history is rewritten. (b) docs/images/ux-ui-mockups/*.png show SONY, DTL-T10000 and Tektronix names and carry content-credential metadata. (c) /Users/mrbrainz appears in 913 blob versions (HISTORY, agents, docs): the GitHub name already; docs/hd-pipeline.md names two LAN addresses (192.168.4.x). (d) LICENSE does not list tools/libmatch/libgcc/*.patch (gcc 2.95.2 fp-bit and newlib: GPL/their licences) or tools/framedata_wiki.tsv (100 rows copied from the SuperCombo wiki; its licence not checked); the debugserver patch has MIT parts from PS2Recomp Debug Bridge. (e) Local only, never pushed: refs/original/refs/heads/main (pre-rewrite history of 2026-10-25, with 4 .s/.bin/.elf paths) and refs/codex/* checkpoints: delete before any mirror push. (f) CI artifacts (CvS2-linux/windows, psp-packages, all after P216) go public with the repository; the desktop ones expire 2026-12-15/16. No history rewrite needed for disc data. Open: user decisions (a)-(d); steps 3-4 after P107 and P214. Scripts: try/scratch/p215/. 2026-12-09 (user decisions): app icon, mockups, framedata_names.json and the wiki values quoted in chardata.md stay; the flowchart and the SuperCombo table were removed from the tree and from every commit (git-filter-repo; ids remapped in docs; force-pushed, main 62a5e6aa); GCC/newlib patches carry their licence notices and LICENSE excludes the reconstructed library C; local refs/original and refs/codex deleted; try/ scripts, port/READINESS.md and the p103 worktree removed. Left: GitHub still serves the old commits by id (e.g. 47b69893) until GitHub Support purges unreferenced objects (or the repository is recreated): the user's step, before going public. Steps 3-4 after P107 and P214.",
    "origin": "Backlog triage 2026-12-07 (user: order the work for a public-ready native port); no ticket covered this step."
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
    "note": "2026-12-09 (v0.1 draft, by hand): CI's macOS runners were unavailable (Port CI and psp-release), so the user had the release assembled locally: Linux and Windows packages and the wasm module from Port CI run 48383238952 (eb6fb2fc), the Mac app built here from that module with SDL3 3.4.20, game and launcher for macOS 12+ arm64 (make_app.sh RELEASE=1, 0a58a39c; Homebrew SDL3 needs macOS 27.2), the PSP release EBOOT and five builder packages here with snd0 for windows/linux-x64/linux-arm64 from psp-release run 48370870879. Unsigned (user's choice), LICENSE.txt and first-launch README in each desktop package, one SHA256SUMS. Full release_check passes on all eight after the user accepted 45 chance-match places (e75f1358). Draft release v0.1 (tag target e75f1358) holds them; publishing is the user's step. Still open here: a tag-driven CI draft (macOS runner availability), Intel Mac, the playable-on-clean-machine check. 2026-12-07 (P217): hole_stubs.py asks the host's C library which names exist, so the wasm module may differ between macOS and Linux: build the module once for all packages, or pin that list. 2026-12-07 (P191 build eecc644b): release_check flags 5 runs outside release_allow.txt, as chance matches move with each link: '.ico' + zeros (280) and 24 bytes in the launcher, 24 in SDL3, and the name flPS2GetTextureInfoFromContext (30, twice). Before packaging, have the tool judge short non-zero content and function names by rule, with the user's OK, instead of by address. 2026-12-07 (P146, Linux x86-64 package): 11 more runs of 25-37 bytes, 6 in cvs2-game (two mostly zeros with 1.0f, pio2_2, two of zeros with a few bytes, flPS2GetTextureInfoFromContext) and 5 in libSDL3.so.0 (zeros with small values, digits). The user accepts these at release (2026-12-07): add them to release_allow.txt for the release build, not before. Anything of another kind still needs the user's yes.",
    "origin": "User 2026-12-07: the Tauri app plus the player's ISO must be all a player needs; approach A (prebuilt game without disc data, data read from the ISO), as released for mvc2-psp."
   },
   {
    "id": "P222",
    "order": 90,
    "phase": "Q11",
    "size": "XS",
    "status": "Backlog",
    "depends": [
     "P194"
    ],
    "row": "Port / Game slice / build",
    "read": [
     "port/shims/host_time.c",
     "port/shims/host_impl.c flMISCGetMicroSecond"
    ],
    "title": "Attract demo clock: frames or real time by default (user decides)",
    "description": "Retail times the attract demo by frames (acr_timer 0x3F259C, 16,667 us a vsync); the native game uses the host clock, so slow frames shorten scenes in flips but should keep them in time with the music. Ask the user which is the default.",
    "done_when": "The user's choice is recorded and is the default behaviour.",
    "origin": "P194 (2026-12-07, night swarm)"
   },
   {
    "id": "P226",
    "order": 94,
    "phase": "Q7",
    "size": "M",
    "status": "In progress",
    "depends": [
     "P178"
    ],
    "row": "Port / PSP",
    "read": [
     "port/psp/host/psp_save.h",
     "port/psp/host/psp_saveui.h",
     "port/shims/host_file.c"
    ],
    "title": "PSP: Native sceUtilitySavedata saving and Options 'Reset save data'",
    "description": "Wire psp_save.c / psp_saveui.c (P178) into the live PSP runtime so saves use ms0:/PSP/SAVEDATA/CVS2PSP00{SYS,RD0..RD9}/ via sceUtilitySavedata (matching mvc2-psp) instead of the desktop save/ directory in ms0:/PSP/GAME/CVS2/. Include silent boot autoload, autosave, replay slot load/save/delete dialogs, and a 'Reset save data' option in the Options menu (as in the native PC port).",
    "done_when": "Live PSP EBOOT loads and saves system data and replays to ms0:/PSP/SAVEDATA/CVS2PSP00* with no GAME/CVS2/save/ folder created, 'Reset save data' in Options clears saved data cleanly, and psp_parity.sh + savetest pass.",
    "note": "2026-12-08 (b6c7bea4): saves go through sceUtilitySavedata; works in PPSSPP. Strict psp_parity 10 of 12: arcade and groove_edit have 16 differences each, the same as the 7 December runs. Left: the real PSP (import of the old saves, autosave, sleep/wake and HOME exit during a save, replays, RESET SAVE DATA).",
    "category": "PSP",
    "origin": "User request (2026-12-07)"
   },
   {
    "id": "P234",
    "order": 100,
    "phase": "Q7",
    "size": "M",
    "status": "In progress",
    "depends": [],
    "row": "Port / PSP",
    "read": [
     "port/psp/README.md",
     "port/psp/host/psp_memprofile.c",
     "port/psp/host/psp_heapmap.c"
    ],
    "title": "PSP-1000: model profile, per-feature switches, heap map and right-sized heaps",
    "description": "Groundwork for every PSP-1000 ticket (P233, P235-P241). psp_memprofile.c only labels a PSP-1000 'psp1000-unsupported' (boot largest block < 32 MB); the fight needs 21.6 MB of malloc against ~15.7 MB free on a 1000 (README 'Why PSP-1000 is Unsupported'). (1) A real psp1000 profile picked at boot; the 2000+ profile runs the current code unchanged. (2) One switch per alternative, each forceable in env.txt, plus a heap cap that limits a 2000+ to the 1000's user heap, so a PSP-2003 can run the 1000 configuration for A/B. (3) The degradation check used before any alternative becomes the 2000+ path: on the 2003, nine-stage VS sweep and Survival London late frames per 300, load times, audio underruns, sleep/wake, autosave and the save dialog, and SHOT_AT pictures, each equal or better. (4) Build with -DCVS2_PSP_HEAPMAP=ON and name what holds the 9.7 MB of flFMS already in use at the title (UNVERIFIED which files; record the callers and files) and the 5.6 MB of handles. (5) Right-size flFMS (12 MB reserved, 9.8 MB peak) and TmpBuff for the 1000 profile.",
    "done_when": "2000+ boot, P68 and psp_parity results unchanged with the switches off; the 1000 profile is chosen on a PSP-1000 and can be forced on the 2003 with the heap cap; the A/B check is written down in port/psp/README.md and runs from one command or env.txt set; the flFMS and handle contents are listed by file with sizes in the README; the 1000 profile's flFMS size is set from the measured peak with a stated margin.",
    "category": "PSP",
    "origin": "User request (2026-12-10): PSP-1000 support, ideas 1-9"
   },
   {
    "id": "P233",
    "order": 101,
    "phase": "Q7",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "P234"
    ],
    "row": "Port / PSP",
    "read": [
     "port/psp/README.md",
     "port/psp/host/psp_power.c",
     "port/psp/host/psp_save.c",
     "port/psp/host/psp_memprofile.c"
    ],
    "title": "PSP-1000: use the 4 MB volatile partition for rebuildable data",
    "description": "The PSP has a 4 MB 'volatile' partition at 0x08400000 that sceKernelVolatileMemLock gives a user-mode program (PSPSDK; used by DaedalusX64, AGS, xash3d-fwgs per PPSSPP PR 16052). Measured on a PSP-3000 (6.6.1, nakagawa-recomp PR 1153): a second Lock blocks (no nesting), TryLock while held returns 0x802b0200, any thread's Unlock releases it. UNVERIFIED: the PPSSPP author says sleep/hibernate waits for it to be unlocked, so the contents should be taken as lost across sleep; unknown whether the savedata, message or OSK dialogs use it on a 1000. First, on the user's PSP-1000 (and the 2003): a probe that holds the lock through sleep/wake and through a sceUtilitySavedata save and a message dialog, and records what happens and whether the contents survive. Then: one owner module takes the lock once and runs a pool in it; only data that can be rebuilt goes there (textures, clay, sprite/sound caches, reloaded from the ISO as after a dialog today); the power callback (psp_power.c) and the dialog paths release it before sleep or a dialog and relock and rebuild after; game state and flFMS never go there. Policy (user, 2026-12-10): the PSP-2000+ path stays as it is. This is a PSP-1000 alternative behind its own switch (P234); it becomes the 2000+ path too only if an A/B on the PSP-2003 shows no degradation (P234's check).",
    "done_when": "Probe results for sleep/wake and dialogs on the PSP-1000 written in port/psp/README.md; with the pool on, a PSP-1000 (or the 2003 under P234's heap cap) plays the P68 fight and Survival London with sleep/wake mid-fight, an autosave and HOME -> Exit working and no bad picture after resume; the README RAM table shows the pool's use.",
    "category": "PSP",
    "origin": "User request (2026-12-10): PSP-1000 support, ideas 1-9"
   },
   {
    "id": "P235",
    "order": 102,
    "phase": "Q7",
    "size": "S",
    "status": "Backlog",
    "depends": [
     "P234"
    ],
    "row": "Port / PSP",
    "read": [
     "port/psp/README.md",
     "port/psp/host/psp_main.c",
     "port/psp/host/psp_platform.c"
    ],
    "title": "PSP-1000: unload system modules the game never uses",
    "description": "Find which firmware modules are loaded with the EBOOT that CvS2 never calls (network, Wi-Fi, USB, browser, others: list them from the module list at boot, UNVERIFIED which are present) and stop or unload them on the 1000 profile to get kernel or user memory back (expected 0.5-1 MB, UNVERIFIED). Check that save dialogs, sleep/wake and HOME -> Exit still work with them gone. Policy (user, 2026-12-10): the PSP-2000+ path stays as it is. This is a PSP-1000 alternative behind its own switch (P234); it becomes the 2000+ path too only if an A/B on the PSP-2003 shows no degradation (P234's check).",
    "done_when": "The modules unloaded and the memory gained, measured on the PSP-1000, are in port/psp/README.md; boot, a fight, an autosave, sleep/wake and HOME -> Exit work on the PSP-1000 with them unloaded.",
    "category": "PSP",
    "origin": "User request (2026-12-10): PSP-1000 support, ideas 1-9"
   },
   {
    "id": "P236",
    "order": 103,
    "phase": "Q7",
    "size": "L",
    "status": "Backlog",
    "depends": [
     "P234"
    ],
    "row": "Port / PSP",
    "read": [
     "port/psp/pack/psp_pack.py",
     "port/psp/host/psp_ss.c",
     "port/psp/README.md"
    ],
    "title": "PSP-1000: character sprites shrunk at pack time",
    "description": "The PSP shows the 448-line game on 272 lines (~60% scale), so full-size character sprites are mostly wasted. psp_pack.py (which already reads the player's disc) writes a second, shrunk copy of the character sprite data (about 0.6x, palette-aware so 4-bit and 8-bit sprites keep their palettes) into the packed data; the 1000 profile loads it and psp_ss.c stretches the texture coordinates back. Hitboxes and game logic do not change (they never read pixels). HUD, fonts and menus stay full size. No disc bytes in the EBOOT (release rule): the shrunk copy is built from the player's disc on their machine. Policy (user, 2026-12-10): the PSP-2000+ path stays as it is. This is a PSP-1000 alternative behind its own switch (P234); it becomes the 2000+ path too only if an A/B on the PSP-2003 shows no degradation (P234's check).",
    "done_when": "On the 1000 profile character sprite memory is measured and reduced (number in the README); the fight looks right on the PSP-1000 (SHOT_AT pictures compared with the 2000+ path, differences only in sprite sharpness); check_release_eboot.py passes; the 2000+ path is unchanged.",
    "category": "PSP",
    "origin": "User request (2026-12-10): PSP-1000 support, ideas 1-9"
   },
   {
    "id": "P237",
    "order": 104,
    "phase": "Q7",
    "size": "L",
    "status": "Backlog",
    "depends": [
     "P234"
    ],
    "row": "Port / PSP",
    "read": [
     "port/psp/README.md",
     "port/psp/host/psp_clay.c",
     "port/psp/pack/psp_pack.py"
    ],
    "title": "PSP-1000: flat stages instead of the 3D stages",
    "description": "The 3D stages cost the 1.3 MB clay peak plus their textures, and ~5 ms of CPU a frame (flExecuteClay). For the 1000 profile, draw each stage from pre-made layers instead: a few parallax layers per stage (or a short looping video decoded by the Media Engine) made from the player's own disc. Open question for the ticket: how the layers are made on the player's machine without shipping disc data, given psp_pack.py is Python and the stages are drawn by the game (e.g. the desktop CvS2.app renders them during packing, or a capture mode in the native build). Animated parts and camera movement must still read right. Policy (user, 2026-12-10): the PSP-2000+ path stays as it is. This is a PSP-1000 alternative behind its own switch (P234); it becomes the 2000+ path too only if an A/B on the PSP-2003 shows no degradation (P234's check).",
    "done_when": "All nine stages draw as flat stages on the PSP-1000 with no clay allocated; memory saved and frame times in the README; SHOT_AT pictures of each stage looked at by the user; check_release_eboot.py passes; the 2000+ path is unchanged.",
    "category": "PSP",
    "origin": "User request (2026-12-10): PSP-1000 support, ideas 1-9"
   },
   {
    "id": "P238",
    "order": 105,
    "phase": "Q7",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "P234"
    ],
    "row": "Port / PSP",
    "read": [
     "port/psp/README.md",
     "port/psp/host/psp_gu_2d.c",
     "port/psp/host/psp_ss.c"
    ],
    "title": "PSP-1000: 16-bit colour and data in spare video memory",
    "description": "The 16-bit colour mode (COLOR16=1) already runs fights at ~65 fps and leaves ~976 KB of EDRAM for the texture cache (README). On the 1000 profile, use 16-bit framebuffers and move palettes, the HUD atlas or other fixed GPU data from main RAM into the spare video memory. 32-bit colour stays the 2000+ path (P180 picture); this is expected to stay 1000-only. Policy (user, 2026-12-10): the PSP-2000+ path stays as it is. This is a PSP-1000 alternative behind its own switch (P234); it becomes the 2000+ path too only if an A/B on the PSP-2003 shows no degradation (P234's check).",
    "done_when": "With the 1000 profile main RAM saved is measured (README); fights on the PSP-1000 run at 60 fps with no texture or palette faults; the 2000+ path is unchanged.",
    "category": "PSP",
    "origin": "User request (2026-12-10): PSP-1000 support, ideas 1-9"
   },
   {
    "id": "P239",
    "order": 106,
    "phase": "Q7",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "P234"
    ],
    "row": "Port / PSP",
    "read": [
     "port/psp/README.md",
     "docs/mechanics.md",
     "port/psp/host/psp_adx_stream.c"
    ],
    "title": "PSP-1000: keep only the fighters on screen loaded, load the next during the KO",
    "description": "A 3v3 fight may keep all six characters' data resident (UNVERIFIED: find how and when the game loads team members and ratio characters; give addresses). On the 1000 profile, keep the two fighters on screen and load the next one on the background loader thread from the KO and win pose, from the UMD or Memory Stick. No pause may be added between rounds; if the load can't finish in time, say so in the ticket note before going further. Policy (user, 2026-12-10): the PSP-2000+ path stays as it is. This is a PSP-1000 alternative behind its own switch (P234); it becomes the 2000+ path too only if an A/B on the PSP-2003 shows no degradation (P234's check).",
    "done_when": "How team members are loaded is written up with addresses; on the PSP-1000 3v3 VS and arcade fights play through with only two characters resident, no added pause between rounds (time measured from KO to next round on both profiles) and the memory saved in the README.",
    "category": "PSP",
    "origin": "User request (2026-12-10): PSP-1000 support, ideas 1-9"
   },
   {
    "id": "P240",
    "order": 107,
    "phase": "Q7",
    "size": "L",
    "status": "Backlog",
    "depends": [
     "P234",
     "P239"
    ],
    "row": "Port / PSP",
    "read": [
     "docs/chardata.md",
     "tools/framedata.py",
     "port/psp/host/psp_ss.c",
     "port/psp/README.md"
    ],
    "title": "PSP-1000: stream character sprite frames ahead of use, guided by frame data",
    "description": "Keep each character's sprite data compressed in RAM (stronger than the game's own, e.g. LZ4, LZMA for cold data) and decode only the frames about to be drawn into a small cache. Prefetch from the frame data (tools/framedata.py export, 4,131 moves): when a character enters a state, queue the next frames of that move and its likely follow-ups (cancels, chains). Measure the cache size needed per character and the misses in a fight. Builds on P239. Policy (user, 2026-12-10): the PSP-2000+ path stays as it is. This is a PSP-1000 alternative behind its own switch (P234); it becomes the 2000+ path too only if an A/B on the PSP-2003 shows no degradation (P234's check).",
    "done_when": "On the PSP-1000 a 3v3 fight runs with the cache on, no visible sprite misses or late frames from decoding (misses and late frames counted over Survival London and the P68 fight), and character sprite memory measured and in the README.",
    "category": "PSP",
    "origin": "User request (2026-12-10): PSP-1000 support, ideas 1-9"
   },
   {
    "id": "P241",
    "order": 108,
    "phase": "Q7",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "P234"
    ],
    "row": "Port / PSP",
    "read": [
     "port/psp/host/psp_snd.c",
     "port/psp/host/psp_adx_stream.c",
     "port/psp/pack/psp_pack.py"
    ],
    "title": "PSP-1000: stream voices and keep only short effects resident",
    "description": "Find how much RAM the sound banks take in a fight (UNVERIFIED). On the 1000 profile keep short, frequent effects (hits, guards, blocks) resident and stream voices from the disc image on the existing stream thread; psp_pack.py may also resample voices to 22 kHz. No late sound: a voice must start on the frame it does today, so prefetch by state if needed. Policy (user, 2026-12-10): the PSP-2000+ path stays as it is. This is a PSP-1000 alternative behind its own switch (P234); it becomes the 2000+ path too only if an A/B on the PSP-2003 shows no degradation (P234's check).",
    "done_when": "Sound bank memory before and after on the 1000 profile in the README; on the PSP-1000 a fight and Survival London play with 0 audio underruns and voices on time (checked by ear by the user and by the sound request log); the 2000+ path is unchanged.",
    "category": "PSP",
    "origin": "User request (2026-12-10): PSP-1000 support, ideas 1-9"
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
   "P105",
   "P109",
   "P11",
   "P110",
   "P111",
   "P112",
   "P113",
   "P114",
   "P12",
   "P125",
   "P126",
   "P127",
   "P128",
   "P129",
   "P13",
   "P130",
   "P132",
   "P133",
   "P134",
   "P136",
   "P137",
   "P138",
   "P139",
   "P14",
   "P140",
   "P141",
   "P142",
   "P143",
   "P144",
   "P145",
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
   "P159",
   "P16",
   "P160",
   "P161",
   "P162",
   "P163",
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
   "P179",
   "P18",
   "P180",
   "P181",
   "P182",
   "P184",
   "P185",
   "P186",
   "P187",
   "P188",
   "P189",
   "P19",
   "P190",
   "P191",
   "P192",
   "P193",
   "P194",
   "P195",
   "P196",
   "P197",
   "P198",
   "P199",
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
   "P210",
   "P211",
   "P212",
   "P213",
   "P216",
   "P217",
   "P218",
   "P22",
   "P220",
   "P221",
   "P223",
   "P224",
   "P225",
   "P228",
   "P23",
   "P230",
   "P231",
   "P24",
   "P242",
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
   "P88",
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
