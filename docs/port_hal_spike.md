# Renderer HAL and desktop backend spike (P23)

> The recomp (port/recomp/, tools/recomp_*.py, PS2Recomp) was removed in P202 (2026-12-06). Paths to it below are history; its files are in commit 0069085d (`git show 0069085d:port/recomp/README.md`).

## Decision
**SDL3 GPU** (`port/shims/host_gpu_sdl3.c`) is the desktop backend: Metal on macOS, Vulkan on Linux, D3D12 on
Windows (Windows UNVERIFIED, not run). SDL3 also stays for window, input and audio. bgfx and OpenGL 4.1 were
built and measured on the same frame and are not adopted (numbers below). The OpenGL and bgfx backends stay in the
tree only as spike code behind `make -C port halreplay`; nothing else links them.

## Interface (port/include/port_hal.h, "GPU backend interface")
A backend implements `PortHalGpu`: `create(PortHalTargetDesc)`, `texture_create/update/destroy` (RGBA8 in the GS
alpha range, CLUT already expanded), `begin_frame(clear)`, `draw(PortHalBatch)`, `end_frame(readback)`.
A batch is screen-space sprites (2 vertices) or triangles (3) in virtual 640x448 pixels plus `PortHalState`: texture,
TFX/TCC, filter, clamp, blend as the GS equation `(A - B) * C + D` (A/B/D in Cs/Cd/0, C in As/Ad/FIX), alpha test
(ATST/AREF/AFAIL), Z test/write, colour mask, scissor. No flib struct, GS register or backend handle crosses it.
`render_scale` sizes the render target only, so coordinates never change with resolution.
Shared code (`port/shims/host_hal_batch.c`): GS ALPHA/TEST/CLAMP decoders and a submitter that merges consecutive
primitives with equal state into one `draw` (title frame: 581 primitives -> 9 draw calls).

Mapping of the flib draw entry points (FLIB.md "Draw path"): flps0F00 -> textured sprite, flps0D00 -> flat sprite,
flps0600 / flExecuteClay -> textured triangles, flClear -> `begin_frame(clear)`, flFlip -> `end_frame`,
flCreateTexture* / flReloadTexture / palette updates -> `texture_create/update` (front end expands CLUTs),
flSetRenderState ALPHA/TEST/Z codes -> `PortHalState`. Image transfers into the frame (movie frames) -> a texture
drawn as one opaque sprite. The front end is P60 (below).

The older `PortHalRenderer` table (2026-11-08) stays for the software path and tests.

## flib front end (P60)
`PORT_GPU=1` sends every native draw through the HAL. The branch is in the two CPU rasterisers in
`port/shims/host_draw.c`, `sprite()` and `port_draw_triangle_x()`, which every flib path already funnels into
(flps0F00, flps0D00, flps0600, sprite sets via host_ss.c, clay via host_clay.c), so the batches are built from the
same globals the CPU pipeline reads: ALPHA from flSystemRenderOperation (or the context-2 register), TEST from
port_gs_test, linear filter from operation bit 0x10000, REPEAT or REGION_CLAMP (only the region is uploaded),
Z / flPs2State+0x30, fog bytes + flFogColor. flClear and flFlip in host_render.c go to `port/shims/host_gpu_front.c`
(frame lifecycle, clears as full-screen sprites, a 1,024-entry texture cache keyed by a hash of the source bytes
and CLUT, computed on every bind because the sprite-set cache rewrites the same memory within a frame).
`PortHalState.rules = 0` selects the native path's sampling (Gouraud colour truncated as of P83, texel floor(uv * size)); the GS
capture replay uses 1.

Environment: `PORT_GPU=1` on; `PORT_HEADLESS=1` offscreen; `PORT_GPU_READBACK=1` (implied by headless) makes
`port_framebuffer()` coherent: reading it finishes the queued GPU work and reads the target back, and the next draw
re-uploads it, so CPU pixel access and the unit tests see every draw; `PORT_GPU_SCALE=s` renders at s x (readback
only at 1); `PORT_GPU_STATS=1` prints texture-cache hits every 60 frames.

Result (2026-11-09, macOS Metal): `make -C port gputest` draws sprite-set 433 frames 0, 90, 300 and 585 headless on
both paths: byte-identical. A 586-frame windowed run (10.2 s, vsync-bound) gave a last frame identical to the CPU
render; texture cache full at 1,024 with about 55 % hits. Unit tests under `PORT_GPU=1 PORT_HEADLESS=1`, every
pixel read compared with the CPU run: test_host_clay no colour difference; test_host_gfx two (one blend rounding
step, 0x7F vs 0x80, and pixel (331,331) on a triangle's diagonal edge that the CPU edge rule includes and the GPU
top-left rule does not); the remaining CHECK failures there and in test_host_ss read frame alpha 0xFF written by
the CPU flClear fill, which the GPU target stores as a / 128 capped at 1.0 and reads back as 0x80. That cap keeps
C = Ad blends right for alpha <= 0x80; frame alpha above 0x80 (e.g. after a clear with alpha 0xFF) is the one
known divergence (UNVERIFIED in game). Those unit tests stay CPU-only; `make -C port test` runs them on the CPU path.

Known limits: the shims use SDL3 only since P62 (pad, audio, window, GPU; no SDL2 link). Pixels written by CPU code are only seen by
the GPU in readback mode. Not run: the full game boot (the native slice has no title loop yet), Linux/Windows for
this path.

## Mixed CPU/HAL writes (P69, 2026-11-23)

`port_framebuffer()` now marks the CPU buffer for upload even when no HAL
frame has been queued. Previously a CPU pixel written before the first HAL
draw was lost: `port_gpu_sync()` returned because there was nothing to read
back, and the next draw started from the empty GPU target. The
`gpumixedtest` regression fails before this correction and passes after it.
It writes `(10,20,40,64)` before the first HAL draw and `(10,40,64,64)`
after a readback, then verifies both values survive subsequent nonoverlapping
GPU sprites. It also checks a clear of RGB `(17,34,51)` reads back with
the correct RGB and the known HAL alpha cap `0x80`.

