/* PSP GE swizzled textures, CSM1 CLUT upload, epoch-based dirty tracking,
 * and 2 MB EDRAM partition / cache (compiled as clang o32).
 */
#include "psp_vol.h"
#include <malloc.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "psp_gu_shim.h"
#include "psp_tex_ge.h"

__attribute__((weak)) int psp_prof_fine(void) { return 0; }
__attribute__((weak)) uint64_t psp_prof_now(void) { return 0; }
__attribute__((weak)) void psp_prof_add(int slot, const char *label, uint64_t us) {
    (void)slot; (void)label; (void)us;
}

typedef struct {
    const void *src_pix;
    int         width;
    int         height;
    int         psm;
    uint32_t    voff;
    uint32_t    vbytes;
    unsigned    vused;
    unsigned    tex_epoch;
    uint8_t    *ram_swz;
    uint32_t    ram_swz_cap;
    unsigned    ram_seq;    /* g_use_seq of the last draw that reads ram_swz */
    unsigned    last_use;   /* g_use_seq of the last bind or touch, RAM or EDRAM (P233 trim) */
    uint8_t     swizzled;
    uint8_t     valid;
    uint8_t     dirty;
} PspGeTexSlot;

typedef struct {
    const uint32_t *src_clut;
    int             ncolors;
    int             is_t8;
    unsigned        pal_epoch;
    uint32_t        ge_clut[256] __attribute__((aligned(16)));
    unsigned        use_seq;  /* g_use_seq of the last bind of ge_clut */
    uint8_t         valid;
    uint8_t         dirty;
} PspGePalSlot;

static PspGeEdramLayout g_layout;
static PspGeTexSlot    *g_tex;
static PspGePalSlot    *g_pal;
static PspGeDrawLog     g_log;

static unsigned g_vr_epoch = 1;
static unsigned g_last_port_epoch = 0;
static int      g_vr_full = 0;
static int      g_low_util_frames = 0;

/* The GE reads RAM textures and CLUTs while the display list runs. g_use_seq
 * names the stretch of list since the last GE sync; memory bound in the
 * current stretch may only be rewritten after g_sync has drained the list. */
static unsigned g_use_seq = 1;
/* one of the three moves whenever a slot's GE address or CLUT may have changed */
uint32_t psp_tex_ge_gen = 1, psp_tex_ge_tgen[PSP_TEX_GE_MAX_TEX], psp_tex_ge_pgen[PSP_TEX_GE_MAX_PAL];
static void   (*g_sync)(void);

void psp_tex_ge_set_sync(void (*sync)(void)) { g_sync = sync; }
void psp_tex_ge_synced(void) { g_use_seq += 2; }

/* The presented frame's stretch is g_use_seq - 1 until the GE is done with it. */
__attribute__((weak)) int psp_gu_presenting(void) { return 0; }
static int in_use(unsigned seq)
{
    return g_sync && (seq == g_use_seq || (seq == g_use_seq - 1u && psp_gu_presenting()));
}

/* ---------------- EDRAM partition ---------------- */

