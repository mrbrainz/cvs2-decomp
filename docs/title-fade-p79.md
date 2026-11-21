# P79 title fade and legal text

The P70 fixture enters `demo_wait00` at recomp flip 701. Continued recomp
captures show flips 702 and 703 displaying the prior ranking scene unchanged,
flip 704 showing that scene under a near-white fade, and flip 705 showing the
title under the fade. Native frames 0–3 represent flips 702–705. The ignored
captures are under `try/scratch/p79/`; all disc-derived files stay ignored.

`screen_fade_set` (`0x2C0340`) writes `ScreenWork` (`0x4701B0`): mode 0, 40
frames, white colour. `screen_fade_in` (`0x2C03A0`) decrements the remaining
frames and sets alpha to `remaining*255/40`. The flip-702 capture has 39 frames
and alpha 248; flip 704 has 37 frames and alpha 235; the fade is inactive by
flip 760. The native slice now advances that state and composites white over
the prior scene or title. For frames 0–1 it carries the prior displayed RGBA;
frame 2 fades that image; frame 3 begins showing the title under the fade.
The prior frame is a required local fixture, defaulting to ignored
`try/scratch/p75/later_702.rgba` (override `PORT_TITLE_PRIOR_RGBA`).

`copyright_disp` (`0x2D67A0`) takes the three-line branch because
`SystemWork+0x2F` (`0x49D39F`) is 1 in the P70 fixture and flips 702/760.
The native importer now preserves that byte. It reads the three strings from
ELF addresses `0x3D27F0`, `0x3D2810`, and `0x3D2840` and queues them at
`(8,384)`, `(8,400)`, and `(8,416)`, matching `GTrPrint` (`0x2D7B30`).
`demo_insert_disp` (`0x2D6A20`) queues the blinking `PRESS START BUTTON` at
`(194,352)`. The guest system font is AFS02 entry 0, loaded by `CS_InitLoad`
(`src/cs_13B5A0.c`), with a 256×256 TIM2 atlas. `FontPut` (`0x13FC80`)
maps ASCII to 16×16 cells, maps `^J` to glyph `0x86`, and uses style 9:
yellow, 16-pixel glyph width, 14-pixel advance. The native renderer consumes
its PTX export. Regenerate the ignored font asset with:

```sh
python3 tools/afs.py get 0 try/scratch/p79/font_entry.bin
python3 tools/tex.py ptx try/scratch/p79/font_entry.bin try/scratch/p79/font.ptx
```

Two 60-flip native fixture invocations passed, each with its built-in replay.
All four final resource hashes were `77c7abe3af703c97`; state hashes were
`fde9d65dc1e5c77c`. Reached boundary counts: fade 1, sound 3, title sound 2,
copyright 59, overlay 180, random 60. Font, fade, branch, and fixture input
checks fail closed on unsupported values.

At flip 702, native frame 0 is exactly the supplied prior RGBA fixture, so
its RGB difference is 0/286,720 (lower region 0/71,680); this is a fixture
handoff check, not an independent renderer comparison. At flip 760, RGB
difference against recomp is 282,238/286,720, with 67,491/71,680 in the
lower region. The P78 native baseline was 286,427 overall and 71,680 lower.
The legal lines now appear at the reference positions. Remaining title
model/projection mismatch is tracked by P81, and CPU/HAL alpha by P80.