`make -C port test`, `gputest` (four byte-identical CPU/HAL sprite frames),
and two independent 60-flip CPU/HAL `titlegputest` runs passed. All 60 raw
frames in each mode matched across the two runs. At native frame 57, CPU
SHA-256 remained `3cfe302bc87d99919a3ec7b464ea3f5c7f718e1b997f64c4ec68e4374215fbf9`,
HAL remained `940a25a4522882c32f454e00810b4c752eb74d3c57d231f72ecee7d33483747c`;
aligned displayed-reference RGB-different counts remain CPU 267,101, HAL
269,013 and CPU/HAL 164,764. The unchanged title capture indicates this
mixed-frame boundary is not reached there. The older P74 frame-00 clear
capture retained exact RGB but had CPU alpha `0xFF` versus HAL readback
`0x80` at all 286,720 pixels, before the P69 pre-draw upload fix. That
high-alpha storage and subsequent `Ad` blending remain unsupported by the
RGBA8 UNORM HAL path, as measured in P80. P69 remains in progress.

### Clear-only alpha readback (P69 follow-up, 2026-11-23)

In readback mode, an unchanged CPU framebuffer is no longer re-uploaded after
inspection: the front end hashes the last readback and uploads only if CPU
bytes changed. When a full clear is the last GPU draw, readback restores the
CPU framebuffer's `0xFF` alpha byte while leaving the GPU target's GS `0x80`
alpha intact. The mixed-frame regression first failed with the new `0xFF`
expectation; after the fix, all 286,720 pixels matched clear RGBA
`(17,34,51,255)` on the first readback and after a later flip with no CPU
edits. The earlier pre-draw and post-readback CPU write checks still pass.

`make -C port test`, `gputest`, and two independent 60-flip CPU/HAL title
fixtures passed. Every raw frame matched across the two runs, and all 60 HAL
frames were byte-identical to the preceding P69 fixture. At frame 57 the
CPU and HAL SHA-256 hashes remain respectively
`3cfe302bc87d99919a3ec7b464ea3f5c7f718e1b997f64c4ec68e4374215fbf9`
and `940a25a4522882c32f454e00810b4c752eb74d3c57d231f72ecee7d33483747c`;
aligned RGB-different counts remain CPU 267,101, HAL 269,013, CPU/HAL
164,764. A recheck of the previous P69 fixtures found that frame 00 already
had matching CPU/HAL alpha at all 286,720 pixels after the pre-draw upload
fix; the older P74 frame-00 alpha result above is historical.

The clear-only correction does not cover alpha after later draws: their
coverage is not tracked in the CPU framebuffer, and the GPU target still
caps `Ad` blend factors above `0x80`. Those P80/P69 modes remain unsupported;
the mixed high-alpha capture below completes the P69 boundary measurement.

### Mixed high-alpha bound (P69 follow-up, 2026-11-23)

A controlled 640×448 flib frame clears to RGB `(40,80,120)`, then CPU-writes
a 32×32 block of that colour with destination alpha `0xC0`. A flat sprite
over the block uses source RGB `(180,40,20)`, alpha `0x80`, and `ALPHA=0x54`
(`(Cs-Cd)*Ad/128+Cd`). The CPU path gives `(250,20,0,128)` in all 1,024
drawn pixels and keeps `(40,80,120,255)` elsewhere. SDL3 Metal gives
`(180,40,20,128)` in the block and `(40,80,120,128)` elsewhere. Thus the
mixed frame has exactly 1,024 RGB-different pixels (maximum channel delta
70) and 285,696 alpha-only differences. This confirms the remaining mode
is the destination-alpha factor and stored-alpha cap, rather than a lost
CPU write or a clear RGB error.

`gpumixedtest` now treats those counts and maximum delta as upper bounds,
so a future improvement can reduce them without weakening the regression.
Two independent HAL raw captures were byte-identical (SHA-256
`8edd6f9adfb24c2442728690b39c1a95fe2496901404c561dda59ad0b914787a`);
the CPU raw hash was
`b99e08dd17af002409c2adf8f4c61b571fdf561b8f0f56965bb639acaffb15a8`.
The one-off generator and raw frames are ignored under `try/scratch/p69/`.
The native title's two deterministic 60-flip fixtures from the clear-only
check remain the unmodified game-driven baseline. High-alpha `Ad` blending
after a mixed CPU write remains an explicit unsupported mode.

### Native title mixed-write capture (P69, 2026-11-23)

`PORT_TITLE_MIXED_ALPHA=1` opts the 60-flip title fixture into one controlled
mixed operation after the game-driven draw at frame 57: read back the frame,
CPU-write a 32×32 block with alpha `0xC0`, then draw the same `ALPHA=0x54`
sprite. The option is off for normal title runs and restores the previous
render operation afterward. Two independent CPU/HAL fixture pairs produced
60 byte-identical raw frames per mode across runs. The frame-57 SHA-256
hashes are CPU
`3a15a96686c14f1db106cea913a11c697f72b5f5667f27370f658d97d4477cac`
and HAL
`aeaeabac170979a45aa02a5162776f238ba0748d2fd9e264c007c116e0e0848c`.
Only frame 57 changes from the ordinary title fixtures, by exactly 1,024
RGB pixels in each mode. Every pixel in that block has the controlled CPU
`(250,20,0,128)` or HAL `(180,40,20,128)` value. Against each other, the
mixed frame has 164,898 RGB-different and 35,644 alpha-different pixels;
the ordinary frame had 164,764 and 35,751 respectively. Against displayed
guest flip 760, RGB-different pixels are CPU 267,117 and HAL 269,013,
versus 267,101 and 269,013 ordinarily. This is a bounded, reproducible
unsupported `Ad>0x80` mode on the actual native title frame. The controlled
`gpumixedtest` guards its 1,024 RGB and 285,696 alpha-only maximum boundary;
the title fixtures guard deterministic game state and output.
P69's mixed-frame acceptance is met with that measured unsupported mode;
the HAL does not claim GS parity for destination alpha above `0x80`.

