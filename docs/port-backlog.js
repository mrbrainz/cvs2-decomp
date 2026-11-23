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
    "done_when": "Per-screen diff report; mismatches listed with the responsible shim.",
    "note": "2026-11-09 PAUSED (user), 1372d3b4: sync rule = k flips after Sys[1..3] first equals a,b,c (title 1,1,0 at recomp flip 568). Recomp side done and deterministic: CVS2_PROBE_PNG_AFTER=1,1,0:46,150,400 (two runs byte-identical). PCSX2 side: tools/pcsx2_frames.py --sys 1,1,0 --k 46 (conditional flFlip breakpoints; ~8 min to the title under the debugger), then PCSX2 F8 with ScreenshotSize = 2 (internal res, aspect uncorrected; restore to 0 after). Boot differs: the PCSX2 memory card has no CvS2 system file, so the game waits at a create-system-file prompt (answer NO with Cross = K; needs PCSX2 in front, background keys are ignored) while the recomp mc0 autoloads its file (options may differ). PCSX2 applies 1 built-in game patch (EnablePatches; widescreen/no-interlace off). No PCSX2 frame captured yet: both PCSX2 sessions shut down after 10-14 min before the screenshot. Next: capture title k=46/150/400 on PCSX2 (try k-1 too), then menu/char select with pad input on both sides, diff report."
   },
   {
    "id": "P83",
    "order": 10.95,
    "phase": "Q5",
    "size": "M",
    "status": "In progress",
    "depends": [
     "P80",
     "P82"
    ],
    "row": "Port / Render/draw",
    "read": [
     "docs/title-color-p82.md",
     "docs/title-projection-p81.md",
     "port/shims/host_draw.c"
    ],
    "title": "Match title GS pixel rules at aligned flip 760",
    "description": "Compare controlled same-frame guest and native title pixels after the vertex-color, draw, sampler, and CPU/HAL alpha corrections. Identify and fix confirmed GS raster, texture, and blend-rule differences behind the remaining RGB mismatch.",
    "done_when": "A same-frame pixel breakdown attributes the remaining mismatch to specific draw or pixel rules; confirmed renderer differences are corrected or documented as explicit unsupported modes; aligned RGB diff and two deterministic 60-flip fixtures are recorded.",
    "origin": "2026-11-21 P82 residual GS pixel parity boundary",
    "note": "2026-11-22, 21d8f03d: GS triangle Gouraud truncation and derived third barycentric weight corrected in CPU path; SDL3 HAL native fragment colour truncates. Controlled pixel regression, two deterministic 60-flip fixtures, port test, gputest and comparator tests passed. Aligned flip-760 RGB diff CPU 271015 -> 269349, HAL 270822 -> 270717, CPU/HAL 158460 -> 165118. 2026-11-22, 2ffaff81: Guest base-0 draw trace identified context-2 additive ALPHA=0x80_00000029/TEST=0x5000F for ten logo triangles (native materials 9 and 2); native had ordinary 0x44 blend. Corrected title routing, removed dark plate. Two fresh 60-flip CPU/HAL fixtures deterministic (frame58 SHA-256 CPU 6e6d92ff, HAL fff32916); aligned RGB diff CPU 267954, HAL 269397, CPU/HAL 164983. CPU mean absolute RGB fell (20.516,17.579,12.937) -> (7.895,7.147,4.925). Full port test passed. Guest field replay versus native >8 RGB count fell 36353 -> 20312; guest replay/reference remains 5120. Remaining: attribute the 267954 CPU/269397 HAL RGB-different pixels, including stone lighting and field replay residual, to specific draw or pixel rules. 2026-11-22, 739122fd: 60-frame timing sweep found native frame55 has lower whole-image mean RGB error than frame58 (5.570 vs 6.656), but stone material16/TEXR2 geometry alignment worsens (187 vs 475 of 568 centroids within 2 field pixels). Frame58 retained provisionally. 2026-11-22, 8f4e62be/7ef2ebaf: Native frame57 is the same-state match: all 568 material16/TEXR2 stone centroids within 2 field pixels, first triangle vertices within 0.06 field pixel, and fade-sensitive material0/1/2 colors exact. Rebased aligned flip760 RGB diff CPU 267101, HAL 269013, CPU/HAL 164764; odd-field guest replay versus native >8 RGB 16285. Most CPU/reference differences (214932) and CPU/HAL differences (159737) are 1-8 levels. Material0 remains 49 native vs 51 guest triangles with divergent geometry and guest U/Q +28/256; a scratch native U shift did not improve the replay or displayed diff, so was not retained. Remaining: attribute 16285 >8 odd-field replay/native pixels and the small-delta field/presentation errors to specific draw or pixel rules. 2026-11-23, 2021ad7a/0a94e56d: Corrected capture POST timing by snapshotting the first field after the submitting run and before target reuse. A transition-gated capture has 1567 base-0 draws byte-identical to the prior sync capture and a fully non-black 640x224 POST. SDL3 Metal replay versus this GS POST has 120186 pixels at delta 1-8, only 5 >8 (all within 0.006 field pixel of triangle edges). Native frame57 odd rows versus POST: CPU 16411 >8, HAL 16050 >8; POST versus displayed odd rows 3908 >8, separating presentation. Material 0/1/16/17 omission masks touch 3950 of the 16411 CPU/POST >8 pixels; 12461 remain outside those masks. The five replay outliers suggest edge coverage; the large small-delta and native draw-stream residuals remain to attribute. See docs/port_hal_spike.md. 2026-11-23, 8f369881: Corrected native CPU triangle Z test/write to round interpolated depth like GS for positive title Z. Port test and two 60-flip CPU/HAL fixtures passed and were deterministic. Only one frame57 pixel changed (blue 10->11); aligned RGB-different counts remain CPU 267101, HAL 269013, CPU/HAL 164764, and CPU odd rows versus GS POST remain 16411 above 8. P83 remains in progress for draw-stream and small-delta pixel attribution; see docs/port_hal_spike.md. 2026-11-23, d246b881: GS-capture SDL3 Metal linear sampling now uses four point texels and integer channel rounding, reducing direct flip760 GS POST RGB-different pixels 120191 -> 119100 of 143360 (five >8 unchanged). Of 7824 replay pixels changed, 4075 moved closer to POST by maximum-channel delta and 154 farther. Native title rules=0 is byte-identical; aligned RGB counts remain CPU 267101, HAL 269013, CPU/HAL 164764. Port test, gputest, and two deterministic 60-flip CPU/HAL title fixtures passed. P83 remains in progress for the remaining small-delta and native draw-stream differences; see docs/port_hal_spike.md."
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
    "title": "Cross-host determinism on translated x64 VMs",
    "description": "Replay the same recorded input on macOS arm64 and x64 user-mode probe builds in the Windows 11 ARM and Debian 13 ARM VMware Fusion guests. Use Windows built-in x64 emulation and a documented Debian x86-64 user-mode translator. Compare per-flip PLW/Sys state hashes and reference-renderer frame hashes; record executable, translator, guest OS and input identities.",
    "done_when": "The same scripted boot-to-fight loop produces identical Sys and both PLW hashes on macOS arm64, Windows 11 ARM with x64 translation, and Debian 13 ARM with x86-64 translation. Frame hashes are compared and any differences explained. Record the guest/translator versions and reproducible run commands.",
    "origin": "User 2026-11-05: cross-platform (Windows/Mac/Linux) + plugin architecture + PSP sharing",
    "note": "2026-11-20 PAUSED (user): probe records per-flip Sys, both PLW and reference frame hashes; deterministic boot-to-fight pad script and comparator added. Two macOS arm64 runs matched all 2100 flips and frame hashes; fight at flip 1773. Scope changed to the two ARM VMs with x64 user-mode translation; native x86-64 validation moved to P63. VM work stopped after guest toolchain inventory (Debian had no translator/compiler; Windows had Python and Git only)."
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
    "id": "P59",
    "order": 48,
    "phase": "Q1",
    "size": "M",
    "status": "Backlog",
    "depends": [],
    "row": "Port / Static recomp",
    "read": [
     "port/recomp/README.md FPU (P07)",
     "port/FLIB.md Session 51 PRIM 0x7D source"
    ],
    "title": "Per-vertex fog F bit-exact against PCSX2 (VU1)",
    "description": "Split from P57. F = ftoi4(max(0, min(255, (vf9.x - w) * vf9.y * 255))) is computed in VU1 microcode (runtime VU1 core, FE_TOWARDZERO). Capture one fogged batch in PCSX2 (VU1 input packet: vertices, matrices, vf9) and run the same input through the recomp VU1 path, comparing the XYZF2 F lanes.",
    "done_when": "F lanes of one captured fogged batch match PCSX2 bit for bit, recorded as a repeatable check."
   },
   {
    "id": "P61",
    "order": 50,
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
    "id": "P63",
    "order": 51,
    "phase": "Q8",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "P27"
    ],
    "row": "Port / Game slice / build",
    "read": [
     "port/recomp/README.md Determinism replay",
     "port/tools/determinism.py",
     "docs/port-backlog.js P27"
    ],
    "title": "Native x86-64 Linux and Windows determinism validation",
    "description": "Replay P27's recorded boot-to-fight input with native x86-64 probe builds on real Linux and Windows x86-64 hosts or native x86-64 CI runners with the disc data available locally. Compare per-flip Sys, PLW and reference-renderer frame hashes against the macOS arm64 baseline and the translated-VM results.",
    "done_when": "Native Linux x86-64 and Windows x86-64 replays reach the fight and match the baseline state hashes over the full scripted loop; frame differences are measured and explained; reproducible CI runs where the disc is locally available."
   },
   {
    "id": "P65",
    "order": 52,
    "phase": "Q5",
    "size": "L",
    "status": "Backlog",
    "depends": [
     "P76"
    ],
    "row": "Port / Game slice / build",
    "read": [
     "port/READINESS.md section 6 native slice",
     "port/README.md Limits",
     "docs/archive/port-backlog-done.js P76"
    ],
    "title": "Native cold boot to title entry",
    "description": "Initialize the native game from launch using local disc and save data, host middleware, and explicit fallback for unmatched game bodies. Reach the documented P64 title-entry state through startup code without loading its fixture. Log each reached boundary and make missing behavior fail visibly.",
    "done_when": "A fresh native launch reaches the P64 title-entry state twice with the same Sys, PLW and title-state hashes; the boot log identifies all native, shim and fallback calls and contains no unexpected holes.",
    "origin": "User 2026-11-20: add desktop-port work after P64"
   },
   {
    "id": "P66",
    "order": 53,
    "phase": "Q5",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "P73"
    ],
    "row": "Port / Game slice / build",
    "read": [
     "docs/port-backlog.js P73",
     "port/FLIB.md pad decode",
     "port/README.md Limits"
    ],
    "title": "Native title input and menu transition",
    "description": "Feed a scripted Start press and menu directions through host pad decoding and the real native title/menu game path from the P64 entry state. Promote reached game and middleware behavior instead of replacing the transition with a scripted scene change.",
    "done_when": "The same input script moves from title to the first menu and selects one option on two native runs; mode changes, selected item and frame hashes are stable, and reached unexpected holes fail visibly.",
    "origin": "User 2026-11-20: add desktop-port work after P64"
   },
   {
    "id": "P67",
    "order": 54,
    "phase": "Q5",
    "size": "M",
    "status": "Backlog",
    "depends": [
     "P73",
     "P66"
    ],
    "row": "Port / Audio",
    "read": [
     "port/README.md Limits",
     "port/FLIB.md audio sections",
     "port/shims/host_snd.c",
     "port/tests/test_host_snd.c"
    ],
    "title": "Game-driven title music and menu sound",
    "description": "Connect reached sd*N and ADXT_* game calls to the host audio path and local disc assets during the native title/menu sequence. Preserve game-requested start, stop, volume and timing behavior; report unsupported audio calls.",
    "done_when": "A native title-to-menu run plays title BGM and one menu effect from game calls, produces a non-silent captured PCM trace with stable sample count and event timing on two runs, and reports no reached silent audio stubs.",
    "origin": "User 2026-11-20: add desktop-port work after P64"
   },
   {
    "id": "P68",
    "order": 55,
    "phase": "Q6",
    "size": "L",
    "status": "Backlog",
    "depends": [
     "P65",
     "P66",
     "P74"
    ],
    "row": "Port / Game slice / build",
    "read": [
     "port/READINESS.md section 6 native slice",
     "port/FLIB.md 3D sections",
     "port/tests/test_host_clay.c",
     "docs/port-backlog.js P65 and P66"
    ],
    "title": "First native fight loop with 3D stage",
    "description": "From the native boot and menu path, load one fixed character pair and stage, then execute the real game update and clay/motion stage paths for 60 fight flips under scripted input. Inventory and implement the reached game and host boundaries in the native port.",
    "done_when": "A native run reaches one fight, accepts scripted movement/attack input for 60 flips, renders the selected 3D stage and fighters through the host pipeline, and repeats the same state and frame hashes on a second run with no unexpected holes.",
    "origin": "User 2026-11-20: add desktop-port work after P64"
   },
   {
    "id": "P69",
    "order": 56,
    "phase": "Q4",
    "size": "M",
    "status": "In progress",
    "depends": [
     "P74"
    ],
    "row": "Port / Render/draw",
    "read": [
     "docs/port_hal_spike.md P60 front end and known limits",
     "port/shims/host_gpu_front.c",
     "port/tests/test_host_gfx.c"
    ],
    "title": "CPU and GPU mixed-frame coherence",
    "description": "Exercise native title frames that mix CPU framebuffer access with PortHalGpu draws. Resolve the documented alpha-above-0x80 and readback/re-upload differences, including clear and subsequent blended draws, while retaining the headless CPU reference path.",
    "done_when": "A repeatable native title-frame capture compares CPU and GPU RGBA output after mixed writes and readback; alpha clear/readback cases match, remaining pixel differences have explicit measured bounds and regression checks, and frame hashes are stable across two runs.",
    "origin": "User 2026-11-20: add desktop-port work after P64",
    "note": "2026-11-23, 8ebf84c0: Fixed lost CPU framebuffer writes before the first HAL draw. A new gpumixedtest failed before and passed after: two CPU writes, separated by HAL readback, survive nonoverlapping GPU draws. Clear RGB (17,34,51) matches, while HAL readback alpha remains capped at 0x80 versus CPU 0xFF; P80 documents why high-alpha storage/Ad blending is unsupported on the RGBA8 UNORM target. make -C port test, gputest and two deterministic 60-flip title CPU/HAL fixtures passed; aligned frame57 RGB counts unchanged CPU 267101, HAL 269013, CPU/HAL 164764. P69 remains in progress because alpha clear/readback and subsequent high-alpha blending do not meet done_when; see docs/port_hal_spike.md. 2026-11-23, 326fef85: Clear-only GPU readback now restores CPU alpha 0xFF without changing the GPU target; unchanged CPU readbacks are no longer re-uploaded. gpumixedtest failed on the old clear-alpha result and now verifies all 286720 pixels of RGBA (17,34,51,255), including after a later flip; pre-draw and post-readback CPU writes still pass. Full port test, gputest and two deterministic 60-flip title CPU/HAL fixtures passed. All 60 title HAL frames were byte-identical to the preceding P69 fixture, including frame57 hashes and aligned RGB counts (CPU 267101, HAL 269013, CPU/HAL 164764). Recheck: title frame00 already had matching CPU/HAL alpha after the earlier pre-draw upload fix. P69 remains in progress because alpha after later draws and high-alpha Ad blending are unsupported; see docs/port_hal_spike.md."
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
   "P11",
   "P12",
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
   "P82"
  ]
 },
 "archive": "archive/port-backlog-done.js"
};
