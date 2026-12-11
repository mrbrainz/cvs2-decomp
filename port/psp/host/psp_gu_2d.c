/* PSP sceGu 2D backend (clang o32, P18). */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "psp_gu_2d.h"
#include "psp_ge_emit.h"
#include "psp_gu_2d_eabi.h"
#include "psp_gu_3d_eabi.h"
#include "psp_gu_shim.h"
#include "psp_tex_ge.h"

#define LIST_BYTES (1u << 18) /* uncached GU_DIRECT display list; two: the GE may still run the last frame's */
#define MAX_VERTS  2048

typedef struct {
    float    u, v;
    uint32_t c;
    float    x, y, z;
} Gu2dVtx;

#define GU_2D_VTYPE (GU_TEXTURE_32BITF | GU_COLOR_8888 | GU_VERTEX_32BITF | GU_TRANSFORM_2D)

/* Written through the uncached mirror: whole cache lines, or a write-back of a
 * neighbouring variable's line would overwrite list words. */
static unsigned int __attribute__((aligned(64))) gu2d_list[2][LIST_BYTES / 4];

static struct {
    int           inited;
    int           color16;
    int           list_open;
    int           list_half;
    int           screen_mode;
    PspGu2dMapping map;
    PspGu2dView   view;
    float         base_sx, base_xo;   /* map without the view */
    int           scissor[4];

    /* Batch state */
    Gu2dVtx       verts[MAX_VERTS];
    int           nverts;
    int           textured;
    int           tex_slot;
    int           pal_slot;
    const void   *tex_ptr;
    int           tex_w, tex_h, tex_psm, tex_swz;
    const uint32_t *clut_ptr;
    int           clut_ncolors;
    int           linear;
    int           clamp_u, clamp_v;

    PspGu2dBlend  blend;
    PspGu2dTest   test;
    PspGu2dStats  stats;

    /* Last hardware state emitted to the active display list */
    int           hw_blend_valid;
    PspGu2dBlend  hw_blend;
    PspGu2dTest   hw_test;
    int           hw_tex_valid;
    int           hw_textured;
    const void   *hw_tex_ptr;
    const uint32_t *hw_clut_ptr;
    uint32_t      hw_clut16[16];   /* the 16-colour palette in the GE */
    int           hw_tex_w, hw_tex_h, hw_tex_psm, hw_tex_swz;
    int           hw_clut_ncolors;
    int           hw_linear, hw_clamp_u, hw_clamp_v;
} G;

static unsigned int *list_ptr(void)
{
    static int dcache_dropped;
    if (!dcache_dropped) {
        psp_dcache_writeback_invalidate_range(gu2d_list, sizeof(gu2d_list));
        dcache_dropped = 1;
    }
    return (unsigned int *)((uintptr_t)gu2d_list[G.list_half] | 0x40000000u);
}

static uint32_t argb_to_abgr(uint32_t argb)
{
    return (argb & 0xFF00FF00u) | ((argb & 0xFFu) << 16) | ((argb >> 16) & 0xFFu);
}

static float clamp_z(float z)
{
    if (z < 0.0f) return 0.0f;
    if (z > 65535.0f) return 65535.0f;
    return z;
}

unsigned psp_gu_2d_map_gen = 1;

static void update_mapping(void)
{
    psp_gu_2d_map_gen++;
    G.map.mode = G.screen_mode;
    if (G.screen_mode == PSP_GU_2D_SCREEN_FIT) {
        G.map.x_off = 59;
        G.map.y_off = 0;
        G.map.out_w = 362;
        G.map.out_h = PSP_GU_2D_SCR_H;
    } else {
        G.map.x_off = 0;
        G.map.y_off = 0;
        G.map.out_w = PSP_GU_2D_SCR_W;
        G.map.out_h = PSP_GU_2D_SCR_H;
    }
    G.map.sx = (float)G.map.out_w / (float)PSP_GU_2D_VIRT_W;
    G.map.sy = (float)G.map.out_h / (float)PSP_GU_2D_VIRT_H;
    G.map.xo = (float)G.map.x_off;
    G.map.yo = (float)G.map.y_off;
    if (G.screen_mode == PSP_GU_2D_SCREEN_WIDE) {
        const float sx = (float)PSP_GU_2D_SCR_W / (float)(PSP_GU_2D_VIRT_W + 2 * PSP_GU_2D_MARGIN), sy = G.map.sy;
        G.base_sx = sx;
        G.base_xo = (float)PSP_GU_2D_MARGIN * sx;
        G.map.sx  = sx * G.view.ax;
        G.map.xo  = sx * G.view.bx + G.base_xo;
        G.map.sy  = sy * G.view.ay;
        G.map.yo  = sy * G.view.by;
    }
}