## Native title HAL capture (P74, 2026-11-21)

`PORT_TITLE_ENTRY=../try/scratch/p70/title_a.txt make -C port titlegputest` runs the
same 60-flip title entry through the CPU and headless SDL3 Metal paths, twice per
path. `TITLE_GPU_OUT` selects an ignored output directory; the target writes 60
PNG and raw RGBA frames per path and logs a pixel comparison for each flip. It
fails if `PORT_GPU=1` cannot start the HAL. The title_b capture gave identical
frame hashes and difference counts. Both HAL passes were byte-identical: frame
00 `c190bb0fcfc02325`, frame 01 `691f19c0541c3a8b`, frame 59
`9c18221aa570342f`. Frames after initialization contain nonblank RGB pixels.

CPU versus HAL differences remain substantial. Frame 00 RGB is identical; all
286,720 pixels differ only in alpha (CPU clear 0xFF, HAL clear 0x80, the known P60
target cap). For frames 01–59, 161,661–162,119 pixels per frame differ in RGB;
frame 01 has 161,936 RGB differences and 34 alpha-only differences. In frame 01,
123,416 pixels differ by 33–127 in at least one RGB channel, 31,773 by 1–2,
and 1,424 disagree on zero versus nonzero RGB. Frequent CPU alpha 0xFF versus
HAL 0x80 pixels coincide with the large colour differences. Whether the GS
reference favours either result is UNVERIFIED; P75 compares the same-state
recomp output. The title fixture's camera projection and PMD material pairing
are also UNVERIFIED (P73).

## P80 high-alpha boundary (2026-11-22)

The SDL3 HAL does **not support source or target alpha above `0x80` when that
alpha participates in a GS blend**. The CPU raster's `put()` uses the same
integer GS equation as `gs_raster.cpp`: `((A-B)*C >> 7)+D`, with the full 8-bit
`As` or `Ad`, then writes `As` to frame alpha. The HAL shader outputs
`min(As/128, 1)` to an RGBA8 UNORM target so fixed-function `SRC_ALPHA` and
`DST_ALPHA` implement the GS scale through `0x80`. Both factors saturate at
`0x80`; readback therefore cannot recover alpha above `0x80`. A correct HAL
high-alpha path needs a separate full-range alpha target and blend calculation,
or an equivalent integer pixel pipeline. Merely changing readback would leave
the RGB blend wrong.

Controlled 18-draw, 640x448 replay used a base colour `(40,80,120)` and source
`(180,40,20)`, each with `As,Ad` in `{0x80,0xC0,0xFF}`. Nine draws used
`ALPHA=0x44` (`C=As`); nine used `0x54` (`C=Ad`). The POST reference was
calculated by the exact integer expression in `gs_raster.cpp:627-647` and
`host_draw.c:put`; this was a controlled equation reference, not a guest GS
capture. With `0x80` as the selected factor, HAL and reference RGB both read
`(180,40,20)`. With `0xC0`, reference RGB was `(250,20,0)` and HAL stayed
`(180,40,20)`; with `0xFF`, reference was `(255,0,0)` and HAL again stayed
`(180,40,20)`. All 3,072 changed interior pixels (12 high-factor cases times
256 pixels) differed by more than 8. The 6 `0x80`-factor cases matched RGB,
including cases where the *other* alpha was above `0x80`. This identifies the
CPU equation as the matching renderer for these controlled cases. The PNG
export forces display alpha opaque, so the comparison used RGB; the HAL's
`end_frame` conversion independently documents its alpha cap. The one-off
capture generator and PNG sample reader are under ignored `try/scratch/p80/`.

The current title entry after P82 was remeasured with independent `title_a` and
`title_b` 60-flip CPU/HAL fixtures. Both runs gave CPU frame-58 SHA-256
`829126d3e14e929b177c3577a99481d5dd6c5da4008a9581799530946b775870`
and HAL `1b7e29e7f3ae028772ee059ddfe6b0da6e927d874f25c1da5c9a0e2b2e7af74b`.
Frame 58 CPU/HAL differs in RGB at 158,460/286,720 pixels (4,445 more differ
only in alpha); frames 00-02 match in the fixture's comparison, and frame 03
first differs at 34,072 RGB pixels. Against the same-state recomp
`try/scratch/p75/later_760.rgba`, native CPU differs at 271,015 RGB pixels and
native HAL at 270,822. The smaller HAL count is not evidence of better pixel
rules: the native scene still has composition and GS raster gaps (P83), and
individual title pixels were not attributed to this high-alpha mode. P74's
earlier counts describe the older pre-P82 renderer and fixture.
At frame 58, 9,336 CPU pixels have alpha above `0x80`; 5,363 of those also
have an RGB CPU/HAL difference. The other 153,097 RGB differences do not have
high CPU *output* alpha, so high-alpha storage alone does not explain the
title diff (an earlier high-alpha destination can still affect later RGB).

Verification: `make -C port halreplay`, `make -C port test`, `make -C port
gputest`, two `titlegputest` invocations. Both 60-flip outputs and the
controlled capture remain ignored; no disc-derived asset was changed.

## P83 first pixel-rule milestone (2026-11-22)

