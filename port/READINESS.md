# Port-readiness survey: Capcom vs. SNK 2 (PS2, SLUS_202.46)

> The recomp (port/recomp/, tools/recomp_*.py, PS2Recomp) was removed in P202 (2026-12-06). Paths to it below are history; its files are in commit d4da66e3 (`git show d4da66e3:port/recomp/README.md`).

Read-only survey. Method: the original ELF (`disc/SLUS_202.46`, symtab with 13,902 functions) is decoded directly with a small MIPS/R5900 scanner (`try/port_scan.py` + helpers), so it covers matched and unmatched functions alike (not only `asm/nonmatchings`). Call edges = `jal` only (846 `jalr` in game code are function-pointer calls, unresolved; callbacks passed to libraries are listed where visible). Library zones come from symbol names and the TU layout in `config/cvs2.yaml`. Full per-function list (addr, size, name, group, TU, call-site counts): `try/port-library-functions.csv`.

## 0. One-page summary

**The key finding: there is a Capcom middleware layer, `fl*` ("flib", 224 funcs / 89.7 KB), between the game and almost all Sony hardware APIs.** The 12.1 K game functions (2.13 MB of 3.0 MB code) contain **zero** direct GS/VIF/DMA/timer register accesses, **zero** scratchpad accesses, **zero** VU0 macro ops, **zero** VU1 uploads and no SIMD MMI ops. Everything hardware-specific is in (a) Sony libs, (b) flib, (c) the CRI ADX stack, (d) a handful of IOP-RPC wrappers.

