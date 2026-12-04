/* Host tests for the flib sprite-set shims (shims/host_ss.c): lz_ext3, check_cache ageing, flCreateSSHandle
   palettes, flTransSS upload + draw (cache slots, sub-tile layout, H flip, palette select). Synthetic data only. */
#include <stdio.h>
#include <string.h>
#include "port_gfx.h"

extern unsigned char flPs2State[0x420];
extern int SeqSpHandle[16][4];
void *flPS2GetSystemBuffAdrs(int h);
void lz_ext3(const unsigned char *src, unsigned char *dst, unsigned char *end);
int check_cache(unsigned char *table, int n, int key);
int flCreateSSHandle(const unsigned char *data, int mode);
int flReleaseSSHandle(int n);
void flUpdateSSSystem(void);
int flUpdateSSPalette(unsigned n, int pal, const PLContext *ctx);
int flTransSS(int n, int frame, const float mtx[4][4], unsigned argb, int palbase);

static int fails;
#define CHECK(c) do { if (!(c)) { printf("FAIL %s:%d %s\n", __FILE__, __LINE__, #c); fails++; } } while (0)

static void w32(unsigned char *p, int v) { memcpy(p, &v, 4); }
static void w16(unsigned char *p, int v) { short s = (short)v; memcpy(p, &s, 2); }
static uint32_t px(int x, int y) { return port_framebuffer()[y * flWidth + x]; }

/* literal-only LZ stream: flag 0 every 8 bytes */
static int lz_literal(unsigned char *o, const unsigned char *src, int n) {
    int i, k = 0;
    for (i = 0; i < n; i++) {
        if (i % 8 == 0) o[k++] = 0;
        o[k++] = src[i];
    }
    return k;
}

static void test_lz(void) {
    static const unsigned char s[] = {0x40, 0xAB, 0x01};   /* literal AB, then (dist 1, len 3) */
    unsigned char d[8];
    memset(d, 0, sizeof d);
    lz_ext3(s, d, d + 4);
    CHECK(d[0] == 0xAB && d[1] == 0xAB && d[2] == 0xAB && d[3] == 0xAB && d[4] == 0);
}

static void test_cache(void) {
    unsigned char t[16 * 4];
    unsigned short k;
    memset(t, 0, sizeof t);
    CHECK(check_cache(t, 16, 5) == 1);                        /* lowest free index */
    memcpy(&k, t + 1 * 4, 2); CHECK(k == 6 && t[1 * 4 + 2] == 0x18);
    CHECK(check_cache(t, 16, 7) == 2);
    t[1 * 4] = t[1 * 4 + 1] = 0;                              /* free index 1 again: reused before 3.. */
    CHECK(check_cache(t, 16, 9) == 1);
    CHECK(check_cache(t, 16, 7) == (int)(2 | 0x80000000u));   /* hit */
    memset(t + 4, 0xFF, 15 * 4);                              /* all taken except index 0 (never used) */
    CHECK(check_cache(t, 16, 9) == (int)0x80000000u);
}

static unsigned char data[0x800];

/* header +4 char table, +0xC frame table, +0x14 size; 16 BGR555 palettes after the data */
static void build(void) {
    unsigned char pix[256], *p;
    int i, x, y, off;
    static const unsigned short pal0[5] = {0, 0x801F, 0x83E0, 0xFC00, 0xFFFF};   /* -, red, green, blue, white */
    memset(data, 0, sizeof data);
    w32(data + 4, 0x40);    /* chars */
    w32(data + 0xC, 0x20);  /* frames */
    /* frames 0..3: 4 offsets, parts from 0x100 */
    for (i = 0; i < 4; i++) w32(data + 0x20 + i * 4, 0xE0 + i * 0x10);
    p = data + 0x100; w16(p, 1); w16(p + 2, -100); w16(p + 4, -50); w16(p + 6, 0); w16(p + 8, 0);
    p = data + 0x110; w16(p, 1); w16(p + 2, -200); w16(p + 4, -50); w16(p + 6, 0x8000); w16(p + 8, 0);
    p = data + 0x120; w16(p, 1); w16(p + 2, -300); w16(p + 4, -50); w16(p + 6, 0); w16(p + 8, 1);
    p = data + 0x130; w16(p, 1); w16(p + 2, -100); w16(p + 4, -150); w16(p + 6, 0x10); w16(p + 8, 0);
    /* char table: 2 chars */
    w32(data + 0x40, 0x10); w32(data + 0x44, 0x200);
    /* char 0: 16x16, left half index 1, right half index 2 (4bpp, low nibble = even pixel) */
    p = data + 0x50; p[0] = 2; p[1] = 2; p[2] = 2; p[3] = 2;
    for (y = 0; y < 16; y++) for (x = 0; x < 8; x++) pix[y * 8 + x] = x < 4 ? 0x11 : 0x22;
    lz_literal(p + 4, pix, 128);
    /* char 1: 32x8 -> 4 sub-tiles of 8x8, stored tile by tile; tile t = index t + 1 */
    p = data + 0x240; p[0] = 4; p[1] = 1; p[2] = 4; p[3] = 1;
    for (i = 0; i < 128; i++) pix[i] = (unsigned char)(((i / 32) + 1) * 0x11);
    lz_literal(p + 4, pix, 128);
    off = 0x400;
    w32(data + 0x14, off);
    for (i = 0; i < 5; i++) w16(data + off + i * 2, pal0[i]);                    /* palette 0 */
    for (i = 0; i < 16; i++) w16(data + off + 0x20 + i * 2, i ? 0xFFFF : 0);    /* palette 1: white */
}

