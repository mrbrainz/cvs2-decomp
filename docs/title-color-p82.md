# P82 title vertex colors and GS edge state

The aligned recomp flip-760 GS capture identifies the native title's missing
vertex color input. The guest's `flPS2Clay` table at `0x3F88D0` uses state
`0x2c040` for the stone meshes, but the AMO `0x8000` vertex-color stream
was absent from the P81 PMD export. Those colors are stored as integral RGBA
floats, with 13 distinct values across the reached title model. The guest's
first stone vertex color `(93,75,75,127)` is the AMO value
`(187,150,150,255)` halved with truncation. The 568 first-stone guest draw
color multisets all match the PMD vertices and exported AMO color stream;
369 retain the same vertex order (the remainder rotate within strips).

`tools/clay.py pvc` now exports an ignored `PVC1` sidecar. It stores a mesh
count followed by a vertex count and RGBA bytes for each kind-2 AMO mesh. It
checks stream lengths, bounds, and integral 0–255 values. The native slice
requires the matching sidecar, includes it in the resource hash, and applies
half vertex color to the reached `0x2c040` meshes before the work fade. The
`0x24002` meshes keep their material color. Malformed counts fail closed.
Regenerate from the user's ignored disc extraction with:

```sh
python3 tools/afs.py get 263 try/scratch/p82/title_model_entry.bin
python3 tools/clay.py pvc try/scratch/p82/title_model_entry.bin try/scratch/p82/title_colors.pvc
```

The native default sidecar path is `try/scratch/p82/title_colors.pvc` from the
repository root (`../try/scratch/p82/title_colors.pvc` from `port/`); the
`PORT_TITLE_PVC` environment variable overrides it. PMD, PTX, and font
regeneration remains in P81 and P79. All exports and captures are ignored.

## Draw and projection checks

Synchronized captures `try/scratch/p82/sync_759.gscap` and
`sync_760.gscap` cover full guest flip intervals. At flip 760, TEX0 TBP 6980
has 568 stone triangles; 528 bounding boxes touch the 640×224 field viewport
and 471 have all vertices inside it. TBP 7240 has 374 triangles, 56 touching;
TBP 8004 has 99, none touching. The logo TBPs 8516, 8772, 9028, and 9284
have 63, 25, 33, and 4 triangles, exactly the PMD root-5/root-7 total of
125. The native rasterizer now retains emitted triangles with offscreen
vertices and lets scissoring decide pixels. P81's screen-vertex rejection
discarded guest-emitted triangles.

The synchronized guest's first TBP-6980 vertex has field coordinate about
`(73.625,94.875)` and `q=6.48708955e-5`; the native projection computes
`(73.685,94.920)` and `q=6.4870889e-5`. This supports P81's Y-rotation
direction. The GS draw records enable linear sampling for every model draw;
font draws use point sampling. The title model now selects the host linear
sampler. The GS capture identifies the draw state, while exact GS pixel and
alpha rules remain outside this change.

## Verification and boundary

`python3 tools/test_assets.py` passed 20 tests; `make -C port
build/title_slice` passed. A malformed PVC count exited with an explicit
boundary error. Two independent 60-flip `titlefixturetest` invocations, each
with internal replay, produced identical logs and frame-58 SHA256
`829126d3e14e929b177c3577a99481d5dd6c5da4008a9581799530946b775870`.
The final resource/state hash was `cc46a7a298d63b77`, title state hash
`31f47deb05197218`, and reached counts were fade 1, sound 3, title sound 2,
copyright 59, overlay 180, random 60. Logs and raw frames are in ignored
`try/scratch/p82/final_a/` and `final_b/`.

Against `try/scratch/p75/later_760.rgba`, native frame 58 differs in
271,015/286,720 RGB pixels, with 66,456/71,680 in the lower region. P81
was 271,659 overall and 66,827 lower. The remaining large difference spans
GS raster/pixel rules and alpha; P80 covers CPU/HAL alpha, and P83 covers the
same-frame GS pixel comparison. Game `INCLUDE_ASM` did not change in P82.
