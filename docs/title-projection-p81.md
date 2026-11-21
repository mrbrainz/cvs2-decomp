# P81 title projection and draw state

P81's visual placement criterion is met: the native CPU frame at aligned flip
760 now places the logo over the dark stone background in the reference
positions. Pixel and color parity remains incomplete. All RAM, texture, GS,
and frame captures below are ignored disc-derived files under `try/scratch/p81/`.

## Guest evidence

- The flip-702 (`try/scratch/p79/guest_702.ram`) and flip-760
  (`try/scratch/p78/guest_760.ram`) work chains contain three active title
  objects in chain 0 and four in chain 1. Root 22 at work address `0x48EC20`
  occupies a slot but has `work+2 == 0` and is absent from chain 1. Type 4 at
  `0x48EAE0` has position `(34,-74.25,-279.95)`; type 2 at `0x48E860`
  has `(0,10,0)` and scale `(10,10,10)`. The prior native type-2 position
  override was therefore applied to the wrong object.
- `draw_work_model_sub` (`0x13D500`) applies the `work+0x48` scale for flag
  `0x10`, then `flmatRotXYZ33` using `work+0x80` for flag `0x4`, then the
  translation at `work+0x30`. The native projection now applies the reached
  Y rotation. Unsupported work flags fail closed.
- `camera_set_on_ad_demo_grid` (`0x1432D0`) supplies near `0.1` and far
  `120000` to the projection. The flip-760 RAM has GS Z scale `16777000` at
  `flPs2State+0x30` (`0x45EE00`). The GS draw captures at flips 758/759 include
  logo vertices with `q=0.00355872`, Z `5956`, and TEST `0x5000F`, matching
  `Z = 1677700*q - 14` to integer precision. The final guest
  `flPS2VIEWPROJ` at `0x4553F0` has X/Y scales `320/-160` for a 73.7398-degree
  camera; the native 448-line output doubles the 224-line field Y. The reached
  VU path drops triangles with outside clip flags. P81 initially rejected
  native triangles with outside screen vertices; synchronized P82 captures
  showed guest-emitted triangles crossing that boundary, and P82 removed the
  rejection. Exact clip flags and strip behavior remain unverified.
- The GS captures are `flip758.gscap` (159 draws) and `flip759.gscap`
  (178 draws). Their BASE records already contain background and part of the
  logo. A capture gated by `flip_count` therefore begins after some of that
  frame's work has reached the GS; neither draw list is a complete frame
  inventory. The flip-759 legal font draws use Z `1,863,988` and TEST
  `0x5000F`; the native text depth now passes the same test.

## Earlier partial result

Two 60-flip fixture invocations passed, each with its internal replay. All
four resource hashes were `290c5cce7afd302a`, and both state hashes were
`31f47deb05197218`. Reached counts stayed fade 1, sound 3, title sound 2,
copyright 59, overlay 180, random 60. The raw frame and logs are in
`try/scratch/p81/final_a/`, `final_b/`, and `compare.json`.

Against the aligned recomp flip 760, native CPU RGB differs at
282,252/286,720 pixels; the lower region differs at 67,553/71,680. P79 was
282,238 overall and 67,491 lower. The frame remains visibly fragmented and
does not meet P81's logo/background acceptance criterion.

The earlier incomplete draw intervals could not establish the frame's model
order. The follow-up trace and correction are below.

## Same-frame draw-state evidence and correction

- An optional recomp trace at `draw_work_model_sub` (`0x13D500`) and
  `flExecuteClay` (`0x129E80`) associates the seven active work pointers with
  root IDs 1, 0, 2, 5, 7, 23, and 3, clay handles, fade colors, and the world,
  view, and projection matrices at flip 759. Grid 0 uses the reached Y rotation
  and world scale 10. Grid 1 draws the compact title logo at about Z -280.
  `try/scratch/p81/work_clay_759.txt` has the matrix records. The native path
  now applies root 1's local Z -55 and root 2's local Y +1 before work scale.
- A six-flip GS capture window (`CVS2_GS_CAPTURE_WINDOW=5`, ending at flip
  759) recorded 8,105 draws and 11 decoded textures. The flip-759 interval
  alone has 1,581 draws. `try/scratch/p81/window_tex.txt` ties TEX0 bases
  6720, 6980, 7240, 8004, 8260, 8516, 8772, 9028, 9284, and 9540 to
  PTX pictures 11, 3, 4, 6, 5, 7, 9, 10, 8, and 0 respectively. Every texel
  in those ten GS textures matches its named PTX picture after converting
  palette alpha from 0–255 to GS 0–128. This corrects P78's assumption that
  the PMD texture-record order was the resident GS texture order. Material
  handles 9 and 10 have no resident sampled texture in this frame; drawing
  those materials now fails closed.
- GS title draws use ALPHA `0x44`, and their opaque texture texels have alpha
  128. The native title PTX loader previously kept indexed CLUT alpha 255,
  causing over-bright blends and blue stone. The slice converts each title
  palette through `flPS2ConvertAlpha`. The reached VU variant uses `CLIPW`
  rejection for an entirely outside primitive; partially visible triangles
  reach the GS scissor. The native path now keeps those triangles. It also
  applies the reached work color/alpha fade values (`flFadeColor` in the guest
  trace), including root 2's low alpha and root 3's dark color.

Regenerate the ignored disc-derived title assets with:

```sh
python3 tools/afs.py get 263 try/scratch/p71/title_model_entry.bin
python3 tools/afs.py get 264 try/scratch/p71/title_texture_entry.bin
python3 tools/clay.py pmd try/scratch/p71/title_model_entry.bin try/scratch/p71/title.pmd
python3 tools/tex.py ptx try/scratch/p71/title_texture_entry.bin try/scratch/p71/title.ptx
```

## Verified result and remaining boundary

`make -C port build/title_slice` and two independent 60-flip fixture
invocations passed; each invocation also passed its internal replay. Both logs
are identical, with native resource/state hash `ff5573477566cc7c` and title
state hash `31f47deb05197218`. Reached boundaries remain fade 1, sound 3,
title sound 2, copyright 59, overlay 180, random 60. The outputs are under
`try/scratch/p81/release_a/` and `release_b/`.

Against `try/scratch/p75/later_760.rgba`, native frame 58 differs in
271,659/286,720 RGB pixels, with 66,827/71,680 in the lower region. The
earlier P81 partial frame differed in 282,252 and 67,553 pixels respectively.
The composition now has the logo and stone backdrop in the reference
positions. Remaining differences include the stone lighting and logo edge
colors, exact VU strip/clip behavior, and native CPU versus HAL alpha. The
sampled title palette mapping applies to this reached frame; materials with
unresident guest handles are explicitly unsupported.
