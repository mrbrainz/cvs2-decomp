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
    "status": "Ready",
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
    "done_when": "A Pro patched image is named as CvS2 Pro in the error dialog or log; the hashes are recorded with their source; no patched data is kept or committed."
   },
   {
    "id": "P99",
    "order": 21,
    "phase": "Q9",
    "size": "S",
    "status": "Ready",
    "depends": [
     "P96"
    ],
    "row": "Port / Render/draw",
    "read": [
     "port/shims/host_render.c port_gfx_present_frame",
     "port/recomp/README.md Field weave and deinterlace (P58)"
    ],
    "title": "Video options: fullscreen, scaling, aspect, filtering",
    "description": "Present the woven 640x448 frame with: windowed and borderless fullscreen (toggle key and setting), 4:3 with pillarboxing, integer scale, nearest or linear filter, host vsync on/off, HiDPI, and the window size remembered. The deinterlace mode (P58) becomes a setting. Render-scale upscaling is P104.",
    "done_when": "Each option works live on macOS, is stored in the settings file, and the captured guest frame (PNG/RAW hooks) is unchanged by any presentation setting."
   },
   {
    "id": "P100",
    "order": 22,
    "phase": "Q9",
    "size": "M",
    "status": "Ready",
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
    "done_when": "Two different gamepads and a keyboard drive P1/P2 in menus and a fight with every button verified, a remap survives relaunch, unplug/replug mid-match resumes input, and scripted pad replays are unchanged."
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
    "id": "P89",
    "order": 25,
    "phase": "Q9",
    "size": "M",
    "status": "Ready",
    "depends": [
     "P86"
    ],
    "row": "Port / Static recomp",
    "read": [
     "port/recomp/README.md Title-entry state capture (P70)",
     "docs/mechanics.md"
    ],
    "title": "Game-mode sweep: arcade to ending, versus, survival, training, edit modes, options",
    "description": "Only training and single match have been reached. Reach and complete each main-menu mode on the recomp hybrid: arcade (all stages, boss, ending, staff roll, name entry), versus (2 pads), survival, training, colour edit, groove edit, options (all pages applied and saved), and the secret/unlock screens. The online/network menu (modem, lobby; library code kept as asm) must refuse cleanly or be hidden, not hang. Mode names are taken from the game's menu tables (address required).",
    "done_when": "A recorded run per mode reaches its exit or ending without Unimplemented or STALL; the network entry fails with the game's own error or is hidden by an override; results listed in port/recomp/README.md."
   },
   {
    "id": "P110",
    "order": 26,
    "phase": "Q9",
    "size": "M",
    "status": "Ready",
    "depends": [
     "P92"
    ],
    "row": "Port / Static recomp",
    "read": [
     "port/recomp/README.md Native VU1 microprograms (P92)",
     "tools/recomp_vu1_native.py",
     "tools/compilers/ps2recomp/ps2xRuntime/src/lib/vu/ps2_vu1_core.cpp progressXgkick"
    ],
    "title": "Native VU1 clipper programs: stores after a mid-run XGKICK and in-latency Q reads",
    "description": "tools/recomp_vu1_native.py rejects the 7 multi-MPG clipper programs (param_0007_0002, 0007_0004, 0015_0002, 0030_0002, 0031_0002, 0032_0002, 0500_0004): six store to VU memory while an XGKICK started mid-program may still be copying (the stock core copies one qword per 2 cycles from memory as it is then), and 0007_0002 reads Q 2 pairs after an RSQRT (latency 13), so it sees the old Q unless stalls intervene. Supporting them needs the stock core's cycle count after the kick (its stall model), or a proof that the stores never overlap the packet, or a hand-over to the stock core at the kick. param_0031_0002 runs on the P68 path (756 runs, 2,268 resumes).",
    "done_when": "The generator accepts the clipper programs it can prove; param_0031_0002 runs natively on the P68 path with CVS2_VU1_REPLAY and CVS2_VU1_DIFF of recorded flips that execute it at 0 differences and P68 hashes unchanged."
   },
   {
    "id": "P111",
    "order": 27,
    "phase": "Q9",
    "size": "S",
    "status": "Ready",
    "depends": [
     "P92"
    ],
    "row": "Port / Static recomp",
    "read": [
     "port/recomp/README.md Native VU1 microprograms (P92)",
     "port/FLIB.md Microprogram inventory and VU1 execution harness (P91)"
    ],
    "title": "Verify and enable the 36 translated VU1 programs the P68 path never runs",
    "description": "tools/recomp_vu1_native.py --all translates 42 of 49 descriptors, but only the six on the P68 path were verified, so the default build includes only those. Record stock VU1 traces (CVS2_VU1_TRACE) of scenes that run the others (other stages, characters, modes; first find which via the trace inventory), replay them through the native path and run CVS2_VU1_DIFF, then build with every verified program.",
    "done_when": "Each enabled program has a recorded replay and CVS2_VU1_DIFF at 0 differences; the default generator list includes them; P68 hashes unchanged."
   },
   {
    "id": "P95",
    "order": 28,
    "phase": "Q9",
    "size": "S",
    "status": "Backlog",
    "depends": [
     "P92",
     "P93",
     "P94",
     "P87",
     "P112"
    ],
    "row": "Port / Static recomp",
    "read": [
     "port/recomp/README.md Frame rate (P34)"
    ],
    "title": "Full speed acceptance: live fights hold full rate",
    "description": "Measure a live single match (three rounds, two pads, supers and effects) on the heaviest stage found in P87 with the native VU1 path and paced output. If the rate still drops, profile and file the remaining cost (GS worker, game draw code, present) as tickets before closing.",
    "done_when": "The live match holds 59.94 flips/s with no frame over 2 vsyncs on the reference Mac; the profile and the measurement are in port/recomp/README.md."
   },
   {
    "id": "P101",
    "order": 50,
    "phase": "Q9",
    "size": "S",
    "status": "Ready",
    "depends": [
     "P87"
    ],
    "row": "Port / Audio",
    "read": [
     "port/recomp/README.md Sound (P05)",
     "port/shims/host_snd.c"
    ],
    "title": "Audio completeness: every BGM, voice and effect, options and device changes",
    "description": "Sound was checked on the title, menus and a few fights (P05, P53, P67). Check BGM start, loop point and stop for every stage and menu, announcer and win quotes, the game's sound options (stereo/mono, BGM/SE volume) applied, audio device unplug/change recovery, and silence while the window is unfocused if that setting is on.",
    "done_when": "A per-stage and per-menu BGM list is verified by log and ear, the options change output, switching the output device mid-fight keeps sound, and no [snd] error appears in the P87/P89 sweeps."
   },
   {
    "id": "P102",
    "order": 51,
    "phase": "Q9",
    "size": "S",
    "status": "Ready",
    "depends": [
     "P96"
    ],
    "row": "Port / Static recomp",
    "read": [
     "port/recomp/probe.cpp STALL and Unimplemented handling",
     "docs/archive/port-backlog-done.js P54 note"
    ],
    "title": "Crash and freeze reports players can send back",
    "description": "The pad recorder plus a memory-card snapshot made P54 reproducible. In the game target, always keep the last minutes of pad input and the starting card state; on Unimplemented, STALL or a host crash, write a report folder (pad record, card snapshot, last frame PNG, thread pc/ra, build and disc hash) to the save dir and show where it is.",
    "done_when": "A forced Unimplemented and a forced stall each produce a report whose replay in the probe reaches the same failure deterministically."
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
    "id": "P104",
    "order": 66,
    "phase": "Q9",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "P95",
     "P99"
    ],
    "row": "Port / Render/draw",
    "read": [
     "port/recomp/gs_raster.cpp",
     "docs/port_hal_spike.md",
     "CONTEXT.md Status (native stays 448 progressive)"
    ],
    "title": "GS draws through the HAL GPU for render-scale upscaling",
    "description": "Our GS backend (port/recomp/gs_raster.cpp) rasterises on the CPU at native resolution. Route its decoded primitives to PortHalGpu (SDL3 GPU, P23/P60) with the P83 pixel rules, so frames can render at 2x-4x; draws the HAL cannot do (above-0x80 destination alpha, P69/P80) stay on the CPU path, and frame-buffer reads (feedback effects, readbacks) stay coherent. Native 1x output must stay within the P83 difference bound.",
    "done_when": "At 1x the fight and menus match the CPU raster within the P83 bound, 2x and 4x work live with no missing layers on the P87 stage set, and the GS cost per frame is measured."
   },
   {
    "id": "P113",
    "order": 67,
    "phase": "Q10",
    "size": "M",
    "status": "Backlog",
    "depends": [],
    "row": "Data / Asset tools",
    "read": [
     "docs/assets.md (TIM2, texture archive, sprite sets, AMO)",
     "port/FLIB.md Sprite sets (flTransSS)",
     "tools/tex.py",
     "tools/ss.py",
     "tools/dashboard-tauri/core/src/gallery.rs",
     "docs/hd-art-gallery.md"
    ],
    "title": "HD art catalogue: every replaceable image with a stable key and usage class",
    "description": "Turn the existing exports (tex.py afs 2: 1,170 TIM2s; ss.py: 48 character sprite sets 349..490, 4bpp chars, 16 BGR555 palettes each) into one work list for image work. Each image gets a stable key that is the same on every copy of SLUS-20246 (sprite set entry + char index; TIM2 by AFS entry, archive index and content hash of the original pixels), size, pixel format, palettes, and a usage class: character sprite, effect/shell sprite, HUD/font, portrait/menu art, stage texture, other. These keys are the HD pack plugin keys (P114), so a pack made on one machine works with any user's disc. Find where effect and UI sprites live (the small 303..343 scan hits were false positives, docs/assets.md). Map sprite-set entries to characters (identity is UNVERIFIED today, docs/assets.md) with evidence. The catalogue tool and the key scheme are tracked (no pixels); its output assets/hd/catalogue.json and assets/hd/src/<class>/ originals are disc-derived and stay gitignored. Per-class counts go into docs/assets.md.",
    "done_when": "assets/hd/catalogue.json lists every TIM2 and sprite char once with key, size, format and class; keys are documented and shown stable across two fresh exports; every character sprite set is named with an address or capture as evidence; docs/assets.md has the per-class counts; a tools/ test covers key stability. The dashboard HD art gallery (tools/dashboard-tauri/core/src/gallery.rs, P127) groups and checks by catalogue key, class and source format, and docs/hd-art-gallery.md maps export paths to keys.",
    "origin": "User 2026-11-24: plan a 4K version; image tickets meant to be handed to an image-capable model."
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
    "id": "P114",
    "order": 76,
    "phase": "Q10",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "P104",
     "P113"
    ],
    "row": "Port / Render/draw",
    "read": [
     "port/shims/host_ss.c",
     "port/recomp/gs_raster.cpp",
     "docs/port_hal_spike.md",
     "port/recomp/README.md (P90 per-user save path)",
     "assets/hd/catalogue.json (P113)"
    ],
    "title": "HD pack plugin: separately installed pack, loader for N x textures and sprite chars",
    "description": "HD art is a plugin, never part of the engine: the repo and any app bundle ship only the loader and a documented pack format, no art, and the game runs fully without a pack. A pack is a folder (or archive) installed by the user into a per-user plugins directory next to the P90 save path (an env var may point at a dev folder such as assets/hd/pack/), with manifest.json {format version, game SLUS-20246, scale N, kind art|recipe-built, author, list of P113 keys}. The loader validates the manifest, then substitutes an N x texture when the game uploads the original TIM2 or a sprite char enters the SS texture cache (48 T4 128x128 pages, 16/32/64 slots); it scales UVs and cache pages by N and keeps the original palette/CLUT path so palette swaps stay live. Missing keys fall back to the original per image; a bad or wrong-game pack is refused with a message. Pack on/off and pack choice are settings; with it off, output is unchanged against the P104 1x bound. 4K output is P104 render scale (about 4.8x for 448 lines, or 5x then fit) plus P99 scaling. Generating packs locally is P125.",
    "done_when": "The pack format is documented in the repo; a test pack (programmatically upscaled) installed in the plugins directory replaces sprites, HUD and stage textures live at 4x with correct palettes and no seams; no pack, pack off and a wrong-game pack all keep P68 hashes; mixed packs (some keys missing) draw correctly; nothing under the repo or app bundle contains pack pixels; memory and frame cost at 4K are measured.",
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
     "P114",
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
    "id": "P130",
    "order": 78,
    "phase": "Q7",
    "size": "M",
    "status": "Backlog",
    "depends": [],
    "row": "Port / Game slice / build",
    "read": [
     "CONTEXT.md Open decisions (native pointer width, PS2Recomp end goal)",
     "port/READINESS.md 7.4/7.5",
     "port/recomp/README.md",
     "port/README.md"
    ],
    "title": "Exit plan: run the decompiled game without PS2Recomp",
    "description": "User goal (2026-11-24): drop the PS2Recomp dependency once the decompilation is complete; the recomp hybrid is the interim runtime. Write the plan and prove its hardest part with a spike. (1) Pointer width. Matched C stores guest pointers in s32 and PLW/M2C_FIELD offsets assume 32-bit pointers, and macOS arm64 cannot map game data below 4 GB (P65; host-type boot_slice parked at the Work_init truncation). Compare the options and spike the best one on boot_slice: a 32-bit target (PSP P13, or an ILP32 x86 build); a low-4 GB arena where the OS allows it (Linux MAP_32BIT, Windows; macOS -pagezero_size, UNVERIFIED for arm64); a source transform turning guest pointers into arena offsets. (2) Service inventory. List every PS2Recomp facility the game uses today and map each to an existing shim/HLE or a new ticket: EE kernel syscalls and the thread scheduler, alarms/timers, interrupts and vsync, DMA/VIF/GIF, GS packet decode, VU1 (P92/P110/P111), FPU rounding (P07), IOP/SIF/RPC, pad, memory card and CD handlers, our HLE overrides. Sources: tools/recomp_boot_coverage.py logs, overrides.txt, the P87 sweep coverage. (3) Library code kept as asm by user decision (SDK, CRI ADX, network, lobby): say how each runs natively (host shim, HLE as in P05, or hidden/refused), without matching it.",
    "done_when": "A plan doc under docs/ names the pointer approach, backed by a boot_slice spike that runs past Work_init on the host. Every PS2Recomp service the game uses is mapped to a shim or a new ticket, as is every asm library TU. The follow-up tickets are filed with dependencies on decomp completion where needed."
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
    "id": "P132",
    "order": 76.5,
    "phase": "Q10",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "P113"
    ],
    "row": "Data / Asset tools",
    "read": [
     "assets/hd/catalogue.json (P113)",
     "assets/hd/SPEC.md (P115)",
     "docs/hd-art-gallery.md",
     "tools/dashboard-tauri/core/src/gallery.rs",
     "P125 recipe-pack ticket"
    ],
    "title": "Spike: distributed, reviewable local HD-art pipeline",
    "description": "Design and prove a small local pilot for processing every P113 asset exactly once across multiple machines. A coordinator owns a durable per-key queue and candidate history; workers, including the Mac Mini, claim leased jobs over the LAN and use their own local ComfyUI/SeedVR2 installation or another registered method. Each candidate records source hash, recipe and model versions, worker, timings, raw output and post-processing. Recipes select a method by asset class and may be overridden per key: SeedVR2 with colour correction, a conservative/programmatic method, redraw/manual import, or a future processor. Post-processing enforces exact scale, source alpha, correct PNG colour settings, de-matting/edge policy, and original indexed-palette/index-0 rules for sprite chars. The gallery shows candidates beside originals, hard validation failures, alignment and heuristic outliers, method/settings, and approval/rejection state. Rejection keeps the candidate, records a reason such as halo, changed anatomy, palette error or seam, and queues a new attempt with a different recipe; only approved candidates enter the pack. The service must resume after interruption, retry bounded transient failures, quarantine repeated failures, preserve completed jobs, and measure throughput. Keep ComfyUI worker APIs LAN-scoped; do not share its database or bind it publicly.",
    "done_when": "A design note defines the coordinator/worker protocol, job lease and recovery rules, candidate/artifact layout, recipe schema, status and rejection taxonomy, gallery changes, validation gates, LAN access/authentication and storage requirements. A two-machine proof uses the main Mac and Mac Mini to claim disjoint sample jobs and return candidates without duplicate keys; an interrupted worker lease is safely reclaimed. The pilot includes portraits, a stage texture, UI/text and a sprite char, demonstrates one non-SeedVR2 route, preserves RGBA alpha and sprite palette/index rules, and reports per-class rate, failure rate and review workload. The resulting design either becomes the implementation plan for P125 or splits it into focused follow-up tickets.",
    "origin": "User 2026-11-25: automate all graphics processing with SeedVR2 or alternatives; gallery review/rejections; unattended operation; share the load with a Mac Mini over the local network."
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
   "P109",
   "P11",
   "P112",
   "P12",
   "P126",
   "P127",
   "P128",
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
   "P90",
   "P91",
   "P92",
   "P93",
   "P94",
   "P96",
   "P97",
   "P98"
  ]
 },
 "archive": "archive/port-backlog-done.js"
};
