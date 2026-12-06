/* clang (o32) test suite for P19: GE swizzle, CSM1 CLUT, epoch tracking, EDRAM partition. */
#include <malloc.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "psp_gu_shim.h"
#include "psp_tex_ge.h"
#include "textest.h"

/* Provided by host_tex.c in the full build; defined here for standalone textest. */
unsigned port_tex_epoch = 1;

static char *fmt_str(char *p, char *end, const char *s)
{
    while (*s && p < end) *p++ = *s++;
    return p;
}

static char *fmt_u32(char *p, char *end, uint32_t v)
{
    char tmp[12];
    int n = 0;
    do {
        tmp[n++] = (char)('0' + (v % 10u));
        v /= 10u;
    } while (v != 0u);
    while (n > 0 && p < end) *p++ = tmp[--n];
    return p;
}

static char *fmt_hex32(char *p, char *end, uint32_t v, int digits)
{
    static const char hex[] = "0123456789ABCDEF";
    int i;
    for (i = digits - 1; i >= 0 && p < end; i--) {
        *p++ = hex[(v >> (i * 4)) & 0xFu];
    }
    return p;
}

static unsigned int __attribute__((aligned(16))) gu_list[4096];

static int test_swizzle_format(const char *label, int w, int h, int psm)
{
    int row_bytes = psp_tex_ge_psm_row_bytes(w, psm);
    uint32_t bytes = (uint32_t)row_bytes * (uint32_t)h;
    uint8_t *src = (uint8_t *)memalign(16, bytes);
    uint8_t *swz = (uint8_t *)memalign(16, bytes);
    uint8_t *rt  = (uint8_t *)memalign(16, bytes);
    uint32_t i, swz_n, rt_n;
    int ok = 0;
    char detail[96];

    if (!src || !swz || !rt) {
        free(src); free(swz); free(rt);
        tt_report(label, 0, "alloc failed");
        return 1;
    }

    for (i = 0; i < bytes; i++) {
        src[i] = (uint8_t)((i * 73u + (i >> 4) * 19u) & 0xFFu);
    }
    memset(swz, 0, bytes);
    memset(rt, 0, bytes);

    swz_n = psp_tex_ge_swizzle(src, swz, w, h, psm);
    rt_n  = psp_tex_ge_unswizzle(swz, rt, w, h, psm);

    ok = (swz_n == bytes) && (rt_n == bytes) &&
         (memcmp(src, swz, bytes) != 0) &&
         (memcmp(src, rt, bytes) == 0);

    {
        char *p = detail, *end = detail + sizeof(detail) - 1;
        p = fmt_u32(p, end, (uint32_t)w);
        p = fmt_str(p, end, "x");
        p = fmt_u32(p, end, (uint32_t)h);
        p = fmt_str(p, end, " bytes=");
        p = fmt_u32(p, end, bytes);
        *p = '\0';
    }
    tt_report(label, ok, detail);

    free(src);
    free(swz);
    free(rt);
    return ok ? 0 : 1;
}

static int test_csm1_and_alpha(void)
{
    uint32_t src_t8[256] __attribute__((aligned(16)));
    uint32_t dst_t8[256] __attribute__((aligned(16)));
    uint32_t src_t4[16]  __attribute__((aligned(16)));
    uint32_t dst_t4[16]  __attribute__((aligned(16)));
    int i, ok_t8, ok_t4, fails = 0;
    char detail[128];

    for (i = 0; i < 256; i++) {
        uint8_t a = (i == 0x96) ? 0x00 : (i == 0x8E) ? 0x80 : (uint8_t)(i & 0x7Fu);
        src_t8[i] = ((uint32_t)a << 24) | ((uint32_t)i << 16) | ((uint32_t)(i ^ 0x55) << 8) | (uint32_t)i;
    }
    psp_tex_ge_convert_clut(src_t8, dst_t8, 256, 1);

    /* P170: index 0x8E must read PS2 entry 0x96 (alpha=0), and 0x96 must read 0x8E (alpha=0x80->0xFF) */
    ok_t8 = ((dst_t8[0x8E] & 0xFFu) == 0x96u) && ((dst_t8[0x8E] >> 24) == 0x00u) &&
            ((dst_t8[0x96] & 0xFFu) == 0x8Eu) && ((dst_t8[0x96] >> 24) == 0xFFu) &&
            (psp_tex_ge_alpha_expand(0x00) == 0x00) &&
            (psp_tex_ge_alpha_expand(0x40) == 0x80) &&
            (psp_tex_ge_alpha_expand(0x80) == 0xFF);
    {
        char *p = detail, *end = detail + sizeof(detail) - 1;
        p = fmt_str(p, end, "dst[8E]="); p = fmt_hex32(p, end, dst_t8[0x8E], 8);
        p = fmt_str(p, end, " dst[96]="); p = fmt_hex32(p, end, dst_t8[0x96], 8);
        *p = '\0';
    }
    tt_report("CSM1 T8 swap + PS2 alpha", ok_t8, detail);
    if (!ok_t8) fails++;

    for (i = 0; i < 16; i++) {
        uint8_t a = (i == 0) ? 0x00 : (i == 8) ? 0x40 : 0x80;
        src_t4[i] = ((uint32_t)a << 24) | (uint32_t)i;
    }
    psp_tex_ge_convert_clut(src_t4, dst_t4, 16, 0);
    ok_t4 = ((dst_t4[8] & 0xFFu) == 8u) && ((dst_t4[8] >> 24) == 0x80u) &&
            ((dst_t4[15] & 0xFFu) == 15u) && ((dst_t4[15] >> 24) == 0xFFu) &&
            (((uintptr_t)dst_t4 & 15u) == 0u);
    tt_report("T4 CLUT linear + 16B aligned", ok_t4, "16 entries");
    if (!ok_t4) fails++;

    return fails;
}

