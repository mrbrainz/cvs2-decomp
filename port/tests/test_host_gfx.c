/* Host tests for flib render state/frame (host_render.c), texture handles + swizzles (host_tex.c) and the
   2D draw path (host_draw.c). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port_gfx.h"
#include "port_host.h"

static int fails;
#define CHECK(c) do { if (!(c)) { fprintf(stderr, "%s:%d: CHECK(%s) failed\n", __FILE__, __LINE__, #c); fails++; } } while (0)

typedef float FMATRIX[4][4];
extern FMATRIX flMATRIX[35];
extern unsigned char flPs2State[0x420];
void *flPS2GetSystemBuffAdrs(int h);

/* Recover where each source element (nibble for 4-bit, byte for 8-bit) lands, from one conversion per
   address bit: element value = bit b of its index. Returns 1 if it is a permutation of all n elements. */
static int swizzle_map(int type, int w, int h, int *map) {
    int n = type ? w * h : w * h, bits = 0, b, i, ok = 1;
    int bytes = type ? n : n / 2;
    unsigned char *src = malloc(bytes), *dst = malloc(bytes);
    char *seen = calloc(n, 1);
    while ((1 << bits) < n) bits++;
    memset(map, 0, n * sizeof *map);
    for (b = 0; b < bits; b++) {
        for (i = 0; i < bytes; i++)
            src[i] = type ? (unsigned char)((i >> b) & 1)
                          : (unsigned char)(((2 * i) >> b & 1) | ((2 * i + 1) >> b & 1) << 4);
        memset(dst, 0xEE, bytes);
        CHECK(flPS2Conv4_8_32(w, h, src, dst, type) == 0);
        for (i = 0; i < n; i++) {
            int v = type ? dst[i] : (i & 1 ? dst[i >> 1] >> 4 : dst[i >> 1] & 0xF);
            if (v > 1) ok = 0;
            map[i] |= (v & 1) << b;
        }
    }
    for (i = 0; i < n && ok; i++) {
        if (map[i] < 0 || map[i] >= n || seen[map[i]]) ok = 0;
        else seen[map[i]] = 1;
    }
    free(src); free(dst); free(seen);
    return ok;
}

static void test_swizzle(void) {
    static int m1[128 * 128], m2[256 * 256];
    int i, x, y;
    /* one page each: a permutation of every element */
    CHECK(swizzle_map(1, 128, 64, m1));
    /* first CT32 dword of an 8-bit page = source bytes 0, (2,4), 8, (2,12): column table 0 */
    CHECK(m1[0] == 0 && m1[1] == 2 * 128 + 4 && m1[2] == 8 && m1[3] == 2 * 128 + 12);
    /* two pages wide, two high: page (px, py) of the source = the 1-page map placed at
       dst + py*pw*0x2000 + px*0x100 with a pw*256-byte row stride */
    CHECK(swizzle_map(1, 256, 128, m2));
    for (i = 0; i < 128 * 64; i++) {
        int sx = m1[i] % 128, sy = m1[i] / 128, row = i / 256, col = i % 256;
        for (y = 0; y < 2; y++)
            for (x = 0; x < 2; x++) {
                int d = y * 2 * 0x2000 + x * 0x100 + row * 512 + col;
                if (m2[d] != (y * 64 + sy) * 256 + x * 128 + sx) { fails++; fprintf(stderr, "8-bit page tiling at %d\n", d); return; }
            }
    }
    CHECK(swizzle_map(0, 128, 128, m1));
    /* first CT32 nibbles of a 4-bit page: column table 0 = nibbles 0, (2,4), 8, (2,12) of 128-nibble rows */
    CHECK(m1[0] == 0 && m1[1] == 2 * 128 + 4 && m1[2] == 8 && m1[3] == 2 * 128 + 12);
    CHECK(swizzle_map(0, 256, 256, m2));
    for (i = 0; i < 128 * 128; i++) {
        int sx = m1[i] % 128, sy = m1[i] / 128, row = i / 512, col = i % 512;
        for (y = 0; y < 2; y++)
            for (x = 0; x < 2; x++) {
                int d = y * 2 * 0x4000 + x * 0x200 + row * 1024 + col;
                if (m2[d] != (y * 128 + sy) * 256 + x * 128 + sx) { fails++; fprintf(stderr, "4-bit page tiling at %d\n", d); return; }
            }
    }
    CHECK(flPS2Conv4_8_32(128, 64, 0, 0, 2) == -1);
}

