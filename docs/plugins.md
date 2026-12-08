# Plugins: format, install location, enabled list (P141)

Plugins are add-ons that change how the port looks or plays: the 4K sprite and texture
pack (P114) and gameplay packs such as a PRO pack. The vanilla port (no plugins) is the P68 parity reference;
plugins do not have to keep the P68 hashes (user, 2026-11-27).

A plugin is **data, not code**: a folder with a `plugin.json` manifest and its files. The game never loads
a library from a plugin. Plugins are installed, removed, enabled and disabled by the launcher (port/launcher, Tauri,
the front of CvS2.app: docs/native-port.md section 3 "macOS app and launcher"); the player only reads what the launcher wrote. Nothing in a plugin is committed if it is derived
from the disc (texture packs live outside the repo, see docs/hd-pipeline.md).

`plugin.json` is the only plugin manifest format. The P26 `plugin.toml` loader and native plugin libraries were retired
(TD-112, 2026-12-03); port/shims/host_plugin.c keeps only the in-process hook dispatcher (frame, render scale,
texture upload, file open / VFS overlay, HLE override, input) for built-in plugins of the native slice runtime.

## Where they live

| Path | What |
|---|---|
| `<save dir>/plugins/<id>/plugin.json` | an installed plugin; `<save dir>` is the P90 save path (`port_save_dir()`: SDL preference dir, `PORT_SAVE_DIR`, or portable `save/`), on macOS `~/Library/Application Support/cvs2/` |
| `<save dir>/plugins.json` | which installed plugins are on: `{"format": 1, "enabled": ["my-plugin"]}` |
| `CVS2_PLUGIN_DIR=<dir>` | searched instead of `<save dir>/plugins` (dev folders) |

The folder name must equal the manifest `id`. An enabled id that is not installed, a refused manifest or a broken
`plugins.json` is logged to `game.log` and skipped; the game then runs as if that plugin were off.

## plugin.json (format 1)

| Field | Type | Meaning |
|---|---|---|
| `format` | number | manifest format; the player refuses a newer one ("update the game") |
| `game` | string | must be `SLUS-20246` |
| `id` | string | lower-case letters, digits, `- _ .`; equals the folder name |
| `name`, `version` | string | shown by the launcher and in game.log |
| `kind` | string | `texture-pack` (P114), `gameplay` (P147, native port only); `render` (P141) is retired (P199) |
| `min_engine` | number | plugin engine API it needs (this build: 1) |
| `description`, `author`, `url`, `conflicts` | optional | for the launcher (`url`: the author's page; `conflicts`: list of ids) |

`texture-pack` manifests load as in P114 below. `gameplay` plugins run in the native source port only (user,
2026-12-03).

**Status (P198, 2026-12-07).** The native game applies one gameplay plugin (P188) and one texture pack (P198).
The `render` kind is retired: the player and the launcher refuse it with "render plugins are retired: set VIDEO in the
game's Options".

### Render scale and texture filters (settings, not a plugin)

Set in the game under Options, VIDEO (docs/native-port.md "VIDEO options"); kept in game.ini.

| game.ini key | Values | Effect |
|---|---|---|
| `render_scale` | `auto` (= 1, default), `1`-`5`, `fit` | the picture is drawn at that multiple of 640x448; `fit` = smallest whole multiple of 448 lines covering the window's display (3x on 1080 lines, 5x on 2160), shrunk to fit |
| `texture_filter` | `sprite=MODE,poly=MODE` | `sprite`: 2D draws (sprites, and triangle batches whose triangles each have one q: fighters, HUD, menus, flat layers); `poly`: the other triangles (3D stage geometry) |
| `widescreen` | `off` (default), `on` | the 16:9 picture (Options, VIDEO, WIDESCREEN; docs/native-port.md "Widescreen"); `PORT_WIDESCREEN=1`/`0` wins at start |

Modes: `native` (the game's own filter, default), `nearest`, `bilinear`, `scale2x` / `scale4x` (the texture upscaled
with Scale2x once or twice, then sampled nearest; at 1x the same as `nearest`). Textures are cached per palette, so
palette swaps stay live, and Scale2x only copies existing texel values, so colours and alpha tests are exact. Upscaled
textures are capped at 2048 x 2048 texels; larger ones get fewer passes. 4K CRISP is `fit`, sprite `nearest`, poly
`bilinear` (user choice: bilinear smears the fighters).

`--render-scale` (or `PORT_RENDER_SCALE`) sets the scale for one run and `CVS2_GS_TEXFILTER=sprite=MODE,poly=MODE` the
filters; both win over game.ini at start.

## Gameplay plugins (P147, P188)

A gameplay plugin changes the game's rules: data (AFS entries, ELF data patches) and, since P188, code in a rule
module it carries. Read by `port/shims/host_gameplay.c` (`port_gameplay.h`): at most one gameplay plugin is active
(the first enabled by id; others are logged as not used); a refused one is logged and the game runs vanilla. Native
source port only.

| Field (`gameplay` object) | Meaning |
|---|---|
| `rules` | file in the pack: a rule module (`.wasm`, below); omitted = data changes only. Needs `min_engine` 2 |
| `afs` | list of `{ "archive": 0-3, "dir": "<folder in the pack>", "entries": [fid, ...] }`: entry `fid` of `AFS<archive>.AFS` is read from `<dir>/<fid>.bin` instead of the disc (`ADXF_OpenAfs`) |
| `data_patches` | file in the pack: ELF data written at PS2 addresses over the guest image at start-up: `"CVS2DP\x01\x00"`, u32 count, then per patch u32 address, u32 length, bytes, zero padding to 4 (little-endian) |

Engine 2 (P188) reads rule modules; the built-in `"rules": "pro"` of engine 1 (P184) is gone and refused.

### Rule modules (P188)

A rule module is a WebAssembly side module that replaces game functions while its plugin is active. No rule set
lives in this repository: the port has the hook points and the loader, the plugin carries the code.

- **Hook points**: `port/tools/rule_hooks.txt` lists the game functions a module may replace (TU and name; the
  line order is the hook index, so new hooks go at the end). `port/tools/rule_hooks.py` (run by
  `port/tools/wasm_boot.sh` on the build copies) renames each to `<name>_vanilla` and puts a dispatcher under the
  real name: with a module overriding hook K it calls `port_rules_call(K, args)`, else the vanilla body. Callers and
  guest function pointers keep the real name. The build writes `rule_hooks.c` (hook names and wasm signatures).
- **What a module exports**: a function named after a hook, with the hook's wasm type (i32 for every integer and
  pointer of 32 bits or less, f32, f64, i64). Exporting a function that is not a hook, or with another type, refuses
  the plugin. Hooks it does not export stay vanilla.
