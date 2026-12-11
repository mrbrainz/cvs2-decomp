/* PSP Live GE 2D/3D Graphics Bridge (clang o32).
 *
 * Routes port/shims/host_draw.c and port/shims/host_render.c through
 * psp_gu_2d, psp_tex_ge, and psp_gu_mesh when !port_psp_fast_boot.
 * All large tables/caches are heap-allocated in psp_gpu_bridge_init()
 * so static .bss remains minimal (< 1 KB).
 */
#include "psp_vol.h"
#include "psp_power.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "psp_gpu_bridge.h"
#include "psp_prof.h"
#include "psp_gu_shim.h"
#include "psp_gu_2d.h"
#include "psp_power.h"
#include "psp_saveui.h"
#include "psp_ss.h"
#include "psp_tex_ge.h"
#include "psp_gu_mesh.h"
#include "psp_platform.h"
#include "port_gfx.h"

void *flPS2GetSystemBuffAdrs(int h);
size_t port_sampler_size(void);
extern unsigned char flPs2State[];

__attribute__((weak)) int psp_prof_fine(void) { return 0; }
__attribute__((weak)) uint64_t psp_prof_now(void) { return 0; }
__attribute__((weak)) void psp_prof_add(int slot, const char *label, uint64_t us) {
    (void)slot; (void)label; (void)us;
}

#define TEX_CACHE_SLOTS 256
#define IDX_HT_SIZE     512
#define IDX_HT_MASK     (IDX_HT_SIZE - 1)

typedef struct {
    uint32_t    hash;
    uint32_t    tex_epoch;
    const void *pix;
    const void *clut;
    int         w, h, psm, cpsm;
    int         rx, ry, rw, rh;
    int         tw, th;
    int         ge_psm;
    int         clut_ncolors;
    void       *tex_buf;
    size_t      buf_cap;
    uint32_t   *clut_buf;
    size_t      clut_cap;
    uint8_t     valid;
    uint8_t     dirty;
    uint8_t     pal_dirty;
    uint8_t     needs_rehash;
} TexCacheEntry;

extern int port_psp_fast_boot;
void port_wide_begin_frame(void);
void port_wide_sides(void);
unsigned port_wide_clear(unsigned argb);

static TexCacheEntry *g_cache;
static int16_t       *g_idx_ht;
/* Image and palette address of each slot (0 = empty): the scans read these 2 KB, not the 25 KB of entries. */
static uint32_t       g_key[TEX_CACHE_SLOTS][2];
static uint32_t       g_used[TEX_CACHE_SLOTS];   /* g_lru_clock of the last use */
static uint32_t g_lru_clock;
static uint32_t g_draws;
static uint32_t g_tex_uploads;
static uint32_t g_invalidations;
static uint32_t g_flips;
static uint32_t g_late;   /* frames shown a vblank or more late */
static uint32_t g_last_bound_tex;
static int      g_active;
static int      g_drawlog;
static int      g_shot;
static int      g_no_frame_skip;
static int16_t  g_last_sx0, g_last_sy0, g_last_sx1, g_last_sy1;
static int      g_scissor_valid;
static uint64_t g_last_gs_alpha;
static uint32_t g_last_gs_test;
static int      g_last_abe, g_last_zwrite, g_last_linear, g_last_clamp_u, g_last_clamp_v;
static int      g_hal_state_valid;
static int      g_ss_state;     /* the hal state is psp_gpu_bridge_ss_state's */
static int      g_tri_state;    /* the hal state is the last psp_gpu_bridge_triangle's */
static int      g_mesh_state;   /* the hal state is the last model's */

static int env_truthy(const char *name)
{
    const char *e = getenv(name);
    return (e && *e && *e != '0') ? 1 : 0;
}

static uint32_t fnv1a_bytes(uint32_t h, const void *p, size_t n)
{
    const uint8_t *b = (const uint8_t *)p;
    size_t i = 0;
    uint32_t w;
    for (; i + 4 <= n; i += 4) {
        memcpy(&w, b + i, 4);
        h = (h ^ w) * 16777619u;
    }
    for (; i < n; i++) {
        h = (h ^ (uint32_t)b[i]) * 16777619u;
    }
    return h;
}

static uint8_t g_alpha_lut[256];

static inline uint8_t alpha_expand_fast(uint8_t ps2_alpha)
{
    return g_alpha_lut[ps2_alpha];
}

static inline uint32_t gs_col_to_abgr_u32(uint8_t r, uint8_t g, uint8_t b, uint8_t a)
{
    uint32_t cr = alpha_expand_fast(r);
    uint32_t cg = alpha_expand_fast(g);
    uint32_t cb = alpha_expand_fast(b);
    uint32_t ca = alpha_expand_fast(a);
    return (ca << 24) | (cr << 16) | (cg << 8) | cb;
}

void psp_gpu_bridge_init(int color16)
{
    int a;
    if (g_active) return;

    for (a = 0; a < 256; a++) {
        unsigned v = ((unsigned)a * 255u + 64u) >> 7;
        g_alpha_lut[a] = (uint8_t)(v > 255u ? 255u : v);
    }

    g_cache = (TexCacheEntry *)calloc(TEX_CACHE_SLOTS, sizeof(TexCacheEntry));
    g_idx_ht = (int16_t *)calloc(IDX_HT_SIZE, sizeof(int16_t));
    if (!g_cache || !g_idx_ht) {
        free(g_cache); g_cache = NULL;
        free(g_idx_ht); g_idx_ht = NULL;
        return;
    }

    psp_gu_2d_init(color16);
    psp_gu_mesh_init();
    psp_gu_2d_begin_frame();

    g_lru_clock      = 0;
    g_draws          = 0;
    g_tex_uploads    = 0;
    g_flips          = 0;
    g_last_bound_tex = 0;
    g_scissor_valid  = 0;
    g_hal_state_valid = 0;
    g_drawlog        = env_truthy("DRAWLOG");
    g_shot           = getenv("SHOT_AT") != NULL;
    g_no_frame_skip  = env_truthy("NO_FRAME_SKIP");
    g_active         = 1;
}