At aligned flip 760, the title CPU triangle path rounded interpolated vertex
RGBA, while the GS reference raster (`gs_raster.cpp:946-953`) truncates it.
A controlled untextured triangle with vertex red values 0, 8, 0 gives red
0.75 at pixel (1,1): the previous CPU output was 1, the GS rule gives 0.
The new `test_host_gfx` case failed before the correction and passed after.
The CPU path now truncates and derives its third barycentric weight as
`1-w0-w1`, as the GS raster does; the SDL3 HAL fragment colour bias is 0.01
for both native and GS rule sets. `test_host_clay`'s green material sample
accordingly becomes 0xFE instead of 0xFF.

Two independent 60-flip title CPU/HAL fixtures produced identical frame-58
hashes per path: CPU `5323ec307b8d8c7648dd6e43336f617f74fc9d0bec1750dfa6498c1a370f162c`
and HAL `3fd147cb0fa9067c3cc501d2d1f201194070b074ca7b8e3a819147266735380d`.
Against `try/scratch/p75/later_760.rgba`, the native CPU RGB difference is
269,349/286,720 (P82/P80 baseline 271,015), HAL 270,717 (baseline 270,822),
and CPU/HAL 165,118 (baseline 158,460). The independent runs matched hashes;
the full hashes and captures are under ignored `try/scratch/p83/final_{a,b}/`.
The title still differs heavily in logo shadow and stone lighting. The
individual residual pixels have not yet been assigned to specific GS draw,
sampling, or blend rules. `make -C port test` and `gputest` passed.

### Flip-760 draw-stream attribution

The synchronized `sync_760.gscap` has 3,136 draws: 1,567 to field base 0,
then 1,569 to base 70. Its stored POST for base 0 is black, so it cannot be
used as this frame's reference; the continued recomp's
`try/scratch/p75/later_760.rgba` is the displayed reference. A Metal replay
of the **base-0 draws only**, with the captured BASE, visually reproduces the
guest title. Compared with the odd rows of the 640x448 displayed reference,
5,120/143,360 replay pixels differ by more than 8 RGB levels; the native CPU
frame differs there at 39,103 pixels, and replay versus native at 36,353.
The even rows are a poorer field alignment (15,261 replay/reference pixels
over 8). These counts identify a large native draw-stream component; they do
not isolate every remaining pixel-rule difference.

A scratch-only native frame-58 triangle trace (coordinates divided by two in
Y to compare with the 224-line guest field) and the guest base-0 draw list
show candidate material/texture correspondences. Nearest-centroid matching is
not one-to-one, so offsets below are diagnostic rather than exact vertex
matches. Native material 16 and guest TEXR 2 each have 568 draws; 475 native
centroids lie within 2 field pixels of a TEXR-2 centroid (median offset
`+0.76,+0.12`). Material 3 and TEXR 6 each have 63 draws, all within 2
pixels. In contrast, material 17 has 390 draws versus TEXR 3's 372 (median
offset `+3.90,+0.32`); material 19 has 129 versus TEXR 4's 99 (median
`+6.53,+0.73`); material 0 has 49 versus TEXR 1's 51 (median
`+12.56,-8.08`). Of those groups, material 19/TEXR 4 is entirely outside
the field in both paths. A scratch run that omitted triangles wholly outside
one viewport side changed no frame-58 pixels. Material 17's visible subset
has 56 native versus 55 guest triangles with a 3.37-pixel median nearest
centroid distance; material 0 has 29 versus 30 and a 14.36-pixel median.
These are draw-stream differences, but their pixel contribution remains
unquantified. Native tracing, capture inspection, and field comparison
scripts/results remain under ignored `try/scratch/p83/`; source assets were
not changed. The guest capture still needs a valid per-field POST to measure
the remaining replay pixel errors directly.

The oversized dark logo plate had a more direct cause. At native frame 58,
material 2's eight triangles overwrite representative plate pixels after the
logo draws. They pair with guest draws 1479–1486 at base 0: each triangle's
three projected vertices differ by under 0.1 field pixel, the normalized
ST/Q coordinates agree, and the entire 256x256 decoded TEXR-5 texture is
byte-identical to native PTX picture 5 after CLUT alpha conversion. Native
vertex RGB is `(23,23,23)` versus guest `(21,21,21)`, a small separate
difference. The decisive state mismatch is guest `ALPHA=0x80_00000029`
(`Cd+Cs`, additive) with `TEST=0x5000F`; native material 2 had used the
ordinary `0x44` alpha blend. Native material 9's two triangles match the
preceding guest draws 1477–1478 (under 0.1 field pixel, identical vertex
RGB) and use the same additive state. These ten are the only base-0 draws
with that ALPHA state. The title slice now routes both materials through the
captured context-2 state. In controlled scratch runs the dark plate
disappeared; the tracked path then passed two independent deterministic
60-flip CPU/HAL fixtures. At aligned flip 760, reference versus CPU RGB
pixels differing fell 269,349 → 267,954, while mean absolute RGB error fell
from `(20.516,17.579,12.937)` to `(7.895,7.147,4.925)` and the 128–255
delta bucket from 18,267 to 1,995. Reference versus HAL fell 270,717 →
269,397 RGB pixels, with mean absolute error `(7.782,7.121,5.143)` and
1,945 pixels in the 128–255 bucket. CPU/HAL differs at 164,983 pixels.
Both fixture pairs yielded CPU frame-58 SHA-256
`6e6d92ff98e6829f93676489a3fd4e2feecee4a15a732322ce171a1e9c53862b`
and HAL `fff329161ce60212e635feed8a1b33d64dea859cdc543a86ef038b009dc7e697`.
After the correction, guest base-0 replay versus native odd rows differs at
20,312 pixels by more than 8 RGB levels (previously 36,353). A scratch-only
experiment replacing native edge coverage with the GS barycentric epsilon
raised the aligned CPU RGB-different count to 268,103 and failed the clay
renderer test, so it was not retained. The remaining 267,954 CPU and 269,397
HAL RGB-different pixels are still unattributed to specific draw or pixel
rules; P83 remains in progress.

