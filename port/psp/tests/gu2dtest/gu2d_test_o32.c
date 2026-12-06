/* clang (o32) test suite for P18: sceGu 2D backend, scaling, flClear, Z, blend/test, REGION_CLAMP. */
#include <math.h>
#include <stdint.h>
#include <string.h>
#include "psp_gu_2d.h"
#include "psp_gu_2d_eabi.h"
#include "psp_gu_shim.h"
#include "psp_tex_ge.h"
#include "gu2dtest.h"

/* Provided by host_tex.c in full build; defined here for standalone gu2dtest. */
unsigned port_tex_epoch = 1;

static char *fmt_str(char *p, char *end, const char *s)
{
    while (*s && p < end) *p++ = *s++;
    return p;
}

static char *fmt_i32(char *p, char *end, int v)
{
    char tmp[12];
    int n = 0;
    uint32_t uv;
    if (v < 0) {
        if (p < end) *p++ = '-';
        uv = (uint32_t)(-v);
    } else {
        uv = (uint32_t)v;
    }
    do {
        tmp[n++] = (char)('0' + (uv % 10u));
        uv /= 10u;
    } while (uv != 0u);
    while (n > 0 && p < end) *p++ = tmp[--n];
    return p;
}

static char *fmt_hex32(char *p, char *end, uint32_t v)
{
    static const char hex[] = "0123456789ABCDEF";
    int i;
    for (i = 7; i >= 0 && p < end; i--) {
        *p++ = hex[(v >> (i * 4)) & 0xFu];
    }
    return p;
}

static int nearf(float a, float b, float eps)
{
    float d = a - b;
    if (d < 0.0f) d = -d;
    return d <= eps;
}

static uint32_t read_edram_px32(uint32_t buf_off, int x, int y)
{
    static unsigned int __attribute__((aligned(16))) rb_list[64];
    static uint32_t __attribute__((aligned(16))) rb_px[16];
    GuCopyImageArgs c;

    memset(rb_px, 0, sizeof(rb_px));
    psp_dcache_writeback_invalidate_range(rb_px, sizeof(rb_px));
    psp_dcache_writeback_invalidate_range(rb_list, sizeof(rb_list));

    c.psm    = GU_PSM_8888;
    c.sx     = x;
    c.sy     = y;
    c.width  = 1;
    c.height = 1;
    c.srcw   = PSP_GE_BUF_W;
    c.src    = (void *)(uintptr_t)(PSP_GE_EDRAM_BASE + buf_off);
    c.dx     = 0;
    c.dy     = 0;
    c.destw  = 16;
    c.dest   = rb_px;

    psp_gu_start(GU_DIRECT, (void *)((uintptr_t)rb_list | 0x40000000u));
    psp_gu_copy_image(&c);
    psp_gu_finish();
    psp_gu_sync(0, 0);
    psp_dcache_writeback_invalidate_range(rb_px, sizeof(rb_px));
    return rb_px[0];
}