/* P233: the volatile pool is about to be given back (save dialog, sleep). GE idle, every cached texture
   forgotten (the bridge looks textures up on each draw, so they are made again), pool memory dropped. */
void psp_vol_drop_caches(void)
{
    int i;
    if (!g_active) return;
    psp_power_edram_lost();   /* GE synced, psp_tex_ge slots dirty, meshes reset: as after a dialog */
    psp_tex_ge_drop_pool();
    if (g_cache) {
        for (i = 0; i < TEX_CACHE_SLOTS; i++) {
            TexCacheEntry *e = &g_cache[i];
            if (e->tex_buf && psp_vol_owns(e->tex_buf)) { e->tex_buf = NULL; e->buf_cap = 0; }
            if (e->clut_buf && psp_vol_owns(e->clut_buf)) { e->clut_buf = NULL; e->clut_cap = 0; }
            e->valid = 0;
        }
    }
    if (g_idx_ht) memset(g_idx_ht, 0, IDX_HT_SIZE * sizeof *g_idx_ht);
    memset(g_key, 0, sizeof g_key);
    memset(g_used, 0, sizeof g_used);
    g_last_bound_tex = 0;
    g_hal_state_valid = 0;
}

void psp_gpu_bridge_shutdown(void)
{
    int i;
    if (!g_active) return;

    if (g_cache) {
        for (i = 0; i < TEX_CACHE_SLOTS; i++) {
            psp_vol_free(g_cache[i].tex_buf);
            g_cache[i].tex_buf = NULL;
            psp_vol_free(g_cache[i].clut_buf);
            g_cache[i].clut_buf = NULL;
        }
        free(g_cache);
        g_cache = NULL;
    }
    free(g_idx_ht);
    g_idx_ht = NULL;
    memset(g_key, 0, sizeof g_key);
    memset(g_used, 0, sizeof g_used);

    psp_gu_mesh_shutdown();
    psp_gu_2d_shutdown();
    g_last_bound_tex = 0;
    g_scissor_valid  = 0;
    g_hal_state_valid = 0;
    g_active         = 0;
}

int port_gpu_active(void)
{
    return (g_active && !port_psp_fast_boot) ? 1 : 0;
}

void port_gpu_sync(void)
{
    if (!port_gpu_active()) return;
    psp_gu_2d_flush();
}

void port_hal_decode_alpha(uint64_t a, bool abe, PortHalState *st)
{
    if (!st) return;
    st->blend     = abe ? 1 : 0;
    st->blend_a   = (uint8_t)(a & 3u);
    st->blend_b   = (uint8_t)((a >> 2) & 3u);
    st->blend_c   = (uint8_t)((a >> 4) & 3u);
    st->blend_d   = (uint8_t)((a >> 6) & 3u);
    st->blend_fix = (uint8_t)((a >> 32) & 0xFFu);
    if (st->blend_a == 3) st->blend_a = PORT_HAL_SEL_ZERO;
    if (st->blend_b == 3) st->blend_b = PORT_HAL_SEL_ZERO;
    if (st->blend_d == 3) st->blend_d = PORT_HAL_SEL_ZERO;
    if (st->blend_c == 3) st->blend_c = 2;
}

void port_hal_decode_test(uint64_t t, PortHalState *st)
{
    if (!st) return;
    st->atst  = (t & 1u) ? (uint8_t)((t >> 1) & 7u) : PORT_HAL_ATST_ALWAYS;
    st->aref  = (uint8_t)((t >> 4) & 0xFFu);
    st->afail = (uint8_t)((t >> 12) & 3u);
    st->ztst  = (t & 0x10000u) ? (uint8_t)((t >> 17) & 3u) : PORT_HAL_Z_ALWAYS;
}

void port_gpu_clear(int mode, unsigned argb)
{
    if (!port_gpu_active()) return;
    if (mode == 0) port_wide_sides();
    else if (mode == 1) argb = port_wide_clear(argb);   /* the stage's own, before it draws */
    psp_gu_2d_clear(mode, (uint32_t)argb);
}

/* psp_gu_2d_copy_columns for host_wide.c */
void psp_gpu_bridge_copy_columns(float d0, float d1, float s0, float s1, int gaps)
{
    psp_gu_2d_copy_columns(d0, d1, s0, s1, gaps);
    g_hal_state_valid = g_mesh_state = g_ss_state = g_tri_state = 0;
    g_last_bound_tex = 0;
}

static int next_pow2(int v)
{
    int p = 8;
    while (p < v && p < 512) p <<= 1;
    return p;
}

/* SHOT_AT=f1,f2,...: write the finished frame f as raw EDRAM pixels to
 * shot_<f>.raw in the game folder (512 x 272, 2 or 4 bytes a pixel), so the
 * same frame can be compared between hardware and PPSSPP. With SHOT_NOSYNC
 * the file holds frame f-1. */
static void shot_frame(void)
{
    const char *e = getenv("SHOT_AT");
    PspGeEdramLayout l;
    char name[256];
    const char *dir;
    FILE *f;
    if (!e) return;
    while (*e) {
        char *end;
        unsigned long n = strtoul(e, &end, 10);
        if (end == e) return;
        if (n == g_flips) break;
        e = (*end == ',') ? end + 1 : end;
        if (!*e) return;
    }
    if (!*e) return;
    /* SHOT_NOSYNC=1: leave the GE drawing this frame (as in play) and take
     * the frame shown before it, once the GE is done with that one. */
    if (getenv("SHOT_NOSYNC")) psp_gu_present_wait();
    else psp_gu_sync(0, 0);
    psp_tex_ge_get_layout(&l);
    dir = getenv("SHOT_DIR");
    snprintf(name, sizeof name, "%sshot_%u.raw", dir ? dir : "", (unsigned)g_flips);
    f = fopen(name, "wb");
    if (!f) { printf("[shot] cannot write %s\n", name); return; }
    {   /* through RAM: the USB driver (host0:) cannot read EDRAM */
        const uint8_t *src = (const uint8_t *)(uintptr_t)(PSP_GE_EDRAM_UNCACHED + psp_gu_shown());
        size_t row = 512u * (l.color16 ? 2u : 4u);
        uint8_t *tmp = (uint8_t *)malloc(row * 8u);
        int y;
        for (y = 0; tmp && y < 272; y += 8) {
            memcpy(tmp, src + (size_t)y * row, row * 8u);
            fwrite(tmp, 1, row * 8u, f);
        }
        free(tmp);
    }
    fclose(f);
    printf("[shot] %s\n", name);
}