static void apply_scissor_hw(void)
{
    int x0, y0, x1, y1;
    if (!G.list_open) return;
    if (G.screen_mode == PSP_GU_2D_SCREEN_WIDE) {   /* the game's own scissor is always the whole picture */
        x0 = (int)(G.view.c0 * G.base_sx + G.base_xo + 0.5f);
        x1 = (int)(G.view.c1 * G.base_sx + G.base_xo + 0.5f);
        if (x0 < 0) x0 = 0;
        if (x1 > PSP_GU_2D_SCR_W) x1 = PSP_GU_2D_SCR_W;
        if (x1 < x0) x1 = x0;
        psp_gu_scissor(x0, 0, x1 - x0, PSP_GU_2D_SCR_H);
        return;
    }
    x0 = (int)floorf((float)G.scissor[0] * G.map.sx + (float)G.map.x_off);
    y0 = (int)floorf((float)G.scissor[1] * G.map.sy + (float)G.map.y_off);
    x1 = (int)ceilf((float)(G.scissor[0] + G.scissor[2]) * G.map.sx + (float)G.map.x_off);
    y1 = (int)ceilf((float)(G.scissor[1] + G.scissor[3]) * G.map.sy + (float)G.map.y_off);
    if (x0 < G.map.x_off) x0 = G.map.x_off;
    if (y0 < G.map.y_off) y0 = G.map.y_off;
    if (x1 > G.map.x_off + G.map.out_w) x1 = G.map.x_off + G.map.out_w;
    if (y1 > G.map.y_off + G.map.out_h) y1 = G.map.y_off + G.map.out_h;
    if (x1 < x0) x1 = x0;
    if (y1 < y0) y1 = y0;
    psp_gu_scissor(x0, y0, x1 - x0, y1 - y0);
}

static const PspGu2dView view_all = { 1, 0, 1, 0, -PSP_GU_2D_MARGIN, PSP_GU_2D_VIRT_W + PSP_GU_2D_MARGIN };

void psp_gu_2d_set_view(const PspGu2dView *v)
{
    int clip;
    if (G.screen_mode != PSP_GU_2D_SCREEN_WIDE || memcmp(v, &G.view, sizeof *v) == 0) return;
    psp_gu_2d_flush();
    clip = v->c0 != G.view.c0 || v->c1 != G.view.c1;
    G.view = *v;
    update_mapping();
    if (clip) apply_scissor_hw();
}

int   psp_gu_2d_measure;
float psp_gu_2d_span[2];

static inline unsigned list_used(void)
{
    return (unsigned)((uintptr_t)*psp_gu_curp - (uintptr_t)list_ptr());
}

static __attribute__((noinline)) void list_start(void)
{
    psp_gu_start(GU_DIRECT, list_ptr());
    G.list_open = 1;
    G.hw_blend_valid = 0;
    G.hw_tex_valid = 0;
    psp_gu_enable(GU_SCISSOR_TEST);
    apply_scissor_hw();
}

static inline void list_open(void)
{
    if (!G.list_open) list_start();
}

static void list_close(void)
{
    if (!G.list_open) return;
    psp_gu_2d_flush();
    psp_gu_finish();
    psp_gu_sync(0, 0);
    G.list_open = 0;
}

static int same_words(const void *a, const void *b, unsigned n)
{
    const uint32_t *x = (const uint32_t *)a, *y = (const uint32_t *)b;
    while (n--) if (*x++ != *y++) return 0;
    return 1;
}

/* Run what is in the list and start it again. Not psp_tex_ge_synced: the bound texture stays in use. */
static __attribute__((noinline, cold)) void list_restart(void)
{
    psp_gu_finish();
    psp_gu_sync(0, 0);
    G.list_open = 0;
    G.stats.list_restarts++;
    list_open();
}

static __attribute__((noinline)) void apply_blend_test_hw(void)
{
    if (G.hw_blend_valid &&
        memcmp(&G.hw_blend, &G.blend, sizeof(G.blend)) == 0 &&
        memcmp(&G.hw_test, &G.test, sizeof(G.test)) == 0) {
        return;
    }

    if (G.blend.enable) {
        GuBlendArgs b = { G.blend.op, G.blend.src, G.blend.dst, G.blend.srcfix, G.blend.dstfix };
        psp_gu_enable(GU_BLEND);
        gu_blend(&b);
    } else {
        psp_gu_disable(GU_BLEND);
    }

    if (G.test.alpha_enable) {
        psp_gu_enable(GU_ALPHA_TEST);
        psp_gu_alpha_func(G.test.alpha_func, G.test.alpha_ref, 0xFF);
    } else {
        psp_gu_disable(GU_ALPHA_TEST);
    }

    if (G.test.depth_enable) {
        psp_gu_enable(GU_DEPTH_TEST);
        psp_gu_depth_func(G.test.depth_func);
    } else {
        psp_gu_disable(GU_DEPTH_TEST);
    }
    psp_gu_depth_mask(G.test.depth_write ? GU_FALSE : GU_TRUE);

    G.hw_blend = G.blend;
    G.hw_test  = G.test;
    G.hw_blend_valid = 1;
}

static unsigned log2i(int v)
{
    unsigned n = 0;
    while ((2 << n) <= v) n++;
    return n;
}