- **What it imports**: anything global in the port build by name: game functions (`env.<name>`, including
  `<hook>_vanilla`), data (`GOT.mem.<name>`) and function addresses (`GOT.func.<name>`), plus `memcpy`, `memmove`,
  `memset`, `abort`. The build lists them in `guest_symbols.txt` (written by `port/tools/wasm_link.py` with
  `guest_symbols.c`, the table the loader searches). An unknown import refuses the plugin.
- **Running** (`port/shims/host_rules.c`, `port/shims/host_wasm.c`): an interpreter inside the port module. The
  module's memory is the guest's own (its pointers are guest pointers, PLW fields included); its data and a 256 KB
  stack are allocated from the port's heap at load. Calls into the game go through the function-pointer cast
  emulation (`-sEMULATE_FUNCTION_POINTER_CASTS`), which takes any signature as raw 64-bit values. The same code runs
  under node and in the wasm2c/w2c2 native build: no host imports were added.
- **Sandbox**: every load and store is checked against the port's memory, so a module cannot reach the host
  process; it can change any game state, as the rules it replaces do. A trap (bad memory access, division by zero,
  null or mistyped indirect call, unreachable) prints `[rules] <id>: trap: <reason>` and stops the game. A module
  cannot hand its own function pointers to game code.
- **Building one**: `port/tools/rules_module.py build -o rules.wasm --symbols <WASM_BOOT>/guest_symbols.txt
  SRC.c...` compiles like matched guest C (`wasm_boot.sh` flags, EE float behaviour from `ee_float_ir.py`), position
  independent, and links with `wasm-ld --experimental-pic -shared`; `--symbols` checks the imports and hook types
  against that build. `rules_module.py extract <WASM_BOOT>/src/<TU>.c <name>_vanilla` prints a TU's declarations
  and one function, the starting point of an override (the build copy already has `live_args.py`, `wasm_fix.py`
  and the hook split applied). Overrides are edited copies of matched functions, so a change to `src/` that a
  module copied is not seen by that module until it is rebuilt.
- **Tests**: `make -C port wasmtest` runs `port/tests/wasm_fixture.c` natively and interpreted (equal results,
  traps reported); `port/tools/test_rule_hooks.py` checks the split; `port/tests/test_host_plugin.c` the manifest.
- **Limits**: wasm32 port only (the 64-bit builds refuse a module); no SIMD, threads, exceptions or multiple
  results; one gameplay plugin, so one module. Interpreted code runs in the order of 10-30× slower than the port's
  own; the hooks run a few times a frame (UNVERIFIED: frame time not measured with every hook overridden).