void port_gpu_flip(void)
{
    int dialog = psp_gu_2d_overlay != NULL;
    if (!port_gpu_active()) return;

    psp_gu_2d_end_frame();
    psp_saveui_tick();
    if (dialog && !psp_gu_2d_overlay) psp_power_edram_lost();
    g_last_bound_tex = 0;
    if (g_shot) shot_frame();

    if (g_drawlog && (g_flips % 60u) == 0u) {
        char buf[256];
        if (psp_tex_ge_format_drawlog(buf, sizeof(buf)) > 0) {
            printf("%s\n", buf);
        }
    }

    if (!g_no_frame_skip) {
        static unsigned last;
        unsigned vc;
        if (!g_flips || !psp_gu_present_late(last)) {
            psp_plat_wait_vblank();
            psp_gu_present_vblank();
        }
        vc = psp_plat_vcount();
        if (g_flips && vc - last > 1u) g_late++;
        last = vc;
        if (g_flips % 300u == 299u && psp_prof_on()) printf("[gpu] flip %u: %u frames late\n", (unsigned)g_flips + 1u, (unsigned)g_late);
    }

    psp_gu_2d_begin_frame();
    port_wide_begin_frame();   /* host_wide.c */
    psp_ss_frame();
    g_flips++;
}

static void invalidate_range(const void *base, size_t size)
{
    int i;
    g_invalidations++;
    if (!g_cache) return;
    if (!base || size == 0) {
        for (i = 0; i < TEX_CACHE_SLOTS; i++) {
            if (g_cache[i].valid) g_cache[i].needs_rehash = 1;
        }
        return;
    }
    uint32_t r_start = (uint32_t)(uintptr_t)base, n = (uint32_t)size;
    for (i = 0; i < TEX_CACHE_SLOTS; i++)
        if (g_key[i][0] - r_start < n || g_key[i][1] - r_start < n) g_cache[i].needs_rehash = 1;
}

static void invalidate_tex_handle(unsigned h)
{
    unsigned idx = (h & 0xFFFFu) - 1u;
    if (idx < FL_TEXTURE_MAX && flTexture[idx].used && flTexture[idx].mem) {
        void *p = flPS2GetSystemBuffAdrs(flTexture[idx].mem);
        invalidate_range(p, (size_t)flTexture[idx].size);
    }
}

static void invalidate_pal_handle(unsigned h)
{
    unsigned idx = h - 1u;
    if (idx >= FL_TEXTURE_MAX && (h >> 16) > 0u) {
        idx = (h >> 16) - 1u;
    }
    if (idx < FL_TEXTURE_MAX && flPalette[idx].used && flPalette[idx].mem) {
        void *p = flPS2GetSystemBuffAdrs(flPalette[idx].mem);
        invalidate_range(p, (size_t)flPalette[idx].size);
    }
}

int __real_flPS2CreateTextureHandle(unsigned h, unsigned flags);
int __wrap_flPS2CreateTextureHandle(unsigned h, unsigned flags)
{
    invalidate_tex_handle(h);
    return __real_flPS2CreateTextureHandle(h, flags);
}

int __real_flPS2CreatePaletteHandle(unsigned h, unsigned flags);
int __wrap_flPS2CreatePaletteHandle(unsigned h, unsigned flags)
{
    invalidate_pal_handle(h >> 16);
    return __real_flPS2CreatePaletteHandle(h, flags);
}

unsigned __real_flCreateTextureHandle(PLContext *c, unsigned flags);
unsigned __wrap_flCreateTextureHandle(PLContext *c, unsigned flags)
{
    unsigned h = __real_flCreateTextureHandle(c, flags);
    if (h) invalidate_tex_handle(h);
    return h;
}

unsigned __real_flCreatePaletteHandle(PLContext *c, unsigned flags);
unsigned __wrap_flCreatePaletteHandle(PLContext *c, unsigned flags)
{
    unsigned h = __real_flCreatePaletteHandle(c, flags);
    if (h) invalidate_pal_handle(h);
    return h;
}

unsigned __real_flCreateTextureFromMemory(const FLThd *thd, unsigned flags);
unsigned __wrap_flCreateTextureFromMemory(const FLThd *thd, unsigned flags)
{
    unsigned h = __real_flCreateTextureFromMemory(thd, flags);
    if (h) {
        invalidate_tex_handle(h);
        if (h >> 16) invalidate_pal_handle(h >> 16);
    }
    return h;
}

int __real_flUnlockTexture(unsigned h);
int __wrap_flUnlockTexture(unsigned h)
{
    int r = __real_flUnlockTexture(h);
    if (r) invalidate_tex_handle(h);
    return r;
}

int __real_flUnlockPalette(unsigned h);
int __wrap_flUnlockPalette(unsigned h)
{
    int r = __real_flUnlockPalette(h);
    if (r) invalidate_pal_handle(h);
    return r;
}

int __real_flReleaseTextureHandle(unsigned h);
int __wrap_flReleaseTextureHandle(unsigned h)
{
    invalidate_tex_handle(h);
    return __real_flReleaseTextureHandle(h);
}

int __real_flReleasePaletteHandle(unsigned h);
int __wrap_flReleasePaletteHandle(unsigned h)
{
    invalidate_pal_handle(h);
    return __real_flReleasePaletteHandle(h);
}

static inline uint32_t cache_key_hash(const void *pix, const void *clut, int rx, int ry)
{
    uint32_t h = (uint32_t)((uintptr_t)pix >> 4) ^ (uint32_t)((uintptr_t)clut >> 3)
               ^ ((uint32_t)rx << 7) ^ ((uint32_t)ry << 13);
    h ^= h >> 16;
    h *= 2654435761u;
    return h >> 23;
}