| Layer | Funcs | Bytes | Port stance |
|---|--:|--:|---|
| Game code (pl*/pls*/pshl*/cmd/dm*/ge/ce/sel/menus/net UI/...) | ~12,126 | 2.13 MB | portable C (needs matching decomp first) |
| Capcom flib `fl*` (GS/DMA/VIF1/VU1 renderer, textures, matrices, pad, memory, timing) | 224 | 89.7 KB | **reimplement** (GL/Vulkan/SDL backend); only 77 funcs are called from outside it |
| CRI ADX (EE-GCC-built) | 793 | 89.4 KB | keep as asm in matching build; in a port replace with ~21-function shim (or CRI's PC ADX / own decoder) |
| Sony SDK (Gs, Dma, Vu0, Sif/IOP/fs, Cd, Pad, Mc, UsbKb, kernel syscalls, tty/deci2) | 473 | 66.6 KB | compat layer; game-facing surface is only ~70 funcs, nearly all via flib |
| newlib libc/libm + libgcc softfloat | 197 | 71.8 KB | use host libc; `dp*`/`fptosi` softfloat helpers are compiler intrinsics (960 call sites) |
| Game-side IOP glue (`sd*N` sound driver 40, modem `Com*` 29, ADX glue 4, Tamsoft init 4) | 77 | 9.1 KB | thin; `sd*N` is the single audio choke point |

Sony API surface a compat layer must implement (functions actually called from game/flib/glue code):
`sceGs` 13, `sceDma` 3, `scePad` 12, `sceMc` 15, `sceUsbKb` 9, `sceCd` 3, `sceSif/io` 14, kernel (`Sema`/`Thread`/`FlushCache`/`AddDmacHandler`/`SetAlarm`) 9, `sceVpu0Reset` 1; newlib 22 + 6 math; CRI ADX 21. **Total about 130 functions**, and only **~22 of the ~70 Sony ones are called from game TUs rather than flib** (Mc 15, UsbKb 9, PadSetAct* 2, Sif/Rpc via modem 3 ...). Capcom flib API used by game: 77 funcs, 47 game TUs call it (`draw_13D3E0` 64 fl-callees, `camera_142AB0` 44, `ar` 29, `flcreatetexturefrommemory` 13, `nfreload` 12).

Direct hardware touchers (non-Sony-lib): **flib only**: 5 funcs touch regs directly (`flFlip` GS 0x1200 + timer, `flInitialize` timers, `flPS2GIFSetDma` DMA + scratchpad, `flps0F00` scratchpad (sprite put), `flTransSS` scratchpad); 9 flib funcs use scratchpad (`lui 0x7000`), 6 use uncached/accelerated pointers (`lui 0x2000/0x3000`), 7 use VU0 macro mode (`flmatMul`, `flmatMul33`, `flvecApplyMat[33]`, `flvecNormalize`, `flvecOuterProduct`, `flSqrt`), 49-entry VU1 shader-param table (`flPS2SetShaderParam`) pointing into 51 VU1 microprograms (`_$Vu1Code_xxxx_yyyy`, 0x36B080-0x37C780, ~70 KB). Game side: 22 funcs with real 128-bit `lq/sq` (compiler struct copies: `camera_set_on_*_grid`, `pl1e_get_dir`, `cmd_sp_button`, ...: plain C), 3 with `mult1`-class ops, 1 `cop0` (`wait_alarm` in the net stack). Everything else is compiler idioms (see section 2).

Rendering is **well contained**: the whole 2D/3D draw path funnels through ~35 flib entry points; sprites go through `flps0F00` (cpSprPut/nfDisp_Sprite/FontPut), quads/boards through `flps0D00`, models through `flExecuteClay`/`flps0600`.

**Port difficulty ranking (easiest to hardest):**
1. **Timing/vsync: easy.** `flMISCGet*` (4 funcs), `flGetFrame`, `ADXM_WaitVsync`, `sceGsSyncV[Callback]`, `SetAlarm` (net only); game loop is vsync-paced in `main` (TU `flcreatetexturefrommemory`: `flFlip`, `begin_render`, `end_render`).
2. **Input: easy.** Game never calls `scePadRead`; it goes through `tarPADRead`/`mlPADGetALL` (TU `mflinit`) and vibration `scePadSetActDirect/Align` (TU `vib`). USB keyboard (`usbkbdm`, 9 calls) is optional.
3. **File I/O + save: easy-moderate.** Disc reads: `ADXF_Open/OpenAfs/ReadNw/Close/GetStat` (only TU `nfreload`, `FcloseForce`) + `sceOpen/Lseek/Close/Write` from flib + `fopen/fclose` (2 sites). Memory card: 15 `sceMc*` funcs, 2 TUs (`flupdate`, `pshl15`). IOP module loads (`flPS2IopModuleLoad` 16 sites) become no-ops.
4. **Audio: moderate.** Single choke point `sd*N` (24 funcs, 167 call sites from 36 TUs) -> Tamsoft IOP sound driver via RPC (not ADX); ADX only for streams (`ADXT_*` 12 funcs, called by `sd*` glue). Needs a bank/SE/stream player; sound data formats (Tamsoft packs, ADX/AHX) are the real work, not the API.
5. **Graphics: hardest.** flib is a GS/VIF1/VU1 renderer: textures in GS VRAM with PSMT4/8 swizzle + CLUT, palette ops (`flLockPalette`), render states = GS registers (`flSetRenderState` 78 call sites, TEST/ALPHA/FOGCOL/TEX1/SCISSOR), 51 VU1 microprograms for models (3D stage/props), sprite packets. A replacement renderer implementing ~35 fl entry points is feasible, but the VU1 shaders (material/lighting/clip) need re-expression in shaders, and any raw GIF/VIF data in game assets (clay models, TIM2 textures, `plbmp*` pixel access, `plDrawPixel`) needs format-aware loaders.
   Weighted shaders (ids 1 and 6, incl. the toon ramp) are unreachable from disc data: they need ConvertModelMeshAMO_WeightModel format bits 0x100000/0x200, and no on-disc AMO has weights (port/FLIB.md "Shader-key trace", session 56). Real-data weighted validation is dropped; host paths are checked against the VU reference only.
6. (Out of scope, drop) Network/modem/online: `Com*`, `lobby` (421 funcs, 77 KB), `sock/tcp/ppp/adns/dialing/search` are dead online features; stub them.

## 1. Library boundary (Sony SDK, CRI, flib)

Group boundaries and classification: by symbol-name prefix and address range. Notes: the ADX zone is 0x2EA1C0-`SurvivalDemoMain` (793 funcs incl. ADXT/ADXB/ADXF/ADXSJD/ADXM/ADXRNA/cvFs/SRD/DTR/DTX/dvCi/htCi/LSC/PS2RNA/SJ*/SVM; CRI is EE-GCC code). `game ADX glue` and `game sound driver` are Capcom/Tamsoft code that wraps IOP RPC and sits in the "game" part of the binary. `Com*` is the modem-module RPC wrapper. The `libgcc` group are compiler runtime softfloat helpers (`dpmul`, `fptosi`...), `kernel syscalls` are the 16-byte EE-kernel stubs (`syscall` ops, 137 of them).

Column legend below: `Nx[G/F/M]` = call sites from Game, flib, Mid-layer glue (sd*/Com*/Tamsnd). Library-internal calls (lib->lib) are omitted. `(B)` = function size.

### Table: library / middleware groups (function count, bytes, functions called from non-library code, call sites)
| kind | group | funcs | bytes | funcs called by game/flib/glue | call sites |
|---|---|--:|--:|--:|--:|
| flib | Capcom flib (fl*, PS2 render middleware) | 224 | 89660 | 77 | 441 |
| lib | CRI ADX middleware (ADX*/cvFs/SJ/SVM/...) | 793 | 89376 | 21 | 38 |
| lib | libc (newlib) | 112 | 35516 | 22 | 907 |
| lib | sif/iop/fs (sceSif*, sceOpen..) | 110 | 24632 | 14 | 27 |
| lib | libm (newlib math) | 38 | 21384 | 6 | 20 |
| lib | libgcc (softfloat/ll) | 47 | 14828 | 18 | 960 |
| lib | libgraph (sceGs*) | 21 | 8044 | 13 | 19 |
| lib | tty/deci2/kprintf (EE debug) | 49 | 6488 | 2 | 2 |
| lib | libcdvd (sceCd*) | 26 | 6212 | 3 | 5 |
| lib | libmc (sceMc*) | 26 | 6016 | 15 | 16 |
| lib | libusbkb (sceUsbKb*) | 27 | 5224 | 9 | 13 |
| lib | libpad (scePad*) | 29 | 4668 | 12 | 18 |
| lib | libvu0 (sceVu0*) | 42 | 3304 | 1 | 1 |
| lib | kernel syscalls (ee-kernel stubs) | 153 | 2996 | 9 | 23 |
| lib | libdma (sceDma*) | 17 | 2736 | 3 | 12 |
| mid | game sound driver (sd*N/tmsnd* -> IOP RPC) | 40 | 4784 | 24 | 167 |
| mid | modem IOP RPC wrapper (Com*) | 29 | 3608 | 12 | 30 |
| mid | game ADX glue | 4 | 452 | 2 | 4 |
| mid | Tamsoft snd IOP wrapper (ps2Tamsnd*) | 4 | 296 | 4 | 4 |

#### CRI ADX middleware (ADX*/cvFs/SJ/SVM/...): 21 functions used from game/flib/glue
`ADXM_WaitVsync`(28B) 5×[GM]; `ADXF_Close`(172B) 4×[G]; `ADXF_GetStat`(48B) 3×[G]; `ADXT_Pause`(492B) 3×[M]; `ADXF_Open`(172B) 2×[G]; `ADXF_OpenAfs`(172B) 2×[G]; `ADXF_GetFsizeSct`(48B) 2×[G]; `ADXF_ReadNw`(56B) 2×[G]; `ADXT_Stop`(96B) 2×[M]; `ADXT_SetOutVol`(20B) 2×[M]; `ps2CriadxInit`(240B) 1×[F]; `ADXPS2_ExecVint`(172B) 1×[F]; `ADXT_StartAfs`(224B) 1×[M]; `ADXT_SetOutputMono`(8B) 1×[M]; `ADXT_Init`(192B) 1×[M]; `ADXT_EntryErrFunc`(8B) 1×[M]; `ADXT_Create`(648B) 1×[M]; `ADXT_SetAutoRcvr`(8B) 1×[M]; `ADXF_LoadPartitionNw`(328B) 1×[M]; `ADXF_GetPtStat`(644B) 1×[M]; `ADXT_GetStat`(8B) 1×[M]
Game TUs calling it: nfreload

#### Capcom flib (fl*, PS2 render middleware): 77 functions used from game/flib/glue
`flSetRenderState`(1960B) 78×[G]; `flSin`(8B) 71×[G]; `flCos`(8B) 38×[G]; `flTan`(8B) 29×[G]; `flArcTan`(8B) 22×[G]; `flPS2IopModuleLoad`(220B) 16×[GM]; `flmatrMakeProjection`(116B) 10×[G]; `flReloadTexture`(776B) 8×[G]; `flClear`(264B) 8×[G]; `flmatMakeLookAt`(408B) 8×[G]; `flmatInit`(72B) 6×[G]; `flGetFrame`(20B) 6×[G]; `flAllocMemory`(20B) 6×[GM]; `flRoundOff`(8B) 6×[G]; `flmatMul`(204B) 5×[G]; `flmatRotZ33`(188B) 5×[G]; `flReleaseFrame`(16B) 5×[G]; `flps0D00`(416B) 5×[G]; `flvecrRotTransPers`(104B) 4×[G]; `flps0F00`(788B) 4×[G]; `flmatRotY33`(200B) 4×[G]; `flGetRenderState`(320B) 4×[G]; `flMemcpy`(56B) 4×[G]; `flMISCGetTimeOfDay`(20B) 4×[G]; `flmatMakeScale`(84B) 3×[G]; `flmatSetTrans`(16B) 3×[G]; `flmatCopy`(44B) 3×[G]; `flmatMakeTrans`(72B) 3×[G]; `flSqrt`(40B) 3×[G]; `flCompact`(44B) 3×[G]; `flCreateTextureFromTIM2_2`(580B) 2×[G]; `flFlip`(780B) 2×[G]; `flLockTexture`(92B) 2×[G]; `flUnlockTexture`(88B) 2×[G]; `flLockPalette`(192B) 2×[G]; `flUnlockPalette`(88B) 2×[G]; `flmatRotX33`(188B) 2×[G]; `flExecuteClay`(852B) 2×[G]; `flmatScaleFactor33`(52B) 2×[G]; `flMeltTrans`(108B) 2×[G]; `flmatrLoad`(60B) 2×[G]; `flvecApplyMat`(172B) 2×[G]; `flCreateInitMotionSetHandle`(120B) 2×[G]; `flGetHierarchy`(352B) 2×[G]; `flGetHierarchyNum`(48B) 2×[G]; `flReleaseInitMotionSetHandle`(32B) 2×[G]; `flMeltTransUpdate`(8B) 2×[G]; `flMeltTransInitialize`(56B) 2×[G]; `flMemset`(104B) 2×[G]; `flMISCGetMicroSecond`(8B) 2×[G]; `flPS2SetDispalyXY`(176B) 1×[G]; `flUpdateSSPalette`(244B) 1×[G]; `flmatRotXYZ33`(84B) 1×[G]; `flmatSetXYZ33`(252B) 1×[G]; `flps0600`(816B) 1×[G]; `flPow`(8B) 1×[G]; `flMeltTransChangeData`(72B) 1×[G]; `flPS2ConvertAlpha`(128B) 1×[G]; `flReleasePaletteHandle`(168B) 1×[G]; `flReleaseTextureHandle`(168B) 1×[G]; `flCreateTextureFromMemory`(480B) 1×[G]; `flCreateTextureFromPIC_2`(872B) 1×[G]; `flCreateTextureFromBMP_2`(348B) 1×[G]; `flReleaseClayHandle`(196B) 1×[G]; `flCompactClay`(8B) 1×[G]; `flCreateClayHandle`(428B) 1×[G]; `flMeltTransTerminate`(60B) 1×[G]; `flInitialize`(2752B) 1×[G]; `flBeginRender`(16B) 1×[G]; `flEndRender`(20B) 1×[G]; `flvecApplyMat33`(148B) 1×[G]; `flMISCGetDate`(456B) 1×[G]; `flMISCGetSerialID`(28B) 1×[G]; `tarPADInit`(708B) 1×[G]; `flPADWorkClear`(52B) 1×[G]; `tarPADRead`(304B) 1×[G]; `flPADACRConf`(1304B) 1×[G]
Game TUs calling it: 47 TUs

#### Tamsoft snd IOP wrapper (ps2Tamsnd*): 4 functions used from game/flib/glue
`ps2TamsndModuleInit`(144B) 1×[F]; `ps2CriadxModuleInit`(48B) 1×[F]; `ps2TamsndInit`(72B) 1×[F]; `ps2TamsndControll`(32B) 1×[F]

#### game ADX glue: 2 functions used from game/flib/glue
`adxf_open_ck`(104B) 3×[G]; `Adx_init`(172B) 1×[G]
Game TUs calling it: flcreatetexturefrommemory, nfreload

#### game sound driver (sd*N/tmsnd* -> IOP RPC): 24 functions used from game/flib/glue
`sdStreamStopN`(56B) 58×[G]; `sdStreamFadeOutN`(120B) 22×[G]; `sdAllSoundOffN`(8B) 15×[G]; `sdStrVolumeSetN`(156B) 14×[G]; `sdRequestN`(124B) 9×[G]; `sdDemoVoiceLoadN`(136B) 7×[G]; `sdContVoiceLoadN`(112B) 6×[G]; `sdAllSeOffN`(8B) 5×[G]; `sdStVoiceLoadN`(136B) 4×[G]; `sdPlVoiceLoadN`(200B) 3×[G]; `sdStreamFadeInN`(176B) 3×[G]; `sdPortSoundOffN`(64B) 3×[G]; `sdSoundModeSetN`(60B) 2×[G]; `sdRequestEnableN`(8B) 2×[G]; `sdStreamStartN`(148B) 2×[G]; `sdSelVoiceLoadN`(112B) 2×[G]; `sdVolumeSet2N`(128B) 2×[G]; `sdOpenVoiceLoadN`(112B) 2×[G]; `sdInitN`(136B) 1×[G]; `sdSoundServerN`(76B) 1×[G]; `sdStageVoiceOffN`(44B) 1×[G]; `sdStreamPauseN`(48B) 1×[G]; `sdPanSetN`(124B) 1×[G]; `sdRequestDisableN`(12B) 1×[G]
Game TUs calling it: ad_3675B0, body, continue, cs_13B5A0, cs_151DB0, cs_2DACE0, dcon, demo, dialing, dm20_1701B0, dm20_170F70, dm21, dm22, dm23, dm24, dm25, esel, exbs, flcreatetexturefrommemory, game, gameover, here, lobby, mc, net_1A1A30, nwsetmenu_36A880, op_1A97D0, pl2a, pl_19DC50, pl_1B4C80, pl_2BD270, rank, screen, staff, svm, win

#### kernel syscalls (ee-kernel stubs): 9 functions used from game/flib/glue
`FlushCache`(16B) 8×[FG]; `SignalSema`(16B) 4×[G]; `WaitSema`(16B) 3×[G]; `CreateSema`(16B) 2×[G]; `PollSema`(16B) 2×[G]; `GetThreadId`(16B) 1×[G]; `AddDmacHandler`(16B) 1×[F]; `SleepThread`(16B) 1×[G]; `SetAlarm`(16B) 1×[G]
Game TUs calling it: ave, makebuff

#### libc (newlib): 22 functions used from game/flib/glue
`strlen`(312B) 205×[FGM]; `memset`(192B) 184×[FGM]; `memcpy`(176B) 135×[FG]; `sprintf`(112B) 123×[GM]; `strcpy`(276B) 117×[FG]; `strncpy`(444B) 46×[G]; `strncmp`(440B) 29×[G]; `strcat`(300B) 26×[FG]; `strcmp`(324B) 8×[G]; `abs`(20B) 6×[G]; `vsprintf`(84B) 5×[FG]; `strchr`(400B) 4×[G]; `strstr`(108B) 4×[G]; `printf`(80B) 3×[FG]; `strupr`(84B) 2×[F]; `__assert`(52B) 2×[FG]; `fopen`(44B) 2×[G]; `fclose`(260B) 2×[G]; `malloc`(40B) 1×[F]; `fputs`(80B) 1×[G]; `fputc`(132B) 1×[G]; `strcspn`(92B) 1×[G]
Game TUs calling it: 76 TUs

#### libcdvd (sceCd*): 3 functions used from game/flib/glue
`sceCdInit`(736B) 2×[F]; `sceCdMmode`(196B) 2×[F]; `sceCdReadClock`(248B) 1×[F]

#### libdma (sceDma*): 3 functions used from game/flib/glue
`sceDmaSend`(216B) 9×[F]; `sceDmaGetChan`(40B) 2×[F]; `sceDmaReset`(220B) 1×[F]

#### libgcc (softfloat/ll): 18 functions used from game/flib/glue
`fptosi`(140B) 673×[FGM]; `fptoui`(152B) 74×[FGM]; `fptodp`(64B) 69×[G]; `dptofp`(84B) 38×[G]; `dpmul`(680B) 29×[G]; `dpdiv`(360B) 19×[G]; `_dpfle`(36B) 12×[G]; `litodp`(184B) 11×[G]; `dpsub`(100B) 7×[G]; `dpadd`(88B) 7×[G]; `_dpflt`(32B) 4×[G]; `check_cache`(136B) 3×[F]; `lz_ext3`(156B) 3×[F]; `set_texture`(188B) 3×[F]; `calc_vertex`(1092B) 3×[F]; `_dpfge`(36B) 3×[G]; `dptoli`(148B) 1×[G]; `_d_utod`(12B) 1×[G]
Game TUs calling it: 121 TUs

#### libgraph (sceGs*): 13 functions used from game/flib/glue
`sceGsSyncPath`(788B) 4×[F]; `sceGsResetGraph`(400B) 2×[F]; `sceGsSetHalfOffset`(136B) 2×[F]; `sceGsSetHalfOffset2`(136B) 2×[F]; `sceGsSetDefStoreImage`(320B) 1×[F]; `sceGsExecStoreImage`(1676B) 1×[F]; `sceGsResetPath`(104B) 1×[F]; `sceGsSetDefDBuffDc`(740B) 1×[F]; `sceGsSyncV`(148B) 1×[F]; `sceGsSyncVCallback`(160B) 1×[F]; `sceGsSwapDBuffDc`(92B) 1×[F]; `sceGsSetDefLoadImage`(484B) 1×[F]; `sceGsExecLoadImage`(380B) 1×[F]

#### libm (newlib math): 6 functions used from game/flib/glue
`cos`(264B) 6×[G]; `sin`(244B) 6×[G]; `sqrt`(268B) 4×[G]; `atan2`(280B) 2×[G]; `sinf`(240B) 1×[F]; `cosf`(232B) 1×[F]
Game TUs calling it: flupdate, plmatinit, set_136DB0

#### libmc (sceMc*): 15 functions used from game/flib/glue
`sceMcSync`(224B) 2×[G]; `sceMcInit`(436B) 1×[G]; `sceMcGetInfo`(388B) 1×[G]; `sceMcChdir`(336B) 1×[G]; `sceMcMkdir`(52B) 1×[G]; `sceMcGetDir`(344B) 1×[G]; `sceMcFormat`(200B) 1×[G]; `sceMcOpen`(308B) 1×[G]; `sceMcClose`(180B) 1×[G]; `sceMcSeek`(212B) 1×[G]; `sceMcRead`(284B) 1×[G]; `sceMcWrite`(380B) 1×[G]; `sceMcFlush`(180B) 1×[G]; `sceMcDelete`(296B) 1×[G]; `sceMcGetEntSpace`(280B) 1×[G]
Game TUs calling it: flupdate, pshl15

#### libpad (scePad*): 12 functions used from game/flib/glue
`scePadInfoMode`(312B) 3×[F]; `scePadSetActDirect`(184B) 3×[G]; `scePadSetActAlign`(216B) 2×[FG]; `scePadGetReqState`(80B) 2×[F]; `scePadInit`(320B) 1×[F]; `scePadGetSlotMax`(104B) 1×[F]; `scePadPortOpen`(484B) 1×[F]; `scePadGetState`(120B) 1×[F]; `scePadSetMainMode`(180B) 1×[F]; `scePadInfoPressMode`(92B) 1×[F]; `scePadEnterPressMode`(84B) 1×[F]; `scePadRead`(124B) 1×[F]
Game TUs calling it: vib

#### libusbkb (sceUsbKb*): 9 functions used from game/flib/glue
`sceUsbKbSync`(144B) 4×[G]; `sceUsbKbGetInfo`(156B) 2×[G]; `sceUsbKbInit`(488B) 1×[G]; `sceUsbKbSetRepeat`(68B) 1×[G]; `sceUsbKbSetCodeType`(76B) 1×[G]; `sceUsbKbSetArrangement`(76B) 1×[G]; `sceUsbKbSetReadMode`(108B) 1×[G]; `sceUsbKbSetLEDMode`(236B) 1×[G]; `sceUsbKbRead`(208B) 1×[G]
Game TUs calling it: usbkbdm

#### libvu0 (sceVu0*): 1 functions used from game/flib/glue
`sceVpu0Reset`(92B) 1×[F]

#### modem IOP RPC wrapper (Com*): 12 functions used from game/flib/glue
`ComWrite`(140B) 11×[G]; `modem_module_initialize`(36B) 4×[G]; `ComCarrierCheck`(84B) 4×[G]; `ComATScriptSet`(456B) 2×[G]; `ComRead`(168B) 2×[G]; `ComInitialize`(60B) 1×[G]; `ComOpen`(92B) 1×[G]; `ComClose`(84B) 1×[G]; `ComFinish`(60B) 1×[G]; `ComReflush`(60B) 1×[G]; `GetPerData`(8B) 1×[G]; `get_optional_status`(36B) 1×[G]
Game TUs calling it: lobby, modem_19ADC0, net_15BA10, nwsetmenu_36A880

#### sif/iop/fs (sceSif*, sceOpen..): 14 functions used from game/flib/glue
`sceSifCallRpc`(492B) 5×[G]; `sceSifBindRpc`(320B) 4×[GM]; `sceSifInitRpc`(412B) 2×[F]; `sceSifLoadModule`(32B) 2×[F]; `sceOpen`(644B) 2×[F]; `sceWrite`(704B) 2×[F]; `sceClose`(380B) 2×[F]; `sceSifInitIopHeap`(136B) 2×[F]; `DIntr`(72B) 1×[F]; `EIntr`(24B) 1×[F]; `sceLseek`(568B) 1×[F]; `sceSifRebootIop`(272B) 1×[F]; `sceSifSyncIop`(56B) 1×[F]; `sceFsReset`(52B) 1×[F]
Game TUs calling it: ave, comsifcallrpc, makebuff, modem_2DF580

#### tty/deci2/kprintf (EE debug): 2 functions used from game/flib/glue
`EnableDmac`(104B) 1×[F]; `iWakeupThread`(148B) 1×[G]
Game TUs calling it: makebuff

### Library-internal observations
- flib (not game code) is the only caller of: all `sceGs*`, `sceDma*`, `sceCd*`, `scePadRead/Init/...`, `sceSifLoadModule/RebootIop`, `sceOpen/Write`. Game code never touches them.
- Game TUs call directly: `sceMc*` (TUs `flupdate`, `pshl15`), `sceUsbKb*` (`usbkbdm`), `scePadSetAct*` (`vib`), `sceSifCallRpc/BindRpc` (`comsifcallrpc`, `modem_2DF580`, `makebuff`, `ave` = net/modem stack), `Sema/Alarm/Thread` kernel calls (`ave`, `makebuff`: net stack only).
- Callbacks handed to libs (address-of) are few: `sceGsSyncVCallback`, `AddDmacHandler` (flib), ADX/SVM error/vsync callbacks (`ADXT_EntryErrFunc`). A compat layer must invoke those from its own vsync / DMA-complete events.

## 2. Direct hardware access in game code

Method: constant propagation of `lui/addiu/ori` pairs and effective-address calculation for every load/store in each function; plus opcode scans for MMI (`0x1C`), `lq/sq`, COP2 (`0x12`), COP0, `syscall`, `cache`.

| Item | Game code (12,126 funcs) | flib | Sony libs / CRI / IOP glue |
|---|---|---|---|
| Stores/loads to 0x1000_xxxx (timers, IPU, GIF, VIF, DMA, INTC), 0x1100_xxxx (VU mem), 0x1200_xxxx (GS priv.) | **0** | 5 funcs (`flFlip`: GS priv. + timer, `flInitialize`: timers, `flPS2GIFSetDma`: DMAC, `flTransSS`, `flps0F00`: scratchpad) | libgraph 6 funcs, libdma 5, libvu0 2, kernel stubs 2, tty 2, sif 1 |
| Scratchpad (0x7000_0000) | **0** | 9 funcs reference it (`flPS2DmaAddNextTag/RefTag/EndTag`, `flPS2GIFSetDma`, `flPS2ClayRetouchMaterialTag_sub`, `flps0F00`, `flTransSS`, ...) | - |
| Uncached/accel (lui 0x2000/0x3000) | **0** | 6 funcs (`flExecuteClay`, `flPS2DmaAddNextTag/RefTag`, `flPS2DmaInterrupt`, `flpsAddQueue`, `flPS2ClayRetouchMaterialTag_sub`) | - |
| 128-bit `lq/sq` with non-`$sp` base | 22 funcs (struct copies) | 12 lq / 16 sq funcs | libc `memcpy/memmove` family 12, libgraph 5, libvu0 6 |
| SIMD MMI ops (pextlw/pcpy.../padd..) | **0** (the 34,719 `paddub rd,rs,$zero` hits are **MWCC's 128-bit `move` idiom**; `por`-moves similar) | 0 | libvu0 2 funcs, libc 11 (mem/str routines) |
| Other MMI (`mult1/madd/pmfhl...`) | 3 funcs: `plCalcAddress`, `pl1e_rate_sub`, `st00_08_move` (+ 3 flib texture convert funcs) | 3 | libpad 16 (`mult1` idiom), CRI 3 |
| VU0 macro mode (`vadd..`, `vmul..`, qmtc2/qmfc2/cfc2/ctc2) | **0** | 7 funcs, 25 ops (`flmatMul` 4, `flmatMul33` 3, `flvecApplyMat33` 3, `flvecApplyMat` 4, `flvecNormalize` 6, `flvecOuterProduct` 2, `flSqrt` 3) | libvu0 31 funcs (180 ops), libgcc 1 |
| `vcallms/vcallmsr` | 0 | 0 | 0 (VU1 is driven through DMA/VIF1 `MSCAL` codes: `flPS2VIF1CodeAddMscalf/Mscnt`) |
| VU1 microcode | none | `flPS2SetShaderParam` is the only reader of the 49-entry `param_xxxx_yyyy$n` table (0x37F560-0x37FE8C) -> pointers into microcode 0x36B080-0x37C780 (51 programs `_$Vu1Code_aaaa_bbbb_{START,MAIN,MATERIAL,CLIP,...}`, 461 labels) | - |
| `syscall` | 0 | 0 | 137 kernel stubs + 5 in tty |
| COP0 (`mfc0/mtc0`) | 1: `wait_alarm` (TU `makebuff`, net stack; `vblank_e_handler` is libusbkb) | 2: `flPS2DmaInterrupt`, `interrupt` | libs 16 |
| `cache` ops | 0 | 0 | tty/sif 3 funcs (`FlushCache` syscall wrapper is called from flib 7x, game 1x, libs 7x) |
| Raw `lui` of 0x1000-0x1200 in non-lib code | 4 false positives (`0x1062` = a loop count in `gr_move0003`, `hr_put_gp00/01`, `sign_mess_set`) | `flFlip` (GS), 20 funcs `lui 0x1000` (VIF/DMA/GIF tag constants, e.g. `flPS2AddMatrix_*`) | - |

Hardware-touching "game" functions: effectively none. Candidate list to wrap in the port: the 22 `lq/sq` copy sites (plain struct/vec4 copies; recompile as C struct copy, no action needed) and `wait_alarm` (net; drop).

`lq/sq` game list: `CS_ConfDefault`, `nfInit_Texture`, `load_tex_dc09`, `camera_set_on_{stage,demo,ad_demo,net,gauge,cockpit,cockpit2}_grid`, `groove_edit00`, `ce_work_mov03_01`, `dm23_work_mov03`, `hr_work_mov02`, `op_buff_set`, `pl17_sp94`, `pl1d_sp83`, `pl1e_get_dir`, `cmd_sp_button`, `type01_int`, `pshl25_04_01`, `tk_eff_mv`.

## 3. Rendering path

Chain (all measured from `jal` edges):

```
game (draw_game / draw_stage / draw_cockpit_* / draw_work_* / CS_PauseDraw* / FontPut / nfDisp_Sprite)
   -> flib entry points (flps0F00 sprite, flps0D00 quad/board, flps0600/flExecuteClay model, flSetRenderState, flClear/flFlip, texture/palette API)
      -> flib internals (flpsAddQueue -> flPS2Dma{Add*Tag,Queue,Send,Wait} -> flPS2GIFSetDma / VIF1 codes (MSCAL, UNPACK, DIRECT) -> sceDmaSend)
         -> VU1 microcode (51 programs) -> GIF -> GS
      -> sceGs* (init, double-buffer swap, SyncV, load/store image)
```

- **Draw TUs**: `draw_13D3E0` (0x13D3E0, 23 funcs, 9.7 KB: the render backend of the game: `draw_work_model_sub/exec/fade/atrb`, `draw_work_sprite_sub`, `draw_work_board_sub[2]`, `draw_reverse_screen`, `draw_fade_screen`, `cpSprPut`, `cpBeta`, `cpExecuteClay`, `cptrans_sub/shd`, `cpSetTrnslMode`, `calc_2d_zpos`, `cptrans_pos_calc`) - 64 distinct flib callees; `draw_1788B0` (22 funcs: `draw_stage`, `draw_cockpit_front/back`, `draw_wipe`, `draw_here`, `draw_work_stack`, `draw_work_model2`); `camera_142AB0` (44 flib call sites: camera/grid setup per screen mode); `nfreload` (12: `nfDisp_Sprite`, `nfReload_Texture`, `cpChangePaletteFromMemory`: 2D sprite/texture reload); `fog` (`FontPut`, `FontPutSysStart`: font sprites); `ar` (29: model/light setup `AR_set_model`, `AR_light_init`, `AR_load_texture_from_memory`); `flcreatetexturefrommemory` (13: `main`, `begin_render`, `end_render`, `CS_System_Init`).
- **47 game TUs** call flib at all; everything else (character logic, AI, move tables, UI logic) is renderer-agnostic and only writes to game structs / display lists consumed by the `draw_*` TUs.
- **2D characters/backgrounds**: sprites via `flps0F00` (callers `cpSprPut`, `nfDisp_Sprite`, `FontPut`) and quads via `flps0D00` (`draw_work_board_sub[2]`, `cpBeta`, `draw_reverse_screen`, `draw_fade_screen`); textures bound through `flReloadTexture` / `flLockTexture` / `flLockPalette` (palette-swapped characters use CLUT updates: `cpChangePaletteFromMemory`, `flUpdateSSPalette`); screen-space transform helper `flvecrRotTransPers` (4 callers). 3D (stages as clay models, effects) via `flExecuteClay` (2 callers) and `flPS2AddMatrix_000x..0019` (26 KB VU1 packet builders in TU `flps2addmatrix`).
- **Direct GS/DMA calls from game code: none.** The only callers of `sceDma*`/`sceGs*` are flib (`sceDmaSend` 9 sites in flib; `sceGsSyncPath` 4; others 1-2).
- **Assessment: contained.** Replace ~35 flib symbols (list in section 1) and the game compiles unchanged. The data side is the larger risk: textures are loaded as TIM2/PIC/BMP (`flCreateTextureFromTIM2_2`, `...FromPIC_2`, `...FromBMP_2`, `flCreateTextureFromMemory`) with GS-swizzle conversion code in flib (`Conv4to32`, `PageConv`, `BlockConv`), which is host-portable C. Clay (3D) data and VU1 material shaders (`flPS2SetMaterialData*`, `flPS2MakeMaterialDmaData`, 51 microprograms) require shader re-implementation; the 2D fighting path is the easier half. Also keep a software path for `plDrawPixel`/`plbmp*` (CPU pixel access into texture memory).

## 4. Port difficulty ranking (summary again)
1. Timing - trivial. 2. Input - easy (single read function `tarPADRead`). 3. File I/O/save - easy-moderate (ADXF + sceMc + AFS archives). 4. Audio - moderate (`sd*N` 24 funcs; Tamsoft pack formats + ADX streaming). 5. Graphics - hardest (reimplement flib: ~35 entry points, VU1 shaders, GS texture/palette model). Dead online code: drop.

## 5. Limits of this survey
- `jalr` (846 in game code) and function-pointer tables are not resolved; library functions reached only through such pointers (e.g. callbacks) would be missed in call counts. Address-of detection is limited to `lui+addiu/ori` loads.
- Group boundaries are heuristic (names + TU map). Items like the net stack (`sock/tcp/ppp/adns/dcon/makebuff/dialing`, ~2 K lines) and `mc` (save logic, 57 funcs) are counted as **game** code.
- Counts include matched and unmatched functions; no per-function match state is shown.
- Scripts: `try/port_scan.py` (scanner), `try/port_cls.py` (group zones are inside `scan.py`), outputs `try/port-library-functions.csv`.

## 6. First native slice: game C running on the host (2026-10-24)

`make -C port slicetest`: `src/dm.c` (read-only) compiled **natively for arm64 (64-bit)**, linked with
`libport_shims.a` and stepped on the real `atck_level_tbl` (0x3C88C0, read from `disc/SLUS_202.46`
PT_LOAD segments; `PORT_ELF` overrides). Test `port/tests/slice_dm.c`: calc_main -> atck_calc /
def_calc / kezuri_calc / total_calc -> calc_die_set for all 128 ATKBOX levels (neutral damage =
column 16 x 100) plus 13 modifier cases (counter x1.2, level 0/3, Sys damage setting, guts, combo
scaling, custom combo, gauge, chip on/off, disabled, training), the announcer path into the
`na_check` hole and the KO path into the `dm_calc_die` hole: 149/149 pass.
Slice 2 (same test, + `src/pl_266FC0.c`): reaction dispatch `dm_set_nml` -> head/body/sit (reaction 3..11 by
hit_dist, ATKBOX dm_kind, crouch), `dm_set_h_back` (counter 0x22-0x24, opponent 0x157 -> 0x20, >= 3 kept),
`grd_enable_ck` (frame attr 0 needs lever2 back bit 8 in a guardable state; attr 1/2 vs ATKBOX+0x15 high/low
flags; kind 2, 0x1A2, Sys+0x12E = 13 refuse; training auto-guard 8 crouch-guards through the `pl_char_set`
hole), and `dm_rate_set` for every (0x18B, kind) pair of the real `dm_bound_tbl`/`dm_vector_tbl` (0x3C7E80 /
0x3C7FB0; x mirrored by 0x185; 277 upward launches with negative gravity): 1,042/1,042 pass. The original slice-2 build left 108 function holes and 49 asm-data symbols. `hit_back_sub` (stun length) is still asm, so stun timing can't run yet.
`pl_sleep_set` (calls `sleep_param_set()` with no args, live $a0 on the PS2) now runs: see "Live-$a0 calls" below.
Slice 3 (2026-10-25, same test): `dm_data_set` end to end: `damage_set` (parry/JD holes return 0) -> hit
(`no_guard_sub`) or guard (`grd_enable_ck`, guard-crush meter +0x1A9 loses g - g/2 with g = level & 0x7F; crush
sets +0x1A1, +0x141 = 2, hitstop >= 16) -> `calc_main` -> `hs_timer_set` on the real `hs_timer_tbl` (0x381450) ->
`shock_set` / `hit_flag_set` -> `hit_mark_set` -> `sp_point_set`, for all 128 levels on hit and 15 on guard, plus
shells (owner +0x194 = -1/-2). The remaining holes on the path are allowed and their call order checked
(`hole_allowed` takes a comma list, `hole_log` records order). `hit_flag_set` (0x147620) and `shock_set` (0x14AD20)
were weak host bodies in `port/game/dm_holes.c`; all of that file's dm.c bodies (also `no_guard_set`, `piyo_calc`,
`dm_cnt_calc` below) were removed 2026-12-08: the slice links the matched C in `src/dm.c`.
Slice 3 extension (2026-10-25): weak host `no_guard_set` (0x1477E0–0x147BC0) now executes
first-hit bookkeeping (shell owner via +0x18), counter flags, announcer/slow/vibration paths,
and the normal/air reaction dispatch (semantic host-pointer tables corresponding to 0x3814E0 /
0x3815B0). Added checks for reactions 0..11, crouch, both air selectors, counter sources/exclusions,
shell first-hit flags, slow/vibration order, voice suppression and KO early exit. Total **1,443/1,443**.
`dm_cnt_calc`, `piyo_calc`, counter sound and other effects remain allowed/logged holes; stun is not
implemented by this host body. Still holes on the path: `blocking_*`/`jd_*`, `sp_point_set`,
`shl_slow_ck`, `gc_ctr_set`, `auto_grd_time_set`, effects/sound. `hit_back_sub` still asm (stun 12/17/21 check pending).

Live-$a0 calls: `port/tools/live_args.py` copies each TU to `build/native/src/` and rewrites `f()` to
`f(<first parameter of the enclosing function>)` when f is defined anywhere in src/ with >= 1 parameter
(`--scan`: 896 sites, top callees pl_to_normal 142, pl_rate_add 130, pl_jump_sub 107, pl_to_sit 25). 67 sites
follow a textual call-like expression (flagged `clobbered`). All 67 were reviewed against original
instructions, including branch targets, delay slots and intervening leaf callees: all use the enclosing
first parameter; no exclusions are needed. Some flags are macros, not machine calls. Per-site call PCs
and evidence: [LIVE_ARGS_REVIEW.md](LIVE_ARGS_REVIEW.md). `#line` keeps diagnostics on ../src.
`--all OUT_DIR` snapshots and rewrites the 570 tracked TUs once; nativeall uses that snapshot, excluding
transient matching drafts under src/. The target now fails if any TU fails. `make nativeall`: 570/570.

Why native 64-bit and not i686: the existing report build targets i686 ELF objects, which macOS can't link
or run. Running them needs Docker (colima is installed but stopped; an i686/amd64 Linux image would
have to be pulled). Building natively works for this slice, with the build-time shims below. The other
route is still open: an i686 Linux container gives the PS2 layout for free.

Build pieces (nothing in src/ or include/ is edited):
- `port/tools/host_headers.py` -> `build/hostinc/{plw.h,m2c.h,plw_offmap.c}`, placed before `-I../include`.
  plw.h: PLW_CHECK disabled (host PLW is 0x638 bytes, PS2 0x5D0: 8-byte pointers). m2c.h:
  `M2C_FIELD(e, T, off)` on an expression of type `struct PLW *` goes through `port_plw_field(e, off)`,
  which maps the PS2 offset to the host offset from the 180 PLW_CHECK rows (deltas inside a field are kept);
  other bases keep raw offsets. Checked by the test (calc_die_set's `M2C_FIELD(def, s16 *, 0x146)` write).
- `port/tools/hole_stubs.py` -> `build/native/slice_dm_holes.c`: every symbol the slice leaves undefined
  (minus host libc names and shims) becomes `port_asm_hole("name")` (functions; the test aborts with the
  name unless it allows that hole) or a zeroed 2x-size byte array (data). dm.c alone: 50 holes, e.g.
  `na_check`, `dm_calc_die`, `no_guard_set`, `blocking_*`, `jd_*`, `sp_point_set`, `gp_at_checker`, `pl_char_set`.
  The data the slice actually reads (`Sys`, `player_work`, `dm_buff`, `vital_*`, `atck_level_tbl`) is defined
  with real types in the test, not by the generator.
- Flags: `-std=gnu89 -fwrapv -fcommon -fno-builtin`. `-fwrapv` matters: the game relies on s16 wrap
  (`dm_buff * 140 / 100` with dm_buff up to 25,500 overflows s16 before the 0x7FFF clamp).

### Blockers measured over all 570 TUs (native 64-bit compile with the shadow headers)
| Class | Count | Effect / fix |
|---|--:|---|
| TUs that fail to compile | 0 (was 2: pl27, pl2d) | `pl_to_sit()` with 0 args against a 1-arg prototype (live `$a0` = wk on the PS2). Fixed in the build by tools/live_args.py (896 trimmed-arg sites get the first parameter); `make nativeall` 570/570 (2026-10-25). |
| pointer <-> int casts | 2,487 warnings in 158 TUs (834 int->ptr, 716 int->void*, 818 ptr->int, 119 void*->int; 2026-10-25 snapshot, all 570 compile; supersedes 2,042/150) | Native compile with `-Wno-error` and explicit `-Wno-error=implicit-function-declaration,int-conversion,incompatible-pointer-types,incompatible-function-pointer-types` (one flag per diagnostic), replacing `-w`; count diagnostic lines tagged `-W*pointer*-cast`. Pointers stored in `s32` silently truncate on 64-bit. Needs pointer cleanup or i686. |
| M2C_FIELD | 2,996 lines (2026-10-25 snapshot); bases: `argN` 2,163, `temp_vN` 353, `wk` 296, `Sys` 290, `aN` 105, `kb` 82, `temp_sN` 77 | Only `PLW *` bases are remapped; `Sys` has no pointers. Untyped PLW bases still keep PS2 offsets. Counts include macro definition lines; base counts count occurrences. Matching work is concurrent. |
| INCLUDE_ASM holes | 6,946 in the measured 570-TU snapshot (2026-10-25; matching work concurrent); slice links 112 function / 43 data holes, 3 host bodies (port/game/) | Each remaining function hole traps unless the test explicitly allows/logs it. The added reaction dispatch references more functions, so the linked hole count grew despite replacing no_guard_set. |
| gp-relative globals | no host issue | MWCC `-G` only changes addressing. The issue is data owned by asm `.data` (1,985 in port_report section 3): a slice must define it (as slice_dm.c does) or load it from the ELF. Sized `extern u8 X[]` views of typed tables (session 4) need the real type when the host reads them as non-bytes. |
| Implicit-int callees / unprototyped calls | (no errors in 568 TUs) | clang gnu89 accepts them. On 64-bit, a pointer returned through an implicit `int` is truncated; it falls under the casts row. |

### Session 38: dizzy/combo holes (2026-10-25)
Weak host bodies now execute `piyo_calc` (0x148380–0x1484E8) and `dm_cnt_calc`
(0x1484F0–0x148610) from the original asm. Dizzy arithmetic preserves byte wrap,
unsigned threshold comparisons, counter scaling, exclusion gates and the threshold-150
cap. Combo bookkeeping preserves the exact count-100 stop, guard/first-hit total reset,
record update and announcer timer >300 boundary. `combo_nando` remains a logged hole;
announcer success/audio still depends on holes. Tests cover all 256 explicit dizzy bytes
with/without counter scaling, default attack modes, exclusions, wrap and transition,
counts 0..100 and announcement boundaries. `slicetest`: **2,074/2,074**; port test
passes; nativeall **570/570**. `hit_back_sub` is still asm, so 12/17/21-frame stun
checks remain pending. Earlier slice-3 hole lists/counts above describe their snapshots.

### Session 41: combo difficulty eligibility (2026-10-25)
The slice now links weak `combo_nando` (0x19A080–0x19A0F8), `nando_check_ck`
(0x199F60–0x199FA8), and `training_nando_check` (0x199890–0x199964) in
`game/nando_holes.c`. The training/versus predicate has observable writes: modes
2/7 reset both player +0x1DD values to 16; mode 3 does so only with Sys+0x110
nonzero, then returns the selected player's signed +0x549 byte. The other modes
return whether Sys+0x110 is zero. `nando_check_ck` filters that result through
Sys+0x110 and its own player's +0x549.

`combo_nando` does not award difficulty points: the instructions at 0x19A0D8
and 0x19A0E0 require the same loaded opponent +6 byte to equal 7 and 5.
Confirmed against both original asm and ELF instructions; the host preserves the
unreachable `nando_calc(2)` path. Its eligibility call still performs the writes
above, even before the combo-count test. Tests cover the mode/side/CPU matrix,
all 256 opponent-state bytes, and the pre-count reset. Announcer test doubles
also check the successful combo-record voice request (143, 8), return values
0/-1/1, mode-64 and both player suppression flags; this does not exercise audio.
`slicetest`: **2,883/2,883** (was 2,074). `hit_back_sub` remains asm, so
12/17/21-frame checks are still pending. Earlier hole lists are snapshots.

### Session 46: hit-voice bodies linked (2026-10-25)
`hit_back_sub` is still asm, so the 12/17/21-frame stun checks are still pending. The slice now links the
matched TU `src/pl_2BD270.c` instead of trapping its sound entry points. ELF bytes confirm
`pl_counter_sd` (0x2BEA50) is `jr ra; nop`: a counter hit makes **no** sound request. `pl_all_stop`
(0x2BEB80) is `j CpSnd_pl_vo_Req` with a1 = 0x36. `pl_dm1_sd` (0x2BD940) reads
`damage_level_tbl__198` (0x395600, now loaded from the ELF: classes 0/1/2 in slots 0..8, 2 in slot 24,
0 elsewhere) through `hit_keeper[wk +0x548]`. The checks cover every slot, a negative +0x0F, a negative
vital and scripted `Rnd` values. `CpSnd_na_vo_Req` is real too: with CS_Option_Work[0xC] set it calls
`sdRequestN(0x11, no & 0xFF, kind, 0)`. Tests watch it through a new optional shim observer,
`port_sd_request_hook` (host_snd.c, NULL by default). Test doubles remain for the asm `Rnd` (0x19F780,
default 0 like the old hole) and `CpSnd_pl_vo_Req` (0x2BD3F0). Hole order strings now show the real
calls. `slicetest`: **3,550/3,550** (was 2,883); port test passes. nativeall was 570/570 at HEAD; the
concurrent matching session's working-tree `src/lobby.c` draft fails (int->pointer at line 2562).

### Session 47: damage-path effect holes as weak host bodies (2026-10-25)
`hit_back_sub` is still asm, so the 12/17/21-frame stun checks remain pending. `port/game/fx_holes.c` adds weak
bodies transcribed from the asm for `shl_slow_ck` (0x1475A0), `sp_point_set` (0x14BD40), `cam_shake_set`
(0x145E70), `pl_hit_tbl_sd` (0x2BEB90) and `ef_hit_set` (0x2C19E0). `cam_shake_set` writes scroll_work
+0x4C/+0x4D/+0x58/+0x5A from `shake_time_tbl` (0x3C6910, ELF bytes 2,2,2,2,4,4). `pl_hit_tbl_sd` uses a host
table with the ELF table's 26 entries (0x395620, resolved by name; slot 11 repeats pl_punch0_sd); host
divergence: indices outside 0..25 are ignored. The new frontier holes are `super_add`, `damage_point_set`,
`ef_hit_comn`, `hit_efct_set` and the asm `pl_*_sd` bodies; slice_dm.c records their arguments. Checks cover
every shake level, the table shape vs the ELF, shell/non-shell `shl_slow_ck` per kind, 14 `sp_point_set` point
cases plus KO skips, and 9 `ef_hit_set` spark sequences. `slicetest`: **3,588/3,588** (was 3,550); port test
passes; nativeall 569/570 (only the Matching session's working-tree `src/lobby.c` draft fails).
Follow-up: `super_add` (0x14C590; groove jump table anon_2283 at 0x3C6C90: grooves 0/1/2/4, caps 168/144/192/216,
level sounds pl_gauge_max_sd at 56/112 (groove 0) or 72 (groove 1), pl_n_stock_sd at 72/144 (groove 4); negative points
clamp at 0 and set +0x556 = 120 under Sys +0x130[+0x548]) and `damage_point_set` (0x14BE80; groove 5 scales n by vital
110%/125%, others super_calc(def, 2)) are weak bodies too. Frontier holes: `super_calc` (0x14C1B0) and
`sp_gauge_up_sub` (0x271C60). `slicetest`: **3,627/3,627**.
Second follow-up: `super_calc` (0x14C1B0) is `super_add` plus grooves 3 (cap 100) and 5 (cap 72) in its jump table
(anon_2202, 0x3C6C70), both calling sp_gauge_up_sub then pl_gauge_max_sd at the cap; fx_holes.c shares one body.
`sp_gauge_up_sub` (0x271C60), only while +0x208 == 0: groove 3 at >= 100 sets +0x1E2 = 100, +0x248 = 10, +0x208 = 1;
groove 5 at >= 72 empties the gauge and, if not KO, calls ef_ikari_set(wk, 0, 0x40) and pl_dm_stop (voice 0x47) and sets
+0x208 = 1080. Both play pl_gauge_max_sd unless Sys +0x030 == 0x40. A groove-5 cap reached through super_calc therefore
plays pl_gauge_max_sd twice (checked). Frontier hole: `ef_ikari_set` (0x2C5250). `slicetest`: **3,638/3,638**.

### Session 53: effect spawner survey (read-only, 2026-10-25)
Survey of the three Session 47 frontier holes from the asm (no code changed). **Verdict: all three are feasible weak
bodies**; the one shared blocker is the effect-work allocator `Pull_work` (0x2D8160), which no host code provides yet.
- **Allocator `Pull_work(a0, chain, kind)`** (0x2D8160, src/pull.c asm): pops a 0x140-byte work from a free list
  (`Work_free_top` 0x3F2550 via next pointer at +0x08, `Work_free_ctr` 0x3F2548 decremented, `Work_free_end` 0x3F254C
  cleared when the count hits 0; returns NULL when `Work_free_ctr` == 0 at 0x2D8184), increments
  `Work_chain_ctr[chain]` (s16, 0x2D81C0), memsets 0x140, stores chain at +0x03 and links via
  `Pull_work_jmp__111[kind]` (0x39A590, 4 entries; 0x2D820C). All three spawners call `Pull_work(0, 3, 0)`.
  Port plan: a host pool (fixed array of 0x140-byte works plus a capture log for tests) behind a weak `Pull_work`;
  the chain-link variants (Pull_work_top/end/next/prev 0x2D8240..0x2D8370) are only needed once effects are moved.
- **`ef_hit_comn(wk, x, y, part, no)`** (0x2C20B0, 0x148 bytes): one Pull_work; on NULL returns. Writes ef+0x10 =
  `set02_mv` (0x2C2200), +0x18 = wk, +0x01 = wk+0x01, +0x8C = wk+0x548, +0x23 = part, +0x20 = no (3 -> 1, 0x2C2144),
  from `set02_set_tbl[no]` (0x3958C0, stride 12, 17 entries): +0x07 = byte 0, +0x88 = s16 at 0, +0x24 = byte 2,
  +0x8B = byte 3, +0x48/+0x4C = floats at +4/+8; +0x2C = &model_work+0x20 (0x49D6C0), +0x3E = x, +0x42 = y,
  +0x50/+0x64/+0x68/+0x6C = 1.0f, +0xAC = 0, +0x26 = 4, +0x27 = 1, +0x28 = 0x440. No globals written besides the pool.
- **`hit_efct_set(wk, x, y)`** (0x2C27C0, 0x1B0 bytes): kind = (wk+0x398)->+0x13 (3 -> 1, 0x2C2800); for i in 0..2,
  n = `hit_combo_check(wk, kind, i)` (0x2C2970: `particle_num[kind][i]` u16 at 0x395A20, 3x3; when wk+0x184 combo
  >= 3 it returns max(table - combo, 1)); spawns n works with +0x10 = `set02_ef_move` (asm in src/ef_2C19E0.c),
  +0x20 = i, +0x21 = j, +0x88 = `model_tbl__242[kind]` (gp, 0x3F1440), +0x24 = 5, +0x3E/+0x90 = x, +0x42/+0x94 = y,
  +0x48/+0x4C = `scale_tbl__243[i]` (0x395A80), +0xA8..+0xAB = 0x10, rest as ef_hit_comn. Pull_work NULL aborts the
  whole loop (0x2C2850 branches to the epilogue).
- **`ef_ikari_set(wk, a, b)`** (0x2C5250, 0xD4 bytes): seven calls to `ef_mark_comn_002C5330(wk, a, b, p, q)` with
  (p, q) = (0,0..5) then (1,0). Each pulls one work: +0x10 = `ef_ikari_move` (0x2C5490), +0x20 = p, +0x21 = q,
  +0x88 = `set06_mdl_tbl[p]` (gp, 0x3F1550, 2 bytes), +0x24 = 0, +0x90/+0x94 = a/b, +0x3E = wk+0x3E + a,
  +0x42 = wk+0x42 -/+ b (minus when wk+0xAC & 0x8000, 0x2C53F0), +0x48/+0x4C/+0x50 = 1.0f, +0xA4 = wk+0xA4.
- Not blockers for spawning: the move callbacks (`set02_mv`, `set02_ef_move`, `ef_ikari_move`) only run once an effect
  task loop exists; a host body can store their addresses as opaque function pointers. Data tables
  (set02_set_tbl, particle_num, scale_tbl__243, model_tbl__242, set06_mdl_tbl) must be resolved by name from the ELF
  like pl_hit_tbl_sd's table. `model_work` (0x49D6A0) is only taken by address.
- Next (implementation session): weak `Pull_work` host pool + the three bodies + tests on combo counts 0..5 per kind
  and pool exhaustion. UNVERIFIED: what `Pull_work_jmp__111[0]` links (chain insert order) beyond setting +0x03.
- **Implemented (session 53b, 2026-10-25)** in port/game/fx_holes.c: weak `Pull_work` host pool (64 PLWs,
  `port_work_limit` for exhaustion tests, `port_work_log` capture, per-chain counter; the chain link is not modelled),
  weak `hit_combo_check` and `ef_mark_comn_002C5330`, and `port_ef_hit_comn` / `port_hit_efct_set` / `port_ef_ikari_set`
  behind weak wrappers (slice_dm keeps recording doubles and forwards to the bodies when `fx_real` is set). Move
  callbacks are stored as opaque pointers to their hole stubs. Tables read from the ELF by tests/slice_dm.c.
  Tests: every set02_set_tbl row, kinds 0..3 x combo 0..5, ikari facing flip, exhaustion mid-loop. Stun not tested.
  Host hazard seen: newly matched `pl_*_sd(s32 arg0)` take a PLW * as s32 (truncated on 64-bit); harmless while
  it only reaches the CpSnd_cm_vo_Req hole.

### Session 53c: work chains + task loop (2026-10-25)
From the asm (src/pull.c, all INCLUDE_ASM):
- **Layout.** `Work_init` (0x2D7F80) memsets 300 (0x12C) works of 0x140 bytes in `Global_work` (0x4853A0), threads them
  through +0x08 into the free list (`Work_free_top` = first, `Work_free_end` = Global_work+0x175C0, last), clears 10
  chains (`Work_chain_top` 0x485370, `Work_chain_end` 0x485340, `Work_chain_ctr` 0x485320 s16; loop bound 0xA at
  0x2D802C) and sets `Work_free_ctr` = 300 (0x2D8044). Live works: +0x08 prev, +0x0C next, +0x03 chain.
- **`Pull_work_jmp__111`** (0x39A590), called `(a0, work, chain)` at 0x2D820C: [0] `Pull_work_top` 0x2D8240 inserts at
  the head; [1] `Pull_work_end` 0x2D82B0 appends; [2] `Pull_work_next` 0x2D8370 inserts after a0 (new end when a0->next
  is 0); [3] `Pull_work_prev` 0x2D8320 inserts before a0 (new top when a0->prev is 0). So a0 is an anchor work for
  kinds 2/3 and unused for 0/1. top/end set both top and end only when both are 0 (0x2D8258/0x2D8270).
- **`Push_work(w)`** (0x2D83D0): unlinks from chain w+0x03 (fixing top/end), `Work_chain_ctr`--, appends to the free
  end (FIFO: the next Pull_work returns the oldest free work, not the one just freed), +0x08 = 0, `Work_free_ctr`++.
  It never clears +0x0C.
- **`Work_move(chain)`** (0x2D8100) is the task loop: from `Work_chain_top[chain]` call `w->move` (+0x10, jalr at
  0x2D8130) then follow +0x0C. Because Push_work keeps +0x0C, a move routine may free its own work mid-walk.
  `Work_chain_init(chain)` (0x2D8060) Push_works the whole chain and clears top/end/counter. Callers (jal counts):
  Work_init_all, game_move_sub, body_init, here_demo01, dm06_id05_init, ... (UNVERIFIED which chain each walks).
- **Host (port/game/fx_holes.c):** weak `Pull_work` (FIFO free list, `port_work_live`, limit = max live works),
  `Pull_work_top/end/next/prev`, `Push_work`, `Work_move`, `Work_chain_init`, plus `port_work_step()` (Work_move over
  all 10 chains) and `port_pull_work_at(anchor, chain, kind)`. Links live in side arrays, not +0x08/+0x0C (64-bit
  pointers). Pull_work's s32 a0 cannot carry a host pointer, so via Pull_work kinds 2/3 are not linked; use
  port_pull_work_at. Tests (slice_dm, +7): link order of all four kinds, Work_move order, self-freeing move mid-walk,
  top/end unlink, FIFO reuse after 64 pulls, exhaustion, Work_chain_init and live count after free.
- Move callbacks: `set02_mv` (0x2C2200, 0x20) is matched C (src/ef_2C19E0.c: `set02_jmp__172[wk+0x23]`, children
  ef_hit_move00.. still asm); `ef_ikari_move` (0x2C5490, 0x38) now has a weak host body (+0x20 == 0 ->
  type00_move_002C54D0 else type01_move_002C56F0, both holes); `set02_ef_move` (0x2C2A00, 0x35C, switch on +0x04
  0/1/2 at 0x2C2A24..0x2C2A38) is too large for this session. port_work_step on spawned effects reaches those holes. Which chain number the game's frame loop walks for effects (3) is UNVERIFIED.

### Session 54p: set02_ef_move + type00/01_move survey (read-only, 2026-10-25)
From the asm (all INCLUDE_ASM; field offsets are PLW/work offsets, names UNVERIFIED unless in PLW.txt):
- **`motion_float_liner(tbl, t, n)`** (0x1A29F0, 0xD0, src/net_1A1A30.c asm): piecewise-linear keyframes, `tbl` = n
  pairs `{s16 val, s16 time}`. Finds the first key with t < time (0x1A2A00 loop); past the last key -> last val, before
  the first -> first val, else lerp between keys (div.s/mul.s at 0x1A2A98..). Pure, no globals: easy host body.
- **`type01_move_002C56F0`** (0x2C56F0, 0x1E4): state machine on +0x04 (0 init, 1 wait, 2 run, 3 Push_work).
  0: +0x04=1, +0x02=0, +0x1E=0, +0x8F=0. 1: +0x1C=0, --+0x1E; when <0 -> +0x02=1, +0x04=2. 2: +0x8F counts up to 9;
  i = s8 +0x20; +0x48 = liner(mot_dataX_tbl[i], +0x1C, set06_scl_cnt[i]) / 16.0 (0x40300000 = 16.0 as double, via
  fptodp/dpdiv/dptofp), +0x4C same with mot_dataY_tbl, +0x64/+0x68/+0x6C = liner(mot_dataA_tbl[i], .., set06_alp_cnt[i])
  / 16; +++0x1C; if set06_time_tbl[i] < +0x1C -> +0x04=3. 3: Push_work(wk).
  Globals (gp_rel): mot_dataX_tbl 0x3F1530, mot_dataY_tbl 0x3F1538, mot_dataA_tbl 0x3F1540 (2 pointers each),
  set06_scl_cnt 0x3F1548, set06_alp_cnt 0x3F154C, set06_time_tbl 0x3F1554 (2 bytes each).
  Note ef_ikari_move calls type01 when +0x20 != 0, so only index 1 is used (tables have 2 entries).
- **`type00_move_002C54D0`** (0x2C54D0, 0x220): same shape and same three liner calls/stores as type01, plus an init
  step that reads +0x21 to index init_ang_tbl__63 (0x395E30, 0xC) -> +0xAC (s16) and init_time_tbl__62 (0x3F1558,
  4 bytes) -> +0x1E (the wait time). Callees: motion_float_liner x3, fptodp/dpdiv/dptofp x3, Push_work.
- **`set02_ef_move`** (0x2C2A00, 0x35C; work in $s1): switch on +0x04 (0/1/2). Callees: Rnd x3 (0x19F780),
  fptosi x3, flTan (0x125CF0), screen_in_ck (0x19FB80, replay.c asm), Push_work (when screen_in_ck returns 0,
  0x2C2D38). Data: particle_data (0x395A40, 0x24 = 3-byte-stride rows indexed by +0x20*3, +0/+4/+8 sub-tables).
  Fields: r +0x20 +0x3E +0x54 +0x70 +0x90 +0x94 +0xA4 +0xAC; w +0x02 +0x04 +0x1C +0x3E +0x42 +0x54 +0x64..0x6C
  +0x70 +0xA4 +0xAC. Needs a Rnd stream and screen_in_ck (camera globals) on the host: larger than type00/01.
- Order for host bodies: motion_float_liner -> type01 -> type00 (needs init tables) -> set02_ef_move.

### Session 55p: set02_ef_move host body (2026-10-25)
- Weak `set02_ef_move` in port/game/fx_holes.c from the 0x2C2A00 asm (states 0 init / 1 fly / 2 Push_work); particle_data
  (0x395A40) read from the ELF in slice_dm. `screen_in_ck` (0x19FB80) is a weak stub returning 1: UNVERIFIED (camera globals).
  slicetest 3,784 -> 3,793 (init fields from scripted Rnd, first fly step both sides, lifetime, off-screen free next step).
- port/tools/live_args.py now trims calls with more arguments than a same-TU definition (pl_dm01: dm_kuzure(wk, 1),
  dm_down0(wk, 1)) and NATIVE_CFLAGS adds -Wno-return-mismatch (K&R `s32` with bare `return;`); src/ untouched.
- Next: game_move_sub's Work_move chain numbers ($a0 before each jal Work_move).

### Session 56p: game_move_sub chain calls (2026-10-25)
- Read-only trace of `asm/nonmatchings/body/game_move_sub.s` (0x193D90). Each `jal Work_move` address and
  effective `$a0` (including the call's delay slot): 0x193E6C -> 1 (0x193E70), 0x193E74 -> 4 (0x193E78),
  0x193E7C -> 7 (0x193E80), 0x193E88 -> 0 (0x193E58 on the taken branch or 0x193E84 on fallthrough),
  0x193E90 -> 3 (0x193E94), 0x193E9C -> 2 (0x193E0C on the taken branch or 0x193E98 on fallthrough),
  0x193EA4 -> 5 (0x193EA8), 0x193EAC -> 6 (0x193EB0).
- Normal order: **1,4,7,0,3,2,5,6**. If either player byte +0x1A4 is nonzero (OR at 0x193E50,
  branch 0x193E54), skip 1/4/7, yielding 0,3,2,5,6. If Sys+0x124 is nonzero (branch 0x193E08),
  only 2,5,6 run. Thus chain 3 really is walked here (0x193E90); chains 8/9 never are.
- `port_work_step()` deliberately remains the generic host test helper: ascending **0..9**, which differs
  in order, includes 8/9, and has neither game gate. It is not a faithful game frame scheduler.
- `screen_in_ck` (0x19FB80) now has a weak host wrapper around `port_screen_in_ck`, allowing slice_dm's
  existing strong `scr_in` double to remain in use while directly checking the real host calculation.
  Only global read: `scroll_work` (0x49CFA0, size 0xAC). Signed s16 reads: +0x06 (0x49CFA6, x),
  +0x0A (0x49CFAA, y), +0x34/+0x36 (0x49CFD4/0x49CFD6, horizontal bounds),
  +0x38/+0x3A (0x49CFD8/0x49CFDA, vertical bounds). Field meanings are descriptive, not recovered names.
  No separate camera global is read. Previously generated hole data now has explicit storage in slice_dm,
  set by hand; fx_holes keeps its existing extern declaration.
- Reject if work s16 x (+0x3E) + u8 extent (+0xAA) < scroll.x + bound34, or x - extentAB > scroll.x + bound36;
  reject if s16 y (+0x42) + extentA8 > scroll.y + 224 + bound38, or y - extentA9 < scroll.y + bound3A.
  Equality is on screen. Nine added checks cover on screen, each edge touching/outside, signed scroll and
  extents >127. Existing effect checks still use the strong double.

### Session 57p: host chain scheduler (2026-10-25)
- API in `port/game/fx_holes.c`: `void port_game_move_chains(u8 sys_gate, u8 player0_gate, u8 player1_gate)`.
  Calls Work_move in order **1,4,7,0,3,2,5,6**; either nonzero player gate skips 1/4/7;
  nonzero sys_gate takes precedence and runs only **2,5,6**. Never walks 8/9. Gate arguments are
  snapshots, tested for nonzero (including 0x80/0xFF), not flags restricted to 1. Does not read/write Sys or players.
- Timing confirmed against game_move_sub (0x193D90): the original first clears Sys+0x124 (0x193D9C),
  updates the +0x125/+0x126 countdown using +0x127, potentially sets +0x124 (0x193DF4), then calls
  player_move (0x193DF8). It reads Sys+0x124 at 0x193E04, before oshi_move/check/plt_move/
  ScrollMainMove/camera_move(1)/fog_move. Only after those calls are the player +0x1A4 bytes read
  (0x193E44/0x193E4C, second player at player_work+0x774). The player gate precedes stage_set_move
  and Hitck_move(0x80); Work_move calls follow at 0x193E6C..0x193EAC. Neither gate is rechecked
  between chains. Supply the values from those evaluation points; entry-frame values need not agree.
- This is a **chain-only helper**, not a game_move_sub implementation or complete game frame.
  It omits all the preceding state updates and non-Work_move callees just listed, plus the trailing
  suv_disp_timer (0x193EB4) and SerifuMove (0x193EBC). It cannot reproduce their interleaving or
  side effects; a future full scheduler must run them and evaluate gates at the original points.
  `port_work_step()` remains the independent ascending 0..9 generic test helper, without gates.
- slice_dm adds 73 checks: all ten chains populated with logging callbacks; normal order, either/both
  player gates, Sys gate with/without player gates, exact visits/omissions for every chain, skipped tasks
  retained, and generic 0..9 regression. Verification: 3,802 -> **3,875/3,875**; `make -C port test` OK.
  Existing screen bounds and strong scr_in double unchanged. src/ untouched.

### Session 58p: game_move_sub frame integration audit (2026-10-25)

Scope: original `game_move_sub` at **0x193D90**, current matched `src/body.c` body,
its eleven direct non-Work_move callees, and current port link surface. No implementation;
no set02_ef_move/type00/01 re-survey. The matched scheduler already exists, but is not
linked by `SLICE_DM_OBJS` (port/Makefile); adding body.o alone is not executable integration.

Countdown contract (addresses are instruction addresses in game_move_sub):
- 0x193D9C clears Sys+0x124 on every invocation. If signed byte +0x125 is zero
  (0x193DA4..A8), leave +0x125/+0x126/+0x127 unchanged and proceed to player_move.
- Otherwise decrement +0x126 modulo 256 (signed load 0x193DB0, byte store 0x193DB8),
  testing the **stored byte** for zero (0x193DBC..C4). Nonzero sets +0x124=1
  (0x193DF4), without decrementing +0x125 or reloading +0x126.
- Zero decrements +0x125 modulo 256 (0x193DD0..D8) and reloads +0x126 from +0x127
  (0x193DE0..E8), even if +0x125 just became zero. +0x124 stays zero. Thus incoming
  +0x126=0 wraps to 0xFF and gates; incoming 1 expires and ungates. Negative bytes
  are nonzero, not a special disabled state. No write to +0x127 here.
- `player_move` always follows (0x193DF8), including gated ticks. Read Sys+0x124
  only afterward (0x193E04); do not cache it before the call. After the six middle
  callees, read player +0x1A4 bytes (0x193E44/4C). Stage/Hitck can mutate state after
  that read; no gate is rechecked. See Sessions 56p/57p for chain order.

Direct callee inventory: **nine asm holes, two matched C bodies; no host replacement
for any of these eleven in port/game or port/shims** at audit time. Addresses below
are entry points from config/symbol_addrs.txt and original asm. A matched C body is
source availability, not proof of an initialized or fully linked host path.

| Callee (entry) | Availability and concrete integration blocker |
|---|---|
| player_move (0x266FC0) | Asm. Calls chr_dir_sub for both players (0x266FD4/E8), copies +0x157 to +0x158 and clears +0x1A5 in both players before its internal Sys+0x124 test (0x267024). Ungated path calls pl_lever_set twice and matched player_move_main (0x267034..48); chr_dir_sub, pl_lever_set, pl_yusen_set remain asm. Later ordering/priority updates still run on gated ticks; replacing this call with nothing is invalid. player_move_main itself reaches pl_main; its whole state-machine closure is not certified here. |
| oshi_move (0x14C8D0) | Asm; repeated oshi_check calls (first 0x14C91C), also asm. Needs both initialized players, collision/push state and native pointers. |
| check (0x1460A0) | Asm; dist_init (first 0x146190), pshl_pshl_check (0x1461A4), player_check (0x1461C4), pshl_pl_check (0x1461E4), na_check (0x146260), CpSnd_na_vo_Req (0x146280). player_check/pshl_pl_check have C, but dist_init/pshl_pshl_check/na_check remain asm. Existing damage tests do not supply this collision driver. |
| plt_move (0x29A0D0) | Asm; updates palette_timer (0x29A0E0..F4), iterates players; plt_chg_check/plt_reset/plt_chg calls (0x29A12C/13C/150) are asm too. Palette state updates cannot be replaced with a visual no-op. |
| ScrollMainMove (0x2C0CD0) | Asm tail-dispatch via scr_main_jmp__38 indexed by scroll_work[0] (0x2C0CE0..F4), passing scroll_work. Needs native dispatch entries and selected handler closure; a zero-filled generated data array is not a dispatch table. |
| camera_move(1) (0x145DB0) | Asm. Mode 1 reaches cam_shake_move (0x145DDC, asm), then scroll_work reads and camera updates (0x145DE8 onward). Need camera storage, shake state and verified host layout. |
| fog_move (0x191130) | Matched empty C, size 8; usable no-op. Definition has an unused PLW* formal while caller supplies no arguments; no live argument/state is consumed. Preserve this fact when choosing a host declaration. |
| stage_set_move (0x2D53D0) | Asm; scroll_work+0x3C state 0 clears +0x3D..48 and advances (0x2D5410..38), state 1 advances (0x2D543C..48), state 2 dispatches stage_mv_jmp_tbl__58[stage_type] (0x2D544C..68). Requires initialized stage_type, native function table and selected handler; other states return. |
| Hitck_move(0x80) (0x2D8580) | Asm; masks argument with 0x7F (0x2D8580), so this selects chain **0**. Walks Hitck_chain_top[0], calls node callback +0x10 (0x2D85AC), then reads next +0x0C **after** callback (0x2D85B4). Needs a separately verified native Hitck node layout/callback registry; Work chains are not a substitute. |
| suv_disp_timer (0x195E40) | Asm, always called after chain 6. Mode/fade gates (0x195E58..64) then player timer formatting; calls screen_fade_ck, fptosi, sprintf, GTrPrint (0x195FA4/FC4). First has matched C; conversion has host support and sprintf is libc; GTrPrint remains asm. Not the +0x125/+0x126 countdown helper. |
| SerifuMove (0x3426E0) | Matched C, always called after suv_disp_timer. Only enters dialogue updates when Sys+0x30=0x60, CS_Pause_Work[0]=0, screen_fade_ck()=0, Sys+0x152!=0, Sys+0x46=5. screen_fade_ck (src/screen.c) returns ScreenWork[3], matched C. Calls serifu_move_sub(0/1), still asm (0x3428D0); that reads player+0x4EC pointer (0x3428F8). Requires real native player/input state even though a gate-disabled fixture can avoid this hole. |

Host blockers beyond missing bodies: Sys (pointer global 0x3F2570) must point at
initialized SYS storage; player_work must be native PLW[2] (PS2 stride 0x5D0 must
not be used as a host stride). CS_Pause_Work (0x517AD0), ScreenWork (0x4701B0),
scroll/camera/palette/stage storage and callback tables need actual initialization.
`hole_stubs.py` generates aborting function traps and oversized zero data arrays;
allowing a trap or obtaining a successful link does not implement state updates.
The existing slice has test doubles and only its listed TUs, not body/serifu/screen/
em_190AB0. Transitive closures and arbitrary stage/scroll handlers remain UNVERIFIED.

Smallest executable milestone proposed (not implemented):
1. Add a narrowly named countdown-only host helper for the four SYS bytes, with
   exhaustive 256x256 (+0x125/+0x126) transition checks, reload edge values, and
   unchanged-byte assertions. This is executable state-update coverage, not a frame.
2. Then add a separate **scheduler contract test** using matched game_move_sub (or
   a port wrapper with the same control flow), initialized native Sys/PLW fixtures,
   logging test doubles for unresolved callees, and real Work callbacks. Assert full
   interleaving, arguments 1/0x80, always-run player/trailing calls, and mutations of
   Sys gate by player_move and player gates by middle/stage calls. Keep doubles
   explicit; this certifies orchestration only and must never be labeled a real frame.
3. Promote a bounded real-state fixture only after replacing every reachable double
   and generated trap with verified bodies and initialized native data. The Sys-gated
   path reduces work but still requires real player_move, suv_disp_timer, SerifuMove
   and chains 2/5/6; it is not currently an executable real-frame shortcut. Full normal
   integration additionally needs every middle/stage/Hitck closure above. Do not
   feed entry snapshots into port_game_move_chains and call the result a frame.

### Session 59p: executable countdown-only state update (2026-10-25)
- Added `void port_game_move_countdown(SYS *sys)` in port/game/frame_state.c,
  linked into slicetest. Implements only 0x193D98..0x193DF4 from game_move_sub:
  clears +0x124, conditionally decrements +0x126 with byte wrapping, decrements
  +0x125/reloads from +0x127 on expiry, otherwise sets the gate. Uses native SYS
  members and unsigned byte stores, with no raw host layout offsets or global Sys.
- No player calls, chain dispatch, gate snapshotting or frame orchestration. The
  post-player gate must still be read after a future real player_move call. This
  helper is not wired into a production game loop and does not close the s58p holes.
- slice_dm checks all 65,536 incoming count/phase byte pairs for each reload byte
  0,1,2,127,128,255 (393,216 transitions). Oracle classifies incoming phase==1;
  full SYS memcmp checks preservation of reload and every other byte. Six aggregate
  checks cover these sweeps, four cover expiry/reload/disabled repeated ticks, and
  one checks incoming phase zero expires after 256 ticks. 3,875 -> 3,886/3,886.
  `make -C port test`, `git diff --check`, tools/check_commit.sh passed. src/ untouched.
- Next bounded milestone remains s58p's explicit-double scheduler contract harness;
  a successful harness is not a real game frame. No new frame readiness claim.

### Session 60p: matched scheduler contract harness (2026-10-25)
- `port/tools/scheduler_source.py` extracts the matched `game_move_sub` body verbatim
  from read-only src/body.c into the native build directory. The harness compiles that
  control flow, without linking unrelated body.c functions or a separately copied wrapper.
  Make dependencies regenerate/recompile it when the matched source changes.
  Preprocessor redirects isolate the eleven contract doubles under contract_* names,
  so future real callees cannot collide with or silently replace the doubles.
- `port/tests/scheduler_contract.c` supplies **explicit logging doubles for all eleven
  direct non-Work callees**, including fog_move/SerifuMove despite their matched bodies.
  Work_move, Pull_work and the native pool are the existing host implementations, with
  real logging callbacks on all ten chains. No generated trap is permitted on this path.
- 624 scenarios: disabled/expiry/active countdown; both player bytes 0/1/0x80/0xFF;
  thirteen mutation configurations. Native zero-initialized SYS and PLW[2] fixtures use
  native member indexing and opponent pointers, never PS2 strides. Restore caller Sys
  and players afterward; clear Work pool. Doubles check the countdown gate at player_move.
- Independent literal event traces assert the complete interleaving (0x193DF8..0x193EBC),
  camera_move(1), Hitck_move(0x80), always-run player_move and trailing timer/dialogue calls.
  Sys mutations by player_move prove its gate is read afterward (0x193E04); fog mutations
  prove player gates are read afterward (0x193E44/4C). Middle Sys writes, stage/Hitck writes
  and Work callback writes cannot cause gate rechecks. Tests verify exact chain visits,
  chain order and retained skipped callbacks, with chains 8/9 always omitted.
- 1,872 new checks; slicetest **5,758/5,758**. `make -C port test`, coverage check,
  diff check and commit safety check pass. Seven scratch fault variants are rejected:
  early Sys read, early player read, stage gate recheck, wrong camera/Hitck argument,
  reordered chains, omitted trailing timer. src/ and existing countdown helper unchanged.
- **Orchestration certification only.** These doubles do not implement player, collision,
  palette, camera, stage, Hitck or trailing updates. All s58p direct asm holes and native
  initialization/dispatch blockers remain. This is not a real or complete game frame.
  Next promotion requires verified real callees and initialized native state for every
  reachable path, rather than permitting generated traps or silently accepting doubles.

### Session 61p: first real direct callee — SerifuMove (2026-10-25)
- Chosen double: **SerifuMove** (0x3426E0), matched C in src/serifu.c whose only callee
  inside the gate is the asm hole serifu_move_sub (0x3428D0); its gate helper
  screen_fade_ck (src/screen.c, returns ScreenWork[3]) is matched C too. fog_move was
  rejected as a candidate: an empty body certifies nothing.
- `port/tools/fn_source.py` extracts SerifuMove and screen_fade_ck verbatim from read-only
  src/ into build/native/serifu_real.c; serifu_move_sub is redirected to an explicit logging
  double. `scheduler_source.py` takes an optional real-callee list and output name, giving
  `game_move_sub_serifu_real` (ten doubles, real SerifuMove). The all-doubles 60p harness and
  its 624 scenarios are unchanged.
- Initialized native fixture: CS_Pause_Work[16]/ScreenWork[8] defined in the test, SYS filled
  with 0x5A. Acceptance: 432-case truth table over Sys+0x30 {0x60,0x5F,0x61,-0x20},
  CS_Pause_Work[0]/ScreenWork[3] {0,1,-1}, Sys+0x152 {1,0,-1}, Sys+0x46 {5,4,6,-5}:
  sub(0) then sub(1) iff all gates open (negative +0x152 counts as open); SYS, ScreenWork and
  the pause byte are bit-identical afterward. Twelve scheduler scenarios (Sys/player gated
  and ungated, dialogue on/off) put the sub calls right after suv_disp_timer.
- 876 new checks; slicetest 5,758 -> **6,634/6,634**. Three scratch faults in the generated
  real body (dropped +0x46 gate, wrong side argument, screen_fade_ck forced 0) all rejected.
- Still orchestration: ten direct doubles plus serifu_move_sub remain. Not a real frame.

### Session 61q: fog_move real in the same scheduler copy (2026-10-25)
- `game_move_sub_serifu_real` now has two real direct callees: fog_move (0x191130, the
  matched empty body from src/em_190AB0.c, extracted by fn_source.py, which now accepts any
  parameter list) and SerifuMove. Nine direct doubles remain. The PLW* formal stays
  unused; the scheduler calls it without arguments, as it does on the PS2.
- The 12 scheduler scenarios now also check that no FOG double event appears, trace lengths
  are one shorter on ungated paths, and both player +0x1A4 gate bytes are unchanged after
  the frame. A scratch fault (real fog_move writing player 1's gate) is rejected (8 checks fail).
- Makefile: generated sources depend on the Makefile, use explicit (non-pattern) object rules
  and are `.SECONDARY`, so a clean rebuild cannot link a stale object. Check count unchanged,
  **6,634/6,634**. Still orchestration only; not a real frame.

### Session 66p: real plt_move closure in the slice (2026-10-25)
- src/set_29A050.c (matched plt_move, plt_chg_check, plt_chg, plt_reset, plt_sub_reset, nml_col_set)
  is linked into slice_dm. Weak host bodies in game/plt_holes.c: fade_col_set (0x29A900) and
  calc_col_00 (0x29A640), both from the asm. set_col_00..06 and calc_col_01..03 are still holes;
  tests/plt_test.c installs doubles in set_col_tbl / calc_col_tbl. status_col_tbl is read from the ELF.
- Host fix in the native copy only: plt_chg_check reads PLW+0x1D8 through a raw PS2-layout struct
  cast; the Makefile rewrites it to M2C_FIELD (host PLW is 0x638). Without it the 0x1D8 case fails.
- 34 checks: gates (unk_002, opp +0x1A4), reset path, col for 0x18A 1..6, 15F countdown, 0x1D8
  clear, dual-palette id 0x2A with pal > 7. slicetest 6,634 -> **6,668/6,668**. A scratch fault
  (|0x4000 instead of |0x8000) fails 4 checks. plt_move is not yet called from the scheduler copy.

### Session 66q: plt_move real in the scheduler copy (2026-10-26)
- `game_move_sub_serifu_real` now has three real direct callees: plt_move (linked from set_29A050.o,
  no extraction, no duplicate symbol), fog_move and SerifuMove. Eight direct doubles remain.
- The 12 scheduler scenarios now load a two-player palette fixture (unk_002 = 1, 0x18A = 1 / 2,
  disp_prio 2 / 6, plt_ctr_work[0]/[4] = 9/7, palette_timer 100) and check, per 0x29A0D0: no PLT
  event, ungated trace lengths one shorter; palette_timer is 100 at check() and 101 at
  ScrollMainMove (runs at its game_move_sub slot, +1 per frame); Sys-gated ticks skip it (timer,
  ctr, ColorRam untouched). P0 (never gated) gets the ctr copy, col 1 and ColorRam[2] =
  set_col(pal0, col 1) | 0x8000; P1 is gated by P0's +0x1A4 (the scheduler's player gate):
  no colour when set, else col 2 in ColorRam[6].
- plt_test.c resets its set/calc call counters in its fixture (they now carry over from the
  scheduler run). slicetest 6,668 -> **6,708/6,708**. Scratch fault (opp +0x1A4 gate dropped in the
  native set_29A050.c copy) fails 5 checks (4 scheduler, 1 plt_test). Still orchestration only.

### Session 66r: no matched candidate for the next scheduler callee (2026-10-26, read-only)
- Of the three doubles named as candidates, none has a matched C body; all are INCLUDE_ASM:
  check 0x001460A0 (size 0x1F4, src/dm.c:83), oshi_move 0x0014C8D0 (size 0x1FC, src/dm.c:1392),
  ScrollMainMove 0x002C0CD0 (size 0x2C, src/scr.c:6). With player_move, camera_move, stage_set_move,
  Hitck_move and suv_disp_timer also asm (66p), all eight direct doubles in game_move_sub_serifu_real
  are blocked on matching. No code changed; slicetest stays 6,708/6,708.
- Smallest next target for the Match row: ScrollMainMove (0x2C bytes, 11 insns), then check/oshi_move.

## 7. Static recomp survey (2026-10-25, session 67, read-only)

Method: `mipsel-linux-gnu-objdump -d -m mips:5900 -M no-aliases build/SLUS_202.46.elf` (the byte-identical
build ELF, all 11,889 symbols) for `jal` edges and lui/addiu/lw address pairs that resolve to symbols, plus
`.word func` entries of 2,006 function-pointer tables in asm/data/*.s (7,436 entries). A function that loads a
table address gets every entry of it as a callee, so reach counts are upper bounds. C/asm = INCLUDE_ASM in
src/; "SDK" = Sony/CRI/libc by name/TU. Scratch scripts are in the session scratchpad only (not committed).

### 7.1 Boot call graph: entry -> first title frame
Entry 0x100008 (crt0) -> `_InitSys` 0x10BFE8, `FlushCache`, then `main` 0x1450E0 (**asm**, TU flcreatetexturefrommemory).
`main` (one-time init): flInitialize [flib asm], flSetRenderState [flib asm], CS_System_Init [asm], CS_InitLoad [asm],
VBlankInIrq [C, installed as IRQ], SysTransReset [C]; loop: Main_Loop [C], sdSoundServerN [asm], begin_render [asm],
GameTrans [asm], flClear [flib asm], SysTrans [asm], Reload_set [C], end_render [asm], LoadTask [asm], flFlip [flib asm].
Title path (static, through `main_loop_jmp__50` 0x39A580 and `main_demo_jmp__38` 0x39A4B0 tables):
`Main_Loop`[C] -> `main_loop_sub` 0x2D7A80 [C] -> `MainDemo` [C] -> `demo_init` [C] then `demo_wait` [C] ->
`demo_wait00` [C] -> `TitleLogoDispInit` 0x3583D0 [**asm**, dm15] (-> dm15_00_set, load_set, fog_init, Palette_Init,
Texture_Init [asm]; bg_set, screen_init, Work_init_all [C]).
Closure needed for the first title frame (init + loop body + demo_init/demo_wait00 subtrees; MainGame/MainMenu/
demo_rank/demo_wait01/02 excluded): **1,230 functions: 56 C (54 game, 2 flib), 1,174 asm (506 game, 191 flib, 477 SDK)**;
126 `jalr` sites inside. The heaviest asm TUs: flmatmul33 44/44, rfu000 40/40, convertmodelmeshamo 34/34, adxsjd 28/28,
load_140750 27/31, flcreatetexturehandle 26/26, flps2addmatrix 25/25, cvfs 25/25, adxf 23/23. Whole-game reach from
`main`: 2,600 of 11,912 (the rest goes through runtime-written pointers: PLW callbacks and the like).
Conclusion: decompiling up to the title means about 1,170 more functions, mostly flib/SDK/CRI, which the port shims replace anyway.
The 56 C + ~506 game asm is the real game share.

### 7.2 ISA features (whole ELF; boot closure in brackets)
| Feature | Count | Where / note |
|---|--:|---|
| COP2 / VU0 macro (lqc2/sqc2/qmtc2/vadd.../vcallms) | 367 insns in 42 funcs [8] | sceVu0* (Rot/Clip/ApplyMatrix), flmatMul 0x1255F0, flmatMul33 0x1256C0, flvecApplyMat(33) 0x125900/0x125860, flvecNormalize 0x125A60, flvecOuterProduct, flSqrt 0x125CC0, apply_mat 0x122850, sceGsSyncPath/ResetPath, sceVpu0Reset. No vcallms in game code. Small: one hand-written semantic per op (or shim the 11 fl* math functions, host_math.c already does). The 64 hits in `main_DATA_START` 0x36B080 are VU1 microcode (`vutext` bin 0x36B080..0x37C780), not EE code. |
| MMI 128-bit (real ALU ops) | 235 insns in 58 funcs [38] | plmatMul 0x139D80 (32), libc str* (pcpy/pnor/psubb word scans), mult1/div1. Small. |
| `paddub rd,rs,zero` (MWCC 128-bit move) | 36,481 in 7,876 funcs | One idiom: 128-bit GPR copy. Trivial for a recompiler that models 128-bit GPRs, but it means every GPR must be 128-bit (no 64-bit-only shortcut). |
| lq/sq | 41,960 (41,710 on `sp`) | Save/restore of 128-bit callee-saved regs; 250 data uses. |
| Jump tables (`jtbl_*`) | 7 | All in libc/SDK: _dtoa_r, sceGsSetDefLoadImage, sceGsExecStoreImage, _printf, _sceFs_Rcv_Intr, _vfprintf_r, _vfiprintf_r. MWCC game code uses compare chains: none in game C. |
| `jalr` (indirect calls) | 1,092 sites in 734 funcs [126] | PLW/effect callbacks and the 2,006 data pointer tables. Needs a guest-address -> host-function map; all function starts are known from symbol_addrs (11,889), so it can be built statically. |
| COP0 / syscall / eret / ei/di / cache | 165 funcs | Kernel/SDK plus game IRQ code: interrupt, vblank_e_handler, flPS2DmaInterrupt, mcHearAlarm, wait_alarm, setup, crt0 0x100008/0x1000C0. Must be HLE (host threads/events), not recompiled. |
| MMIO (lui 0x1000/0x1001/0x1200, SPR 0x7000) | 58 funcs | GS/DMA/VIF/timers: flFlip, flInitialize, flPS2Dma*, flPS2AddMatrix_0016..19, flPS2SendRenderState_*, flTransSS, flps0F00, sceGs*, VSync/VSync2, InitAlarm, sceSifInitCmd. All are already shim targets by name (port/FLIB.md). Recompiled, they would need a GS/DMA emulator. |
| IOP modules | SIO2MAN, PADMAN, MCMAN, MCSERV, modem/USB IRX + sound driver | Not EE code; out of reach of an EE recompiler. HLE at the sce*/sd* call level (stubs_sif.c, host_snd.c already do this). |
| Overlays / self-modifying code | none found | No overlay segments in config/cvs2.yaml. |

### 7.3 Fit and blockers for a PS2Recomp-style route
Fits well: one fixed ELF, full symbols, a function list known to be byte-exact, only 7 jump tables (all SDK),
little COP2/MMI ALU work, no overlays. A recompiler could emit all 11,889 functions as C and link them at once,
far ahead of the ~6,700 functions still to decompile.
Blockers (addresses above):
1. **Shim ABI mismatch (the main one).** port/shims take host 64-bit pointers and host struct layouts (host PLW 0x638 vs PS2 0x5D0).
   Recompiled code keeps PS2 32-bit addresses in a guest RAM array, so every shim needs a guest->host thunk (args/returns are
   guest addresses; structs stay in PS2 layout). The existing shims are reusable as semantics, not as linkable code.
   The 383 global functions in port/build/libport_shims.a (`nm -g`, incl. stubs) are the thunk list.
2. **MMIO + IRQ functions** (58 MMIO, 165 COP0/syscall): must be replaced at function granularity by HLE (same names as the shims);
   the recompiler must support "skip this function, call the host override".
3. **VU1 microcode** 0x36B080..0x37C780: not recompilable; already replaced by host_clay.c CPU transform, so through the override list.
4. **Indirect calls**: 1,092 `jalr` + 2,006 tables need a runtime dispatch on guest address; static map from symbol_addrs.
5. **Tool availability**: no recompiler is installed; PS2Recomp's maturity on MWCC output (128-bit regs, COP2 macro mode, FPU
   non-IEEE behaviour of the EE: no denormals/inf, round-to-zero) is **UNVERIFIED**. Trying it needs a clone/build: ask first.
   EE FPU semantics matter for frame data (ad_cam_set has 658 COP1 insns, game logic uses float positions).
Not a blocker: matching decomp is unaffected; recompiled functions can be swapped for matched C one by one if both use
the guest-memory ABI (the reverse of the current native-64-bit slice approach).

### 7.4 Recommendation
Hybrid. Static recomp of the EE ELF with function-level HLE overrides (the shim names) is the shortest route to a boot
path and a first title frame: about 1,174 asm functions on that path would otherwise have to be decompiled first.
Keep the decomp + native slices for understanding and for gradually replacing recompiled bodies. Step 1 (needs user OK
to clone/build a tool): recompile `main`'s init closure only, with guest RAM + thunks for flInitialize/CS_System_Init's
shim calls, and get to `TitleLogoDispInit` without drawing. The i686 Docker route does not help here: it needs the same
~1,174 functions as C first.

### 7.5 PS2Recomp spike results (2026-10-26, session 68)
PS2Recomp e5636981a1c9 built on macOS arm64 (recompiler + analyzer only; runtime not built). Analyzer + recompile of
build/SLUS_202.46.elf: 14,274 functions emitted in ~5 s (13,909 named + 365 `sub_*`). How port/recomp/README.md runs it.
| Feature | Result |
|---|---|
| 128-bit GPRs, `paddub rd,rs,zero` | GPRs are `__m128i`; paddub -> `_mm_adds_epu8` (correct, identity with $zero). e.g. 0x143DB8. |
| lq/sq | `READ128`/`WRITE128` on guest RAM (e.g. sq 0x2EE90C). OK. |
| COP2 macro (sceVu0*, flmatMul33 0x1256C0, apply_mat 0x122850) | lqc2/vmulax/vmaddz translated to SSE (sse2neon on arm64) with ACC + dest masks. No errors in EE code. flmatMul 0x1255F0 itself is plain lw/FPU, no COP2. |
| MMI / plmatMul 0x139D80 | plmatMul is EE FPU accumulator code (mula.s/madd.s/adda.s), not MMI: translated via f_acc. mult1/div1 (pipeline-1 HI1/LO1) translated (e.g. 0x2EC558). |
| 7 jtbl_ functions | _dtoa_r, _sceFs_Rcv_Intr, _vfprintf_r, _vfiprintf_r: recompiled with a `switch`. _printf, sceGsSetDefLoadImage, sceGsExecStoreImage: auto-stubbed to runtime handlers (bodies not compiled). |
| jalr | `runtime->dispatchGuestBranch(target)` (guest-address dispatch), with return-address re-entry labels; 1,092 sites need no config. Many "unresolved JR/JALR ... promoted N fallback entries" warnings (4,023 total): fallback entry labels, not errors. |
| EE FPU | ps2_fadd etc. flush denormals and clamp inf/NaN to +-max (EE model). **Gaps (UNVERIFIED in practice):** normal results use host round-to-nearest, EE rounds toward zero; `cvt.w.s` uses `nearbyintf` (rounds to nearest), EE truncates (e.g. 0x2F4BF0). fesetround(FE_TOWARDZERO) is only used in the VU1 core. Frame-data-relevant: needs a patch or check against ee_interp. |
| Errors | 13,784 unhandled-instruction errors in 189 functions, **all** `sub_*` in 0x36B330..0x3F1E90 (VU1 microcode + .data decoded as code, e.g. COP0 raw 0x43B10000 at 0x3B969C). Zero in real EE code (< 0x36B080). |
| MMIO | analyzer found 11 MMIO sites (e.g. 0x135A10 -> 0x10000000 timer, 0x37CBDC -> 0x1000F000 INTC); recompiled as runtime MMIO reads. |
Not done (usage budget): runtime build, link, guest->host thunk ABI, stepping main to TitleLogoDispInit (milestone 2).
Conclusion: the translator handles all EE ISA features of this ELF; remaining risk is runtime/HLE (overrides, IOP, GS) and FPU rounding, not decoding. Recommendation 7.4 stands.
- Session 69: ps2xRuntime + ps2xIOP + ps2EntryRunner build on macOS arm64 with no patches. tools/recomp_cfg.py
  (skip >= 0x36B080, stubs from port/recomp/overrides.txt + [mmio] functions) brings recompile errors to 0.
  Not done: override ABI, linking main's init closure, stepping to TitleLogoDispInit 0x3583D0 (port/recomp/README.md).

### 7.6 Override ABI + linked init probe (2026-10-26, session 70r)

ABI contract and limitations: `port/recomp/ABI.md`. Runtime dispatch overrides
and forwarding symbols for generated direct tail calls now share one boundary.
The original direct-dispatch inventory missed tail calls; including them gives
452 init addresses, with 30 flib boundaries. The build links **423 guest bodies**
(including main 0x1450E0); indirect callback reach is not a complete closure.
Six adapters implement checked flMemcpy, flCompact, flPS2SetDispalyXY,
flTan/flArcTan/flPow. The remaining 24 throw named Unimplemented errors; this
is **partial** milestone-1 coverage, not 30 implemented shim conversions.

`make -C port/recomp probe GENERATED=...` loads the ELF into guest RAM, bypasses
crt0, and executes main. Observed first unimplemented call: **flInitialize
0x00134D00**, from main's JAL at **0x001450EC** (after its delay slot).
**TitleLogoDispInit 0x003583D0 was not reached.** The native flInitialize shim
allocates a host malloc heap and updates host globals; exporting those pointers
into guest RAM would be invalid. Implement guest FMS/TmpBuff and synchronize
flPs2State/render globals before allowing this adapter to return success.
Other 23 failure adapters need signature/layout-specific marshalling as reached.
No synthetic successful boot initialization was substituted.

Verification: existing ps2_runtime target builds on arm64; fresh recomp_cfg.py +
ps2_recomp reports **3,847 warnings, 0 errors**; ABI tests pass (RAM aliases/bounds,
scalar return, callback context isolation, memcpy, pow, fail-closed init);
`make -C port test` passes; check_commit.sh and diff --check pass. The probe's
exit 2 denotes the logged unimplemented call. Linked input is session 69's local
zero-error out2; fresh translation is in /tmp/cvs2-recomp-70r/generated.
All generated bodies and objects remain ignored/local.

Next: implement flInitialize's guest RAM bootstrap (do not reuse host heap
pointers); implement flGetFrame/flAllocMemory using the guest FMS at 0x45F1F0
and an 8-byte guest frame (fmsGetFrame 0x137120 stores pointer +0, index +4;
fmsReleaseFrame 0x137140 reads them). Re-run the probe and log the next blocker,
then expand the linked closure through the main loop toward 0x3583D0. Kernel,
IRQ, asynchronous callbacks and FPU rounding remain unverified.

Session 71r: partial flInitialize guest bootstrap now implements the FMS,
sysmemmgr/descriptors and initial TmpBuff handles in guest RAM, plus verified
640x224 default-mode scalar globals through original 0x1350F0. flAllocMemory
and flGetFrame are implemented (8 implemented boundary adapters, 22 partial or
unimplemented); no native malloc pointer crosses the ABI. Arena policy and
assembly addresses are in recomp/ABI.md. flInitialize still fails explicitly
at its sceSifInitRpc continuation 0x106648 (original call 0x1350EC); it does
not return success. Remaining IOP/GS/framebuffer/render/audio/pad/IRQ work
means milestone 1 is partial. TitleLogoDispInit 0x3583D0 remains unreached.

Session 72r (2026-10-26): starting five-hour usage was 77%, above the 70%
handoff threshold; no implementation milestone or probe run began. Session
71r evidence above remains unchanged: 0x106648 is an adapter continuation
marker, not executed sceSifInitRpc; original JAL is 0x1350EC. Resume remaining
IOP/GS/framebuffer/render/audio/pad/IRQ initialization from original assembly
when usage permits, preserving guest addresses and direct-tail forwarders.

Session 73r (2026-10-26): starting five-hour usage 82% (weekly 44%);
usage-only handoff under the >=70% rule. No implementation or execution
evidence added; session 71r continuation and remaining initialization above
are unchanged. Milestone 1 remains partial; title was not probed.

Session 74r (2026-10-26): flInitialize's tail now runs from the original
assembly through synchronous guest calls (guest_bootstrap.cpp). IOP
0x1350EC..0x1351E0: SIF/CD init, sceSifRebootIop/SyncIop (retries are bounded
in the probe), sceFsReset, and 10 IRX modules loaded by the runtime IOP from the
local disc/ tree (probe argv[2] = cdRoot). GS/framebuffer 0x1351E8..0x1356F8:
sceGsResetPath, sceDmaReset, 10 DMA channel handles at flPs2State+0x39C (guest
addresses only), sceVpu0Reset, GIF/VIF1 control, sceGsResetGraph(0,1,2,1),
sceGsSetDefDBuffDc(state+0x50, 0, 640, 224, 3, 0x30, 1), flFrameBuf 0x45F210
in the psm-4 layout, flPS2VramInit. Milestone 2, 0x135700..0x135724: ps2McInit,
ps2TamsndInit, ps2CriadxInit (it finds 4 AFS files on disc), mlPADInitialize,
flPS2VramFullClear. **First blocker: sceGsSyncV 0x100B80, called at 0x135754.**
It waits for VSync and throws the runtime's EeDispatcherTransfer, which only
EeScheduler::run() may catch. The probe now exits 3 with "SCHEDULER TRANSFER".
sceGsSyncVCallback(interrupt), flPS2InitRenderState, the timer-0 writes and
`return 1` are implemented but have not run. Non-default interlace/PSM branches
throw Unimplemented. The closure has 544 guest bodies and 32 forwarders, with
fl* guest bodies and 6 observed indirect ADX callbacks listed with their source
addresses in tools/recomp_closure.py. TitleLogoDispInit 0x3583D0 has not been reached.
Next: run main under EeScheduler (guest thread + VBlank delivery) instead of
direct calls. The synchronous callback helper cannot be suspended.

Session 76r (2026-10-26): main 0x1450E0 now runs as EeScheduler thread 1
(sp 0x1FFF000, gp 0x3F7C70, same guest arena) with the scheduler's own VBlank
clock. flInitialize is split at its sceGsSyncV call 0x135754: `flinit_wait`
pushes a 16-byte probe frame (caller ra, wait count), sets pc/ra to the original
return address 0x13575C and calls the HLE wait on the thread's own context. The
wait blocks, unwinds to EeScheduler::run(), and resumes at 0x13575C
(`flinit_resume`, bound there) with v0 = field. One wait reached field 0; then
sceGsSyncVCallback(0x1357C0), flPS2InitRenderState, timer 0 and `return 1` run,
and main continues. Generated bodies are registered at every `case` resume label
(as upstream register_functions.cpp does), so main re-enters at 0x1450F4.
`callback()` trampolines checkpoint yields until the child returns and turns a
blocking callee into a fatal error (a borrowed context cannot resume).
Milestone 2: flSetRenderState (JAL 0x145108), flmatrMakeProjection/Viewport
chains, flPS2GetSystemTmpBuff, flPS2DmaAddQueue, flPS2SetClearColor and
flCompactClay (`return 1`) now run from original asm (GUEST_FLIB, 565 bodies,
29 forwarders). flMeltTransTerminate (Texture_Init 0x145078) is a thunk that
accepts only null 0x4706C0/0x4706D4 (guest malloc is not the original).
**First blocker: DTX_Init 0x2F92D8 (via PS2RNA_Init 0x2FD1E8, no direct JAL
caller) spins forever on sceSifBindRpc 0x106CB8 for CRI DTX RPC id 0x7D000000
(gp-0x61F0 = 0x3F1A80), client 0x3AB280, until client+0x24 != 0.** cri_adxi.irx
is loaded but the runtime IOP registers no server for that id. The probe stops
it with a 20 s watchdog (exit 4, thread 1 pc 0x2F9300). CS_InitLoad and
TitleLogoDispInit 0x3583D0 are not reached. No new indirect targets were needed.
Next: find whether cri_adxi's RPC server thread runs in the IOP emulator
(sceSifRegisterRpc 0x7D000000) or needs an HLE route; then rerun the probe.

Session 77r (2026-10-26): the DTX_Init 0x2F92D8 bind loop was not a missing
CRI server. The probe never called PS2Runtime::initialize() (it opens a
window), so the runtime bound GS/VU/IOP lazily on the first GS stub:
sceGsResetGraph (0x13527C, bootstrap_iop_gs) ran syncCoreSubsystems() ->
resetIop() after all ten IRX loads and wiped every IOP module, thread and RPC
server (lldb backtrace; snapshot before: 0 modules/threads/servers, 0 IOP
instructions). The probe now calls rt.syncCoreSubsystems() right after RAM
init. Result: 10 modules, 12 IOP threads, 5 RPC servers, ~700k IOP
instructions; sceSifBindRpc(0x3AB280, 0x7D000000) succeeds on its first call
and main passes DTX_Init/PS2RNA_Init. No HLE route and no PS2Recomp edits.
The `[IOP/RPC trace:unhandled] sid=0x0 rpc=0x10` at 0x336A74 is
SdrGetStateSend (from ps2TamsndInit 0x2EA134) calling sceSifCallRpc on
GetStClientData 0x556490, which was never bound: SdrInit 0x336030 binds
ClientData 0x5564C0 sid 0 first; sdr_initDev 0x335FA0 finds no server yet,
SdrDelayThread (SetAlarm + SleepThread) cannot block inside the synchronous
bootstrap_tail callback and returns < 0, so SdrInit returns -1 before the
sid 1 bind (lldb: only two sceSifBindRpc calls, sid 0 and 0x7D000000).
ps2TamsndInit ignores the result. Fix needs ps2TamsndInit on the thread's own
context (another flInitialize split) or IOP time before it; charging one
field of EE cycles before bootstrap_tail did not help (reverted).
**New first blocker: missing indirect target SJUNI_PutChunk 0x2FEF48 from
JALR 0x2FCE24 in ps2rna_init_psj 0x2FCC80** (watchdog exit 4, thread 1
dormant at 0x2FEF48). Milestone 2 not started (usage gate).

Session 77r milestone 2 (2026-10-26): **main reaches CS_InitLoad 0x13C410; the
first unimplemented call is flCreateTextureFromTIM2_2 0x2DFFE0, from the JAL
at 0x13C42C (ra 0x13C434), args a0 0x800680 (probe arena) / a1 4 / a2
0x39FC78** (probe exit 2). TitleLogoDispInit 0x3583D0 not reached. Steps:
- 25 indirect targets added to tools/recomp_closure.py INDIRECT with sources:
  CRI SJ/RNA/cvFs/DTX vtable calls, ADX server functions, the three ADXM
  thread entries (CreateThread +4) and `interrupt` 0x1357C0 (the
  sceGsSyncVCallback handler set at 0x13576C; without a body the scheduler
  never ran it, so ADXPS2_ExecVint 0x1358CC never woke ADX).
- Main priority: the probe enters at main and skips crt0 _InitSys 0x10BFE8 ->
  InitThread 0x104C00, which ends with ChangeThreadPriority(self, 1). At 0,
  adxm_SetupSafeThrd 0x2F0CC4 copied main's ReferThreadStatus priority into
  CreateThread and all ADX threads failed with -403. The probe now sets 1.
- flInitialize tail on the thread: ADXM_SetupThrd lowers main to 0x18
  (0x2F1114), so the ADX threads preempt it. That cannot happen in a
  borrowed callback ("guest callback blocked"). The tail now runs as guest
  calls on main's context through resume steps bound at the original return
  addresses 0x135708/10/18/20/2C (port/recomp ABI.md).
- Still open: SdrGetStateSend 0x336A74 sends rpc 0x10 and 0x8000000C to a
  client with no bound sid (unhandled). TSNDDRV (IRX 9, base 0x5B100) logs
  `unhandled import thmsgbx:4` at IOP pc 0x6087C; in the standard IOP export
  table that slot should be CreateMbx, so the sid 0 server likely never
  registers (UNVERIFIED). That gap is in PS2Recomp ps2xIOP, not in port code.

Session 79r (2026-10-26): **CS_InitLoad completes and main runs its first
frame through LoadTask; the probe now stops at flFlip 0x1358F0 (JAL main
0x14518C, ra 0x145194), no linked body (probe watchdog exit 4, make exit 2).**
TitleLogoDispInit 0x3583D0 not reached.
- flCreateTextureFromTIM2_2 0x2DFFE0 runs from original asm, no adapter: a0 is
  RAM_KEEP_WORK_START (TIM2 just loaded by LoadBin JAL 0x13C420), a1=4 is the
  texture mode (CS_InitLoad 0x13C430 `addiu a1,0,4`), stored to flTexture[i]+0
  by flPS2GetTextureInfoFromContext 0x131890; flPS2CreateTextureHandle returns
  1 for mode 4/1 before flPS2GetVramFreeArea or any DMA (0x131A70 -> 0x131B78),
  so only the system-memory copy is made. a2=0x39FC78 (adxf_obj) is a stale
  register left from earlier ADX code; the function never reads a2. Result is
  stored to SysFont (0x13C438). All fl callees touch guest RAM only (flTexture,
  flPalette, flVramControl list, queued VIF1 packets); flLogOut (error path)
  stays a boundary.
- Pad helpers 0x2D95A0/0x2D95F0/0x2D8F80/0x2D9500 are guest bodies:
  VBlankInIrq 0x13C050 -> CS_IORead JAL 0x13BCE0 -> mlPADGetALL JALs
  0x2D8F08/0x2D8F14/0x2D8F54.
- Main_Loop 0x2D7A30 and the main frame-loop callees (JALs 0x145140..0x145184)
  are closure roots; flBeginRender/flEndRender (flPs2State+0x3D4 = 1/2),
  flClear + flpsAddQueue (guest DMA queue) and leaf vec/mat math are guest
  bodies. No new indirect targets were hit.
- Open decision: flFlip sends the queued DMA chains (flPS2DmaSend /
  flPS2GIFSetDma -> sceDmaSend) and calls ps2TamsndControll -> SdrSendReq
  (the unbound Tamsnd client). Run it in guest against PS2Recomp's DMA/GS
  stubs, or replace it with a host override that drains the guest queue to
  the host renderer. Needs the user's choice.

Session 79r2 (2026-10-26): flFlip 0x1358F0 runs from asm with flPS2DmaSend,
flPS2GIFSetDma, flPS2DmaWait, TmpBuffFlush and SetMaterialDmaData (899 guest
bodies). ps2TamsndControll and flPS2DmaWait (0x135900) return. **Main now
spins in flFlip's VSINT wait 0x135940..0x135968 (ld GS CSR 0x12001000, bit
3), probe watchdog exit 4.** Two PS2Recomp gaps (tools/compilers, not fixed):
EeScheduler.cpp:1869 VBlankStart toggles CSR FIELD 0x2000 but never sets
VSINT 0x8; ps2_memory.cpp writeCsrHalf/Full treat only bits 0..1 as
write-one-to-clear, so flFlip's `sd 8` at 0x135974 would set VSINT instead
of clearing it. The DMA-leaf host recorder (flPS2DmaSend/flPS2GIFSetDma)
is not written yet.

Session 79r3 (2026-10-26): **frames advance; main runs Main_Loop through
MainInit and MainDemo into auto_load. At the 20 s watchdog (exit 4) main was
running (status 0) at flReloadTexture 0x133230, ra 0x13D138; one snapshot
does not show whether this is a busy loader or a loop (UNVERIFIED).**
TitleLogoDispInit 0x3583D0 not reached. 1043 guest bodies, 23 boundaries.
- VSINT workaround, port code only (init_thunks.cpp; PS2Recomp untouched per
  the user): the VBlank handler `interrupt` 0x1357C0 is wrapped to set CSR
  bit 3, and flFlip 0x1358F0 is wrapped to clear it on entry. The original
  generated bodies are called from the wrappers (lookupFunction in install).
  Real hardware latches VSINT from the last clear, not from flFlip entry.
- flPS2DmaInterrupt 0x1238C0 (AddDmacHandler at 0x1237B8) is a guest body;
  without it flPS2DmaWait spun forever on the second frame.
- INDIRECT: main_loop_jmp__50 0x39A580 (MainInit/MainDemo/MainGame/MainMenu
  from main_loop_sub 0x2D7AB8), init_system/init_exit (MainInit 0x2D78D8),
  demo_init/demo_auto (MainDemo 0x2D5CD4), auto_load00/01/02/03/07/14 (auto_load 0x344B7C).
- GUEST_FLIB: flCreateTextureFromMemory, flLock/Unlock Texture/Palette
  (flPS2StoreImage reads VRAM back through SDK sceGsExecStoreImage, i.e.
  PS2Recomp's GS VRAM), flReloadTexture, flps0600/0D00/0F00 draw helpers.
- The host flMemcpy override now hands non-RAM spans to the generated body
  (flps0F00 0x126674 copies to scratchpad 0x70000000).

Session 80r (2026-10-26): **main is not stuck at flReloadTexture; it waits on
the auto_load memory-card yes/no prompt.** The probe counts flFlip 0x1358F0
entries (flip wrapper, init_thunks.cpp) and samples them each second with
Sys 0x3F2570 bytes 0..3; `CVS2_PROBE_SECONDS` sets the watchdog (default 20).
- 60 s run: flips rise steadily (946 at 60 s, vsync tick 1489, ~16 flips/s on
  the host), so flReloadTexture 0x133230 is per-frame work. Exit 2 from make
  (probe exit 4, watchdog).
- 30 s run: Sys[0..3] = 1 6 20 0 at t+10 s, then 1 6 7 1 from t+13 s to the
  end: auto_load 0x344B60 dispatches on Sys+2 (lb 0x2 at 0x344B6C via
  auto_load_jmp__121), so state 7 = auto_load07 0x345790, which calls
  yes_no_check 0x345200 (a0=0xA) every frame and only advances
  (next_auto_load 0xA or 0x10) on result 1/2. Memcard GetInfo/Sync repeat on
  ports 0/1 meanwhile (808 GetInfo lines in 60 s). Which dialog message 0xA is
  is UNVERIFIED.
- Next needs a user decision: inject pad input in the probe (e.g. a scripted
  button press after N flips through the pad path mlPADGetALL), pre-seed a
  memory card image in mc0/mc1 so auto_load takes another branch, or skip
  auto_load by state. No new INDIRECT/GUEST_FLIB entries; 1043 guest bodies,
  23 boundaries unchanged. TitleLogoDispInit 0x3583D0 not reached.

Session 80r2 (2026-10-26): **scripted pad input answers the auto_load07
prompt; MainDemo advances to state 9.** `CVS2_PROBE_PAD="flip:buttons:frames,..."`
holds PS2 buttons (hex, data[2] | data[3] << 8) from that flFlip count through
PS2Recomp's existing test hook ps2_stubs::setPadOverrideState (no PS2Recomp
change); the flip wrapper calls `on_flip`. `ELF=` overrides the guest image
(use `ELF=../../disc/SLUS_202.46` while another session rebuilds build/: a
draft build made bootstrap_iop_gs retry IOPRP234.IMG forever, before the
watchdog thread starts; UNVERIFIED which build difference caused it).
- yes/no OK = Psw+4 bit 0x10 (joy_ok_ck_each 0x1532A0..; joy_ok_ck_sub
  0x153280 returns 0x10). Cross (0x4000) at flip 150 for 4 flips: Sys+2
  7 -> 0x10 (auto_load10 0x345AC0), then Sys bytes 1 9 0 0 (MainDemo state
  9) by t+20 s.
- INDIRECT: auto_load10 (auto_load 0x344B7C); ngp_check/demo_flush/demo_acc/
  demo_adx 0x2D6270/90/B0/D0 (MainDemo jalr 0x2D5CD4). 1048 guest bodies.
- Probe (40 s, pad 150:4000:4, disc ELF): make exit 2, probe exit 4, 155 flips
  (frames stop at 155: main is dormant on the missing target), blocker JR at
  0x2D62E8 (in demo_adx) -> 0x2D62F0 (demo_adx00). TitleLogoDispInit not reached.

Session 84r (2026-10-26): **MainDemo runs demo_adx and the rank demo; no
missing target in 40 s.** The JR at 0x2D62E8 is demo_adx's tail call through
demo_adx_jmp__124 0x3F17F0 (`demo_adx_jmp__124[Sys+2]()`, src/demo.c), entries
demo_adx00 0x2D62F0 / demo_adx01 0x2D6390, both added with that source.
- INDIRECT (source in each comment): Pull_work_end/top/next (0x2D820C),
  screen_fade_in/out (0x2C0934), draw_screen (0x2D7CF4), draw_dm00 (0x2D7C04),
  demo_spr_work_move, sel_item00, dm08_mv (0x2D8130), demo_rank (0x2D5CD4),
  rank_demo00/01 (0x2BEF44), the full dm08 tables (dm08_id_jmp__254 0x384AD0
  via JR 0x16B1C8; dm08_id00..03 init/move via JR at idNN+0x14),
  flPS2AddMatrix_0000..0019 (flExecuteClay JALR 0x12A0F8, pointer from clay
  record +0x40 -> +0x10), ADX/SJ: SJUNI_UngetChunk, SJUNI_GetNumData,
  adxsjd_get_wr, adxb_DefAddWr.
- GUEST_FLIB (asm-checked: no hardware addresses; COP2 only in flmatMul33,
  VU0 macro ops as in 42 already-generated sceVu0* bodies): flRelease
  Palette/TextureHandle + flPS2DmaTerminate; flGetRenderState/GetClearColor;
  flCreate/ReleaseClayHandle subtree; flReleaseFrame (-> fmsReleaseFrame on
  flFMS, the layout host guest_frame writes); flCreate/ReleaseInitMotion
  SetHandle; flGetHierarchy/Num/Data; flExecuteClay subtree + AddMatrix
  callees; flmat* builders + flSinCos; flUpdateSSPalette. Their throwing
  init_thunks.cpp overrides were removed (left: BMP/PIC texture loaders).
  VU1 execution of the queued clay packets in PS2Recomp UNVERIFIED.
- 1215 guest bodies, 12 boundary forwarders (was 1048 / 23).
- Probe (40 s, pad 150:4000:4, disc ELF): make exit 2, probe exit 4
  (watchdog), 609 flips (~12/s, still rising), Sys bytes 1 1 1 0 (MainDemo
  state 1 = demo_rank, rank_demo01). No blocker; TitleLogoDispInit 0x3583D0
  not reached in 40 s (UNVERIFIED whether the attract loop or a Start press
  leads there).

Session 84r2 (2026-10-26): **Start press reaches demo_wait00 ->
TitleLogoDispInit 0x3583D0.** MainDemo 0x2D5CB0 sets Sys+1 = 5 when Psw+2
bit 0x8000 is held (src/demo.c); main_demo_jmp__38 0x39A4B0[5] = demo_wait,
whose JALR 0x2D6484 indexes demo_wait_jmp__145 0x39A4E0; demo_wait00 calls
TitleLogoDispInit and advances Sys+2.
- INDIRECT from the tables (sources in comments): demo_demo/play/wait/pal
  (0x2D5CD4), demo_wait00..02 (0x2D6484), rank_demo02/03 (0x2BEF44); loop:
  dm15_00_00 0x3587F0 (0x2D8130), draw_AdDemo 0x178AE0 (0x2D7C04).
- 1245 guest bodies, 13 boundary forwarders.
- Probe (90 s, CVS2_PROBE_PAD=150:4000:4,700:0008:6, disc ELF): make exit 2,
  probe exit 4 (watchdog), 1206 flips, no missing target. Sys samples:
  6 7 1 (auto_load07) at t+13, 9 1 0 at t+16, 1 1 0 (rank demo) at t+28,
  5 1 0 from t+47 (flip ~701) to the end, i.e. demo_wait00 ran (TitleLogoDispInit
  called) and demo_wait01 runs each frame. Raw pad 0x0008 = Start ->
  Psw 0x8000 inferred from that state change. What is drawn is UNVERIFIED (no image output).

Session 84r3 (2026-10-27): **second Start leaves the title for the main menu
(Sys+0 = 3).** demo_wait01 0x2D65xx advances on a Start edge (Psw+2|Psw+12
bit 0x8000; src/demo.c), fades and resets; main then switches Sys+0 1 -> 3
and runs cs_main_menu (JALR 0x151DE4 through cs_main_menu_jmp__66 0x381950)
with cs_menu_move (JR 0x153458 through cs_menu_move_jp__432 0x3819D0).
- INDIRECT +20: both menu tables in full from the ELF, plus loop targets
  draw_dm23 0x1789E0 (0x2D7C04) and cs_menu_move 0x153440 (0x2D8130).
- 1367 guest bodies, 13 boundary forwarders.
- Probe (200 s, CVS2_PROBE_PAD=150:4000:4,700:0008:6,900:0008:6, disc ELF):
  make exit 2, probe exit 4, 1608 flips, no missing target. Sys samples:
  1 5 1 0 (title, flip 702), 1 5 2 0 (flip 910), 3 2 0 0 (flip 922),
  3 3 0 0 (flip 960) to the end. Which menu screen Sys 3/3 is, and what is
  drawn, UNVERIFIED. The pad script counts flips, not seconds: a loaded host
  managed only 666 flips in 100 s and never pressed Start, so use >= 200 s.

Session 84r4 (2026-10-27): **Cross on the menu runs character select through
ratio select to the wipe-out.** Cross presses (pad 0x4000) take Sys 3 4 ->
3 6 -> 2 1 1 1; select_main/sel_main (JALR 0x1B52C0) then runs pl_sel_init1/2,
pl_sel_demo, pl_sel_main with pl_select_pl_sub (JR 0x1B6958: sub_ck, sub_pl,
sub_end_ck, sub_end, sub_wait1), pl_sel_wait, rs_sel_init/main/end,
ratio_sub_init/wait/sel/dec/end (JR 0x2BFDD8), sel_item10 00..08 (JR
0x1BEA38, sel_item10_jmp__51 0x38BEF0), dm02_move (JR 0x163138) and
screen_wipe_out/wipe_out00..02/wipe_screen_mv/draw_wipe.
- INDIRECT +87 (each with source; whole tables read from the ELF where the
  dispatcher's table is known). GUEST_FLIB unchanged.
- 1522 guest bodies, 13 boundary forwarders.
- Probe (300 s, CVS2_PROBE_PAD=150:4000:4,700:0008:6,900:0008:6, then
  4000:6 every 200 flips from 1100 to 2700): 3910 flips, no missing target,
  watchdog stop. Sys stays 2 1 1 1 from flip ~1700 to the end; which
  characters/ratio were picked, what follows the wipe (order select /
  versus screen), and what is drawn are UNVERIFIED.

Session 84r5 (2026-11-01, P01): **Ratio select wipe transitions to versus screen
demo (`Sys 2 1 2 1`) with all dm03 and screen wipe dispatchers matched.**
- Post-wipe state identification:
  When ratio select completes (`SelWork[0] = 10` -> `11` `rs_sel_end`, `SelWork[0x18] = 0x30`),
  the 40-frame fade countdown decrements to 0, triggering `sel_exit` (`0x1B6370`), setting
  `Sys[2] = 2`, `Sys[3] = 0`.
  `game_root_main` calls `game_main` (`0x2D70E0`), advancing to `Sys 2 1 2 0`.
  `GameMainMove` (`0x1911AC`) dispatches through `game_main_jmp__41` (`0x00389EA0`):
  - `game_main_jmp__41[0]` = `stage_init` (`0x00191220`) -> state `Sys 2 1 2 0`. Sets stage/match
    data and increments `Sys[3]` to 1.
  - `game_main_jmp__41[1]` = `start_demo` (`0x00191670`) -> state `Sys 2 1 2 1` (Versus screen demo).
  - `game_main_jmp__41[2]` = `game_body` (`0x00191D60`) -> state `Sys 2 1 2 2` (Fight gameplay loop).
- Dispatch tables added to `tools/recomp_closure.py`:
  - `game_main_jmp__41` (`0x00389EA0`): `0x191220` (`stage_init`), `0x191670` (`start_demo`),
    `0x191D60` (`game_body`), `0x193870` (`clear_demo`), `0x1938B0` (`boss_demo`),
    `0x193A60` (`replay_save`), `0x193A80` (`net_wait`), `0x1911F0` (`rival_demo`), `0x193A70` (`replay_resave`).
  - `game_body_jmp__259` (`0x00389ED0`): `0x191D90` (`body_load`), `0x192070` (`body_init`),
    `0x1921E0` (`body_sync`), `0x192260` (`body_round`), `0x192660` (`body_main`),
    `0x192950` (`body_wait`), `0x192B90` (`body_score`), `0x1931A0` (`body_exit`).
  - `here_demo_jmp__38` (`0x0038A340`) / `here_demo_jmp__71` (`0x0038A360`): `0x198330`..`0x1984E0`
    (challenger overlay reached if Start pressed on 2P).
  - Versus screen object move dispatcher: `dm03_mv` (`0x00166BA0`, called by `Work_move` `0x2D8138`),
    dispatching through `dm03_id_jmp__168` (`0x00383D10`) with 19 targets (`dm03_id00` `0x166BC0`
    through `dm03_id12` `0x168820`), each dispatching to paired `_init` and `_move` functions
    via sub-tables `0x003EFF98..0x003F002C`.
  - Screen transition dispatcher: `screen_move` (`0x002C0900`, JALR `0x2C0934`) via `screen_tbl`
    (`0x00395700`): `screen_fade_in` (`0x2C03A0`), `screen_fade_out` (`0x2C0450`),
    `screen_stop_in` (`0x2C04E0`), `screen_stop_out` (`0x2C0580`), `screen_stop_here` (`0x2C0620`),
    `screen_wipe_in` (`0x2C0630`), `screen_wipe_out` (`0x2C0790`).
  - Sub-table `0x003956D8` via `screen_wipe_in` / `screen_wipe_out`: `wipe_in00` (`0x2C0680`),
    `wipe_in01` (`0x2C0710`), `wipe_in02` (`0x2C0750`), `wipe_out00` (`0x2C07E0`),
    `wipe_out01` (`0x2C0890`), `wipe_out02` (`0x2C08D0`).
  - GUEST_FLIB helpers: `0x145210`, `0x145250` (`flMeltTransInitialize`, `flMeltTransChangeData`),
    `0x34C8D0`, `0x34C8F0` (`flMISCGetSerialID`, `flMISCGetDate`).
- 1968 guest bodies, 15 boundary forwarders.
- Probe verification (260 s, CVS2_PROBE_PAD with 4000:6 every 200 flips up to 3500):
  flips reached 3502 without halting on missing indirect targets. Transitions observed:
  - `Sys 2 1 1 1` (select screen) -> `Sys 2 1 2 0` (`stage_init`, flip ~3020) -> `Sys 2 1 2 1` (`start_demo`, flip 3027+).
  - Versus screen wipe-in completes cleanly, running thread 1 stays in `Running` (status 0) at `flFlip` (`0x1359d4`).
  - Next state: when `start_demo` finishes displaying character portraits/versus art, it writes `Sys[3] = 2` (`0x191D18`), entering `Sys 2 1 2 2` (`game_body`).

Session 84r6 (2026-11-02, P02): **Fight loop entered headless (`Sys 2 1 2 2`) and verified over 40+ gameplay seconds with zero missing indirect dispatch targets.**
- Fight loop state sequence:
  - Transition: at flip 3544, `start_demo` (`0x191670`) finishes versus screen demo, writes `Sys[3] = 2` at `0x191D18`.
  - Main dispatcher `GameMainMove` (`0x1911AC`) invokes `game_main_jmp__41[2]` (`0x191D60`, `game_body`).
  - `game_body` executes through `game_body_jmp__259` (`0x389ED0`):
    - `0x191D90` (`body_load`): loads character sprites, motion data, stage assets, allocations via `flCreateSSHandle` (`0x121570`), `flCreateTextureHandle` (`0x1317B0`), `flCreatePaletteHandle` (`0x131BE0`).
    - `0x192070` (`body_init`): initializes match structures, player parameters (`edit_player_set`), character action state tables.
    - `0x1921E0` (`body_sync`): synchronizes frame clocks.
    - `0x192260` (`body_round`): round counter, round start presentation sequencing.
    - `0x192660` (`body_main`): primary gameplay loop, calling `player_move` (`0x266FC0`), `Hitck_move` (`0x2D8580`), `command_check` (`0x294240`), `Work_move` (`0x2D8138`), and DMA rendering pipelines.
- Closure expansion:
  - Added math thunk for `flSqrt` (`0x125CC0`) and HLE transition stubs `flMeltTrans` (`0x1452F0`) / `flMeltTransUpdate` (`0x1452E0`) to `port/recomp/init_thunks.cpp`.
  - Added 789 effect engine pairs (`efct*` and `pls*` tables in `0x17xxxx` and `0x28xxxx`), 42 stage/sign targets, 20 battle pit/work prog targets, and 168 command engine targets to `tools/recomp_closure.py`.
  - Mapped all function pointer dispatch tables in game data segments (`0x380000..0x3F6000`), expanding closure to 12,815 recompiled guest bodies and 14 boundary forwarders.
  - Identified 380 internal basic-block switch tables (2,034 resume labels) and mapped them into `switch_resume_labels.json` registered in `tools/recomp_build.py`.
  - Updated `tools/recomp_build.py` to link via response file (`@objects.rsp`) avoiding OS command-line length limits.
- Probe verification (300 s, `CVS2_PROBE_PAD` with Cross cadence):
  - Game transitions cleanly through Title -> Memory Card -> Mode Select -> Character Select (`SelWork = 11,3,0,48`) -> Versus Screen (`Sys 2 1 2 1`, flip 3027..3543) -> Fight Gameplay (`Sys 2 1 2 2`, flip 3544+).
  - Actively executes fight gameplay frames (`Sys 2 1 2 2`) from flip 3544 through flip 3548+ (over 40 seconds of battle processing) with 474+ active fight DMA dispatches.
  - 0 missing indirect targets logged throughout the entire fight run.
