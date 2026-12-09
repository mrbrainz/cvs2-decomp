# flib (`fl*`) middleware survey (2026-10-15)

> The recomp (port/recomp/, tools/recomp_*.py, PS2Recomp) was removed in P202 (2026-12-06). Paths to it below are history; its files are in commit 0069085d (`git show 0069085d:port/recomp/README.md`).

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
| **Math** | flmat* (25), flvec* (7), flSin/Cos/Tan/ArcTan/Pow/Sqrt/SinCos/RoundOff, flmatrMakeProjection/Viewport, flPS2MakeClipProjection (~40) | Pure VU0/FPU math. **Shimmed (host_math.c)**, conventions below; tested in tests/test_host_math.c. |
| **Pad** | tarPADInit/Read, PADRead_for_PS2 (612 instrs), mlPADGetALL/flPADACRConf (mflinit glue), pad_port_open, ps2PADWorkClear, tarPADFixedAnalogSelectSwitch, mlPADConfigSetACRtoXX, flupdate_pad_* (3), mlPADFixedAnalogSelectSwitch, padconf_setup_depth (12) | Decodes scePadRead into `tarpad_root`. **Shimmed (host_paddec.c)** with Set_Interface_Type/update_pad_stick_dir/lever_analog_to_digital (set_136DB0); see Pad decode below. mflinit glue shimmed in host_padglue.c (Pad glue). |
| **Memcard glue** | ps2McInit, ps2McModuleInit, ps2McSync (3) | Over sceMc* (shimmed). **Shimmed (host_mcglue.c)**, state `Ps2_card_work` in include/port_mc.h; tested in tests/test_host_io.c. |
| **Graphics: DMA/VIF/GIF** | flPS2Dma* (10), flPS2VIF1* (9), flPS2GIFSetDma, flPS2StoreImage, flUpdateSSPalette, flpsAddQueue, flps0600/0D00/0F00 (~27) | Packet building; the port replaces it, not emulates it. **flps0F00/0D00/0600 + flpsAddQueue shimmed (host_draw.c)**: they rasterise into the host frame (see Draw path); raw packets dropped. flTransSS + flCreate/ReleaseSSHandle + flUpdateSSSystem shimmed (host_ss.c, see Sprite sets); flUpdateSSPalette still a stub. |
| **Graphics: render state/frame** | flSetRenderState (492), flGetRenderState, flPS2SendRenderState_* (5), flPS2InitRenderState, Set/GetClearColor, flBegin/EndRender, flClear, flFlip, flInitialize (688), flPS2SetDispalyXY, interrupt (~19) | **Shimmed (host_render.c)**: state globals per the asm (see Render state), host RGBA frame buffer, flFlip -> SDL2 present + 60 Hz + TmpBuff swap; GS packets (SendRenderState_*) dropped. Tested in tests/test_host_gfx.c. |
| **Graphics: VRAM/texture** | flPS2Vram* / list mgmt (13), texture & palette handles, lock/unlock, Conv4/8to32 swizzles, flReloadTexture, flCreateTextureFromMemory, plMEMSet*ContextFromThd (~38) | **Shimmed (host_tex.c)**: Conv4/8to32 1:1 with the ELF tables; flTexture/flPalette handle tables + info/size/VRAM-block helpers per the asm; pixels kept linear in a system-memory handle (no VRAM list, no swizzle on upload); lock returns the buffer. VRAM list functions not needed. |
| **Graphics: clay/material/matrix upload** | flPS2*Clay*, flPS2SetMaterialData*, flPS2ConvClayData (844), flPS2SetShaderParam (840), flPS2AddMatrix_00xx (25 variants, ~6.5 KB), flGetHierarchy*, motion-set handles (~55) | Model pipeline. **flCreateClayHandle/flExecuteClay/flReleaseClayHandle/flCompactClay shimmed (host_clay.c)**: VU1 replaced by a CPU transform + port_draw_triangle (see Clay pipeline). Hierarchy/motion-set handles shimmed (host_motion.c, see Hierarchy and motion sets). |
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
3. **Math** (done): 40 functions in host_math.c (see Math conventions).
4. **Pad decode + glue** (done): host_paddec.c + host_padglue.c (mlPADInitialize/ConfigSet/GetALL, flPADACRConf,
   flPADWorkClear, flpad_ram_clear), tests/test_host_pad.c. Host keys/SDL pad now reach flpad_root/flpad_conf.
5. **Memcard glue** (done): host_mcglue.c. The per-call wrappers ps2McOpen/Read/Write/... are game code (pshl15, asm):
   they refuse while `Ps2_card_work.cmd` != 0, issue sceMc*, store cmd (sceMcFunc no.) + args, and arm retry=5 if 0.
   ps2McSync(wait): cmd 0 -> 0; polls sceMcSync(1, &cmd, &result) (wait=0: != 1 -> -1; wait!=0: loop);
   error (result < 0; != 0 for Close/Flush/Delete/Format; GetInfo < -2) -> retry--, re-issue via the wrapper, -1
   (wait loops); retries gone -> cmd=0, 1; success -> cmd=retry=0, 0. GetInfo -1/-2 -> cmd=0, 1.
   ps2McInit loops sceMcInit while -101, clears Ps2_card_work/Ps2_slot_work, 1. ps2McModuleInit loads IRX on
   the PS2, host no-op returning 1. Host sceMcGetEntSpace now reports cmd 0x12 (was 0x80).
6. **Render frame/state + texture/VRAM** (done): host_render.c + host_tex.c, layouts in include/port_gfx.h, tests in
   tests/test_host_gfx.c. Frame = host RGBA buffer presented by flFlip through SDL_Renderer (a streaming texture);
   `PORT_HEADLESS=1` skips the window. 2D primitives come from host_draw.c (step 7); models need the clay/AddMatrix pipeline (step 8). Not done: lock modes 1-3 (PS2 converts formats via
   plConvertContext; host logs and returns the native buffer), PaletteConvertRECtoNATIVE (host keeps file order),
   GL texture upload of `dirty` handles, and real resolution modes (flInitialize keeps 640x448).
7. **2D draw path** (done): host_draw.c, tests in tests/test_host_gfx.c (see Draw path).
   Asset loader (host_asset.c, port_asset.h, tests/test_host_asset.c): `tools/tex.py ptx` texture sets ->
   flCreateTextureFromMemory (indexed kept, CLUT in index order with the TIM2 CSM1 swap undone for host_draw's
   clut[idx], 32-bit alpha written 0..255 so flPS2ConvertAlpha restores it; < 32 or non-power-of-two sizes are
   rejected as flib does, handle 0); `tools/clay.py pmd` models (materials, textures, unrolled strips) with
   port_pmd_bind: material texture index -> AMO texture record position -> handle (pairing UNVERIFIED).
8. **Clay/material/AddMatrix** (done, host-side VU1 stand-in): host_clay.c, tests in tests/test_host_gfx.c (see Clay pipeline).

## Math conventions (read from asm/nonmatchings/flmatmul33)
- Matrix = `float[4][4]` (0x40 bytes), row-major, **row vectors**: `v' = v * M`. Translation is row 3 (+0x30/0x34/0x38);
  flmatMakeTrans/SetTrans write it, w column (+0x0C/0x1C/0x2C) is 0 for affine matrices.
