# P78 title model routing at flip 760

The P70 title entry continued through flip 760 with the P75 O1 recomp probe. Its
ignored RAM capture is `try/scratch/p78/guest_760.ram`; the corresponding raw
frame is `try/scratch/p75/later_760.rgba`. Native frame 58 is the aligned state.
All extracted model, texture, RAM, and frame files remain ignored.

## Guest evidence

- `model_work+0x40` (`0x49D6E0`) holds 21 materials at `0x5064E0`, 48 hierarchy
  nodes at `0x4BB8E0`, 46 meshes at `0x49E4E0`, and 24 root pointers at
  `0x49D7E0`. `draw_work_model_sub` (`0x13D500`) indexes that root array by
  work `+0x88`; `draw_work_model_exec` (`0x13D8A0`) walks the hierarchy.
- In the flip-760 RAM, root 0 has mesh nodes 23–45 under two empty nodes.
  Roots 1–23 each have one mesh, numbered root minus one. The eight title
  objects use root IDs 1, 0, 2, 5, 7, 22, 3, 23. Their node world matrices
  are identity except root 1's Z translation of -55 and root 2's Y
  translation of 1. Native mesh selection now follows the verified root IDs.
- `plAMOSetMaterialData` (`0x138250`) uses AMO material `+0x100` as a texture
  record ordinal; `AR_set_material` (`0x143DD0`) resolves that record's index
  through `TexCtrlWork` (`0x515DE0`) and `TexWork` (`0x5169E0`). The PMD1 export
  does not preserve `+0x100`, so the native title slice retains the 21 verified
  ordinals: `0..18,18,17`. P78 treated their PMD texture-record indices
  `0,1,1,2,3,4,5,5,3,6,6,6,7,8,7,1,9,10,11,11,10` as live PTX picture
  indices. That binding was incorrect: the later GS TEX0/decoded-texture trace
  proved a different resident order. `MaterialWork` (`0x5064E0`, stride
  `0x4C`) has handles `0x20002..0xD000D`; the corrected bindings and unsupported
  handles are in `docs/title-projection-p81.md`. P78's mesh/ordinal routing
  remains verified against the 46/21/19/12 resource shape.
- `cam_w` (`0x49D050`) at flip 760 has grid 0 eye `(0,10652.873,10000)`,
  target `(0,0,0)`, FOV `42.654`; grid 1 eye `(0,0,1)`, target `(0,0,0)`,
  FOV `73.740`. `camera_set_on_ad_demo_grid` (`0x1432D0`) uses the grid
  record to build guest projection and look-at matrices. The native
  projection remains an approximation.

## Verification and remaining gap

`make -C port build/title_slice` and two 60-flip fixture invocations passed.
Each invocation also ran its built-in second pass. All four final resource
hashes were `4dcd036a26019342`; all state hashes were `2dd80f7ed898102d`.
The reached boundary counts were fade 1, sound 3, title sound 2, copyright 59,
overlay 180, and random 60. Unsupported root, material, texture, or camera
inputs still fail closed.

At aligned flip 760, `title_compare.py` reports 286,427/286,720 RGB pixels
different between the recomp and the new native CPU frame (baseline P75:
285,179). The native frame draws oversized, inverted fragments and does not
place the logo or background correctly. This is a structural routing result,
not visual parity. P81 retains the projection, hierarchy transform, clipping,
material draw-state, and image acceptance criteria.
