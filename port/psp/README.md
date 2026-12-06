# Capcom vs. SNK 2 — PSP Port (`port/psp`)

Relocatable PSP PRX (`EBOOT.PBP`, `MEMSIZE=1`, `PSP_HEAP_SIZE_KB(-1024)`), compiled as MIPS o32 Allegrex via Homebrew LLVM `clang` + PSPSDK `psp-gcc`, with `0` disc bytes in the binary (`port_guest_image` is `.bss` loaded at runtime from `SLUS_202.46`).

## Build & Run (PPSSPP)

```bash
cmake -S port/psp -B build/port-psp -DCMAKE_TOOLCHAIN_FILE=port/cmake/psp-clang.cmake
cmake --build build/port-psp
python3 -m unittest port/psp/tools/test_psp_build.py

# Headless PPSSPP run (stages EBOOT.PBP + env.txt into ~/.config/ppsspp/PSP/GAME/cvs2/)
port/psp/tools/run_ppsspp.sh cvs2 build/port-psp/EBOOT.PBP <env_file> cvs2_psp.log <out_log> '\[host\] done rc=' 120
```

Optional CMake flag: `-DCVS2_PSP_HEAPMAP=ON` enables `psp_heapmap.c` (`malloc`/`calloc`/`realloc`/`memalign`/`free` caller tracking, disabled by default for 0 `.bss` overhead).

Optional runtime env vars (`env.txt`):
- `FRAMES=<N>` / `PORT_BOOT_FRAMES=<N>`
- `PORT_BOOT_PAST_TITLE=1`
- `PORT_BOOT_PAD=...` or `PORT_BOOT_PAD_FILE=ms0:/PSP/GAME/cvs2/pad.txt`
- `PORT_BOOT_ONE_HP=p1|p2|both`, `PORT_BOOT_FULL_HP=p1|p2|both`
- `PSP_FLFMS_KB=<KB>`, `PSP_TMPBUFF_KB=<KB>` (override right-sized defaults)

## P14 PRX Image Trim & RAM Budget (PSP-2000+, `MEMSIZE=1`)

### PRX Section Trim (`cvs2_psp.prx`)
- Avoided `--gc-sections` (which would strip symbol-aliased EE data).
- Replaced `host_clay.c` (`static FLClay clay[0x400]`, 2,804 KB `.bss`) with `psp_clay.c` (on-demand `FLClay*` array, 4 KB `.bss`) and excluded `host_hal_batch.c` (256 KB `.bss`) and other desktop-only shims.
- **`.bss`**: `0x522148` (5,382,472 B / 5.13 MB) -> `0x232198` (2,302,360 B / 2.20 MB), saving **2.93 MB**.
- **`.text`**: `0x278DB0` -> `0x2742F8` (-18.9 KB).
- **Loaded PRX image** (`[mem] prx image`): **4,917 KB** (`.text` 2,518 KB, `.rodata` 145 KB, `.data` 4 KB, `.bss` 2,248 KB).
- **Boot contiguous malloc heap** (`psp_largest_malloc_kb()`): **50,816–51,008 KB** (~49.6–49.8 MB), kernel free **764 KB** (largest 512 KB).

### Right-Sized Defaults (`psp_memprofile.c`)
- **`flFMS` frame heap**: **12,288 KB (12 MB)** (down from PS2's `0x1700000` = 23,552 KB / 23 MB; gives >2.4 MB margin above the 9,813 KB peak).
- **`TmpBuff`**: **2x 64 KB (128 KB)** (down from 2x 512 KB = 1,024 KB; 0 B used by host render path).
- Total saved vs Pass 1 defaults: **12,160 KB (~11.9 MB)** returned to the PSP-2000+ user heap.

### Pass 2 Measured High-Water Marks (`MEMSIZE=1`, `0` OOMs across all runs)

| Run | Frames | `flFMS` bottom/top/written | Handles live/peak (bytes) | `clay` / `tex` / `pal` peak | Arena floor (`flFMS`+handles+clay) | Malloc in use | Min largest free block |
|---|---|---|---|---|---|---|---|
| Title cold boot | 701 | 9,747 / 0 / 4,928 KB | 119 / 120 (1,473 KB) | 99 (271 KB) / 9 / 9 | 11,491 KB | 15,583 KB | **35,520 KB** (34.7 MB) |
| P68 3v3 fight | 2,600 | 9,762 / 0 / 7,328 KB | 686 / 686 (5,338 KB) | 480 (1,314 KB) / 131 / 65 | 16,414 KB | 21,200 KB | **29,888 KB** (29.2 MB) |
| VS 3v3 match | 14,400 | 9,785 / 0 / 7,908 KB | 144 / 606 (5,335 KB) | 402 (1,100 KB) / 17 / 12 | 16,220 KB | 15,790 KB | **30,080 KB** (29.4 MB) |
| Arcade multi-fight | 10,000 | 9,813 / 0 / 9,000 KB | 684 / 684 (5,653 KB) | 480 (1,314 KB) / 133 / 67 | 16,780 KB | 21,641 KB | **29,440 KB** (28.8 MB) |

### Why PSP-1000 is Unsupported
- PSP-1000 provides ~24 MB user RAM total, leaving **~15.7 MB** free user heap after the 4.9 MB PRX image + kernel/thread reserves.
- The measured **live arena floor** in 3v3/arcade fights is **16,780 KB (16.4 MB)** (`flFMS` 9,813 KB + `handles_incl_tmp` 5,653 KB + `clay` 1,314 KB), and total `malloc` in use reaches **21,641 KB (21.1 MB)** (exceeding PSP-1000's ~15.7 MB free heap by >5 MB).
- PSP-2000+ (`MEMSIZE=1`) retains **29,440 KB (28.8 MB)** contiguous free headroom during fights, well above the `>= 6 MB` target for P20/P21 GU/audio allocations.