### Frame-offset check (2026-11-22)

A sweep of the same deterministic 60-frame CPU fixture against the displayed
flip-760 reference found a lower whole-image mean absolute RGB error at native
frame 55 (5.570) than at the previously compared frame 58 (6.656). The
RGB-different counts are 265,471 and 267,954 respectively. This does not
establish frame 55 as the same guest state. A scratch-only triangle trace at
frame 55, compared with the captured base-0 draws by nearest material/texture
centroid, makes the 568 stone material-16/TEXR-2 draws align *worse*: 187
native centroids lie within 2 field pixels at frame 55, versus 475 at frame
58. Their median offset changes from (+0.76,+0.12) to (-1.12,-0.06) field
pixels. The 63 material-3/TEXR-6 logo draws stay within 2 pixels in both
frames. Thus whole-image error alone is not a reliable alignment criterion
for the moving title. This provisional frame-58 conclusion was superseded by
the frame-57 draw-state check below. The trace and comparison script are
ignored scratch under `try/scratch/p83/`.

### Frame-57 same-state correction

A scratch-only frame-57 native trace resolves the offset. All 568 native
material-16 stone centroids are within 2 field pixels of guest TEXR-2
centroids, versus 475 at native frame 58 and 187 at frame 55. The first stone
triangle's native vertices, halving Y for the 224-line guest field, are
`(72.661,95.815), (92.058,89.308), (71.859,79.751)`; guest draw 53
has `(72.625,95.813), (92.000,89.250), (71.813,79.750)`.
Fade-sensitive colors also match: native materials 0, 1 and 2 at frame 57
emit respectively `(127,91,44,127)`, `(128,128,128,8)`, and
`(21,21,21,128)`, identical to their guest texture groups. Frame 58
instead emits blue 42, alpha 6, and RGB 23 for those groups. The 63
material-3 logo draws are geometrically stable at both frames, explaining
why they did not distinguish the offset. Frame 57 is the supported
same-state native frame for captured guest flip 760.

Against displayed `try/scratch/p75/later_760.rgba` at native frame 57,
RGB-different pixels are CPU **267,101/286,720**, HAL **269,013/286,720**,
and CPU/HAL **164,764/286,720**. Mean absolute RGB error is
`(7.334,6.724,4.542)` for CPU and `(7.221,6.709,4.804)` for HAL.
For CPU/reference, the maximum-channel RGB delta buckets are 19,619 exact,
214,932 at 1–8, 33,836 at 9–32, 16,339 at 33–127, and 1,994 at
128–255 pixels. For CPU/HAL, 121,956 pixels are exact, 159,737 are at
1–8, 2,802 at 9–32, and 2,225 at 33–127. Thus most reported
RGB-different pixels have a small per-channel delta; this histogram does
not identify their pixel-rule cause.
With the base-0 guest replay compared against the native odd rows, 16,285
of 143,360 pixels differ by more than 8 RGB levels (20,312 at frame 58).
Both existing independent 60-flip fixtures have identical frame-57 hashes:
CPU `d527f22d555a70bfe120f5a1b5e128d6d02627a512d76be7a1f62b487f805666`,
HAL `940a25a4522882c32f454e00810b4c752eb74d3c57d231f72ecee7d33483747c`.

Material 0 remains a specific draw-stream boundary. Its 49 native
triangles versus 51 guest TEXR-1 triangles have no projected vertices within
5 field pixels by nearest-vertex matching at frame 57, despite identical
sampled vertex color. Omitting native material 0 in a scratch-only run
changes 65,947 odd-field pixels; 2,975 of the 16,285 replay/native
differences above 8 fall in that changed set. Omitting material 16 changes
49,536 odd-field pixels and overlaps 3,753 such differences. These
influence masks overlap other draws and do not assign the remaining pixels
to a unique material or GS rule. The scratch variants and per-frame images
remain ignored; no renderer source or disc-derived asset changed.

The guest material-0 TEXR-1 ST/Q input has U/Q at 0.109375 and 1.109375
where the native PMD vertices use 0 and 1; its V/Q endpoints agree at 0
and 1. The extra guest vertices have interpolated UVs and accompany the
51-versus-49 triangle difference. A scratch-only native U shift of
28/256 changed 12,962 full-frame pixels but did not improve alignment:
odd-field replay differences above 8 moved 16,285 → 16,286, and the
full-frame RGB-different count moved 267,101 → 267,198. The shift was
therefore not retained. The sampled texture, clipping, and projected
geometry interactions remain unresolved for this material.

### Valid base-0 GS field POST (2026-11-23)

The old synchronized capture's POST was black because it was read after the
first field target had been reused. The recomp GS capture now supports
`CVS2_GS_CAPTURE_START_FBP=0` with
`CVS2_GS_CAPTURE_AFTER_FBP=70`; it starts after the base-70 to base-0
transition and snapshots base 0 after the submitting run finishes at the
next target switch. With `CVS2_GS_CAPTURE_FLIP=760` and
`CVS2_GS_CAPTURE_WINDOW=2`, the fresh capture has 1,567 base-0 draws,
byte-identical to all 1,567 base-0 draw records in
`try/scratch/p82/sync_760.gscap`. It also records 30 later base-70 draws.
BASE is black; POST has all 143,360 pixels non-black. The capture and
decoded POST are ignored under `try/scratch/p83/`.
The old and new base-0 HAL replay images are RGB byte-identical.

The valid POST makes the pixel-rule comparison direct. SDL3 Metal HAL replay
of that same capture differs from the GS POST at 120,191/143,360 RGB pixels:
120,186 have maximum channel delta 1–8; only **five** exceed 8 (maximum
44). Those five are at field pixels (230,39), (249,54), (595,62),
(578,121), and (69,169). Each lies within 0.006 pixel of an emitted
triangle edge; an edge-coverage difference is a supported inference, not
yet a confirmed implementation rule. The large number of 1–8 deltas has
not been assigned to a specific filtering or blend operation.

