/* Host tests for flib render state/frame (host_render.c) and texture handles + swizzles (host_tex.c). */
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
    CHECK(flClear(0, 0x00112233) == 0);
    CHECK(fb[0] == 0xFF332211u && fb[640 * 448 - 1] == 0xFF332211u);
    CHECK(flClear(5, 0) == 0 && fb[0] == 0xFF332211u);
    flPS2SetClearColor(0);
    f0 = flFrame;
    CHECK(flFlip(0) == 1 && flFrame == f0 + 1 && flPs2State[0x3D8] == 1 && fb[7] == 0xFF332211u);
    flPS2SetClearColor(0x000000FF);
    flFlip(0);
    CHECK(flPs2State[0x3D8] == 0 && fb[7] == 0xFFFF0000u);
    flPS2SetDispalyXY(3, 4); port_display_offset(&x, &y); CHECK(x == 3 && y == 4);
}

int main(void) {
    test_swizzle();
    test_sizes();
    test_handles();
    test_render_state();
    test_frame();
    if (fails) { fprintf(stderr, "test_host_gfx: %d failures\n", fails); return 1; }
    puts("test_host_gfx: OK");
    return 0;
}