- `flmatMul(d, a, b)` = **a * b** (each row of a times b; VU0 `vmulax/vmadd*` over b's rows), so a is applied first.
  Copies both operands to the stack first, so d may alias either.
- `*33` variants touch only the upper-left 3x3 (+0x00..0x08, 0x10..0x18, 0x20..0x28): flmatInit33/MakeScale33 never
  write w or row 3; flmatMul33 computes `.xyz` of 3 rows and stores 9 floats. `flmatMul33_2(m, a)`: **m = a * m**.
  `flmatScaleFactor33(m, sx, sy, sz)`: m = S * m (scales rows).
- `flmatRotX/Y/Z33(m, a)`: m = m * R, per row: X: (y,z) -> (c y - s z, s y + c z); Y: (x,z) -> (c x + s z, -s x + c z);
  Z: (x,y) -> (c x - s y, s x + c y). `flmatRotXYZ33` = X, then Y, then Z. `flmatSetXYZ33(m, x, y, z)` writes the 3x3 of
  Rx*Ry*Rz, i.e. RotXYZ33 applied to identity.
- Angles: radians. flSin/Cos/Tan/Pow are `j sinf/cosf/tanf/powf`; **flArcTan(x) = atanf(x)** (one argument; the old
  shim used atan2f(y,x)); **flRoundOff(x) returns x** (`jr ra; mov.s f0,f12`, the old shim used roundf); flSqrt = VU0
  vsqrt; flSinCos(a, &s, &c).
- Vectors: `flvecApplyMat(d, v4, m)` = (x,y,z,w) * m, writes 4 floats; `flvecApplyMat33(d, v3, m)` writes 3.
  `flvecApplyMatTrans(d, v3, m)`: (x,y,z,1) * m, then xyz *= 1/w (w left in d[3]); w == 0 zeroes all 4.
  `flvecOuterProduct(d, a, b)` = a x b; flvecInnerProduct = 3-component dot; flvecNormalize uses vrsqrt (zero stays zero).
- `flvecrRotTransPers(d, v)`: ApplyMatTrans with flMATRIX[0] * flMATRIX[33] * flACRVIEWPROJ.
- `flmatMakeLookAt(m, eye, at, up)`: z = norm(eye - at), x = norm(norm(up) x z), y = z x x; x/y/z are the **columns**,
  row 3 = -(eye.x, eye.y, eye.z), m33 = 1.
- `flmatMakeProjection(m, near, far, fov, aspect)`: GL-style in row form: m00 = cot(fov/2)/aspect, m11 = cot(fov/2),
  m22 = -(n+f)/(n-f), m23 = -1, m32 = -2nf/(n-f), m33 = 0 (z = -n -> +1, z = -f -> -1 after the divide).
- `flmatMakeViewport(m, x, y, w, h, near, far)`: flACRVIEWPORT = screen-space viewport (m00 = (w/2)/1.333333,
  m11 = -h/2, m22 = far-near, row 3 = (x+w/2, y+h/2, near, 1)); if `flPs2State+0` == 0 (field mode) y and h are
  halved for m; m adds the GS offset 2048 - flWidth/2 (resp. flHeight), m22 *= -0.5*`flPs2State+0x30`, m32 = 0.5*that.
  Sets flViewportCX/CY/DX/DY/DW/DH, LX/LY = 2048 - |2048 - C| (guard band), then flmatMakeClipViewport -> flPS2VIEWPORT.
- `flPS2MakeClipProjection(m)`: flPS2CLIPPROJ = m with m00 = 2 m00 / (LX/(DW/2)) / 1.333333, m11 = 2 m11 / (LY/(DH/2)).
- `flmatrMakeProjection(idx, ...)` / `flmatrMakeViewport(idx, ...)`: build into flMATRIX[idx] (35 slots; [32] = 0x800,
  [33] = 0x840, [34] = 0x880), then flPS2VIEWPROJ = [32] * [34], flACRVIEWPROJ = [32] * flACRVIEWPORT; Viewport also
  sends SCISSOR(x, y, w, h) (y/h halved in field mode). On the host these flib globals are defined in host_math.c.
- No matched game C calls flmat*/flvec* directly yet (only asm), so struct layouts above come from the asm alone.

## Pad decode (read from asm/nonmatchings/flinitphasestarted, flupdate, set_136DB0)
Flow per frame: `mlPADGetALL` -> `tarPADRead` -> `PADRead_for_PS2(n)` x4 -> scePad* -> `tarpad_root[4]`; mlPADGetALL then copies
each TARPAD into `flpad_root` (via `flpad_adr`) and runs flupdate_pad_button_data/on_cnt; flPADACRConf builds the
second set (flpad_adr+4) with padconf_setup_depth/flupdate_pad_stick_dir. Structs in `port/include/port_pad.h`.

**TARPAD** (0x34, `tarpad_root` 0xD0 = 4 pads): +0 u8 state (ps2slot.state: 0 not opened, 1 good data,
2 stable but not read yet or the read failed), +1 u8 kind (0x01 face-button pressure, 0x02 L/R pressure, 0x10 d-pad pressure, 0x20 left stick,
0x40 right stick), +2 u16 type (0 none, 1 DualShock/digital, 0x8000 other; from Set_Interface_Type: id 0x79 -> 1/0x73,
0x73 -> 1/0x60, 0x41 -> 1/0, 0x63 -> 8 -> 0x8000, 0 -> 0, else 0x8000), +4 u8 port, +5 u8 slot, +6 u8 ext (CurExID != 0),
+8 u32 sw, +0xC u8 depth[16] (per soft bit: 0x7F when pressed; for pressure buttons pressure/2, 0 when below
`ps2pad_config[n][0]`), +0x1C left stick, +0x28 right stick. Stick (0xC): s16 x, y (byte-0x80, clamped to -127), s16 pow
(min(127, |v|)), s16 ang (degrees, atan2(-y, x)), f32 rad (0..2pi); pow < dead zone (`ps2pad_config[n][1]`/`[2]`) zeroes it.
Only sw/depth/sticks change per frame; types other than 0x20/0x10/8/4/2/1 zero sw and the stick x/y.

**sw bits** (soft = `flpad_io_map[i]` = 1 << i; hard = active-high halfword `~(rdata[2] | rdata[3] << 8)`):

| bit | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 | 12 | 13 | 14 | 15 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| button | UP | DOWN | LEFT | RIGHT | CROSS | CIRCLE | R2 | L2 | SQUARE | TRI | R1 | L1 | L3 | R3 | SELECT | START |
| hard | 0x10 | 0x40 | 0x80 | 0x20 | 0x4000 | 0x2000 | 0x200 | 0x100 | 0x8000 | 0x1000 | 0x800 | 0x400 | 0x2 | 0x4 | 0x1 | 0x8 |
| pressure byte | 2 | 3 | 1 | 0 | 6 | 5 | 11 | 10 | 7 | 4 | 9 | 8 | - | - | - | - |

Pressure byte k = rdata[8 + k] (R L U D tri circle cross square L1 R1 L2 R2). tarPADRead then cancels opposing
directions (`etclever_wrong_data`: U+D -> neither, L+R -> neither) and ORs the sticks as digital directions:
bits 16..19 left stick, 20..23 right (`ps2lever_analog_to_digital[(y+127)>>5][(x+127)>>5]`, an 8x8 table with the
centre 4x2 block neutral). Bits 24+ are unused.

**ps2slot** (0xC x4): state, phase, port, slot, id (last rdata[1]), ext, -, -, dma ptr. tarPADInit opens ports 0 and 1
slot 0 (MtapPort = -1), pads 2/3 stay state 0 and PADRead_for_PS2 returns 0 for them. Phase machine: 0x0A
InfoMode(CurID, CurExID; ext overrides) -> 4: 0x28 (analog lock if flPadFixedAnalogSelectSwitch: 0x29 SetMainMode(1),
0x2A wait ReqState), 7: 0x46 InfoPressMode -> 0x4C EnterPressMode -> 0x4D wait -> 0x5A; else 0x5A reads. A change of
rdata[1] goes back to 0x0A (so a fresh pad takes ~11 frames to settle), a good read -> state 1, a failed read or status
byte 0xFF -> the previous buffer (state 2), GetState 0 ->
state 1 and the cleared buffer, GetState 7 -> state 2, re-query. Changing flPadFixedAnalogSelectSwitch vs flPadFASS
also re-queries. The host scePadInfoMode returns 7 for both CurID and CurExID, so pads enter pressure mode (0x79).
`ps2pad_config[4][4]` s16: threshold, L dead zone, R dead zone (default {1,1,1,0}; mlPADConfigSetACRtoXX).

**flpad_root** (0x88 x4, game side; written by mlPADGetALL): +0 state, +1 kind, +2 type, +4 port..ext, +8 sw,
+0xC old, +0x10 trigger (new & ~old), +0x14 release (old & ~new), +0x18 trigger|release, +0x1C depth[16],
+0x2C/+0x38 sticks, +0x44 copy of trigger, +0x48 u16 hold counters x24 (u8 increment saturating at 0xFF, cleared as u16
on release). flupdate_pad_stick_dir uses atan2(y, x) (no negate) and tests x + y == 0, as the asm does.

**Pad glue** (read from asm/nonmatchings/mflinit; shimmed in host_padglue.c, structs FLPAD/FLPAD_CONFIG in port_pad.h).
`mlPADInitialize`: tarPADInit, flPADWorkClear (zero flpad_root + flpad_conf, 0x220 each), flpad_adr = {flpad_root,
flpad_conf}, mlPADConfigSet(&fltpad_config_basic, 0..3); returns tarPADInit's result. `mlPADConfigSet(c, n)` copies 0x2C
bytes into flpad_config[n] and calls mlPADConfigSetACRtoXX(n, +0x24, +0x26, +0x28). `mlPADGetALL`: tarPADRead; per pad
copy state/kind/type/port word, sticks, depth[16]; NumOfValidPads counts type != 0 && != 0x8000; flupdate_pad_button_data
(tarpad sw), on_cnt, +0x44 = trigger; then flPADACRConf.
**flpad_config** (0x2C x4): +0 map[24] (soft bit i -> output bit; 0x18 none), +0x18 8 bytes unused, +0x20 flip[3] (d-pad,
left stick, right stick), +0x24 s16 threshold, +0x26/+0x28 dead zones. Default `fltpad_config_basic` (0x3C2200): identity
map, no flip, 1/1/1. Flip modes (`fllever_flip_data[4][16]` on the UDLR nibble, `fllever_depth_flip_data[4][4]`):
1 swaps L/R, 2 swaps U/D, 3 both. **flPADACRConf** builds flpad_conf[n] from flpad_root[n]: flips the d-pad nibble and the
stick nibbles (bits 16..19, 20..23), reorders depth[0..3] by the d-pad flip, clears conf depth, then for each of 24 bits ORs
io_map[map[i]] and raises conf depth[map[i]] (map < 16; map >= 0x19 would call padconf_setup_depth with io_map read past the
table, host skips). Depth for bits 16..23 comes from uninitialised stack on the PS2 (host: 0). Then button_data/on_cnt,
+0x44 = trigger, and the conf sticks are flipped **in place** (1: x = -x, ang = 540 - ang; 2: y = -y, ang = 360 - ang;
3: both, ang += 180; then ang %= 360) + flupdate_pad_stick_dir. Quirk: nothing copies the root sticks into flpad_conf, so
conf stick values stay as cleared.
**Consumers** (grep asm/ + src/, 2026-10-15): outside mflinit only CS_IORead (cs_13B5A0) and vib_connect_ck (vib) use
flpad_adr, both as `lw %gp_rel(flpad_adr)` = word 0 = **flpad_root** (stride 0x88): CS_IORead copies root +0x2C/+0x2E
(left stick x/y, when kind byte +1 & 0x30) into Psw +0xC/+0xE and reads +0x8 button bits; vib_connect_ck reads +0x6.
No code reads flpad_adr+4 / flpad_conf, so the unfilled conf sticks are harmless.

## Render state (read from asm/nonmatchings/flps2sendrenderstate, flps2vraminit)
`flSetRenderState(s, v)` always returns 1. Codes: 0x19..0x38 copy a matrix into flMATRIX[s-0x19] and set flMATRIXFLAG bit
(s-0x19) (v = NULL clears it); 0x39..0x58 copy 0x4C bytes into flMATERIAL[s-0x39]; 0x59..0x5B copy 0x5C bytes into
flLIGHT[s-0x59] and normalise its +0x34 vector. Others: 1 -> flSystemRenderState bits 0x380 (1: 0x100, 2: 0x80);
2 -> bits 0xC (1: 4, 2: 8); 4..7 -> word [s] after flViewportDW, i.e. flTextureStage[0/1] (4 also flCTH; 6/7 alias
flVramNum/flVramList on the PS2, kept separate on the host); 0xC -> bit 0x40 (v == 1); 0xD -> flSystemRenderOperation
bits 0xC00 (v or-ed in) + ALPHA; 0xE flAmbient; 0xF flFogColor (+FOGCOL); 0x10/0x11 flFogStart/End (float bits);
0x12 -> bits 0x18000 cleared, 0x8000 if v; 0x14 clear colour (flPs2State+0x380); 0x15 -> bits 3 (2: 2); 0x16 copy
flMATRIX[33]; 0x17 copy flMATRIX[32], recompute flPS2VIEWPROJ/flACRVIEWPROJ; 0x18 {x,y,w,h,near,far} ->
flmatrMakeViewport(0x22); (0x16-0x18 set flMATRIXFLAG = -1); 0x5C -> keep low 24 bits, or v; 0x5D -> operation low byte
(+ALPHA); 0x5F flAlphaRefValue; 0x60 bit 0x4000; 0x61 operation bit 0x10000 (+TEX1); 0x62 operation bits 0x60000
(0x20000 only); 0x64 bit 0x20000; 0x65 flFadeColor; 0x67 flPs2ZOpe for v in {0,1,3,7} (+TEST).
`flGetRenderState(s)` (s < 0x5C, else 0): 1 -> 0x80: 2, 0x100: 1, else 0; 4..7 the words above; 0x14 clear colour;
0x15 -> bits 3, 0 reads as 1; 0x16/0x17 &flMATRIX[33]/[32]; 0x18 &flACRVIEWPORT; 0x19..0x38 &flMATRIX[]; 0x39..0x58
&flMATERIAL[]; others 0. flBegin/EndRender store 1/2 at flPs2State+0x3D4. flClear(mode, 0xAARRGGBB): mode 0 colour+Z,
1 colour only, else nothing; returns 0. flFlip: each buffer swap
clears the new frame to black and Z 0 (sceGsSetDefDBuffDc clear = 1, 0x1352DC); a non-zero clear colour is filled over it,
under the display list the frame just built (P154, `port_frame_clear`);
swaps the TmpBuff index (flPs2State+0x3D8). Texture handles: flTexture/flPalette 256 x 0x40 (port_gfx.h); texture
handle = index+1 (full: 257), palette = (index+1) << 16 from flPS2GetPaletteHandle; flCreateTextureFromMemory
returns palette << 16 | texture. thd: s16 w, h; format (low nibble bytes/pixel, high 0/0x10 4-bit/0x20 8-bit indexed);
pixels; CLUT after the pixels. psm from bytes/pixel: 4 -> 0, 3 -> 1, 2 -> 2, 1 -> 0x13, 0 -> 0x14; width/height
must be 32..1024 powers of two. 32-bit images get flPS2ConvertAlpha (0xFF -> 0x80, else a/2, min 1).

## Draw path (read from asm/nonmatchings/flgethierarchynum, flps2setmaterialdata, flps2sendrenderstate)
Callers (all asm today): flps0F00 from cpSprPut, FontPut, nfDisp_Sprite; flps0D00 from cpBeta, draw_fade_screen,
draw_reverse_screen, draw_work_board_sub/sub2; flps0600 from cpExecuteClay; flpsAddQueue also from flClear and flTransSS.
begin_render = flBeginRender + state 0x5D = 0x32 + 0x61 = 0; end_render = 0x5D = 1 + flEndRender.

| func | argument | GIF template | PRIM |
|---|---|---|---|
| flps0F00 | 0x34: v0 {x,y,z,q}, v1 {x,y,z,q}, +0x20 colour, +0x24 s0,t0, +0x2C s1,t1 | DrawSpr3DTF_data (PRIM TEX0 CLAMP RGBAQ ST XYZ2 ST XYZ2) | 0x56 sprite+TME+ABE |
| flps0D00 | 0x24: v0, v1, +0x20 colour | DrawSpr3DF_data (PRIM RGBAQ XYZ2 XYZ2) | 0x46 sprite+ABE |
| flps0600 | 0x4C: v[3] {x,y,z,q}, +0x30 colour, +0x34 st[3] | DrawTri3DTF_data (PRIM TEX0 CLAMP RGBAQ (ST XYZ2) x3) | 0x53 triangle+TME+ABE |

All return 1; the textured ones return 0 when flPS2Set_TEX0_CLAMP_Register rejects flCTH (texture index 0 or no VRAM
base; host: not `used`). flCTH = texture | palette << 16 (state 4). Colour: flPS2ConvColor(argb, mode) halves bytes like
flPS2ConvertAlpha (0xFF -> 0x80, else v/2, min 1, 0 stays 0): mode 0 (textured) all four, mode 1 (flat) alpha only,
then RGBAQ = R,G,B,A bytes, Q = q. ST is written as s*q, t*q (normalised UVs). Screen: x - flPs2State+0x38C,
y - flPs2State+0x390 (halved in field mode, flPs2State+0 == 0), plus the GS offset 0x384/0x388, 12.4 fixed; Z =
-0.5 (z - 1) * flPs2State+0x30. TEX0: TCC=1, TFX=0 (MODULATE), CLUT CSM1 at the palette's VRAM; CLAMP from
operation bits 0x60000 (0: REPEAT, else REGION_CLAMP 0..width/height).

ALPHA from flSystemRenderOperation (flPS2SendRenderState_ALPHA; low nibble picks the row, bits 4..7 the column;
anything else sends nothing). Value = A | B<<2 | C<<4 | D<<6 | FIX<<32, out = ((A - B) * C >> 7) + D,
A/B/D 0 Cs 1 Cd 2 zero, C 0 As 1 Ad 2 FIX; F = FIX 0x80:

| low \ high | 0x00 | 0x10 | 0x20 | 0x30 | 0x40 | 0x50 |
|---|---|---|---|---|---|---|
| 0 | F 0xAA | F 0x6A | 0x89 | 0x46 | 0x99 | 0x56 |
| 1 | F 0xA8 | (op & 0xC00) 0: F 0x29, 0x400: F 0xA4 | 0x09 | 0x06 | 0x19 | 0x16 |
| 2 | 0x88 | 0x48 | - | 0x44 | - | - |
| 3 | 0x02 | - | 0x01 | - | - | - |
| 4 | 0x98 | 0x58 | - | - | - | 0x54 |
| 5 | 0x12 | - | - | - | 0x11 | - |

So 0x32 (begin_render) = 0x44 Cs*As + Cd*(1-As); 1 (end_render) = F 0xA8 opaque; 0x12 = 0x48 additive.

Host (host_draw.c): rasterises into port_framebuffer() in frame pixels (x - 0x38C, y - 0x390; no field halving,
the host frame is always 640x448, and flFlip now presents it 1:1 instead of stretching y by 2). Sprite covers
x0 <= px < x1 sampled at pixel centres with UVs linear across; triangle uses edge functions with a top-left
rule and perspective STQ. Point sampling from the linear pixels (CT32 alpha already halved, CT24 alpha 0x80,
CT16 alpha bit -> 0x80 / 0, T8/T4 through the CLUT in file order, alpha as stored, T4 low nibble = even pixel),
MODULATE (tex * colour >> 7 per channel, alpha too), then the ALPHA blend above; frame alpha = As.

TEST (flPS2SendRenderState_TEST, sent by flSetRenderState 0x67 only when flPs2ZOpe changes; flPS2InitRenderState
sends 1): `test_reg_tbl__286` via jump table anon_304: ZOpe 0 -> 0x1000F (ZTST NEVER), 1 -> 0x5000F (GEQUAL), 3 ->
0x7000F (GREATER), 7 -> 0x3000F (ALWAYS). Every entry has ATE=1, ATST=NOTEQUAL, AREF=0, AFAIL=KEEP, i.e. the alpha
test only drops As == 0; flAlphaRefValue (state 0x5F) is stored but no flib code reads it. TEX1
(flPS2SendRenderState_TEX1 0x127C70, bne at 0x127CD8): operation bit 0x10000 (state 0x61) set -> 0 (NEAREST), clear -> 0x60
(MMAG/MMIN LINEAR); `draw_bilinear_set(on)` passes 0 for on (P154: the host had it inverted).
Host: `port_gs_test` holds the last TEST sent (0 = none yet: no tests); host Z buffer of floats (GS Z, larger =
nearer), sprites take Z from the second vertex, triangles interpolate it; Z is written whenever a pixel passes
(ZBUF.ZMSK assumed 0, UNVERIFIED: the ZBUF setup in flInitialize was not read); flClear mode 0 and the flFlip clear
reset it to 0. Bilinear = 2x2 texels around (u*w - 0.5, v*h - 0.5), wrap/clamp per texel.
`port_draw_triangle` (Gouraud RGBA + Z + STQ) is the shared rasteriser for flps0600 and the clay renderer.
Not done: fog, field mode.

## Clay pipeline (read from asm/nonmatchings/flps2setmaterialdata, flreleaseclayhandle, flps2addmatrix, convertmodelmeshamo)
MLCLAY (0x24, built by ConvertModelMeshAMO_NormalModel/2 from an AMO mesh; WeightModel not read): +0 type 0x21000
(0x1000 = strips carry index lists; | 0x400000 when CheckMaterialChangeAMO finds per-strip materials; weight models
0x100000), +4 strip count, +8 u16 strip stream, +0xC kind (0x35 NormalModel: textured, st; 0x25 NormalModel2: no
st), +0x10 vertices, +0x14 count, +0x18 vertex bytes, +0x1C stream bytes, +0x20 s16 material-list count. Vertex 0x24 (kind 0x35;
0x1C for 0x25, no st; 0x28 for weight models 0x235): f32 pos[3], f32 normal[3], u32 0xAARRGGBB at +0x18 (fptoui of the
AMO float colour), f32 st[2] at +0x1C. Strip:
u16 `n | 0x8000` (culled) or `| 0x4000` (two-sided), u16 material if 0x400000, 4 bytes if 0x100000, u16 idx[n] if 0x1000.

flPS2Clay: 0x400 x 0x170. flCreateClayHandle(ml, flags): first entry with +4 == 0, cleared; +0 flags, +4 type,
+8 kind, +0xC flSystemRenderState; unless flags & 4 the MLCLAY is copied into a system handle (+0x14; header, strips
at +0x30, vertices 16-aligned after) and re-read via flPS2GetMLCLAY. flPS2CreateClay = flPS2SetShaderParam (+0x3C id,
+0x40 descriptor; -1 = no shader -> fail, handle released, 0) + flPS2GetClaySize (+0x28 material count, +0x50
distinct material ids ascending, +0x30 triangles, +0x34 strip vertices, +0x38 material changes, handles +0x1C VU
packets, +0x20 material packets, +0x24 per-change table) + flPS2ConvClayData. Material ids index flMATERIAL[] (0x4C,
filled by plAMOSetMaterialData: +0x04 RGBA from AMO +0x10, +0x14 from +0x20, +0x24 from +0x00, +0x44 texture
handle, +0x48 int power from +0x30); flPS2SetMaterialData packs +0x04 (alpha * 128) and +0x24 per material type
(descriptor +0x14, 6 types). flPS2ClayMakeTextureList: +0x70[i] = material texture, +0xF0 = distinct non-zero
handles except those whose texture (and palette) entry has flags == 3; count +0x2C. flExecuteClay(h): unless flags & 4,
a changed flSystemRenderState re-creates the clay; material packets are rebuilt every call into TmpBuff unless flags &
2 (kept in +0x20); flReloadTexture(+0x2C, +0xF0) when non-empty; VU1 program upload when flPs2State+0x3C4 != +0x3C;
descriptor +0x10 (AddMatrix) builds the matrix packet; flMATRIXFLAG = 0; returns 1. flReleaseClayHandle: 0 if free,
else frees the 4 handles, clears, 1. flCompactClay: returns 1.

Shader select (flPS2SetShaderParam): key = state & 0xFFFFFF (top byte 0, 1 or 6 picks one of three trees), then
`type | kind` (0x21025/0x21035, | 0x400000). Over all 37 keys the descriptors whose AddMatrix reads flLIGHT are
exactly the keys with bit 0x100 (state 1 = 1): lit iff state & 0x100. Keys with 0x8000 (state 0x12) use the fog
uploaders, 0x4000/0x20000 the multi-matrix ones. AddMatrix_0000 (lit) uploads: ambient = flAmbient RGB/255 *
descriptor +0x28 (I: 128.0 for kind 0x35, 255.0 for kind 0x25), A * 0.5; flMATRIX[0] * flMATRIX[33] * flPS2VIEWPROJ and
* flPS2CLIPPROJ; the 3 light directions -flLIGHT[i]+0x34 through transpose(flMATRIX[0]) (normalised); light colours
flLIGHT[i]+0x04; sum of flLIGHT[i]+0x24 * scale; 128.0. AddMatrix_0005 (unlit): ambient + the two matrices only.

### VU1 microcode (tools/vudis.py; read 2026-10-24)
`--chain` decodes one inline DMA packet: MPGs, BASE/OFFSET/STCYCL, UNPACK and DIRECT, with addresses,
GIF tags at VU 0x3EE/0x3EF and packed A+D writes. It does not follow DMA NEXT/REF/CALL links; unsupported
VIF commands stop explicitly. All 49 descriptor chains decode, with unchanged MPG disassembly (2026-10-25).
Shader descriptor `param_KKKK_MMMM` (flreleaseclayhandle data, 0x2C): +0x00 DMA chain = one DMAtag (id end) + VIF
NOP + MPG to VU addr 0, `python3 tools/vudis.py disc/SLUS_202.46 --chain <+0>` disassembles it; +0x0C program bytes
(flExecuteClay stores (+0xC - +8) >> 3 in flPs2State+0x3C8 and uploads when flPs2State+0x3C4 != shader id); +0x10
AddMatrix; +0x14 material packet type (flPS2SetMaterialData case); +0x18 VU input format = mdl_input_data[i]
{qw/vertex, mask 1 pos, 2 normal, 4 colour, 8 st, 0x10/0x20 weights}; +0x1C GIF format = mdl_output_data[i] {PRIM,
REGS, NREG}: 0 = PRIM 0x5C (tri-strip, Gouraud, TME, ABE) STQ RGBA XYZ2, 1 = 0x4C (no TME) RGBA XYZ2; ConvClayData
ORs FGE (0x20) when state & 0x18000 == 0x8000; +0x28 I. MMMM = model: 0002 kind 0x35, 0006 kind 0x25, 0004 weights.

**Session 37 correction:** the clay batch tags below use **XYZF2**, including the base pass.
Older `XYZ2` labels in this clay section describe the coordinate lane informally and are incorrect
as GIF register names. See the descriptor audit below; sprite/board XYZ2 labels are unaffected.

Shader select, full (key = state & 0xFFFFFF with top byte 0; accepts type|kind 0x21025/0x421025 (k25), 0x21035/0x421035
(k35), 0x121235/0x521235 (k235); anything else -> -1 and flCreateClayHandle fails):
0x102 k35 0 / k235 1 / k25 2 (param_0001); 0x20102 k35 3 / k25 4 (0002); 0x106 k35 5 / k235 6 (0007, specular, material
type 2); 0x100 k35 7 / k25 8 (0008); 0x20100 k35 9 / k25 10 (0009); 0x0 k35 11 / k25 12 (000f); 0x2 k35 13 / k25 14 (0010); 0x20000 k35 15 / k25 16 (0011); 0x20002
k35 17 / k25 18 (0012); k35 only: 0x142 19, 0x8102 20, 0x28102 21, 0x8100 22, 0x8000 23, 0x8002 24, 0x28100 25, 0x28000 26,
0x28002 27, 0x4102 28, 0x24102 29, 0x4100 30, 0x24100 31, 0x4002 32, 0x24002 33, 0x4000 34, 0x24000 35, 0xC102 36,
0x2C102 37, 0xC100 38, 0x2C100 39, 0xC002 40, 0x2C002 41, 0xC000 42, 0x2C000 44, 0x28040 45, 0x2C040 46, 0x2C140 47;
top byte 1 + k25 48 (0100, AddMatrix_000C); top byte 6 + k235 49 (0500, AddMatrix_000D). State bits 0x4/0x8/0x80
(states 2, 1 = 2) are in no key.

VU input (flPS2ConvClayData, one qw per mask bit): pos (x, y, z, w = 0x8000 on the first two vertices of a strip:
ADC), normal (nx, ny, nz, 1.0), colour (kind 0x35: R, G, B, A all * 0.5; kind 0x25: R, G, B, A * 0.5; floats of the
bytes), st (s, t, 1.0, 0). Formats: param_0001 pos+n(+st), 0008 pos+n+col(+st), 000f pos+col(+st), 0010 pos(+st).
Batch header word 1 = strip (GIF tag copied, NLOOP += 2: output lags two vertices through VU mem 1018-1023), else a
material packet (count qws of GIF A+D passed through, then the colours below).
Material packet types 0 (textured)/1 (no texture): vf29 = (+0x04, +0x08, +0x0C, +0x10 * 128), vf30 = +0x24..+0x30;
types 3/4 (vertex colour shaders) carry no colour; 2 adds +0x14 and the +0x48 power.
VU data (AddMatrix_0000 lit / _0005 unlit, unpacked at qw 0): qw0 = flAmbient R, G, B / 255 * I; qw1-4 W *
flPS2VIEWPROJ; qw5-8 W * flPS2CLIPPROJ (W = flMATRIX[0] * flMATRIX[33]); lit also qw9-11 = transpose of the 3
object-space light directions (normalise(-flLIGHT[i]+0x34 * transpose(flMATRIX[0] 3x3))), qw12-14 flLIGHT[i]+0x04,
qw15 = sum flLIGHT[i]+0x24 * I (light ambient; w 128).
Per vertex (row vectors): S = p * M1, Q = 1/S.w, XYZ2 = ftoi4(S.xyz * Q) (GS window coords; Z also gets the *16),
STQ = (s, t, 1) * Q; C = p * M2, CLIPW flags (|x|, |y|, |z| > |w|); FCAND 0x3FFFF: the vertex gets ADC (no kick)
if it or either previous vertex is outside, or it carries the strip-start 0x8000. No clipping and no culling (the
0x8000/0x4000 strip header bits are masked off by ConvClayData; GS draws both windings). dl_i = max(0, n . l_i)
with the raw vertex normal. Colour (FTOI0 = truncate; I = 128 or 255; all mins per component):
- 0x102 lit, material colour (param_0001): D_i = min(I, lcol_i * matD * I), A = min(I, (qw0 + qw15) * matA) per
  material; RGB = min(I, A + sum dl_i D_i); alpha = matD.a * 128. The vertex colour is not used.
- 0x100 lit, vertex colour (0008): RGB = min(I, min(I, qw0 + qw15) + sum dl_i * lcol_i * vcol) (ambient not
  modulated by vcol); alpha = vcol.a.
- 0x002 unlit, material colour (0010): RGB = min(I, matD * I); alpha = matD.a * 128.
- 0x000 unlit, vertex colour (000f): RGBA = vcol.

Variant bits (read 2026-10-25; every key is a combination of these over the four families; the qw numbers shift per
variant, the values do not):
- 0x20000 fade (param_0002/0009/0011/0012/00x..., AddMatrix_000E/000F/0012/0013/0014/0015/0016/0017/0019): extra qw =
  flFadeColor R, G, B, A / 255; the final four colour lanes are multiplied by it before FTOI0 (lit material: after the
  min(I), alpha = matD.a * 128 * F.a; vertex colour: alpha = vcol.a * F.a).
- 0x8000 fog (k35 only; 0016-001d, 0x2C...): qw (flFogEnd, 1 / (flFogEnd - flFogStart)) (qw9 unlit, qw16 lit);
  F = FTOI4(clamp((end - S.w) * k * 255, 0, 255)) goes to the XYZF2 F byte (w lane bits 4-11) with the ADC bit;
  S.w = the W*flPS2VIEWPROJ w. ConvClayData sets PRIM FGE; FOGCOL is the GS register (flFogColor).
- 0x4000 texture matrix (k35 only; 001e-0025): qw = flMATRIX[1] rows 0, 1, 3; st' = (s, t, 1) * those (xy lanes)
  before the Q multiply.
- 0x40 clipper (state 0xC = 1; keys 0x142, 0x28040, 0x2C040, 0x2C140: param_0015/0030/0031/0032, 0x1098-0x12B0 byte
  programs, AddMatrix_0016-0019 also upload flPS2VIEWPORT): FCOR 0xFDF7DF.. per plane drops a triangle whose three
  vertices are outside the same plane; otherwise 6 BAL'd plane routines clip it in W*flPS2CLIPPROJ space and the
  pieces are projected through flPS2VIEWPORT. The plane routines' lerp details are not read (host: linear in clip
  space).
- 0x4 specular (key 0x106 only: param_0007 k35, 422 instructions in two MPGs; material type 2; AddMatrix_0003): qw1-4
  W, 5-8 W*flPS2VIEWPROJ, 9-12 W*flPS2CLIPPROJ, 13-15 transposed normalise(-dir * flMATRIX[33] 3x3) (view space),
  16-18 flLIGHT+0x04, 19 sum flLIGHT+0x24 * 128, 20-22 normalise(dir * flMATRIX[33] 3x3) (rows), 23-25 flLIGHT[i]+0x14.
  Material packet adds vf31 = +0x14..+0x20 and (n, squaring) from +0x48: 0..2 -> (1, 1), 2^k (k 2..8) -> (k, 1),
  other p -> (p - 1, 0). Pass 1: n = normalise(n * W 3x3), dl_i against the view-space lights, colour as 0x102.
  Pass 2 (a second GIF stream kicked after pass 1, its GIF tag copied from VU 1007): V = normalise(-p * W),
  s_i = max(0, normalise(V - hdir_i) . n) then squared n times (power 2^n) or multiplied n times (power n + 1);
  RGB = min(255, sum s_i * min(255, flLIGHT[i]+0x14 * material +0x14 * 255)), alpha 0x80, same XYZ. VU 1007 is
  written by the shader's own upload chain after the MPGs (param_0007_0002 at 0x36D8B8, param_0007_0004 at 0x36E208;
  tools/vudis.py --chain now prints the trailing VIF/GIF state too): VIF BASE/OFFSET 0x1A/0x1EA (k35) or 0x96/0x1AC (k235), STCYCL 4/4, UNPACK V4-32 1 qw -> 0x3EF
  (0x6C0103EF at 0x36D8C4 / 0x36E214), then DIRECT 4 qw: A+D TEX1_2 = 0x60, TEST_2 = 0x5000F (ATE, ATST NOTEQUAL
  AREF 0, ZTE, ZTST GEQUAL), ALPHA_2 = 0x80_00000029 ((Cd - 0) * FIX 0x80 >> 7 + Cs: additive). The tag: NLOOP 0
  (the program fills it), EOP, PRE, PRIM 0x24C (tri-strip, IIP, ABE, CTXT 1; no TME, no FGE), FLG packed, NREG 2,
  REGS RGBAQ XYZF2. So pass 2 is an untextured additive Gouraud strip in GS context 2. The context-2 FRAME/ZBUF are
  not read (host: same buffers).
- Top byte 1: param_0100_0006 (0x37FE30; chain 0x376D20, 150 instructions; k25; AddMatrix_000C 0x12DA70; VU input
  format 2 = pos + normal; GIF format 0 = PRIM 0x5C STQ RGBA XYZ2; material type 0). AddMatrix_000C: qw0 ambient * I
  (unused), qw1-4 W, qw5-8 W*flPS2VIEWPROJ, qw9-12 W*flPS2CLIPPROJ. A sphere map: ST = (n * W 3x3).xy * 0.5 + 0.5
  (raw normal), STQ q = 1.0 (not Q); RGB = FTOI0(min(128, material +0x04..+0x0C * 128)), alpha = material +0x10 *
  128; textured with material +0x44 although the model has no st. Unlit.
- Top byte 6: param_0500_0004 (0x37FE60; chain 0x3771F0, 462 instructions; weight models type 0x121200 | 0x35;
  AddMatrix_000D 0x12DCB0; VU input format 9 = pos, normal, colour, st, 4 bone addresses, 4 weights (0x60 bytes);
  material type 5 = case 0x12988C: TEX0_1/CLAMP_1 from material +0x44, TEX0_2/CLAMP_2 from flTextureStage[1]
  (flPS2SetMaterialData_sub_mult), vf29 = material colour). AddMatrix_000D: qw0 ambient, qw1-4 flPS2VIEWPROJ, qw5-8
  flPS2CLIPPROJ, qw9 -flLIGHT[0]+0x34 (w 0, not normalised), qw10 flLIGHT[0]+0x04, qw11 flLIGHT[0]+0x24..+0x2C * I
  (w 128), qw14 + 4i bone i for i < 32: flMATRIX[i] = flMATRIX[i] * flMATRIX[33] in place when flMATRIXFLAG bit i is
  set, then copied. Vertex 0x28 (ConvClayData 0x128690, weight branch): pos, normal, u32 colour +0x18 (all four
  bytes * 0.5), st +0x1C, u32 +0x24 = weights: bytes 3, 2, 1, 0 / 255 for bones 0-3. The strip header's 4 bytes are
  the bone ids (byte1, byte0, byte3, byte2), sent as VU addresses descriptor +0x24 (14) + 4 * id. Program: M = sum
  w_k * bone_k, p' = p * M, n' = normalise(n * M 3x3); three GIF streams per batch, kicked in order: A (batch tag):
  STQ = st * Q, RGBA = (FTOI0 colour rgb, 0x80), XYZ2 = p' * qw1-4, CLIPW over p' * qw5-8; B (tag VU 1007): outline,
  e = p' + n' * 1.0, RGBA (0, 0, 0, 0x80), own CLIPW over e, plus a facing test f = (e1 - e0) x (e2 - e0) (e2 =
  current), s = -1 if f . n' < 0 else 1, kicked iff f.z * s < 0; C (tag VU 1006): toon ramp, STQ = (0, (n' . qw9 +
  1) * 0.5, 1), RGBA and XYZ/ADC as A. The tags: the chain ends with BASE 0x90, OFFSET 0x1AC, STCYCL 4/4, UNPACK
  0x6C0203EE (at 0x378084) = 2 qw to VU 0x3EE: 1006 = EOP, PRE, PRIM 0x254 (strip, TME, ABE, CTXT 1), NREG 3 STQ
  RGBAQ XYZF2; 1007 = PRE, PRIM 0x4 (flat strip, no blend, context 1), NREG 2 RGBAQ XYZF2. No DIRECT: context 2 is
  left as set before. Every ALPHA_2/TEST_2/TEX1_2 write in the ELF is the same triple (0x80_00000029 additive,
  0x5000F, 0x60) in four shader chains (A+D at 0x36BAE0, 0x36D8F0, 0x36E240, 0x3765E0), and flPS2SendRenderState_ALPHA
  / _TEST are only called with a1 = 0 (context 1; flPS2InitRenderState, flSetRenderState), so C is additive
  (UNVERIFIED: depends on an earlier chain having run). The material registers the batch header computes (qw10-13
  * material, vf12-15) are never read.