Against native frame 57's odd rows, GS POST differs above 8 RGB levels at
**16,411/143,360 CPU** pixels and **16,050/143,360 HAL** pixels. CPU/POST
has 10,811 exact, 116,138 at delta 1–8, 8,003 at 9–32, 7,240 at
33–127, and 1,168 at 128–255. The POST versus displayed recomp odd
rows has 3,908 pixels above 8, establishing a separate field presentation
component. Scratch omission masks for native materials 0, 1, 16 and 17
collectively touch 3,950 of the 16,411 CPU/POST pixels above 8 (the masks
overlap); the remaining 12,461 lie outside those masks. Of 1,168
128–255 differences, 1,035 lie inside that union, most in material 16's
mask. This is a measured draw-stream boundary, not yet a complete
per-draw attribution. P83 remains in progress.

### Triangle depth rounding check (2026-11-23)

The GS raster backend converts interpolated triangle Z to `uint32(z + 0.5)`
before the depth test and write. The native CPU triangle path previously used
the unrounded float. The CPU path now rounds positive title Z to an integer
before testing and storing it; sprite depth and HAL rendering were untouched.
`make -C port test` passed. Two independent `titlegputest` runs each produced
60 CPU and 60 SDL3 Metal HAL raw frames, byte-identical across runs. At the
same-state native frame 57, the CPU raw hash changed from
`d527f22d555a70bfe120f5a1b5e128d6d02627a512d76be7a1f62b487f805666`
to `3cfe302bc87d99919a3ec7b464ea3f5c7f718e1b997f64c4ec68e4374215fbf9`;
HAL remained `940a25a4522882c32f454e00810b4c752eb74d3c57d231f72ecee7d33483747c`.
Only pixel (206,330) changed, blue 10 to 11. Against the valid base-0 GS POST,
native CPU odd rows still have 16,411 pixels with maximum RGB delta above 8;
full displayed-reference RGB-different counts remain CPU 267,101, HAL 269,013,
and CPU/HAL 164,764. This confirmed CPU depth-rule difference contributes
negligibly to the title mismatch. Native depth handling outside the positive
title range, and the remaining draw-stream and 1–8-level pixel differences,
remain unverified.

### GS replay bilinear sampling (2026-11-23)

The SDL3 Metal replay previously used hardware linear sampling for captured
GS draws, while the GS raster reference reads four decoded texels and rounds
each interpolated channel to an integer. The HAL replay now uses four point
samples and that channel rounding for `PortHalState.rules=1` linear draws.
The native title front end (`rules=0`) retains hardware linear sampling.

For the same valid flip-760 base-0 capture and GS POST, HAL replay RGB-different
pixels fell **120,191 → 119,100/143,360**; the five pixels above eight RGB
levels remain. Comparing the two HAL images against the POST, 7,824 pixels
changed: 4,075 moved closer by maximum-channel delta and 154 moved farther.
The sum of maximum-channel deltas fell 298,414 → 294,491. A ten-replay Metal
sample measured best frame time 0.609 → 0.640 ms and average 1.060 → 1.146 ms;
this is a small local sample, not a cross-device performance claim.

`make -C port test`, `gputest` (four byte-identical CPU/HAL sprite frames),
and two independent 60-flip CPU/HAL `titlegputest` runs passed. All 60 raw
frames of each mode match across runs. Native frame 57 remains byte-identical
to the previous capture: CPU SHA-256 `3cfe302bc87d99919a3ec7b464ea3f5c7f718e1b997f64c4ec68e4374215fbf9`,
HAL `940a25a4522882c32f454e00810b4c752eb74d3c57d231f72ecee7d33483747c`.
Aligned displayed-reference RGB-different counts remain CPU 267,101, HAL
269,013 and CPU/HAL 164,764. The remaining 119,100 replay differences are
mostly 1–8 levels and are not yet assigned to a specific pixel rule. The
capture, PNGs and fixture outputs are ignored under `try/scratch/p83/`.

### Replay residual attribution: Gouraud, fog, blend rounding (2026-11-23)

Against the GS POST, the HAL replay was brighter: of the per-channel deltas,
only 21 were negative and 294,285 were +1 to +4. A trace of the draws covering
field pixel (322,40) traced the +4 cluster (24,921 pixels, bright logo areas) to
draw 1374: TEXR 6 at vertex RGBA 128 on all three vertices. Draws reach
`gs_raster.cpp` under the submitting thread's FE_TOWARDZERO (`gs_worker.h`), so
the Gouraud sum `128 * w0 + 128 * w1 + 128 * w2` fell just below 128 and
truncated to 127. MODULATE then gave `254 * 127 >> 7 = 252`, and the 0x44
blend with As 127 gave the POST value 250 (HAL: 254). The GS raster now
interpolates colour, alpha and fog F as `c2 + (c0 - c2) * w0 + (c1 - c2) * w1`,
so a constant vertex value stays exact under any round mode. That real GS
hardware keeps a constant Gouraud value exact is an inference (a zero
gradient), not checked against PCSX2.
The native CPU triangle path uses the same form; `test_host_clay`'s
green sample is 0xFF again, not the 0xFE that earlier pinned this artifact.

The next cluster was +2 at 70,545 pixels, mostly the stone background
(e.g. field pixel (4,25), draw 862: TEXR 3, PRIM FGE, F = 255). The GS raster
fogs every FGE pixel as `(F * C >> 8) + ((255 - F) * FOGCOL >> 8)`, so F =
255 still drops C by one level. Every one of the 1,105 FGE draws at base 0
has F = 255 on all vertices. `hal_replay` had dropped fog, and the HAL shader
and `host_draw.c` computed `(F * C + (255 - F) * FOGCOL) / 255`, an identity
at F = 255. Both now use the GS raster's form, and `hal_replay` passes vertex
F for FGE draws. The capture has no FOGCOL, so the replay uses 0, which is
exact only at F = 255. With fog, the +2 cluster becomes +1 at the same
pixels. Whether hardware fog at F = 255 drops a level is UNVERIFIED; the rule
is the reference raster's.