static void test_sizes(void) {
    FLTexture t;
    unsigned char px[8] = {0, 0, 0, 0xFF, 0, 0, 0, 0x40};
    CHECK(flPS2GetTextureBuffWidth(1) == 1 && flPS2GetTextureBuffWidth(2) == 1);
    CHECK(flPS2GetTextureBuffWidth(3) == 2 && flPS2GetTextureBuffWidth(32) == 5);
    CHECK(flPS2GetTextureBuffWidth(1024) == 10 && flPS2GetTextureBuffWidth(2000) == 1);
    memset(&t, 0, sizeof t);
    t.width = 256; t.height = 256; t.psm = 0x14;
    CHECK(flPS2GetTextureVramBlock(&t) == 2 * 2 * 32 && flPS2GetTextureSize(&t) == 256 * 128);
    t.width = 64; t.height = 32; t.psm = 0x13;
    CHECK(flPS2GetTextureVramBlock(&t) == 32 && flPS2GetTextureSize(&t) == 64 * 32);
    t.psm = 0;
    CHECK(flPS2GetTextureVramBlock(&t) == 32 && flPS2GetTextureSize(&t) == 64 * 32 * 4);
    t.psm = 1; CHECK(flPS2GetTextureSize(&t) == 64 * 32 * 3);
    t.psm = 2; t.height = 128; CHECK(flPS2GetTextureVramBlock(&t) == 2 * 32);
    t.height = 1; CHECK(flPS2GetPaletteVramBlock(&t) == 2);
    t.height = 16; CHECK(flPS2GetPaletteVramBlock(&t) == 4);
    flPS2ConvertAlpha(px, 2, 1);
    CHECK(px[3] == 0x80 && px[7] == 0x20);
    px[3] = 1; px[7] = 0; flPS2ConvertAlpha(px, 2, 1);
    CHECK(px[3] == 1 && px[7] == 0);
}

static void test_handles(void) {
    static unsigned char img[64 * 32 + 256 * 4], direct[32 * 32 * 4];
    FLThd thd = {64, 32, 0x24, img}, d32 = {32, 32, 0x04, direct};
    PLContext c;
    unsigned h, h2, ph;
    FLTexture *t, *p;
    int i, n0 = flCTNum;
    for (i = 0; i < 64 * 32; i++) img[i] = (unsigned char)i;
    for (i = 0; i < 256 * 4; i++) img[64 * 32 + i] = (unsigned char)(i * 7);
    h = flCreateTextureFromMemory(&thd, 0x5);
    ph = h >> 16;
    CHECK((h & 0xFFFF) == 1 && ph == 1 && flCTNum == n0 + 2);
    t = &flTexture[0]; p = &flPalette[0];
    CHECK(t->used == 1 && t->psm == 0x13 && t->width == 64 && t->height == 32 && t->flags == 5);
    CHECK(t->tw == 6 && t->th == 5 && t->size == 64 * 32 && t->blocks == 32 && t->bpp == 1);
    CHECK(memcmp(port_texture_pixels(1), img, 64 * 32) == 0);
    CHECK(p->used == 1 && p->psm == 0 && p->width == 16 && p->height == 16 && p->size == 1024);
    CHECK(memcmp(flPS2GetSystemBuffAdrs(p->mem), img + 64 * 32, 1024) == 0);

    /* lock: direct pointer + context like plMEMSetContextFromThd */
    t->dirty = 0;
    CHECK(flLockTexture(0, 1, &c, 0) == 1);
    CHECK(c.ptr == port_texture_pixels(1) && c.width == 64 && c.height == 32 && c.bpp == 1 && c.pitch == 64);
    CHECK((c.desc & 2) && (c.desc & 4));
    ((unsigned char *)c.ptr)[5] = 0xAA;
    CHECK(flUnlockTexture(1) == 1 && t->dirty == 1 && ((unsigned char *)port_texture_pixels(1))[5] == 0xAA);
    CHECK(flLockPalette(0, 1, &c, 0) == 1 && c.width == 0x100 && c.height == 1 && c.bpp == 4 && c.pitch == 1024);
    CHECK(c.ch[3][1] == 24 && c.ch[2][1] == 16 && c.ch[0][1] == 0);
    CHECK(flUnlockPalette(1) == 1);
    CHECK(flLockTexture(0, 0, &c, 0) == 0 && flLockTexture(0, 257, &c, 0) == 0 && flLockTexture(0, 9, &c, 0) == 0);

    /* direct 32-bit: alpha converted, no palette */
    for (i = 0; i < 32 * 32; i++) direct[i * 4 + 3] = 0xFF;
    h2 = flCreateTextureFromMemory(&d32, 0);
    CHECK(h2 == 2 && flTexture[1].psm == 0 && ((unsigned char *)port_texture_pixels(2))[3] == 0x80);

    /* plain context path, then reload marks dirty */
    CHECK(plMEMSetContextFromThd(&c, &d32) == 1 && c.bpp == 4 && c.pitch == 128 && !(c.desc & 4));
    c.ptr = 0;
    h = flCreateTextureHandle(&c, 0);
    CHECK(h == 3 && flTexture[2].mem != 0 && flTexture[2].size == 32 * 32 * 4);
    flTexture[2].dirty = 0;
    { unsigned hl[1] = {3}; CHECK(flReloadTexture(1, hl) == 1 && flTexture[2].dirty == 1); }

    /* release frees the slot for reuse; bad handles return 0 */
    CHECK(flReleaseTextureHandle(2) == 1 && !flTexture[1].used && flPS2GetTextureHandle() == 2);
    flCTNum--;
    CHECK(flReleaseTextureHandle(0) == 0 && flReleaseTextureHandle(300) == 0 && flReleaseTextureHandle(2) == 0);
    CHECK(flReleasePaletteHandle(1) == 1 && flReleaseTextureHandle(1) == 1 && flReleaseTextureHandle(3) == 1);
    CHECK(flCTNum == n0);
}

