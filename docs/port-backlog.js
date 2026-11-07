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
    "id": "P34",
    "order": 2,
    "phase": "Q3",
    "size": "M",
    "status": "In progress",
    "depends": [],
    "row": "Port / Static recomp",
    "read": [
     "tools/recomp_build.py (flags -O0)",
     "tools/compilers/ps2recomp/out/CMakeCache.txt (PS2X_ENABLE_AGRESSIVE_LOGS)",
     "port/recomp/probe.cpp"
    ],
    "title": "Recomp frame rate: about 12-15 flips/s instead of 60",
    "description": "Measured 2026-11-06: headless scripted runs 591 flips in 40 s and 962 in 70 s (stderr to a file, so not terminal-bound); the user's live run reached about 12 flips/s at character select (1797->1844 flips over 4 s, vsync tick 2913 for 1852 flips). Candidates, all UNVERIFIED: (1) generated code compiled -O0 (recomp_build.py); (2) PS2X_ENABLE_AGRESSIVE_LOGS=ON in the local PS2Recomp cache logs every sceSifSetDma to stderr (SIF.cpp:636); (3) GS software rasterizer cost; (4) per-flip copy+present in render_on_flip. Profile first (sample/Instruments over a fixed run), change one thing at a time, record flips/s before and after.",
    "done_when": "Profile recorded; flips/s measured for each change; live run holds a documented target (60 flips/s or the first bottleneck removed).",
    "note": "2026-11-06 live measurement from the user's -O1 window run (stdout/terminal, not redirected): menus run at about 18 flips/s (flips 879 at t+39 s to 2153 at t+110 s), against 41/s for the headless file-redirected run. The terminal also shows [padread] lines (2 per frame) and [gs:packed-xyzf] dumps, both printed to stdout by the upstream runtime (aggressive-log build). Hypothesis UNVERIFIED: terminal output cost explains much of the live gap; test with output discarded (>/dev/null 2>&1 on the run) and with PS2X_ENABLE_AGRESSIVE_LOGS=OFF. Earlier headless result stands: -O0 16.4/s, -O1 41/s.",
    "origin": "user live run log 2026-11-06"
   },
   {
    "id": "P24",
    "order": 6,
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
    "id": "P23",
    "order": 10,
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
    "id": "P04",
    "order": 11,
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
    "order": 12,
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
    "id": "P28",
    "order": 13,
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
    "id": "P27",
    "order": 14,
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
    "id": "P26",
    "order": 15,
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
    "id": "P14",
    "order": 20,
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
    "order": 21,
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
    "order": 22,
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
    "order": 23,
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
    "id": "P36",
    "order": 2,
    "phase": "Q3",
    "size": "M",
    "status": "Ready",
    "depends": [],
    "row": "Port / Static recomp",
    "read": [
     "port/recomp/probe.cpp render_on_flip",
     "port/shims/host_render.c present",
     "docs/backlog P33 note"
    ],
    "title": "Fight scene shows no characters (and flickers) in live recomp run",
    "description": "User, -O1 live run 2026-11-06 after P35: the fight is entered (Sys 2 1 2 2, flips advancing) but no characters are on screen and the window still flickers (see P33). UNVERIFIED: characters are drawn by 3D/VU1 paths (Port 3D: host_clay, host_motion) that the static recomp may not route to the host window yet; first check which GS prims/VU1 packets the fight frames contain (gs:prim and packed-xyzf logs) versus the title/menu frames, and whether stage and HUD draw.",
    "done_when": "Cause identified with evidence; a fight frame PNG export shows stage background, HUD and both fighters, or the missing draw path is a named follow-up ticket.",
    "origin": "user live run report 2026-11-06 after P35"
   },
   {
    "id": "P37",
    "order": 2,
    "phase": "Q3",
    "size": "M",
    "status": "Ready",
    "depends": [],
    "row": "Port / Static recomp",
    "read": [
     "port/recomp/probe.cpp CVS2_PROBE_FRAMELOG",
     "tools/compilers/ps2recomp/ps2xRuntime/src/lib/gs/gs_cpu_backend.cpp texture sampling and CLUT"
    ],
    "title": "Garbled textures and fonts in the fight scene (live recomp)",
    "description": "User live run 2026-11-06 after P33: fight scene is stable but stage, HUD and font textures are garbled (speckled noise, rainbow banding on the dunes, scrambled glyphs) while geometry and layout are right. UNVERIFIED hypotheses: wrong 4/8-bit palette (CLUT) lookup or CLUT storage mode, wrong swizzle/format on texture upload (PSMT8/PSMT4, PSMT8H), or a partly missing texture upload. Use PNG frame export plus a per-primitive dump of TEX0 (tbp0, tbw, psm, cbp, cpsm, csm) for the garbled prims to find which formats are involved.",
    "done_when": "Cause identified with evidence; fight stage, HUD and font render recognisably (exported frame PNG compared with a PCSX2 screenshot).",
    "note": "2026-11-06 EVIDENCE (instrumented -O1 runs, instrumentation since reverted): (1) the versus screen renders correctly with the same texture formats as the fight (PSMT8 0x13, 32-bit CLUT, CSM1, CLD 2), so basic decode/CLUT/swizzle works. (2) Fight frame: 3,628 of 3,644 textured prims are triangle strips (type 4) with STQ (fst=0), only 16 sprites; all test=0x5000f (ATE NOTEQUAL AREF 0, ZTE GEQUAL), frame fbp 70. (3) Decoded straight from VRAM the 16 fight textures (ice stage, fonts, HUD, portraits) are CLEAN, so uploads, CLUT lookup and bilinear-after-CLUT are fine; the garbling happens when triangles are drawn. (4) Bypassing the single-page texture cache changes nothing; disabling the Z test only breaks HUD layering, the stage is unchanged. (5) Per-texture pixel counters for the fight frame: cliff textures tbp0 11256 and 11516 are issued but write ZERO pixels, other stage textures write few (alpha-fail up to 11%, z-fail up to 66% for tbp0 10736); total textured pixels about 170k for a 640x224 frame. s/q and t/q at vertices are in 0..1 (sane). Hypothesis (UNVERIFIED): the stage vertices come from VU1 microcode via XGKICK and positions/Q are wrong or off-screen (VU1 divide/clip/ftoi), so look at the VU1 path and compare a vertex dump against PCSX2 (pcsx2 MCP) for the same stage and camera. REPLAY: the live input can be replayed headlessly and deterministically (identical frame, fight at flip about 1920): CVS2_PROBE_PAD=596:8:2,622:8:1,684:40:2,729:4000:1,865:10:2,884:10:2,896:10:2,928:4000:1,993:4000:2,1048:4000:2,1101:4000:2,1161:4000:1,1219:4000:2,1269:4000:1,1580:4000:2,1725:4000:3 (about 110 s to the fight at -O1; the stage in that run is the ice stage). 2026-11-06 (later) VU1 CHECK: instrumented the replay (reverted): over 1.66M VU1 run() calls none hit the 65,536-cycle budget, none stopped early, and no reserved-opcode message appeared (stderr), so VU1 truncation and unimplemented VU1 opcodes are ruled out as the cause. Still UNVERIFIED: wrong vertex values/Q from VU1 data, GS-side strip/clipping or scissor, and cliff textures writing 0 px. NEXT needs the user: PCSX2 running the game at the same ice stage/camera so the pcsx2 MCP can compare an XGKICK vertex packet with ours. 2026-11-06 (PCSX2 compare) The pcsx2 MCP reads only main RAM (VU1 code/data 0x11004000/0x11008000 and DMA regs 0x10009000 read all zeros), so XGKICK output cannot be compared directly. Static GS-setup packets at 0x373c30, 0x3769c0, 0x373600 are byte-identical between our recomp and PCSX2 (first 96 bytes). Dynamic VIF1 display lists (0x0128xxxx, ~154 chains/frame) are rewritten each frame, so an unsynchronised RAM snapshot is not comparable. NEXT: find the guest function that kicks VIF1 DMA for the stage draw, set a PCSX2 breakpoint there (mcp set_breakpoint) and compare that chain's contents with our recomp at the same call. 2026-11-06 (PCSX2 breakpoint) PCSX2 break at flPS2DmaAddQueue 0x1237F0 (a0 = chain head, a1 = queue struct 0x45ED70): the first chain at 0xF71340 has the same layout as ours (tag 02 00 00 f0, GIFtag-style A+D header, then VIF UNPACK 0f 00 00 20 ... 0d 6c, four 1.0 floats, scale ~8950.9, matrix rows); only buffer base addresses differ (0xF7xxxx vs our 0x0128xxxx, UNVERIFIED which is correct). One chain compared by eye, not the stage strips. So the chain format reaching VIF1 looks consistent; suspicion shifts to VU1 execution results or GS handling of its output. NEXT: pick a stage-sized chain (ours: ~15.6 KB), dump the same call in PCSX2 and diff payload words. 2026-11-06 (save state) User supplied a PCSX2 save state of the ice stage (kept locally, gitignored: try/scratch/p37/ice-stage.p2s; it is a zip with eeMemory.bin, vu1Memory.bin, vu1MicroMem.bin, eeHwRegs.bin, GS.bin, Screenshot.png). Its Screenshot.png is the reference: stage, HUD and both fighters render correctly. Our replay frame (try/scratch/p37/out-base.png, 640x224 field) differs in three ways: HUD gauges and text are garbled too (not only the stage), stage cliffs are streaky, and no characters. Since HUD and stage share the STQ path, a shared GS-side cause is plausible (UNVERIFIED). Code check: gs_frontend.cpp stores TEX1 and MIPTBP1/2 but only derives linearFilter from MMAG/MMIN; MXL/LCM/K/L and mip levels are never used (UNVERIFIED whether the game uses mipmaps). vu1Memory.bin in the save state gives the real VU1 data for a direct compare with ours. 2026-11-06 (VU1 compare) Dumped our VU1 data memory every 5,000th MSCAL during the fight replay (30 dumps, instrumentation reverted) and compared with the save state vu1Memory.bin: our 2D-chain dumps carry the same projection block as PCSX2 (320.0, -160.0, -2048/-2048/5593 region) and our 3D-chain dumps carry 2140.743/-2028.2 like the PCSX2 chain at 0xF71340; one constant differs by 1 float ulp (320.00018 PCSX2 vs 320.00021 ours), consistent with the known FPU rounding gap (CONTEXT Open decisions). Conclusion: VU1 INPUTS look right; the defect is in VU1 execution output or GS handling. Dumps are timing-unaligned so this is a spot check, not byte equality. 2026-11-06 (GS.bin attempt) The save state GS.bin (4,194,813 bytes) is a GSdx-style freeze: a small header with GS registers followed by (probably) the 4 MB local memory; I could not locate the VRAM start. A byte search of our own VRAM dump at flip 1925 (4 MB, our layout) against GS.bin found no consistent offset (209 sampled 32-byte chunks, no consistent offset; best 3 votes), so either PCSX2's VRAM image uses a different arrangement/format or the textures differ. UNVERIFIED which. Loading save-state VRAM/registers into our GS therefore needs the PCSX2 freeze layout decoded first (new work). No code changed; instrumentation reverted. 2026-11-06 (GS freeze decode) PCSX2 source is local (~/Sites/PCSX2-MCP-macOS/pcsx2-build/src/pcsx2/GS/GSState.cpp Freeze/GetSaveStateSize, version 9): header = version, 8-byte regs (PRIM, PRMODECONT, TEXCLUT, SCANMSK, TEXA, FOGCOL, DIMX, DTHE, COLCLAMP, PABE, BITBLTBUF, TRXDIR, TRXPOS, TRXREG x2), 2 contexts x 12 regs, m_v regs, transfer state, then m_vm8 (4 MB), then 4 GIFPath tag+reg and m_q. Header sizes did not add up to 509 total with my assumed register widths, so the exact VRAM offset is UNVERIFIED. A symmetric byte search (107 chunks of GS.bin against our VRAM dump, 209 the other way) found almost no common 32-byte chunks (3), so the save state VRAM and our dump are not byte comparable at all, even though both runtimes use the same GS block/column tables. Possible reasons, all UNVERIFIED: our dump is not raw VRAM, texture slot allocation differs between runs, or the GS.bin VRAM region is not where assumed. Better route: a per-primitive log of OUR GS state for one stage triangle checked by hand against the GS spec, or a PCSX2 GS dump (.gs) replayed through our GS. 2026-11-06 ROOT-CAUSE EVIDENCE (per-prim log, instrumentation reverted): (1) Cliff triangles (tbp0 11256/11516) reach DrawTriangle with all three vertices at the SAME screen point (v.x about 2047.9, v.y about 2137.3, identical z=18851), denom=0, so zero pixels are written; STQ varies correctly. (2) VU1 data memory dumped at such a batch: 96 XYZ output qwords are identical (32767, 34198, 301617 as 12.4 ints); model-space input vertices (qw15+, about +-70) are sane, but the matrix block qw2-4 and qw6-8 is ALL ZERO (good 3D batch has qw2=8982.71.., qw3=2140.74,-2028.23.., qw4=-20367.8..; 2D batches have 320,-160,-2048). (3) VIF1 UNPACK trace: every batch UNPACKs 13 vectors (CL=4 WL=4, V4-32, vuAddr 0) and the UNPACK writes exactly what is in the EE packet: the first 3D batch of a frame carries the real matrix, later 3D batches (incl. cliffs) carry zeros in those slots. So VIF/VU1/GS behave as fed; the zero matrix is already in the EE-built DMA packet. Per frame the matrix-block state cycles 15 (3D camera) -> 13 (2D) -> 0 (zero). (4) Earlier checks consistent: VU1 interpreter reproduces PCSX2 output (P40), sampler/CLAMP/STQ code reads correct. NEXT (UNVERIFIED hypotheses): the EE-side code that fills the matrix slots of the stage packets (candidates flPS2AddMatrix_0000..0019 at 0x12AFE0-0x131200, uses COP2/VU0 macro or FPU math) produces zeros in the recomp, e.g. a COP2/VU0 macro-mode op, FPU rounding/denormal or missing state; compare the same call in PCSX2 (breakpoint, registers, matrix inputs). 2026-11-07 COLOURS: portraits render with correct colours (no global RGB/BGR swap); wrong colours are the HUD gauges and stage textures, plausibly the zero-matrix/degenerate geometry (P41) or the texture path, UNVERIFIED for the gauges. Small known effect: flat/interpolated colours truncate (128 comes out 127/126), about 1/255 darker. Aspect ratio is a separate defect: P42.",
    "origin": "user live run screenshot 2026-11-06"
   },
   {
    "id": "P38",
    "order": 3,
    "phase": "Q3",
    "size": "S",
    "status": "Ready",
    "depends": [],
    "row": "Port / Static recomp",
    "read": [
     "port/recomp/probe.cpp pad_on_flip",
     "port/shims/host_pad.c",
     "tools/compilers/ps2recomp/ps2xRuntime/src/lib/Kernel/Stubs/Pad.cpp readPadState override path"
    ],
    "title": "Live pad input reaches both ports (Enter/Start also drives player 2)",
    "description": "User 2026-11-06: Enter (Start) seems mapped to the second controller. Cause (verified in source and logs): pad_on_flip calls ps2_stubs::setPadOverrideState, and Pad.cpp (override branch near line 290) returns that one state for every port, so port 0 and port 1 always read identical data (every [padread] line shows the same buttons for both). Player 2 mirrors player 1 in menus and fights. host_pad.c already keeps separate state for pad 0 (keyboard + first controller) and pad 1 (second controller). Fix direction: in live mode feed each port from host_pad via runtime padBackend().readState(port, slot, ...) (or a per-port override patch kept in tools/ps2recomp-*.patch) instead of the single global override; keep the scripted CVS2_PROBE_PAD flip:buttons:frames path working.",
    "done_when": "Live run: keyboard and first controller drive only player 1; a second controller (or no input) drives player 2; [padread] lines differ per port; scripted pad runs unchanged.",
    "origin": "user live run 2026-11-06"
   },
   {
    "id": "P39",
    "order": 3,
    "phase": "Q3",
    "size": "M",
    "status": "Backlog",
    "depends": [],
    "row": "Port / Static recomp",
    "read": [
     "P37 note (docs/port-backlog.js)",
     "port/recomp/probe.cpp",
     "tools/pcsx2dbg.py",
     "tools/compilers/ps2recomp/ps2xRuntime/src/lib/ps2_memory.cpp"
    ],
    "title": "Replay one fight frame in the recomp from a PCSX2 RAM image",
    "description": "P37 compare is blocked: the pcsx2 MCP reads only main RAM (VU1 memory and DMA registers read as zeros) and display lists move every frame, so an unsynchronised diff is noise. Proposal (UNVERIFIED feasibility): take a 32 MB EE RAM image from PCSX2 paused in the ice-stage fight, load it into the recomp RDRAM, re-run the game's frame-build from that state (VU1 memory, GS state and DMA registers are NOT in a RAM image, so they must be rebuilt by re-running setup or captured another way), export the frame PNG and compare with the PCSX2 screenshot; then diff per-draw output. First decide whether resuming from RAM alone is possible or whether a savestate parser is needed.",
    "done_when": "Feasibility answered with evidence; a recomp frame rendered from the PCSX2 state is exported as PNG next to the PCSX2 screenshot, or the blocker is named."
   },
   {
    "id": "P40",
    "order": 3,
    "phase": "Q3",
    "size": "M",
    "status": "Ready",
    "depends": [],
    "row": "Port / Static recomp",
    "read": [
     "P37 note (docs/port-backlog.js)",
     "tools/compilers/ps2recomp/ps2xRuntime/src/lib/vu/ps2_vu1_core.cpp execute()",
     "try/scratch/p37/ice-stage.p2s (local save state)"
    ],
    "title": "Run the VU1 interpreter on the PCSX2 save state and compare its output",
    "description": "The PCSX2 save state holds vu1Memory.bin (data, with the input and previous output buffers), vu1MicroMem.bin and VIF1 TOP/ITOP/PC in eeHwRegs.bin. Build a small host test that loads those into VU1Interpreter, runs one MSCAL with a GS stub capturing XGKICK packets, and compares the produced GIF packet with the output buffer stored in the save state (PCSX2 ran the same program on the same input). Any difference localises a VU1 interpreter bug (P37, P36); equality moves suspicion to GS handling. Input side already looks right (P37 note).",
    "done_when": "Test runs on the save state; output either matches PCSX2's stored packet or the first differing qword and instruction are named.",
    "note": "2026-11-06 PARTIAL. Harness try/scratch/p40/vu1rerun.cpp (local, not committed) loads the save state vu1Memory/vu1MicroMem into VU1Interpreter with TOP=0xd ITOP=0 (from eeHwRegs VIF1 TOP/ITOP) and diffs data memory after the run. Entry PC is not recorded in the save state and our MSCALs always use PC 0 (every sampled call). From PC 0 the program exits after 14 cycles with 0 differing qwords (tests nothing); PC 0x58 runs 173 cycles and rewrites 22 qwords; PC 0x60/0x80 run until the 2M-cycle limit (the interpreter does not reach an E bit from there). So no verdict yet. Also: our VU1 microcode in the fight differs from the save state in 1,581 of 2,048 slots (ours is stable between calls: 60k vs 120k MSCAL differ in 82 slots), probably different programs loaded at different moments, UNVERIFIED. NEXT: get the real entry PC and microprogram at the save state moment (Internal Structures.dat holds VU1 TPC/CMSAR1) or dump our code at the same game moment before concluding. 2026-11-06 (entry PC resolved) Save state PCSX2 Internal Structures.dat section vuMicroRegs holds VU1 VF/VI at offset 0x3d20 (VF[1]=320.0 camera const; CMSAR1 VI[31]=0 so entry PC 0; TPC VI[26]=0x64). The microcode at PC 0 only runs lq vf1..vf11 from data memory 2..12 then E-bits; the real work is the MSCNT continuation at PC 0x58. Harness now runs MSCAL(0) then one resume with TOP=0xd ITOP=0 and the saved VF/VI loaded: our interpreter reproduces the stored vu1Memory in 1,020 of 1,024 qwords (4 differ: small S/T differences 0.100452 vs 0.100503 and XYZ int bits, in one triangle). Without the saved VF/VI 16 qwords differ (colour 128s and w=1417.24 missing), so VF state persists across runs. CAVEATS: saved VF/VI are END state, not start state, so the 4 diffs may be register-dependent rather than a bug; qwords the program does not write match trivially (a poison test was inconclusive); one batch only. Verdict so far: no evidence of a VU1 interpreter bug on this batch, which moves suspicion to the GS draw path (the XGKICK output did draw triangles in the harness: STQ with RGBA 128, fst=0)."
   },
   {
    "id": "P44",
    "order": 29,
    "phase": "Q3",
    "size": "M",
    "status": "Ready",
    "depends": [],
    "row": "Port / Static recomp",
    "read": [
     "P43 note (docs/port-backlog.js)",
     "try/scratch/p43/fight-fighters.png",
     "try/scratch/p43/tex/"
    ],
    "title": "Fight frame colours overexposed: fighters, stage haze and FIGHT banner blown out to white/yellow, banner streaked",
    "description": "After P43 both fighters render at the right positions, but colours are overexposed (yellow/white) and the FIGHT banner and HUD gauges still show horizontal streaks. Textures decode correctly from recomp VRAM (try/scratch/p43/tex/*.bmp: stage, HUD atlas). UNVERIFIED causes: texture function/modulate (TFX=0 with vertex colour 128 meaning 1.0 and A=127), alpha blend (ALPHA reg 0x44 = (Cs-Cd)*As+Cd with FIX/ABE) or TEXA/TCC handling, colour clamp (COLCLAMP) or dithering in the CPU backend, or the CLUT (CSM1 swizzle) for some pages; streaks may be STQ interpolation on wide triangles (112 px, constant s). Compare one banner triangle against the PCSX2 GS dump at an aligned moment.",
    "done_when": "Fight frame at flip 1925 has natural colours (no blown-out fighters or haze) and an unstreaked FIGHT banner, compared with the PCSX2 screenshot.",
    "note": "2026-11-07 EVIDENCE (s-p44, nothing fixed yet): (1) The flip-1925 'overexposure' is mostly the round-start FIGHT banner (glow/zoom streak effect) which the PCSX2 reference (try/scratch/p37 Screenshot, mid-fight) does not show, so compare at a later flip. At flip 2400 (try/scratch/p44/f2400.png) there is no banner but: stage has dark speckle holes (left iceberg, sky), fighters have wrong colours/missing pieces (Ryu red/white fragments, Kyo yellow fragments, a stray red sliver at x~200), HUD life bar is white instead of yellow. (2) With CVS2_NOZ (temporary: force zpass=true in GSCpuBackend::WritePixel) the dark speckle disappears (f2400_noz.png), so the holes are z-test failures, not sampling/CLUT. (3) Z clears are fine: full-screen sprites z=0 with test 0x30000/0x3200f (ZTE, ZTST ALWAYS, AFAIL ZB_ONLY), zbp 140 PSMZ32, zmask 0. (4) Pixel trace at (13,42): first layer (tme=1 abe=1, test 0x5000f GEQUAL, ATST NOTEQUAL AREF0) wrote z=9162 with colour (4,77,162) and alpha 3 (almost transparent, so the pixel stays near black), then the real sky layer z=8512 colour (21,64,126) alpha 126 fails GEQUAL against 9162. Real hardware would also reject it, so the alpha-3 texel (or the draw order/z of the first layer) is the bug: UNVERIFIED whether it comes from the bilinear filter mixing an alpha-0 neighbour texel (atlas edge, REPEAT wrap, clamp=0), a wrong CLUT alpha, or STQ/UV landing in a transparent area. NEXT: capture that first layer's pixtex (tbp0, u/v, 4 bilinear texels, CLUT alpha) at a fixed flip (probe frames after the PNG flip differ, so log only while flips == 2400 via on_flip), compare with a nearest-filter run (state.linearFilter off) to see if the speckle vanishes. Replay frames after the PNG flip are not deterministic in content, tail-of-run logs are misleading. 2026-11-07 EVIDENCE round 2 (fixed-flip trace, probes reverted): the alpha-3 layer is NOT a bug. At screen pixel (64,62), flips 2399/2400, exactly one triangle covers the pixel: the iceberg cut-out layer (tbp0 11516 PSMT8 256x256 + CLUT cbp 11772, abe=1, test 0x5000f, zmask 0, ALPHA 0x44). Its bilinear sample sits at a silhouette edge: 3 of 4 texels have CLUT alpha 0 and one has 0x80, giving alpha 3, which is correct behaviour. The CLUT is uploaded once (flip 1773, 16x16 CT32 at block 11772) and the same alpha-0 entry (colour f89850, alpha 00) exists in the PCSX2 GS.bin CLUT, so the palette data is right. The sky/ground trapezoid (tbp0 10476: (53,-15)(764,-15)(98,90)(696,90), z 1369/1117) does not cover x=64 at y=62 (left edge at x~86), and no other triangle covers it, so the near-black pixel is the cleared buffer: a BACKGROUND LAYER that should sit behind the iceberg cut-out is never drawn in the recomp. Earlier (pre-fix) hypothesis of z failures is explained: when B existed (earlier trace) it failed z against the cut-out; the root problem is layer coverage, UNVERIFIED which layer. NEXT: find the missing background draw: candidates are other flTransSS/flib calls still bound to no-op thunks (flMeltTransUpdate 0x1452E0 and the 626 name-stubbed ps2_stubs bodies in port/build/recomp-gen/out2), compare draw call counts per frame against PCSX2 (breakpoint counts on flTransSS 0x1219D0 / draw_stage), and check draw_stage 0x13D3E0-area callers for skipped layers. Hint: Work_chain_top 0x485370 layer 7 (stage) has 55 nodes/53 active models. 2026-11-07 round 3 (analysis only, no runs): the replay logs no VU1/VIF/unsupported messages (only IOP/RPC and 51 function-table notes), so a missing layer is silent. The tbp0 10476 floor/sky quads in the flip-2399 frame are drawn as two-triangle quads of a 2x2 tiled 256x256 texture: (53,-15)(764,-15)(98,90)(696,90) s 0-0.5 t 0.256-0.502; (98,90)..(129,165)..(647,165) t 0.502; (376,199)(1085,199)(265,162)(651,162) s 0.502-0.998 t 0.498. The first quad is centred near x=408, not 320, and no quad reaches x<53 at y 60-90, so a sibling quad that should cover the left of the screen (likely off to the left, partly on screen) looks missing: UNVERIFIED, could also be a different texture page. The VU1 interpreter CLIP (ps2_vu1_upper.cpp:385) was read and looks correct (|w| limit, 6 plane bits), so a clip bug is not the first suspect. NEXT (decisive, needs PCSX2): breakpoint-count the stage draw functions per frame in PCSX2 (draw_work_model_sub 0x13D500 and flTransSS 0x1219D0 via the pcsx2 MCP evaluate/step, conditioned on the same frame) and compare with recomp counts from entry hooks in out2 (hooks after label_<entry>); if counts match the loss is inside the VU1/GIF path (log GIF packet NLOOP/prim counts per clay model in the recomp), if recomp is lower a guest branch is taking a different path (diff the PLW/Work_chain flags of the skipped nodes). 2026-11-07 round 4 (state comparison, RAM image at recomp flip 2400 vs PCSX2 p2s eeMemory.bin; PCSX2 per-hit breakpoint counting is impractical via MCP, one tool call per hit): Work_chain_top 0x485370 layers (next ptr +0xC, handler ptr +0x10) match: layer 0 1 node (0x1807F0), layer 5 34 nodes with identical handler histogram, layer 6 93 vs 92 nodes (recomp has one extra 0x16C440 node, plausibly timing), layer 7 55 nodes all 0x2D5A00 in both; layers 14/15 differ (recomp 7x 0x166BA0, PCSX2 33x 0x163120) which is a time difference (round start vs mid-fight). So the guest scene graph and stage model count are the same; the missing background is therefore lost BELOW the node walk (draw_work_model_sub -> flExecuteClay -> VU1 microcode -> GIF), UNVERIFIED. NEXT: attribute GS output to nodes: hook draw_work_model_sub 0x13D500 entry (a0 = node) and log, per node, the number of GS primitives/triangles and texture pages emitted (global prim counter in the GS backend), then list stage nodes that emit zero or fewer primitives than their model's triangle count; compare the model data (clay header) of such a node with the PCSX2 image (same address range, models are static data). Tool added mentally: CVS2_RAMDUMP in a temporary init_thunks flip hook (reverted) wrote try/scratch/p44/ram2400.bin. 2026-11-07 round 5 (per-node attribution, probes reverted): draw_work_model_sub runs per frame exactly for 53 layer-7 nodes (a1=7), 24 layer-5 and 16 layer-6 nodes, same as PCSX2 node classification from memory (layer 7: 53 model + 2 inactive in both images; layer 5: 24 model/10 inactive; layer 6: 16 model, 77 vs 76 inactive). All 53 stage model headers (first 8 KB at node+0x2C) are byte-identical between the recomp RAM at flip 2400 and the PCSX2 save state, at the same addresses. No node uses the sprite/board paths. Attribution of GS output per node FAILED by design: draw_work_model_sub only builds display-list packets; the XGKICK counter (282505 at flip 2398) and the GS primitive counter do not change between consecutive SUB/EXE entries, so VU1/GS work happens later (flush at flip). Conclusion: inputs (scene graph, model data) match; the divergence is in packet execution (VU1 program per model type, GIF/GS) or in per-frame transform inputs (camera, flSetRenderState matrices, not compared yet). NEXT (concrete): (1) compare the camera/projection state: RAM globals read by flExecuteClay (the matrices set by flSetRenderState 0x19/0x1A etc.) between recomp RAM and PCSX2 at the same stage position; (2) dump the display-list packet for one background-type stage node in both runtimes (flExecuteClay output buffer) and compare vertex counts; (3) log VU1 microprogram start addresses (MSCAL) per frame and compare with the program set used by PCSX2 (vu1MicroMem.bin in the p2s zip). 2026-11-07 round 6 (VU1 program check, probes reverted): VU1 microcode memory at recomp flip 2400 equals the PCSX2 save state for the first 0x1100 bytes, then differs: recomp is zero from 0x1100 to 0x3FFF while PCSX2 holds dense code there (750-768 non-zero bytes per KB). That PCSX2 upper code is NOT present anywhere in the PCSX2 EE RAM image nor the recomp RAM, so it is stale content from some earlier upload, not evidence of a missing program (UNVERIFIED). VIF1 MPG log over the replay (120 s): uploads only to dest 0 (648-984 byte programs, tens of thousands of times, one per model type switch) and one 4424 byte set (dest 0 x2048, 0x800 x2048, 0x1000 x264, 72 times); no truncated or skipped MPG except a bogus tail tag in the 4208 byte texture DIRECTHL packet (padding 0x03030303, harmless). VU1 data memory is 85% equal. So VU1 program upload and MPG handling look correct. Camera/projection comparison (step 1) NOT done: no confirmed address of the camera state; candidates are camera_set_on_stage_grid 0x142C30 and flmatMakeProjection 0x124760 outputs. NEXT: (a) find the global written by camera_set_on_stage_grid / read by draw_work_model_exec (flSetRenderState 0x19/0x1A args) and diff it between the RAM images (try/scratch/p44/d2400.ram vs p2s eeMemory.bin); (b) dump flExecuteClay's output packet for one stage node in both runtimes. 2026-11-07 round 7 (camera state diff, no code run: d2400.ram vs p2s eeMemory.bin): flib render state matches PCSX2 except last-used transients. flPS2VIEWPORT 0x455370, flPS2CLIPPROJ 0x4553B0, flACRVIEWPORT 0x455470 identical; flPS2VIEWPROJ 0x4553F0 differs only in element [2][2] (139 vs 138); flACRVIEWPROJ 0x455430 differs in nothing material; flWidth/flHeight 640x224, viewport and flPs2ZOpe identical; flMATERIAL matrices 0x19 (world) identical, 0x1A differs only in translation x 0.600 vs 0.525 (time offset). flMATRIXFLAG 0xFFFFFFFF in both. So camera/projection inputs are NOT the cause. Everything checked so far matches PCSX2: scene graph, stage model headers, camera/projection, VU1 programs and upload path, palette and texture data (CLUT matches at the sampled entry). The remaining untested stages are flExecuteClay packet construction (guest code, display list in EE RAM: flPs2VIF1Control 0x45ED70 holds list state: recomp 1,0x400,2,5,6,0,0x100,0x2EC,0x365,0x2EC,0x265,0x120FBD0 vs PCSX2 1,0x400,4,5,6,0,0xEE,0x3B2,0x50,0x3B2,0x362,0xF7A410, meaning UNVERIFIED), the VU1 execution result and the GIF to GS path. NEXT: decode the VIF1 display list for one frame (DMA tags in the buffer flPs2VIF1Control points at, 0x120FBD0 recomp vs 0xF7A410 PCSX2) and compare the sequence of MSCAL/MPG/UNPACK/DIRECT commands per model between both images at the same frame phase; then run recomp VU1 on a PCSX2-built packet (inject) to separate packet building from VU1 execution. 2026-11-07 round 8 (VIF1 list decode + UNPACK check, probes reverted): the list buffer (recomp 0x120FBD0, PCSX2 0xF7A410) is a stream of 'end'-tag chunks (f0000002 00000000 | FLUSHA, DIRECT 2: GIF A+D setup) interleaved with per-model chains: a NEXT tag (2000000f -> static model chain in model data e.g. 0x1361550), FLUSHA, STCYCL 4/4, UNPACK V4-32 num 13 at VU addr 0, then MSCALF 0 (0x15000000, every MSCAL uses start 0 in both images: 16 vs 17 per buffer). Header-gap structure is alike (60,3,19,3,11 qw ...) so packet builder output has the same shape in both; sizes differ only by frame phase. Extracted PCSX2 files need 7z (zip method 93 zstd), not unzip/bsdtar. Temporary counter in PS2Memory::processVIF1Data UNPACK path (reverted): over the replay only 100 UNPACKs were skipped as short (all early, op 7f imm ffff garbage padding) and none during the fight, none out of VU1 range, so UNPACK/chain truncation is NOT the loss; DMA chain walker (ps2_memory.cpp ~1408: NEXT/REF/CALL/RET, kMaxChainTags 4096, TTE tag data) read and looks correct. Remaining suspects: VU1 execution (lower/upper unit semantics, clip/FCAND culling, XGKICK/ADC handling), GIF PATH1 to GS (prim/ADC kick). NEXT: log per-MSCAL XGKICK count and output GIF NLOOP versus input vertex count for a stage model, or hand-transform a stage model's input vertices (UNPACK data) with the VIEWPROJ matrix and check which triangles the VU1 should emit; inject a PCSX2-built packet into the recomp VU1 not done. 2026-11-07 round 9 (CORRECTION + LEAD): round 3's 'no VU1 messages' was wrong. The 250 s replay log has 4,250 '[VU1 reserved lower] instruction=0xfffffffb' errors (pc 0x1a8 x2826, 0x170 x1177, 0x1b8 x187, 0x180 x60), first at log line ~21205, i.e. only late in the run (a 100 s run shows none). They come from VU1Interpreter::progressXgkick (src/lib/vu/ps2_vu1_core.cpp ~852-894), which drops the whole PATH1 packet when the GIF tag read at the XGKICK source claims more than the 64 KB buffer or has no EOP. Temporary probe (reverted): the rejected sources are always VU qword addresses 683 (0x2ab0), 694 (0x2b60) and 204 (0xcc0) and the 'tag' there is vertex-like noise (e.g. tagLo c2378a90454d779a), not a GIF tag. VI state at failure: vi1 (input TOP) 503/504/14, vi2 683/694/204 (output buffer), vi3 = XGKICK target = vi2, vi4/vi5 keep growing (3685..24655, out-of-range pointers), vi8=vi9=-32768, TOP 14/18/504, ITOP 0. Hypotheses UNVERIFIED: (a) input UNPACK at TOP 504 plus its vertex count reaches the output buffer at 683 (504+179 qw) so the tag written at vi2 is overwritten, (b) the loop reading ilw.w vi9,0(vi5) runs past its terminator because the input count differs, (c) the tag store to vi2 is skipped. The XGKICK sits in the main program (0..0x1100, byte-identical to PCSX2), so compare the UNPACK vector count and TOP per model against the ice-stage packets. NEXT: log, per MSCAL that later fails, the preceding UNPACK dest/num/TOP and whether 683/694/204 is written by UNPACK before the tag store; then check whether PCSX2 sees the same overlap (it should not). 2026-11-07 round 10 (XGKICK rejection root-cause narrowing, probes reverted; the vif1 backup in bak/ is the clean source): rejected kicks are always base+180/190 (vi3 = XTOP + 0xBE style offset in the main program: xtop vi2; vi3=vi2+0xbe; vi5=vi2 header ptr; vi4=vi3 out ptr), i.e. the output buffer sits at a fixed offset and the tag there was never written. Failing command sequences are [NOP x7 (TTE tag upper), STCYCL 4/4, UNPACK V4-32 flag n at TOPS, MSCNT] with n=4/6/74/179; static model chains hold a valid 6-qw header there (qw0 zero, GIF tag 00008002 10000000 0000000e, matrix constants, then MSCNT; REF tag 30000008 -> data), e.g. chain at 0x131b800 in d2400.ram (PCSX2 copy at 0x1086b4c-ish, constant relocation 0x294cc0). Instrumented every UNPACK op 6c n=6 imm=8000: >40k headers, 0 with a non-zero qw0, so the VIF/DMA delivery of headers is correct. At the failing kick the input at vi2 is high-entropy float noise (not the header) and vi4/vi5 are far out of range (3685..24655): the VU1 program (L00c8 copy loop: vi7 = vi8 & 0x7fff counted from a header word, sq vf30,-1(vi4)) ran away and overwrote the input/output area; the first corrupting read is a count/pointer taken from memory that is not the expected header. UNVERIFIED which batch first goes wrong, and whether PCSX2 sees the same data (its VU1 executes the same program on the same chains). NEXT: capture vi5/vi6/vi7/vi8 and the 4 qw at vi5 on entry to L00c8/0x78 for the first batch where vi7 > 0x200, together with the chain/UNPACK that preceded it (candidates: MSCNT semantics when the previous program has not reached its E bit, resume PC after an E-bit stop, ITOP/TOP latching, or a data buffer written by a not-yet-executed prior MSCNT). 2026-11-07 round 11 (CORRECTION of rounds 9-10, probes reverted): the XGKICK rejections are NOT the P44 cause. The first '[VU1 reserved lower] 0xfffffffb' appears at replay flip ~4213 (t+200 s), over 1800 flips after the flip-2400 capture frame; the replay is a long unattended run, so it is in a later scene. Round 10's claim of '0 bad headers' only covered the first ~40k batches (log head). The first runaway is batch 319070: the header region in VU memory is already noise immediately after the header UNPACK (post-write qw0 bf868df7), so the DMA chain payload itself is noise at that time (stale or freed model data in later scenes, UNVERIFIED), not a VU1 interpreter bug. The pc 0x178 XGKICK stall path, UNPACK, and DMA chain walker are all exonerated for the flip-2400 frame. LESSON: log filters (head) hid the timing; gate every probe by flip number. NEXT (unchanged in substance): P44 fight-frame divergence lives in VU1 vertex output or GIF/GS handling for frames <=2400; gate any VU1/GIF probe on flips==2400 and compare output prim/triangle counts per MSCAL against the model's triangle count, or hand-transform one stage model's vertices with flPS2VIEWPROJ. 2026-11-07 round 12 (replay reproducibility, probes reverted, init_thunks restored): a flip-gated MSCAL probe showed VU1 MSCALs in flips 2000-2323 and 2567-2700 but NONE in 2324-2566, and a PNG at flip 2650 is a dark cloud scene and a PNG at flip 2300 is the Groove Point RANKING screen, not a fight. So flip numbers are NOT reproducible between runs of the same CVS2_PROBE_PAD script (replay is wall-clock/timing dependent, and probes change timing); the earlier flip-2400 fight PNG/RAM image cannot be re-obtained by flip number. Do not gate probes or captures on flip counts; gate on guest state instead (e.g. a RAM word identifying the fight scene such as Work_chain layer-7 node count, or a stage id) and capture the PNG, RAM dump and GS/VU1 logging in the same run. Also (UNVERIFIED) the replay may reach different scenes depending on host speed. NEXT: add a scene gate (guest RAM predicate) to the probe harness, e.g. in render_on_flip: PNG + RAM dump when layer 7 of Work_chain_top 0x485370 has 53 active model nodes, then run the per-MSCAL kick/prim count at that frame. 2026-11-07 round 13 (ROOT CAUSE of the irreproducible captures, harness added): the replay must run with the memory-card folders of port/recomp (mc0/BASLUS-20246SYS save, mc1) in its cwd. Runs started from fresh scratch dirs get empty mc0/mc1 and take a different menu path (layer 5 grows 28..118, no fight, then loading and a cloud scene), which is what rounds 8-12 observed after the capture frame (the 4,250 XGKICK rejections at flip ~4213, the VU1 gap 2324-2566 and the ranking screen at 2300 all belong to that wrong path and are NOT evidence about the fight). From port/recomp the pad script reaches the fight. New harness in port/recomp/probe.cpp: CVS2_PROBE_SCENE=<settle flips> saves the PNG and, with CVS2_PROBE_RAMDUMP=<prefix>, <prefix>.ram/.vu1code/.vu1data once Work_chain_top 0x485370 layer 7 holds >= 50 nodes all with handler 0x2D5A00 for that many flips (layers are logged on change as '[probe] layers flip=N: ...'). Verified from a scratch dir with copied mc0/mc1: gate hit at flip 1803 (55 nodes), 259 KB PNG + 32 MB dump at try/scratch/p44/run5/. Run recipe: cp -R port/recomp/mc0 mc1 into the run dir, then CVS2_PROBE_SCENE=30 CVS2_PROBE_RAMDUMP=<abs prefix> CVS2_PROBE_PAD=<script as in the ticket> CVS2_PROBE_SECONDS=250 probe <elf> <disc>. NEXT: with this capture, re-check the PNG for the stage holes, then run the VU1 kick/prim logging gated by the same scene predicate (set a global from render_on_flip and read it in the vendor probe) to count kicks per MSCAL for the stage nodes."
   }
  ],
  "completed_ids": [
   "P01",
   "P02",
   "P03",
   "P06",
   "P09",
   "P25",
   "P29",
   "P30",
   "P31",
   "P32",
   "P33",
   "P35",
   "P41",
   "P42",
   "P43"
  ]
 },
 "archive": "archive/port-backlog-done.js"
};
