# P81 title projection investigation

P81 remains open: the native CPU frame at the aligned flip 760 still places
the logo and background incorrectly. This note records the verified work and
the boundary for the next pass. All RAM, texture, GS, and frame captures below
are ignored disc-derived files under `try/scratch/p81/`.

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
  VU path drops triangles with outside clip flags; the native path now rejects
  triangles with outside screen vertices. Exact clip flags and strip behavior
  remain unverified.
- The GS captures are `flip758.gscap` (159 draws) and `flip759.gscap`
  (178 draws). Their BASE records already contain background and part of the
  logo. A capture gated by `flip_count` therefore begins after some of that
  frame's work has reached the GS; neither draw list is a complete frame
  inventory. The flip-759 legal font draws use Z `1,863,988` and TEST
  `0x5000F`; the native text depth now passes the same test.

## Native result and boundary

Two 60-flip fixture invocations passed, each with its internal replay. All
four resource hashes were `290c5cce7afd302a`, and both state hashes were
`31f47deb05197218`. Reached counts stayed fade 1, sound 3, title sound 2,
copyright 59, overlay 180, random 60. The raw frame and logs are in
`try/scratch/p81/final_a/`, `final_b/`, and `compare.json`.

Against the aligned recomp flip 760, native CPU RGB differs at
282,252/286,720 pixels; the lower region differs at 67,553/71,680. P79 was
282,238 overall and 67,491 lower. The frame remains visibly fragmented and
does not meet P81's logo/background acceptance criterion.

The unresolved boundary is the per-draw hierarchy and material state: the
native path still paints many large logo, fire, and rock fragments where the
recomp shows a compact logo over dark stone. The two GS captures show
incomplete draw intervals, so their texture counts cannot establish the full
frame's model order. A same-frame trace needs to associate each
`draw_work_model_sub` work pointer and root with its emitted VU/GIF vertices,
material state, and the destination target before replacing the remaining
projection and raster assumptions. The native path still omits root 1's Z
translation and root 2's Y translation described in P78.