static void test_render_state(void) {
    float m[16] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16};
    int vp[6] = {0, 0, 640, 448, 0, 0};
    CHECK(flSetRenderState(1, 1) == 1 && (flSystemRenderState & 0x380) == 0x100 && flGetRenderState(1) == 1);
    flSetRenderState(1, 2); CHECK(flGetRenderState(1) == 2);
    flSetRenderState(1, 7); CHECK(flGetRenderState(1) == 0);
    flSetRenderState(2, 2); CHECK((flSystemRenderState & 0xC) == 8);
    flSetRenderState(0x15, 2); CHECK(flGetRenderState(0x15) == 2);
    flSetRenderState(0x15, 1); CHECK(flGetRenderState(0x15) == 1);
    flSetRenderState(0xC, 1); CHECK(flSystemRenderState & 0x40);
    flSetRenderState(0x12, 0x8000); CHECK((flSystemRenderState & 0x18000) == 0x8000);
    flSetRenderState(0x64, 1); CHECK(flSystemRenderState & 0x20000);
    flSetRenderState(0x5C, 0x12000000); CHECK((flSystemRenderState >> 24) == 0x12 && (flSystemRenderState & 0x20000));
    flSetRenderState(0xD, 0x400); flSetRenderState(0x5D, 0x44);
    CHECK((flSystemRenderOperation & 0xCFF) == 0x444);
    flSetRenderState(4, 0x30001); CHECK(flTextureStage[0] == 0x30001 && flGetRenderState(4) == 0x30001);
    flSetRenderState(0x14, 0x00102030); CHECK(flGetRenderState(0x14) == 0x00102030);
    flSetRenderState(0x1A, (uintptr_t)m);
    CHECK((flMATRIXFLAG & 2) && flMATRIX[1][3][3] == 16.0f && flGetRenderState(0x1A) == (uintptr_t)flMATRIX[1]);
    flSetRenderState(0x1A, 0); CHECK(!(flMATRIXFLAG & 2));
    flSetRenderState(0x17, (uintptr_t)m); CHECK(flMATRIXFLAG == ~0u && flMATRIX[32][0][1] == 2.0f);
    { float f = 1.0f; memcpy(&vp[5], &f, 4); }
    CHECK(flSetRenderState(0x18, (uintptr_t)vp) == 1);
    flSetRenderState(0x67, 3); CHECK(flGetRenderState(0x67) == 0);
    CHECK(flGetRenderState(0x5C) == 0 && flSetRenderState(0x13, 0) == 1);
    CHECK(flBeginRender() == 1 && flPs2State[0x3D4] == 1 && flEndRender() == 1 && flPs2State[0x3D4] == 2);
}