/* same: the GE still has a 2D texture's state, send only what differs */
static __attribute__((noinline)) void apply_tex_full(int same)
{
    GuTexImageArgs ti;
    if (!same) psp_gu_enable(GU_TEXTURE_2D);
    if ((G.tex_psm == GU_PSM_T4 || G.tex_psm == GU_PSM_T8) && G.clut_ptr) {
        int nblocks = (G.clut_ncolors + 7) / 8;
        unsigned int mask = (G.tex_psm == GU_PSM_T4) ? 0x0Fu : 0xFFu;
        if (nblocks < 1) nblocks = 1;
        /* sprite tiles each have their own copy of one 16-colour palette */
        if (!same || G.tex_psm != GU_PSM_T4 || G.hw_tex_psm != GU_PSM_T4 || nblocks != 2 ||
            G.hw_clut_ncolors != G.clut_ncolors || memcmp(G.clut_ptr, G.hw_clut16, sizeof G.hw_clut16) != 0) {
            if (!same || G.hw_tex_psm != G.tex_psm) psp_gu_clut_mode(GU_PSM_8888, 0, mask, 0);
            psp_gu_clut_load(nblocks, G.clut_ptr);
            if (nblocks == 2) memcpy(G.hw_clut16, G.clut_ptr, sizeof G.hw_clut16);
        }
    }
    if (!same || G.hw_tex_psm != G.tex_psm || G.hw_tex_swz != G.tex_swz)
        psp_gu_tex_mode(G.tex_psm, 0, 0, G.tex_swz);
    ti.mipmap = 0;
    ti.width  = G.tex_w;
    ti.height = G.tex_h;
    ti.tbw    = psp_tex_ge_tbw(G.tex_w, G.tex_psm);
    ti.tbp    = G.tex_ptr;
    gu_teximage(&ti);
    if (!same) {
        psp_gu_tex_func(GU_TFX_MODULATE, GU_TCC_RGBA);
        psp_gu_tex_map_mode(GU_TEXTURE_COORDS, 0, 0);
        psp_gu_tex_proj_map_mode(GU_UV);
    }
    if (!same || G.hw_linear != G.linear)
        psp_gu_tex_filter(G.linear ? GU_LINEAR : GU_NEAREST, G.linear ? GU_LINEAR : GU_NEAREST);
    if (!same || G.hw_clamp_u != G.clamp_u || G.hw_clamp_v != G.clamp_v)
        psp_gu_tex_wrap(G.clamp_u ? GU_CLAMP : GU_REPEAT, G.clamp_v ? GU_CLAMP : GU_REPEAT);
    psp_gu_tex_flush();

    G.hw_textured     = 1;
    G.hw_tex_ptr      = G.tex_ptr;
    G.hw_clut_ptr     = G.clut_ptr;
    G.hw_tex_w        = G.tex_w;
    G.hw_tex_h        = G.tex_h;
    G.hw_tex_psm      = G.tex_psm;
    G.hw_tex_swz      = G.tex_swz;
    G.hw_clut_ncolors = G.clut_ncolors;
    G.hw_linear       = G.linear;
    G.hw_clamp_u      = G.clamp_u;
    G.hw_clamp_v      = G.clamp_v;
    G.hw_tex_valid    = 1;
}

static void apply_tex_hw(void)
{
    int textured = (G.textured && G.tex_ptr) ? 1 : 0;
    int same;
    if (G.hw_tex_valid && G.hw_textured == textured &&
        (!textured || (G.hw_tex_ptr == G.tex_ptr && G.hw_clut_ptr == G.clut_ptr &&
                       G.hw_tex_w == G.tex_w && G.hw_tex_h == G.tex_h &&
                       G.hw_tex_psm == G.tex_psm && G.hw_tex_swz == G.tex_swz &&
                       G.hw_clut_ncolors == G.clut_ncolors &&
                       G.hw_linear == G.linear &&
                       G.hw_clamp_u == G.clamp_u && G.hw_clamp_v == G.clamp_v))) {
        return;
    }

    if (!textured) {
        psp_gu_disable(GU_TEXTURE_2D);
        G.hw_textured = 0;
        G.hw_tex_valid = 1;
        return;
    }
    same = G.hw_tex_valid && G.hw_textured;
    if (same && G.tex_psm == GU_PSM_T4 && G.hw_tex_psm == GU_PSM_T4 && G.hw_tex_swz == G.tex_swz &&
        G.clut_ptr && G.clut_ncolors == 16 && G.hw_clut_ncolors == 16 && G.hw_linear == G.linear &&
        G.hw_clamp_u == G.clamp_u && G.hw_clamp_v == G.clamp_v) {
        /* the next sprite tile: each has its own copy of one 16-colour palette */
        uint32_t *p = *psp_gu_curp;
        const uint32_t tbp = (uint32_t)(uintptr_t)G.tex_ptr;
        if (!same_words(G.clut_ptr, G.hw_clut16, 16)) {
            int i;
            *p++ = GE_W(0xB0, (uintptr_t)G.clut_ptr);
            *p++ = GE_W(0xB1, ((uint32_t)(uintptr_t)G.clut_ptr >> 8) & 0xF0000u);
            *p++ = GE_W(0xC4, 2);
            for (i = 0; i < 16; i++) G.hw_clut16[i] = G.clut_ptr[i];
        }
        *p++ = GE_W(0xA0, tbp);
        *p++ = GE_W(0xA8, ((tbp >> 8) & 0xF0000u) | (uint32_t)psp_tex_ge_tbw(G.tex_w, G.tex_psm));
        *p++ = GE_W(0xB8, log2i(G.tex_h) << 8 | log2i(G.tex_w));
        *p++ = GE_W(0xCB, 0);
        *psp_gu_curp = p;
        G.hw_tex_ptr  = G.tex_ptr;
        G.hw_clut_ptr = G.clut_ptr;
        G.hw_tex_w    = G.tex_w;
        G.hw_tex_h    = G.tex_h;
        return;
    }
    apply_tex_full(same);
}