void psp_tex_ge_init(int color16, uint32_t mesh_pool_kb)
{
    uint32_t bpp, fb_bytes, zb_bytes;
    psp_tex_ge_shutdown();

    memset(&g_layout, 0, sizeof(g_layout));
    memset(&g_log, 0, sizeof(g_log));

    if (mesh_pool_kb > 512u) mesh_pool_kb = 512u;

    g_layout.color16 = color16 ? 1 : 0;
    bpp = g_layout.color16 ? 2u : 4u;
    fb_bytes = (uint32_t)PSP_GE_BUF_W * (uint32_t)PSP_GE_SCR_H * bpp;
    zb_bytes = (uint32_t)PSP_GE_BUF_W * (uint32_t)PSP_GE_SCR_H * 2u;

    g_layout.draw_off  = 0u;
    g_layout.disp_off  = fb_bytes;
    g_layout.depth_off = fb_bytes * 2u;
    g_layout.tex_base  = g_layout.depth_off + zb_bytes;
    g_layout.tex_next  = g_layout.tex_base;

    g_layout.mesh_size = mesh_pool_kb << 10;
    g_layout.mesh_base = PSP_GE_EDRAM_SIZE - g_layout.mesh_size;
    g_layout.tex_top   = g_layout.mesh_base;

    g_vr_epoch = 1;
    g_last_port_epoch = port_tex_epoch;
    g_vr_full = 0;
    g_low_util_frames = 0;

    g_tex = (PspGeTexSlot *)calloc(PSP_TEX_GE_MAX_TEX, sizeof(PspGeTexSlot));
    g_pal = (PspGePalSlot *)memalign(16, PSP_TEX_GE_MAX_PAL * sizeof(PspGePalSlot));
    if (g_pal) memset(g_pal, 0, PSP_TEX_GE_MAX_PAL * sizeof(PspGePalSlot));

    g_log.edram_cap = (g_layout.tex_top > g_layout.tex_base)
                          ? (g_layout.tex_top - g_layout.tex_base)
                          : 0u;
    g_log.epoch = g_vr_epoch;
}

void psp_tex_ge_shutdown(void)
{
    int i;
    if (g_tex) {
        for (i = 0; i < PSP_TEX_GE_MAX_TEX; i++) {
            psp_vol_free(g_tex[i].ram_swz);
        }
        free(g_tex);
        g_tex = NULL;
    }
    free(g_pal);
    g_pal = NULL;
}

void psp_tex_ge_get_layout(PspGeEdramLayout *out)
{
    if (out) *out = g_layout;
}

void psp_tex_ge_configure_buffers(void)
{
    int psm = g_layout.color16 ? GU_PSM_5650 : GU_PSM_8888;
    /* Depth buffer must be set before draw buffer: libpspgu's sceGuDrawBuffer
     * skips emitting 0xD2 (PSM) / 0x9C / 0x9D when depth_buffer == 0. */
    psp_gu_depth_buffer((void *)(uintptr_t)g_layout.depth_off, PSP_GE_BUF_W);
    psp_gu_draw_buffer(psm, (void *)(uintptr_t)g_layout.draw_off, PSP_GE_BUF_W);
    psp_gu_disp_buffer(PSP_GE_SCR_W, PSP_GE_SCR_H,
                       (void *)(uintptr_t)g_layout.disp_off, PSP_GE_BUF_W);
}

/* ---------------- GE 16x8-byte swizzle ---------------- */

int psp_tex_ge_psm_row_bytes(int width, int psm)
{
    if (width <= 0) return 0;
    switch (psm) {
    case GU_PSM_T4:   return width >> 1;
    case GU_PSM_T8:   return width;
    case GU_PSM_5650:
    case GU_PSM_5551:
    case GU_PSM_4444: return width * 2;
    case GU_PSM_8888: return width * 4;
    default:          return 0;
    }
}

/* The GE reads texture rows in 16-byte units: narrower images need a padded
 * row (real hardware samples garbage, PPSSPP does not). Returns the buffer
 * width in texels for sceGuTexImage. */
int psp_tex_ge_tbw(int width, int psm)
{
    int min = (psm == GU_PSM_T4) ? 32 : (psm == GU_PSM_T8) ? 16 : (psm == GU_PSM_8888) ? 4 : 8;
    return width < min ? min : width;
}

int psp_tex_ge_can_swizzle(int width, int height, int psm)
{
    int row_bytes = psp_tex_ge_psm_row_bytes(width, psm);
    if (row_bytes < 16 || (row_bytes & 15) != 0) return 0;
    if (height < 8 || (height & 7) != 0) return 0;
    return 1;
}

static void dcache_wb_if_cached(const void *p, uint32_t bytes)
{
    uintptr_t addr = (uintptr_t)p;
    /* Skip uncached mirror (0x40000000+) and direct EDRAM (0x04000000..0x04200000) */
    if ((addr & 0x40000000u) != 0) return;
    if (addr >= PSP_GE_EDRAM_BASE && addr < PSP_GE_EDRAM_BASE + PSP_GE_EDRAM_SIZE) return;
    psp_dcache_writeback_range(p, bytes);
}