static void idx_ht_remove(int slot)
{
    const TexCacheEntry *c = &g_cache[slot];
    uint32_t b;
    int p;
    if (!g_idx_ht) return;
    b = cache_key_hash(c->pix, c->clut, c->rx, c->ry);
    for (p = 0; p < 8; p++)   /* idx_ht_insert's places */
        if (g_idx_ht[(b + (uint32_t)p) & IDX_HT_MASK] == (int16_t)(slot + 1)) g_idx_ht[(b + (uint32_t)p) & IDX_HT_MASK] = 0;
}

static void idx_ht_insert(const void *pix, const void *clut, int rx, int ry, int slot)
{
    uint32_t b;
    int p;
    if (!g_idx_ht) return;
    b = cache_key_hash(pix, clut, rx, ry) & IDX_HT_MASK;
    for (p = 0; p < 8; p++) {
        uint32_t idx = (b + (uint32_t)p) & IDX_HT_MASK;
        if (g_idx_ht[idx] == 0 || g_idx_ht[idx] == (int16_t)(slot + 1)) {
            g_idx_ht[idx] = (int16_t)(slot + 1);
            return;
        }
    }
    g_idx_ht[b] = (int16_t)(slot + 1);
}

uint32_t port_gpu_texture(const void *pix, size_t src_bytes, const void *clut, size_t clut_bytes,
                          int w, int h, int psm, int cpsm, int rx, int ry, int rw, int rh,
                          void (*expand)(const void *ctx, uint32_t *out), const void *ctx)
{
    uint32_t hash;
    int i, slot = -1, key_slot = -1, empty_slot = -1, lru_slot = 0;
    uint32_t min_lru = UINT32_MAX;
    size_t npix, need_bytes;
    TexCacheEntry *e;

    if (!port_gpu_active() || !g_cache || !pix || rw <= 0 || rh <= 0 || !expand) {
        return 0;
    }

    /* Fast O(1) check on last-bound texture before scanning or hashing any pixels. */
    if (g_last_bound_tex > 0 && g_last_bound_tex <= TEX_CACHE_SLOTS) {
        TexCacheEntry *c = &g_cache[g_last_bound_tex - 1];
        if (c->valid && !c->needs_rehash &&
            c->pix == pix && c->clut == clut &&
            c->rx == rx && c->ry == ry && c->rw == rw && c->rh == rh &&
            c->w == w && c->h == h && c->psm == psm && c->cpsm == cpsm) {
            g_used[g_last_bound_tex - 1] = ++g_lru_clock;
            return g_last_bound_tex;
        }
    }

    /* O(1) 8-probe index table lookup before full scan. */
    if (g_idx_ht) {
        uint32_t b = cache_key_hash(pix, clut, rx, ry) & IDX_HT_MASK;
        int p;
        for (p = 0; p < 8; p++) {
            int16_t v = g_idx_ht[(b + (uint32_t)p) & IDX_HT_MASK];
            if (v == 0) continue;
            if (v > 0 && v <= TEX_CACHE_SLOTS) {
                TexCacheEntry *c = &g_cache[v - 1];
                if (c->valid &&
                    c->pix == pix && c->clut == clut &&
                    c->rx == rx && c->ry == ry && c->rw == rw && c->rh == rh &&
                    c->w == w && c->h == h && c->psm == psm && c->cpsm == cpsm) {
                    if (!c->needs_rehash) {
                        g_used[v - 1] = ++g_lru_clock;
                        return (uint32_t)v;
                    }
                    key_slot = v - 1;
                    break;
                }
            }
        }
    }

    /* Full metadata scan only if O(1) probe missed (or key_slot not yet found). */
    if (key_slot < 0) {
        for (i = 0; i < TEX_CACHE_SLOTS; i++) {
            const TexCacheEntry *c = &g_cache[i];
            if (!g_key[i][0]) {
                empty_slot = i;
                break;   /* slots fill in order and stay filled */
            }
            if (g_key[i][0] != (uint32_t)(uintptr_t)pix || g_key[i][1] != (uint32_t)(uintptr_t)clut) continue;
            if (c->pix == pix && c->clut == clut &&
                c->rx == rx && c->ry == ry && c->rw == rw && c->rh == rh &&
                c->w == w && c->h == h && c->psm == psm && c->cpsm == cpsm) {
                if (!c->needs_rehash) {
                    g_used[i] = ++g_lru_clock;
                    idx_ht_insert(pix, clut, rx, ry, i);
                    return (uint32_t)(i + 1);
                }
                key_slot = i;
                break;
            }
        }
        if (key_slot < 0 && empty_slot < 0) {
            for (i = 0; i < TEX_CACHE_SLOTS; i++) {
                if (g_used[i] < min_lru) {
                    min_lru  = g_used[i];
                    lru_slot = i;
                }
            }
        }
    }

    {
        uint64_t pt = psp_prof_fine() ? psp_prof_now() : 0;
        int meta[8] = { w, h, psm, cpsm, rx, ry, rw, rh };
        hash = fnv1a_bytes(2166136261u, meta, sizeof(meta));
        if (psm == 0x14 && !(rx & 1) && !(rw & 1) && src_bytes == (size_t)(w >> 1) * (size_t)rh) {
            /* only the region: a neighbour tile's change is not a change of this one */
            const uint8_t *row = (const uint8_t *)pix + (rx >> 1);
            int y;
            for (y = 0; y < rh; y++, row += w >> 1) hash = fnv1a_bytes(hash, row, (size_t)(rw >> 1));
        } else if (src_bytes > 0) {
            hash = fnv1a_bytes(hash, pix, src_bytes);
        }
        if (clut && clut_bytes > 0) {
            hash = fnv1a_bytes(hash, clut, clut_bytes);
        }
        if (pt) psp_prof_add(25, "  bridge fnv1a_bytes", psp_prof_now() - pt);
    }

    if (key_slot >= 0 && g_cache[key_slot].hash == hash) {
        g_cache[key_slot].needs_rehash = 0;
        g_used[key_slot] = ++g_lru_clock;
        return (uint32_t)(key_slot + 1);
    }

    /* tex_buf and clut_buf are staging copies: the GE reads psp_tex_ge's own
     * memory, which syncs the list itself before a rewrite. */
    slot = (key_slot >= 0) ? key_slot : (empty_slot >= 0 ? empty_slot : lru_slot);
    if (key_slot < 0 && g_cache[slot].valid) idx_ht_remove(slot);
    e = &g_cache[slot];

    int tw = next_pow2(rw);
    int th = next_pow2(rh);
    int ge_psm, clut_ncolors;
    size_t clut_need;
    if (rw > tw || rh > th) {
        return 0;
    }

    if (psm == 0x13 && clut != NULL && (cpsm == 0 || cpsm == 1 || cpsm == 2) && rw <= 512 && rh <= 512) {
        ge_psm       = GU_PSM_T8;
        clut_ncolors = 256;
        need_bytes   = (size_t)tw * (size_t)th;
        clut_need    = 256u * 4u;
    } else if (psm == 0x14 && clut != NULL && (cpsm == 0 || cpsm == 1 || cpsm == 2) && (rx & 1) == 0 && rw <= 512 && rh <= 512) {
        ge_psm       = GU_PSM_T4;
        clut_ncolors = 16;
        need_bytes   = (size_t)(tw >> 1) * (size_t)th;
        clut_need    = 16u * 4u;
    } else if (psm == 2 && rw <= 512 && rh <= 512) {
        ge_psm       = GU_PSM_5551;
        clut_ncolors = 0;
        need_bytes   = (size_t)tw * (size_t)th * 2u;
        clut_need    = 0;
    } else {
        ge_psm       = GU_PSM_8888;
        clut_ncolors = 0;
        npix         = (size_t)tw * (size_t)th;
        need_bytes   = npix * 4u;
        clut_need    = 0;
    }

    /* P233: staging in the volatile pool on a PSP-1000 (the heap otherwise); rewritten below, so not copied */
    if (e->buf_cap < need_bytes) {
        void *nb = psp_vol_alloc(need_bytes);
        if (!nb) return 0;
        psp_vol_free(e->tex_buf);
        e->tex_buf = nb;
        e->buf_cap = need_bytes;
    }
    if (clut_need > 0 && e->clut_cap < clut_need) {
        uint32_t *nc = (uint32_t *)psp_vol_alloc(clut_need);
        if (!nc) return 0;
        psp_vol_free(e->clut_buf);
        e->clut_buf = nc;
        e->clut_cap = clut_need;
    }

    uint64_t pt_copy = psp_prof_fine() ? psp_prof_now() : 0;
    if (ge_psm == GU_PSM_T8) {
        if (rw == tw && rh == th && w == tw && rx == 0) {
            memcpy(e->tex_buf, pix, need_bytes);
        } else {
            int y;
            if (rw < tw || rh < th) memset(e->tex_buf, 0, need_bytes);
            for (y = 0; y < rh; y++) {
                memcpy((uint8_t *)e->tex_buf + (size_t)y * (size_t)tw,
                       (const uint8_t *)pix + (size_t)y * (size_t)w + (size_t)rx,
                       (size_t)rw);
            }
        }
    } else if (ge_psm == GU_PSM_T4) {
        int src_row_bytes = w >> 1;
        int dst_row_bytes = tw >> 1;
        int rx_bytes      = rx >> 1;
        int copy_bytes    = rw >> 1;
        if (rw == tw && rh == th && w == tw && rx == 0) {
            memcpy(e->tex_buf, pix, need_bytes);
        } else {
            int y;
            if (rw < tw || rh < th) memset(e->tex_buf, 0, need_bytes);
            for (y = 0; y < rh; y++) {
                const uint8_t *sr = (const uint8_t *)pix + (size_t)y * (size_t)src_row_bytes + (size_t)rx_bytes;
                uint8_t *dr       = (uint8_t *)e->tex_buf + (size_t)y * (size_t)dst_row_bytes;
                if (copy_bytes > 0) memcpy(dr, sr, (size_t)copy_bytes);
                if (rw & 1) dr[copy_bytes] = (uint8_t)(sr[copy_bytes] & 0x0Fu);
            }
        }
    } else if (ge_psm == GU_PSM_5551) {
        if (rw == tw && rh == th && w == tw && rx == 0) {
            memcpy(e->tex_buf, pix, need_bytes);
        } else {
            int y;
            if (rw < tw || rh < th) memset(e->tex_buf, 0, need_bytes);
            for (y = 0; y < rh; y++) {
                memcpy((uint8_t *)e->tex_buf + (size_t)y * (size_t)tw * 2u,
                       (const uint8_t *)pix + ((size_t)y * (size_t)w + (size_t)rx) * 2u,
                       (size_t)rw * 2u);
            }
        }
    } else if (psm == 0 && rw <= 512 && rh <= 512) {
        uint32_t *rgba = (uint32_t *)e->tex_buf;
        if (rw < tw || rh < th) memset(rgba, 0, need_bytes);
        for (int y = 0; y < rh; y++) {
            const uint8_t *src_row = (const uint8_t *)pix + ((size_t)y * (size_t)w + (size_t)rx) * 4u;
            uint32_t *dst_row = rgba + (size_t)y * (size_t)tw;
            for (int x = 0; x < rw; x++) {
                uint32_t px;
                memcpy(&px, src_row + (size_t)x * 4u, 4);
                uint32_t a = alpha_expand_fast((uint8_t)(px >> 24));
                dst_row[x] = (px & 0x00FFFFFFu) | (a << 24);
            }
        }
    } else {
        uint32_t *rgba = (uint32_t *)e->tex_buf;
        npix = (size_t)tw * (size_t)th;
        if (rw == tw && rh == th) {
            expand(ctx, rgba);
            for (size_t p = 0; p < npix; p++) {
                uint32_t px = rgba[p];
                uint32_t a  = alpha_expand_fast((uint8_t)(px >> 24));
                rgba[p] = (px & 0x00FFFFFFu) | (a << 24);
            }
        } else {
            uint32_t *tmp = (uint32_t *)malloc((size_t)rw * (size_t)rh * 4u);
            if (!tmp) return 0;
            expand(ctx, tmp);
            memset(rgba, 0, need_bytes);
            for (int y = 0; y < rh; y++) {
                const uint32_t *src_row = tmp + (size_t)y * (size_t)rw;
                uint32_t *dst_row = rgba + (size_t)y * (size_t)tw;
                for (int x = 0; x < rw; x++) {
                    uint32_t px = src_row[x];
                    uint32_t a  = alpha_expand_fast((uint8_t)(px >> 24));
                    dst_row[x] = (px & 0x00FFFFFFu) | (a << 24);
                }
            }
            free(tmp);
        }
    }
    if (pt_copy) psp_prof_add(26, "  bridge expand/copy", psp_prof_now() - pt_copy);

    if (clut_need > 0) {
        if (cpsm == 0) {
            size_t copy_bytes = (clut_bytes > 0 && clut_bytes < clut_need) ? clut_bytes : clut_need;
            memcpy(e->clut_buf, clut, copy_bytes);
            if (copy_bytes < clut_need) {
                memset((uint8_t *)e->clut_buf + copy_bytes, 0, clut_need - copy_bytes);
            }
        } else if (cpsm == 1) {
            int max_colors = (int)(clut_bytes / 3u);
            int n = (clut_bytes > 0 && max_colors < clut_ncolors) ? max_colors : clut_ncolors;
            const uint8_t *p = (const uint8_t *)clut;
            for (int c = 0; c < n; c++, p += 3) {
                e->clut_buf[c] = (0x80u << 24)
                               | (uint32_t)p[0]
                               | ((uint32_t)p[1] << 8)
                               | ((uint32_t)p[2] << 16);
            }
            if (n < clut_ncolors) {
                memset(&e->clut_buf[n], 0, (size_t)(clut_ncolors - n) * 4u);
            }
        } else { /* cpsm == 2 */
            int max_colors = (int)(clut_bytes / 2u);
            int n = (clut_bytes > 0 && max_colors < clut_ncolors) ? max_colors : clut_ncolors;
            const uint8_t *p = (const uint8_t *)clut;
            for (int c = 0; c < n; c++, p += 2) {
                uint16_t v;
                memcpy(&v, p, 2);
                uint32_t a_ps2 = (v & 0x8000u) ? 0x80u : 0u;
                e->clut_buf[c] = (a_ps2 << 24)
                               | (((uint32_t)v & 0x1Fu) << 3)
                               | ((((uint32_t)v >> 5) & 0x1Fu) << 11)
                               | ((((uint32_t)v >> 10) & 0x1Fu) << 19);
            }
            if (n < clut_ncolors) {
                memset(&e->clut_buf[n], 0, (size_t)(clut_ncolors - n) * 4u);
            }
        }
        e->pal_dirty = 1;
    } else {
        e->pal_dirty = 0;
    }

    e->hash         = hash;
    e->tex_epoch    = 0;
    e->pix          = pix;
    e->clut         = clut;
    e->w            = w;
    e->h            = h;
    e->psm          = psm;
    e->cpsm         = cpsm;
    e->rx           = rx;
    e->ry           = ry;
    e->rw           = rw;
    e->rh           = rh;
    e->tw           = tw;
    e->th           = th;
    e->ge_psm       = ge_psm;
    e->clut_ncolors = clut_ncolors;
    g_used[slot]    = ++g_lru_clock;
    e->valid        = 1;
    g_key[slot][0]  = (uint32_t)(uintptr_t)pix;
    g_key[slot][1]  = (uint32_t)(uintptr_t)clut;
    e->dirty        = 1;
    e->needs_rehash = 0;
    idx_ht_insert(pix, clut, rx, ry, slot);
    e->needs_rehash = 0;

    if (g_last_bound_tex == (uint32_t)(slot + 1)) {
        g_last_bound_tex = 0;
    }

    g_tex_uploads++;
    return (uint32_t)(slot + 1);
}