int psp_gu_2d_init(int color16)
{
    memset(&G, 0, sizeof(G));
    G.color16 = color16 ? 1 : 0;
    G.screen_mode = PSP_GU_2D_SCREEN_STRETCH;
    update_mapping();
    G.scissor[0] = 0;
    G.scissor[1] = 0;
    G.scissor[2] = PSP_GU_2D_VIRT_W;
    G.scissor[3] = PSP_GU_2D_VIRT_H;

    /* Default GS state: standard alpha 0x44, ATST NOTEQUAL 0 + ZTST GEQUAL */
    psp_gu_2d_decode_gs_alpha(0x44u, 1, &G.blend);
    psp_gu_2d_decode_gs_test(0x5000Fu, &G.test);
    G.test.depth_write = 1;

    psp_tex_ge_init(G.color16, 256);
    psp_tex_ge_set_sync(psp_gu_2d_sync_midframe);
    psp_gu_init();
    psp_gu_start(GU_DIRECT, list_ptr());
    G.list_open = 1;

    psp_tex_ge_configure_buffers();
    if (G.color16) {
        psp_gu_set_dither_default();
        psp_gu_enable(GU_DITHER);
    } else {
        psp_gu_disable(GU_DITHER);
    }

    psp_gu_offset(2048 - PSP_GU_2D_SCR_W / 2, 2048 - PSP_GU_2D_SCR_H / 2);
    psp_gu_viewport(2048, 2048, PSP_GU_2D_SCR_W, PSP_GU_2D_SCR_H);
    psp_gu_depth_range(0, 65535);
    psp_gu_scissor(0, 0, PSP_GU_2D_SCR_W, PSP_GU_2D_SCR_H);
    psp_gu_enable(GU_SCISSOR_TEST);
    psp_gu_disable(GU_CULL_FACE);
    psp_gu_front_face(GU_CW);
    psp_gu_shade_model(GU_SMOOTH);
    psp_gu_ambient_color(0xFFFFFFFFu);
    apply_blend_test_hw();

    psp_gu_clear_color(0xFF000000u);
    psp_gu_clear_depth(0);
    psp_gu_clear(GU_COLOR_BUFFER_BIT | GU_DEPTH_BUFFER_BIT);

    psp_gu_finish();
    psp_gu_sync(0, 0);
    G.list_open = 0;
    psp_gu_wait_vblank();
    psp_gu_display(GU_TRUE);

    G.inited = 1;
    return 0;
}

void psp_gu_2d_shutdown(void)
{
    if (!G.inited) return;
    list_close();
    psp_gu_display(GU_FALSE);
    psp_gu_term();
    psp_tex_ge_shutdown();
    G.inited = 0;
}

void psp_gu_2d_set_screen_mode(int mode)
{
    int next = (mode == PSP_GU_2D_SCREEN_FIT || mode == PSP_GU_2D_SCREEN_WIDE) ? mode : PSP_GU_2D_SCREEN_STRETCH;
    if (next == G.screen_mode) return;
    psp_gu_2d_flush();
    G.screen_mode = next;
    G.view = view_all;
    update_mapping();
    apply_scissor_hw();
}

int psp_gu_2d_get_screen_mode(void)
{
    return G.screen_mode;
}

void psp_gu_2d_get_mapping(PspGu2dMapping *out)
{
    if (out) *out = G.map;
}

void psp_gu_2d_map_xy(float vx, float vy, float *ox, float *oy)
{
    if (ox) *ox = vx * G.map.sx + G.map.xo;
    if (oy) *oy = vy * G.map.sy + G.map.yo;
}

float psp_gu_2d_zfar = 0.999f * PSP_GU_2D_DEPTH_SPLIT, psp_gu_2d_zmax;

/* Fit the far depths to the last frame. At once, with room to spare, when its
 * depths go past the range or use under a third of it (a cut: waiting left the
 * title's layers mixed up for a second); else tight, every 90 frames, as the
 * fight HUD needs every step. Frames without 3D do not count. */
static void fit_depth(void)
{
    static int still;
    static float top;   /* largest of this stretch */
    const float wide = 0.999f * PSP_GU_2D_DEPTH_SPLIT;
    float z = psp_gu_2d_zmax;
    psp_gu_2d_zmax = 0.0f;
    if (z <= 0.0f) return;
    if (z > psp_gu_2d_zfar || z * 3.0f < psp_gu_2d_zfar) {
        z *= 1.5f;
    } else {
        if (z > top) top = z;
        if (++still < 90) return;
        z = top * 1.01f;
    }
    still = 0;
    top = 0.0f;
    psp_gu_2d_zfar = z < 0.00001f ? 0.00001f : z > wide ? wide : z;
}

/* A cut: this one frame was drawn with the old scene's range and would show its
 * layers mixed up, fit_depth puts the next one right. Not twice in 10 frames,
 * or something that blinks would never show. */
static int frame_misfit(void)
{
    static int wait;
    const float z = psp_gu_2d_zmax, far = psp_gu_2d_zfar;
    if (wait) wait--;
    if (wait || z <= 0.0f) return 0;
    if (z * 8.0f >= far && z <= far * 4.0f) return 0;
    wait = 10;
    return 1;
}

void psp_gu_2d_begin_frame(void)
{
    fit_depth();
    if (!G.inited) return;
    list_open();
    G.stats.frames++;
}

void psp_gu_2d_close_list(void)
{
    if (!G.inited) return;
    list_close();
    psp_gu_sync(0, 0);
    psp_tex_ge_synced();
}

int (*psp_gu_2d_overlay)(void);

/* A system dialog draws over what the GE left: our own list ends in a full
 * scissor and an opaque black frame (mvc2-psp P105: the fit scissor cut the
 * dialog, and a list of its own for this left a save at "Saving"). */
static void overlay_frame(void)
{
    psp_gu_scissor(0, 0, PSP_GU_2D_SCR_W, PSP_GU_2D_SCR_H);
    psp_gu_clear_color(0xFF000000u);
    psp_gu_clear(GU_COLOR_BUFFER_BIT);
    psp_gu_present_wait();
    psp_gu_2d_close_list();
    psp_gu_2d_overlay();
    psp_gu_present_drawn();
}

