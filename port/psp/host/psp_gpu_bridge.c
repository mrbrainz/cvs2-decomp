/* PSP Live GE 2D/3D Graphics Bridge (clang o32).
 *
 * Routes port/shims/host_draw.c and port/shims/host_render.c through
 * psp_gu_2d, psp_tex_ge, and psp_gu_mesh when !port_psp_fast_boot.
 * All large tables/caches are heap-allocated in psp_gpu_bridge_init()
 * so static .bss remains minimal (< 1 KB).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "psp_gpu_bridge.h"
#include "psp_gu_2d.h"
#include "psp_tex_ge.h"
#include "psp_gu_mesh.h"
#include "psp_platform.h"

#define TEX_CACHE_SLOTS 128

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
    uint32_t    last_used;
    uint8_t     valid;
    uint8_t     dirty;
    uint8_t     pal_dirty;
} TexCacheEntry;

extern int port_psp_fast_boot;
extern unsigned port_tex_epoch;

static TexCacheEntry *g_cache;
static uint32_t g_lru_clock;
static uint32_t g_draws;
static uint32_t g_tex_uploads;
static uint32_t g_flips;
static uint32_t g_last_bound_tex;
static int      g_active;
static int      g_drawlog;
static int      g_no_frame_skip;
static int16_t  g_last_sx0, g_last_sy0, g_last_sx1, g_last_sy1;
static int      g_scissor_valid;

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

static uint32_t gs_col_to_abgr_u32(uint8_t r, uint8_t g, uint8_t b, uint8_t a)
{
    uint32_t cr = psp_tex_ge_alpha_expand(r);
    uint32_t cg = psp_tex_ge_alpha_expand(g);
    uint32_t cb = psp_tex_ge_alpha_expand(b);
    uint32_t ca = psp_tex_ge_alpha_expand(a);
    return (ca << 24) | (cr << 16) | (cg << 8) | cb;
}

void psp_gpu_bridge_init(int color16)
{
    if (g_active) return;

    g_cache = (TexCacheEntry *)calloc(TEX_CACHE_SLOTS, sizeof(TexCacheEntry));
    if (!g_cache) return;

    psp_gu_2d_init(color16);
    psp_gu_mesh_init();
    psp_gu_2d_begin_frame();

    g_lru_clock      = 0;
    g_draws          = 0;
    g_tex_uploads    = 0;
    g_flips          = 0;
    g_last_bound_tex = 0;
    g_scissor_valid  = 0;
    g_drawlog        = env_truthy("DRAWLOG");
    g_no_frame_skip  = env_truthy("NO_FRAME_SKIP");
    g_active         = 1;
}

void psp_gpu_bridge_shutdown(void)
{
    int i;
    if (!g_active) return;

    if (g_cache) {
        for (i = 0; i < TEX_CACHE_SLOTS; i++) {
            free(g_cache[i].tex_buf);
            g_cache[i].tex_buf = NULL;
            free(g_cache[i].clut_buf);
            g_cache[i].clut_buf = NULL;
        }
        free(g_cache);
        g_cache = NULL;
    }

    psp_gu_mesh_shutdown();
    psp_gu_2d_shutdown();
    g_last_bound_tex = 0;
    g_scissor_valid  = 0;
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
    psp_gu_2d_clear(mode, (uint32_t)argb);
}

static int next_pow2(int v)
{
    int p = 8;
    while (p < v && p < 512) p <<= 1;
    return p;
}

void port_gpu_flip(void)
{
    if (!port_gpu_active()) return;

    psp_gu_2d_end_frame();

    if (g_drawlog && (g_flips % 60u) == 0u) {
        char buf[256];
        if (psp_tex_ge_format_drawlog(buf, sizeof(buf)) > 0) {
            printf("%s\n", buf);
        }
    }

    if (!g_no_frame_skip) {
        psp_plat_wait_vblank();
    }

    psp_gu_2d_begin_frame();
    g_flips++;
}

uint32_t port_gpu_texture(const void *pix, size_t src_bytes, const void *clut, size_t clut_bytes,
                          int w, int h, int psm, int cpsm, int rx, int ry, int rw, int rh,
                          void (*expand)(const void *ctx, uint32_t *out), const void *ctx)
{
    uint32_t hash;
    uint32_t epoch_now = port_tex_epoch;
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
        if (c->valid && c->tex_epoch == epoch_now &&
            c->pix == pix && c->clut == clut &&
            c->rx == rx && c->ry == ry && c->rw == rw && c->rh == rh &&
            c->w == w && c->h == h && c->psm == psm && c->cpsm == cpsm) {
            c->last_used = ++g_lru_clock;
            return g_last_bound_tex;
        }
    }

    /* Fast metadata+epoch scan before hashing pixels (port_tex_epoch bumps on any tex/pal write). */
    for (i = 0; i < TEX_CACHE_SLOTS; i++) {
        const TexCacheEntry *c = &g_cache[i];
        if (!c->valid) {
            if (empty_slot < 0) empty_slot = i;
            continue;
        }
        if (c->pix == pix && c->clut == clut &&
            c->rx == rx && c->ry == ry && c->rw == rw && c->rh == rh &&
            c->w == w && c->h == h && c->psm == psm && c->cpsm == cpsm) {
            if (c->tex_epoch == epoch_now) {
                g_cache[i].last_used = ++g_lru_clock;
                return (uint32_t)(i + 1);
            }
            key_slot = i;
        }
        if (c->last_used < min_lru) {
            min_lru  = c->last_used;
            lru_slot = i;
        }
    }

    {
        int meta[8] = { w, h, psm, cpsm, rx, ry, rw, rh };
        hash = fnv1a_bytes(2166136261u, meta, sizeof(meta));
        if (src_bytes > 0) {
            hash = fnv1a_bytes(hash, pix, src_bytes);
        }
        if (clut && clut_bytes > 0) {
            hash = fnv1a_bytes(hash, clut, clut_bytes);
        }
    }

    if (key_slot >= 0 && g_cache[key_slot].hash == hash) {
        g_cache[key_slot].tex_epoch = epoch_now;
        g_cache[key_slot].last_used = ++g_lru_clock;
        return (uint32_t)(key_slot + 1);
    }

    slot = (key_slot >= 0) ? key_slot : (empty_slot >= 0 ? empty_slot : lru_slot);
    e = &g_cache[slot];

    int tw = next_pow2(rw);
    int th = next_pow2(rh);
    int ge_psm, clut_ncolors;
    size_t clut_need;
    if (rw > tw || rh > th) {
        return 0;
    }

    if (psm == 0x13 && clut != NULL && cpsm == 0 && rw <= 512 && rh <= 512) {
        ge_psm       = GU_PSM_T8;
        clut_ncolors = 256;
        need_bytes   = (size_t)tw * (size_t)th;
        clut_need    = 256u * 4u;
    } else if (psm == 0x14 && clut != NULL && cpsm == 0 && (rx & 1) == 0 && rw <= 512 && rh <= 512) {
        ge_psm       = GU_PSM_T4;
        clut_ncolors = 16;
        need_bytes   = (size_t)(tw >> 1) * (size_t)th;
        clut_need    = 16u * 4u;
    } else {
        ge_psm       = GU_PSM_8888;
        clut_ncolors = 0;
        npix         = (size_t)tw * (size_t)th;
        need_bytes   = npix * 4u;
        clut_need    = 0;
    }

    if (e->buf_cap < need_bytes) {
        void *nb = realloc(e->tex_buf, need_bytes);
        if (!nb) return 0;
        e->tex_buf = nb;
        e->buf_cap = need_bytes;
    }
    if (clut_need > 0 && e->clut_cap < clut_need) {
        uint32_t *nc = (uint32_t *)realloc(e->clut_buf, clut_need);
        if (!nc) return 0;
        e->clut_buf = nc;
        e->clut_cap = clut_need;
    }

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
    } else {
        uint32_t *rgba = (uint32_t *)e->tex_buf;
        npix = (size_t)tw * (size_t)th;
        if (rw == tw && rh == th) {
            expand(ctx, rgba);
            for (size_t p = 0; p < npix; p++) {
                uint32_t px = rgba[p];
                uint32_t a  = psp_tex_ge_alpha_expand((uint8_t)(px >> 24));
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
                    uint32_t a  = psp_tex_ge_alpha_expand((uint8_t)(px >> 24));
                    dst_row[x] = (px & 0x00FFFFFFu) | (a << 24);
                }
            }
            free(tmp);
        }
    }

    if (clut_need > 0) {
        size_t copy_bytes = (clut_bytes > 0 && clut_bytes < clut_need) ? clut_bytes : clut_need;
        memcpy(e->clut_buf, clut, copy_bytes);
        if (copy_bytes < clut_need) {
            memset((uint8_t *)e->clut_buf + copy_bytes, 0, clut_need - copy_bytes);
        }
        e->pal_dirty = 1;
    } else {
        e->pal_dirty = 0;
    }

    e->hash         = hash;
    e->tex_epoch    = epoch_now;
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
    e->last_used    = ++g_lru_clock;
    e->valid        = 1;
    e->dirty        = 1;

    if (g_last_bound_tex == (uint32_t)(slot + 1)) {
        g_last_bound_tex = 0;
    }

    g_tex_uploads++;
    return (uint32_t)(slot + 1);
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

    psp_gu_2d_set_gs_alpha(gs_alpha, st->blend ? 1 : 0);
    psp_gu_2d_set_gs_test(gs_test, st->zwrite ? 1 : 0);
    psp_gu_2d_set_filter(st->linear ? 1 : 0);
    psp_gu_2d_set_wrap((st->clamp_u || st->wrap_u) ? 1 : 0,
                       (st->clamp_v || st->wrap_v) ? 1 : 0);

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
        if (g_last_bound_tex != st->texture || tex->dirty || tex->pal_dirty) {
            int slot = (int)st->texture - 1;
            int pal_slot = (tex->ge_psm == GU_PSM_T8 || tex->ge_psm == GU_PSM_T4) ? slot : -1;
            psp_gu_2d_bind_tex(slot, tex->tex_buf, tex->tw, tex->th,
                               tex->ge_psm, tex->dirty, pal_slot,
                               (pal_slot >= 0) ? tex->clut_buf : NULL,
                               tex->clut_ncolors, tex->pal_dirty);
            g_cache[slot].dirty     = 0;
            g_cache[slot].pal_dirty = 0;
            g_last_bound_tex        = st->texture;
        }
    } else {
        if (g_last_bound_tex != 0) {
            psp_gu_2d_unbind_tex();
            g_last_bound_tex = 0;
        }
    }
}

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
    return zn * 65535.0f;
}

void port_gpu_submit(PortHalPrim prim, const PortHalState *st, const PortHalVertex *v, uint32_t n)
{
    const TexCacheEntry *tex = NULL;
    uint32_t i;

    if (!port_gpu_active() || !st || !v || n == 0) return;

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
}

void psp_gpu_bridge_stats(uint32_t *draws, uint32_t *tex_uploads, uint32_t *flips)
{
    if (draws)       *draws       = g_draws;
    if (tex_uploads) *tex_uploads = g_tex_uploads;
    if (flips)       *flips       = g_flips;
}