**CvS2 PRO** (`cvs2-pro`): Capcom vs. SNK 2 PRO by Justin Gibbins
(https://romhackplaza.org/romhacks/capcom-vs-snk-2-pro-playstation-2/), as a gameplay plugin: 41 AFS02 entries, 78
data patches and a rule module overriding 13 rule hooks (docs/pro-rules.md), all built outside this
repository. Nothing disc-derived and no PRO code is committed here. Install it in `<save dir>/plugins/cvs2-pro` and
enable it in `plugins.json`.

## Texture packs (P114)

A texture pack is a plugin folder with `kind: "texture-pack"`, the HD pipeline's `manifest.json` and one
`<key>.png` per P113 key (catalogue keys: `tex/afs02_000_0`, `ss/349/chars/0000_64x64`). The pipeline writes the
pack's `plugin.json` with every manifest rewrite (`hd_coord.py manifest`, docs/hd-pipeline.md), keeping fields
edited by hand. Pack pixels are disc-derived: a pack is never committed.

`texture_pack` object:

| Field | Values | Meaning |
|---|---|---|
| `scale` | whole number 2-8 | every PNG is scale x its original's size |
| `content` | `recipe-built` (default from the pipeline), `art` | `art` when any file is a manual import |
| `manifest` | file name, default `manifest.json` | the per-key manifest in the pack folder |

`manifest.json` (schema 1, docs/hd-pipeline.md "Pack manifest"): `entries` maps each key to its record; the player
reads `post_sha256` (sha256 of the PNG file) and ignores the other fields. Keys are relative paths of
`[A-Za-z0-9_.-/]` with no `..`.

The host (port/tools/wasm_host_texpack.c, P198) refuses the whole pack, with a message in the log, when `plugin.json`
fails the checks every plugin gets or has no `scale` 2-8, the manifest is missing, not JSON, of a newer schema, without
`entries`, or has a bad key or `post_sha256`, or `index.json` is missing or of another schema. Otherwise an image is
read, hashed (first time) and decoded when the game first draws its texture; one that cannot be used (`file missing`,
`sha256 differs from the manifest`, `not a PNG`, `wrong size`, ...) leaves the original texture, and the first ten are
logged. Entries of class `char_sprite` are skipped: fighters stay the game's own (user, 2026-12-04).

**When it shows.** Above 1X (Options, VIDEO, RENDER SCALE). At 1X a pack does nothing: the picture is the vanilla one,
bit for bit. The texture filters apply to pack images as to the game's textures.

### Finding pack images in the game's textures (P144, P198)

A pack carries `index.json` (written by `tools/hd_pack_index.py` from the disc; run it after approvals change the pack).
Per key it lists tiles `[x, y, w, h, hash]`: hash = FNV-1a 64 over the tile's palette indices, one byte a texel, after
`w & 255, w >> 8, h & 255, h >> 8`; one-index (blank) tiles are left out.
- `tex/...` TIM2 pictures: one tile, the whole picture, found at the texture's origin.
- `ss/...` sprite chars: one tile per 16 x 16 cell (8 x 8 when the char is not a multiple of 16). The sprite cache
  stores chars as cells in its T4 128 x 128 pages, each aligned to its size.

After creating a T4/T8 texture the module tells the host what it came from (`port_hal_host_texture_source`: pixels,
rectangle, CLUT). The host hashes the origin regions (sizes w, h with w <= W < 2w, likewise h) and, for T4, every aligned
cell. On a hit the pack image is drawn over a scale x copy of the texture (the SCALE filter's passes, then nearest):
- Indexed PNGs take the live CLUT, so palette swaps stay live.
- RGB(A) PNGs keep their own colours. Several keys can share the same indices with other palettes (258 sets in the HD
  pack): the image nearest the live texture's colours (a 4 x 4 grid of means) is drawn, or the original when none is near.
- Their alpha follows the live texture. The exports wrote the disc's CLUT alpha a as min(255, 2a), but the game halves it
  on loading (`flPS2ConvertAlpha`), so translucent panels came out twice as opaque; each texel's block is now scaled to
  the live alpha around it.

Images are decoded on 1-4 worker threads; until one is ready the original is drawn. Making and uploading enlarged
textures stops after 5 ms in a frame and goes on in the next. Decoded images are cached (`CVS2_TEXPACK_CACHE_MB`, default
512), enlarged textures up to 1 GB on the GPU. P68 fight at 4X: frame times with and without the HD pack do not differ.
`CVS2_TEXPACK_DEBUG=1` logs each match and its colour difference; `CVS2_TEXPACK_SYNC=1` waits for the images (tests). The
CPU raster never uses a pack.

`tools/hd_test_pack.py --out DIR --sets 349,397 --classes stage,hud_font,effect [--drop-every N]` builds a test
pack from the disc (Scale2x twice on the indices, indexed PNGs) for checking substitution without AI art.

`tools/hd_build_pack.py RECIPE.toml --iso IMAGE` builds a pack (content `recipe-built`) on the player's computer from a
recipe pack, a text file without pixels (P125, docs/hd-pipeline.md "Recipe packs").

At most one texture pack is active: the first enabled by id that loads; others are logged as not used. For a pack in a
dev folder, set `CVS2_PLUGIN_DIR` to the folder that holds it.

Tests: `make -C port test` (port/tools/test_texpack.py: PNG reader, matching, colours, alpha, refusals on generated
packs, with sanitizers), `videotest` (a pack changes the 2X picture, not the 1X one), `launchertest`, and the native
`test_host_plugin`, `test_host_wasm`.