static void test_frame(void) {
    uint32_t *fb;
    int f0, x, y;
    port_gfx_set_headless(1);
    CHECK(flInitialize() == 1 && flFrame == 0 && flCTNum == 0);
    fb = port_framebuffer();
    CHECK(fb && flWidth == 640 && flHeight == 448 && fb[0] == 0xFF000000u);
    CHECK(flClear(1, 0x00112233) == 0);   /* P165: mode 1 colour and Z */
    CHECK(fb[0] == 0xFF332211u && fb[640 * 448 - 1] == 0xFF332211u);
    CHECK(flClear(0, 0x00445566) == 0 && fb[0] == 0xFF332211u);   /* mode 0: Z only (TEST AFAIL ZB_ONLY) */
    CHECK(flClear(5, 0) == 0 && fb[0] == 0xFF332211u);
    flPS2SetClearColor(0);
    f0 = flFrame;
    CHECK(flFlip(0) == 1 && flFrame == f0 + 1 && flPs2State[0x3D8] == 1 && fb[7] == 0xFF332211u);
    flClear(0, 0); CHECK(fb[7] == 0xFF000000u);   /* colour 0: black, as the PS2 buffer swap clears */
    flFlip(0);
    flPS2SetClearColor(0x000000FF);
    flFlip(0);
    CHECK(flPs2State[0x3D8] == 1 && fb[7] == 0xFFFF0000u);
    flPS2SetClearColor(0x0000FF00);       /* set during a frame: under that frame (PS2 flFlip clears, then draws the list) */
    flClear(0, 0); CHECK(fb[7] == 0xFF00FF00u);
    flClear(1, 0x00112233); flBeginRender(); flClear(0, 0); CHECK(fb[7] == 0xFF332211u);   /* once a frame */
    flFlip(0); CHECK(fb[7] == 0xFF332211u);
    flPS2SetDispalyXY(3, 4); port_display_offset(&x, &y); CHECK(x == 3 && y == 4);
}

