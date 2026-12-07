/* P198: texture packs on the host side of the native game (docs/plugins.md "Texture packs"). Frame thread only; PNGs
 * are read, checked and decoded on worker threads. */
#ifndef WASM_HOST_TEXPACK_H
#define WASM_HOST_TEXPACK_H
#include <stddef.h>
#include <stdint.h>

/* The first enabled texture pack by id that loads (<save_dir>/plugins.json; plugin_root NULL: <save_dir>/plugins).
   Refusals and packs not used are logged. Returns the pack's scale, 0 = no pack. */
int texpack_load(const char *save_dir, const char *plugin_root);
void texpack_unload(void);
int texpack_scale(void);

/* The pack images of a texture the game uploads: texels rx, ry, rw x rh of a T8 (psm 0x13) or T4 (0x14) image
   `stride` texels wide; pix is the first of the rh rows (whole rows), clut in GS format cpsm. NULL = none. */
typedef struct TexPackTex TexPackTex;
TexPackTex *texpack_match(const uint8_t *pix, int stride, int psm, int rx, int ry, int rw, int rh, const uint8_t *clut, int cpsm);
/* The texture at pack scale (malloc'd RGBA8, GS alpha); texels without a pack image are Scale2x'd `passes` times, then
   repeated. 1 = made, 0 = images still being read, -1 = none of its images can be used. */
int texpack_make(void *tex, int passes, uint32_t **out);
void texpack_drop(void *tex);

typedef struct { uint32_t *rgba; uint8_t *idx; int w, h; } TexPackPng;   /* idx: palette images keep their indices */
const char *texpack_png(const uint8_t *data, size_t n, TexPackPng *out);   /* NULL, or why it cannot be read */
uint64_t texpack_hash(const uint8_t *idx, size_t stride, int w, int h);
#endif