static int test_epoch_invalidation(void)
{
    uint32_t pal[256] __attribute__((aligned(16)));
    const uint32_t *ge1, *ge2, *ge3;
    uint32_t ge2_8e;
    PspGeDrawLog dl_before, dl_same, dl_after;
    int i, ok, fails = 0;
    char detail[128];

    psp_tex_ge_init(0, 256);
    for (i = 0; i < 256; i++) {
        pal[i] = 0x80000000u | (uint32_t)i;
    }

    ge1 = psp_tex_ge_bind_pal(0, pal, 256, 1, 1, 0);
    psp_tex_ge_get_drawlog(&dl_before);

    /* Mutate palette in-place WITHOUT bumping port_tex_epoch / dirty_flag:
       epoch-based tracking must NOT hash bytes or re-upload. */
    pal[0x96] = 0x80AABBCCu;
    ge2 = psp_tex_ge_bind_pal(0, pal, 256, 1, 0, 0);
    psp_tex_ge_get_drawlog(&dl_same);
    ge2_8e = ge2 ? ge2[0x8E] : 0u;

    /* Now simulate live palette edit: bump port_tex_epoch and pass dirty_flag=1 */
    port_tex_epoch++;
    ge3 = psp_tex_ge_bind_pal(0, pal, 256, 1, 1, 0);
    psp_tex_ge_get_drawlog(&dl_after);

    ok = (ge1 != NULL && ge2 == ge1 && ge3 == ge1) &&
         (dl_before.clut_uploads == 1u) &&
         (dl_same.clut_uploads == 1u) &&
         ((ge2_8e & 0x00FFFFFFu) == 0x00000096u) &&
         (dl_after.clut_uploads == 2u) &&
         (ge3[0x8E] == 0xFFAABBCCu);

    {
        char *p = detail, *end = detail + sizeof(detail) - 1;
        p = fmt_str(p, end, "up="); p = fmt_u32(p, end, dl_before.clut_uploads);
        p = fmt_str(p, end, "->");  p = fmt_u32(p, end, dl_same.clut_uploads);
        p = fmt_str(p, end, "->");  p = fmt_u32(p, end, dl_after.clut_uploads);
        p = fmt_str(p, end, " ge[8E]="); p = fmt_hex32(p, end, ge3 ? ge3[0x8E] : 0u, 8);
        *p = '\0';
    }
    tt_report("port_tex_epoch live pal edit", ok, detail);
    if (!ok) fails++;
    return fails;
}

static int test_edram_partitions(void)
{
    PspGeEdramLayout l32, l16;
    uint32_t cap32, cap16;
    int ok32, ok16, fails = 0;
    char detail[128];

    psp_tex_ge_init(0, 256);
    psp_tex_ge_get_layout(&l32);
    cap32 = l32.tex_top - l32.tex_base;
    ok32 = (l32.draw_off == 0x000000u) &&
           (l32.disp_off == 0x088000u) &&
           (l32.depth_off == 0x110000u) &&
           (l32.tex_base == 0x154000u) &&
           (l32.tex_top == 0x1C0000u) &&
           (l32.mesh_base == 0x1C0000u) &&
           (l32.mesh_size == 0x040000u) &&
           (cap32 == 432u * 1024u);
    {
        char *p = detail, *end = detail + sizeof(detail) - 1;
        p = fmt_str(p, end, "tex="); p = fmt_hex32(p, end, l32.tex_base, 6);
        p = fmt_str(p, end, "..");   p = fmt_hex32(p, end, l32.tex_top, 6);
        p = fmt_str(p, end, " (");   p = fmt_u32(p, end, cap32 >> 10);
        p = fmt_str(p, end, " KB) mesh="); p = fmt_hex32(p, end, l32.mesh_base, 6);
        *p = '\0';
    }
    tt_report("EDRAM partition color=32", ok32, detail);
    if (!ok32) fails++;

    psp_tex_ge_init(1, 256);
    psp_tex_ge_get_layout(&l16);
    cap16 = l16.tex_top - l16.tex_base;
    ok16 = (l16.draw_off == 0x000000u) &&
           (l16.disp_off == 0x044000u) &&
           (l16.depth_off == 0x088000u) &&
           (l16.tex_base == 0x0CC000u) &&
           (l16.tex_top == 0x1C0000u) &&
           (l16.mesh_base == 0x1C0000u) &&
           (l16.mesh_size == 0x040000u) &&
           (cap16 == 976u * 1024u);
    {
        char *p = detail, *end = detail + sizeof(detail) - 1;
        p = fmt_str(p, end, "tex="); p = fmt_hex32(p, end, l16.tex_base, 6);
        p = fmt_str(p, end, "..");   p = fmt_hex32(p, end, l16.tex_top, 6);
        p = fmt_str(p, end, " (");   p = fmt_u32(p, end, cap16 >> 10);
        p = fmt_str(p, end, " KB) mesh="); p = fmt_hex32(p, end, l16.mesh_base, 6);
        *p = '\0';
    }
    tt_report("EDRAM partition color=16", ok16, detail);
    if (!ok16) fails++;

    return fails;
}