void psp_gu_2d_end_frame(void)
{
    int overlay = psp_gu_2d_overlay != NULL;
    if (!G.inited) return;
    list_open();
    psp_gu_2d_flush();
    if (overlay) overlay_frame();
    else psp_gu_present(frame_misfit());
    G.list_open = 0;
    G.list_half ^= 1;
    G.textured = 0;   /* frame_end may drop the EDRAM copies: bind again */
    G.tex_ptr = NULL;
    psp_tex_ge_frame_end(overlay);   /* the dialog may use EDRAM */
}

void psp_gu_2d_clear(int mode, uint32_t argb)
{
    int flags = 0;
    if (!G.inited) return;
    if (mode != 0 && mode != 1) return;

    psp_gu_2d_flush();
    list_open();

    psp_gu_scissor(0, 0, PSP_GU_2D_SCR_W, PSP_GU_2D_SCR_H);
    psp_gu_depth_mask(GU_FALSE);
    psp_gu_clear_depth(0);

    if (mode == 0) {
        flags = GU_DEPTH_BUFFER_BIT;
        G.stats.clears_z++;
    } else {
        if (G.screen_mode == PSP_GU_2D_SCREEN_FIT) {   /* the side bars stay black */
            psp_gu_clear_color(0xFF000000u);
            psp_gu_clear(GU_COLOR_BUFFER_BIT | GU_DEPTH_BUFFER_BIT);
            psp_gu_scissor(G.map.x_off, G.map.y_off, G.map.out_w, G.map.out_h);
        }
        psp_gu_clear_color(argb_to_abgr(argb));
        flags = GU_COLOR_BUFFER_BIT | GU_DEPTH_BUFFER_BIT;
        G.stats.clears_cz++;
    }
    psp_gu_clear(flags);
    apply_scissor_hw();
    psp_gu_depth_mask(G.test.depth_write ? GU_FALSE : GU_TRUE);
}

/* GE factor for one colour of ((A - B) * C >> 7) + D: k = its +-C count, one = it is D too.
 * Returns the sign. C: 0 source alpha, 1 destination alpha, 2 FIX. */
static int blend_factor(int k, int one, unsigned c, unsigned fix, int *func, unsigned *val)
{
    *func = GU_FIX;
    if (k == 0 || (k > 0 && one)) {   /* 0, 1 (1 + C saturates: 1) */
        *val = one ? 0xFFFFFFu : 0u;
        return 1;
    }
    if (c >= 2) {
        *val = (one ? 255u - fix : fix) * 0x010101u;
    } else if (one) {
        *func = c ? GU_ONE_MINUS_DST_ALPHA : GU_ONE_MINUS_SRC_ALPHA;
    } else {
        *func = c ? GU_DST_ALPHA : GU_SRC_ALPHA;
    }
    return (k < 0 && !one) ? -1 : 1;
}

void psp_gu_2d_decode_gs_alpha(uint64_t gs_alpha, int abe, PspGu2dBlend *out)
{
    unsigned a, b, c, d, fix;
    int sf, df, ss, ds;
    unsigned sv = 0, dv = 0;
    if (!out) return;
    memset(out, 0, sizeof(*out));
    if (!abe) return;
    a   = (unsigned)(gs_alpha & 3u);
    b   = (unsigned)((gs_alpha >> 2) & 3u);
    c   = (unsigned)((gs_alpha >> 4) & 3u);
    d   = (unsigned)((gs_alpha >> 6) & 3u);
    fix = (unsigned)((gs_alpha >> 32) & 0xFFu);
    fix = (fix >= 0x80u) ? 0xFFu : ((fix * 255u + 64u) / 128u);

    ss = blend_factor((a == 0) - (b == 0), d == 0, c, fix, &sf, &sv);
    ds = blend_factor((a == 1) - (b == 1), d == 1, c, fix, &df, &dv);
    out->enable = 1;
    out->op     = ss < 0 ? GU_REVERSE_SUBTRACT : ds < 0 ? GU_SUBTRACT : GU_ADD;
    out->src    = sf;
    out->dst    = df;
    out->srcfix = sv;
    out->dstfix = dv;
}

void psp_gu_2d_decode_gs_test(uint32_t gs_test, PspGu2dTest *out)
{
    static const int atst_map[8] = {
        GU_NEVER, GU_ALWAYS, GU_LESS, GU_LEQUAL,
        GU_EQUAL, GU_GEQUAL, GU_GREATER, GU_NOTEQUAL
    };
    static const int ztst_map[4] = {
        GU_NEVER, GU_ALWAYS, GU_GEQUAL, GU_GREATER
    };
    unsigned aref;
    if (!out) return;
    out->alpha_enable = (gs_test & 1u) != 0u;
    out->alpha_func   = atst_map[(gs_test >> 1) & 7u];
    aref              = (gs_test >> 4) & 0xFFu;
    out->alpha_ref    = (aref == 0u) ? 0 : (aref >= 0x80u ? 0xFF : (int)((aref * 255u + 64u) / 128u));
    out->depth_enable = (gs_test & 0x10000u) != 0u;
    out->depth_func   = ztst_map[(gs_test >> 17) & 3u];
    out->depth_write  = 1;
}

void psp_gu_2d_set_gs_alpha(uint64_t gs_alpha, int abe)
{
    PspGu2dBlend next;
    psp_gu_2d_decode_gs_alpha(gs_alpha, abe, &next);
    if (memcmp(&next, &G.blend, sizeof(next)) != 0) {
        psp_gu_2d_flush();
        G.blend = next;
    }
}