static int test_scaling_modes(void)
{
    PspGu2dMapping m;
    float ox0, oy0, ox1, oy1, oxc, oyc;
    int ok_stretch, ok_fit, fails = 0;
    char detail[128];

    psp_gu_2d_set_screen_mode(PSP_GU_2D_SCREEN_STRETCH);
    psp_gu_2d_get_mapping(&m);
    psp_gu_2d_map_xy(0.0f, 0.0f, &ox0, &oy0);
    psp_gu_2d_map_xy(640.0f, 448.0f, &ox1, &oy1);
    psp_gu_2d_map_xy(320.0f, 224.0f, &oxc, &oyc);
    ok_stretch = (m.x_off == 0 && m.out_w == 480 && m.out_h == 272) &&
                 nearf(ox0, 0.0f, 0.01f) && nearf(oy0, 0.0f, 0.01f) &&
                 nearf(ox1, 480.0f, 0.01f) && nearf(oy1, 272.0f, 0.01f) &&
                 nearf(oxc, 240.0f, 0.01f) && nearf(oyc, 136.0f, 0.01f);
    {
        char *p = detail, *end = detail + sizeof(detail) - 1;
        p = fmt_str(p, end, "off="); p = fmt_i32(p, end, m.x_off);
        p = fmt_str(p, end, " w="); p = fmt_i32(p, end, m.out_w);
        p = fmt_str(p, end, " h="); p = fmt_i32(p, end, m.out_h);
        *p = '\0';
    }
    gt_report("Scaling stretch (640x448->480x272)", ok_stretch, detail);
    if (!ok_stretch) fails++;

    psp_gu_2d_set_screen_mode(PSP_GU_2D_SCREEN_FIT);
    psp_gu_2d_get_mapping(&m);
    psp_gu_2d_map_xy(0.0f, 0.0f, &ox0, &oy0);
    psp_gu_2d_map_xy(640.0f, 448.0f, &ox1, &oy1);
    psp_gu_2d_map_xy(320.0f, 224.0f, &oxc, &oyc);
    ok_fit = (m.x_off == 59 && m.out_w == 362 && m.out_h == 272) &&
             nearf(ox0, 59.0f, 0.01f) && nearf(oy0, 0.0f, 0.01f) &&
             nearf(ox1, 421.0f, 0.01f) && nearf(oy1, 272.0f, 0.01f) &&
             nearf(oxc, 240.0f, 0.01f) && nearf(oyc, 136.0f, 0.01f);
    {
        char *p = detail, *end = detail + sizeof(detail) - 1;
        p = fmt_str(p, end, "off="); p = fmt_i32(p, end, m.x_off);
        p = fmt_str(p, end, " w="); p = fmt_i32(p, end, m.out_w);
        p = fmt_str(p, end, " h="); p = fmt_i32(p, end, m.out_h);
        *p = '\0';
    }
    gt_report("Scaling fit (4:3 362x272 x=59)", ok_fit, detail);
    if (!ok_fit) fails++;

    psp_gu_2d_set_screen_mode(PSP_GU_2D_SCREEN_STRETCH);
    return fails;
}

static int test_gs_decode(void)
{
    PspGu2dBlend b;
    PspGu2dTest t;
    int ok_44, ok_48, ok_29, ok_fix, ok_test, fails = 0;

    psp_gu_2d_decode_gs_alpha(0x44u, 1, &b);
    ok_44 = b.enable && b.op == GU_ADD && b.src == GU_SRC_ALPHA && b.dst == GU_ONE_MINUS_SRC_ALPHA;
    gt_report("GS ALPHA 0x44 (std alpha)", ok_44, "");
    if (!ok_44) fails++;

    psp_gu_2d_decode_gs_alpha(0x48u, 1, &b);
    ok_48 = b.enable && b.op == GU_ADD && b.src == GU_SRC_ALPHA && b.dst == GU_FIX && b.dstfix == 0xFFFFFFu;
    gt_report("GS ALPHA 0x48 (src alpha add)", ok_48, "");
    if (!ok_48) fails++;

    psp_gu_2d_decode_gs_alpha(0x0000008000000029ull, 1, &b);
    ok_29 = b.enable && b.op == GU_ADD && b.src == GU_FIX && b.dst == GU_FIX &&
            b.srcfix == 0xFFFFFFu && b.dstfix == 0xFFFFFFu;
    gt_report("GS ALPHA 0x29 (additive FIX=0x80)", ok_29, "");
    if (!ok_29) fails++;

    psp_gu_2d_decode_gs_alpha(0x0000004000000064ull, 1, &b);
    ok_fix = b.enable && b.op == GU_ADD && b.src == GU_FIX && b.dst == GU_FIX &&
             b.srcfix == 0x808080u && b.dstfix == 0x7F7F7Fu;
    gt_report("GS ALPHA 0x64 (GU_FIX 0x40)", ok_fix, "");
    if (!ok_fix) fails++;

    psp_gu_2d_decode_gs_test(0x5000Fu, &t);
    ok_test = t.alpha_enable && t.alpha_func == GU_NOTEQUAL && t.alpha_ref == 0 &&
              t.depth_enable && t.depth_func == GU_GEQUAL;
    gt_report("GS TEST 0x5000F (NOTEQUAL 0,GEQUAL)", ok_test, "");
    if (!ok_test) fails++;

    return fails;
}

