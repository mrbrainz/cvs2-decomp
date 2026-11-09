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
    "id": "P53",
    "order": 43,
    "phase": "Q3",
    "size": "M",
    "status": "In progress",
    "depends": [],
    "row": "Port / Static recomp",
    "read": [
     "port/recomp/sound_hle.cpp",
     "port/shims/host_snd.c",
     "docs/assets.md sound"
    ],
    "title": "Wrong move voice/SE lines in live fights (sound HLE id mapping)",
    "description": "User live run 2026-11-09 (Ryu): Hurricane Kick plays the Shoryuken voice line; Shoryuken plays no sound; Hadouken plays a sound that is not a move line. Points at a wrong request-to-sample mapping (bank/index offset or wrong pack) in the sd*N HLE (sound_hle.cpp -> host_snd). UNVERIFIED: cause not traced; capture the sd*N request ids per move and compare with the voice pack index.",
    "done_when": "Ryu Hadouken, Shoryuken and Hurricane Kick each play their own voice line in a live run; request ids per move recorded with addresses.",
    "note": "2026-11-09: cause found and fixed, awaiting user live check. PCSX2 (DebugServer, conditional bp on sdRequestN 0x304660, a0==0x33): real game sends id 0x19 for Ryu's Hurricane Kick, same as the port (caller CpSnd_pl_vo_Req 0x2BD3F0 <- pl_chr_tbl_sd 0x2BEBD0, data code 0x3019); real tsb2_005528D0 slot-3 table matches our pack. User labels of rendered Tseq entries: 0x18 Hadouken, 0x19 Tatsumaki, 0x1A Shoryuken short. Fix: host_snd.c tmsndRequest plays Tseq[id] instead of Tseq[rec[9]] (rec[9] meaning UNVERIFIED; IRX path not traced). Offline renders of ids 0x18/0x19/0x1A match those lines byte for byte; make -C port test OK; gated replay md5 b99a81399f97a0ee5bb0f2e06cd3b648, fight 30.0 flips/s. Also affects stage/system SE whose rec[9] != id (system pack 23 of 94 records). Code landed inside another session's commits 413653de (host_snd.c) and b98d6b49 (sound_hle.cpp caller logging).",
    "origin": "user live run 2026-11-09"
   },
   {
    "id": "P54",
    "order": 44,
    "phase": "Q3",
    "size": "M",
    "status": "Backlog",
    "depends": [],
    "row": "Port / Static recomp",
    "read": [
     "docs/port-backlog.js P52 note",
     "port/recomp/probe.cpp"
    ],
    "title": "Ryu sprite disappears/flickers on Nairobi stage (not reproduced by script)",
    "description": "User live runs 2026-11-09: on Nairobi (C groove, Ryu vs Kyo) Ryu disappears and reappears as he moves across the stage. Not tied to Hadouken. User report: after Hurricane Kick, Hadouken, Shoryuken, then moving while attacking (forward+punch, jump+punch), Ryu vanishes on the Shoryuken and the glitching starts; repro is not consistent live. UNVERIFIED hypotheses: GS depth test in port/recomp/gs_raster.cpp:414-446 ignores TEST.ZTE (bit 16) and does not clamp z to the Z buffer format; or scissor/clip against the 3D stage.",
    "done_when": "After Hadouken the player stays visible in a live run and a scripted repro; cause recorded with addresses.",
    "note": "2026-11-09 ON HOLD (user). Scripted repros (try/scratch/p54/run.sh, NAIROBI=1 adds three stage-select Ups and shifts later inputs +36 flips; CVS2_PROBE_PNG_FLIP=list from 851fc27a) did not reproduce: ice Hadouken r1, Nairobi Hadouken n2, Nairobi walk right w1 and left w3, weave-off field pairs w2 (Ryu drawn in all frames 2800/2801/2920/2921). Shoryuken sequence s1 (srk_seq.txt) started but not reviewed. Next: a recorded live input session (live recording + per-port script) to get a deterministic repro.",
    "origin": "user live run 2026-11-09"
   },
   {
    "id": "P55",
    "order": 45,
    "phase": "Q3",
    "size": "S",
    "status": "Ready",
    "depends": [],
    "row": "Port / Static recomp",
    "read": [
     "port/recomp/init_thunks.cpp thunk_flMeltTransTerminate"
    ],
    "title": "Live run stops: flMeltTransTerminate frees a guest malloc block",
    "description": "User live run 2026-11-09 (Nairobi, after about 6500 flips) stopped with FIRST UNIMPLEMENTED: flMeltTransTerminate: free of a guest malloc block 0x121820. thunk_flMeltTransTerminate (init_thunks.cpp:60-69, replaces 0x1452A0) only accepts null pointers at 0x4706C0/0x4706D4 because the probe arena replaces guest malloc. Find where those pointers are allocated (address + allocator), then free/no-op them correctly and zero both as the guest does. UNVERIFIED trigger: a melt screen transition (round or match end).",
    "done_when": "The allocation site of 0x4706C0/0x4706D4 is recorded; the thunk handles non-null pointers; a run through a round end continues past the transition; gated replay md5 unchanged.",
    "origin": "user live run 2026-11-09"
   }
  ],
  "completed_ids": [
   "P01",
   "P02",
   "P03",
   "P05",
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
   "P52"
  ]
 },
 "archive": "archive/port-backlog-done.js"
};