static void bind_handle(uint32_t texture)
{
    int slot = (int)texture - 1;
    TexCacheEntry *tex = &g_cache[slot];
    int pal_slot;
    if (g_last_bound_tex == texture && !tex->dirty && !tex->pal_dirty) return;
    pal_slot = (tex->ge_psm == GU_PSM_T8 || tex->ge_psm == GU_PSM_T4) ? (256 + slot) : -1;
    psp_gu_2d_bind_tex(256 + slot, tex->tex_buf, tex->tw, tex->th, tex->ge_psm, tex->dirty, pal_slot,
                       (pal_slot >= 0) ? tex->clut_buf : NULL, tex->clut_ncolors, tex->pal_dirty);
    tex->dirty       = 0;
    tex->pal_dirty   = 0;
    g_last_bound_tex = texture;
}

static void apply_hal_state(const PortHalState *st, const TexCacheEntry *tex)
{
    uint64_t gs_alpha = (uint64_t)(st->blend_a & 3u)
                      | ((uint64_t)(st->blend_b & 3u) << 2)
                      | ((uint64_t)(st->blend_c & 3u) << 4)
                      | ((uint64_t)(st->blend_d & 3u) << 6)
                      | ((uint64_t)st->blend_fix << 32);
    uint32_t ate = (st->atst != PORT_HAL_ATST_ALWAYS) ? 1u : 0u;
    uint32_t gs_test = ate
                     | ((uint32_t)(st->atst & 7u) << 1)
                     | ((uint32_t)st->aref << 4)
                     | ((uint32_t)(st->afail & 3u) << 12)
                     | (1u << 16)
                     | ((uint32_t)(st->ztst & 3u) << 17);

    int abe     = st->blend ? 1 : 0;
    g_mesh_state = 0;
    g_tri_state = 0;
    g_ss_state = 0;
    int zwrite  = st->zwrite ? 1 : 0;
    int linear  = st->linear ? 1 : 0;
    int clamp_u = (st->clamp_u || st->wrap_u) ? 1 : 0;
    int clamp_v = (st->clamp_v || st->wrap_v) ? 1 : 0;

    if (!g_hal_state_valid || gs_alpha != g_last_gs_alpha || abe != g_last_abe) {
        psp_gu_2d_set_gs_alpha(gs_alpha, abe);
        g_last_gs_alpha = gs_alpha;
        g_last_abe      = abe;
    }
    if (!g_hal_state_valid || gs_test != g_last_gs_test || zwrite != g_last_zwrite) {
        psp_gu_2d_set_gs_test(gs_test, zwrite);
        g_last_gs_test = gs_test;
        g_last_zwrite  = zwrite;
    }
    if (!g_hal_state_valid || linear != g_last_linear) {
        psp_gu_2d_set_filter(linear);
        g_last_linear = linear;
    }
    if (!g_hal_state_valid || clamp_u != g_last_clamp_u || clamp_v != g_last_clamp_v) {
        psp_gu_2d_set_wrap(clamp_u, clamp_v);
        g_last_clamp_u = clamp_u;
        g_last_clamp_v = clamp_v;
    }
    g_hal_state_valid = 1;

    if (!g_scissor_valid ||
        st->sx0 != g_last_sx0 || st->sy0 != g_last_sy0 ||
        st->sx1 != g_last_sx1 || st->sy1 != g_last_sy1) {
        int sw = (int)st->sx1 - (int)st->sx0 + 1;
        int sh = (int)st->sy1 - (int)st->sy0 + 1;
        if (sw < 0) sw = 0;
        if (sh < 0) sh = 0;
        psp_gu_2d_set_scissor(st->sx0, st->sy0, sw, sh);
        g_last_sx0      = st->sx0;
        g_last_sy0      = st->sy0;
        g_last_sx1      = st->sx1;
        g_last_sy1      = st->sy1;
        g_scissor_valid = 1;
    }

    if (tex && st->texture != 0) {
        bind_handle(st->texture);
    } else {
        psp_gu_2d_unbind_tex();   /* g_last_bound_tex is 0 after a rewrite of the bound slot */
        g_last_bound_tex = 0;
    }
}