/* ---- 2D draw path (host_draw.c) ---- */
static uint32_t px(int x, int y) { return port_framebuffer()[y * flWidth + x]; }
static unsigned make_tex(int format, int w, int h, unsigned char *buf) {
    FLThd thd;
    thd.w = (short)w; thd.h = (short)h; thd.format = (unsigned)format; thd.pixels = buf;
    return flCreateTextureFromMemory(&thd, 0);
}
static void test_draw(void) {
    static unsigned char rgba[32 * 32 * 4], idx8[32 * 32 + 256 * 4], idx4[32 * 32 / 2 + 16 * 4];
    static const unsigned char quad[4][4] = {{0xFF, 0, 0, 0xFF}, {0, 0xFF, 0, 0xFF}, {0, 0, 0xFF, 0xFF}, {0xFF, 0xFF, 0xFF, 0xFF}};
    FLPSSprT s;
    FLPSSprF f;
    FLPSTriT t;
    unsigned h;
    int x, y, i;
    flInitialize();
    memset(flPs2State + 0x38C, 0, 8);
    CHECK(port_alpha_reg(0x32) == 0x44 && port_alpha_reg(1) == (0x80LL << 32 | 0xA8) && port_alpha_reg(0x0F) == -1);
    CHECK(flPS2ConvColor(0xFF80FF00, 0) == 0x80408000u && flPS2ConvColor(0xFF80FF00, 1) == 0x8080FF00u);
    /* CT32 32x32: quadrants red, green / blue, white */
    for (y = 0; y < 32; y++)
        for (x = 0; x < 32; x++) memcpy(rgba + (y * 32 + x) * 4, quad[(y >= 16) * 2 + (x >= 16)], 4);
    h = make_tex(4, 32, 32, rgba);
    CHECK(h == 1);
    flSetRenderState(4, h);
    flSetRenderState(0x5D, 1);            /* end_render: FIX 0x80, Cs opaque */
    flSetRenderState(0x61, 0x10000);      /* point sampling */
    flClear(1, 0);
    memset(&s, 0, sizeof s);
    s.x0 = 100; s.y0 = 50; s.x1 = 164; s.y1 = 114; s.q0 = s.q1 = 1;
    s.col = 0xFFFFFFFF; s.s1 = s.t1 = 1;
    CHECK(flps0F00(&s) == 1);
    CHECK(px(100, 50) == 0x800000FFu);    /* red, frame alpha = As 0x80 */
    CHECK(px(163, 50) == 0x8000FF00u);    /* green */
    CHECK(px(100, 113) == 0x80FF0000u);   /* blue */
    CHECK(px(163, 113) == 0x80FFFFFFu);   /* white */
    CHECK(px(131, 81) == 0x800000FFu && px(132, 82) == 0x80FFFFFFu);   /* 2x scale: texel 15 / 16 boundary */
    CHECK(px(99, 50) == 0xFF000000u && px(164, 50) == 0xFF000000u && px(100, 49) == 0xFF000000u && px(100, 114) == 0xFF000000u);
    /* half vertex colour modulates: 0x80 -> 0x40, 0xFF * 0x40 >> 7 = 0x7F */
    s.col = 0xFF808080; s.x0 = 0; s.y0 = 0; s.x1 = 32; s.y1 = 32;
    flps0F00(&s);
    CHECK(px(0, 0) == 0x8000007Fu && px(31, 31) == 0x807F7F7Fu);
    /* flipped UV mirrors */
    s.col = 0xFFFFFFFF; s.s0 = 1; s.s1 = 0; s.x0 = 200; s.x1 = 232;
    flps0F00(&s);
    CHECK(px(200, 0) == 0x8000FF00u && px(231, 0) == 0x800000FFu);
    s.s0 = 0; s.s1 = 1;
    /* display offset (flPs2State+0x38C/0x390) shifts left/up */
    i = 100; memcpy(flPs2State + 0x38C, &i, 4);
    s.x0 = 300; s.x1 = 332; s.y0 = 200; s.y1 = 232;
    flps0F00(&s);
    CHECK(px(200, 200) == 0x800000FFu);
    i = 0; memcpy(flPs2State + 0x38C, &i, 4);
    /* no texture bound -> 0, nothing drawn */
    flSetRenderState(4, 0);
    s.x0 = 400; s.x1 = 410; s.y0 = 400; s.y1 = 410;
    CHECK(flps0F00(&s) == 0 && px(405, 405) == 0xFF000000u);
    /* flat sprite, alpha blend (begin_render 0x32: Cs*As + Cd*(1-As)): alpha 0x80 -> 0x40 = 1/2 over black */
    flSetRenderState(0x5D, 0x32);
    memset(&f, 0, sizeof f);
    f.x0 = 10; f.y0 = 300; f.x1 = 20; f.y1 = 310; f.col = 0x80FF0000;
    CHECK(flps0D00(&f) == 1);
    CHECK(px(10, 300) == 0x4000007Fu && px(19, 309) == 0x4000007Fu && px(20, 300) == 0xFF000000u);
    f.col = 0xFF0000FF;                    /* opaque blue over it */
    flps0D00(&f);
    CHECK(px(15, 305) == 0x80FF0000u);
    /* op 0x02 (ALPHA 0x88): Cs*As only; op 0x12 (0x48): Cs*As + Cd, additive */
    CHECK(port_alpha_reg(0x02) == 0x88 && port_alpha_reg(0x12) == 0x48);
    flSetRenderState(0x5D, 0x02);
    f.col = 0xFFFF0000;
    flps0D00(&f);
    CHECK(px(15, 305) == 0x800000FFu);
    flSetRenderState(0x5D, 0x12);
    f.col = 0xFF0000FF;
    flps0D00(&f);
    CHECK(px(15, 305) == 0x80FF00FFu);
    /* T8 with a 32-bit CLUT (file order, alpha as stored): index = quadrant */
    flSetRenderState(0x5D, 1);
    for (y = 0; y < 32; y++)
        for (x = 0; x < 32; x++) idx8[y * 32 + x] = (unsigned char)((y >= 16) * 2 + (x >= 16));
    memset(idx8 + 32 * 32, 0, 256 * 4);
    for (i = 0; i < 4; i++) { memcpy(idx8 + 32 * 32 + i * 4, quad[i], 4); idx8[32 * 32 + i * 4 + 3] = 0x80; }
    h = make_tex(0x24, 32, 32, idx8);
    CHECK((h & 0xFFFF) != 0 && (h >> 16) != 0);
    flSetRenderState(4, h);
    s.x0 = 0; s.y0 = 100; s.x1 = 32; s.y1 = 132;
    CHECK(flps0F00(&s) == 1);
    CHECK(px(0, 100) == 0x800000FFu && px(31, 100) == 0x8000FF00u && px(0, 131) == 0x80FF0000u && px(31, 131) == 0x80FFFFFFu);
    /* P170: CSM1 swaps index bits 3 and 4: index 8 reads entry 0x10 (blue), index 0x10 reads entry 8 (green) */
    for (y = 0; y < 32; y++)
        for (x = 0; x < 32; x++) idx8[y * 32 + x] = (unsigned char)(x < 16 ? 0x08 : 0x10);
    memset(idx8 + 32 * 32, 0, 256 * 4);
    memcpy(idx8 + 32 * 32 + 0x08 * 4, quad[1], 4); idx8[32 * 32 + 0x08 * 4 + 3] = 0x80;
    memcpy(idx8 + 32 * 32 + 0x10 * 4, quad[2], 4); idx8[32 * 32 + 0x10 * 4 + 3] = 0x80;
    h = make_tex(0x24, 32, 32, idx8);
    flSetRenderState(4, h);
    s.x0 = 0; s.y0 = 140; s.x1 = 32; s.y1 = 172;
    CHECK(flps0F00(&s) == 1);
    CHECK(px(0, 140) == 0x80FF0000u && px(31, 140) == 0x8000FF00u);
    s.y0 = 100; s.y1 = 132;
    /* T4 (low nibble = even pixel) with a 16-bit CLUT: 1 = red, 2 = green (5:5:5:1) */
    for (i = 0; i < 32 * 32 / 2; i++) idx4[i] = 0x21;
    memset(idx4 + 32 * 32 / 2, 0, 16 * 4);
    idx4[512 + 2] = 0x1F; idx4[512 + 3] = 0x80;                 /* entry 1: R=31, A=1 */
    idx4[512 + 4] = 0xE0; idx4[512 + 5] = 0x83;                 /* entry 2: G=31, A=1 */
    h = make_tex(0x12, 32, 32, idx4);
    flSetRenderState(4, h);
    s.x0 = 40; s.x1 = 72;
    flps0F00(&s);
    CHECK(px(40, 100) == 0x800000F8u && px(41, 100) == 0x8000F800u);
    /* textured triangle (lower-left half of a 32x32 square, CT32 texture) */
    flSetRenderState(4, 1);
    memset(&t, 0, sizeof t);
    t.v[0][0] = 300; t.v[0][1] = 300; t.v[1][0] = 300; t.v[1][1] = 332; t.v[2][0] = 332; t.v[2][1] = 332;
    for (i = 0; i < 3; i++) t.v[i][3] = 1;
    t.st[1][1] = 1; t.st[2][0] = 1; t.st[2][1] = 1;
    t.col = 0xFFFFFFFF;
    CHECK(flps0600(&t) == 1);
    CHECK(px(300, 301) == 0x800000FFu && px(301, 331) == 0x80FF0000u && px(331, 331) == 0x80FFFFFFu);
    CHECK(px(331, 300) == 0xFF000000u && px(310, 305) == 0xFF000000u);
    /* the shared diagonal is drawn once: the other half fills exactly the rest */
    t.v[1][0] = 332; t.v[1][1] = 300; t.st[1][0] = 1; t.st[1][1] = 0;
    { int n = 0; uint32_t *fb = port_framebuffer();
      flSetRenderState(0x5D, 0x02); flClear(1, 0);
      t.v[1][0] = 300; t.v[1][1] = 332; flps0600(&t);
      t.v[1][0] = 332; t.v[1][1] = 300; flps0600(&t);
      for (y = 290; y < 340; y++) for (x = 290; x < 340; x++) if (fb[y * flWidth + x] != 0xFF000000u) n++;
      CHECK(n == 32 * 32);
      CHECK(px(331, 300) == 0x8000FF00u && px(300, 300) == 0x800000FFu); }
}