void psp_gu_2d_set_gs_test(uint32_t gs_test, int depth_write)
{
    PspGu2dTest next;
    psp_gu_2d_decode_gs_test(gs_test, &next);
    next.depth_write = depth_write ? 1 : 0;
    if (memcmp(&next, &G.test, sizeof(next)) != 0) {
        psp_gu_2d_flush();
        G.test = next;
    }
}

void psp_gu_2d_set_scissor(int vx, int vy, int vw, int vh)
{
    psp_gu_2d_flush();
    G.scissor[0] = vx;
    G.scissor[1] = vy;
    G.scissor[2] = vw;
    G.scissor[3] = vh;
    apply_scissor_hw();
}

void psp_gu_2d_set_filter(int linear)
{
    int next = linear ? 1 : 0;
    if (next != G.linear) {
        psp_gu_2d_flush();
        G.linear = next;
    }
}

void psp_gu_2d_set_wrap(int clamp_u, int clamp_v)
{
    int cu = clamp_u ? 1 : 0;
    int cv = clamp_v ? 1 : 0;
    if (cu != G.clamp_u || cv != G.clamp_v) {
        psp_gu_2d_flush();
        G.clamp_u = cu;
        G.clamp_v = cv;
    }
}

void psp_gu_2d_bind_tex(int tex_slot, const void *src_pix, int w, int h, int psm, int dirty,
                        int pal_slot, const uint32_t *src_clut, int ncolors, int pal_dirty)
{
    const void *tptr = NULL;
    const uint32_t *cptr = NULL;
    int swz = 0;

    if (G.textured && G.tex_slot == tex_slot && G.pal_slot == pal_slot &&
        G.tex_w == w && G.tex_h == h && G.tex_psm == psm &&
        !dirty && !pal_dirty && G.tex_ptr != NULL && src_pix != NULL &&
        (tex_slot >= 0 || G.tex_ptr == src_pix) &&
        (pal_slot >= 0 || G.clut_ptr == src_clut) &&
        G.clut_ncolors == ncolors) {
        return;
    }

    psp_gu_2d_flush();
    if (!src_pix || w <= 0 || h <= 0) {
        G.textured = 0;
        G.tex_ptr = NULL;
        return;
    }

    if (tex_slot >= 0) {
        tptr = psp_tex_ge_bind_tex(tex_slot, src_pix, w, h, psm, dirty, 1, &swz);
    } else {
        tptr = src_pix;
        swz = 0;
    }

    if (psm == GU_PSM_T4 || psm == GU_PSM_T8) {
        if (pal_slot >= 0 && src_clut) {
            cptr = psp_tex_ge_bind_pal(pal_slot, src_clut, ncolors, psm == GU_PSM_T8, pal_dirty, 0);
        } else {
            cptr = src_clut;
        }
    }

    psp_tex_ge_touch(tex_slot, pal_slot);
    G.textured     = (tptr != NULL);
    G.tex_slot     = tex_slot;
    G.pal_slot     = pal_slot;
    G.tex_ptr      = tptr;
    G.tex_w        = w;
    G.tex_h        = h;
    G.tex_psm      = psm;
    G.tex_swz      = swz;
    G.clut_ptr     = cptr;
    G.clut_ncolors = ncolors;
    if (dirty || pal_dirty)
        G.hw_tex_valid = 0;
}

void psp_gu_2d_bind_raw(const void *t4_pix, int w, int h, const uint32_t *ge_clut16)
{
    if (G.textured && G.tex_ptr == t4_pix && G.clut_ptr == ge_clut16) return;
    psp_gu_2d_flush();
    G.textured     = 1;
    G.tex_slot     = -1;
    G.pal_slot     = -1;
    G.tex_ptr      = t4_pix;
    G.tex_w        = w;
    G.tex_h        = h;
    G.tex_psm      = GU_PSM_T4;
    G.tex_swz      = 0;
    G.clut_ptr     = ge_clut16;
    G.clut_ncolors = 16;
}

void psp_gu_2d_unbind_tex(void)
{
    if (G.textured) {
        psp_gu_2d_flush();
        G.textured = 0;
        G.tex_ptr = NULL;
    }
}

void psp_gu_2d_region_clamp_uv(int u0, int v0, int tile_w, int tile_h, int linear,
                               float *out_u0, float *out_v0, float *out_u1, float *out_v1)
{
    if (linear) {
        float fu0 = (float)u0 + 0.5f;
        float fv0 = (float)v0 + 0.5f;
        float fu1 = (float)(u0 + tile_w) - 0.5f;
        float fv1 = (float)(v0 + tile_h) - 0.5f;
        if (fu1 < fu0) fu1 = fu0;
        if (fv1 < fv0) fv1 = fv0;
        if (out_u0) *out_u0 = fu0;
        if (out_v0) *out_v0 = fv0;
        if (out_u1) *out_u1 = fu1;
        if (out_v1) *out_v1 = fv1;
    } else {
        if (out_u0) *out_u0 = (float)u0;
        if (out_v0) *out_v0 = (float)v0;
        if (out_u1) *out_u1 = (float)(u0 + tile_w);
        if (out_v1) *out_v1 = (float)(v0 + tile_h);
    }
}

static Gu2dVtx *alloc_verts(int n)
{
    Gu2dVtx *v;
    if (G.nverts + n > MAX_VERTS) {
        psp_gu_2d_flush();
    }
    v = &G.verts[G.nverts];
    G.nverts += n;
    return v;
}

void psp_gu_2d_invalidate_hw_state(void)
{
    G.hw_tex_valid   = 0;   /* 3D draws keep the blend and test state (psp_gu_2d_emit_state) */
}