- Top-byte-0 weighted shaders (read 2026-10-25): only ids 1 and 6. Descriptor table at 0x37F560..0x37F8EC
  and selector flPS2SetShaderParam (0x12A2C0) show ids 4/8/10/12/14/16/18 are `_0006` k25, not `_0004` k235;
  those keys reject k235. Disassembled all nine pairs: param_0001 at 0x37F560/0x37F590, 0002 at
  0x37F5F0/0x37F620, 0007 at 0x37F650/0x37F680, 0008 at 0x37F6B0/0x37F6E0, 0009 at
  0x37F710/0x37F740, 000f at 0x37F770/0x37F7A0, 0010 at 0x37F7D0/0x37F800, 0011 at
  0x37F830/0x37F860, 0012 at 0x37F890/0x37F8C0. The seven k25 siblings use the same uploaders as k35,
  no bone base, no weighted input. param_0001_0004 chain 0x36BB10 (172 instructions), AddMatrix_0001
  0x12B400, input format 8 = pos, normal, st, bone addresses, weights; descriptor +0x24 = 16.
  Upload: qw0 ambient; qw1-4 VIEWPROJ, qw5-8 CLIPPROJ; qw9-11 transposed view-space light directions,
  qw12-14 diffuse, qw15 light ambient; qw16+4i bones. Uploader 0x12B5EC..0x12B634 multiplies flagged bones
  by flMATRIX[33] in place (same as _000D); 0x12B684..0x12B734 normalises/transposes view-space lights.
  VU 0x01C0..0x0280 blends the four matrices, 0x0288..0x03C0 transforms position and normal, normalises
  the latter; projection uses p'.xyz and w=1 (not the blended matrix's w). The rest matches the _0002
  diffuse/material family with view-space normals/lights. param_0007_0004 chain 0x36D920 (282 instructions),
  AddMatrix_0002 0x12B850, same input format, bone base 22: qw1-8 projection/clip, qw9-15 lights as above,
  qw16-18 half-vector light directions, qw19-21 specular colours, qw22+4i bones (uploader
  0x12BA30..0x12BA84); VU 0x0240..0x0340 blends/transforms, 0x0408..0x0438 normalises normal,
  then diffuse and Blinn specular match the _0002 sibling. Its trailing VIF state is at 0x36E208..0x36E260
  (context-2 additive state described above). Host reuses vu1_bones/vu1_skin_math in vu1_vertex, with
  projection-only matrices and view-space lights; it does not apply flMATRIX[0] or view a second time.

Real-data follow-up (2026-10-25): a scan of all 518 raw AFS02 entries found 68 parseable AMO containers and
no mesh with weight attribute 0x10000 or matrix-index attribute 0x20000 (accessors GetWeightAMOModelMesh
0x1389B0 / GetMatrixIndexAMOModelMesh 0x138AA0). This scan does not cover compressed/nested containers.
No real weighted draw or execution-order trace was available; toon context-2 additive inheritance remains
UNVERIFIED. Depth evidence: flInitialize 0x134F6C..0x134F7C sets range R to float bits 0x477FFF00,
0x134FA0..0x134FB0 and 0x134FF8..0x135004 use 0x4B7FFF28. flmatMakeViewport
0x124BAC..0x124C2C scales Z by -R/2 and biases by R/2, with no /16 compensation. The VU's FTOI4
(e.g. param_0001_0004 VU 0x0350) scales Z by 16; flps0600 0x1262B4..0x126308 instead calls
flPS2ConvScreenFZ (0x127DA0) and fptoui with no shift of Z. This originally suggested a scale discrepancy between
clay and 2D depth in the host; session 33 below corrects that inference for packed XYZF2. Correct handling of GS Z-width truncation/overflow and mixed 2D/3D
ordering remains UNVERIFIED; no depth behaviour changed in this session.

Session 33 follow-up (2026-10-25; investigation only):
- Extended AFS02 search: all 518 entries, recursively traversing validated monotone u32 offset tables,
  trying whole-blob Meltw at each node (depth <= 6), SHA-256 deduplicating blobs, and searching aligned
  embedded AMO headers with bounded chunk validation. Scratch reproducer: `try/scan_clay_nested.py`.
  3,071 unique blobs / 846 successful Meltw decodes still yield exactly the same 68 AMO files;
  4,261 meshes, no 0x10000 weights or 0x20000 matrix indices. All meshes have 0x100/200/400/800/1000/8000/80000;
  3,509 also have 0x4000. AMO file size is not a safe enclosing byte boundary (entry 173: AMO +0x120,
  size 0x9518, top-level chunk sizes extend beyond that); validate individual chunks against the blob.
  Successful decompression alone is not evidence of a meaningful container. No real weighted/toon fixture found;
  arbitrary unaligned data, other compression schemes and runtime-generated models remain UNVERIFIED.
- Session 54c re-scan (2026-10-25): `tools/clay.py info N` over raw AFS entries 0..517 parses 71 AMO files /
  4,261 models; 0 carry weight 0x10000 or matrix-index 0x20000. AMO has no shader id field (the shader is picked
  by code via flPS2SetShaderParam 0x12A2C0), and both id 1 and id 6 (incl. its toon ramp C) need format-8 weighted
  input, so no on-disc model can drive either id. No ids exercised on real data; claytest unchanged.
- Reachability (session 54c): the only clay-handle creator is AR_set_model (jal flCreateClayHandle 0x1441C8, after
  plAMOCreateClayFromImage). Per mesh, ConvertModelMeshAMO (0x138C3C..) masks attrs with 0xFFF3FF00 and dispatches:
  0x3DF00 (includes weight 0x10000 + matrix index 0x20000) -> ConvertModelMeshAMO_WeightModel (writes header
  0x21000), 0x9F00 -> _NormalModel2, 0xDF00 -> _NormalModel, else returns 0. Weighted conversion therefore needs
  both attrs, which no on-disc AMO has, so ids 1/6 are unreachable from disc data via this path (dead code in
  practice; now confirmed, see session 56 below).
  A runtime capture would not produce a weighted draw; validate ids 1/6 only against the VU reference.
  Session 58c indirect-call scan: no additional static caller found for flCreateClayHandle
  (0x128130) or flPS2CreateClay (0x1282E0). Across 0x100000..<0x3F8000, neither
  entry address appears as an aligned pointer (also checked low-28-bit encodings).
  Across code 0x100000..<0x36A000, no LUI plus ADDIU/ORI forms either address using
  the same base register within the following 16 instructions. The symbol-bounded
  function scan finds 1,087 JALR sites; none can acquire either target through those
  literal-pointer / address-materialization forms. Direct J/JAL targets remain only
  0x1441C8 -> flCreateClayHandle and 0x128270 / 0x129F34 -> flPS2CreateClay.
  Nearby indirect calls are distinct: flExecuteClay JALR 0x12A0F8 calls descriptor+0x10
  (AddMatrix), not a creator; AR_set_model JALR 0x1442FC loads plmalloc at
  0x1442F8. This is a bounded static negative result, not full
  value-set analysis of all 1,087 calls: computed targets, copied/modified function
  pointers and runtime registration remain UNVERIFIED. The session-56 direct-path
  reachability conclusion stands; arbitrary indirect reachability is still open.
- Shader-key trace (session 56, static): flCreateClayHandle 0x1281A8..0x1281B8 stores clay+4 = src[0],
  clay+8 = src[0xC]; 0x128278 (delay slot of jal flPS2CreateClay) stores clay+0xC = flSystemRenderState.
  flPS2SetShaderParam 0x12A2C0..0x12A2EC: family = clay+0xC & 0xFF000000 (0 / 0x1000000 / 0x6000000),
  key = clay+0xC & 0xFFFFFF, format = clay+4 | clay+8. Family 0: id 1 = key 0x102 (0x12A4D4) with format
  0x121235/0x521235 (0x12A4F0..0x12A500 -> 0x12A544, param_0001_0004); id 6 = key 0x106 (0x12A5E0) with the same
  formats (-> 0x12A63C, param_0007_0004). Every other family-0 format test is 0x421025/0x21025/0x421035/0x21035.
  The header word 0x21000 does **not** discriminate: NormalModel, NormalModel2 and WeightModel all write it to
  a0+0 (e.g. WeightModel 0x139354..0x139368). The weighted bits are WeightModel-only: src[0] |= 0x100000
  (0x1393A0..0x1393B4; |= 0x400000 at 0x139390 is shared with the normal converters) and src[0xC] = 0x35 | 0x200
  (0x1395D8..0x1395F0). The normal converters write neither bit, so id 1/6 needs WeightModel output **and**
  render state 0x102/0x106. Confirmed: WeightModel output -> ids 1/6 (the render-state half is runtime and not traced).
- Runtime paths (session 56): jal callers, ConvertModelMeshAMO <- plAMOCreateClayFromImage only;
  plAMOCreateClayFromImage <- AR_set_model, AR_set_effect_model; flCreateClayHandle <- AR_set_model only;
  flPS2CreateClay <- flCreateClayHandle, flExecuteClay; flPS2SetShaderParam <- flPS2CreateClay only.
  AR_set_effect_model converts AMO but copies the primitives/vertices (plClayGetPrimitiveSize, plVertexGetSize,
  flMemcpy) and makes no clay handle. flExecuteClay 0x129F48..0x129FB4 rebuilds an existing handle when
  flSystemRenderState changed: it refreshes only clay+0xC and recreates via flPS2GetMLCLAY; the format words keep
  their converted values. So no runtime path synthesizes the 0x100000/0x200 format bits; both AMO sources are
  loaded files (no weighted mesh on disc). Ids 1/6 are unreachable in practice. jalr/function-pointer callers were
  not scanned (UNVERIFIED). Keep the host id 1/6 paths, checked against the VU reference only.
