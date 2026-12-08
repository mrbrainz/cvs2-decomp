/* flib draw front end over the renderer HAL (P60).
 *
 * PORT_GPU=1 (or port_gpu_enable) routes every native draw through PortHalGpu instead of the CPU rasteriser:
 * host_draw.c builds the batches in sprite() / port_draw_triangle_x() (so flps0F00, flps0D00, flps0600, sprite sets
 * and clay all follow), host_render.c sends flClear / flFlip here. This file owns the frame lifecycle and the
 * texture cache. The CPU path stays the reference: with PORT_HEADLESS (or PORT_GPU_READBACK=1) every flip reads
 * the GPU frame back into port_framebuffer(), so the existing dumps and tests see the GPU result.
 * PORT_GPU_SCALE=s sets the render-target scale (readback only at scale 1).
 *
 * Textures: the key is a hash of the source bytes (+ CLUT, size, formats, rectangle), computed on every bind (the
 * sprite-set cache rewrites the same memory with other tiles inside a frame, so pointers cannot be memoised);
 * the RGBA expansion is done by the caller (host_draw.c knows the Sampler) only on a miss.
 */
#include "port_hal.h"
#include "port_gfx.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>


#define FB_W (flWidth + 2 * port_wide)   /* P145 */
static int s_state = -1;          /* -1 unknown, 0 off, 1 on */
static const PortHalGpu *s_gpu;
static int s_in_frame, s_first = 1, s_readback, s_reupload;
static int s_clear_only, s_readback_hash_valid;
static uint64_t s_readback_hash;
static uint32_t s_fb_tex;   /* readback mode: port_framebuffer() re-uploaded at the next draw after a sync */
uint32_t *port_framebuffer_raw(void);
static float s_scale = 1.0f;

#define CACHE_MAX 1024
typedef struct { uint64_t hash; uint32_t handle; int w, h; uint32_t last_frame; } CacheEnt;
static CacheEnt s_cache[CACHE_MAX];
static int s_ncache;
static uint32_t s_frame;

static uint64_t s_stat_hits, s_stat_miss;
static uint64_t fnv(uint64_t h, const void *p, size_t n);
const PortHalGpu *port_hal_gpu_import(void);   /* host_gpu_import.c */

static uint64_t frame_hash(const uint32_t *fbp) {
    return fnv(1469598103934665603ull, fbp, (size_t)FB_W * flHeight * 4);
}

static void readback_complete(void) {
    uint32_t *fbp = port_framebuffer_raw();
    size_t n = (size_t)FB_W * flHeight;
    /* The CPU flClear buffer uses alpha 0xFF; the RGBA8 HAL target keeps GS
       alpha 0x80. Restore the CPU-facing byte only while a clear is the last draw. */
    if (s_clear_only) for (size_t i = 0; i < n; i++) fbp[i] |= 0xFF000000u;
    s_readback_hash = frame_hash(fbp);
    s_readback_hash_valid = 1;
    s_reupload = 1;
}

int port_gpu_enable(int on) {
    if (!on) { s_state = 0; return 1; }
    s_gpu = port_hal_gpu_sdl3();
    if (!s_gpu) s_gpu = port_hal_gpu_import();   /* P165: wasm module, the host serves the HAL */
    if (!s_gpu) { fprintf(stderr, "[gpu] SDL3 GPU backend not built in; CPU path\n"); s_state = 0; return 0; }
    const char *h = getenv("PORT_HEADLESS"), *rb = getenv("PORT_GPU_READBACK"), *sc = getenv("PORT_GPU_SCALE");
    int headless = h && *h && *h != '0';
    s_scale = sc ? (float)atof(sc) : 1.0f;
    if (s_scale <= 0) s_scale = 1.0f;
    s_readback = (headless || (rb && *rb && *rb != '0')) && s_scale == 1.0f;
    PortHalTargetDesc d = { flWidth ? flWidth : 640, flHeight ? flHeight : 448, s_scale, 0, headless != 0, "Capcom vs. SNK 2 (GPU)" };
    if (!s_gpu->create(&d)) { fprintf(stderr, "[gpu] backend create failed; CPU path\n"); s_state = 0; return 0; }
    fprintf(stderr, "[gpu] %s (%s) %dx%d scale %.2f%s\n", s_gpu->name, s_gpu->driver(), d.width, d.height, s_scale,
            s_readback ? " readback" : "");
    s_state = 1;
    s_reupload = s_readback;
    s_readback_hash_valid = 0;
    s_clear_only = 0;
    return 1;
}

int port_gpu_active(void) {
    if (s_state < 0) {
        const char *e = getenv("PORT_GPU");
        s_state = 0;
        if (e && *e && *e != '0') port_gpu_enable(1);
    }
    return s_state == 1;
}