uint32_t psp_tex_ge_swizzle(const void *src, void *dst, int width, int height, int psm)
{
    const uint8_t *s = (const uint8_t *)src;
    uint8_t *d = (uint8_t *)dst;
    int row_bytes = psp_tex_ge_psm_row_bytes(width, psm);
    int bx, by, y, blocks_x, blocks_y;
    uint32_t total;

    if (!s || !d || !psp_tex_ge_can_swizzle(width, height, psm)) return 0;

    blocks_x = row_bytes >> 4;
    blocks_y = height >> 3;
    total = (uint32_t)row_bytes * (uint32_t)height;

    if ((((uintptr_t)s | (uintptr_t)d | (uintptr_t)row_bytes) & 3u) == 0) {
        typedef uint32_t __attribute__((__may_alias__)) u32_alias_t;
        int src_step = row_bytes >> 2;
        for (by = 0; by < blocks_y; by++) {
            for (bx = 0; bx < blocks_x; bx++) {
                const u32_alias_t *src_blk = (const u32_alias_t *)(const void *)(s + ((by * 8) * row_bytes) + (bx * 16));
                u32_alias_t *dst_blk = (u32_alias_t *)(void *)(d + ((by * blocks_x + bx) * 128));
                for (y = 0; y < 8; y++) {
                    dst_blk[0] = src_blk[0];
                    dst_blk[1] = src_blk[1];
                    dst_blk[2] = src_blk[2];
                    dst_blk[3] = src_blk[3];
                    src_blk += src_step;
                    dst_blk += 4;
                }
            }
        }
    } else {
        for (by = 0; by < blocks_y; by++) {
            for (bx = 0; bx < blocks_x; bx++) {
                const uint8_t *src_blk = s + ((by * 8) * row_bytes) + (bx * 16);
                uint8_t *dst_blk = d + ((by * blocks_x + bx) * 128);
                for (y = 0; y < 8; y++) {
                    memcpy(dst_blk + y * 16, src_blk + y * row_bytes, 16);
                }
            }
        }
    }

    dcache_wb_if_cached(dst, total);
    return total;
}

uint32_t psp_tex_ge_unswizzle(const void *src, void *dst, int width, int height, int psm)
{
    const uint8_t *s = (const uint8_t *)src;
    uint8_t *d = (uint8_t *)dst;
    int row_bytes = psp_tex_ge_psm_row_bytes(width, psm);
    int bx, by, y, blocks_x, blocks_y;

    if (!s || !d || !psp_tex_ge_can_swizzle(width, height, psm)) return 0;

    blocks_x = row_bytes >> 4;
    blocks_y = height >> 3;

    for (by = 0; by < blocks_y; by++) {
        for (bx = 0; bx < blocks_x; bx++) {
            const uint8_t *src_blk = s + ((by * blocks_x + bx) * 128);
            uint8_t *dst_blk = d + ((by * 8) * row_bytes) + (bx * 16);
            for (y = 0; y < 8; y++) {
                memcpy(dst_blk + y * row_bytes, src_blk + y * 16, 16);
            }
        }
    }

    return (uint32_t)row_bytes * (uint32_t)height;
}

/* ---------------- CSM1 CLUT & PS2 alpha expansion ---------------- */

uint8_t psp_tex_ge_alpha_expand(uint8_t ps2_alpha)
{
    unsigned v = ((unsigned)ps2_alpha * 255u + 64u) / 128u;
    return (uint8_t)(v > 255u ? 255u : v);
}

unsigned psp_tex_ge_csm1_swap(unsigned idx)
{
    return (idx & ~0x18u) | ((idx & 0x08u) << 1) | ((idx & 0x10u) >> 1);
}