- Context 2 is order-dependent, with an additional reset missed previously: `flFlip` 0x135B6C..0x135BA4
  sends `giftag_reset_tbl__94` (0x3806F0); A+D at 0x380720 writes TEST_2 = 0x7000F (ZTST GREATER,
  not GEQUAL). The table has no ALPHA_2 or TEX1_2 write. Thus an earlier additive chain establishes
  ALPHA_2/TEX1_2, but a flip restores strict Z testing until another such chain writes 0x5000F.
  Toon chain 0x3771F0 has no DIRECT, so hard-coded additive + GEQUAL is not universally established.
  Actual toon execution order remains UNVERIFIED; keep the host implementation provisional.
  Session 57c host: context 2 is tracked as port_ctx2 / port_ctx2_tex1 (host_draw.c). flInitialize and specular
  pass 2 (the 0x36D8F0/0x36E240 DIRECT) set the A+D triple; flFlip (host_render.c) sets TEST_2 = 0x7000F only; the toon
  ramp C draws with the current port_ctx2. Claytest `test_ctx2_order` pins all three. UNVERIFIED: the start value
  (GS state before any chain), and which host paths correspond to the other two chains 0x36BAE0 / 0x3765E0 (not wired).
  TEX1_2 is stored but not used by the sampler.
  Session 58c static chain ownership audit: A+D 0x36BAE0 belongs to the standalone END packet
  0x36B080..0x36BB10 (DIRECT at 0x36BACC); A+D 0x3765E0 belongs to END packet
  0x375990..0x376610 (DIRECT at 0x3765CC). Both write TEX1_2=0x60, TEST_2=0x5000F,
  ALPHA_2=0x80_00000029. Neither is referenced by any of the 50 param descriptors at
  0x37F560..0x37FE60: no shader id / param_XXXX owner is established. In particular,
  param_0001_0004 (id 1, descriptor 0x37F590; selected at 0x12A544..0x12A554) starts
  at 0x36BB10, AFTER the first packet; param_0001_0002 (id 0, descriptor 0x37F560;
  selected at 0x12A52C..0x12A53C) starts at 0x376610, AFTER the second. Decoding those
  two referenced END packets with tools/vudis.py --chain shows no DIRECT: adjacency
  is not ownership. flExecuteClay 0x12A124..0x12A13C queues descriptor+0 directly.
  Static scan of ELF addresses 0x100000..<0x3F8000 found no aligned pointer to either
  orphan packet start (including low-28-bit DMA pointer encodings); code scan
  0x100000..<0x36A000 found no J/JAL or LUI plus ADDIU/ORI materialization of either
  start (same base register, next 16 instructions). Computed/interior pointers and
  runtime patching remain UNVERIFIED; these packets are unreferenced by the audited
  static paths, not proven unreachable under arbitrary runtime code. No existing host
  shader path can safely be assigned either packet, so no port_ctx2_ad_chain() call
  is proposed or wired. If a future xref establishes ownership, the state operation is
  one port_ctx2_ad_chain() call at the corresponding executed setup event (shader-id
  change per 0x12A108..0x12A13C), before the draw; it must not be inferred per triangle.
  Session 59c computed/interior + patch audit (bounded negative): neither orphan has an
  address-backed shader/param owner. ELF word scan 0x100000..<0x3F8000 found zero
  aligned values whose low 28 bits fall anywhere in [0x36B080,0x36BB10) or
  [0x375990,0x376610), extending session 58c from starts to complete interiors.
  Code scan 0x100000..<0x36A000 also found zero LUI + ADDIU/ORI interior
  materializations (same source register, any destination, following 64 instructions;
  stop on ordinary scalar overwrites). Zero LUI-relative stores target the interiors.
  A separate unpruned candidate scan checked LUI + ADDIU/ORI followed by a store
  through the result register (64 instructions for each stage; aliases 0x0/0x2/0x8/0xA
  in the top nibble; SB/SH/SWL/SW/SDL/SDR/SWR/SD/SQ). It found zero candidates;
  this deliberately retains candidates across clobbers/branches, not a runtime trace.
  The obvious computed route from adjacent starts would subtract 0xA90 or 0xC80.
  Scanning all ADDIU/DADDIU instructions in that code range found just 0x21D458
  and 0x2188D8 respectively; preceding LUI instructions at 0x21D454/0x2188D4
  build unrelated 0x38F570 (pl1a_sp1) / 0x38F380 (pl19_win2), not chain pointers.
  Runtime-write boundary: flPS2SetShaderParam 0x12A2C0..0x12AFD8 selects descriptor
  pointers into clay+0x40 and ids into clay+0x3C; its stores do not patch descriptor
  contents. flExecuteClay 0x12A124..0x12A13C loads descriptor+0, masks to 28 bits,
  and queues it without a displacement. flPS2DmaAddQueue 0x12380C..0x123874
  saves that argument and writes it unchanged into the queue. flPS2DmaSend
  0x123CEC..0x123D70 loads the queued entry; its type-0 branch masks the address
  and passes it to sceDmaSend. Writes at 0x123D44/0x123D60 configure DMA channel
  control, not packet memory. Thus this submission path supplies no backward
  adjustment or packet/descriptor patch that reaches the orphan DIRECTs.
  Limits: not whole-program pointer analysis; multi-stage arithmetic, loaded/computed
  bases, copies, offsets other than the two exact predecessor deltas, arbitrary
  descriptor/packet writers, and runtime-generated code remain UNVERIFIED. No
  runtime capture was made. Neither adjacency nor this bounded negative establishes
  universal unreachability. No host path is assigned, no port_ctx2_ad_chain() call
  proposed, and no host wiring changed. Next: trace a concrete computed-base writer
  or instrument descriptor+0 / packet-range writes and VIF1 submissions at runtime;
  require an executed address-backed owner before proposing wiring for approval.
  Session 60c runtime instrumentation survey: installed PCSX2 v2.8.2 is an x86_64
  macOS executable with an EE debugger (opened with user assistance). Tools -> Show
  Advanced Settings was enabled with approval; the Debug menu was visible to the user
  but absent from automation's accessibility tree. The debugger itself exposes Run,
  Step, GPR and Breakpoints; initial paused PC was 0x1359D4 in the flip path, with
  a1=0x12001000 (register observation, NOT an orphan submission).
  The local tools/ee_interp.py CPU.put can observe supported scalar stores, but only
  logs synthetic PLW writes by default. Its allow-list, missing COP/VU/MMI operations
  and absence of DMA/IRQ preclude treating it as a boot/game runtime monitor. Existing
  GS dumps contain downstream GIF/state data, not an EE writer PC/descriptor provenance.
  tools/ctx2_snapshot.py reads the local ELF and a local PCSX2 ZIP savestate without
  emitting game bytes. Existing SLUS-20246 (15149318).01.p2s: zero differing bytes in
  either orphan interval and zero changed/orphan-pointing descriptor+0 words. It checks
  49 named param descriptors from 0x37F560 through 0x37FE60 inclusive (0x30 stride);
  this corrects the earlier prose count of 50. A saved snapshot cannot exclude transient
  writes, restored values, execution of unchanged packets, or submissions between saves.
  Concrete monitor plan (EE, not IOP): Breakpoints table context menu -> New; add
  write watches covering [0x36B080,0x36BB10), [0x375990,0x376610), and descriptor
  table [0x37F560,0x37FE8C). The broad table watch includes nonzero fields: filter
  hits by overlap with each 4-byte descriptor+0 word, not just store start address.
  Record PC, instruction/store width, effective address, old/new bytes and call stack.
  Validate alias and wide/unaligned store coverage before claiming a negative trace.
  Add execute probes at 0x12A130 (v1=selected descriptor, s0=clay; clay+0x3C=id)
  and 0x1024C8 (sceDmaSend: a0=channel, a1=chain). Correlate VIF1 channel
  0x10009000; flExecuteClay's queue control is 0x45ED70, NOT the channel MMIO base.
  For hardware submission, also observe VIF1 CHCR/TADR/MADR/QWC writes at
  0x10009000/30/10/20, including paths bypassing sceDmaSend. At 0x102568 the SDK
  writes chain s3 to channel+0x30; 0x102588 starts CHCR. Decode DMA CALL/NEXT/REF
  chains from each submitted root: an orphan can be reached indirectly from a root
  outside either interval. Preserve per-event order; an SDK-entry breakpoint alone
  does not prove DMA completion or execution of the orphan DIRECT.
  PCSX2 v2.8.2 primary sources: [menu gating](https://github.com/PCSX2/pcsx2/blob/v2.8.2/pcsx2-qt/MainWindow.cpp),
  [New/context menu](https://github.com/PCSX2/pcsx2/blob/v2.8.2/pcsx2-qt/Debugger/Breakpoints/BreakpointView.cpp),
  [range semantics](https://github.com/PCSX2/pcsx2/blob/v2.8.2/pcsx2-qt/Debugger/Breakpoints/BreakpointDialog.cpp).
  Memory watches use Address + Size (sizes 0xA90, 0xC80, 0x92C respectively);
  select Write, clear Read/On Change to catch same-value writes, enable Break and Log.
  A context-menu automation failure persists on the empty Breakpoints table: element
  and coordinate right-clicks, Control-click and Shift-F10 left the table unchanged.
  User assistance to choose New was requested. No watches have yet been installed,
  no Run/Step action was performed, and no executed negative or owner is claimed.
  No address-backed executed shader/param owner established; no host wiring changed.
  Session 61c live continuation: user opened New three times; installed Write-only,
  Change-off, Log+Enable memory entries for orphan A (0x36B080 size 0xA90),
  combined packet/descriptor span (0x36B080 size 0x14E0C, ending 0x37FE8C),
  and VIF1 DMA registers (0x10009000 size 0x34). The combined watch intentionally
  includes intervening data; filter hits to the two packet ranges / descriptor+0.
  Three Run actions advanced from initial flip PC 0x1359D4 through VIF1 watch stops:
  (1) 0x123D44 sb a0,0(s2), s2=0x10009000, a0=0xC5, s1=0x00FF1340;
  (2) displayed PC 0x123D5C, with the next store in its jal delay slot 0x123D60;
  (3) displayed PC 0x102564 (bnel), watching its delay-slot store 0x102568
  sw s3,0x30(s0), with settled s0=0x10009000 and s3=0x00FF1340. Thus the
  instrument can stop on executed VIF1 control/TADR programming in the real game.
  Root 0x00FF1340 is outside either orphan; its live DMA contents / indirect traversal
  have NOT been captured, so this does not establish whether either orphan is reached.
  No completed CHCR-start / DMA-completion event is claimed for this three-stop window.
  Exact limitation: screenshot/AX state can lag register updates; a second settled
  screenshot was needed at the SDK stop. Table enable state also proved inconsistent:
  newly inserted entries appeared checked while older entries appeared unchecked.
  Latest AX after user interaction showed orphan A enabled, combined watch disabled,
  VIF1 enabled; an attempt to toggle combined was rejected because the user changed
  the app. User assistance to enable combined is pending. Hit columns remained zero
  even at MMIO stops; do not use them as a validated event counter. No zero-write
  conclusion is supported for packets/descriptors; same-value/alias/width coverage
  remains unvalidated. Debugger left paused at SDK branch 0x102564; no breakpoint
  settings export/save or new RAM savestate was made. This is a bounded positive
  instrumentation result, not an orphan owner or universal reachability result.
  Next: verify combined enabled alongside VIF1 (remove duplicate-start ambiguity via
  separate packet/descriptor entries if necessary), capture live RAM at 0x00FF1340,
  then correlate descriptor selection at 0x12A130 with ordered chain traversal.
  No host changes; no port_ctx2_ad_chain() call is proposed.
  Session 62c watch-state correction and bounded continuation: user corrected the
  session-61c interpretation: only the first row visibly renders a checkbox; lower
  cells are blank, not established disabled. Fresh screenshot confirms this rendering.
  AX reports values for these cells but is not independently validated against the
  runtime Break bit. All three enable states therefore remain UNVERIFIED; do not ask
  the user to tick nonexistent checkboxes or use zero hit counts as negative evidence.
  PCSX2 v2.8.2 [BreakpointModel.cpp](https://github.com/PCSX2/pcsx2/blob/v2.8.2/pcsx2-qt/Debugger/Breakpoints/BreakpointModel.cpp)
  CheckStateRole/flags/setData exposes a checkable Break bit for every memory row;
  this does not explain the observed rendering. [Breakpoints.cpp](https://github.com/PCSX2/pcsx2/blob/v2.8.2/pcsx2/DebugTools/Breakpoints.cpp)
  FindMemCheck compares both normalized start and end, so the two same-start,
  different-end watches are distinct by source semantics. Runtime coverage is untested.
  [BreakpointView.cpp](https://github.com/PCSX2/pcsx2/blob/v2.8.2/pcsx2-qt/Debugger/Breakpoints/BreakpointView.cpp)
  opens Edit through its context menu; double-clicking a description edits that cell.
  Automated right-click still did not open the menu; requested user open Edit for
  0x36B080 size 0x14E0C and leave the dialog open. No Run/Step was performed.
  Fresh paused screenshot still shows PC 0x102564, s0=0x10009000, s3=0x00FF1340.
  Live root bytes/traversal, descriptor selection, write-watch coverage and executed
  orphan ownership remain uncaptured. No host changes or wiring proposed.
  Session 63c live root snapshot: user opened Edit on the combined watch.
  Dialog inspection confirmed address 0x36B080, size 0x14E0C, Memory, Write=on,
  Read=off, Change=off, Log=on, Enable=on, no condition. Accepted unchanged.
  Thus the combined packet/descriptor watch's configured Break state is confirmed;
  blank lower-row cells do not mean disabled. Other entries' independent settings,
  same-value/alias/wide-store coverage and counters remain UNVERIFIED.
  User navigated live Memory to 0x00FF1340 without running. At the same paused
  PC 0x102564 / s0=0x10009000 / s3=0x00FF1340, screenshot decoding shows root
  DMA ID=7 (END), QWC=2, IRQ=1, ADDR=0; inline payload is
  [0x00FF1350,0x00FF1370). No CALL/NEXT/REF or return edge exists in this
  single-tag root, so neither orphan interval is reached by the chain as captured.
  Decoder semantics checked against PCSX2 v2.8.2 [Dmac.h](https://github.com/PCSX2/pcsx2/blob/v2.8.2/pcsx2/Dmac.h)
  (tDMA_TAG and tag_id). Bytes visible at 0x00FF1370 and later are outside this
  END chain; do not concatenate adjacent apparent tags. This is a paused live RAM
  observation, not proof of CHCR start/completion, immutable future contents, other
  submissions, or whole-program unreachability. No raw game-byte artifact saved.
  User suggested Control-click: it selected a byte but did not open a context menu;
  fresh right-click and G shortcut also failed to expose navigation. Requested user
  open Breakpoints -> New for execute probe 0x12A130. No Run/Step performed,
  no descriptor/id correlation or executed orphan owner, no host wiring proposed.
  Session 64c executed descriptor capture: user opened New; configured enabled
  Execute probe at 0x12A130 (no condition), then Run from 0x102564 stopped there.
  Settled screenshot gives v1=0x37FD70, s0=0x418440, a1=0x45ED70.
  Single Step Into executes lw v0,0(v1); settled PC 0x12A134 has v0=0x3769C0.
  User opened Memory Go To; automation entered 0x418470. Live RAM shows shader
  id 0x2C (44) at 0x41847C = clay+0x3C and descriptor 0x37FD70 at
  0x418480 = clay+0x40. Local symbol: param_002f_0002__218 (symbol_addrs.txt).
  This is a real descriptor-selection/load event, not an orphan owner: loaded chain
  0x3769C0 lies outside both orphan intervals. Hardware submission/traversal for
  this selection and the id sequence remain uncaptured. No VIF1 MMIO stop was
  observed between the prior pause and this execute hit; enable/coverage must be
  checked directly before drawing any negative conclusion. User asked to open Edit
  for the VIF1 0x10009000 size 0x34 watch. Paused at 0x12A134, before queue call.
  2026-10-26 continuation: VIF1 Edit directly showed Enable=off, Write+Log=on,
  Read+Change=off, size 0x34, no condition. Enabled it and accepted. This is a
  verified configuration transition; it does not retroactively validate prior coverage.
  Subsequent observed selection order at PC 0x12A130 (descriptor, clay s0):
  (2) 0x37FBF0, 0x41B520; stepped lw gives chain 0x373C30 at PC 0x12A134;
  (3) 0x37FD70, 0x418B30; (4) 0x37FD70, 0x4183B0;
  (5) 0x37FB90, 0x345974; (6) 0x37F860, 0x338178;
  (7) 0x37F860, 0x410730; (8) 0x37F8C0, 0x318AC0;
  (9) 0x37F860, 0x410E60; (10) 0x37FB90, 0x3FD950.
  Ids and loaded chain words for events 3..10 were not separately captured.
  No observed VIF1 stop in this selection window; no negative MMIO/packet-write
  claim follows because full coverage/counters remain unvalidated. Requested Edit
  for the execute probe to disable it temporarily and reach a hardware submission;
  subsequent unobserved selections must be recorded as a coverage gap.
  User opened execute Edit; Enable=on confirmed, switched off and accepted.
  Additional selections after that transition are an explicit capture gap. Run then
  reached VIF1 write stops in order: 0x123D44 (sb, s2=0x10009000,
  a0=0xC5, s1=0x00F71340); displayed 0x123D5C watching delay-slot sb
  0x123D60; displayed 0x102564 watching TADR sw 0x102568, with
  s0=0x10009000 and s3=0x00F71340; QWC sw-zero at 0x102574;
  CHCR sw at 0x102588 with v0=0xF00001C5, s0=0x10009000.
  Single Step Into advanced from 0x102588 to 0x10258C, establishing execution
  past the start store (low CHCR includes STR=1, chain mode, TTE/TIE).
  DMA completion and actual VIF/GIF consumption remain UNVERIFIED. This root is
  0x00F71340, NOT session-63c root 0x00FF1340; no byte equality is inferred.
  Requested Memory Go To dialog to inspect this root; its traversal is not yet captured.
  The selected descriptor events precede this submission in observation order, but
  this does not map the submitted root to any selected descriptor or orphan.
  User reports Control-click does open a floating menu above windows; automation's
  raised-window AX/screenshot still did not expose it. Treat this as an observation
  limitation, not proof that no menu opened. No host path assigned or wiring changed.
  Session 65c submitted-root snapshot: user opened Memory Go To; automation
  entered 0x00F71340. At paused PC 0x10258C, after the session-64c CHCR
  start store, live memory decodes this root as ID=7 (END), QWC=2, IRQ=1,
  ADDR=0. The only payload is [0x00F71350,0x00F71370); there is no
  CALL/NEXT/REF/RET edge to traverse. Thus neither orphan is in this captured
  root's DMA traversal. Adjacent apparent tags from 0x00F71370 onward are not
  part of this END chain and must not be appended by adjacency. This independently
  observes the new root; it does not reuse the 0x00FF1340 snapshot or prove byte
  equality between buffers. No Run/Step was performed in this continuation.
  Bounds: post-start RAM observation, not a DMA completion/consumption capture;
  contents at exact DMA read time are not independently captured. No queue entry
  connects this root to the selected descriptor 0x37FD70 / id 44. Root/selection
  event ordering alone does not establish that link. Neither orphan has a confirmed
  executed shader/param owner. Exact remaining trace gaps: independent packet and
  descriptor watch configuration/alias/width/same-value coverage, selections after
  the execute probe was disabled, and subsequent VIF1 roots / indirect traversals.
  UI navigation still requires user assistance to expose Go To / Edit dialogs.
  No raw game-byte artifact, host modification, or port_ctx2_ad_chain() proposal.
  Session 66c independent watch configuration: user exposed orphan A Edit.
  Direct inspection confirmed 0x36B080 size 0xA90, Memory, Enable/Write/Log on,
  Read/Change off, condition empty; accepted unchanged. User then exposed New
  twice. Configured and saved independent orphan B at 0x375990 size 0xC80
  and descriptor table at 0x37F560 size 0x92C (end 0x37FE8C), both Memory,
  Enable/Write/Log on, Read/Change off, condition empty. Dialog values were
  inspected before acceptance; screenshots confirmed both resulting rows.
  Filter descriptor hits by overlap with descriptor+0 words, not arbitrary table fields.
  Fresh screenshots still show paused PC 0x10258C; no Run/Step performed.
  Configuration is established, but same-value, alias, wide/unaligned overlap
  coverage and hit counters remain UNVERIFIED. No negative-write claim follows.
  Queue provenance remains uncaptured: static queue insertion is sw s4,0(v0)
  at 0x123874; dequeue is lw s1,0(a1) at 0x123CEC. These are candidate
  execute probes for recording queue-slot address/value alongside selection order,
  not live evidence that either selected descriptor reached root 0x00F71340.
  Next: validate coverage with a controlled executed-store observation, capture
  selection -> queue insertion -> dequeue -> VIF1 start, then decode each live root.
  Existing selection gap remains; neither orphan has an executed owner. No host
  wiring, raw game-byte artifact, or port_ctx2_ad_chain() proposal. claytest/test passed.
  Session 67c queue-probe configuration and bounded continuation: claim 1109aa8.
  User exposed New twice. Saved enabled Execute probes at 0x123874
  (sw s4,0(v0), queue insertion) and 0x123CEC (lw s1,0(a1), dequeue),
  no conditions; inspected dialog settings and resulting instruction rows.
  User exposed Edit for 0x12A130: Enable=off confirmed, switched on and
  accepted, condition empty. These are configuration facts, not queue events.
  From paused 0x10258C, three Run actions reached VIF1 write-watch stops:
  0x123A68 sb a3,0(t2), settled t2=0x10009000/a3=0xC5;
  0x123A88 sb v1,0(a3), settled a3=0x10009000/v1=0xC5/a2=0xC5;
  then displayed 0x102564 before delay-slot TADR store 0x102568.
  Settled s0=0x10009000, s3=0x00F71370, a1=0x00F71370.
  Thus 0x00F71370 is a new pending root argument, not an appended tag of
  the prior END root 0x00F71340. Its live contents have NOT been inspected;
  no start-store or completion event for this candidate is established.
  Initial post-Run screenshots retained stale registers; settled observations
  supplied the values above. No selection/insertion/dequeue probe hit captured
  in this window; no negative-write or coverage conclusion follows. The byte
  stop with matching a2/v1 is not a controlled same-value RAM-watch test.
  Same-value/alias/wide/unaligned coverage and hit counters remain UNVERIFIED.
  Exact blocker: user assistance requested to expose Memory Go To for the new
  candidate; queue-slot addresses/values and descriptor mapping still absent.
  Next: inspect 0x00F71370 live, follow only its DMA edges through END, capture
  its TADR/CHCR start, then continue ordered selection/insertion/dequeue capture.
  Validate watches with controlled executed stores before negative claims.
  Neither orphan has an executed owner; no host wiring or raw-byte artifact.
  Session 68c independent root 0x00F71370: user exposed Memory Go To;
  navigated there without running from paused 0x102564. Live root decodes
  ID=7 END, QWC=2, IRQ=1, ADDR=0, payload [0x00F71380,0x00F713A0).
  No CALL/NEXT/REF/RET edge reaches either orphan in this snapshot.
  Apparent tag 0x00F713A0 lies outside this END chain; adjacency is not an edge.
  Two Run actions advanced through TADR delay-slot sw 0x102568 and QWC
  sw-zero 0x102574 to CHCR sw 0x102588; settled s0=0x10009000,
  v0=0xF00001C5. Step Into advanced to 0x10258C, past the start store.
  Root remained visibly END/QWC2 in the post-start Memory pane. This is a
  distinct submitted-root observation, not extension/equality of 0x00F71340
  or 0x00FF1340. DMA completion/consumption and exact DMA-read-time contents
  remain UNVERIFIED. No selection/insertion/dequeue slot event was captured;
  probes stay configured enabled from s67c. Controlled same-value/alias/wide/
  unaligned watch coverage and counters remain UNVERIFIED. No negative-write
  claim, executed orphan owner, host wiring or raw game-byte artifact.
  Paused 0x10258C; next capture ordered selection -> queue slot store/value ->
  dequeue slot/load -> VIF1 start, and validate controlled watch coverage.
  Session 69c controlled-store probes and bounded submissions (claim 092c6b9):
  fresh initial PC 0x10258C/root 0x00F71370 confirmed. Tests temporarily assembled
  instructions at 0x10258C (original DFB20020 = ld s2,0x20(sp)), edited at/t0,
  and used an enabled Execute guard at 0x102590. These are DEBUGGER-INJECTED
  stores, not game writers, shader owners, or normal descriptor-selection events.
  A preliminary LUI and LQ were stepped; at=1 and t0=0x40 (other lanes zero)
  were restored before the actual SW tests. No raw game-byte artifact was saved.
  Controlled observations with the existing overlapping watches enabled:
  - LQ from 0x36B080 established that word 0x36B084 was zero. Injected
    sw zero,4(at), at=0x36B080: Run stopped at store PC 0x10258C;
    Step Into advanced to 0x102590. Same-value SW produced a pre-store stop.
  - Same SW with at=0x2036B080: Run again stopped at 0x10258C; Step Into
    advanced to 0x102590. This tests the 0x2 alias for this word/width only.
  - LQ t0,0(at), at=0x37FE80, then SQ t0,0(at) at the same injected PC:
    Run stopped at 0x10258C; Step Into advanced to 0x102590. The same-value
    16-byte interval [0x37FE80,0x37FE90) crosses watch end 0x37FE8C.
  - LDL t0,6(at), at=0x37FE88, then SDL t0,6(at): nominal address
    0x37FE8E is outside the watch; written bytes [0x37FE88,0x37FE8F)
    overlap it. Live RAM and the settled LDL result were inspected before SDL.
    Run did NOT yield an observed store stop or the 0x102590 guard; it reached
    VIF1 store 0x123A68 instead. This replay did not establish unaligned coverage.
    Cause and guard bypass are UNVERIFIED; do not label this a proven emulator
    range-check bug or use it as a negative-write trace. PC rewinds/repeated test
    PC and breakpoint skip/resume behavior require independent validation.
  The positive stops validate the enabled watch SET for those exact operations,
  not each overlapping row independently. Displayed Hits stayed zero at observed
  stops and after steps; counters are not validated event counts. Other aliases,
  independent orphan-B coverage, and general wide/unaligned coverage remain
  UNVERIFIED. No negative packet/descriptor-write claim follows.
  Cleanup: 0x10258C restored to DFB20020 and guard 0x102590 removed, both
  visually checked. RAM [0x37FE80,0x37FE90) matched the pre-SDL view. Execution
  escaped the test harness before cleanup; the original ld s2 was skipped in that
  return, and scratch registers entered the caller. Later settled at/t0 were 1/0x40,
  but this is a perturbed live run, not an independently restored pre-test state.
  Subsequent observations were made only after restoring the SDK instruction:
  - VIF1 stops 0x123A68, 0x123A88, SDK 0x102564 with settled
    s0=0x10009000/s3=a1=0x00F713A0. Independently inspected live root:
    END/QWC2/IRQ1/ADDR0, payload [0x00F713B0,0x00F713D0), no indirect edge.
    Runs through TADR/QWC to 0x102588, settled v0=0xF00001C5; Step Into
    reached 0x10258C. This is a separate root, not appended to 0x00F71370.
  - Next 0x123A68/0x123A88 -> SDK 0x102564 supplied settled
    s0=0x10009000/s3=a1=0x003769C0. Independent live root is
    END/QWC0x35 (53)/IRQ1/ADDR0, payload [0x003769D0,0x00376D20).
    No CALL/NEXT/REF/RET edge reaches either orphan. TADR/QWC stops followed;
    settled CHCR source was 0xF00001C5 at 0x102588; Step Into reached
    0x10258C. Root tag remained visible unchanged after start. Stop at END;
    no adjacent apparent tag is added. Completion/exact DMA-read-time contents
    remain UNVERIFIED for both roots.
  Although 0x3769C0 equals the chain loaded in s64c, no live queue-slot
  insertion/dequeue address/value connects those events. No selection/insertion/
  dequeue probe hit was captured in this bounded continuation; no negative
  inference follows. Neither orphan has an executed address-backed owner.
  Exact blockers: unvalidated unaligned/independent watch coverage and guard
  behavior, the historical selection gap, and missing executed queue slots.
  Next: validate a fresh-site guarded harness with reliable stop/resume semantics
  (prefer a clean saved baseline before ownership tracing), then capture a new
  selection -> insertion slot/store -> dequeue slot/load -> VIF1 start sequence.
  UI source explains the shifted menu: a patched instruction adds Restore before
  Assemble; direct M/J/B/G keys select assemble/jump/breakpoint/navigation
  ([PCSX2 v2.8.2 DisassemblyView.cpp](https://github.com/PCSX2/pcsx2/blob/v2.8.2/pcsx2-qt/Debugger/DisassemblyView.cpp#L632)).
  Memory G works when its custom pane has focus. User's Change lo dialog was
  cancelled unchanged; correct Change at was then independently inspected.
  Paused 0x10258C, original SDK code restored, no temporary guard, no host wiring.
  Docs-only verification; no shim tests rerun (previous s66c claytest/test passed).
  Session 70c clean-baseline inspection and guarded overlap replay (claim dc34150):
  inspected the only local savestate, SLUS-20246 (15149318).01.p2s, BEFORE loading.
  Archive identifies v2.8.2; entry timestamp 2026-10-25 19:04:16 and filesystem
  mtime 19:04:17 UTC. SHA-256:
  f3290cf4e0bb1c8c9e65e7a8cb088da7137dff50826b95319d05cecc5fc3e58f.
  Decoded cpuRegs tag +32 with PC at struct offset 680: PC 0x1359D4,
  IsDelaySlot=0, at=0x460000, t0=0x80, sp=0x1FFED40, ra=0x135908.
  Format checked against v2.8.2 [SaveState.cpp](https://github.com/PCSX2/pcsx2/blob/v2.8.2/pcsx2/SaveState.cpp#L173)
  and [R5900.h](https://github.com/PCSX2/pcsx2/blob/v2.8.2/pcsx2/R5900.h#L105).
  All 2,531,328 executable bytes checked in [0x100000,0x36A000) match the local
  ELF; saved SDK words 0x10258C/90 are original. ctx2_snapshot reports zero
  changed bytes in either orphan and zero changed/orphan-pointing roots among
  49 descriptors. This supports absence of the known injected code, not full
  save-creation provenance or an executed no-write history. No raw bytes saved.
  Loaded the inspected slot through System -> Load State -> Load Slot 1;
  user reopened debugger. Fresh screenshot independently confirmed PC 0x1359D4,
  at=0x460000/t0=0x80, matching the archive and s60c initial pause. Thus this
  continuation starts from the inspected saved baseline, not s69c's perturbed run.
  BEFORE injecting any store, Run across untouched NOPs stopped at fresh execute
  guard 0x1359D8; Resume with a second guard stopped at 0x1359DC. Removed those
  guards and Run stopped at 0x1359E4, independently validating the final successor.
  Injected only into original NOPs 0x1359D4..0x1359E8: LUI/ADDIU builds
  at=0x37FE88, LDL t0,6(at) at 0x1359DC, SDL t0,6(at) at 0x1359E0;
  successor 0x1359E4 restores at=0x460000, then 0x1359E8 restores t0=0x80.
  Added exit guard 0x135A00. No SDK epilogue patch or PC rewind was used:
  resumed from 0x1359E4 and followed the game's existing CSR wait-loop branch.
  Live boundary RAM [0x37FE80,0x37FE90) was inspected before/after. SDL nominal
  address 0x37FE8E is beyond watch end 0x37FE8C; written interval is
  [0x37FE88,0x37FE8F). Run reached successor 0x1359E4, with at=0x37FE88
  and LDL result still live; no store-PC stop was captured. Guard did NOT escape.
  This remains failed coverage validation, not a negative-write trace or proven
  emulator range-check bug; exact watch implementation/cause remains UNVERIFIED.
  Positive control on the next natural loop: replaced LDL/SDL by LW/SW at the
  same sites. Run stopped pre-store 0x1359E0, settled at=0x37FE88 and
  t0=0x43000000 matching the live word. Step Into reached 0x1359E4; two further
  steps executed scratch restoration and reached 0x1359EC, at/t0=0x460000/0x80.
  These are debugger-injected same-value tests, not game writers or shader owners.
  Positive applies to the overlapping watch SET only; no individual row coverage
  established. Retained five Write rows (broad, VIF1, orphan A/B, descriptors) and
  three queue/selection probes; AX reports enabled, no Edit settings changed.
  Final table still shows Hits=0 at all memory rows: counters remain unusable.
  Cleanup screenshot confirms six original NOPs restored at 0x1359D4..E8 and
  temporary guards D8/DC/E4/0x135A00 absent; final PC 0x1359EC. Debugger may
  retain assembly history even though live words are original. Boundary RAM
  matched. Execution timing includes controlled tests; this is not a pristine
  untouched game trace. No new savestate, host change, wiring, queue-slot capture,
  submitted root, or executed orphan owner. Primary coverage milestone did not
  pass, so no stretch provenance trace was started. Next: isolate individual
  watches and compare nominal-inside versus nominal-outside SDL with validated
  guards; consider a separately labelled padded monitor only after testing it.
  v2.8.2 [DebuggerWindow.cpp](https://github.com/PCSX2/pcsx2/blob/v2.8.2/pcsx2-qt/Debugger/DebuggerWindow.cpp#L341)
  arms skip-at-current-PC on breakpoint pauses; SaveState.cpp PostLoadPrep resets
  skip state. This is relevant source evidence, NOT an explanation proven for
  the old 0x102590 bypass. SDK rewind harness remains retired. Docs-only checks.
  Session 80c padded exact offset-6 SDL validation (2026-10-26..27,
  claim 5ccd4d5): user-assisted dialogs bypassed the custom-pane input blocker;
  reliable autonomous pane control was NOT recovered. Broad Edit 0x36B080/size
  0x14E0C and descriptor Edit 0x37F560/size 0x92C independently confirmed
  Enable/Write/Log on, Read/Change off, empty condition. Disabled Enable only
  in each, AX=0 before OK. Padded Edit 0x37F550/size 0x950 confirmed initially
  disabled with those same memory flags; enabled via AX=1 and OK. Its range
  is [0x37F550,0x37FEA0). These were the only overlapping descriptor monitors
  enabled/disabled for attribution; orphan A/B do not overlap the test interval.
  Created enabled Execute guards, empty conditions, at 0x1359E4/0x135A00.
  Run from 0x1359EC stopped on original NOP 0x1359E4. Temporarily disabled
  E4 through inspected Edit; Resume stopped on original 0x135A00. Re-enabled
  E4, then followed normal game execution back to E4 (no PC rewind). Existing
  dequeue/selection/insertion and VIF1 monitors caused intervening pauses, not
  a queue-provenance study. Inspected VIF1 0x10009000/size 0x34 (Write/Log on,
  Read/Change off, empty condition), insertion 0x123874 and selection 0x12A130
  (enabled Execute, empty conditions); temporarily disabled Enable on those
  three only. Dequeue/orphan A/B untouched. Fresh E4 stop: at=0x460000,
  t0=0x80, upper lanes zero. Boundary [0x37FE80,0x37FE90) inspected there.
  User opened each Assemble dialog; patched only the six verified original NOPs:
  D4 LUI at,0x38; D8 ADDIU at,at,-0x178; DC LDL t0,6(at);
  E0 SDL t0,6(at); E4 LUI at,0x46; E8 ADDIU t0,zero,0x80.
  Each exact address/encoding was confirmed in a settled screenshot before Run.
  One controlled trial: Resume from E4 followed the existing wait-loop branch
  and stopped PRE-STORE at 0x1359E0, at=0x37FE88. Resume then stopped at
  validated successor 0x1359E4; settled t0 low64=0x0000004300000080,
  upper64=0. Nominal 0x37FE8E is inside padded range but outside original
  descriptor nominal range; SDL writes [0x37FE88,0x37FE8F). Thus exact padded
  offset-6 stop/Resume coverage PASSED for this single debugger-injected,
  same-value trial. This proves neither general width/alias coverage nor a
  game writer, executed shader owner, queue slot or submission provenance.
  Two Step Into actions restored scratch registers and reached 0x1359EC;
  settled at=0x460000/t0=0x80, upper lanes zero. Boundary RAM matched before
  and after. User restored all six original NOPs; independently verified all
  six words as zero. User reported batch cleanup: removed both TEMP guards,
  disabled padded, re-enabled broad/descriptor/VIF1/insertion/selection;
  dequeue/orphan A/B unchanged. Final screenshot confirms no guard markers,
  original five watch/three probe rows retained (orphan B below viewport),
  selection first-row checkbox on, PC/registers/NOPs as above. Non-first blank
  checkbox cells do NOT independently verify final Enable states; padded
  RETAINED DISABLED and other restored states are USER-CONFIRMED, not rechecked
  through final Edit dialogs. Hits remained zero, including after the positive.
  No savestate created/loaded, SDK patch, host wiring or raw-byte artifact.
  Prior provenance caveats remain; timing now includes natural execution into
  the next flFlip visit and this controlled trial. No further runs needed for
  this milestone. Next work is separate: original orphan controls and ordered
  queue/root provenance; ask before any port_ctx2_ad_chain event wiring.
  Ordered descriptor insertion and dequeue semantics (P11):
  flExecuteClay selects descriptors from the table at 0x37F560 (size 0x92C, 49 entries, 0x30 stride).
  At 0x12A130, descriptor+0x00 is loaded (root DMA chain address) and queued via flPS2DmaAddQueue
  (type 0 direct chain). If material data is present (clay+0x3C / 0x40), a type-2 material descriptor
  packet in TmpBuff is constructed and queued at 0x12A1A8..0x12A1B0 with flag 0x20000000.
  flPS2DmaAddQueue (0x1237F0) writes to ring slot `base + write_idx * 4` at 0x123874, increments active
  count at 0x12385C (offset 0x14 in flPs2VIF1Control 0x45ED70), and advances write index at 0x123868.
  Double-buffering flips buffer selection with flPs2State+0x3D8 (flFlip).
  flPS2DmaSend (0x123C70) dequeues from the inactive buffer: loads slot `base + read_idx * 4` at
  0x123CEC, extracts 4-bit type at 0x123CF4..0x123CF8, and initiates VIF1 DMA via sceDmaSend (0x1024C8)
  at 0x123D6C (type 0), 0x123DBC (type 1), 0x123E28 (type 2), or 0x123EF8 (type 3).
  flPS2DmaInterrupt (0x1238C0) advances read_idx (offset 0x24) at 0x123998, decrements active count at
  0x12398C, and chains subsequent pending queue items through sceDmaSend.

  Session 83c unfiltered dequeue validation (2026-10-27, claim 4919ed4):
  fresh initial screenshot was NOT the handoff register state: paused pre-store
  0x123874, v0=0x0107440C, s4=0x373C30, a1=0x45ED74,
  s3=0x45ED70, s2=0x45ED88, s1=4, at=1, t0=0x00FF71E0.
  No inference about intervening execution or the historical insertion follows.
  Initial explicit AX confirmed all five original Write/three Execute rows enabled,
  empty conditions, padded disabled. Broad Edit independently confirmed size
  0x14E0C, Write/Log on, Read/Change off, empty condition; disabled Enable only.
  Run reached insertion (slot,value)=(0x01074410,0x014410D0), then selection
  0x12A130 (v1=0x37F860), then insertion (0x01074414,0x36FE70).
  Disabled insertion and selection through inspected Execute dialogs (empty
  conditions). A click on the insertion checkbox cell produced no AX state
  change; subsequent Edit independently confirmed Enable still on before disable.
  VIF1/dequeue/descriptor/A/B remained enabled throughout; no queue condition
  was introduced. Explicit broad-write and later insertion/selection capture gaps.
  Next natural Run stopped at UNFILTERED dequeue 0x123CEC, lw s1,0(a1).
  Settled a1=0x01075188, v0=0x01074340, v1=0x45ED74, s0=0x45ED70, s1=4, s2=0x10009000, s3=0, s4=0x8FF08,
  at=1, t0=0, t1=0x6C0, a2=0x700000D0, a3=0x027F0000.
  Step Into -> 0x123CF0, settled s1=0x00FF1340, a1 unchanged.
  This positively establishes this event's slot as the ordinary low32 EE
  address 0x01075188 (upper three displayed 32-bit lanes zero), and its loaded
  root 0x00FF1340. It does NOT validate conditional expression semantics,
  other width/alias coverage, or match any historical descriptor insertion.
  No VIF1 continuation/root traversal/stretch milestone was attempted.
  Restored selection, insertion and broad Enable through independently inspected
  dialogs; no other settings changed. Final fresh EE/IOP/EE explicit AX confirms
  original five Write watches enabled: broad 0x36B080/0x14E0C, VIF1
  0x10009000/0x34, descriptors 0x37F560/0x92C, A 0x36B080/0xA90,
  B 0x375990/0xC80; all three Execute probes enabled: 0x12A130,
  0x123874, 0x123CEC; all conditions empty; padded 0x37F550/0x950 disabled.
  Final paused PC 0x123CF0 and registers above, except loaded s1=0x00FF1340.
  Displayed upper64 lanes zero; a0 low64=0xFFFFFFFFF0000000.
  No patches, guards, register edits, savestate load/save, PC rewind, raw-byte
  artifacts, orphan/padded controls, host changes or wiring. Earlier s70c/s71c
  provenance caveats remain; timing includes continued execution/debugger pauses.
  Next: a fresh ordered insertion/dequeue trace using freshly observed addresses;
  independently validate any proposed condition before negative inferences.
  Historical s81c matching dequeue/start remains UNVERIFIED. Ask before wiring.
  Session 82c bounded matching-slot attempt (2026-10-27, claim aceec9e):
  fresh live screenshot confirmed the s81c pause at 0x123878, v0=0x0107440C,
  s4=0x3769C0, s3=0x45ED70, a1=0x45ED74, s1=4, at=1,
  t0=0x00FF13F0; displayed upper64 lanes zero. No state load/rewind.
  Broad Edit confirmed Write/Log on, Read/Change off, size 0x14E0C,
  empty condition; disabled Enable only. Run reached another insertion
  0x123874, settled v0=0x01074410, s4=0x014410D0, a0=0x34,
  a1=0x45ED74. Target-slot contents were not freshly read.
  To bound queue traffic, inspected insertion/dequeue Edit dialogs and set
  conditions `v0 == 0x0107440C` / `a1 == 0x0107440C`, both enabled.
  AX table independently showed both exact expressions. Temporarily disabled
  VIF1 (0x10009000/0x34, Write/Log on, Read/Change off, empty condition)
  and selection Execute 0x12A130 (empty condition). This creates explicit
  broad-write, selection, non-target queue and VIF1 capture gaps.
  Next Run initially showed running/stale registers; settled screenshot showed
  paused 0x123874, v0=0x0107440C, s4=0x3769C0, v1=0xCC,
  a0=0x33, a1=0x45ED74, at=0, t0=0x00FF13F0, s0=0,
  s1=4, s2=0x45ED88, s3=0x45ED70 (upper64 zero for these).
  This is another pre-store visit to the same insertion slot/value; the new
  store was NOT stepped. No matching dequeue was captured before this visit.
  Conditional dequeue semantics/register-width/alias coverage were not
  independently validated: this is NOT evidence that no dequeue occurred.
  No absence-of-reuse/consumption claim follows from these filtered stops.
  The s81c descriptor-linked entry's matching dequeue/start remains UNVERIFIED;
  the separate earlier slot 0x01074284/root 0x00F71340 link stays separate.
  Stopped the bounded attempt here; no stretch trace, root traversal, live DMA
  edge capture, owner inference or host wiring. Restored broad, VIF1 and selection
  Enable through independently inspected Edit dialogs; cleared both conditions
  in their inspected queue dialogs. Final fresh EE/IOP/EE AX confirms all five
  original Write watches enabled (broad 0x36B080/0x14E0C, VIF1
  0x10009000/0x34, descriptor 0x37F560/0x92C, A 0x36B080/0xA90,
  B 0x375990/0xC80), all three Execute probes enabled (0x12A130,
  0x123874, 0x123CEC), all conditions empty, padded 0x37F550/0x950 disabled.
  Final screenshot retains the pre-store PC/registers above. No new guards,
  patches, register edits, save/load, raw-byte artifacts or orphan/padded trials.
  Next: validate dequeue condition/address representation with an unfiltered
  positive stop before attempting a fresh ordered insertion/dequeue/start trace;
  do not join a later same-slot event to the s81c insertion. Ask before wiring.
  Docs-only diff/check_commit checks; INCLUDE_ASM 6637 -> 6637 (+0).
  Session 81c descriptor/queue evidence (2026-10-27, claim ba2c61a):
  user explicitly deferred individual orphan controls and authorized queue/ownership
  tracing. A/B individual same-value/alias/width coverage remains UNVERIFIED;
  no s80c padded trial was repeated. Initial pause independently confirmed
  0x1359EC, at=0x460000/t0=0x80, zero upper lanes, six original NOPs and no
  TEMP guards. No state load/save, instruction patch, PC rewind or register edit.
  User-opened insertion Edit confirmed enabled Execute 0x123874, empty condition;
  accepted unchanged. Early Run pauses in RPC code were initially misinterpreted
  as stepping: 0x106EF8 writes s1+0x20 with s1=0x37E310; a later settled stop
  0x1069E4 writes zero to s0=0x37E310. Both are inside the broad monitor,
  outside A/B and descriptor ranges. Broad attribution is supported by the
  observed stores/range and the continuation after its disablement below;
  no exact breakpoint-reason log was captured. Hits still zero, not event counts.
  Pause On Focus Loss independently inspected OFF, unchanged; IOP breakpoint
  table inspected empty at IOP PC 0x4C30. Neither explains an observed stop.
  Switching EE -> IOP -> EE exposed full AX breakpoint rows. Element right-click
  on the named description cell, Down twice, Return successfully opened Edit;
  repeated for inspection/restoration. Coordinate Control-click still returned
  AXError.notImplemented; direct toolbar coordinate click failed with
  windowNotFoundAtPosition. General pane/Memory/Assemble control is UNVERIFIED.
  Broad Edit independently confirmed 0x36B080/size 0x14E0C, Enable/Write/Log on,
  Read/Change off, empty condition; disabled Enable only. Natural Run then hit
  dequeue 0x123CEC (lw s1,0(a1)): settled a1=0x01074284,
  v0=0x01073340, s0=v1=0x45ED70, s2=0x10009000. Step Into reached
  0x123CF0 with s1=0x00F71340, establishing this exact queue-slot load.
  Runs stopped at VIF1 control stores 0x123D44 and displayed 0x123D5C
  (delay-slot store 0x123D60), then SDK 0x102564 before TADR sw 0x102568.
  Settled SDK s0=0x10009000, s3=a1=0x00F71340. Continued through QWC
  0x102574 and CHCR 0x102588; Step Into reached 0x10258C with
  v0 low32=0xF00001C5, s0=0x10009000. Thus this observation links
  queue slot 0x01074284 -> root 0x00F71340 -> VIF1 start. Its insertion/
  descriptor origin was not captured; no fresh root RAM traversal, DMA completion
  or consumption proof. Historical same-address snapshots are not this event.
  At 0x10258C temporarily disabled VIF1 and dequeue through inspected Edit
  dialogs (previously enabled, empty conditions; VIF1 Write/Log on, Read/Change
  off, size 0x34). Explicit dequeue/submission capture gap follows, while
  insertion and selection stayed enabled. Subsequent insertion stops 0x123874:
  (slot,value)=(0x01074400,0x00FF1340), (0x01074404,0x00FF1370),
  (0x01074408,0x00FF13A0); first stepped to 0x123878, others resumed.
  Fresh selection 0x12A130: settled v1=0x37FD70, s0=0x418440,
  a1=0x45ED70. Step Into -> 0x12A134 loaded v0=0x3769C0 from
  descriptor+0. Run next stopped at insertion 0x123874 with settled
  v0=0x0107440C, s4=0x3769C0, s3=0x45ED70, a1=0x45ED74.
  Step Into -> 0x123878 executes that queue store. This establishes the
  ordered descriptor 0x37FD70 -> chain 0x3769C0 -> slot 0x0107440C
  insertion; NOT its matching dequeue/start, or either orphan's executed owner.
  Final cleanup independently inspected/restored Enable=on through Edit for
  dequeue, VIF1 and broad, with other flags/conditions unchanged. After acceptance,
  a fresh AX table confirms all original five Write watches enabled: broad
  0x36B080/0x14E0C, VIF1 0x10009000/0x34, descriptors 0x37F560/0x92C,
  A 0x36B080/0xA90, B 0x375990/0xC80; all three Execute probes enabled:
  selection 0x12A130, insertion 0x123874, dequeue 0x123CEC. Padded
  0x37F550/0x950 disabled. These are explicit AX Value states, not blank cells.
  Final paused PC 0x123878, at=1, v0=0x0107440C, s4=0x3769C0,
  s3=0x45ED70, s1=4, a1=0x45ED74, t0=0x00FF13F0; upper64 zero
  for these displayed registers. No artificial register restoration is needed:
  all are natural guest values. No patches/guards added, no raw-byte artifact,
  host change or wiring. Timing includes the continued game and debugger pauses.
  Next: match dequeue of slot 0x0107440C with value 0x3769C0 before reuse,
  then its VIF1 start/live DMA edges; keep the earlier 0x00F71340 link separate.
  Temporarily filter broad RPC noise with an explicit coverage gap and restore it.
  Ask before port_ctx2_ad_chain wiring. Docs-only diff/check_commit checks;
  no shim tests. INCLUDE_ASM 6637 -> 6637, own +0.
  Session 79c bounded live reinspection: fresh 3024x1780 screenshot confirms
  paused PC 0x1359EC, at=0x460000/t0=0x80, zero upper lanes and six original
  NOPs 0x1359D4..0x1359E8. Padded first row 0x37F550/size 0x950 is visibly
  unchecked: [0x37F550,0x37FEA0), RETAINED DISABLED. Original five Write
  watches/three Execute probes retained; descriptor row below viewport, original
  Edit settings not reopened. Blank cells establish no enabled state.
  Reviewed exhausted pane-input paths; did not repeat them. Requested user-opened
  broad context menu to test reported keyboard navigation; no menu supplied or
  keyboard navigation attempted before handoff. Reliable pane control remains
  blocked. No execution, settings changes, patches, guards, state load/save or
  boundary-RAM test. Fresh original-code successor 0x1359E4/exit 0x135A00
  validation and exact offset-6 nominal 0x37FE8E, written [0x37FE88,0x37FE8F),
  padded coverage remain UNVERIFIED. No negative-write, queue/owner/wiring claim;
  prior s70c/s71c timing/provenance caveats remain. Next: user-opened context menu
  and observed keyboard navigation before monitor isolation and bounded harness.
  Session 78c user-assisted padded/broad inspection: user opened padded Edit;
  AX plus screenshot confirm Memory 0x37F550, size 0x950, Enable off,
  Write/Log on, Read/Change off, empty condition. Cancelled unchanged.
  User opened broad Edit; independently confirmed 0x36B080, size 0x14E0C,
  Enable/Write/Log on, Read/Change off, empty condition; cancelled unchanged.
  Final screenshot shows padded first row unchecked, PC 0x1359EC,
  at/t0=0x460000/0x80, upper lanes zero and six original NOPs D4..E8.
  Original descriptor settings were independently confirmed in s77c, not
  reopened here. Original five Write watches/three Execute probes retained;
  descriptor row below current viewport. User supplied corrected menu order:
  New, Edit, Copy, Delete, Copy all as CSV, Paste from CSV, Load from Settings,
  Save to Settings; keyboard navigation is user-reported, not validated here.
  Control-click at observed broad description cell (620,1350) returned server
  -10005 windowNotFoundAtPosition((366.0,708.0)); no keyboard navigation sent.
  Reliable pane control remains blocked. No settings changes, execution,
  patches, guards, state load/save or boundary-RAM test. Padded range
  [0x37F550,0x37FEA0) RETAINED DISABLED, now freshly confirmed. Exact offset-6
  nominal 0x37FE8E/written [0x37FE88,0x37FE8F) coverage and fresh original-code
  successor/exit guards remain UNVERIFIED. No negative-write/queue/owner/wiring
  claim; prior timing/provenance caveats remain. Next: reliable pane control
  before isolation, original-code guards, bounded natural-loop test/restoration.
  Session 77c screenshot recovery and descriptor reinspection (claim 30ab58d):
  screenshots available again at 1512x890 (previous s76c capture 3024x1780).
  Right-click on freshly observed descriptor cell (310,870) still returned
  AXError.notImplemented. User opened context menu; subsequent AX/screenshot
  exposed no menu. User-suggested Control-click at same cell also returned
  AXError.notImplemented. User manually chose Edit: AX plus screenshot confirm
  Memory 0x37F560, size 0x92C, Enable/Write/Log on, Read/Change off, empty
  condition. Cancelled unchanged. Final screenshot confirms paused PC 0x1359EC,
  at=0x460000/t0=0x80, upper lanes zero and six original NOPs D4..E8.
  Original five Write watches/three Execute probes retained. Reliable pane
  control remains blocked; manual Edit access is not evidence of recovery.
  No original broad settings reinspection, monitor edits, execution, patches,
  guards, boundary-RAM test or state load/save. Padded [0x37F550,0x37FEA0),
  size 0x950, retained DISABLED per historical s74c, not directly rechecked.
  Exact offset-6 SDL coverage and fresh successor/exit validation UNVERIFIED;
  no queue-slot/owner/wiring or negative-write claim. Prior caveats preserved.
  Session 76c bounded accessible-menu survey (claim 0b37327): initial fresh
  screenshot shows paused PC 0x1359EC, at=0x460000/t0=0x80, zero upper
  lanes and six original NOPs 0x1359D4..0x1359E8. Original five Write
  watches/three Execute probes visible; padded row remains above viewport.
  Inspected exposed View menu: Always On Top, navigation, font size and
  Full Screen only; no breakpoint New/Edit action. Dismissed with Escape,
  then attempted upward scroll in breakpoint pane at (1410,1320); tool
  returned AXError.notImplemented. AX remained unchanged. Subsequent explicit
  screenshot returned unavailable, so no final screenshot reconfirmation is
  claimed. No exhausted right-click/double-click/Zoom recovery was repeated.
  Reliable custom-pane control remains blocked; no monitor changes, Run/Step,
  patches, guards, load/save, boundary-RAM inspection or harness occurred.
  Last observed PC/registers/instructions are the initial screenshot above.
  Padded [0x37F550,0x37FEA0), size 0x950, retained DISABLED per historical
  s74c direct observation; not independently rechecked. Original settings
  preserved without reopening. Exact offset-6 SDL nominal 0x37FE8E, written
  [0x37FE88,0x37FE8F), padded coverage and fresh successor 0x1359E4/exit
  0x135A00 validation remain UNVERIFIED. Prior timing/provenance caveats
  remain; no negative-write, queue-slot, owner or wiring claim. Next: restore
  screenshot availability and reliable custom-pane input before isolation
  and original-code guard validation, then the bounded harness/restoration.
  Session 75c bounded window-geometry recovery (claim b38f331): fresh screenshot
  independently confirms PC 0x1359EC, at=0x460000/t0=0x80, zero upper lanes,
  six original NOPs 0x1359D4..0x1359E8. Used the exposed window secondary
  action "zoom the window" as a new recovery path; screenshot width changed
  2910 -> 3024 pixels. Right-click (310,866) produced no menu; screenshot
  pointer was in the register pane, so this was not a descriptor-row test.
  Corrected to observed descriptor description cell (620,1735): returned
  AXError.notImplemented. AX unchanged; no context menu/Edit opened. Invoked
  Zoom again; final screenshot remains 3024 pixels wide, so restoration of
  initial window geometry is not established. Reliable custom-pane control
  NOT recovered. Final screenshot independently confirms the same PC/registers
  and six original NOPs; original five Write watches/three Execute probes
  remain visible. Only first table checkbox renders; blank cells prove no state.
  Padded [0x37F550,0x37FEA0), size 0x950, retained DISABLED per last direct
  s74c observation; row above viewport, not independently rechecked this session.
  Original broad/descriptor settings independently inspected in s74c follow-up
  were not changed or reopened here. No Run/Step, isolation, monitor edit,
  patch, temporary guard, state load/save or boundary-RAM inspection occurred.
  Original-code successor 0x1359E4/exit 0x135A00 not revalidated; exact offset-6
  SDL nominal 0x37FE8E, written [0x37FE88,0x37FE8F), padded coverage remains
  UNVERIFIED. No negative-write/event-count/queue-slot/owner/wiring claim.
  Prior s70c/s71c timing/provenance caveats remain. Next: recover reliable
  custom-pane input before isolation, original-code guards and bounded harness.
  Session 74c follow-up (claim e3a7e9d): user manually opened broad Edit;
  AX plus screenshot independently confirmed address 0x36B080, size 0x14E0C,
  Enable/Write/Log on, Read/Change off, empty condition. Cancelled unchanged.
  User then opened original descriptor Edit: AX plus screenshot independently
  confirmed 0x37F560, size 0x92C, same flags and empty condition. Cancelled
  unchanged. Final debugger screenshot shows PC 0x1359EC, at=0x460000/t0=0x80,
  zero upper lanes, six original NOPs 0x1359D4..E8 and original five Write
  watches/three Execute probes. Padded row above current scrolled viewport;
  retained DISABLED as last directly observed in s74c, no settings changed.
  Raised debugger through its exposed Raise action; right-click on observed
  descriptor row failed with server -10005 windowNotFoundAtPosition((370.0,
  900.5)). Refreshed getApp binding and screenshot, then repeated right-click:
  same error. This supersedes neither prior AXError evidence nor watch settings;
  reliable custom-pane control remains blocked. No isolation, Run/Step, guard,
  patch, state load/save, boundary-RAM inspection or harness was performed.
  Exact offset-6 padded coverage remains UNVERIFIED. Next: recover custom-pane
  input before changing monitor enables or validating guards/injecting harness.
  Session 74c bounded UI recovery attempt (claim 8090429): initial and final
  live screenshots independently confirm PC 0x1359EC, at=0x460000/t0=0x80,
  zero upper lanes and six original NOPs 0x1359D4..0x1359E8. Padded first row
  visibly unchecked at 0x37F550, size 0x950: [0x37F550,0x37FEA0), RETAINED
  DISABLED. Right-click and double-click on its observed description cell both
  returned AXError.notImplemented. Subsequent AX/screenshot showed no dialog
  or setting change. Requested user-opened broad monitor Edit; no dialog was
  available before this bounded handoff. Reliable custom-pane interaction and
  independent original settings inspection remain blocked. Original five Write
  watches/three Execute probes retained, descriptor row below captured viewport;
  blank non-first checkbox cells establish no enabled state. Earlier settings
  are historical evidence only, not independently reconfirmed here.
  No Run/Step, monitor edit, code/register patch, temporary guard, state load/save,
  boundary-RAM inspection, successor/exit validation or LDL/SDL trial occurred.
  Exact offset-6 nominal 0x37FE8E and written [0x37FE88,0x37FE8F) coverage remains
  UNVERIFIED. No negative-write, event-count, queue-slot, owner or wiring claim.
  Prior s70c/s71c timing/provenance caveats remain. Next: manually open broad
  Edit, inspect/preserve original broad and descriptor settings, recover reliable
  pane interaction, then isolate monitors and validate original-code guards
  before the bounded natural-loop harness. No jobs started; docs-only checks.
  Session 73c bounded UI recovery attempt (claim 24d691f): fresh screenshot
  independently shows current PC 0x1359EC, at=0x460000/t0=0x80, zero upper
  lanes and six original NOPs at 0x1359D4..0x1359E8. Padded row remains visibly
  unchecked, start 0x37F550/size 0x950: [0x37F550,0x37FEA0), RETAINED DISABLED.
  Right-click on that observed row returned AXError.notImplemented. Selecting
  Breakpoints tab, Tab, then shift+F10 opened no context menu; screenshot showed
  broad row size-cell focus instead. An initial Shift+F10 spelling returned
  keyNotFound("Shift") before the supported lowercase modifier attempt.
  Reliable custom-pane interaction NOT recovered. No Run/Step, code/register
  patch, temporary guard, watch edit, state load/save or queue trace occurred.
  Original broad/descriptor Edit settings could not be independently inspected
  this session; prior s71c/s72c settings remain the handoff baseline, unchanged
  by this attempt. Blank non-first checkbox cells establish no enabled state.
  Original five Write watches/three Execute probes retained; descriptor row was
  below the captured viewport. No current boundary-RAM inspection, successor
  0x1359E4/exit 0x135A00 validation or offset-6 LDL/SDL test was performed.
  Exact padded SDL coverage and broader limits remain UNVERIFIED; no event
  count, negative-write, owner or host-wiring claim. Next: recover New/Edit and
  independently inspect original monitors before isolation and guarded testing.
  Session 72c padded-monitor setup (claim 8b4c7ca): fresh live screenshot
  confirmed PC 0x1359EC, at=0x460000/t0=0x80, upper lanes zero, original
  six NOPs 0x1359D4..E8 and original five Write watches/three Execute probes.
  Created separately labelled "ctx2 descriptors padded SDL validation":
  Memory 0x37F550, size 0x950, range [0x37F550,0x37FEA0). Rationale:
  pad descriptor range [0x37F560,0x37FE8C) by at least 16 bytes each side,
  rounding outward to 16-byte alignment; nominal SDL 0x37FE8E lies inside.
  Form confirmed Write/Log/Enable on, Read/Change off, empty condition;
  saved table independently showed start 0x37F550, size 0x950 and checked row.
  This is setup only: exact outside-nominal SDL and general padded coverage
  remain UNVERIFIED. No reliance on the monitor or negative-write claim.
  UI blocker: custom-table clicks, including user-suggested Control-click,
  returned AXError.notImplemented; focus/keyboard alternatives did not open
  New/Edit. User manually opened New, allowing exposed form controls to work.
  Further table interaction remained blocked. User asked to open padded Edit
  for disabling it. Follow-up: user opened padded Edit; independently inspected
  start 0x37F550/size 0x950 and Write/Log on, Read/Change off, empty condition.
  Unchecked Enable (AX confirmed 0), saved OK; final screenshot showed the
  padded first row unchecked. RETAINED DISABLED; coverage still UNVERIFIED.
  Screenshot confirmed PC 0x1359EC, at/t0=0x460000/0x80, zero upper lanes
  and six original NOPs unchanged. No original watch settings changed; no Run/Step, guards,
  code/register patch, savestate load, queue trace or host wiring. Existing
  s70c/s71c timing/provenance caveats still apply. Next: keep unvalidated
  padded row disabled until controlled testing is possible; then isolate broad/original
  descriptor monitors, independently validate original-code successor 0x1359E4
  and exit guard 0x135A00, run exact bounded LDL/SDL offset-6 test, restore state.
  Session 71c individual descriptor-watch SDL boundary comparison (claim 5fd9b2c):
  fresh screenshot inspected the existing live pause BEFORE changes: PC 0x1359EC,
  six original NOPs at 0x1359D4..E8, no temporary guards. No savestate was loaded
  or created; this continues s70c's controlled-test run. Full provenance remains
  UNVERIFIED. No PC rewind or SDK epilogue patch.
  Inspected broad Write monitor via Edit: 0x36B080, size 0x14E0C,
  Enable/Write/Log on, Read/Change off, empty condition. Disabled Enable only;
  AX confirmed disabled row, and a final Edit independently confirmed Enable=off
  before restoration. Other watches/probes were retained unchanged. Therefore
  descriptor-address tests below have only the individual descriptor watch
  overlapping their write intervals, not the historical overlapping watch SET.
  Added fresh Execute guards 0x1359E4 and 0x135A00; Run from 0x1359EC stopped
  at untouched NOP 0x1359E4 BEFORE any injected instruction was executed.
  Harness used original NOPs only: 0x1359D4/D8 build at=0x37FE88;
  0x1359DC LDL t0,offset(at); 0x1359E0 SDL t0,offset(at);
  0x1359E4/E8 restore at=0x460000 and t0=0x80. Resume follows the existing
  CSR wait-loop branch naturally. Live [0x37FE80,0x37FE90) inspected first.
  Ordered tests, all DEBUGGER-INJECTED same-value operations, not game writers:
  - Offset 2: nominal 0x37FE8A, written [0x37FE88,0x37FE8B), fully inside
    descriptor watch [0x37F560,0x37FE8C). Run stopped PRE-STORE at 0x1359E0;
    settled at=0x37FE88, t0 low64=0x80 (LDL preserved low bytes; loaded bytes
    were zero), upper64=0. Resume stopped at successor guard 0x1359E4.
  - Offset 6 at the same load/store PCs: nominal 0x37FE8E lies beyond end
    0x37FE8C; written [0x37FE88,0x37FE8F) overlaps the watch. Run reached
    validated successor 0x1359E4 without a captured store-PC stop. Settled
    at=0x37FE88, t0 low64=0x0000004300000080, consistent with boundary RAM.
  - Repeated offset 2 after offset 6: Run again stopped at 0x1359E0;
    settled at=0x37FE88/t0 low64=0x80, upper64=0. Resume again reached
    successor 0x1359E4. Thus pre-store stop and Resume/successor behavior were
    reproduced for this individual watch and exact nominal-inside SDL.
  Final descriptor Edit independently confirmed Memory 0x37F560 size 0x92C,
  Enable/Write/Log on, Read/Change off, empty condition; cancelled unchanged.
  This establishes individual descriptor-watch coverage ONLY for the two inside
  trials. Outside-nominal overlap coverage remains UNVERIFIED; no negative-write
  claim or proven emulator range-check bug. Orphan A/B individual coverage,
  other aliases/widths, and general unaligned coverage remain UNVERIFIED.
  Visible memory-row Hits stayed zero, including after positive stops; do not
  use them as event counts. No padded monitor was introduced. The broad coverage
  milestone did not pass, so the stretch queue provenance trace was not started.
  Cleanup: from final 0x1359E4, two Step Into actions executed scratch restoration
  and reached 0x1359EC. Screenshot confirmed at=0x460000/t0=0x80 (upper lanes
  zero), all six original NOPs restored, E4/0x135A00 guards removed. Re-enabled
  the broad monitor through its inspected Edit dialog; final screenshot shows
  its checked row and all original five Write watches/three Execute probes.
  Boundary RAM matched the pre-test view. Assembly history may remain; timing
  includes tests. No new root/slot/owner, host wiring or raw-byte artifact.
  One automatic approval rejection misread the handoff's Restore/Assemble menu
  order as a patching prerequisite. Cancelled the dialog, independently inspected
  0x1359D8 as original NOP, then the bounded edit was accepted; no test escaped.
  Next: validate a separately labelled padded monitor for the exact outside SDL,
  and individual orphan A/B controls before relying on their coverage. Ordered
  selection/insertion/dequeue/start and executed orphan ownership remain absent.
  Docs-only diff/check_commit verification; no shim tests; INCLUDE_ASM 6658 (+0).
  `flInitialize` 0x1352B8..0x1352E8 passes ztest=3 and zpsm from flPs2State+0x20 to
  sceGsSetDefDBuffDc. Its context-1/2 builders receive the same buffer arguments
  (0x101E98..0x101F04); sceGsSetDefDrawEnv2 0x101BE8..0x101C64 writes FRAME_2/ZBUF_2.
- Correction to the depth inference above: FTOI4 alone does **not** establish a universal x16 error.
  Packed GIF XYZF2 extracts `(u32(z_lane) >> 4) & 0xFFFFFF`, whereas packed XYZ2 retains the full
  Z lane. This is directly implemented by [PCSX2 GIF packed handlers](https://github.com/PCSX2/pcsx2/blob/master/pcsx2/GS/GSState.cpp)
  (`GIFPackedRegHandlerXYZF2` / `XYZ2`). The session-37 descriptor audit below corrects the base-pass label: it too is XYZF2.
  Clay versus sprite/board streams need separate treatment; integer overflow, buffer-format truncation and comparison semantics
  still require per-path validation. No host depth changes.
- Mixed ordering is real: draw_work_model 0x178E60, chain 7 at 0x178EA8..0x178F34 dispatches
  sprite/board/board2/model in linked-list order using PLW+0x28 flags. Other chains collect the same
  objects, stably sort ascending by PLW+0x38 when flag bit 0 is set (otherwise key 0;
  0x178F90..0x179004), then dispatch. calc_2d_zpos 0x13FA20..0x13FA6C projects (0,0,z)
  with identity world and returns projected Z for sprites/boards. A global depth rescale could therefore
  change interleaved ordering; do not apply it without packet-level mixed-scene evidence.

Session 37 descriptor / ordering audit (2026-10-25; no host behaviour changes):
- **All 49 descriptors select packed XYZF2 for their base batches.** ELF table `mdl_output_data`
  0x37F540 is two 12-byte records: `(PRIM=0x5C, REGS=0x412, NREG=3)` and
  `(0x4C, 0x41, 2)`. REGS low nibble first: STQ/RGBAQ/**XYZF2** and RGBAQ/**XYZF2**;
  register 4 is XYZF2, 5 would be XYZ2. All descriptor +0x1C values in
  0x37F560..0x37FE60 are 0 or 1 (eight untextured format-1 descriptors).
  `flPS2ConvClayData` 0x12870C..0x128754 selects the record with stride 12;
  state & 0x18000 == 0x8000 only ORs PRIM FGE, without changing REGS.
  0x128914..0x128920 copies REGS into the emitted tag at +0x18, zeroing its upper word.
  Toon descriptor 0x37FE60 selects format 0 too; its extra tags at 0x378088/0x378098
  have REGS 0x412/0x41. Thus its base, outline and ramp all use XYZF2.
  Scratch assertions: `python3 try/session37_audit.py` (49/49); decoded toon upload:
  `python3 tools/vudis.py disc/SLUS_202.46 --chain 0x3771F0`.
- GS input extraction and buffer storage are separate operations. Packed XYZF2 first takes
  `(u32(lane) >> 4) & 0xFFFFFF`; packed XYZ2 keeps 32 bits. Buffer width must not be
  applied blindly to both source and destination before testing. The primary
  [PCSX2 software rasterizer](https://github.com/PCSX2/pcsx2/blob/master/pcsx2/GS/Renderers/SW/GSDrawScanline.cpp)
  `TestZ` block (lines 642..678 inspected) optionally clamps source Z, masks destination Z to
  24/16 bits, and rejects source < destination for GEQUAL or <= for GREATER. Its write stage
  follows separately. This is emulator implementation evidence, not a hardware overflow test;
  source-clamp selection and out-of-range interpolation remain UNVERIFIED here.
  Game init supports multiple formats: 0x134F34..0x134F54 selects 0x32/0x3A (16/16S).
  A single universal 24-bit comparison rule is therefore unjustified.
- Draw order within toon is fixed: upload 0x3771F0, VU PCs 0xE00/0xE20/0xE40 kick
  base/outline/ramp (outline conditional). None writes ALPHA_2/TEST_2. Between clay draws,
  `flExecuteClay` 0x12A108..0x12A13C queues descriptor +0 setup only when the shader id
  differs from flPs2State+0x3C4, then queues the draw at 0x12A19C..0x12A1B4.
  `flPS2DmaAddQueue` 0x12385C..0x123888 appends at the ring tail; it does not depth-sort.
  Therefore shader setup is an order event, not an unconditional property of every draw.
- Proven conditional state transitions: an executed additive setup (A+D addresses listed above)
  establishes additive ALPHA_2 and GEQUAL TEST_2; a following toon upload/draw preserves both;
  flip reset 0x380720 changes TEST_2 to GREATER while preserving ALPHA_2. A toon after that
  reset uses GREATER until another TEST_2 writer executes, even if additive ALPHA_2 survives.
  Ordinary base/outline context-1 primitives do not establish ramp context-2 state.
  These are instruction/packet-derived transitions, **not a captured game draw sequence**.
  Actual toon reachability and which setup precedes it remain UNVERIFIED: the 68-model scan
  supplies no weighted/toon fixture and there is no booted game capture in this repository.
  Do not promote the host's fixed additive/GEQUAL pair to verified behaviour or change host Z.
  Next evidence needed: chronological VIF/GIF capture including flip, shader uploads, context-2
  register writes, ZBUF formats and mixed sprite/board/clay XYZ lanes through the first toon ramp.


Session 44 GS-capture audit (2026-10-25; resumes s42; scratch try/session44_trace.py / session44_fog.py parse PCSX2
`.gs.zst` dumps: zstd, header, GS state v9, GIF stream; PCSX2 sources used only as a format reference):
- Three real-game dumps (`..._20261025113152/113249/113337`). PRE GIF tags seen: 0x5C REGS 0x412 NREG 3 (376 tags,
  113249: the format-0 clay base batch, no fog), 0x7C REGS 0x412 (288 tags, 113337: 0x5C | FGE, i.e. ConvClayData's
  fog OR for state & 0x18000 == 0x8000) and 0x7D REGS 0x412 (362 tags, 113337: same with PRIM type 5, fan;
  source: clipper fan tags, session 51 below). Context 2 is never drawn: no PRIM with CTXT (0x200) and no ALPHA_2 write in any dump; the only
  TEST_2 writes are 0x70000 / 0x0 (flip/init). So **no 0x24C specular pass-2 packet (VU 1007 tag) was captured**;
  param_0007's pass 2 (host: spec_ctx {0x80_00000029, 0x5000F}, PRIM 0x24C from the ELF chain 0x36D8B8) remains
  ELF-derived only. Context-1 sequence per frame: TEST_1 0x70000/0x30000/0x5000F/0x3200F, ALPHA_1 0x44 ->
  0x80_000000A8.
- Fog is live in a 3D scene: 113337 XYZF2 F bytes (w lane bits 4-11) for PRIM 0x7C take 235 distinct values
  0..255 (6,788 vertices at 255 = unfogged); 0x5C batches carry F = 0. Matches the host's 0x8000 F =
  clamp((end - S.w) * k * 255) path in shape; per-vertex numerical agreement with flFogStart/End and FOGCOL (not
  written in the stream; initial-state value not decoded) is UNVERIFIED.
- Three more single-frame dumps (training mode, 2026-10-25): training grid stage (124121: 0x5C/0x4C only, no
  fog), the stage after training (124239: 428 x 0x7C, F 0..255) and Kenya (124551: 372 x 0x7C, 163 distinct F,
  112 x 0x5C, 68 x 0x4C). Still no ALPHA_2 write and no CTXT PRIM: specular key 0x106 is not used by these stages
  in the captured frame (whether any stage/object uses it at all is UNVERIFIED).
- **Static result: key 0x106 is unreachable in the shipped game.** State bit 0x4 is set only by flSetRenderState(2, 1)
  (or code 0x5C ORing it into the top byte); flSystemRenderState is written only in flSetRenderState /
  flPS2InitRenderState, and flCreateClayHandle / flExecuteClay copy it. A scan of every `jal flSetRenderState` in
  asm/ (try/session44_rs.py) plus the matched src/*.c callers finds exactly one code-2 call, AR_light_init (a1 = 0:
  off); no code-0x5C call; the non-constant a0 sites are flMATERIAL/flLIGHT slots (0x39 + i, 0x59 + i), fog_enable_set
  (0xF/0x10/0x11/0x12) and load_tex_stage (code 1, a1 = 1: lighting). No data reference takes flSetRenderState's
  address. So param_0007 (pass 1 and 2) is flib code the game never selects; the host keeps it as an ELF-derived
  implementation, and no capture can verify it.
- (Superseded) Next evidence: a dump of a scene that selects key 0x106 (state 2 = 1, material type 2) to confirm PRIM 0x24C and
  the context-2 triple.
- Session 50 fog numerics (try/s50_fogcol.py, s50_fit.py). GS state v9 FOGCOL (general-register block entry 5; TEXA
  0x80_00008080 and the default DIMX confirm the layout) per dump: 113337 0x1C3291, 124239 0x221A20, Kenya 124551
  0xBEE6E6 (FCR = 0xE6, FCG = 0xE6, FCB = 0xBE: pale haze). No FOGCOL write appears in any stream, so the colour is
  set once per stage (fog_enable_set -> flSetRenderState(0xF)). Source: fog_enable_set 0x13FB10 reads fog_w
  0x49D150: flFogColor = fog_w[2] | ((fog_w[1] << 1) & 0xFF) << 24, flFogEnd = fog_w[3] (float), flFogStart =
  end / ((16 + (fog_w[1] & 0xF)) * 2^(fog_w[1] >> 4) / 16); fog off = colour 0, start = end = 1e7 (0x4B189680).
  Per-vertex check: for every fogged PRIM 0x7C batch, F (0 < F < 255) against XYZF2 Z fits F = c0 + c1 / (Z - a)
  with rms 0.31 / 0.30 / 0.29 (n = 1007 / 44 / 3841; 0x7D: 0.65, n = 298), i.e. the 1/sqrt(12) quantisation floor,
  while a straight line in Z gives rms 51 / 1.0 / 28. Since perspective Z is affine in 1/w, F is affine in w, which
  is exactly host_clay's F = clamp((end - w) * 255 / (end - start)). Absolute start/end per stage need fog_w from RAM
  (not in a GS dump) and the projection scale: UNVERIFIED.
- Session 51 PRIM 0x7D source (try/s51_fan.py scans the ELF for PRE GIF tags with PRIM type 5; tools/vudis.py --chain).
  The fan tags are the 0x40 clipper's output tags: each clipper chain ends with VIF UNPACK V4-32 1 qw -> VU 0x3A0 (928)
  holding EOP|PRE, NLOOP 0, NREG 3, REGS 0x412 (STQ RGBAQ XYZF2): param_0015 (key 0x142, chain 0x37A2E0, tag 0x37B468)
  PRIM 0x5D (fan, IIP, TME, ABE; no FGE), param_0030 (0x28040, 0x379200, tag 0x37A2C8), param_0031 (0x2C040, 0x3780B0,
  tag 0x3791E8), param_0032 (0x2C140, 0x37B480, tag 0x37C760) PRIM 0x7D (+ FGE: all three fog keys). FGE is baked into
  the microcode tag, not ORed by ConvClayData (whose mdl_output_data only has 0x5C/0x4C). param_0030 VU 0x0CC8..0x0E98:
  after the plane routines, the polygon is emitted as one fan: tag = qw 928 with NLOOP += vertex count (vi4), then per
  vertex VIEWPORT * p, Q = 1/w, ST * Q, XYZ ftoi4, colour * vf10, and F = ftoi4(max(0, min(I, (vf9.x - w) * vf9.y * I)))
  ORed into the w lane, i.e. fog is recomputed from the clipped vertex's w, not interpolated. Unclipped triangles still
  leave through the strip tag (0x7C in fog scenes). Host: clip_draw splits the fan into (0, i, i+1) triangles and
  vu1_screen recomputes F from w after clipping (lerp_out's fog lerp is overwritten), so it matches; no code change.
  Fog constants: the clipped path uses the same vf9 (qw10, loaded at VU 0x0040) and I = 255.0 (loi at 0x0188) as the
  unclipped one (0x0208/0x0228 vs 0x0D98/0x0DB8); only the w source differs (vf28w = W*VIEWPROJ vs vf25w = VIEWPORT *
  clipped p).
  0x7D fit residual (try/s51_fans.py records per-tag XYZF2 lanes, try/s51_rms.py, dump 113337): 362 0x7D tags = 181 with
  no vertices + 181 fans (98 x 4, 81 x 3, 2 x 5 vertices); the empty tags match VU 0x0CF8..0x0D38 kicking the
  template before NLOOP is patched (UNVERIFIED as GS behaviour). Fan vertices lie below the 0x7C curve fitted on the same
  dump (rms 0.93 on that curve; mean residual -0.55, the same for fan vertex 0/1/2/3), i.e. slightly more fog at equal
  Z; the offset grows with distance (-1.2 at Z 941..1604 / F 104..162, -0.3 at Z > 3400) and shows no correlation with screen x/y
  (|r| <= 0.12; x reaches the +-1024 guard-band edges). Per-fan mean offsets range -2.6..+0.8, so a single hyperbola
  over 0x7D alone still leaves rms 0.65. Most likely cause: the VIEWPORT*CLIPPROJ pair gives a slightly different
  (Z, w) relation from VIEWPROJ; confirming it needs both matrices from EE RAM (savestate): UNVERIFIED. The host
  computes both paths from its own matrices, so this is a per-frame data question, not a shim change.

Host (host_clay.c, FLClay/FLMLClay in port_gfx.h, native pointers): handle table, copy/in-place, material list,
texture list and the flags 2/4 behaviour follow the asm; shader select as above (create/re-create fail without a
descriptor). Draw = the VU1 programs in C (vu1_matrices/vu1_material/vu1_vertex, clip_draw, clay_draw): the four
families and the fade, texture matrix, clipper and specular pass-1 variants; host frame xy = GS window - (0x800 -
flWidth/2, 0x800 - flHeight/2), y * 2 in field mode (flPs2State+0 == 0), - flPs2State+0x38C/0x390; z = S.z * Q
(without the ftoi4 * 16); textures from material +0x44 for kind 0x35. Fog: port_draw_triangle_x (host_draw.c)
interpolates the F byte and blends C' = (F * C + (255 - F) * FOGCOL) / 255 after the texture (FOGCOL = flFogColor
0x00RRGGBB, flPS2SendRenderState_FOGCOL 0x127BC0 packs R from bits 16-23; the GS divides by 256, host by 255 so
F = 255 is exact); the clipper lerps F. Specular pass 2 is drawn per triangle after pass 1 (tri_draw) with a
PortGsCtx {ALPHA_2, TEST_2}. Top byte 1 = vu1_vertex_env; top byte 6 = vu1_bones + vu1_vertex_skin + skin_strip
(streams A, B, C per strip; B uses the context-1 TEST and a plain write, C the additive context-2 pair with the
flTextureStage[1] texture). Top-byte-0 k235 ids 1/6 use the weighted path above; the other ids in the nine descriptor pairs are k25. tests/test_host_clay.c (`make
claytest`) checks the families against the old CPU stand-in where they agree and each variant by hand. Open: the
clipper's lerp, real weighted draw/context-2 inheritance, and GS depth truncation/mixed ordering.
- Session 53 savestate matrices + fog_w (PCSX2 .p2s = zip, entries zstd (method 93, Python 3.14 zipfile reads them): eeMemory.bin 32 MB, vu1Memory.bin, GS.bin, ...; reader try/s53_sstate.py, run with `python3 -I` because try/grp.py shadows stdlib grp). Kenya-stage state, 2026-10-25:
  - flFogColor 0x3F1F44 = 0xFEE6E6BE (RGB BE,E6,E6 = dump FOGCOL 0xBEE6E6, matches); flFogEnd 0x3F1F48 = 12100.0; flFogStart 0x3F1F4C = 48.790321.
  - fog_w 0x49D150: words 0x201, 0x7F, colour 0x00E6E6BE, fog_w[3] = 12100.0 (= flFogEnd), then 1.0, 0.99213 (=126/127), ... (F ramp table, UNVERIFIED use).
  - flPS2VIEWPROJ 0x4553F0 (row-vector): diag 320.00018, -160.00006; z row (-2048, -2048, 138, -1); w row Z = 1677713.875. So w = -z, Z = 1677713.875/w - 138.
  - flPS2CLIPPROJ 0x4553B0: 0.3125, 0.15625, z col -1.0000166 / -0.2000017, w = -z. flPS2VIEWPORT 0x455370: 1024, -1024, -8388500, offsets (2048, 2048, 8388500), column 3 = (0,0,0,1).
  - These are projection-only matrices with no camera terms, so the frame doesn't need to match the dump. Clip path Z = VIEWPORT*CLIPPROJ gives exactly Z_viewproj - 1.0 at every w (50..12000), and an identical w (= -z).
  - Hypothesis REFUTED: 113337 0x7D points shifted by the true +1 Z on the 0x7C hyperbola: rms 0.927 -> 0.952, mean -0.588 -> -0.611 (far -1.05, near -0.44). The effect is ~0.03 F per Z unit, and the residual would need ~20 Z. Since F comes from w and w is the same on both paths, the ~0.55 F extra fog on fans is not from the matrices. Still open: clipped-vertex w interpolation or the clipper's F rounding (UNVERIFIED).
  - Session 53b clipper trace (chain 0x379200 = param_0030, try/s53_chain.txt for 0x37A2E0): the strip F is `subw.x vf24, vf9, vf28w` 0x0208, `muly.x` 0x0228, `minii.x I=255` 0x0278, `maxx.x 0` 0x0298, `ftoi4.x` 0x02b8. The fan F is the same sequence on vf25w at 0x0d98/0x0db8/0x0df8/0x0e18/0x0e30, with the same vf9 (qw10, lq at 0x0040). So F(w) is identical and only Z(w) can differ. The plane intersection (0x0c08..0x0d48: t = |d0/(d1-d0)| via `div Q` 0x0bf8, then p0 + t*(p1-p0) on all xyzw) is linear in clip space, so the new vertices' w is exact.
  - `flFogStart` checks out: fog_w[1] = 0x7F gives 12100/((16+15)*2^7/16) = 48.790 (= RAM 0x3F1F4C).
  - Per-tag grouping (try/s53_groups.py -> try/s53_113337_groups.json, try/s53_grp_fit.py): 171 0x7C groups sit on the global 0x7C hyperbola (group means -0.51..+0.30, rms 0.303), while 181 0x7D groups have means -2.57..+0.78 (rms 0.910). The offset belongs to the fans, not to object mixing in the reference fit.
  - Best constant Z shift for the 0x7D points (try/s53_dz.py): fan Z is ~18 units too high at equal w (dz = -18: rms 0.910 -> 0.662, mean -0.573 -> -0.143). The remaining per-fan spread is -1.76..+2.05, unexplained.
  - The matrices predict the opposite sign. Both projection pairs seen (EE flPS2VIEWPROJ/CLIPPROJ, and a second pair in the savestate's vu1Memory qw4/5 VIEWPROJ z row 5593/16782592 with qw8/9 CLIPPROJ -1.00067/-2.00067, VIEWPORT +-8388500) give clip Z = strip Z - 0.93..-1.0 at w 50..12000. So the matrix hypothesis is refuted twice.
  - Kenya dump 124551 has no 0x7D fans (no cross-check), and its 0x7C pole (-2224) matches neither pair, so the GS dump frames use other projections than the savestate's last ones. Absolute fog start/end vs the dump can't be checked until a savestate and a GS dump come from the same frame.
  - Next candidates (UNVERIFIED): the clipper input positions come from a different stage (e.g. W*CLIPPROJ built on the EE with another W, or a z bias for decals), or the fan objects are a separate draw type (shadows/effects). Needs the qw upload of chain 0x379200 per draw (ee_interp or a same-frame savestate + GS dump).
  - Session 53c: a scale on (Z - pole) fits as well as a shift (s = 0.99: rms 0.643; scale + shift 0.991, -2: 0.642; Z range 941..30960, pole -220.2), so the GS data can't tell the two apart. The per-fan spread holds rms at ~0.64 against the 0.30 floor. tools/ee_interp.py has no VU/COP2, so it can't trace per-draw uploads. Status: PARKED. The mean error is ~0.6 of 255 F steps (~0.2% fog), host clip_draw/vu1_screen follow the microcode as traced, and the remaining question is per-draw data, not a shim change.

### Microprogram inventory and VU1 execution harness (P91, 2026-11-24)

Every VU1 microprogram the game runs comes from the 49 clay shader descriptors above: `tools/recomp_vu1_inventory.py`
decodes each descriptor's chain (VIF stream = DMA tag upper half + body; MPG data 64-bit aligned) and finds 49
distinct programs, all loaded from VU address 0 (81 to 598 instructions; 7 descriptors split theirs over
several MPGs, 256 instructions each),
each with three E-bit stops (an init block, then the per-batch sections that MSCNT resumes). A recorded run of the
P68 pad script (`CVS2_VU1_TRACE`, flips 1 to 2600: boot, title, menus, character select, an st05 training fight)
executed 7 of them; every VU1 code image seen at an execution matched a descriptor, so no other VU1 code runs on
that path. All executions started at MSCAL/MSCALF PC 0 or resumed with MSCNT, and every one was started from
`flPS2DmaInterrupt` 0x1238C0 (EE pc 0x123BCC): the DMA-completion interrupt starts the next queued VIF1 chain by
writing D1_CHCR, not through sceDmaSend 0x1024C8, so a VIF1 or VU1 hook at sceDmaSend misses most of the work.
Columns: runs/resumes = MSCAL/MSCNT executions over the whole run; TOPs = VIF TOP values seen.

| descriptor | chain | MPG at+instrs | E-bit pcs | AddMatrix | mat | in | gif | runs | resumes | start pcs | TOPs | started by | first flip |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| param_0001_0002 | 0x376610 | 0x0+114 | 0x48,0x180,0x370 | flPS2AddMatrix_0000 | 0 | 0x0 | 0x0 | 0 | 0 |  |  |  |  |
| param_0001_0004 | 0x36bb10 | 0x0+172 | 0x50,0x188,0x540 | flPS2AddMatrix_0001 | 0 | 0x8 | 0x0 | 0 | 0 |  |  |  |  |
| param_0001_0006 | 0x36c090 | 0x0+107 | 0x48,0x190,0x338 | flPS2AddMatrix_0000 | 1 | 0x2 | 0x1 | 0 | 0 |  |  |  |  |
| param_0002_0002 | 0x36c400 | 0x0+113 | 0x50,0x190,0x368 | flPS2AddMatrix_000E | 0 | 0x0 | 0x0 | 0 | 0 |  |  |  |  |
| param_0002_0006 | 0x36c7a0 | 0x0+118 | 0x60,0x1c0,0x390 | flPS2AddMatrix_000E | 1 | 0x2 | 0x1 | 0 | 0 |  |  |  |  |
| param_0007_0002 | 0x36cb70 | 0x0+256 0x800+166 | 0x0,0x250,0xd10 | flPS2AddMatrix_0003 | 2 | 0x0 | 0x0 | 0 | 0 |  |  |  |  |
| param_0007_0004 | 0x36d920 | 0x0+256 0x800+26 | 0x0,0x1c0,0x8b0 | flPS2AddMatrix_0002 | 2 | 0x8 | 0x0 | 0 | 0 |  |  |  |  |
| param_0008_0002 | 0x36e270 | 0x0+106 | 0x68,0x158,0x330 | flPS2AddMatrix_0000 | 3 | 0x1 | 0x0 | 0 | 0 |  |  |  |  |
| param_0008_0006 | 0x36e5e0 | 0x0+100 | 0x78,0x148,0x300 | flPS2AddMatrix_0000 | 4 | 0x3 | 0x1 | 0 | 0 |  |  |  |  |
| param_0009_0002 | 0x36e920 | 0x0+116 | 0x78,0x178,0x380 | flPS2AddMatrix_000E | 3 | 0x1 | 0x0 | 0 | 0 |  |  |  |  |
| param_0009_0006 | 0x36ece0 | 0x0+105 | 0x80,0x150,0x328 | flPS2AddMatrix_000E | 4 | 0x3 | 0x1 | 0 | 0 |  |  |  |  |
| param_000f_0002 | 0x36f040 | 0x0+85 | 0x30,0xf0,0x288 | flPS2AddMatrix_0005 | 3 | 0x5 | 0x0 | 0 | 0 |  |  |  |  |
| param_000f_0006 | 0x36f300 | 0x0+82 | 0x30,0x100,0x270 | flPS2AddMatrix_0005 | 4 | 0x7 | 0x1 | 0 | 0 |  |  |  |  |
| param_0010_0002 | 0x36f5b0 | 0x0+95 | 0x30,0x148,0x2d8 | flPS2AddMatrix_0005 | 0 | 0x4 | 0x0 | 0 | 0 |  |  |  |  |
| param_0010_0006 | 0x36f8c0 | 0x0+91 | 0x30,0x150,0x2b8 | flPS2AddMatrix_0005 | 1 | 0x6 | 0x1 | 0 | 0 |  |  |  |  |
| param_0011_0002 | 0x36fbb0 | 0x0+85 | 0x38,0x100,0x288 | flPS2AddMatrix_000F | 3 | 0x5 | 0x0 | 0 | 0 |  |  |  |  |
| param_0011_0006 | 0x36fe70 | 0x0+81 | 0x38,0x108,0x268 | flPS2AddMatrix_000F | 4 | 0x7 | 0x1 | 8595 | 17345 | 0x0 | 0xa,0x202 | flPS2DmaInterrupt | 636 |
| param_0012_0002 | 0x370110 | 0x0+102 | 0x30,0x168,0x310 | flPS2AddMatrix_000F | 0 | 0x4 | 0x0 | 0 | 0 |  |  |  |  |
| param_0012_0006 | 0x370460 | 0x0+97 | 0x30,0x170,0x2e8 | flPS2AddMatrix_000F | 1 | 0x6 | 0x1 | 14603 | 29372 | 0x0 | 0xa,0x202 | flPS2DmaInterrupt | 636 |
| param_0015_0002 | 0x37a2e0 | 0x0+256 0x800+256 0x1000+43 | 0x58,0x1c8,0x510 | flPS2AddMatrix_0018 | 0 | 0x0 | 0x0 | 0 | 0 |  |  |  |  |
| param_0016_0002 | 0x370780 | 0x0+116 | 0x50,0x188,0x380 | flPS2AddMatrix_0006 | 0 | 0x0 | 0x0 | 0 | 0 |  |  |  |  |
| param_0017_0002 | 0x370b40 | 0x0+120 | 0x58,0x1a0,0x3a0 | flPS2AddMatrix_0010 | 0 | 0x0 | 0x0 | 0 | 0 |  |  |  |  |
| param_0018_0002 | 0x370f20 | 0x0+118 | 0x68,0x160,0x390 | flPS2AddMatrix_0006 | 3 | 0x1 | 0x0 | 0 | 0 |  |  |  |  |
| param_0019_0002 | 0x3712f0 | 0x0+99 | 0x40,0x108,0x2f8 | flPS2AddMatrix_0007 | 3 | 0x5 | 0x0 | 0 | 0 |  |  |  |  |
| param_001a_0002 | 0x371620 | 0x0+108 | 0x38,0x148,0x340 | flPS2AddMatrix_0007 | 0 | 0x4 | 0x0 | 0 | 0 |  |  |  |  |
| param_001b_0002 | 0x3719a0 | 0x0+117 | 0x70,0x170,0x388 | flPS2AddMatrix_0010 | 3 | 0x1 | 0x0 | 0 | 0 |  |  |  |  |
| param_001c_0002 | 0x371d60 | 0x0+100 | 0x40,0x108,0x300 | flPS2AddMatrix_0011 | 3 | 0x5 | 0x0 | 0 | 0 |  |  |  |  |
| param_001d_0002 | 0x3720a0 | 0x0+114 | 0x48,0x180,0x370 | flPS2AddMatrix_0011 | 0 | 0x4 | 0x0 | 0 | 0 |  |  |  |  |
| param_001e_0002 | 0x372450 | 0x0+113 | 0x68,0x1a0,0x368 | flPS2AddMatrix_0008 | 0 | 0x0 | 0x0 | 0 | 0 |  |  |  |  |
| param_001f_0002 | 0x3727f0 | 0x0+120 | 0x70,0x1b0,0x3a0 | flPS2AddMatrix_0012 | 0 | 0x0 | 0x0 | 0 | 0 |  |  |  |  |
| param_0020_0002 | 0x372bd0 | 0x0+108 | 0x90,0x150,0x340 | flPS2AddMatrix_0008 | 3 | 0x1 | 0x0 | 0 | 0 |  |  |  |  |
| param_0021_0002 | 0x372f50 | 0x0+109 | 0x90,0x158,0x348 | flPS2AddMatrix_0012 | 3 | 0x1 | 0x0 | 0 | 0 |  |  |  |  |
| param_0022_0002 | 0x3732d0 | 0x0+98 | 0x50,0x160,0x2f0 | flPS2AddMatrix_0009 | 0 | 0x4 | 0x0 | 0 | 0 |  |  |  |  |
| param_0023_0002 | 0x373600 | 0x0+102 | 0x48,0x180,0x310 | flPS2AddMatrix_0013 | 0 | 0x4 | 0x0 | 46767 | 115482 | 0x0 | 0xd,0x201 | flPS2DmaInterrupt | 568 |
| param_0024_0002 | 0x373950 | 0x0+88 | 0x48,0x108,0x2a0 | flPS2AddMatrix_0009 | 3 | 0x5 | 0x0 | 0 | 0 |  |  |  |  |
| param_0025_0002 | 0x373c30 | 0x0+90 | 0x50,0x118,0x2b0 | flPS2AddMatrix_0013 | 3 | 0x5 | 0x0 | 41743 | 136414 | 0x0 | 0xd,0x201 | flPS2DmaInterrupt | 568 |
| param_0026_0002 | 0x373f20 | 0x0+121 | 0x68,0x1a8,0x3a8 | flPS2AddMatrix_000A | 0 | 0x0 | 0x0 | 0 | 0 |  |  |  |  |
| param_0027_0002 | 0x374300 | 0x0+127 | 0x70,0x1b8,0x3d8 | flPS2AddMatrix_0014 | 0 | 0x0 | 0x0 | 0 | 0 |  |  |  |  |
| param_0028_0002 | 0x374710 | 0x0+120 | 0x68,0x168,0x3a0 | flPS2AddMatrix_000A | 3 | 0x1 | 0x0 | 0 | 0 |  |  |  |  |
| param_0029_0002 | 0x374af0 | 0x0+118 | 0x70,0x170,0x390 | flPS2AddMatrix_0014 | 3 | 0x1 | 0x0 | 0 | 0 |  |  |  |  |
| param_002a_0002 | 0x374ec0 | 0x0+112 | 0x50,0x168,0x360 | flPS2AddMatrix_000B | 0 | 0x4 | 0x0 | 0 | 0 |  |  |  |  |
| param_002b_0002 | 0x375260 | 0x0+120 | 0x58,0x1a8,0x3a0 | flPS2AddMatrix_0015 | 0 | 0x4 | 0x0 | 827 | 1654 | 0x0 | 0xe,0x1f8 | flPS2DmaInterrupt | 1773 |
| param_002c_0002 | 0x375640 | 0x0+102 | 0x50,0x118,0x310 | flPS2AddMatrix_000B | 3 | 0x5 | 0x0 | 0 | 0 |  |  |  |  |
| param_002f_0002 | 0x3769c0 | 0x0+104 | 0x60,0x128,0x320 | flPS2AddMatrix_0015 | 3 | 0x5 | 0x0 | 8270 | 41350 | 0x0 | 0xe,0x1f8 | flPS2DmaInterrupt | 1773 |
| param_0030_0002 | 0x379200 | 0x0+256 0x800+256 0x1000+19 | 0x70,0x158,0x478 | flPS2AddMatrix_0016 | 3 | 0x5 | 0x0 | 0 | 0 |  |  |  |  |
| param_0031_0002 | 0x3780b0 | 0x0+256 0x800+256 0x1000+33 | 0x88,0x170,0x488 | flPS2AddMatrix_0017 | 3 | 0x5 | 0x0 | 756 | 2268 | 0x0 | 0x12,0x1f7 | flPS2DmaInterrupt | 599 |
| param_0032_0002 | 0x37b480 | 0x0+256 0x800+256 0x1000+86 | 0x80,0x1a0,0x588 | flPS2AddMatrix_0019 | 3 | 0x1 | 0x0 | 0 | 0 |  |  |  |  |
| param_0100_0006 | 0x376d20 | 0x0+150 | 0x60,0x190,0x490 | flPS2AddMatrix_000C | 0 | 0x2 | 0x0 | 0 | 0 |  |  |  |  |
| param_0500_0004 | 0x3771f0 | 0x0+256 0x800+206 | 0x48,0x1c0,0xe50 | flPS2AddMatrix_000D | 5 | 0x9 | 0x0 | 0 | 0 |  |  |  |  |

49 descriptors, 49 distinct programs; 7 executed in the trace; 0 trace images match no descriptor

Harness (`port/recomp/vu1_trace.cpp`, probe only; usage in port/recomp/README.md): with `CVS2_VU1_TRACE` the probe
replaces PS2Memory's public MSCAL/MSCNT callbacks with copies of PS2Recomp's own (ps2_runtime.cpp) that also record
each execution: inputs (MSCAL or MSCNT, start PC, TOP, ITOP, D/T bits, code image, VU1State, 16 KB data memory) and
outputs (GIF packets through the arbiter's process function, VU1State, data memory hash). `CVS2_VU1_REPLAY` runs a
recorded flip as one sequence on a fresh runtime. Three properties of the stock core a native version must keep:
- **XGKICK spans executions.** The core copies an XGKICK two cycles per qword and `finishXgkick` can run during the
  next execution, so an execution's packets can be the previous execution's kick, read from VU memory as it is at
  transfer time. Replay therefore runs a whole flip in order; the first execution is a warm-up.
- **Decoded pairs are cached per code generation.** Code written without `markVU1CodeModified()` runs stale decodes.
- **`VU1State::cycles` is the core's running cycle total**, not an input: compare state without it.
2026-11-24: flips 2050-2052 of the P68 fight (1,308 executions, 981 GIF packets) replayed with 0 differences in
packets, data memory and VU1State; recording does not change the P68 state and frame hashes.
2026-11-24 (P92): the six P68-path programs other than param_0031_0002 run as native host code
(`tools/recomp_vu1_native.py`, port/recomp/README.md "Native VU1 microprograms (P92)"). Between executions the
stock core has flushed everything (a stop runs `flushPipelines`, which also finishes an XGKICK), so a kick spans
executions only when an execution exhausts the 65,536-cycle budget; recorded fight executions take at most 2,934
cycles. Static check over all 49 descriptors: 42 translate. The 7 clippers (0007_0002, 0007_0004, 0015, 0030,
0031, 0032, 0500) store after a mid-run XGKICK or read Q inside the RSQRT latency.

## Sprite sets (flTransSS) (read from asm/nonmatchings/fpcmp; shimmed in host_ss.c, tests/test_host_ss.c)
Game callers: flMeltTrans(work, frame, pal, argb) = flmatrLoad(m, 0) + flTransSS(work+0x10, frame, m, argb, pal)
(st09, plus cptrans_sub/cptrans_shd, draw_game, body_load, demo_play00 via flMeltTrans*). `SeqSpHandle[16]` = {data copy,
cache table 0x900, 48 texture handles, 16 palette handles} (system-memory handles).
- **flCreateSSHandle(data, mode)**: first free slot; copies data[+0x14] bytes. mode != 1 returns 0 and leaks the copy
  (slot stays free). Cache table zeroed (0x240 entries), 48 textures T4 128x128 (context desc 0x14, pitch 0x40, flags 3),
  16 palettes of 16 from the BGR555 words at data + size (after the copy): A = bit15 ? 0x80 : 0. Returns slot + 1.
- **Data**: +4 char table offset, +0xC frame table offset, +0x14 size. Frame = s16 count + count x 8-byte parts
  {s16 dx, s16 dy, s16 attr, s16 char}; the position is cumulative: pos -= (dx, dy) per part. attr 0x8000 H flip,
  0x4000 V flip, bits 4..7 + pal arg (& 15) = palette. Char = {u8 flip w/8, flip h/8, W/8, H/8, lz_ext3 4bpp data}.
- **Tiles**: W >= H: W/H square tiles of H in a row, else H/W of W in a column; flip starts at pos + w - tile and steps
  back. Area W*H selects the cache: <= 0x100 16x16 slots (256 entries, 64 per texture, textures 0..3), <= 0x400 32x32
  (0xC0, textures 4..15), else 64x64 (0x80, textures 16..47). Sub-tile k sits at `tst__135[k]` * tile inside the slot
  (4x4 Morton order); the decompressed data is tile by tile, tile/2 bytes x tile rows.
- **check_cache**(table, n, key = char): entries 1..n-1 {u16 key+1, s16 age}. Hit -> age 0x18, i | 0x80000000 (no
  upload). Miss -> the lowest free index (`bgez t0` delay slot is a nop: first free entry wins), age 0x18, i (decompress into MeltBuff, lock, copy, unlock).
  Full -> 0x80000000: slot 0 drawn, nothing uploaded. **flUpdateSSSystem** ages every entry by 1 and frees it at 0.
- **Draw** (calc_vertex): per tile a 4-vertex tri strip (PRIM 0x54 strip+TME+ABE), TEX0 from set_texture (TCC=1,
  MODULATE, CLD 2), CLAMP REGION_CLAMP to the tile (u..u+tile-1), RGBAQ = (byte + 1) >> 1 per channel, Q 1,
  Z = -0.5 (m[3][2] - 1) * flPs2State+0x30 for all vertices. Corners (x, y), (x+t, y), (x, y+t), (x+t, y+t) go through
  apply_mat (row vector * m, vftoi4 x/y); the strip is dropped unless every GS X/Y < 0x10000. ST = slot texel / 128,
  arranged by attr 0x8000/0x4000; the base s/t move back by (t/128)/edge length/128 when attr XOR the matrix's own
  mirroring (from the transformed corners) has the flip bit (UV arrangement itself uses attr only).
- Host: draws the strip with port_draw_triangle (sampler with port_sampler_region for REGION_CLAMP); textures/palettes
  are written in host-native layout, so locks use mode 0. Field-mode Y halving skipped (as host_draw). A zero-length
  edge (PS2: rsqrt by 0) is not drawn.
- **flUpdateSSPalette(n, pal, ctx)** (0x122E00): 0 unless n is 1..16 with a live slot and pal 0..15; locks
  SeqSpHandle palette `pal` (mode 3), writes x = 0..15 of ctx row 0 via plGetColor (0x13BA50: direct contexts widen
  each channel `(p >> shift) & mask << (8 - bits)` to A<<24|R<<16|G<<8|B; indexed return the index) + plDrawPixel_3,
  unlocks, 1. Host: same, into the R,G,B,A host CLUT (test in test_host_ss.c).
- **Real data check** (`make spritetest`, tools/sprite_test.c; 2026-10-15): AFS02 entry 433 (`ss.py dump`) loads via
  flCreateSSHandle(data, 1) (586 frames) and animates with flUpdateSSSystem + flTransSS + flFlip. Identity matrix with
  m[3][0..1] = screen position of the frame origin, z 0, argb 0xFFFFFFFF (= 0x80 MODULATE, unchanged texels), op 0x32.
  Headless PPM dump (`PORT_HEADLESS=1 sprite_test FILE first 1 1 1 out.ppm`) vs ss.py frames/NNNN.png: frames 0, 1, 7, 50,
  100..585 pixel-identical, no stray pixels; no shim bugs found.
  2026-10-24: cache churn: all 586 frames at hold 1 for 700 vsyncs (entries age out and slots get reused), last frame
  (113) pixel-identical. Peak occupancy simulated from the frame tables is 103/255 (16x16), 85/191 (32x32), 69/127
  (64x64): real playback of one set never fills a cache, so the full -> slot 0 path is only covered by test_cache.
  Flips: all 145 frames with H/V flip parts pixel-identical. Pal arg (`sprite_test ... out.ppm PAL`): frames 0, 7, 20,
  100, 300, 585 x pal 0/3/9/15 match ss.py frame_png with palettes rotated by PAL (attr bits + pal, & 15).
  flUpdateSSPalette (`PORT_SS_PALSWAP=D,S`: palette D <- palette S of the file as ARGB8888 ctx row): matches the
  reference with pals[D] = pals[S] (frame 0 uses palette 4: D=4,S=12 changes 8452 pixels, all as expected).
  Check scripts: try/sscheck/ (cmp.py, ref.py, sim.py; gitignored scratch).
  433's palettes 7..11 and 13..15 duplicate 1..5 (attr bits + pal wrap). No shim bugs found.

## Hierarchy and motion sets (read from asm/nonmatchings/flmatmul33, flgethierarchynum, convertmodelmeshamo, plmatinit; shimmed in host_motion.c, tests/test_host_motion.c)
Game callers: AR_set_model / AR_set_effect_model (ar, asm), per model part: flGetFrame; plGetInitMotionSetSizeFromAHI +
plmalloc + plCreateInitMotionSetFromAHI fill a 0x18-byte descriptor on the stack; h = flCreateInitMotionSetHandle(&desc);
flReleaseFrame; flGetHierarchy(nodes, h); nodes += flGetHierarchyNum(h) * 0x170; flReleaseInitMotionSetHandle(h). So the
handle only lives long enough to fill the caller's node array (RootIDWork). Layouts in include/port_motion.h.
- **flCreateInitMotionSetHandle(desc)**: set = desc+8; system handle (size = set+0xC, type 3), byte copy, returns the handle.
  **flReleaseInitMotionSetHandle(h)**: flPS2ReleaseSystemMemory, 1. **flGetHierarchyNum(h)**: 0 if no buffer, else s16 set+2.
- **Set**: +2 s16 count, +0xC u32 size, records 0x40 at +0x10: +0 s16 -> node +4, +2 u16 -> +1A, +6 s16 child index -> +A,
  +8 s16 sibling index -> +8, +A s16 -> +18, f32[3] at +10 / +20 (angles) / +30 (translation) -> node +12C / +138 / +144.
- **flGetHierarchy(nodes, h)**: per node: +6 = count, +8/+A = -1, +10/+14/+1C/+120/+124 = 0, plmatInit(+60); then
  flGetHierarchyData(node, set, i): local +60 = plmatInit, plmatRotXYZ33(x, y, z) (= X then Y then Z on the rows, same as
  flmatRotXYZ33; plvecRot* use double sin/cos), row 3 = translation, fields copied as above. Links: +14 = &nodes[child],
  +10 = &nodes[sibling]. plInitPostureHierarchy(node0, identity): world +A0 = local * parent (plmatMul d = a * b), +E0 =
  plmatInvert(world), recurse into child with world and into sibling with the same parent. Returns 1. The +12C scale is
  copied but never applied (name UNVERIFIED); +4/+18/+1A meanings unknown.
- **plmatInvert(d, s)**: affine inverse for rows = scaled rotation: l_i = |row i|, d[i][j] = s[j][i] / l_j^2,
  d[3][j] = -(t . s col j / l_j) / l_j, column 3 from identity (no general 4x4 inverse).
- **AHI builders** (plahigetmodelnum, convertmodelmeshamo; also shimmed in host_motion.c): AHI = entry header +04
  (layout in port_motion.h / docs/assets.md). GetDataHeadAHI(ahi, type) = first block with that type byte;
  GetModelDataHeadAHI(ahi, i) = i-th block with a non-zero type byte (i < block count), model data at +0C.
  plAHIGetModelNum = blocks - (flags bit 31); plAHIGetTreeNum = tree block +4; plAHIGetTreeRootModel(t) = tree block
  +0C[t] (-1 out of range); plAHIGetTreeModelNum = GetTreeModelNum from the root (counts child and sibling recursively,
  global tree_model_num). plGetInitMotionSetSizeFromAHI(t) = 0 if t >= trees, else n * 0x40 + 0x10.
  plCreateInitMotionSetFromAHI(desc, buf, ahi, t): 0 if out of range; set +C size, +2 n, +4 0x10, +8 0; records' vec4s
  zeroed, then per model root+i: +0 = AHI +00, +2 = +44, +6/+8 = child/sibling - root (unless -1), +A = +40 (mesh),
  vec4 copies of +10/+20/+30; desc[0..3] = set header words, desc+8 = buf; 1. This assumes each tree's models are
  contiguous from its root (true on every file below).
- Host: nodes keep the 0x170 stride (the callers step by it). Links +10/+14 are 32 bits: pointers on a 32-bit host,
  byte offset from nodes[0] + 1 on a 64-bit host (`port_hier_link`). A missing buffer returns 1 without writing
  (PS2 reads NULL). count <= 0: the PS2 still poses node 0, the host skips it.
- **Real data check** (`make motiontest [ENTRIES="233 245"]`, tools/motion_test.c + tools/motion_ref.py; 2026-10-24):
  motion_test does AR_set_model's loop (size, build, handle, flGetHierarchy, step by HierarchyNum, release) on a raw
  AFS02 entry; motion_ref.py parses the AHI itself, poses it independently (rotation rows from plvecRotX/Y/Z, X then Y
  then Z) and compares. All 42 AHI entries in 173..297 / 491..511 (odd) pass: node total = plAHIGetModelNum, id/mesh/
  links per node, world within 4e-7 relative, world * inv = I; format invariants hold (trees contiguous and cover every
  model once, AHI +04 = chain parent). Coverage: 1-level trees only (max depth 1), 186 rotated nodes incl. 38 with
  all three axes and 10 rotated children. The other 31 odd entries in that range are not AHI-headed (header +04 is
  not an in-file offset; not investigated). Not checked: that the pose looks right on screen (the reference shares the
  asm reading of the rotation order and signs), the mesh -> clay pairing in AR_set_model, and motions after the bind pose.

## Audio (host_snd.c, port_snd.h; `make sndtest [SND=n SECS=s]`, PORT_HEADLESS=1 = offline check)
Sound is game-side sd*N (asm, sceusbkbsetreadmode TU, 0x3045B0..0x304B2C) over ADXT (CRI) for BGM and tmsndRequest (Tamsoft, IOP) for SE/voice.
- sdStreamStartN 0x3046E0 (n): ADXT_Pause/Stop(adxt), ADXT_StartAfs(adxt, 0, adx_tbl[n]) (adx_tbl 0x3B4170: n for 0..37), sdStrVolumeSetN(0x7F). sdStreamStopN 0x304810, sdStreamPauseN -> ADXT_Pause. sdStrVolumeSetN 0x304980: ADXT_SetOutVol(adxt, ADX_VolumeTbl[v&0x7F]) (0x3B4280, 0.1 dB; host approximates -3*(127-v)). sdRequestN 0x304660 -> tmsndRequest(slot, id) (id remap for slots 3/4, +4 when id >= 0x80). sdInitN loads packs 0x10000/1 into slots 1/5. Adx_init: ADXT_Init, EntryErrFunc, Create, SetAutoRcvr, adxLoadPT.
- Shimmed: ADXT_Init/Create/StartAfs/Stop/Pause/SetOutVol/GetStat/SetOutputMono/SetAutoRcvr/EntryErrFunc, ps2CriadxInit, ADXPS2_ExecVint, sdStreamStart/Stop/PauseN, sdStrVolumeSetN. Streams decode whole on StartAfs (ADX type 3, v3 loop block at 0x18, end inclusive); mixer 48 voices, 48 kHz stereo, SDL2 callback.
- SE (host_snd.c): tmsndPackLoad/Free/Request/AllStop + sdInitN (AFS01 0/1 -> slots 1/5 via `port_snd_pack_load_afs`), sdRequestN (asm remap: slots 3/4 id >= 0x38 -> id+1, slot 1 id >= 0x80 -> slot 5), sdRequestEnable/DisableN, sdAllSeOffN. Request -> record -> seq -> tone -> VAG decode per docs/assets.md "Sound pack"; pan via SND_PanTbl (0x3B4480) from the ELF; mixer voices now carry linear pan, start delay and a frame limit (`port_snd_play_ex`).
- Stream fades: sdStreamFadeIn/OutN + sdSoundServerN (= _sdStreamFadeCtrl per the asm: volf += fade, clamp to [0, max], SetOutVol on u8 change). ADX_VolumeTbl (0x3B4280) is read from the ELF at runtime (`port_elf_read`: $PORT_ELF, else $PORT_DISC_DIR/../SLUS_202.46); the -3*(127-v) fallback only without the ELF. Nothing from the ELF is copied into the repo.
- `make setest [SE=code:id]` (default 0x10:0): sdInitN + one request; headless checks a voice started and the output is not silent. sndtest headless also checks a 30-frame fade-out reaches silence.
- Voice loads (host_snd.c): sdPl/St/Demo/Sel/Cont/OpenVoiceLoadN per the asm: free slots 4/3 (St also 2; so St must run before Pl), load game file 0x10000+n = AFS01 entry n. Pl: slot 3 = 0x10002 + player_work+0x1, slot 4 = 0x10002 + player_work+0x5D1 (char ids, s8); St: slot 2 = Load_stage_tbl[stage_type]; Sel/Cont/Open: slot 3 = tbl[12]/[13]/[14]; Demo(n): slot 3 = tbl[15+n]. Load_stage_tbl (0x3B4230, 20 u32 = 0x10032..0x10042) read from the ELF; char ids and stage_type come from `port_snd_set_voice_ctx(p1, p2, stage)` until the port has player_work. `VC=p1:p2:stage make setest SE=0x30:0` tests it (0x30/0x40 voices play).
- TSNDDRV.IRX (IOP, read 2026-10-24; offsets are .text offsets, file offset = +0xB0; rabbitizer, relocs unresolved): Tamsoft seq -> MIDI messages for Sony modmidi/modhsyn/modmsin (imports; `modmsin` 7 = 0x5514 is the message put). Tick: hard timer AllocHardTimer(sysclock, 32, 1) + SetTimerHandler compare 0x25800 (0x1FEC..0x2030) = 36.864 MHz / 153600 = **240 Hz**; handler 0x20F8 wakes the thread, which runs 0x22FC once per wake (all slots x 16 tracks -> walker 0x4C6C). Dispatchers 0x36C0 (RPC cmds 0x40..0x4E, table 0x5CD8) and 0x3F90 (cmds 4..0x10, table 0x5D18) are RPC, not seq.
  - Walker 0x4C6C (track = 0x7280 + slot*0x140 + t*0x14: +0 flags (1 on, 2 new, 0x20/0x40/0x80 vol/pan/pitch changed), +1 prio, +2 wait, +4 id, +5 group, +6 vol, +7 pan, +8 u16 pitch (0x2000), +A seq vol, +B seq pan, +C bend, +E u16 age, +10 seq ptr): wait counter +2 counts down; byte < 0x80 = delta: `b0 b1` (b1 < 0x80) -> b0 + b1<<7, lone b0 -> 4*b0 + 3 (0x4D3C). Note 0x80..0xDF (0x4DC4): optional byte with bit 7 (& 0x7F into the message), then velocity; message `{FD, 10, ch, (k & 0x7F) + 0xC, x, vel, 0}` (0x4E08: **key = k+12 confirmed**); vel 0 = off. Table 0x5D50 for E0..EA: E0 v -> CC7 = v * track vol / 127 (clamp 0x7F); E1 p -> CC10 = track pan - 0x40 + p (clamp 0..0x7F); E2 program; E3 lo hi -> bend (lo | hi<<7) + track pitch - 0x2000; E4 CC11; E5 CC123; E6 CC120; E7 CC1; E8 CC2; E9 CC64; EA CC84; EC-EE extended notes; F8 lo hi = jump to Tseq base + u16 (loop); F9/FA/FB RPN/NRPN data; FD CC91; FE b = set track prio; FF = CC120 + end. Data (all AFS01 packs): only E0/E1/E2/notes/2-byte deltas/FF, plus F8 in 26 seqs (endless empty loops: the host keeps the track alive).
  - Track start 0x4314 (from the command parser 0x2B78; defaults vol 0x7F, pan 0x40, pitch 0x2000): prio = Tseq entry >> 24 (0x0A x 2365, 0 x 1256, 0x0F x 287, 8 x 10); if the group byte has bit 7 (EE: rec[0xE] != 0xFF) stop tracks of the slot with the same group (+5); free track scanning 15 -> 0, else steal the track with the highest age (+E, ticks, saturating; ties: highest index) among those with prio <= max(new - 1, 0), else drop. 0x46E0 = SdrSeChg target: tracks with id/group set +6/+7/+8 when >= 0 (flags 0x20/0x40/0x80 -> walker resends CC7/CC10/bend).
  - Pitch: Smpl +0x0B = base note, +0x0A fine; base == played key and fine 0 in all 2,038 tones of all packs, so SEs play at the VAG rate (host still applies 2^((key-base)/12) if they ever differ).
- SE tracks in host_snd.c follow the above (16 per slot, exclusive groups, prio stealing with a request serial as age). tmsndVolChg / tmsndPanChg (asm, SdrSeChg per chained record with group rec[0xE] + prio*20) update track vol/pan of live voices; tmsndPortVol(port, v) (asm: SdrPortMasterVol(port, v*2)) = linear per-slot gain v/127 (UNVERIFIED scale). sdVolumeSetN(port, vol, n) + _sdFadeCtrl(1..4) per the asm: spw[n] {+8 step, +0xC vol, +0x10 cur, +0x11 max}; only sdVolumeSetN writes them (step 0), so SE fades never move in the game. sdSoundServerN does nothing while CS_Pause_Work != 0 (`port_snd_set_cs_pause`). setest headless also checks 20 requests of 1:0 (<= 16 tracks; exclusive -> 1) and VolChg 0 / 0x7F.
- MODHSYN.IRX (Sony SPU2 synth, read 2026-10-24; .text offsets, file +0xB0; libsd calls go through logging wrappers 0x9A28.., 0x9A58 = sceSdSetParam): voice struct +0x60 channel, +0x64 prog, +0x68 tone, +0x6C Smpl. Note-on 0x3A14: +0x16 = prog[6] * tone[0x10] * smpl[0x10] * velcurve(vel +0x48) >> 14, times a key/velocity crossfade 0x4A94 (1.0 = 0x10000, >> 16); 0x4678: +0x18 = chan CC7 (+0x2B) * CC11-or-override (+0x54 = chan +0x2C unless voice +0x55 != 0xFF) * +0x16 >> 14, where the channel stores CC7/CC11 as v*128/127 (0x8D8/0x934; reset 0xF90 sets CC7 127, CC10 64, CC11 127). Output 0x4478: g = +0x18 * port master (*(+0x5C) u16, SdrPortMasterVol = tmsndPortVol v*2) >> 8, times (0x4000 + LFO depth * LFO) >> 14 (LFO off = 1); VOLL/VOLR = pan gain (+0x4C/+0x4D, 0..128) * g >> 7, clamped 0x3FFF, phase-inverted when +0x53 == 0. Pan 0x486C/0x4940: p = prog[7] + tone[0x11] + smpl[0xD] - 0x80 (+ key follow terms at 0x3C54, 0 in the data), then CC10 offset clamped +-63; p > 0: L = (63-p)*128/63, R = 128; p < 0 mirrored: linear law, unity both sides at centre (= the host voice_pan). So gain = CC7 * CC11 * prog vol * tone vol * Smpl vol * vel / 127^6 (CC11 never sent: 1) * port v/128. Port fix: Smpl vol (+0x10 = 100 in 1,980 of 1,982 Smpl, 80 in 2) was missing (SEs were ~2 dB loud) and Smpl pan +0xD (always 0x40) added. Velocity curves 0x8CE4.. (table 0xB448: linear, 128-v, v^2/127, ...); which one a Smpl uses (voice +0x4A) was not traced: taken as linear (UNVERIFIED). ADSR: Smpl +0x12/+0x14 = SPU ADSR1/2, 0x80FF/0x5FC0 in all but 1-8 Smpl (instant attack, sustain level max, no decay, instant release = a gate); the host ignores ADSR.
- F8 (TSNDDRV 0x516C) jumps to Tseq base + u16. All 26 F8 seqs jump onto the `7F 7F` delta right before the F8 (a 16383-tick empty loop), so the track and any note still on never end; the host marks such tracks `hold` (alive until stopped/stolen/group-replaced); a loop body with events would be played once with a warning (not in the data).
- sdVolumeSet2N(code, id, vol) / sdPanSetN(code, id, pan, prio) (asm): sdRequestN's code -> (slot, id) remap (disable_request, id <= 0xA0, slots 3/4 skip 0x38, slot 1 id >= 0x80 -> slot 5), then tmsndVolChg(slot, id, vol & 0xFF, 0) / tmsndPanChg(slot, id, pan, prio). Host mixer: 48 voices (SPU2 2 x 24). `setest` checks priority stealing (slot 1: 17 x id 32 prio 8 -> 16 tracks, id 48 prio 0xA steals, 0xA does not steal 0xA) and that the F8 seq 69 stays live.
- Not done: sdPortSoundOffN, the velocity curve selector, ADSR for the few non-gate Smpl, LFO. Checked by ear 2026-10-24: SE 0x10:0 and voice 0x30:0 (VC=1:5:2) sound right, re-checked after the Smpl vol fix (0x30:0).