/* GS TEST (flSetRenderState 0x67 -> Z test, alpha test drop As == 0) and TEX1 bilinear (operation bit 0x10000 clear). */
static void flat(float x, float y, float z, unsigned col) {
    FLPSSprF f;
    memset(&f, 0, sizeof f);
    f.x0 = x; f.y0 = y; f.x1 = x + 4; f.y1 = y + 4; f.z0 = f.z1 = z; f.q0 = f.q1 = 1; f.col = col;
    flps0D00(&f);
}
static void test_tests(void) {
    static unsigned char rgba[32 * 32 * 4];
    float r = 65535.0f;
    FLPSSprT s;
    unsigned h;
    int x, y;
    flInitialize();
    memset(flPs2State + 0x38C, 0, 8);
    memcpy(flPs2State + 0x30, &r, 4);
    flSetRenderState(0x5D, 1);
    flClear(0, 0);
    CHECK(port_gs_test == 0);
    flat(10, 10, 0.5f, 0xFF00FF00); CHECK(px(11, 11) == 0x8000FF00u);   /* no TEST sent yet: drawn */
    flClear(0, 0);
    flSetRenderState(0x67, 1); CHECK(port_gs_test == 0x5000F);          /* GEQUAL */
    flat(10, 10, 0.0f, 0xFFFF0000); CHECK(px(11, 11) == 0x800000FFu);   /* Z r/2 >= 0 */
    flat(10, 10, 0.5f, 0xFF00FF00); CHECK(px(11, 11) == 0x800000FFu);   /* farther: rejected */
    flat(10, 10, 0.0f, 0xFF00FF00); CHECK(px(11, 11) == 0x8000FF00u);   /* equal: GEQUAL passes */
    flat(10, 10, -0.5f, 0xFF0000FF); CHECK(px(11, 11) == 0x80FF0000u);  /* nearer */
    flSetRenderState(0x67, 3); CHECK(port_gs_test == 0x7000F);          /* GREATER */
    flat(10, 10, -0.5f, 0xFFFF0000); CHECK(px(11, 11) == 0x80FF0000u);
    flSetRenderState(0x67, 7); CHECK(port_gs_test == 0x3000F);          /* ALWAYS */
    flat(10, 10, 0.9f, 0xFFFF0000); CHECK(px(11, 11) == 0x800000FFu);
    flat(10, 10, 0.9f, 0x0000FF00); CHECK(px(11, 11) == 0x800000FFu);   /* As 0: alpha test drops it */
    flSetRenderState(0x67, 0); CHECK(port_gs_test == 0x1000F);          /* NEVER */
    flat(10, 10, -1.0f, 0xFF00FF00); CHECK(px(11, 11) == 0x800000FFu);
    flSetRenderState(0x67, 1);
    flClear(0, 0);                                                      /* Z back to 0 */
    flat(10, 10, 0.99f, 0xFF00FF00); CHECK(px(11, 11) == 0x8000FF00u);
    flSetRenderState(0x67, 7);
    /* bilinear: red 0 for x < 16, 0xFF for x >= 16, stretched 2x; pixel 31 samples u*w = 15.75 */
    for (y = 0; y < 32; y++)
        for (x = 0; x < 32; x++) {
            unsigned char *p = rgba + (y * 32 + x) * 4;
            p[0] = x < 16 ? 0 : 0xFF; p[1] = p[2] = 0; p[3] = 0xFF;
        }
    h = make_tex(4, 32, 32, rgba);
    flSetRenderState(4, h);
    memset(&s, 0, sizeof s);
    s.x1 = 64; s.y1 = 64; s.q0 = s.q1 = 1; s.col = 0xFFFFFFFF; s.s1 = s.t1 = 1;
    flClear(0, 0);
    flSetRenderState(0x61, 0x10000); CHECK(flSystemRenderOperation & 0x10000);
    flps0F00(&s);
    CHECK((px(31, 10) & 0xFF) == 0 && (px(32, 10) & 0xFF) == 0xFF);       /* NEAREST */
    flSetRenderState(0x61, 0); CHECK(!(flSystemRenderOperation & 0x10000));
    flps0F00(&s);
    CHECK((px(31, 10) & 0xFF) == 0x40 && (px(32, 10) & 0xFF) == 0xBF);    /* LINEAR: 0.25, 0.75 */
    CHECK((px(0, 10) & 0xFF) == 0x40 && (px(63, 10) & 0xFF) == 0xBF);     /* REPEAT: edges blend with the wrapped texel */
    flReleaseTextureHandle(h);
}