void psp_tex_ge_convert_clut(const uint32_t *src_clut, uint32_t *dst_clut_16aligned,
                             int ncolors, int csm1_swap)
{
    int i;
    if (!src_clut || !dst_clut_16aligned || ncolors <= 0) return;

    for (i = 0; i < ncolors; i++) {
        unsigned src_i = csm1_swap ? psp_tex_ge_csm1_swap((unsigned)i) : (unsigned)i;
        uint32_t c = src_clut[src_i];
        uint8_t a = psp_tex_ge_alpha_expand((uint8_t)(c >> 24));
        dst_clut_16aligned[i] = (c & 0x00FFFFFFu) | ((uint32_t)a << 24);
    }

    dcache_wb_if_cached(dst_clut_16aligned, (uint32_t)ncolors * 4u);
}

void psp_tex_ge_upload_clut(const uint32_t *ge_clut_16aligned, int ncolors)
{
    unsigned mask;
    int blocks;
    if (!ge_clut_16aligned || ncolors <= 0) return;
    mask = (ncolors <= 16) ? 0x0Fu : 0xFFu;
    blocks = (ncolors + 7) >> 3;
    psp_gu_clut_mode(GU_PSM_8888, 0u, mask, 0u);
    psp_gu_clut_load(blocks, ge_clut_16aligned);
}

/* ---------------- Epoch-keyed cache & bind ---------------- */

static uint8_t *ensure_ram_swz(PspGeTexSlot *s, uint32_t bytes)
{
    if (s->ram_swz_cap < bytes) {
        uint8_t *nb = (uint8_t *)psp_vol_alloc(bytes);   /* P233: the volatile pool on a PSP-1000 */
        if (!nb) return NULL;
        psp_vol_free(s->ram_swz);
        s->ram_swz = nb;
        s->ram_swz_cap = bytes;
    }
    return s->ram_swz;
}

const void *psp_tex_ge_bind_tex(int slot, const void *src_pix, int width, int height,
                                int psm, int dirty_flag, int write_edram, int *out_swizzled)
{
    PspGeTexSlot *s;
    int row_bytes, ge_row, can_swz;
    uint32_t bytes, aligned_bytes;

    if (out_swizzled) *out_swizzled = 0;
    if (!g_tex || slot < 0 || slot >= PSP_TEX_GE_MAX_TEX || !src_pix) return NULL;

    row_bytes = psp_tex_ge_psm_row_bytes(width, psm);
    if (row_bytes <= 0 || height <= 0) return NULL;

    ge_row = row_bytes < 16 ? 16 : row_bytes;
    bytes = (uint32_t)ge_row * (uint32_t)height;
    aligned_bytes = (bytes + 63u) & ~63u;
    can_swz = psp_tex_ge_can_swizzle(width, height, psm);
    s = &g_tex[slot];

    if (g_last_port_epoch != port_tex_epoch) {
        g_last_port_epoch = port_tex_epoch;
    }

    if (dirty_flag || !s->valid || s->dirty ||
        s->src_pix != src_pix || s->width != width || s->height != height || s->psm != psm) {
        psp_tex_ge_tgen[slot]++;
        s->src_pix = src_pix;
        s->width = width;
        s->height = height;
        s->psm = psm;
        s->voff = 0;
        s->vbytes = aligned_bytes;
        s->dirty = 0;
        s->valid = 1;
        s->tex_epoch = port_tex_epoch;

        if (in_use(s->ram_seq)) g_sync();
        if (can_swz) {
            uint8_t *ram = ensure_ram_swz(s, bytes);
            if (ram) {
                uint64_t pt = psp_prof_fine() ? psp_prof_now() : 0;
                psp_tex_ge_swizzle(src_pix, ram, width, height, psm);
                if (pt) psp_prof_add(28, "  tex_ge swizzle", psp_prof_now() - pt);
                s->swizzled = 1;
            } else {
                s->valid = 0;
                return NULL;
            }
        } else {
            uint8_t *ram = ensure_ram_swz(s, bytes);
            int y;
            if (!ram) {
                s->valid = 0;
                return NULL;
            }
            if (ge_row != row_bytes) memset(ram, 0, bytes);
            for (y = 0; y < height; y++)
                memcpy(ram + (size_t)y * (size_t)ge_row, (const uint8_t *)src_pix + (size_t)y * (size_t)row_bytes,
                       (size_t)row_bytes);
            dcache_wb_if_cached(ram, bytes);
            s->swizzled = 0;
        }
    }

    if (out_swizzled) *out_swizzled = s->swizzled;
    s->last_use = g_use_seq;

    if (s->voff != 0u) {
        g_log.hits++;
        s->vused = g_vr_epoch;
        return (const void *)(uintptr_t)(PSP_GE_EDRAM_BASE + s->voff);
    }

    g_log.misses++;
    if (g_layout.tex_next + aligned_bytes <= g_layout.tex_top) {
        const void *upload_src = s->ram_swz;
        if (write_edram) {
            uint64_t pt = psp_prof_fine() ? psp_prof_now() : 0;
            void *dst_edram = (void *)(uintptr_t)(PSP_GE_EDRAM_UNCACHED + g_layout.tex_next);
            memcpy(dst_edram, upload_src, bytes);
            if (pt) psp_prof_add(29, "  tex_ge edram memcpy", psp_prof_now() - pt);
        }
        psp_tex_ge_tgen[slot]++;
        s->voff = g_layout.tex_next;
        s->vbytes = aligned_bytes;
        s->vused = g_vr_epoch;
        g_layout.tex_next += aligned_bytes;
        g_log.bytes_uploaded += aligned_bytes;
        g_log.edram_used = g_layout.tex_next - g_layout.tex_base;
        return (const void *)(uintptr_t)(PSP_GE_EDRAM_BASE + s->voff);
    }

    g_vr_full = 1;
    g_log.ram_fallbacks++;
    s->ram_seq = g_use_seq;
    return s->ram_swz;
}