/* The game's current blend, test, filter and scissor state, as host_draw.c's
 * cur_alpha and gpu_state give it. */
static void render_state(PortHalState *st)
{
    static long long last = 0x44;
    long long alpha = port_alpha_reg(flSystemRenderOperation & 0xFFF);
    if (alpha >= 0) last = alpha;
    memset(st, 0, sizeof *st);
    port_hal_decode_alpha((uint64_t)last, true, st);
    if (port_gs_test) {
        port_hal_decode_test(port_gs_test, st);
        st->zwrite = (port_gs_test & 0x10000) ? 1 : 0;
    } else {
        st->atst = PORT_HAL_ATST_ALWAYS;
        st->ztst = PORT_HAL_Z_ALWAYS;
    }
    st->linear  = (flSystemRenderOperation & 0x10000) ? 0 : 1;
    st->clamp_u = st->clamp_v = (flSystemRenderOperation & 0x60000) ? 1 : 0;
    st->sx1 = (int16_t)(flWidth - 1);
    st->sy1 = (int16_t)(flHeight - 1);
}

/* Blend, test and scissor state for a 3D model (psp_clay.c). */
void psp_gpu_bridge_mesh_state(void)
{
    static unsigned op, test;
    static uint32_t gen;
    PortHalState st;
    if (g_mesh_state && op == flSystemRenderOperation && test == port_gs_test && gen == psp_gu_2d_draw_gen()) return;
    render_state(&st);
    apply_hal_state(&st, NULL);
    psp_gu_2d_emit_state();
    g_mesh_state = 1;
    op   = flSystemRenderOperation;
    test = port_gs_test;
    gen  = psp_gu_2d_draw_gen();
}

