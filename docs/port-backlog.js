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
    "status": "In progress",
    "note": "2026-11-08: HLE driver entry points implemented in host_snd.c (ps2Tamsnd*, Adx_init, adxf_open_ck, sdAllSoundOffN, sdPortSoundOffN, sdStageVoiceOffN, sdSoundModeSetN, tmsndPortStop, tmsndOutputMode), verified in test_host_snd, sndtest, setest. Ready for static recomp integration once Port / Static recomp row frees.",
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
    "order": 29,
    "phase": "Q3",
    "size": "L",
    "status": "Ready",
    "depends": [
     "P44"
    ],
    "row": "Port / Static recomp",
    "read": [
     "P45 note (docs/port-backlog.js)",
     "try/scratch/p37/ice-stage.p2s (PCSX2 save state; extract members with 7z, not unzip/bsdtar)",
     "try/scratch/p44/p2s/ (eeMemory.bin, vu1Memory.bin, vu1MicroMem.bin, GS.bin)",
     "try/scratch/p40/vu1rerun.cpp"
    ],
    "title": "Same-state pipeline replay: run the PCSX2 fight display list through the recomp VIF1/VU1/GIF/GS path and compare the frame",
    "description": "Decisive test for P45-P47 that needs no CPU resume. The PCSX2 save state holds the frame-build output: the VIF1 display list (list buffer 0xF7A410 in eeMemory.bin, struct flPs2VIF1Control 0x45ED70), the model data it references, VU1 memory/microcode (vu1Memory.bin, vu1MicroMem.bin) and GS state/VRAM (GS.bin: 4 MiB VRAM plus about 509 bytes of registers; VRAM position inside GS.bin is UNRESOLVED (P47: CLUT blocks match at +409, the HUD page matches at +423, so the blob is not a plain contiguous dump; read the PCSX2 GS freeze format)). Plan: (1) add a probe mode (env CVS2_PROBE_REPLAY=<dir of extracted members>) that, inside on_flip_post, copies eeMemory.bin into RDRAM, loads VRAM and VU1 memory, programs the GS context registers the list expects (FRAME/ZBUF/TEST/SCISSOR/XYOFFSET are set by earlier lists, so take them from the GS.bin register block or from the screenshot geometry), then feeds the chain at 0xF7A410 to the VIF1 DMA path and saves the presented frame as a PNG; (2) put it next to try/scratch/p44/Screenshot.png. If the frame looks right, the guest-built per-frame inputs in the recomp are wrong (go back to the guest side: matrices, scroll state, the 626 name-stubbed bodies); if it shows the same holes, the defect is in VIF1/VU1/GIF/GS (then bisect by replacing stages with PCSX2 data: VU1 output via the P40 harness, GS via the GS.bin VRAM). Keep vendor-library probes as saved diffs and revert them.",
    "done_when": "A PNG rendered by the recomp from the PCSX2 save-state display list sits next to the PCSX2 screenshot, and the ticket says which side (guest-built inputs vs the VIF1/VU1/GIF/GS pipeline) owns the P45-P47 defects, or names the blocker."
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
    "id": "P45",
    "order": 30,
    "phase": "Q3",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "P44",
     "P39"
    ],
    "row": "Port / Static recomp",
    "read": [
     "P44 note (docs/port-backlog.js)",
     "try/scratch/p44/run5/ (title_recomp.png, scene.ram, scene.vu1code)",
     "try/scratch/p44/Screenshot.png (PCSX2 reference, ice stage)"
    ],
    "title": "Fight frame: stage background layer missing (dark holes at iceberg edges)",
    "description": "On the scene-gated fight capture the stage layer behind the iceberg cut-out (tbp0 11516, CLUT 11772) is never drawn at e.g. screen pixel (64,62), leaving the cleared buffer. Scene graph, stage model headers, camera, VU1 code and CLUT all match PCSX2, so the loss is in flExecuteClay packet building, VU1 execution or the GIF to GS path. Method: gate VU1/VIF/GIF logging on the same scene predicate (set a global from render_on_flip), log kicks and prims per MSCAL for the 53 stage models, compare with the model triangle counts and a hand transform of one model with flPS2VIEWPROJ; re-check the UNPACK/DMA chain and XGKICK rejection claims on this scene. Vendor runtime probes (tools/compilers/ps2recomp, ps2_runtime target) must be backed up and reverted.",
    "done_when": "The missing stage layer draws in the gated fight capture: no dark holes at the iceberg edges, compared with try/scratch/p44/Screenshot.png.",
    "note": "2026-11-07 EVIDENCE round 1 (scene-gated, correct path; vendor probes saved as try/scratch/p45/p45-vendor-probe.diff and reverted; the lib/probe are clean). HARNESS: probe.cpp now has CVS2_PROBE_SCENE_EVERY=<flips> (saves up to 8 PNG/RAM/VU1 dumps named <stem>_<flip>); the single-shot capture at flip 1803 is the ROUND-INTRO DIAMOND WIPE (black/yellow diamonds), not the settled fight, so use settle >= 240 (settled fight frames: try/scratch/p45/run1/title_recomp_2043.png and _2403.png; the PCSX2 reference is 640x480, recomp 640x224). VU1 (frame at flip 2043, 429 batches/frame): 107 models (MSCAL), 169 vertex kicks (prims 0x5c textured strip 120, 0x7c 31, 0x4c 18), NO model with zero vertex kicks, no MSCNT without a kick, every model = [48-byte A+D setup kick (TEX0_1 + CLAMP_1) then vertex kick(s)]. Backdrop textures are six 256x256 PSMT8 pages tbp0 10216, 10476, 10736, 10996, 11256, 11516 (CLUT cbp +256). So no stage model is dropped whole; and P40 (a prior note) found our VU1 reproduces the PCSX2 output for 1020/1024 qwords of a real batch. GS (1961 triangles per frame, two framebuffers fbp 0 and 70): the left region x<90, y 60-100 is covered ONLY by the iceberg cut-out page 11516 (e.g. pixel (64,62): triangle #225 tbp 11516, test 5000f, ALPHA 0x44, z 8448-8779, vertex alpha 127); the sky/ground page 10476 ('b') only starts at x~200 for y 32-100, and its VU1 kicks to the left are horizontal slivers y 49-79 (verts like (-129.9,55.6)(-134.8,56.0)(12.6,55.6), ADC pairs 0/0/1/1). A coverage map over all tme triangles shows every other page overlapping 2x at x 90-200 but no second layer under the cut-out at x<90. CURRENT HYPOTHESIS (UNVERIFIED, new): the missing look is the iceberg cut-out page itself being sampled wrongly: PCSX2 shows an OPAQUE pale-blue ice body at (64,133 of 480) where we sample CLUT alpha 0, so the PSMT8 CLUT lookup (CSM1 index swizzle: entries 8-15 and 16-23 swapped) or the page/CLUT decode in the GS CPU backend (GSMem::ReadTexture / SampleTexture) may map indexes to the wrong CLUT entries. This single cause would also explain wrong fighter colours (P46) and the yellow HUD bar rendering white (P47); earlier 'CLUT matches' only compared palette bytes, not index mapping. NEXT: (1) dump the recomp VRAM (rt->gs().lockDisplaySnapshot) at the scene gate next to scene.ram; (2) compare PCSX2 GS.bin VRAM vs recomp VRAM for tbp0 11516 pages and CLUT block 11772; (3) write a small host test linking libps2_runtime that decodes tbp0 11516 + cbp 11772 from the PCSX2 GS.bin VRAM through the backend's own texture path and from a hand-written PSMT8/CT32 reference (swizzle tables from the GS manual) to prove or refute a decode bug; if the decode is right, return to the per-triangle path (bilinear with CLAMP_1 region/repeat, ALPHA 0x44, TEXA). 2026-11-07 EVIDENCE round 2 (same capture, GS backend probes saved as try/scratch/p45/p45-gs-probe2.diff and reverted; lib and probe clean). CLUT/PSMT8 hypothesis from round 1 is WEAK/refuted: the backend's CT32 CSM1 CLUT load (swizzleClutIndexCSM1, LoadClutUnlocked) and LookupCLUT follow the GS spec; the game's TEX0_1 for the backdrop pages is PSMT8 (psm 19) 256x256, TCC=1, TFX=0, CPSM CT32, CSM1, CSA 0, CLD=2 (load + cbp0), CLAMP_1 REPEAT, and the backend decodes opaque ice texels (alpha 0x80, blue) around texel (120..124, 92..96) of page 11516, matching the P43 reference bitmap (note: the 'orange f89850' entry cited in earlier rounds was a byte-order slip, the colour is light blue RGB(81,152,248)). The pixel trace at (64,62), fbp 0: one write, from the tbp0 11516 triangle (s/q 0.5085, t/q 0.4242 -> texel (130.2,108.6)), bilinear result 04f89851 = RGB(81,152,248) alpha 4 (3 of 4 neighbour CLUT alphas are 0), shade (63,94,107,126), dst cleared 0x80000000, z 8542 passes, ALPHA 0x44 blend -> almost black. So at that sample point the page region really is transparent (alpha-0 palette entries, same data as PCSX2's CLUT): in PCSX2 either another layer shows through there or the same triangle maps to a different texel region (STQ or vertex input differ). NEW OBSERVATION: the back layers' triangles sit mostly at NEGATIVE screen x (tbp 11256: x -302..137, y -57..193; page 11516: x -388..116; floor page 10996: x -393..1134 at y 188..268), so only slivers of the left layers reach the screen; compare with the PCSX2 scene whose left iceberg spans x 0..230. UNVERIFIED whether the whole parallax set is shifted/clipped. NEXT (concrete, small): (1) compare the VU1 model INPUT, not the headers: the per-model static chains in model data (e.g. recomp 0x131b800.. vs PCSX2 0x1086b4c-ish, relocation +0x294cc0 for these chains) for one 11516 model: UV floats, vertex floats and strip counts, from d2400.ram vs p2s eeMemory.bin (static data must match modulo pointers); (2) if inputs match, run our VU1 on that model's header+vertex UNPACK with the PCSX2 vu1 state (P40 harness try/scratch/p40/vu1rerun.cpp) and compare the STQ and XYZ outputs; (3) measure the camera X (per-layer parallax scroll) globals between recomp and PCSX2 since negative x suggests a scroll offset: the stage camera/scroll state, not flPS2VIEWPROJ, is what differs per layer. 2026-11-07 EVIDENCE round 3: (a) the static per-model VU1 input chains for the tbp0 11516 models (TEX0 setup qword found at recomp 0x14f0ba0/0x14f5cb0 vs PCSX2 0x125bee0/0x1260ff0, relocation +0x294cc0) are byte-identical over 0x2400 bytes (6-9 differing words lie outside the chain), so model UVs/vertices/strip counts are NOT the cause; (b) comparing stage nodes by list index is invalid (the two images list layer-7 nodes in different order/membership; value pairs such as (73.11,-26.02),(87.90,-38.30) occur at shifted indices), so per-node state diffs need matching by content; (c) the only remaining unmatched inputs are per-frame values built by guest code (model matrices, scroll/camera state) and everything downstream. No unsynchronised comparison can separate those, so the decisive experiment is P39 (same-state pipeline replay), now re-scoped as a concrete harness. Camera/scroll comparison by index is dropped from NEXT."
   },
   {
    "id": "P46",
    "order": 31,
    "phase": "Q3",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "P45"
    ],
    "row": "Port / Static recomp",
    "read": [
     "P44 note (docs/port-backlog.js)",
     "try/scratch/p44/run5/ (title_recomp.png, scene.ram, scene.vu1code)",
     "try/scratch/p44/Screenshot.png (PCSX2 reference, ice stage)"
    ],
    "title": "Fight frame: fighter colours and missing pieces (Ryu red/white fragments, Kyo yellow fragments, stray red sliver)",
    "description": "On the gated fight capture the fighters have wrong colours and missing pieces. Re-check after P45 (a shared VU1/GIF defect may fix both); otherwise compare fighter model nodes (layer 5/6 nodes, flTransSS/flMeltTrans path, texture/CLUT pages) against the PCSX2 image per model.",
    "done_when": "Ryu and Kyo render with correct colours and no missing pieces on the gated fight capture, compared with the PCSX2 screenshot."
   },
   {
    "id": "P47",
    "order": 32,
    "phase": "Q3",
    "size": "S",
    "status": "In progress",
    "depends": [
     "P44"
    ],
    "row": "Port / Static recomp",
    "read": [
     "P44 note (docs/port-backlog.js)",
     "try/scratch/p44/run5/ (title_recomp.png, scene.ram, scene.vu1code)",
     "try/scratch/p44/Screenshot.png (PCSX2 reference, ice stage)"
    ],
    "title": "Fight frame: HUD colours wrong (DMA REF tag ADDR not qword-masked, uploads land 8 bytes late)",
    "description": "The HUD life bar renders white instead of yellow and the FIGHT banner and HUD gauges show horizontal streaks. Likely a GS-level cause independent of the stage layer: texture function/modulate (TFX with vertex colour 128 = 1.0), ALPHA/blend, TEXA/TCC, COLCLAMP, or STQ interpolation on wide triangles. Compare one HUD triangle against the PCSX2 GS dump (GS.bin in the p2s) at the gated scene.",
    "done_when": "The HUD life bar is yellow and the banner/gauges show no streaks on the gated fight capture, compared with the PCSX2 screenshot.",
    "note": "2026-11-07 EVIDENCE round 1 (scene-gated settled fight capture flip 2043/2403; GS probe saved as try/scratch/p47/p47-gs-probe.diff and reverted). SYMPTOM at 3x zoom (try/scratch/p47/hud_rec.png vs hud_ref.png, crop.py): life-bar fill is light grey instead of yellow, the stamina bar is dark teal instead of bright green, the name text (RYU) is garbled, the black bar outline and the portrait diamond (yellow rim) are right. TRACE at pixel (100,25) inside the life-bar fill: HUD layer tbp0 12816 (PSMT8, CLUT cbp 13072, CSM1 CSA0 CLD2, TCC1 TFX0 MODULATE, TEXA ta0=128 aem=1 ta1=128, ALPHA 0x44 blend, test 5000f): vertex shade (128,128,128,128), texel (228,228,228,128) (CLUT result), out (228,228,228,128); the same pixel is later covered by a second 12816 draw: shade (127,127,127,127), texel (202,69,39,128). So the vertex colour is neutral and the grey comes from the CLUT entry the bar texel indexes. FINDINGS: (1) flMeltTransUpdate 0x1452E0 is an 8-byte empty function in the original (size 0x8 in symbol_addrs), so its no-op thunk is correct and is NOT the cause. (2) The per-model list header colour multiplier (3f800000 x4) is white in the sampled models of both images; no yellow (1,1,0) multiplier exists in either list, so yellow is not applied by the VU1 colour constants. (3) VRAM comparison: PCSX2 GS.bin VRAM starts at byte 409 (verified: CLUT bytes from entry 4 onwards match at +409). The HUD CLUT block 13072 holds the same palette in both images but ~50 entries (rows of 4) are at different positions (for example recomp storage 64-67 equals PCSX2 storage 16-19; PCSX2 has yellow (255,254,9) at logical 232, the recomp at logical 162), i.e. the palette is rotated/permuted; the first 4 entries also differ (PCSX2 garbage-looking (1,214,1,214)). The stage texture pages and most other VRAM pages differ heavily in raw bytes (only a few 256-byte blocks match), UNVERIFIED whether this is timing, a different CT32/PSMT8 byte layout in the recomp backend, or corrupted uploads. HYPOTHESES (UNVERIFIED): (a) the bar colour comes from a palette that the game rotates/rewrites per frame (life-bar flash, gradient) and the recomp's CLUT upload (CT32 16x16 IMAGE transfer, then CSM1 load) is permuted, which would also explain wrong fighter colours (P46) and stage-edge colours; (b) the backend's CT32 IMAGE write layout is not the native GS block layout, so uploads that the game pre-swizzles (flPS2Conv4_8_32) land in the wrong places. TEST: write a one-off C++ test (like the P40 harness) that uploads a known 16x16 CT32 CLUT with distinct entries through the backend's IMAGE-transfer path (PSMCT32, 4 qw per row, TRXPOS/TRXREG) and reads raw VRAM back; compare byte offsets with the GS manual CT32 block layout (column/word order within a 8x8 block, block table of a page); then repeat for a PSMT8 page. If the layout is wrong this is a backend fix (vendor patch) and likely fixes P45-P47 together. NEXT: do that layout test first (cheap, offline). 2026-11-07 EVIDENCE round 2 (probes/arbiter experiment reverted; tool try/scratch/p47/tex/texdump.cpp is local scratch). CORRECTIONS: (1) the backend page lookup tables need GSMem::InitLookupTables() before ReadTexture in a standalone tool (without it every texel reads the same address); (2) the round-1 claim 'GS.bin VRAM starts at byte 409' is NOT reliable: CLUT blocks match at +409 but the HUD page matches best at +423 (304 of 4096 16-byte pieces) and the layout is not a plain contiguous 4 MiB blob at a fixed offset, UNVERIFIED (P39 must resolve it from the PCSX2 GS freeze format); (3) post-frame VRAM dumps (<prefix>.vram) are mid-frame state, not the state the draw saw, so only an in-draw dump is meaningful. RESULTS: dumping VRAM at the HUD draw (first triangle covering pixel (100,25) with tbp0 12816) and decoding page 12816 + CLUT 13072 through the backend's own ReadTexture (texdump, magenta = alpha<0x40) shows an intact HUD atlas (digits, SPSPGdGdPrPr, SUPER FULL, GP Lv., infinity, WINS, EX1/EX2, POWER UP!, the grey tile area), so uploads, the PSMT8 page layout and the CLUT decode are fine for the static part. The only visible difference from the PCSX2 decode of the same page is the bottom ~10 texel rows (y>=240): PCSX2 shows coloured gradient rows (red/orange then solid green at right) where the recomp shows pale/dark strips, and the bar fill samples row 250 (t/q 0.978) giving grey (228,228,228). These rows are written dynamically (life/stamina amounts), so the suspect is whatever writes them. Experiment: GifArbiter::drain() stable-sorts a frame's packets by path (PATH1 draws before PATH2/PATH3 uploads); a FIFO-order build produced a byte-identical-looking fight frame (try/scratch/p47/run3), so the sort is not the cause here (it is still a fidelity hazard, tracked as a note, not a ticket yet). NEXT: log every write that touches VRAM block range of page 12816 rows 240-255 during one frame (host-to-local IMAGE transfers with DBP/DPSM/RRW/RRH/DSAX/DSAY, local-to-local transfers, and draws whose FRAME fbp/psm aliases that range) and compare with what the game intends (the bar fill is likely produced by a GS draw into the atlas or by per-frame row uploads); then decide if the defect is a missing guest call, a mishandled transfer (DSAX/DSAY, PSMT8 odd RRW) or alias rendering. 2026-11-07 EVIDENCE round 3 (GS probes saved as try/scratch/p47/p47-gs-probe3.diff and reverted; tools texdump/clutdump/idxdump are local scratch in try/scratch/p47/tex). (1) Writers of the HUD atlas: over a 140 s replay the only transfers into blocks 12816..13071 are one 16x16 CT32 CLUT-sized upload at 12812 and ONE 256x256 PSMT8 upload at 12816; the HUD CLUT 13072 is uploaded once (the 60th 16x16 upload). Nothing writes the atlas or CLUT during the fight, so the bar rows are static asset data and the VRAM/palette content is not the cause (the GS.bin vs recomp differences are layout artefacts of reading GS.bin: the same 64 of 256 logical CLUT entries differ for both the HUD and the stage CLUT, 192 match). (2) Inputs are identical: the 34 HUD list entries (NEXT tag + 15-qword header) match PCSX2's by relocated address and differ only by tiny time-varying floats (43a00007 vs 43a00006, 45aed000 vs 45aec800); the static HUD chains match for 0x300 bytes each; the bar vertex data carries no per-vertex colour (xyz+w, then s/t/q), so colour comes from the header multiplier, which matches. (3) Per-pixel write history at screen (100,25), fbp 0: clear (0x80000000); stage 11516 -> fed1883a (blue); sky 10476 z-fail; z-clear sprite (tbp 12036, test 3200f, AFAIL ZB_ONLY) sets stored z to 0; HUD tbp 12816 src (228,228,228,a128) z=161880 passes (stored 0), result 80e4e4e4 (grey); HUD tbp 12816 src (200,68,38,a127) z=161863 FAILS (stored 161880, ZTST GEQUAL, test 5000f); untextured HUD plate src (62,75,88,a75) z=161846 FAILS. So the HUD layers are emitted with DECREASING z in draw order while the game uses GEQUAL: only the first layer survives. In PCSX2 the later layers must pass (the bar is yellow, which is neither of the two rejected colours, so even the combination is UNVERIFIED). HYPOTHESIS (UNVERIFIED): the z the VU1 program produces for these 2D HUD models is wrong (sign/offset/rounding in the z path: FTOI, the clip/z scale constants such as 45aed000, ADDx/MADD order) or the VU1 STQ/xyz colour path differs; since list headers and chains are identical, the defect is in VU1 execution (or GS z handling), which P40 only validated on one stage batch (1020/1024 qwords, 4 differing XYZ/ST in one triangle). NEXT: reproduce one HUD batch offline: take the recomp RAM dump s.ram (list entry at 0x120a590 with chain 0x1356830, header words 0x120a5a0.., program at VU1 code dump s.vu1code), run our VU1 on it (P40 harness try/scratch/p40/vu1rerun.cpp pattern: UNPACK the header + chain data into VU1 memory at TOP, MSCNT) and hand-evaluate the z of the output with the program's math (disassemble with tools/vudis.py); compare with the 161880/161863/161846 seen; derive what z PCSX2 must have produced for yellow to appear (increasing z with draw order). 2026-11-08 EVIDENCE round 4 (one-off harness try/scratch/p47/vu1/hudrerun.cpp links libps2_runtime.a; program listing try/scratch/p47/vu1/prog.txt from s.vu1code via tools/vudis.py). (1) VU1 z is NOT the cause: rerunning the HUD strip batch (list entry 0x120a590 header 13 qw at VU 0, chain END data 0x1356860 10 qw at TOP, MSCAL 0 then MSCNT) through our VU1 gives XYZF2 z=0x27858=161880 (ftoi4 of the transformed z), exactly the value seen in-frame; the decreasing z per layer comes from the identical guest vertex data, so the GEQUAL draw order is the game's intent: the FIRST layer (fill, tbp 12816) is the visible front layer, the later red (200,68,38) and plate (62,75,88) layers are meant to be hidden behind it. The bug is therefore the fill texel/colour itself, not depth. (2) Colour path of the program (0x0000-0x0320): batches with vi6!=1 (first qword) compute vf29 = min(chain colour * 128 * header qw1, 128) then ftoi0; strip batches (vi6==1, path 0x01a0) never load vf29 and store the carried-over vf29 as every vertex RGBA. The HUD chain at 0x1356830 is REF 8 qw @0x13567b0 (vi6=0: A+D CLAMP_1 and TEX0_1 = 0x4006620621313210 i.e. tbp 12816 tbw 4 PSMT8 256x256 TCC1 MODULATE cbp 13072 CSM1 CSA0 CLD2, colour (1,1,1,128.0) -> vf29 = 128) then END 12 qw (the strip). The min(,128) clamp means vertex colour cannot exceed 128, so modulate cannot turn the grey texel (228) into yellow (255,254,9): the fill texel itself must be yellow on PCSX2. (3) Texel: s/q 0..0.5, t/q 0.979 (row 250, index 0xd6=214 in the recomp page); the recomp CLUT entry 214 is grey; yellow entries in both CLUT dumps are 197,205,209,212,218,221,223,240 and no row of the recomp page (nor of the unreliable GS.bin decode) is dominated by them. The whole HUD crop shows the same class of fault (portrait rim, 'MARK OF THE' plate purple instead of orange, RYU text and R2 badge garbled), consistent with wrong texel indices or CLUT mapping rather than depth. NEXT: obtain a trustworthy PCSX2 oracle for page 12816 + CLUT 13072 (P39 or the GS freeze format: read PCSX2's GSState freeze layout instead of guessing offsets), then compare the index at (u 0..128, v 250) and the CLUT entry; alternatively verify the PSMT8 IMAGE upload byte order (host->local, 256x256, BITBLTBUF dbw 4) against the GS manual swizzle with a synthetic upload test. 2026-11-08 EVIDENCE round 5 (live PCSX2 via DebugServer; dump try/scratch/p47/oracle/pcsx2_atlas_src.bin). (1) GS layout is right: the vendor PSMT8 blockTable8/columnTable8 match the GS reference tables, swizzleClutIndexCSM1 swaps bits 3/4, LoadClutUnlocked reads the CSM1 16x16 CT32 CLUT through it. (2) Source data is identical: the atlas source (recomp 0x132e7a8, PCSX2 0x1099ae8, +0x294cc0) and the CLUT source (recomp 0x133e7b8) are byte-identical between recomp and live PCSX2 RAM over 64 KiB + 1 KiB; recomp VRAM page 12816 equals that source row for row, and CLUT 13072 equals its source except entries 0-1. (3) So with the same t (row 250, index 0xd6 -> grey e2e2e2 in the true palette) PCSX2 would also draw grey: the yellow fill on PCSX2 cannot come from this texel. Yellow palette entries (162,169,174,177,178,197,200,205,212,218,221,223) occur only in atlas rows 0-31 (169: 2604 texels). PCSX2 must therefore sample different texture coordinates or draw the fill with another primitive; the recomp t/q comes from the guest vertex data through a VU1 path we reran (round 4). UNVERIFIED which. (4) Minor separate defect (UNVERIFIED cause): the first 8 bytes of the atlas and CLUT in recomp VRAM are 00000000 40000051 instead of the source bytes (acac... in both RAMs); the GS.bin '64 differing CLUT entries' are exactly x%8 in {0,1} columns, a GS.bin parsing artefact. NEXT: get PCSX2 ground truth for the HUD fill draw: record a PCSX2 GS dump (.gs, packet stream + register state) at the fight and decode the TEX0/ST/XYZ of the draw covering (100,25), then compare with ours (s/q 0..0.5, t/q 0.979, tbp 12816). 2026-11-08 EVIDENCE round 6. PCSX2 UI access was declined, so no GS dump; the DebugServer reads EE RAM only (VU memory at 0x1100C000 reads as zero) and the live emulator was not at the fight (list entry address held other data). Used the reference save state's VU1 data (try/scratch/p44/p2s/vu1Memory.bin, the PCSX2 fight frame) instead: its leftover XGKICK buffers hold real HUD output (z 161663..161979, plate colour (63,76,89,76) vs our (62,75,88,75), other quads colour 128), but NOT the life-bar fill batch, so it cannot show the fill's ST/TEX0. Facts this round: (a) the strip ST is ST = (u,v)*q with header rows vf9..vf11 = identity (header qw 12-14), so t/q = v = 0.979 comes straight from the guest chain data (0x1356830 chain, vertex qw 3f000000 3f7a9fbe 3f800000), which matches PCSX2 RAM; (b) palette: index 0x47 = (201,69,39) is the red layer texel, 0xd6 = (226,226,226) the fill; no atlas row near 250 (shifted or not) maps to yellow; yellow indices occur only in rows 0-31. Since VU1, chain data, atlas and CLUT all match PCSX2 and the clamp limits vertex colour to 128, how PCSX2 produces yellow there is still UNVERIFIED; remaining candidates: a different TEX0/CLUT reaching the GS for the fill on PCSX2 (e.g. TEX0 from another A+D batch earlier in PATH ordering; PCSX2 leftovers show TEX0 tbp 0x3314=13076), or a draw we never emit. NEXT (needs the user): a PCSX2 single-frame GS dump at the fight (PCSX2 UI), decode the draw covering the bar. 2026-11-08 ROOT CAUSE (round 7, offline-verified; fix NOT applied because Port / Static recomp was claimed by another agent). Oracle: PCSX2 GS dump ~/Library/Application Support/PCSX2/snaps/...20261025124551.gs.zst (fight frame, yellow bar), copied to try/scratch/p47/gsdump/ with a one-off parser (parse.py/parse2.py). The dump's GS stream for the bar is identical to ours (draw 3187: TEX0 0x4006620621313210 tbp 12816 cbp 13072, t/q 0.979, RGBA 128, z 161881, TEST 5000f; then the red layer z 161864 and plate z 161847, same order), and no upload touches 12816..13072 during the dump. GS freeze layout: the VRAM in the dump state (and in a .p2s GS.bin) starts at state offset 441 (CT32 CLUT entries land at their native addresses there); the old '+409/+423' guesses were wrong. CAUSE: the game sends the atlas and CLUT through GIF DMA REF tags whose ADDR is not qword-aligned (atlas 0x132e7a8, CLUT 0x133e7a8, both = 8 mod 16). The DMAC ignores the low 4 bits of tag ADDR; the vendor runtime keeps them (ps2_memory.cpp decodeDmaTag line ~210 'out.addr = (tag>>32)&0x7FFFFFFF' and the chain walker line ~1441), so every such upload lands 8 bytes late: VRAM gets 8 junk bytes first (the '00000000 40000051' seen in CLUT entries 0-1) and the palette is rotated by 2 storage entries. Offline check on s.ram: with addresses masked to 16 bytes the fill texel (index 0xd6) decodes to (252,253,9) yellow (PCSX2 shows about (255,254,9)); unmasked it is (226,226,226) grey, exactly the symptom. This plausibly also explains P45/P46 (stage holes, fighter colours) and the garbled HUD text, UNVERIFIED until re-captured. FIX: try/scratch/p47/p47-dma-tag-addr-align.patch (mask both tag ADDR decodes with 0x7FFFFFF0, matching the MADR mask at line ~1600). NEXT: when the row is free, apply it as tools/ps2recomp-dma-tag-align.patch, rebuild ps2_runtime and the probe, re-capture the gated fight frame and compare hud_rec vs hud_ref (and the P45/P46 regions)."
   },
   {
    "id": "P48",
    "order": 33,
    "phase": "Q3",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "P34"
    ],
    "row": "Port / Static recomp",
    "read": [
     "P34 note (docs/port-backlog.js)",
     "try/scratch/p34/sample.txt"
    ],
    "title": "Recomp speed: GS CPU rasteriser hot paths (SampleTexture, WritePixel, ReadTexture)",
    "description": "About 45% of active time in the menu scene: GSCpuBackend::SampleTexture (per-pixel lambda), WritePixel, Submit and GSMem::ReadTexture. Candidates (UNVERIFIED): hoist per-draw state out of the per-pixel path, nearest-filter fast path for 1:1 and constant-s triangles, texture page cache hits, skip depth/alpha work when state makes it a no-op, scanline spans instead of per-pixel calls. Vendor code under tools/compilers/ps2recomp is a local checkout: carry any change as a patch in tools/ (like tools/ps2recomp-dbuff-fb1.patch). Must stay pixel-identical (compare PNGs of the P44 scene capture before and after).",
    "done_when": "Menu-scene flips/s measured before and after (same 40 s pad script, memory cards in cwd); GS share in `sample` drops; PNG of the scene capture is byte-identical."
   },
   {
    "id": "P49",
    "order": 34,
    "phase": "Q3",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "P34"
    ],
    "row": "Port / Static recomp",
    "read": [
     "P34 note (docs/port-backlog.js)",
     "try/scratch/p34/sample.txt"
    ],
    "title": "Recomp speed: VU1 interpreter pipeline scheduling cost (commitReadyPipelines, calculatePairReadyCycle)",
    "description": "About 25% of active time: VU1Interpreter::commitReadyPipelines runs every cycle and calculatePairReadyCycle/markPairWrites for every instruction pair, plus the FMAC exact-result path. Candidates (UNVERIFIED): skip pipeline bookkeeping when no write is pending, cache decoded pairs and their hazard info per PC, fast path for straight-line code without XGKICK/divide in flight. Output (GIF packets) must stay identical.",
    "done_when": "VU1 share in `sample` drops and menu-scene flips/s improves; GIF output hash of the P44 scene capture is unchanged."
   },
   {
    "id": "P50",
    "order": 35,
    "phase": "Q3",
    "size": "S",
    "status": "Backlog",
    "depends": [
     "P34"
    ],
    "row": "Port / Static recomp",
    "read": [
     "P34 note (docs/port-backlog.js)",
     "try/scratch/p34/sample.txt"
    ],
    "title": "Recomp speed: IOP emulation scheduling (IopKernel::beginNextReady, nextWakeCycle)",
    "description": "About 17% of active time in IopKernel::beginNextReady and nextWakeCycle, which scan thread/timer lists every slice. Candidates (UNVERIFIED): keep a sorted ready queue or next-wake cache, longer IOP slices when only sleeping threads remain.",
    "done_when": "IOP share in `sample` drops with unchanged IOP/RPC behaviour (same boot and menu reach as before)."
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
   "P34",
   "P35",
   "P41",
   "P42",
   "P43",
   "P44"
  ]
 },
 "archive": "archive/port-backlog-done.js"
};