void psp_tex_ge_touch(int tex_slot, int pal_slot)
{
    if (g_tex && tex_slot >= 0 && tex_slot < PSP_TEX_GE_MAX_TEX) {
        g_tex[tex_slot].last_use = g_use_seq;
        if (g_tex[tex_slot].voff == 0u) g_tex[tex_slot].ram_seq = g_use_seq;
        else g_tex[tex_slot].vused = g_vr_epoch;
    }
    if (g_pal && pal_slot >= 0 && pal_slot < PSP_TEX_GE_MAX_PAL) g_pal[pal_slot].use_seq = g_use_seq;
}

/* 1 if the slot already holds this image (no conversion needed). */
int psp_tex_ge_holds(int slot, const void *src_pix, int width, int height, int psm)
{
    const PspGeTexSlot *s;
    if (!g_tex || slot < 0 || slot >= PSP_TEX_GE_MAX_TEX) return 0;
    s = &g_tex[slot];
    return s->valid && !s->dirty && s->src_pix == src_pix && s->width == width && s->height == height && s->psm == psm;
}

/* After binding a converted temporary copy: key the slot by the real source. */
void psp_tex_ge_rekey(int slot, const void *src_pix)
{
    if (g_tex && slot >= 0 && slot < PSP_TEX_GE_MAX_TEX && g_tex[slot].valid) g_tex[slot].src_pix = src_pix;
}