/* State for psp_ss.c's tiles, which bind their own textures. */
void psp_gpu_bridge_ss_state(void)
{
    static unsigned op, test;
    port_frame_clear();
    if (!g_ss_state || op != flSystemRenderOperation || test != port_gs_test) {
        PortHalState st;
        render_state(&st);
        st.clamp_u = st.clamp_v = 1;
        apply_hal_state(&st, NULL);
        g_ss_state = 1;
        op   = flSystemRenderOperation;
        test = port_gs_test;
    }
    g_last_bound_tex = 0;
    g_tri_state = 0;
}

unsigned psp_ss_colour(unsigned r, unsigned g, unsigned b, unsigned a)
{
    const uint32_t c = gs_col_to_abgr_u32((uint8_t)r, (uint8_t)g, (uint8_t)b, (uint8_t)a);   /* ARGB */
    return (c & 0xFF00FF00u) | ((c >> 16) & 0xFFu) | ((c & 0xFFu) << 16);
}

static void no_expand(const void *ctx, uint32_t *out) { (void)ctx; (void)out; }   /* 4-bit images are copied */

static void convert_uv(const PortHalState *st, const TexCacheEntry *tex,
                       float u, float v, float q, float *out_u, float *out_v)
{
    if (!tex) {
        *out_u = 0.0f;
        *out_v = 0.0f;
        return;
    }
    if (st->wrap_u == 2 || st->wrap_v == 2) {
        *out_u = u - (float)tex->rx;
        *out_v = v - (float)tex->ry;
    } else if (st->texel_floor == 2 || st->texel_floor == 3) {
        *out_u = u * (float)tex->rw;
        *out_v = v * (float)tex->rh;
    } else {
        float inv_q = (st->perspective && q != 0.0f && q != 1.0f) ? (1.0f / q) : 1.0f;
        *out_u = (u * inv_q) * (float)tex->rw;
        *out_v = (v * inv_q) * (float)tex->rh;
    }
}

static float convert_z16(const PortHalState *st, float z)
{
    float zn = (st->texel_floor == 3 && st->zscale > 0.0f) ? (z / st->zscale) : z;
    return psp_gu_2d_depth(zn) * 65535.0f;
}