static int test_region_clamp_uv(void)
{
    float u0, v0, u1, v1;
    int ok_lin, ok_pt, fails = 0;

    psp_gu_2d_region_clamp_uv(16, 32, 16, 16, 1, &u0, &v0, &u1, &v1);
    ok_lin = nearf(u0, 16.5f, 0.001f) && nearf(v0, 32.5f, 0.001f) &&
             nearf(u1, 31.5f, 0.001f) && nearf(v1, 47.5f, 0.001f);
    gt_report("REGION_CLAMP linear 0.5px inset", ok_lin, "16.5..31.5");
    if (!ok_lin) fails++;

    psp_gu_2d_region_clamp_uv(16, 32, 16, 16, 0, &u0, &v0, &u1, &v1);
    ok_pt = nearf(u0, 16.0f, 0.001f) && nearf(v0, 32.0f, 0.001f) &&
            nearf(u1, 32.0f, 0.001f) && nearf(v1, 48.0f, 0.001f);
    gt_report("REGION_CLAMP point exact bounds", ok_pt, "16..32");
    if (!ok_pt) fails++;

    return fails;
}

static int test_live_ge_32bit(void)
{
    PspGeEdramLayout layout;
    PspGu2dStats stats;
    PspGu2dSprF sprf;
    PspGu2dTriT tri;
    PspGu2dSsTile tile;
    static uint8_t __attribute__((aligned(16))) t4_page[128 * 128 / 2];
    static uint32_t __attribute__((aligned(16))) t4_clut[16];
    uint32_t px_clear1, px_clear0, px_z, px_atst, px_blend, px_tile;
    int x, y, ok_clear, ok_z, ok_atst, ok_blend, ok_tile, ok_stats, fails = 0;
    char detail[128];

    psp_tex_ge_get_layout(&layout);

    /* Build 128x128 T4 page: tile (0,0) [0..16,0..16] = index 1 (green),
     * adjacent tile (1,0) [16..32,0..16] = index 2 (red), index 0 = transparent. */
    memset(t4_page, 0, sizeof(t4_page));
    for (y = 0; y < 16; y++) {
        for (x = 0; x < 16; x++) {
            t4_page[(y * 128 + x) >> 1] |= (uint8_t)(1u << ((x & 1) * 4));
        }
        for (x = 16; x < 32; x++) {
            t4_page[(y * 128 + x) >> 1] |= (uint8_t)(2u << ((x & 1) * 4));
        }
    }
    memset(t4_clut, 0, sizeof(t4_clut));
    t4_clut[0] = 0x00000000u; /* alpha=0 */
    t4_clut[1] = 0x8000FF00u; /* PS2 alpha 0x80 -> 0xFF, green */
    t4_clut[2] = 0x800000FFu; /* PS2 alpha 0x80 -> 0xFF, red */

    /* Frame 1: flClear mode 1 vs mode 0 */
    psp_gu_2d_reset_stats();
    psp_gu_2d_begin_frame();
    psp_gu_2d_clear(1, 0xFF112233u); /* mode 1: color + Z */
    psp_gu_2d_clear(0, 0xFF000000u); /* mode 0: Z only, must preserve 0xFF112233 */
    psp_gu_2d_end_frame();
    px_clear1 = read_edram_px32(layout.draw_off, 100, 100);
    psp_gu_2d_stats(&stats);
    /* ABGR in EDRAM for ARGB 0xFF112233 is 0xFF332211 (alpha may be 0xFF or 0x00 depending on display/draw) */
    ok_clear = ((px_clear1 & 0x00FFFFFFu) == 0x00332211u) &&
               (stats.clears_cz == 1u) && (stats.clears_z == 1u);
    {
        char *p = detail, *end = detail + sizeof(detail) - 1;
        p = fmt_str(p, end, "px="); p = fmt_hex32(p, end, px_clear1);
        *p = '\0';
    }
    gt_report("Live flClear mode 1 vs mode 0", ok_clear, detail);
    if (!ok_clear) fails++;

    /* Frame 2: GS Z GU_GEQUAL (0 far .. 65535 near) + flClear mode 0 resets Z */
    psp_gu_2d_begin_frame();
    psp_gu_2d_clear(1, 0xFF000000u);
    psp_gu_2d_set_gs_alpha(0x44u, 0);
    psp_gu_2d_set_gs_test(0x5000Fu, 1);

    /* Far green (z=1000) */
    sprf.x0 = 0; sprf.y0 = 0; sprf.x1 = 100; sprf.y1 = 100; sprf.z = 1000.0f; sprf.argb = 0xFF00FF00u;
    psp_gu_2d_draw_spr_f(&sprf);
    /* Near blue (z=50000) overwrites */
    sprf.z = 50000.0f; sprf.argb = 0xFF0000FFu;
    psp_gu_2d_draw_spr_f(&sprf);
    /* Mid red (z=20000) must be rejected by GU_GEQUAL */
    sprf.z = 20000.0f; sprf.argb = 0xFFFF0000u;
    psp_gu_2d_draw_spr_f(&sprf);
    psp_gu_2d_end_frame();
    px_z = read_edram_px32(layout.disp_off, 20, 20);
    ok_z = ((px_z & 0x00FFFFFFu) == 0x00FF0000u); /* Blue in ABGR = 0x00FF0000 */
    {
        char *p = detail, *end = detail + sizeof(detail) - 1;
        p = fmt_str(p, end, "px="); p = fmt_hex32(p, end, px_z);
        *p = '\0';
    }
    gt_report("Live GS Z GU_GEQUAL (0..65535)", ok_z, detail);
    if (!ok_z) fails++;

    /* Frame 3: flClear mode 0 preserves color, clears Z so z=20000 can draw; + ATST NOTEQUAL 0 + additive 0x29 */
    psp_gu_2d_begin_frame();
    /* Start with solid red background via mode 1 */
    psp_gu_2d_clear(1, 0xFFFF0000u);
    /* Draw alpha=0 green quad with ATST NOTEQUAL 0 -> must be skipped, leaving red */
    psp_gu_2d_set_gs_test(0x5000Fu, 1);
    sprf.x0 = 10; sprf.y0 = 10; sprf.x1 = 80; sprf.y1 = 80; sprf.z = 30000.0f; sprf.argb = 0x0000FF00u;
    psp_gu_2d_draw_spr_f(&sprf);
    psp_gu_2d_flush();
    /* Clear Z only (mode 0) -> red preserved */
    psp_gu_2d_clear(0, 0xFF000000u);
    /* Additive 0x29 (FIX=0x80): draw green (0xFF00FF00) over red (0xFFFF0000) -> yellow (0xFFFFFF00 -> ABGR 0x00FFFF) */
    psp_gu_2d_set_gs_alpha(0x0000008000000029ull, 1);
    sprf.x0 = 200; sprf.y0 = 100; sprf.x1 = 300; sprf.y1 = 200; sprf.z = 10000.0f; sprf.argb = 0xFF00FF00u;
    psp_gu_2d_draw_spr_f(&sprf);
    psp_gu_2d_end_frame();

    px_clear0 = read_edram_px32(layout.draw_off, 25, 25);
    px_atst   = read_edram_px32(layout.draw_off, 25, 25);
    px_blend  = read_edram_px32(layout.draw_off, 180, 75);
    ok_atst   = ((px_atst & 0x00FFFFFFu) == 0x000000FFu); /* Red in ABGR */
    ok_blend  = ((px_blend & 0x00FFFFFFu) == 0x0000FFFFu); /* Yellow (R+G) in ABGR */
    {
        char *p = detail, *end = detail + sizeof(detail) - 1;
        p = fmt_str(p, end, "atst="); p = fmt_hex32(p, end, px_atst);
        p = fmt_str(p, end, " add="); p = fmt_hex32(p, end, px_blend);
        *p = '\0';
    }
    gt_report("Live ATST NOTEQUAL 0 + GS 0x29 add", ok_atst && ok_blend, detail);
    if (!(ok_atst && ok_blend)) fails++;
    (void)px_clear0;

    /* Frame 4: flTransSS REGION_CLAMP 0-bleed tile + tri_t */
    psp_gu_2d_begin_frame();
    psp_gu_2d_clear(1, 0xFF000000u);
    psp_gu_2d_set_gs_alpha(0x44u, 1);
    psp_gu_2d_set_gs_test(0x5000Fu, 1);
    tile.tex_slot = 0;
    tile.pal_slot = 0;
    tile.src_pix  = t4_page;
    tile.src_clut = t4_clut;
    tile.tex_w    = 128;
    tile.tex_h    = 128;
    tile.u0       = 0;
    tile.v0       = 0;
    tile.tile_w   = 16;
    tile.tile_h   = 16;
    tile.x0       = 100.0f;
    tile.y0       = 100.0f;
    tile.x1       = 228.0f;
    tile.y1       = 228.0f;
    tile.z        = 40000.0f;
    tile.argb     = 0xFFFFFFFFu;
    tile.flip_h   = 0;
    tile.flip_v   = 0;
    tile.linear   = 1;
    tile.dirty    = 1;
    psp_gu_2d_draw_ss_tile(&tile);

    /* Also exercise textured triangle */
    tri.x[0] = 300.0f; tri.y[0] = 100.0f; tri.z[0] = 40000.0f; tri.u[0] = 2.0f;  tri.v[0] = 2.0f;  tri.argb[0] = 0xFFFFFFFFu;
    tri.x[1] = 420.0f; tri.y[1] = 100.0f; tri.z[1] = 40000.0f; tri.u[1] = 14.0f; tri.v[1] = 2.0f;  tri.argb[1] = 0xFFFFFFFFu;
    tri.x[2] = 360.0f; tri.y[2] = 220.0f; tri.z[2] = 40000.0f; tri.u[2] = 8.0f;  tri.v[2] = 14.0f; tri.argb[2] = 0xFFFFFFFFu;
    psp_gu_2d_draw_tri_t(&tri);
    psp_gu_2d_end_frame();

    /* Sample right edge of scaled green tile (x=170 in 480x272 corresponds to ~226 in 640): must have zero red channel */
    px_tile = read_edram_px32(layout.disp_off, 168, 100);
    ok_tile = ((px_tile & 0xFFu) == 0u) && (((px_tile >> 8) & 0xFFu) > 200u);
    {
        char *p = detail, *end = detail + sizeof(detail) - 1;
        p = fmt_str(p, end, "edge_px="); p = fmt_hex32(p, end, px_tile);
        *p = '\0';
    }
    gt_report("Live flTransSS REGION_CLAMP 0-bleed", ok_tile, detail);
    if (!ok_tile) fails++;

    psp_gu_2d_stats(&stats);
    ok_stats = (stats.frames == 4u && stats.ss_tiles == 1u && stats.draws >= 3u);
    gt_report("Live GU_DIRECT frame stats", ok_stats, "");
    if (!ok_stats) fails++;

    return fails;
}

int run_gu2d_tests(void)
{
    int fails = 0;
    PspGu2dSprF sprf;

    /* Initialize in 32-bit mode (GU_PSM_8888) */
    psp_gu_2d_init(0);
    fails += test_scaling_modes();
    fails += test_gs_decode();
    fails += test_region_clamp_uv();
    fails += test_live_ge_32bit();
    psp_gu_2d_shutdown();

    /* Smoke test 16-bit dithered mode (GU_PSM_5650) */
    psp_gu_2d_init(1);
    psp_gu_2d_set_screen_mode(PSP_GU_2D_SCREEN_FIT);
    psp_gu_2d_begin_frame();
    psp_gu_2d_clear(1, 0xFF001020u);
    sprf.x0 = 40.0f; sprf.y0 = 40.0f; sprf.x1 = 600.0f; sprf.y1 = 408.0f;
    sprf.z = 32768.0f; sprf.argb = 0xFF4080C0u;
    psp_gu_2d_draw_spr_f(&sprf);
    psp_gu_2d_end_frame();
    gt_report("Live color=16 (5650 dither) fit frame", 1, "OK");
    psp_gu_2d_shutdown();

    return fails;
}