void psp_gu_2d_sync_midframe(void)
{
    if (!G.inited) return;
    if (!G.list_open) {
        psp_gu_sync(0, 0);
        psp_tex_ge_synced();
        return;
    }
    psp_gu_2d_flush();
    psp_gu_finish();
    psp_gu_sync(0, 0);
    G.list_open = 0;
    psp_tex_ge_synced();
    list_open();
}

/* Room for `bytes` more list words and vertex memory (restarts the list when
 * it is nearly full). */
void psp_gu_2d_reserve(unsigned bytes)
{
    list_open();
    if (list_used() + bytes + 4096u > LIST_BYTES) {
        psp_gu_2d_flush();
        list_restart();
    }
}

uint32_t psp_gu_2d_draw_gen(void)
{
    return G.stats.frames + G.stats.flushes + G.stats.clears_z + G.stats.clears_cz;
}

/* Emit the current blend, alpha and depth state for a draw outside this file. */
void psp_gu_2d_emit_state(void)
{
    psp_gu_2d_flush();
    list_open();
    apply_blend_test_hw();
}

void psp_gu_2d_flush(void)
{
    uint32_t *p, *dst, *vtx;
    const uint32_t *src, *end;
    if (!G.nverts || !G.inited) {
        G.nverts = 0;
        return;
    }
    list_open();
    if (list_used() > LIST_BYTES - (unsigned)sizeof(G.verts) - 4096u) list_restart();

    apply_tex_hw();
    if (!G.hw_blend_valid || !same_words(&G.hw_blend, &G.blend, sizeof G.blend / 4) ||
        !same_words(&G.hw_test, &G.test, sizeof G.test / 4))
        apply_blend_test_hw();

    /* the vertices in the list, jumped over (sceGuGetMemory), then the draw */
    p   = *psp_gu_curp;
    dst = p + 2;
    src = (const uint32_t *)G.verts;
    end = src + (size_t)G.nverts * (sizeof(Gu2dVtx) / 4);
    vtx = dst;
    while (src < end) {
        dst[0] = src[0]; dst[1] = src[1]; dst[2] = src[2];
        dst[3] = src[3]; dst[4] = src[4]; dst[5] = src[5];
        dst += 6;
        src += 6;
    }
    p[0] = GE_BASE(dst);
    p[1] = GE_W(0x08, (uintptr_t)dst);
    *psp_gu_curp = ge_draw(dst, GU_TRIANGLES, GU_2D_VTYPE, (unsigned)G.nverts, NULL, vtx);
    ge_drawn();

    G.stats.draws++;
    G.stats.vertices += (uint32_t)G.nverts;
    G.stats.flushes++;
    G.nverts = 0;
}

void psp_gu_2d_draw_spr_t(const PspGu2dSprT *spr)
{
    static const int cx[6] = { 0, 1, 1, 0, 1, 0 };
    static const int cy[6] = { 0, 0, 1, 0, 1, 1 };
    Gu2dVtx *v;
    uint32_t c;
    float x[2], y[2], u[2], t[2], z;
    int i;
    float sx = G.map.sx, sy = G.map.sy, xo = G.map.xo, yo = G.map.yo;
    if (!spr || !G.inited) return;
    if (psp_gu_2d_measure) {
        psp_gu_2d_spans(spr->x0, spr->x1);
        if (psp_gu_2d_measure == 2) return;
    }

    x[0] = spr->x0 * sx + xo; y[0] = spr->y0 * sy + yo;
    x[1] = spr->x1 * sx + xo; y[1] = spr->y1 * sy + yo;
    u[0] = spr->u0; u[1] = spr->u1;
    t[0] = spr->v0; t[1] = spr->v1;
    z    = clamp_z(spr->z);
    c    = argb_to_abgr(spr->argb);

    v = alloc_verts(6);
    for (i = 0; i < 6; i++) {
        v[i].x = x[cx[i]];
        v[i].y = y[cy[i]];
        v[i].z = z;
        v[i].u = u[cx[i]];
        v[i].v = t[cy[i]];
        v[i].c = c;
    }
}

void psp_gu_2d_copy_columns(float d0, float d1, float s0, float s1, int gaps)
{
    static const int c[6] = { 0, 1, 1, 0, 1, 0 }, r[6] = { 0, 0, 1, 0, 1, 1 };
    const PspGu2dBlend blend = G.blend;
    const PspGu2dTest test = G.test;
    Gu2dVtx *v;
    int i;
    if (!G.inited) return;
    psp_gu_2d_flush();
    memset(&G.blend, 0, sizeof G.blend);
    memset(&G.test, 0, sizeof G.test);
    G.test.depth_enable = gaps;
    G.test.depth_func   = GU_GEQUAL;   /* at depth 0: where nothing was drawn */
    G.textured     = 1;
    G.tex_slot     = -1;
    G.pal_slot     = -1;
    G.tex_ptr      = (const void *)(uintptr_t)(PSP_GE_EDRAM_BASE + psp_gu_drawn());
    G.tex_w        = 512;
    G.tex_h        = 512;
    G.tex_psm      = G.color16 ? GU_PSM_5650 : GU_PSM_8888;
    G.tex_swz      = 0;
    G.clut_ptr     = NULL;
    G.clut_ncolors = 0;
    G.linear       = 1;
    G.clamp_u      = G.clamp_v = 1;
    G.hw_tex_valid = 0;
    v = alloc_verts(6);
    for (i = 0; i < 6; i++) {
        v[i].x = c[i] ? d1 : d0;
        v[i].u = c[i] ? s1 : s0;
        v[i].y = v[i].v = r[i] ? (float)PSP_GU_2D_SCR_H : 0.0f;
        v[i].z = 0.0f;
        v[i].c = 0xFFFFFFFFu;
    }
    psp_gu_2d_flush();
    G.blend        = blend;
    G.test         = test;
    G.textured     = 0;
    G.tex_ptr      = NULL;
    G.hw_tex_valid = 0;
}