static int test_cache_retention_and_gu(void)
{
    /* 7 textures of 256x256 T8 (64 KB each): 6 fit in 432 KB (384 KB), 7th overflows to RAM */
    static uint8_t tex_buf[7][64 * 1024] __attribute__((aligned(16)));
    uint32_t pal[256] __attribute__((aligned(16)));
    PspGeDrawLog dl;
    char drawlog_line[192];
    int i, f, swz = 0, ok_ret, ok_evict, fails = 0;

    for (i = 0; i < 256; i++) pal[i] = 0x80000000u | (uint32_t)i;
    for (i = 0; i < 7; i++) memset(tex_buf[i], i + 1, sizeof(tex_buf[i]));

    /* Exercise real GE/GU EABI32 <-> o32 calls in PPSSPP */
    psp_gu_init();
    psp_gu_start(0 /* GU_DIRECT */, (void *)((uintptr_t)gu_list | 0x40000000u));
    psp_tex_ge_init(0, 256);
    psp_tex_ge_configure_buffers();
    psp_tex_ge_bind_pal(0, pal, 256, 1, 1, 1);

    /* Frame 1: upload 6 textures into EDRAM + 1 RAM fallback */
    for (i = 0; i < 7; i++) {
        const void *p = psp_tex_ge_bind_tex(i, tex_buf[i], 256, 256, GU_PSM_T8, 1, 1, &swz);
        GuTexImageArgs ti = { 0, 256, 256, 256, p };
        psp_gu_tex_mode(GU_PSM_T8, 0, 0, swz);
        gu_teximage(&ti);
        psp_gu_tex_flush();
    }
    psp_gu_finish();
    psp_gu_sync(0, 0);
    psp_tex_ge_frame_end(0);

    /* Frames 2..5: reuse all 6 cached textures (100% >= 50%) -> must retain without evictions */
    for (f = 0; f < 4; f++) {
        for (i = 0; i < 6; i++) {
            psp_tex_ge_bind_tex(i, tex_buf[i], 256, 256, GU_PSM_T8, 0, 1, &swz);
        }
        psp_tex_ge_frame_end(0);
    }

    psp_tex_ge_get_drawlog(&dl);
    ok_ret = (dl.hits == 24u) && (dl.misses == 7u) && (dl.evictions == 0u) &&
             (dl.ram_fallbacks == 1u) && (dl.bytes_uploaded == 6u * 64u * 1024u);
    psp_tex_ge_format_drawlog(drawlog_line, sizeof drawlog_line);
    tt_report("Cache retention >=50% across frames", ok_ret, drawlog_line);
    if (!ok_ret) fails++;

    /* Frame 6: bind 7th (marks vr_full) and only 1 cached texture (64 KB / 384 KB < 50%) -> evicts */
    psp_tex_ge_bind_tex(0, tex_buf[0], 256, 256, GU_PSM_T8, 0, 1, &swz);
    psp_tex_ge_bind_tex(6, tex_buf[6], 256, 256, GU_PSM_T8, 0, 1, &swz);
    psp_tex_ge_frame_end(0);

    psp_tex_ge_get_drawlog(&dl);
    ok_evict = (dl.evictions == 6u) && (dl.edram_used == 0u);
    psp_tex_ge_format_drawlog(drawlog_line, sizeof drawlog_line);
    tt_report("Cache eviction <50% used", ok_evict, drawlog_line);
    if (!ok_evict) fails++;

    tt_log(drawlog_line);
    tt_log("\n");

    psp_gu_term();
    psp_tex_ge_shutdown();
    return fails;
}

int run_tex_tests(void)
{
    int fails = 0;
    fails += test_swizzle_format("Swizzle round-trip GU_PSM_T4",   64, 32, GU_PSM_T4);
    fails += test_swizzle_format("Swizzle round-trip GU_PSM_T8",   64, 32, GU_PSM_T8);
    fails += test_swizzle_format("Swizzle round-trip GU_PSM_5551", 32, 16, GU_PSM_5551);
    fails += test_swizzle_format("Swizzle round-trip GU_PSM_8888", 32, 16, GU_PSM_8888);
    fails += test_csm1_and_alpha();
    fails += test_epoch_invalidation();
    fails += test_edram_partitions();
    fails += test_cache_retention_and_gu();
    return fails;
}
