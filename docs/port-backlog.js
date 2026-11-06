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
    "note": "2026-11-06 live check: user ran OPT=1 live: still intense flicker (P33); reached 2-fighter pick; freeze before stage load (P35). User's -O1 live frame rate not extracted from the truncated log (flips 2358 at t+140 s, includes menus and the freeze). Remaining as before: IOP scheduler 49%, WritePixel 20%, -O2 and logs-off untested.",
    "origin": "user live run log 2026-11-06"
   },
   {
    "id": "P33",
    "order": 3,
    "phase": "Q3",
    "size": "S",
    "status": "Ready",
    "depends": [],
    "row": "Port / Static recomp",
    "read": [
     "port/recomp/probe.cpp render_on_flip",
     "port/shims/host_render.c present"
    ],
    "title": "Window flicker in live recomp run",
    "description": "Reported 2026-11-06 by user during the P06 live run: the window flickers (menus still usable up to character select). UNVERIFIED hypothesis: the GS presentation frame saved by the probe is 640x224 (one field), but the host framebuffer is 640x448, so render_on_flip copies only the top half each flip and alternating fields or stale lower rows flicker. Check frame heights and field parity per flip, whether the lower half is cleared, and whether present runs at the right time relative to flFlip's own port_gfx_present. Record evidence before changing anything.",
    "done_when": "Cause identified with evidence; window shows a stable picture on title, menus and character select.",
    "note": "2026-11-06: user reports the flicker is still intense on the -O1 build (about 41 flips/s headless), so it is not caused by the low frame rate; the field/height hypothesis (640x224 frames into a 640x448 buffer, UNVERIFIED) is again the lead. Evidence to collect: frame heights and field parity per flip, whether the lower half is cleared.",
    "origin": "P06 live test, user report"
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
    "id": "P35",
    "order": 2,
    "phase": "Q3",
    "size": "M",
    "status": "Ready",
    "depends": [],
    "row": "Port / Static recomp",
    "read": [
     "port/recomp/probe.cpp (STALL report)",
     "port/recomp/ABI.md",
     "docs/mechanics.md"
    ],
    "title": "Live run freezes when the stage is about to load (after picking two fighters)",
    "description": "User, -O1 live run 2026-11-06 (CVS2_PROBE_PAD=live OPT=1): picked 2 fighters, then frames stopped as the stage was about to load; the run had to be killed (make: Killed: 9). Last status lines: flips stuck at 2358 from t+140 s to t+145 s (and beyond), Sys[0..3] 2 1 2 2, SelWork[0,2,c,18]=0,0,0,1, while the runtime kept logging the same two sceSifSetDma lists (src 0x3b0640 dst 0x147bc0, src 0x3b2d40 dst 0x126a80, size 0x880) from pc 0x2f92bc every iteration. Earlier -O0 scripted runs reached fight frames (Sys 2 1 2 2 from flip 3544) without freezing, so first check whether this is -O1 specific (run the same input on -O0 and -O1). Scripted Cross cadences I tried on -O1 took other menu paths and did not reach the stage load. Probe now prints a [probe] STALL report with per-thread pc/ra after 3 s without a flip. Next: reproduce with the STALL report (user run with stderr discarded: 2>/dev/null keeps the stdout report readable), find what pc 0x2f92bc is waiting for (ADX/IOP stream or file read for the stage), compare -O0.",
    "done_when": "Cause identified with evidence (thread state, awaited resource); a live run loads the stage and reaches fight frames on -O1.",
    "note": "2026-11-06 DIAGNOSIS (user STALL report: thread 1 running at pc 0x2733dc, ra 0x272cf8, flips stuck 2157). 0x2733dc = pl_ism_set+0x2c, case 0 of its jump table (anon_4390 at 0x3D0200, indexed by byte wk+0x1D7); 0x272cf8 = pl_type_set+0x2e8 (character setup before the stage). Mechanism (read from code): generated pl_ism_set_0x2733b0.cpp does `jr` via PS2Runtime::dispatchGuestBranch(IndirectJump). tools/recomp_build.py registers switch_resume_labels.json (107 labels for this function, incl. 0x2733dc) with rt.replaceFunction, so hasFunction() is true and dispatch returns false with ctx->pc=0x2733dc; the scheduler re-enters the function registered there (pl_ism_set itself), whose entry `switch (ctx->pc)` only has 4 cases (0x273ce4..0x273cfc) and only 6 labels exist in the body, so it restarts from the top and hits the same jr again: livelock, no flFlip. UNVERIFIED: that this is the only affected function (299 functions have JSON labels; count how many labels per function lack an entry case/label). Not verified by a fix. Provenance: switch_resume_labels.json is an uncommitted Nov 2 file in port/build/recomp (from P02 b0ab2956); its generator is not in git, and cfg2.toml carries only 35 analyzer jump tables, so the table coverage is incomplete. P32 regeneration did not change this (pl_ism_set was never given cases). Fix options: (a) post-process generated sources: for every registered label add `label_X:;` before the `// 0xX:` line and `case 0xXu: goto label_X;` in the entry switch (patched copies in the build dir, out2 stays pristine); (b) give ps2_recomp all jump tables via cfg [jump_tables] so it emits the cases itself (needs a table finder, the old one is lost). (a) is the quick route; (b) is the right one. Verify with the user's flow: pick two fighters, stage loads, fight frames.",
    "origin": "user live run report 2026-11-06"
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
   "P32"
  ]
 },
 "archive": "archive/port-backlog-done.js"
};