static void full_sprite(uint32_t rgba_gs, int colour, int depth) {
    PortHalState st; PortHalVertex v[2];
    memset(&st, 0, sizeof st); memset(v, 0, sizeof v);
    st.atst = PORT_HAL_ATST_ALWAYS; st.ztst = PORT_HAL_Z_ALWAYS; st.zwrite = depth ? 1 : 0;
    st.colour_mask = colour ? 0 : 0xFFFFFFFFu;
    st.sx1 = (int16_t)(FB_W - 1); st.sy1 = (int16_t)(flHeight - 1);
    v[1].x = (float)FB_W; v[1].y = (float)flHeight; v[0].q = v[1].q = 1; v[0].fog = v[1].fog = 255;
    v[1].r = (uint8_t)rgba_gs; v[1].g = (uint8_t)(rgba_gs >> 8); v[1].b = (uint8_t)(rgba_gs >> 16); v[1].a = (uint8_t)(rgba_gs >> 24);
    port_hal_submit(PORT_HAL_SPRITES, &st, v, 2);
}

/* 0xAARRGGBB clear colour -> GS RGBA bytes; alpha 0x80 (the CPU fill writes 0xFF; the frame alpha is not shown). */
static uint32_t clear_rgba(unsigned argb) {
    return ((argb >> 16) & 0xFF) | (argb & 0xFF00) | (argb & 0xFF) << 16 | 0x80000000u;
}

static void ensure_frame(void) {
    if (s_in_frame) return;
    s_gpu->begin_frame(s_first != 0, 0);   /* later frames LOAD: the target persists like the CPU frame buffer */
#if defined(__wasm__)
    {   /* P145: the host may have changed the frame's width (a new, black target) */
        const int was = port_wide;
        port_wide_begin_frame();
        if (port_wide != was) {
            if (s_fb_tex) s_gpu->texture_destroy(s_fb_tex);
            s_fb_tex = 0;
            s_reupload = 0;
        }
    }
#endif
    s_first = 0;
    port_hal_submit_begin(s_gpu);
    s_in_frame = 1;
    if (s_reupload) {
        /* CPU code may have written the frame buffer since the readback: start from it (opaque copy, Z kept) */
        PortHalState st; PortHalVertex v[2];
        const uint32_t *fbp = port_framebuffer_raw();
        s_reupload = 0;
        /* A read-only CPU inspection must not copy the capped readback alpha
           over the persistent GPU target. Upload only if the CPU changed bytes. */
        if (!s_readback_hash_valid || frame_hash(fbp) != s_readback_hash) {
            s_clear_only = 0;
            if (!s_fb_tex) s_fb_tex = s_gpu->texture_create(FB_W, flHeight, fbp);
            else s_gpu->texture_update(s_fb_tex, fbp);
            memset(&st, 0, sizeof st); memset(v, 0, sizeof v);
            st.texture = s_fb_tex; st.tfx = 1; st.tcc = 1; st.clamp_u = st.clamp_v = 1;
            st.atst = PORT_HAL_ATST_ALWAYS; st.ztst = PORT_HAL_Z_ALWAYS;
            st.sx1 = (int16_t)(FB_W - 1); st.sy1 = (int16_t)(flHeight - 1);
            v[1].x = (float)FB_W; v[1].y = (float)flHeight; v[1].u = v[1].v = 1; v[0].q = v[1].q = 1;
            v[0].fog = v[1].fog = 255; v[1].r = v[1].g = v[1].b = v[1].a = 0x80;
            port_hal_submit(PORT_HAL_SPRITES, &st, v, 2);
        }
    }
}

void port_gpu_submit(PortHalPrim prim, const PortHalState *st, const PortHalVertex *v, uint32_t n) {
    ensure_frame();
    s_clear_only = 0;
    port_hal_submit(prim, st, v, n);
}

/* Readback mode: finish the queued draws and read the target into port_framebuffer() (no-op otherwise). */
void port_gpu_sync(void) {
    int w, h;
    if (!s_readback) return;
    /* A CPU write can precede the first HAL draw, when there is no queued
       frame to read back. The next draw must still upload that CPU buffer. */
    if (!s_in_frame) { s_reupload = 1; return; }
    port_hal_submit_end();
    s_gpu->end_frame(port_framebuffer_raw(), &w, &h);
    s_in_frame = 0;
    readback_complete();
}

/* flClear (host_render.c): mode 0 Z only, 1 colour and Z. */
void port_gpu_clear(int mode, unsigned argb) {
    ensure_frame();
    if (mode == 0) full_sprite(clear_rgba(argb), 0, 1);
    else if (mode == 1) { full_sprite(clear_rgba(argb), 1, 1); s_clear_only = 1; }
}