static void test_ss(void) {
    float m[4][4] = {{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 1}};
    unsigned char *cache;
    unsigned short k;
    int h, i, *tex;
    port_gfx_set_headless(1);
    flInitialize();
    memset(flPs2State + 0x38C, 0, 8);
    build();
    CHECK(flCreateSSHandle(data, 0) == 0 && SeqSpHandle[0][0] == 0);
    h = flCreateSSHandle(data, 1);
    CHECK(h == 1);
    flSetRenderState(0x5D, 1);   /* opaque */
    flClear(1, 0);
    CHECK(flTransSS(2, 0, m, 0xFFFFFFFF, 0) == 0);
    CHECK(flTransSS(h, 0, m, 0xFFFFFFFF, 0) == 1);
    CHECK(px(100, 50) == 0x800000F8u && px(107, 65) == 0x800000F8u);   /* red (0x1F << 3) */
    CHECK(px(108, 50) == 0x8000F800u && px(115, 65) == 0x8000F800u);   /* green */
    CHECK(px(99, 50) == 0xFF000000u && px(116, 50) == 0xFF000000u && px(100, 66) == 0xFF000000u);
    /* P195: a tile crossing the left edge (x -4..11) is drawn and clipped, not culled: flInitialize sets the GS
       offset (flPs2State+0x384/0x388), so offset + coordinate stays in 0..0xFFFF as on the PS2 */
    CHECK(*(int *)(flPs2State + 0x384) == 0x800 - (flWidth >> 1) && *(int *)(flPs2State + 0x388) == 0x800 - (flHeight >> 1));
    {
        float l[4][4] = {{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {-104, 0, 0, 1}};
        flClear(1, 0);
        CHECK(flTransSS(h, 0, l, 0xFFFFFFFF, 0) == 1);
        CHECK(px(0, 50) == 0x800000F8u && px(3, 65) == 0x800000F8u && px(4, 50) == 0x8000F800u && px(11, 65) == 0x8000F800u);
        CHECK(px(12, 50) == 0xFF000000u);
        flClear(1, 0);
        flTransSS(h, 0, m, 0xFFFFFFFF, 0);
    }
    /* cache: key 0 in the 16x16 table at the lowest free index 1 -> texture 0, slot (16, 0) */
    cache = flPS2GetSystemBuffAdrs(SeqSpHandle[0][1]);
    memcpy(&k, cache + 1 * 4, 2); CHECK(k == 1 && cache[1 * 4 + 2] == 0x18);
    tex = flPS2GetSystemBuffAdrs(SeqSpHandle[0][2]);
    CHECK(((unsigned char *)port_texture_pixels((unsigned)tex[0]))[0 * 64 + 8] == 0x11);
    /* hit: no re-upload (wipe the slot, the redraw reads the wiped texels: index 0, transparent black) */
    memset((unsigned char *)port_texture_pixels((unsigned)tex[0]) + 0 * 64 + 8, 0, 8);
    flClear(1, 0);
    flTransSS(h, 0, m, 0xFFFFFFFF, 0);
    CHECK(px(100, 50) == 0x00000000u && px(100, 51) == 0x800000F8u);
    /* ageing: 0x18 updates free the entry, the next draw uploads again */
    for (i = 0; i < 0x18; i++) flUpdateSSSystem();
    memcpy(&k, cache + 1 * 4, 2); CHECK(k == 0);
    flClear(1, 0);
    flTransSS(h, 0, m, 0xFFFFFFFF, 0);
    CHECK(px(100, 50) == 0x800000F8u);
    /* flUpdateSSPalette: palette 15 <- 16 ARGB words (blue, A 0x80); bad handle/index -> 0 */
    {
        uint32_t argb[16]; PLContext c;
        for (i = 0; i < 16; i++) argb[i] = 0x800000F8u;
        memset(&c, 0, sizeof c);
        c.width = 16; c.height = 1; c.pitch = 0x40; c.bpp = 4; c.ptr = argb;
        c.ch[0][0] = 8; c.ch[0][1] = 16; c.ch[0][2] = 0xFF; c.ch[1][0] = 8; c.ch[1][1] = 8; c.ch[1][2] = 0xFF;
        c.ch[2][0] = 8; c.ch[2][1] = 0; c.ch[2][2] = 0xFF; c.ch[3][0] = 8; c.ch[3][1] = 24; c.ch[3][2] = 0xFF;
        CHECK(flUpdateSSPalette(2, 0, &c) == 0 && flUpdateSSPalette(h, 16, &c) == 0 && flUpdateSSPalette(0, 0, &c) == 0);
        CHECK(flUpdateSSPalette(h, 15, &c) == 1);
        flClear(1, 0);
        flTransSS(h, 0, m, 0xFFFFFFFF, 15);
        CHECK(px(100, 51) == 0x80F80000u);
        /* 5-bit channels widen by << 3 */
        for (i = 0; i < 16; i++) argb[i] = 0x801Fu;
        c.ch[0][0] = 5; c.ch[0][1] = 0; c.ch[0][2] = 0x1F; c.ch[3][0] = 1; c.ch[3][1] = 15; c.ch[3][2] = 1;
        c.ch[1][2] = 0; c.ch[2][2] = 0;
        CHECK(flUpdateSSPalette(h, 14, &c) == 1);
        flClear(1, 0);
        flTransSS(h, 0, m, 0xFFFFFFFF, 14);
        CHECK(px(100, 51) == 0x800000F8u);
    }
    /* H flip: x = pos + w - tile, ST mirrored */
    flClear(1, 0);
    flTransSS(h, 1, m, 0xFFFFFFFF, 0);
    CHECK(px(200, 50) == 0x8000F800u && px(215, 50) == 0x800000F8u);
    /* 32x8: four 8x8 sub-tiles, Morton slot layout, drawn left to right */
    flClear(1, 0);
    flTransSS(h, 2, m, 0xFFFFFFFF, 0);
    CHECK(px(302, 52) == 0x800000F8u && px(310, 52) == 0x8000F800u);
    CHECK(px(318, 52) == 0x80F80000u && px(326, 52) == 0x80F8F8F8u);
    /* palette select: (attr >> 4) + palbase */
    flClear(1, 0);
    flTransSS(h, 3, m, 0xFFFFFFFF, 0);
    CHECK(px(100, 150) == 0x80F8F8F8u);
    flTransSS(h, 3, m, 0xFF808080, -1);   /* palette 0, colour 0x80 -> 0x40: 0xF8 * 0x40 >> 7 */
    CHECK(px(100, 150) == 0x8000007Cu);
    /* matrix translation moves the sprite; off-screen GS coordinates (>= 0x10000) cull the tile */
    flClear(1, 0);
    m[3][0] = 10; flTransSS(h, 0, m, 0xFFFFFFFF, 0);
    CHECK(px(110, 50) == 0x800000F8u && px(109, 50) == 0xFF000000u);
    m[3][0] = 5000; flTransSS(h, 0, m, 0xFFFFFFFF, 0);
    CHECK(flReleaseSSHandle(h) == 1 && SeqSpHandle[0][0] == 0 && flReleaseSSHandle(h) == 1 && flReleaseSSHandle(0) == 0);
}

int main(void) {
    test_lz();
    test_cache();
    test_ss();
    printf("test_host_ss: %s (%d failures)\n", fails ? "FAIL" : "ok", fails);
    return fails != 0;
}