/* GS raster drawTriangle truncates interpolated Gouraud channels before texture/blend. */
static void test_triangle_gouraud_truncation(void) {
    PortVtx v[3] = {0};
    PortGsCtx ctx = {0x44, 0};
    flClear(0, 0);
    v[0].x = 0; v[0].y = 0;
    v[1].x = 16; v[1].y = 0;
    v[2].x = 0; v[2].y = 16;
    for (int i = 0; i < 3; i++) { v[i].q = 1; v[i].c[3] = 0x80; }
    v[1].c[0] = 8;
    port_draw_triangle_x(v, NULL, NULL, &ctx);
    /* At pixel (1,1), vertex 1 weighs 1.5/16: red = 0.75, so GS writes 0. */
    CHECK(px(1, 1) == 0x80000000u);
}


/* P99: presentation rectangles (pillarbox, letterbox, stretch, integer scale, too-small output). */
static void test_fit_rect(void) {
    int r[4];
    port_gfx_fit_rect(1920, 1080, 640, 448, 1, 0, r);   /* 16:9 output, 4:3 -> pillarbox 1440x1080 */
    CHECK(r[0] == 240 && r[1] == 0 && r[2] == 1440 && r[3] == 1080);
    port_gfx_fit_rect(1000, 1000, 640, 448, 1, 0, r);   /* square output -> letterbox 1000x750 */
    CHECK(r[0] == 0 && r[1] == 125 && r[2] == 1000 && r[3] == 750);
    port_gfx_fit_rect(1920, 1080, 640, 448, 0, 0, r);   /* stretch fills */
    CHECK(r[0] == 0 && r[1] == 0 && r[2] == 1920 && r[3] == 1080);
    port_gfx_fit_rect(1920, 1080, 640, 448, 1, 1, r);   /* integer 2x: 896 lines, 4:3 width 1195 */
    CHECK(r[3] == 896 && r[2] == 1195 && r[0] == 362 && r[1] == 92);
    port_gfx_fit_rect(1920, 1080, 640, 448, 0, 1, r);   /* integer 2x, own pixel aspect */
    CHECK(r[2] == 1280 && r[3] == 896 && r[0] == 320 && r[1] == 92);
    port_gfx_fit_rect(1200, 1800, 640, 448, 0, 1, r);   /* width limits k: 3x would be 1920 wide -> 1x */
    CHECK(r[2] == 640 && r[3] == 448);
    port_gfx_fit_rect(1200, 1800, 640, 448, 1, 1, r);   /* 4:3 integer: 2x = 1195 wide fits */
    CHECK(r[2] == 1195 && r[3] == 896);
    port_gfx_fit_rect(500, 400, 640, 448, 1, 1, r);     /* smaller than one frame -> fit 4:3 */
    CHECK(r[2] == 500 && r[3] == 375 && r[1] == 12);
    port_gfx_fit_rect(0, 0, 640, 448, 1, 0, r);
    CHECK(r[2] == 0 && r[3] == 0);
}