/* flFlip: finish and show (or read back) the frame. */
void port_gpu_flip(void) {
    ensure_frame();
    port_hal_submit_end();
    int w = 0, h = 0;
    s_gpu->end_frame(s_readback ? port_framebuffer_raw() : NULL, &w, &h);
    s_in_frame = 0;
    if (s_readback) readback_complete();
    s_frame++;
    if (getenv("PORT_GPU_STATS") && (s_frame % 60) == 0)
        fprintf(stderr, "[gpu] frame %u textures %d hits %llu misses %llu\n", s_frame, s_ncache,
                (unsigned long long)s_stat_hits, (unsigned long long)s_stat_miss);
}

/* FNV-style over 8-byte words (P167: byte steps were most of a fight frame's texture lookups), bytes for the tail */
static uint64_t fnv(uint64_t h, const void *p, size_t n) {
    const unsigned char *b = p;
    size_t i = 0;
    for (; i + 8 <= n; i += 8) {
        uint64_t w;
        memcpy(&w, b + i, 8);
        h = (h ^ w) * 1099511628211ull;
        h ^= h >> 29;
    }
    for (; i < n; i++) h = (h ^ b[i]) * 1099511628211ull;
    return h;
}

/* Texture handle for a source image. src_bytes/clut_bytes: sizes to hash; expand(ctx, out) fills rw*rh RGBA8
 * (GS alpha) on a miss. Returns 0 on failure. */
/* P167: the stage's clay binds the same texture for every triangle, and hashing it each time cost about 130 ms a
 * fight frame. A lookup with the same source, rectangle and formats as a recent one, and no texture call since
 * (port_tex_epoch, host_tex.c), reuses that one's hash. */
extern unsigned port_tex_epoch;
typedef struct { const void *pix, *clut; size_t sb, cb; int key[8]; unsigned epoch; uint64_t hash; } TexMemo;
static TexMemo s_memo[8];
static int s_memo_next;
uint32_t port_gpu_texture(const void *pix, size_t src_bytes, const void *clut, size_t clut_bytes, int w, int h, int psm,
                          int cpsm, int rx, int ry, int rw, int rh, void (*expand)(const void *ctx, uint32_t *out),
                          const void *ctx) {
    uint64_t hash;
    int i;
    const int key[8] = { w, h, psm, cpsm, rx, ry, rw, rh };
    for (i = 0; i < 8; i++) {
        const TexMemo *m = &s_memo[i];
        if (m->pix == pix && m->sb == src_bytes && m->clut == clut && m->cb == clut_bytes && m->epoch == port_tex_epoch &&
            !memcmp(m->key, key, sizeof key)) {
            for (int k = 0; k < s_ncache; k++)
                if (s_cache[k].hash == m->hash) { s_cache[k].last_frame = s_frame; s_stat_hits++; return s_cache[k].handle; }
            break;   /* evicted: hash again */
        }
    }
    {
        TexMemo *m = &s_memo[s_memo_next++ & 7];
        hash = fnv(1469598103934665603ull, key, sizeof key);
        hash = fnv(hash, pix, src_bytes);
        if (clut) hash = fnv(hash, clut, clut_bytes);
        m->pix = pix; m->sb = src_bytes; m->clut = clut; m->cb = clut_bytes; memcpy(m->key, key, sizeof key);
        m->epoch = port_tex_epoch; m->hash = hash;
    }
    for (i = 0; i < s_ncache; i++)
        if (s_cache[i].hash == hash) { s_cache[i].last_frame = s_frame; s_stat_hits++; return s_cache[i].handle; }
    s_stat_miss++;
    uint32_t *rgba = malloc((size_t)rw * rh * 4);
    if (!rgba) return 0;
    expand(ctx, rgba);
    if (s_ncache == CACHE_MAX) {   /* evict the least recently used; never one drawn this frame (queued draws use it) */
        int lru = -1;
        for (i = 0; i < s_ncache; i++)
            if (s_cache[i].last_frame < s_frame && (lru < 0 || s_cache[i].last_frame < s_cache[lru].last_frame)) lru = i;
        if (lru < 0) { free(rgba); return 0; }
        s_gpu->texture_destroy(s_cache[lru].handle);
        s_cache[lru] = s_cache[--s_ncache];
    }
    uint32_t handle = s_gpu->texture_create(rw, rh, rgba);
    free(rgba);
    if (!handle) return 0;
    if (clut && s_gpu->texture_source) s_gpu->texture_source(handle, pix, w, psm, rx, ry, rw, rh, clut, cpsm);   /* P198 */
    CacheEnt e = { hash, handle, rw, rh, s_frame };
    s_cache[s_ncache++] = e;
    return handle;
}