const uint32_t *psp_tex_ge_bind_pal(int slot, const uint32_t *src_clut, int ncolors,
                                    int is_t8, int dirty_flag, int do_gu_load)
{
    PspGePalSlot *p;
    if (!g_pal || slot < 0 || slot >= PSP_TEX_GE_MAX_PAL || !src_clut || ncolors <= 0 || ncolors > 256) {
        return NULL;
    }

    p = &g_pal[slot];
    if (g_last_port_epoch != port_tex_epoch) {
        g_last_port_epoch = port_tex_epoch;
    }

    if (dirty_flag || !p->valid || p->dirty ||
        p->src_clut != src_clut || p->ncolors != ncolors || p->is_t8 != (is_t8 != 0)) {
        psp_tex_ge_pgen[slot]++;
        p->src_clut = src_clut;
        p->ncolors = ncolors;
        p->is_t8 = (is_t8 != 0);
        p->pal_epoch = port_tex_epoch;
        p->dirty = 0;
        p->valid = 1;

        if (in_use(p->use_seq)) {
            /* bound by a draw still in the list: rewrite only a real change */
            uint32_t now[256];
            int i;
            for (i = 0; i < ncolors; i++) {
                uint32_t c = src_clut[p->is_t8 ? psp_tex_ge_csm1_swap((unsigned)i) : (unsigned)i];
                now[i] = (c & 0x00FFFFFFu) | ((uint32_t)psp_tex_ge_alpha_expand((uint8_t)(c >> 24)) << 24);
            }
            if (memcmp(now, p->ge_clut, (size_t)ncolors * 4u) != 0) {
                g_sync();
                memcpy(p->ge_clut, now, (size_t)ncolors * 4u);
                dcache_wb_if_cached(p->ge_clut, (uint32_t)ncolors * 4u);
            }
        } else {
            psp_tex_ge_convert_clut(src_clut, p->ge_clut, ncolors, p->is_t8);
        }
        g_log.clut_uploads++;
    }
    p->use_seq = g_use_seq;

    if (do_gu_load) {
        psp_tex_ge_upload_clut(p->ge_clut, ncolors);
    }
    return p->ge_clut;
}

void psp_tex_ge_invalidate_tex(int slot)
{
    if (g_tex && slot >= 0 && slot < PSP_TEX_GE_MAX_TEX && g_tex[slot].valid) {
        g_tex[slot].dirty = 1;
        g_tex[slot].voff = 0;
        psp_tex_ge_tgen[slot]++;
    }
}

void psp_tex_ge_invalidate_pal(int slot)
{
    if (g_pal && slot >= 0 && slot < PSP_TEX_GE_MAX_PAL && g_pal[slot].valid) {
        g_pal[slot].dirty = 1;
        psp_tex_ge_pgen[slot]++;
    }
}

/* P233: the volatile pool is about to be given back: forget the RAM copies kept in it (the slots are dirty
   after psp_tex_ge_invalidate_all, so the next bind makes them again). */
void psp_tex_ge_drop_pool(void)
{
    int i;
    if (!g_tex) return;
    for (i = 0; i < PSP_TEX_GE_MAX_TEX; i++)
        if (g_tex[i].ram_swz && psp_vol_owns(g_tex[i].ram_swz)) {
            g_tex[i].ram_swz = NULL;
            g_tex[i].ram_swz_cap = 0;
            g_tex[i].dirty = 1;
        }
}

void psp_tex_ge_invalidate_all(void)
{
    int i;
    psp_tex_ge_gen++;
    if (g_tex) {
        for (i = 0; i < PSP_TEX_GE_MAX_TEX; i++) {
            if (g_tex[i].valid) {
                g_tex[i].dirty = 1;
                g_tex[i].voff = 0;
            }
        }
    }
    if (g_pal) {
        for (i = 0; i < PSP_TEX_GE_MAX_PAL; i++) {
            if (g_pal[i].valid) {
                g_pal[i].dirty = 1;
            }
        }
    }
}

/* P233 (PSP-1000, VOL_TEX): free the RAM copies of textures not drawn for ~4 s. On a 2000+ they are kept for
   good; on a 1000 they filled the 4 MB pool and spilled into the game's heap. The slot is left dirty, so a later
   bind converts it again from the game's pixels. */
#define TRIM_AGE 240u
static unsigned g_trim_frames, g_trimmed;
static void trim_stale_ram(void)
{
    int i;
    if (!psp_vol_pool_on || !g_tex || ++g_trim_frames % 60u) return;
    for (i = 0; i < PSP_TEX_GE_MAX_TEX; i++) {
        PspGeTexSlot *s = &g_tex[i];
        if (!s->ram_swz || g_use_seq - s->last_use < TRIM_AGE || in_use(s->ram_seq)) continue;
        psp_vol_free(s->ram_swz);
        s->ram_swz = NULL;
        s->ram_swz_cap = 0;
        s->dirty = 1;
        psp_tex_ge_tgen[i]++;   /* a mesh keeps the GE words of its last bind: they may hold the freed address */
        g_trimmed++;
    }
}
unsigned psp_tex_ge_trimmed(void) { return g_trimmed; }

