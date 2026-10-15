# flib (`fl*`) middleware survey (2026-10-15)

Scope: the 13 TUs whose splat names start with `fl` (cvs2.yaml 0x22E80-0x36E30, plus
`flcreatetexturefrommemory` 0x44950 and `flupdate` 0x1D9520): 222 functions, ~90 KB.
**Decompiled in src/: 0. All 222 are still `INCLUDE_ASM`.** (`mflinit.c`, the game-side glue, has 6/12 in C:
`mflRegister/TemporaryUse/Retrieve/Release/Compact`, `flPADWorkClear`.) Allocator backends `fms*`
(set_136DB0) and `plmem*` are asm too.

So the port cannot reuse any flib C: every hardware-facing call is shimmed by name. Matched game C calls
77 of them today (`tools/symbols.txt [flib]`); calls made only from asm are not visible yet.

## Groups (instr counts from asm/nonmatchings)

| Subsystem | Functions | Notes |
|---|---|---|
| **File** | flFileWrite, flFileAppend (2) | `"cdrom0:"+strupr(name)+";1"` over sceOpen/Write/Lseek/Close. **Shimmed (host_file.c).** |
| **Memory** | flAllocMemory, flAllocMemoryS, flGetFrame, flReleaseFrame, flMemcpy, flMemset, flCompact, flPS2GetSystemMemoryHandle, flPS2GetSystemBuffAdrs, flPS2ReleaseSystemMemory, flPS2SystemTmpBuffInit/Flush, flPS2GetSystemTmpBuff (13) | Thin wrappers: `fms*(&flFMS, ...)` frame heap, `mfl*`->`plmem*(sysmemmgr)` handles; TmpBuff = 2x 512 KB ring in `flPs2State+0x3D4..0x3E8`, waits on flFlip when full. **Shimmed (host_mem.c)**: frame heap per fms* asm; handles at fl* level (malloc, flCompact no-op); TmpBuff overflow = abort (PS2 hangs). |
| **Math** | flmat* (25), flvec* (7), flSin/Cos/Tan/ArcTan/Pow/Sqrt/SinCos/RoundOff, flmatrMakeProjection/Viewport, flPS2MakeClipProjection (~40) | Pure VU0 math; host-portable with plain float code. Trig already on libm. |
| **Pad** | tarPADInit/Read, PADRead_for_PS2 (612 instrs), pad_port_open, ps2PADWorkClear, tarPADFixedAnalogSelectSwitch, mlPADConfigSetACRtoXX, flupdate_pad_* (3), mlPADFixedAnalogSelectSwitch, padconf_setup_depth (12) | Decodes scePadRead into `tarpad_root`. scePad* is shimmed (SDL); this decode layer is the gap. |
| **Memcard glue** | ps2McInit, ps2McModuleInit, ps2McSync (3) | Over sceMc* (shimmed). |
| **Graphics: DMA/VIF/GIF** | flPS2Dma* (10), flPS2VIF1* (9), flPS2GIFSetDma, flPS2StoreImage, flUpdateSSPalette, flpsAddQueue, flps0600/0D00/0F00 (~27) | Packet building; the port replaces it, not emulates it. |
| **Graphics: render state/frame** | flSetRenderState (492), flGetRenderState, flPS2SendRenderState_* (5), flPS2InitRenderState, Set/GetClearColor, flBegin/EndRender, flClear, flFlip, flInitialize (688), flPS2SetDispalyXY, interrupt (~19) | -> SDL/GL frame + state. |
| **Graphics: VRAM/texture** | flPS2Vram* / list mgmt (13), texture & palette handles, lock/unlock, Conv4/8to32 swizzles, flReloadTexture, flCreateTextureFromMemory, plMEMSet*ContextFromThd (~38) | Swizzle code is pure and testable; handles map to host textures. |
| **Graphics: clay/material/matrix upload** | flPS2*Clay*, flPS2SetMaterialData*, flPS2ConvClayData (844), flPS2SetShaderParam (840), flPS2AddMatrix_00xx (25 variants, ~6.5 KB), flGetHierarchy*, motion-set handles (~55) | Model pipeline; largest and most PS2-specific. |
| **Misc** | flPS2IopModuleLoad, flInitPhaseStarted/Finished, flLogOut, CS_System_Init, Palette_Init, Texture_Init, begin/end_render, main (~10) | `main` lives here. |
| **Sound** | none | Sound is outside flib: sd*N, Tamsnd, ADXT (already separate shim groups). |

## Proposed shim order
1. **File** (done): 2 functions, existing fileio backing, no state.
2. **Memory** (done): `fms*` semantics from set_136DB0: FMS = {mem, bottom0, top0, bottom, top, align}; flInitialize sets align 0x40.
   flAllocMemory rounds size up to align and takes from the bottom, flAllocMemoryS from the top; NULL when bottom+n > top.
   flGetFrame saves `{bottom, 0}`, flReleaseFrame restores it (top allocations persist). Handles: the port shims
   flPS2GetSystemMemoryHandle/BuffAdrs/ReleaseSystemMemory/flCompact directly (plmem compaction moves blocks; host
   mallocs never move, so mfl*/plmem* are not needed). TmpBuff: Flush rewinds buffer `index` (flPs2State+0x3D8,
   `port_tmpbuff_select` on the host); overflow spins on flFlip on the PS2, aborts on the host.
3. **Math**: ~40 pure functions, unit-testable against hand-computed matrices; needed by every draw path. Matrix layout (row vs column, `flmatMul` operand order) must be read from the asm before writing.
4. **Pad decode** (PADRead_for_PS2 -> tarpad_root): makes input reach game logic; scePad* shims already exist.
5. **Memcard glue** (3, trivial over sceMc*).
6. **Render frame/state + texture/VRAM** -> SDL2/GL backend (flInitialize, flFlip, flClear, render state, texture handles + swizzles).
7. **Clay/material/AddMatrix** model pipeline, last: largest, and needs the AMO/clay format (NOTES "Asset formats", tools/clay.py).
