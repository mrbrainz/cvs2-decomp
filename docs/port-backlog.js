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
   }
  ],
  "activities": [
   {
    "id": "P25",
    "order": 4,
    "phase": "Q8",
    "size": "S",
    "status": "In progress",
    "depends": [],
    "row": "Port / Static recomp",
    "read": [
     "port/READINESS.md 232 (native 64-bit)"
    ],
    "title": "64-bit and portability audit of recomp runtime and shims",
    "description": "Find host-width assumptions (long is 32-bit on Windows, 64-bit elsewhere; guest addresses stored in pointers), path separator and case-sensitivity assumptions, and POSIX-only calls in port/shims, port/game and the recomp runtime. Fix with fixed-width types and a small OS shim.",
    "note": "2026-11-06 partial: port/include/port_os.h (mkdir, 64-bit fseek/ftell, localtime, sleep, monotonic time, strtok_r) used by host_file/host_time; ADXF offsets int64_t; host_file/host_time/host_mem/host_impl clean under -Wpointer-to-int-cast -Wshorten-64-to-32 -Wsign-conversion on macOS arm64; smoke, sndtest, setest pass. Open: ~30 -Wsign-conversion warnings in host_asset/clay/draw/render/snd/ss; port/recomp (C++) not audited; dirent/POSIX read/write in host_file.c not yet portable; Linux and Windows builds untested (no toolchain; user 2026-11-06: theoretical for now). SDL/existing-pattern question moved to P29.",
    "done_when": "Audit list closed; port builds with -Wconversion/-Wpointer-to-int-cast clean on Mac, Linux and Windows toolchains.",
    "origin": "User 2026-11-05: cross-platform (Windows/Mac/Linux) + plugin architecture + PSP sharing"
   },
   {
    "id": "P24",
    "order": 5,
    "phase": "Q8",
    "size": "M",
    "status": "Ready",
    "depends": [],
    "row": "Port / Game slice / build",
    "read": [
     "port/Makefile",
     "port/README.md"
    ],
    "title": "CMake/Meson build and CI on macOS, Windows, Linux",
    "description": "Replace or wrap the Unix-only port/Makefile with a cross-platform build (clang-cl or MinGW first on Windows) and run the existing make -C port tests (smoke, spritetest, sndtest, setest, claytest, motiontest, parsetest, slicetest) in CI on all three OSes. Disc-derived inputs stay local; CI uses only tests that need no disc data or skips them.",
    "done_when": "CI green on three OSes for every test that needs no disc data; disc-dependent tests documented as local-only.",
    "origin": "User 2026-11-05: cross-platform (Windows/Mac/Linux) + plugin architecture + PSP sharing"
   },
   {
    "id": "P23",
    "order": 6,
    "phase": "Q8",
    "size": "M",
    "status": "Ready",
    "depends": [],
    "row": "Port / Render/draw",
    "read": [
     "port/READINESS.md 3",
     "port/FLIB.md Render state, Draw path"
    ],
    "title": "Renderer/platform HAL interface and desktop backend spike",
    "description": "Define a narrow renderer interface over the ~35 flib draw entry points (flps0F00 sprites, flps0D00 quads, flExecuteClay, texture/CLUT upload, render target scale) that desktop and PSP backends both implement. Spike SDL3 GPU (Metal/Vulkan/D3D12) vs bgfx vs GL; OpenGL alone is capped at 4.1 and deprecated on macOS. Keep SDL for window, input and audio output. Render target scale is a parameter so 4K upscaling needs no later redesign.",
    "done_when": "HAL header committed; one backend draws the title frame on macOS and one other OS; spike note records the chosen backend with evidence.",
    "origin": "User 2026-11-05: cross-platform (Windows/Mac/Linux) + plugin architecture + PSP sharing"
   },
   {
    "id": "P07",
    "order": 7,
    "phase": "Q4",
    "size": "M",
    "status": "Ready",
    "depends": [],
    "row": "Port / Static recomp",
    "read": [
     "port/READINESS.md 7.5"
    ],
    "title": "PS2 FPU rounding patch",
    "description": "PS2 FPU rounds toward zero, no denormals/inf; PS2Recomp emits IEEE. Patch or wrap float ops. Must be bit-identical across macOS arm64, Linux x86-64 and Windows x86-64 (see P27).",
    "done_when": "Known float cases (fog F, flTan/flPow) match PS2 bit-for-bit in a test."
   },
   {
    "id": "P05",
    "order": 8,
    "phase": "Q3",
    "size": "M",
    "status": "Ready",
    "depends": [],
    "row": "Port / Static recomp + Audio",
    "read": [
     "port/READINESS.md 7.6 s79r (Tamsnd)"
    ],
    "title": "Sound in the recomp build",
    "description": "Tamsnd sid 0 unbound in PS2Recomp. Implement HLE override for ps2Tamsnd* and game sound driver calls routing into host_snd. Keep the mixer core platform-neutral so desktop and PSP (P21) share it; only the output sink differs.",
    "done_when": "Title/menu sound plays through host_snd."
   },
   {
    "id": "P06",
    "order": 10,
    "phase": "Q3",
    "size": "S",
    "status": "Ready",
    "depends": [
     "P03"
    ],
    "row": "Port / Static recomp",
    "read": [
     "port/READINESS.md 7.6 (CVS2_PROBE_PAD)"
    ],
    "title": "Real controller input",
    "description": "Replace the scripted CVS2_PROBE_PAD presses with host keyboard/gamepad via the existing pad shim. Use the SDL gamepad API so Windows/Mac/Linux share one mapping.",
    "done_when": "Menus navigable by hand in the window."
   },
   {
    "id": "P28",
    "order": 11,
    "phase": "Q8",
    "size": "M",
    "status": "Ready",
    "depends": [
     "P03"
    ],
    "row": "Data / Asset tools",
    "read": [
     "docs/assets.md",
     "tools/afs.py"
    ],
    "title": "Survey CvS2 Pro patch: data vs code changes",
    "description": "Apply the CvS2 Pro patch to a local copy of the user's disc, diff file by file against vanilla (AFS contents, ELF/overlay code) and classify each change as data (VFS overlay) or code (needs HLE override). Findings only; nothing byte-derived is committed.",
    "done_when": "Classified change list with addresses and sizes; recommendation for which parts become a plugin.",
    "origin": "User 2026-11-05: cross-platform (Windows/Mac/Linux) + plugin architecture + PSP sharing"
   },
   {
    "id": "P26",
    "order": 12,
    "phase": "Q8",
    "size": "L",
    "status": "Backlog",
    "depends": [
     "P23"
    ],
    "row": "Port / Game slice / build",
    "read": [
     "port/READINESS.md 7.4/7.5 (HLE overrides)"
    ],
    "title": "Plugin API, VFS overlay and render plugins (upscale, texture replace)",
    "description": "Versioned C ABI plus plugin.toml manifest (name, API version, order, config, hooks). Hooks: frame begin/end, render target scale, tex_upload(hash)->replacement, file_open (VFS overlay ahead of the disc image), function override registration through the HLE override table, input. Manifest-only plugins (texture packs, data patches) are the default; native dylib/so/dll plugins optional (macOS codesign/library-validation). Resolution scale ships as the first built-in plugin. PSP tier supports data overlays only, no native plugins. Mods are distributed as deltas applied locally to the user's own disc; nothing disc-derived is committed.",
    "done_when": "Built-in 2x/4x scale plugin and a texture-replacement manifest plugin load on all desktop OSes; VFS overlay replaces a file; override hook demonstrated on one function.",
    "origin": "User 2026-11-05: cross-platform (Windows/Mac/Linux) + plugin architecture + PSP sharing"
   },
   {
    "id": "P27",
    "order": 13,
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
    "title": "Cross-host determinism test (frame/state hashes)",
    "description": "Replay the same recorded input on macOS arm64, Linux x86-64 and Windows x86-64 and compare per-frame PLW/Sys state hashes (and frame hashes with the reference renderer). Fighting-game logic must match across hosts.",
    "done_when": "Identical state hashes across the three OSes over a scripted boot-to-fight loop, run in CI where disc data is available locally.",
    "origin": "User 2026-11-05: cross-platform (Windows/Mac/Linux) + plugin architecture + PSP sharing"
   },
   {
    "id": "P04",
    "order": 14,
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
    "id": "P08",
    "order": 15,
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
    "id": "P11",
    "order": 16,
    "phase": "Q6",
    "size": "M",
    "status": "Backlog",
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
    "order": 17,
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
   },
   {
    "id": "P10",
    "order": 18,
    "phase": "Q5",
    "size": "M",
    "status": "Backlog",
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
    "id": "P13",
    "order": 19,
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
    "id": "P17",
    "order": 20,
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
    "id": "P16",
    "order": 21,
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
    "id": "P14",
    "order": 22,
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
    "order": 23,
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
    "id": "P19",
    "order": 24,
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
    "order": 25,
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
    "order": 26,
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
    "order": 27,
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
    "order": 28,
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
    "id": "P29",
    "order": 5,
    "phase": "Q8",
    "size": "S",
    "status": "In progress",
    "depends": [
     "P25"
    ],
    "row": "Port / Static recomp",
    "read": [
     "port/include/port_os.h",
     "port/shims/host_file.c",
     "port/READINESS.md 232 (native 64-bit)"
    ],
    "title": "Survey existing cross-platform patterns for the port platform layer",
    "description": "Read how comparable recomp/decomp ports (N64Recomp/Zelda64Recomp, SM64 PC port, PS2Recomp) structure their platform layer. Decide whether to adopt SDL for time, save directory (SDL_GetPrefPath) and directory listing, keeping port_os.h as the headless-test fallback; check tinydir or similar for sceMcGetDir (POSIX dirent). Cover the plugin-architecture and PSP-sharing goals from P25's origin. Verify claims by reading the projects' source, not from memory.",
    "done_when": "Short written recommendation in port/README.md or READINESS.md; follow-up implementation tickets filed for whatever is adopted.",
    "origin": "User 2026-11-06: use existing patterns rather than reinvent (follows P25)"
   }
  ],
  "completed_ids": [
   "P01",
   "P02",
   "P03",
   "P09"
  ]
 },
 "archive": "archive/port-backlog-done.js"
};