void psp_tex_ge_frame_end(int force_drop)
{
    int i;
    uint32_t allocated = g_layout.tex_next - g_layout.tex_base;

    trim_stale_ram();
    g_use_seq++;
    if (!g_tex) {
        g_vr_epoch++;
        g_log.epoch = g_vr_epoch;
        return;
    }

    if (g_vr_full && !force_drop) {
        uint32_t used = 0;
        for (i = 0; i < PSP_TEX_GE_MAX_TEX; i++) {
            if (g_tex[i].valid && g_tex[i].voff != 0u && g_tex[i].vused == g_vr_epoch) {
                used += g_tex[i].vbytes;
            }
        }
        /* Evict only after 2 consecutive full frames with < 25% EDRAM utilization */
        if (used * 4u < allocated) {
            if (++g_low_util_frames < 2) {
                g_vr_full = 0;
            }
        } else {
            g_low_util_frames = 0;
            g_vr_full = 0;
        }
    } else if (!force_drop) {
        g_low_util_frames = 0;
    }

    g_vr_epoch++;
    g_log.epoch = g_vr_epoch;

    if (!g_vr_full && !force_drop) return;
    if (psp_gu_presenting() && g_sync) g_sync();   /* the next uploads overwrite what it reads */
    psp_tex_ge_gen++;

    for (i = 0; i < PSP_TEX_GE_MAX_TEX; i++) {
        if (g_tex[i].voff != 0u) {
            g_tex[i].voff = 0u;
            g_log.evictions++;
        }
    }
    g_layout.tex_next = g_layout.tex_base;
    g_log.edram_used = 0u;
    g_vr_full = 0;
    g_low_util_frames = 0;
}

void psp_tex_ge_get_drawlog(PspGeDrawLog *out)
{
    if (out) *out = g_log;
}

void psp_tex_ge_reset_drawlog(void)
{
    uint32_t used = g_log.edram_used;
    uint32_t cap = g_log.edram_cap;
    uint32_t ep = g_log.epoch;
    memset(&g_log, 0, sizeof(g_log));
    g_log.edram_used = used;
    g_log.edram_cap = cap;
    g_log.epoch = ep;
}

static char *append_str(char *dst, char *end, const char *s)
{
    while (*s && dst < end) *dst++ = *s++;
    return dst;
}

static char *append_u64(char *dst, char *end, uint64_t v)
{
    char tmp[24];
    int n = 0;
    do {
        tmp[n++] = (char)('0' + (v % 10u));
        v /= 10u;
    } while (v != 0u);
    while (n > 0 && dst < end) *dst++ = tmp[--n];
    return dst;
}

int psp_tex_ge_format_drawlog(char *buf, size_t cap)
{
    char *p, *end;
    if (!buf || cap == 0) return 0;
    p = buf;
    end = buf + cap - 1;
    p = append_str(p, end, "DRAWLOG hits=");          p = append_u64(p, end, g_log.hits);
    p = append_str(p, end, " misses=");             p = append_u64(p, end, g_log.misses);
    p = append_str(p, end, " evictions=");          p = append_u64(p, end, g_log.evictions);
    p = append_str(p, end, " ram_fallbacks=");      p = append_u64(p, end, g_log.ram_fallbacks);
    p = append_str(p, end, " clut_uploads=");       p = append_u64(p, end, g_log.clut_uploads);
    p = append_str(p, end, " bytes_uploaded=");     p = append_u64(p, end, g_log.bytes_uploaded);
    p = append_str(p, end, " edram=");              p = append_u64(p, end, g_log.edram_used);
    p = append_str(p, end, "/");                    p = append_u64(p, end, g_log.edram_cap);
    p = append_str(p, end, " epoch=");              p = append_u64(p, end, g_log.epoch);
    *p = '\0';
    return (int)(p - buf);
}