The +1 that remains is blend rounding. GS 0x44 computes
`((Cs - Cd) * As >> 7) + Cd` (arithmetic shift, so a floor), while
fixed-function GPU blending rounds to nearest. A scratch, env-gated GS raster
variant that blends like `host_gpu_sdl3.c` (float factors, Ad quantized to
unorm8, round to nearest; probe FE_TOWARDZERO avoided with
`floor(x + 0.5)`) cut HAL-replay-versus-POST to **624** RGB-different
pixels, 6 above 8. That variant was not kept. SDL3 GPU fixed-function
blending cannot floor, so the floor of the GS blend is an explicit
unsupported HAL rule.

Flip-760 base-0 HAL replay versus GS POST, RGB-different pixels of 143,360:

| Step | RGB different | >8 |
|---|---|---|
| P83 bilinear baseline | 119,100 | 5 |
| GS raster constant Gouraud exact (reference changes) | 71,186 | 6 |
| + HAL GS fog rule (magnitude +2 → +1, same pixels) | 71,186 | 6 |
| scratch only: GS raster blends like the GPU | 624 | 6 |

The six above 8 are the triangle-edge pixels noted above, plus one.
The new capture's 1,567 base-0 draw records are byte-identical to the
previous capture; only POST changed.

Two fresh continuing-title probe runs with the corrected raster produced
byte-identical flip-760 displayed frames (`try/scratch/p83b/ref_f{a,b}_760.rgba`).
Two independent `titlegputest` runs produced byte-identical 60 CPU and 60 HAL
frames. Native frame 57 SHA-256: CPU
`3e16a7821bf5c550…` (from `3cfe302b…`; Gouraud and fog), HAL
`940a25a4522882c3…` (unchanged: the native title HAL path draws no fog).
Against the corrected displayed reference:

| Frame 57 | RGB different of 286,720 | exact | mean abs RGB |
|---|---|---|---|
| CPU | 267,101 → **214,225** | 19,619 → 72,495 | (7.334,6.724,4.542) → (6.919,6.185,3.959) |
| HAL | 269,013 → **216,182** | 17,707 → 70,538 | (7.221,6.709,4.804) → (6.929,6.292,4.237) |
| CPU/HAL | 164,764 → 158,011 | | |

Most of that drop is the reference fix; the new native CPU frame against the old
reference is 269,002. Native odd rows versus the corrected GS POST above 8
RGB levels: CPU 16,411 → 16,228, HAL 16,050 → 15,936. The large-delta native
residual is therefore still the draw stream (materials 0/1/16/17 above),
not these pixel rules. `make -C port test`, `gputest` and the
`title_compare` unit tests pass. Captures, fixtures and scripts are ignored
under `try/scratch/p83b/`.

### Native residual: frame versus field resolution (2026-11-23)

A last-writer map rasterized all 1,567 base-0 guest draws by pixel-centre
coverage (alpha-0 ZB_ONLY sprites skipped; Z ignored). It assigned native
frame 57's 16,228 CPU odd-row pixels above 8 (versus the corrected POST) to
the last guest draw's texture: TEXR 5 8,963 (additive plate draws
1479–1486), TEXR 11 3,649 (copyright glyph sprites), TEXR 6 1,671,
TEXR 7 1,301, others 525. These errors were mixed in sign, and no integer
shift of -2..2 by -1..1 field pixels, on either native row parity, reduced
any group.
In the zoomed text and the full-frame diff the errors outline every
horizontal edge.

The guest draws the title at field resolution: `flHeight = 224`
(`guest_bootstrap.cpp:68`). Each glyph is a 16x8 field-pixel sprite over 16x16
texels, so a field line shows only every second texel row. The displayed
640x448 frame is line-doubled from two near-identical fields: only 3,998
of 143,360 row pairs differ by more than 8. The native slice renders a
progressive 640x448 frame (`host_math.c:25`). It therefore shows all 16
glyph rows and full-resolution polygon edges. Of the 49,758 native CPU pixels
above 8 versus the displayed reference, 39,762 (79.9%) lie on a guest
field-line edge (adjacent field lines differ by more than 8).

A scratch-only native run at `flHeight = 224` alone still drew in 448-line
coordinates and cropped. A second scratch run also halved Y at the
`host_draw.c` sprite and `port_draw_triangle_x` entry points, giving a field-resolution native frame.
Frame 57 against the GS POST:

| Native CPU frame 57 | >8 RGB of 143,360 | exact |
|---|---|---|
| 448-line render, odd rows | 16,228 | 40,487 |
| scratch field render | **5,774** | 49,415 |

Line-doubled, the field render differs from the full displayed frame above 8
at 27,604 of 286,720 pixels, versus 49,758 for the 448-line render. The
field render's residual is TEXR 11 2,979 (native sprite V sampling still
blends texel rows, e.g. 77/100 where the GS shows 200/255), TEXR 5 1,966,
TEXR 7 413, TEXR 6 345, others 71. The frame-versus-field resolution choice
therefore accounts for about two thirds of the native large-delta residual.
It is a presentation difference, not a draw rule. The scratch edits were
reverted: native rendering stays 640x448 progressive. Decision (user,
2026-11-23): keep 448-line rendering, since upscaling is planned. The
frame-versus-field difference is intentional, and no field-resolution mode
is planned. Under 448-line rendering the guest's field-only text sampling
(TEXR 11) and the remaining TEXR 5 plate residual are part of that
intentional difference. P83 is closed on this attribution.

