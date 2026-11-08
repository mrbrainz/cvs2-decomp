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
    "id": "P07",
    "order": 10,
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
    "order": 6,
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
    "order": 8,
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
    "order": 9,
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
    "id": "P27",
    "order": 11,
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
    "order": 3,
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
    "order": 7,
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
    "order": 4,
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
    "order": 5,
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
    "id": "P49",
    "order": 40,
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
    "done_when": "VU1 share in `sample` drops and menu-scene flips/s improves; GIF output hash of the P44 scene capture is unchanged.",
    "note": "2026-11-08 EVIDENCE (after P48): with the GS on its worker thread the fight profile (try/scratch/p49/fight.sample.txt, 8 s) shows the GS worker busy about 4,800 of 5,800 samples (WritePixel 1634, SampleTexture lambda 1427, Submit 770, SampleTexture 464, ReadTexture 304), i.e. saturated; the EE thread spent 1,632 samples in __psynch_cvwait, mostly latchHostPresentationFrame draining the GS at each flip, and its own top costs are the IOP scheduler (IopKernel::beginNextReady 1323, nextWakeCycle 718, P50) ahead of VU1 (commitReadyPipelines 822, calculatePairReadyCycle 261, run 186). Tried: asynchronous per-flip presentation (GSThreadedBackend::PresentAsync, GS::latchHostPresentationFrame(false), probe re-latches synchronously before any capture; EE at most two frames ahead; now in tools/ps2recomp-gs-perf.patch): post-gate fight 26.5 to 26.8 flips/s, scene PNG still byte-identical. CONCLUSION: VU1 scheduling is not the frame-rate limit while the single GS worker is saturated; reducing VU1 cost alone will not raise fight flips/s. Do the GS rasteriser work first (banded multi-thread raster or per-pixel cost), then re-measure this ticket. 2026-11-08 FOLLOW-UP (banded GS raster, in tools/ps2recomp-gs-perf.patch): the GS worker splits each run of consecutive draws across band threads (default min(4, cores-2), PS2_GS_BANDS overrides; band = 8-row group % N, each pixel computed from its own coordinates so output is identical); runs end at any non-draw command and before a draw that samples VRAM written earlier in the run or writes VRAM read earlier in the run (conservative page ranges). Result: menus 28 to 40.7 flips/s, scene PNG byte-identical (1ab0c86f...); the fight stays about 26-30 flips/s because the EE thread is now saturated (fight profile try/scratch/p49/fight2.sample.txt: main thread 4230/4270 busy; sceDmaSend/VU1 path 1757, flFlip vsync wait 779 of which 712 is checkpointDue stepping the IOP (beginNextReady 403, nextWakeCycle 220), game draw code ~800; band helpers ~75% idle). 2026-11-08 DEPRIORITISED (user): optimises emulated layers the native port replaces (P23); current ~27 flips/s is enough to test with."
   },
   {
    "id": "P50",
    "order": 41,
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
    "done_when": "IOP share in `sample` drops with unchanged IOP/RPC behaviour (same boot and menu reach as before).",
    "note": "2026-11-08 EVIDENCE: after the GS work (P48 + banded raster) the fight is EE-bound, and the game's vsync wait in flFlip spends 712 of 779 samples in EeScheduler::checkpointDue stepping the IOP (IopKernel::beginNextReady, nextWakeCycle): making IOP scheduling cheaper, or skipping idle waits to the next event, now raises fight flips/s directly (try/scratch/p49/fight2.sample.txt). 2026-11-08 DEPRIORITISED (user): optimises emulated layers the native port replaces (P23); current ~27 flips/s is enough to test with."
   },
   {
    "id": "P51",
    "order": 1,
    "phase": "Q3",
    "size": "M",
    "status": "In progress",
    "depends": [],
    "row": "Port / Static recomp",
    "read": [
     "CONTEXT.md Hard rules (never edit PS2Recomp)",
     "P33, P47, P48 notes (docs/archive/port-backlog-done.js)",
     "try/scratch/stock/fight_stock_2043.png"
    ],
    "title": "Stock PS2Recomp: restore fight colours, double-buffer fix and speed from our own code",
    "description": "2026-11-08 the user ruled that PS2Recomp is never edited; the three local patches were removed (dbuff-fb1 for P33 flicker, vif-direct-image for the P45-P47 colours, gs-perf for the P48 speed). On stock the gated fight capture again has wrong HUD/stage/fighter colours (VIF1 pending PATH2 image consumes the REF tag VIFcodes NOP; DIRECTHL as 8 image bytes, see P47 note), horizontal stripes when weaving (the two display buffers differ without the dbuff fix), and runs at 15 flips/s in the fight. Find workarounds outside the library: for example HLE overrides in port/recomp for the guest functions that build these packets (so the VIF stream no longer hits the library bug), our own sceGsSetDefDBuffDc override for the frame buffer layout, and a GS raster backend of our own installed through the public GS::setRasterBackend for threading. If a fix cannot be made outside the library, report it to the user (upstream issue/PR) instead of patching.",
    "done_when": "On unmodified PS2Recomp the gated fight capture matches try/scratch/p48/base colours (fight frame md5 1ab0c86f... at 224 lines with CVS2_WEAVE=0) and the fight runs at >= 30 flips/s, with no file under tools/compilers/ps2recomp changed.",
    "note": "2026-11-08 PROGRESS (all in our code, PS2Recomp checkout unmodified): (1) frame buffer: port/recomp/init_thunks.cpp overrides guest sceGsSetDefDBuffDc 0x101DF8, runs the stock stub, then moves buffer 1 (disp[0].dispfb and FRAME_1/2 A+D with non-zero FBP in the 0x330-byte sceGsDBuffDc) to one frame of pages after buffer 0 (0x70 for 640x224 CT32): weave stripes gone. (2) colours: wrapper around flPS2VIF1MakeLoadImage 0x123290 rewrites each 0x80-byte chunk so the IMAGE giftag travels in the same DIRECTHL as its pixels (CNT 5 setup, REF n+1, CNT 0); giftag+pixels are zero-copy at src-16, with the giftag written only while a wrapper around sceDmaSend 0x1024C8 runs the stock stub and the 16 bytes restored right after; conflicting chunks (later chunks of one texture) use a staging ring in guest RAM 0x1F40000..0x1FB0000 (UNVERIFIED as permanently free). A build-time-copy-only version failed: up to 5 MB of uploads are built per frame before sending (55 ring wraps, black stage). (3) speed: port/recomp/gs_worker.h GsWorkerBackend (ordered queue on one worker thread, per-command FP rounding, drains for any call returning data) installed via the public GS::setRasterBackend in probe.cpp; CVS2_GS_SYNC=1 disables. Result on the gated replay: fight PNG md5 b99a81399f97a0ee5bb0f2e06cd3b648, byte-identical to the woven capture made with the old library patches (try/scratch/p51/fight_colours_ok.png); menus 17.7 to 26.2, fight 15.0 to 26.7 flips/s, gate at t+81 s. Not reachable without editing the library: banded multi-thread raster and the texture page-cache memcpy fix (both inside GSCpuBackend), so the fight is below the 30 flips/s target. Remaining: a raster backend of our own (implement GSRasterBackend ourselves) to regain banding, or accept ~27 flips/s."
   }
  ],
  "completed_ids": [
   "P01",
   "P02",
   "P03",
   "P06",
   "P08",
   "P09",
   "P10",
   "P11",
   "P12",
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
   "P41",
   "P42",
   "P43",
   "P44",
   "P45",
   "P46",
   "P47",
   "P48"
  ]
 },
 "archive": "archive/port-backlog-done.js"
};