void port_gpu_submit(PortHalPrim prim, const PortHalState *st, const PortHalVertex *v, uint32_t n)
{
    const TexCacheEntry *tex = NULL;
    uint32_t i;
    uint64_t pt;

    if (!port_gpu_active() || !st || !v || n == 0) return;
    pt = psp_prof_fine() ? psp_prof_now() : 0;

    if (st->texture != 0) {
        if (!g_cache || st->texture > TEX_CACHE_SLOTS || !g_cache[st->texture - 1].valid) {
            return;
        }
        tex = &g_cache[st->texture - 1];
    }

    apply_hal_state(st, tex);

    if (prim == PORT_HAL_SPRITES) {
        for (i = 0; i + 1 < n; i += 2) {
            uint32_t argb = gs_col_to_abgr_u32(v[i + 1].r, v[i + 1].g, v[i + 1].b, v[i + 1].a);
            float z16     = convert_z16(st, v[i + 1].z);
            if (tex) {
                PspGu2dSprT spr;
                spr.x0   = v[i].x;
                spr.y0   = v[i].y;
                spr.x1   = v[i + 1].x;
                spr.y1   = v[i + 1].y;
                spr.z    = z16;
                spr.argb = argb;
                convert_uv(st, tex, v[i].u, v[i].v, v[i].q, &spr.u0, &spr.v0);
                convert_uv(st, tex, v[i + 1].u, v[i + 1].v, v[i + 1].q, &spr.u1, &spr.v1);
                psp_gu_2d_draw_spr_t(&spr);
            } else {
                PspGu2dSprF spr;
                spr.x0   = v[i].x;
                spr.y0   = v[i].y;
                spr.x1   = v[i + 1].x;
                spr.y1   = v[i + 1].y;
                spr.z    = z16;
                spr.argb = argb;
                psp_gu_2d_draw_spr_f(&spr);
                g_last_bound_tex = 0;
            }
            g_draws++;
        }
    } else if (prim == PORT_HAL_TRIANGLES) {
        for (i = 0; i + 2 < n; i += 3) {
            PspGu2dTriT tri;
            int k;
            for (k = 0; k < 3; k++) {
                const PortHalVertex *vk = &v[i + (uint32_t)k];
                tri.x[k]    = vk->x;
                tri.y[k]    = vk->y;
                tri.z[k]    = convert_z16(st, vk->z);
                tri.argb[k] = gs_col_to_abgr_u32(vk->r, vk->g, vk->b, vk->a);
                convert_uv(st, tex, vk->u, vk->v, vk->q, &tri.u[k], &tri.v[k]);
            }
            psp_gu_2d_draw_tri_t(&tri);
            g_draws++;
        }
    }
    if (pt) psp_prof_add(27, "  bridge port_gpu_submit", psp_prof_now() - pt);
}

/* host_draw.c's Sampler (opaque outside it; psp_gpu_bridge_triangle checks the size) */
typedef struct {
    const unsigned char *pix, *clut;
    int w, h, psm, cpsm, repeat;
    int rgn, u0, u1, v0, v1;
} BridgeSampler;

/* A sprite-set tile triangle (flTransSS: 4-bit palette image, region clamp, no
 * fog) without the per-triangle state build of host_draw.c's gpu_triangle; the
 * same texture, state and vertices reach the GE. 0 = not handled. */
int psp_gpu_bridge_triangle(const PortVtx v[3], const void *smp)
{
    static BridgeSampler last;
    static uint32_t handle, uploads, inval;
    static unsigned op, test;
    const BridgeSampler *s = (const BridgeSampler *)smp;
    const TexCacheEntry *tex;
    PspGu2dTriT tri;
    float zs, iz;
    int k;

    if (!s || !port_gpu_active() || port_sampler_size() != sizeof *s || s->psm != 0x14 || !s->rgn || !s->clut ||
        s->u1 < s->u0 || s->v1 < s->v0 || (s->w & (s->w - 1)) || (s->h & (s->h - 1)))
        return 0;
    if ((v[1].x - v[0].x) * (v[2].y - v[0].y) == (v[1].y - v[0].y) * (v[2].x - v[0].x)) return 1;
    port_frame_clear();

    if (!handle || uploads != g_tex_uploads || inval != g_invalidations || memcmp(&last, s, sizeof last) != 0) {
        size_t row = (size_t)s->w / 2u;
        int rw = s->u1 - s->u0 + 1, rh = s->v1 - s->v0 + 1;
        handle = port_gpu_texture(s->pix + row * (size_t)s->v0, row * (size_t)rh, s->clut,
                                  16u * (s->cpsm == 0 ? 4u : s->cpsm == 1 ? 3u : 2u), s->w, s->h, s->psm, s->cpsm,
                                  s->u0, s->v0, rw, rh, no_expand, NULL);
        if (!handle) return 1;
        if (g_cache[handle - 1].ge_psm != GU_PSM_T4) { handle = 0; return 0; }
        last    = *s;
        uploads = g_tex_uploads;
        inval   = g_invalidations;
    }
    if (!g_tri_state || op != flSystemRenderOperation || test != port_gs_test) {
        PortHalState st;
        render_state(&st);
        st.texture = handle;
        st.clamp_u = st.clamp_v = 1;
        apply_hal_state(&st, &g_cache[handle - 1]);
        g_tri_state = 1;
        op   = flSystemRenderOperation;
        test = port_gs_test;
    } else {
        bind_handle(handle);
    }
    tex = &g_cache[handle - 1];
    memcpy(&zs, flPs2State + 0x30, 4);
    iz = zs > 0.0f ? 1.0f / zs : 1.0f;
    for (k = 0; k < 3; k++) {
        tri.x[k]    = v[k].x;
        tri.y[k]    = v[k].y;
        tri.z[k]    = (k && v[k].z == v[0].z) ? tri.z[0] : psp_gu_2d_depth(v[k].z * iz) * 65535.0f;
        tri.argb[k] = gs_col_to_abgr_u32(v[k].c[0], v[k].c[1], v[k].c[2], v[k].c[3]);
        tri.u[k]    = v[k].s * (float)s->w - (float)tex->rx;
        tri.v[k]    = v[k].t * (float)s->h - (float)tex->ry;
    }
    psp_gu_2d_draw_tri_t(&tri);
    g_draws++;
    return 1;
}

void psp_gpu_bridge_stats(uint32_t *draws, uint32_t *tex_uploads, uint32_t *flips)
{
    if (draws)       *draws       = g_draws;
    if (tex_uploads) *tex_uploads = g_tex_uploads;
    if (flips)       *flips       = g_flips;
}