## How it was measured
`CVS2_GS_CAPTURE=<file> CVS2_GS_CAPTURE_FLIP=619` on the recomp probe records every GS primitive of title flip 620
("PRESS START BUTTON" over the ranking attract) from our GS backend (`port/recomp/gs_raster.cpp`): the decoded
textures, the target's contents before the first draw (`BASE`: the background is written by image transfer, not
drawn) and the GS backend's own finished render (`POST`, the reference). `port/build/hal_replay` replays the file
through a backend, reads the target back and diffs it against `POST`. 591 draws (581 to the shown 640x224 field,
10 offscreen, skipped), 5 textures. Capture off: gated replay md5 unchanged (d46aef73...).
Timings: Apple M-series, macOS, headless, best of 100-300 frames, **including a full readback every frame** (so they
are upper bounds, not present-to-display latency).

| | SDL3 GPU | bgfx (git 2ba9a3c) | OpenGL 4.1 |
|---|---|---|---|
| API used on macOS | Metal | Metal | GL 4.1 over Metal (deprecated) |
| API on Linux | Vulkan (run: lavapipe) | Vulkan/GL (not run) | GL (not run) |
| Binary size, stripped replay with this backend only | 88 KB (+ libSDL3 2.5 MB, needed anyway) | 1.91 MB (+ SDL3 for window/input/audio) | 88 KB (+ libSDL3) |
| Build cost | none (Homebrew/apt SDL3) | 5 min 43 s + 15 MB static libs + its own shaderc; head-of-tree API changed (Init.resolution, readTexture gone) | none |
| Shaders | MSL source / SPIR-V from GLSL (glslang) | own .sc language + shaderc per platform | GLSL 410 source |
| Title frame 640x224, 9 calls | 0.40 ms | 0.73 ms | 0.45 ms |
| Same, unmerged (582 calls) | 0.57 ms (~0.3 us/call) | 1.07 ms (~0.6 us/call) | 1.56 ms (~1.8 us/call) |
| 3x (1920x672) | 1.25 ms | 3.66 ms | 2.14 ms |
| 6x (3840x1344, "4K") | 3.96 ms | 12.16 ms | 4.79 ms |
| Linux (container, arm64, lavapipe CPU Vulkan), 1x | 2.59 ms | - | - |
| Pixels vs GS reference (RGB, 143,360) | 62,411 differ; 25 by >8 | 62,411; 25 by >8 | 62,409; 25 by >8 |

Accuracy (all three identical within 2 pixels, so the differences come from the shared mapping, not the backend):
80,949 px exact, 29,103 off by 1, 19,904 by 2, 5,800 by 3, 7,473 by 4, 107 by 5-6, 25 by 11-69. The 1-4 steps are
blend rounding: the GS computes `((A - B) * C >> 7) + D` in integers, fixed-function GPU blending rounds in float, and
the title stacks several alpha layers. The 25 are single pixels at triangle tips (GS edge rule vs GPU top-left
rule). Linux/Vulkan: same 25, 64,825 differ (lavapipe rounds blends slightly differently).

API fit for the flib entry points: all three express the batch with one pipeline per blend/mask/Z key (SDL3:
pipeline cache of 64), scissor per draw, one sampler per filter/clamp pair. SDL3 GPU and bgfx both need the
deferred-draw pattern (vertex upload, then one render pass); OpenGL draws immediately. bgfx's readback needs
extra `frame()` calls and a blit texture. GS blend modes with a `1 + C` factor are not expressible in fixed
function (approximated as 1, UNVERIFIED in game; none in this frame).

PSP portability: none of the three runs on PSP. The PSP backend implements `PortHalGpu` directly on `sceGu`
(GU_SPRITES takes the 2-vertex sprites as they are; blend via sceGuBlendFunc with FIX colours; TFX via
sceGuTexFunc), so the choice of desktop backend does not affect it. bgfx's C++ runtime would not port there either.

## Reproduce
```
make -C port halreplay
CVS2_GS_CAPTURE=$PWD/title.gscap CVS2_GS_CAPTURE_FLIP=619 CVS2_PROBE_SECONDS=30 port/build/recomp-O1/probe build/SLUS_202.46.elf disc
port/build/hal_replay title.gscap --backend sdl3 --png out.png --ref-png gs.png --diff-png diff.png --repeat 100 [--scale 6]
CVS2_HAL_NOMERGE=1 port/build/hal_replay title.gscap --backend sdl3 --repeat 300     # per-call cost
docker run --rm -e SDL_VIDEO_DRIVER=offscreen -v "$PWD":/src -w /src cvs2-p23-linux sh port/tools/hal_linux.sh title.gscap out.png
```
The Linux image (debian:trixie + libsdl3-dev, mesa-vulkan-drivers, glslang-tools) is local only; its Dockerfile
is three apt lines (see port/tools/hal_linux.sh header). bgfx: `tools/bin/bgfx` (gitignored), GENie gmake
`osx-arm64`, targets bx bimg bgfx shaderc.

## GS GPU compare mode findings (P104, 2026-11-26)

The recomp GS GPU compare mode (port/recomp/README.md "GS GPU backend, step 1") found two HAL rule gaps:
- TEST.AFAIL other than KEEP: the shader discarded a pixel that failed the alpha test under ZB_ONLY, so the game's
  Z reset between layers (full-screen sprite, alpha 0, ATST NOTEQUAL 0, AFAIL ZB_ONLY, TEST 0x3200F) did not
  happen. `port_hal_submit` now splits such a draw into the draw with failing pixels discarded plus the inverted
  alpha test writing only Z (ZB_ONLY), colour without Z (FB_ONLY) or RGB without alpha or Z (RGB_ONLY).
- STQ sprites take floor(uv * size) (`PortHalState.texel_floor`); the 1/16 snap is the FST rule. Exact texel-boundary
  rounding of STQ sprites under the GS raster's round-toward-zero float maths is still open (P104).