/* P164: host_image.c parsers on a synthetic TIM2 shaped like SysFont (128-byte aligned, 8-bit, 256-colour CT32
   CLUT) and a minimal 24-bit BMP. */
int plTIM2SetContextFromImage(PLContext *c, const unsigned char *f);
int plTIM2SetPaletteContextFromImage(PLContext *c, const unsigned char *f);
const unsigned char *plTIM2GetPixelAddressFromImage(const unsigned char *f);
const unsigned char *plTIM2GetPaletteAddressFromImage(const unsigned char *f);
int plBMPSetContextFromImage(PLContext *c, const unsigned char *f);
const unsigned char *plBMPGetPixelAddressFromImage(const unsigned char *f);
static void test_image_parsers(void) {
    static unsigned char f[0x80 + 0x80 + 64 * 32 + 0x400];
    unsigned char *h = f + 0x80, bmp[0x36 + 12] = {0};
    PLContext c;
    memcpy(f, "TIM2\x04\x01\x01\x00", 8);
    h[0xC] = 0x80;              /* header bytes: 0x30 aligned to 128 already covers them */
    h[0xE] = 0; h[0xF] = 1;     /* 256 colours */
    h[4] = 0; h[5] = 4;         /* CLUT bytes 0x400 */
    h[8] = 0; h[9] = 8;         /* image bytes 0x800 */
    h[0x11] = 1; h[0x12] = 3; h[0x13] = 5;
    h[0x14] = 64; h[0x16] = 32;
    memset(&c, 0xEE, sizeof c);
    CHECK(plTIM2SetContextFromImage(&c, f) == 1);
    CHECK(c.desc == 4 && c.width == 64 && c.height == 32 && c.bpp == 1 && c.pitch == 64 && c.ch[0][0] == 0);
    CHECK(plTIM2GetPixelAddressFromImage(f) == h + 0x80);
    CHECK(plTIM2GetPaletteAddressFromImage(f) == h + 0x80 + 0x800);
    CHECK(plTIM2SetPaletteContextFromImage(&c, f) == 1);
    CHECK(c.desc == 0 && c.width == 0x100 && c.height == 1 && c.bpp == 4 && c.pitch == 0x400 && c.ch[3][1] == 24);
    f[6] = 2;                   /* two pictures: refused, as the asm */
    CHECK(plTIM2SetContextFromImage(&c, f) == 0 && plTIM2GetPixelAddressFromImage(f) == 0);
    bmp[0] = 'B'; bmp[1] = 'M'; bmp[0xA] = 0x36; bmp[0x12] = 2; bmp[0x16] = 2; bmp[0x1C] = 24;
    CHECK(plBMPSetContextFromImage(&c, bmp) == 1 && c.width == 2 && c.height == 2 && c.bpp == 3 && c.ch[0][1] == 16);
    CHECK(plBMPGetPixelAddressFromImage(bmp) == bmp + 0x36);
}

int main(void) {
    test_image_parsers();
    test_fit_rect();
    test_swizzle();
    test_sizes();
    test_handles();
    test_render_state();
    test_frame();
    test_draw();
    test_tests();
    test_triangle_gouraud_truncation();
    if (fails) { fprintf(stderr, "test_host_gfx: %d failures\n", fails); return 1; }
    puts("test_host_gfx: OK");
    return 0;
}