void psp_gu_2d_draw_spr_f(const PspGu2dSprF *spr)
{
    static const int cx[6] = { 0, 1, 1, 0, 1, 0 };
    static const int cy[6] = { 0, 0, 1, 0, 1, 1 };
    Gu2dVtx *v;
    uint32_t c;
    float x[2], y[2], z;
    int i;
    if (!spr || !G.inited) return;
    if (psp_gu_2d_measure) {
        psp_gu_2d_spans(spr->x0, spr->x1);
        if (psp_gu_2d_measure == 2) return;
    }

    psp_gu_2d_unbind_tex();
    psp_gu_2d_map_xy(spr->x0, spr->y0, &x[0], &y[0]);
    psp_gu_2d_map_xy(spr->x1, spr->y1, &x[1], &y[1]);
    z = clamp_z(spr->z);
    c = argb_to_abgr(spr->argb);

    v = alloc_verts(6);
    for (i = 0; i < 6; i++) {
        v[i].x = x[cx[i]];
        v[i].y = y[cy[i]];
        v[i].z = z;
        v[i].u = 0.0f;
        v[i].v = 0.0f;
        v[i].c = c;
    }
}

void psp_gu_2d_draw_tri_t(const PspGu2dTriT *tri)
{
    Gu2dVtx *v;
    float sx, sy, xo, yo;
    int i;
    if (!tri || !G.inited) return;
    if (psp_gu_2d_measure) {
        psp_gu_2d_spans(tri->x[0], tri->x[1]);
        psp_gu_2d_spans(tri->x[2], tri->x[2]);
        if (psp_gu_2d_measure == 2) return;
    }

    sx = G.map.sx; sy = G.map.sy;
    xo = G.map.xo; yo = G.map.yo;
    v = alloc_verts(3);
    for (i = 0; i < 3; i++) {
        v[i].x = tri->x[i] * sx + xo;
        v[i].y = tri->y[i] * sy + yo;
        v[i].z = clamp_z(tri->z[i]);
        v[i].u = tri->u[i];
        v[i].v = tri->v[i];
        v[i].c = argb_to_abgr(tri->argb[i]);
    }
}

void psp_gu_2d_quad(const int x[4], const int y[4], float z, float u0, float v0, float u1, float v1, uint32_t abgr)
{
    const float sx = G.map.sx * (1.0f / 16), sy = G.map.sy * (1.0f / 16), xo = G.map.xo, yo = G.map.yo;
    Gu2dVtx *v;
    if (psp_gu_2d_measure) {
        psp_gu_2d_spans((float)x[0] * (1.0f / 16), (float)x[3] * (1.0f / 16));
        if (psp_gu_2d_measure == 2) return;
    }
    v = alloc_verts(6);
    v[0].u = u0; v[0].v = v0; v[0].c = abgr; v[0].x = (float)x[0] * sx + xo; v[0].y = (float)y[0] * sy + yo; v[0].z = z;
    v[1].u = u1; v[1].v = v0; v[1].c = abgr; v[1].x = (float)x[1] * sx + xo; v[1].y = (float)y[1] * sy + yo; v[1].z = z;
    v[2].u = u0; v[2].v = v1; v[2].c = abgr; v[2].x = (float)x[2] * sx + xo; v[2].y = (float)y[2] * sy + yo; v[2].z = z;
    v[3] = v[1];
    v[4] = v[2];
    v[5].u = u1; v[5].v = v1; v[5].c = abgr; v[5].x = (float)x[3] * sx + xo; v[5].y = (float)y[3] * sy + yo; v[5].z = z;
}

void psp_gu_2d_draw_ss_tile(const PspGu2dSsTile *tile)
{
    PspGu2dSprT spr;
    float u0, v0, u1, v1, tmp;
    int tw, th;
    if (!tile || !G.inited) return;

    tw = tile->tex_w > 0 ? tile->tex_w : 128;
    th = tile->tex_h > 0 ? tile->tex_h : 128;

    psp_gu_2d_set_filter(tile->linear);
    psp_gu_2d_set_wrap(1, 1);
    psp_gu_2d_bind_tex(tile->tex_slot, tile->src_pix, tw, th, GU_PSM_T4, tile->dirty,
                       tile->pal_slot, tile->src_clut, 16, tile->dirty);

    psp_gu_2d_region_clamp_uv(tile->u0, tile->v0, tile->tile_w, tile->tile_h, tile->linear,
                              &u0, &v0, &u1, &v1);
    if (tile->flip_h) { tmp = u0; u0 = u1; u1 = tmp; }
    if (tile->flip_v) { tmp = v0; v0 = v1; v1 = tmp; }

    spr.x0   = tile->x0;
    spr.y0   = tile->y0;
    spr.x1   = tile->x1;
    spr.y1   = tile->y1;
    spr.z    = tile->z;
    spr.u0   = u0;
    spr.v0   = v0;
    spr.u1   = u1;
    spr.v1   = v1;
    spr.argb = tile->argb;
    psp_gu_2d_draw_spr_t(&spr);
    G.stats.ss_tiles++;
}

void psp_gu_2d_stats(PspGu2dStats *out)
{
    if (out) *out = G.stats;
}

void psp_gu_2d_reset_stats(void)
{
    memset(&G.stats, 0, sizeof(G.stats));
}
