/* P164: flib image parsers for flCreateTextureFromTIM2_2 / PIC_2 / BMP_2 (matched C in src/esel.c). Their own
 * TUs are library-classed and not linked into the native slice, so these are host bodies of:
 *   asm/nonmatchings/plmatinit: CheckTIM2FileHeader, GetTim2PictureHead, GetTim2PictureData, GetTim2ClutData,
 *     plTIM2SetContextFromImage, plTIM2SetPaletteContextFromImage, plPICSetContextFromImage,
 *     plPICGetPixelAddressFromImage
 *   src/plmatinit.c: InputTim2AlignRegulation, plTIM2GetPixelAddressFromImage, plTIM2GetPaletteAddressFromImage
 *   src/plbmpsetcontextfromimage.c, src/plbmpgetpixeladdressfromimage.c
 * Contexts are PLContext (port_gfx.h); the parsers fill desc, width, height, pitch, bpp and channels, never ptr.
 * Only picture 0 and mip level 0 are read: every game caller passes 0 (the asm loops over earlier pictures and
 * mip levels; those loops are kept for picture 0 / level 0, where they add nothing). */
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "port_gfx.h"

static unsigned rd16(const unsigned char *p) { return (unsigned)p[0] | (unsigned)p[1] << 8; }
static uint32_t rd32(const unsigned char *p) { return rd16(p) | (uint32_t)rd16(p + 2) << 16; }
static uint32_t be32(const unsigned char *p) { return (uint32_t)p[0] << 24 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | p[3]; }
static unsigned be16(const unsigned char *p) { return (unsigned)p[0] << 8 | p[1]; }

static void channels(PLContext *c, const int (*ch)[3]) { memcpy(c->ch, ch, sizeof c->ch); }
/* {bits, shift, mask} for R, G, B, A, as the asm stores them */
static const int CH16[4][3] = {{5, 0, 0x1F}, {5, 5, 0x1F}, {5, 10, 0x1F}, {1, 15, 1}};
static const int CH24[4][3] = {{8, 0, 0xFF}, {8, 8, 0xFF}, {8, 16, 0xFF}, {0, 0, 0}};
static const int CH32[4][3] = {{8, 0, 0xFF}, {8, 8, 0xFF}, {8, 16, 0xFF}, {8, 24, 0xFF}};
static const int CHNONE[4][3] = {{0}};

/* ---- TIM2: file header 0x10 (+4 version, +5 alignment: 0 = 16 bytes, else 128; +6 u16 pictures);
 * picture header +0 total, +4 CLUT bytes, +8 image bytes, +C u16 header bytes, +E u16 CLUT colours,
 * +11 mip levels, +12 CLUT type, +13 image type (1 16-bit, 2 24, 3 32, 4 4-bit, 5 8-bit), +14/+16 u16 w/h. */
int CheckTIM2FileHeader(const unsigned char *f) {
    if (f[0] == 'T' && f[1] == 'I' && f[2] == 'M' && f[3] == '2') {
        if (f[4] != 3 && !(f[4] == 4 && (f[5] == 0 || f[5] == 1))) return 0;
        return rd16(f + 6) == 1;
    }
    return 0;   /* "CLT2" (CLUT-only files) is also refused by the asm */
}
static unsigned align_reg(const unsigned char *f, unsigned n) {   /* InputTim2AlignRegulation */
    unsigned a = f[5] == 0 ? 0x10 : 0x80;
    return n % a ? n + (a - n % a) : n;
}
const unsigned char *GetTim2PictureHead(const unsigned char *f, int n) {
    const unsigned char *p = f + align_reg(f, 0x10);
    int i;
    for (i = 0; i < n && i < (int)rd16(f + 6); i++) p += align_reg(f, 0x30) + rd32(p);
    return p;
}
/* Offset of the pixels from the picture header (mip level 0), and the header bytes it walked. */
static const unsigned char *tim2_pixels(const unsigned char *f, const unsigned char *h) {
    unsigned walked = align_reg(f, 0x30);
    const unsigned char *p = h + walked;
    if (h[0x11] >= 2) {   /* mip header: 0x10 bytes of MIPTEX registers + one size per level */
        unsigned m = align_reg(f, h[0x11] < 5 ? 0x20 : 0x30);
        p += m;
        walked += m;
    }
    if (walked < rd16(h + 0xC)) p += align_reg(f, 0x10);   /* extended (user) header */
    return p;
}
const unsigned char *GetTim2PictureData(const unsigned char *f, int pic, int mip) {
    (void)pic; (void)mip;
    return tim2_pixels(f, GetTim2PictureHead(f, 0));
}
const unsigned char *GetTim2ClutData(const unsigned char *f, int pic) {
    const unsigned char *h = GetTim2PictureHead(f, 0);
    (void)pic;
    return rd32(h + 4) ? tim2_pixels(f, h) + rd32(h + 8) : 0;
}
const unsigned char *plTIM2GetPixelAddressFromImage(const unsigned char *f) {
    return CheckTIM2FileHeader(f) ? GetTim2PictureData(f, 0, 0) : 0;
}
const unsigned char *plTIM2GetPaletteAddressFromImage(const unsigned char *f) {
    return CheckTIM2FileHeader(f) ? GetTim2ClutData(f, 0) : 0;
}
int plTIM2SetContextFromImage(PLContext *c, const unsigned char *f) {
    const unsigned char *h;
    if (!CheckTIM2FileHeader(f)) return 0;
    h = GetTim2PictureHead(f, 0);
    c->desc = 0;
    c->width = (int)rd16(h + 0x14);
    c->height = (int)rd16(h + 0x16);
    switch (h[0x13]) {
    case 1: c->bpp = 2; c->pitch = 2 * c->width; channels(c, CH16); break;
    case 2: c->bpp = 3; c->pitch = 3 * c->width; channels(c, CH24); break;
    case 3: c->bpp = 4; c->pitch = 4 * c->width; channels(c, CH32); break;
    case 4: c->desc |= 4; c->bpp = 0; c->pitch = c->width >> 1; channels(c, CHNONE); break;
    case 5: c->desc |= 4; c->bpp = 1; c->pitch = c->width; channels(c, CHNONE); break;
    default: break;   /* the asm returns 1 with bpp/pitch untouched */
    }
    return 1;
}
int plTIM2SetPaletteContextFromImage(PLContext *c, const unsigned char *f) {
    const unsigned char *h;
    if (!CheckTIM2FileHeader(f)) return 0;
    h = GetTim2PictureHead(f, 0);
    c->desc = 0;
    switch (h[0x12]) {
    case 1: c->bpp = 2; channels(c, CH16); break;
    case 2: c->bpp = 3; channels(c, CH24); break;
    case 3: c->bpp = 4; channels(c, CH32); break;
    default: return 0;
    }
    switch (h[0x13]) {
    case 4: if (rd16(h + 0xE) != 0x10) return 0; c->width = 0x10; break;
    case 5: if (rd16(h + 0xE) != 0x100) return 0; c->width = 0x100; break;
    default: return 0;
    }
    c->height = 1;
    c->pitch = c->bpp * c->width;
    return 1;
}

/* ---- Softimage PIC (big-endian): +0 magic 0x5380F634, +58 "PICT", +5C/+5E u16 w/h, +60 f32 ratio 1.0,
 * +64 u16 fields 3, +68 channel packets: 0x000802E0 (RGB, mixed RLE) or 0x010802E0 then 0x00080210 (+A). */
static uint32_t pic_packets(const unsigned char *f) {
    uint32_t one = 0x3F800000u;
    if (be32(f) != 0x5380F634u || be32(f + 0x58) != 0x50494354u || be32(f + 0x60) != one || be16(f + 0x64) != 3)
        return 0;
    if (be32(f + 0x68) == 0x000802E0u) return 1;
    if (be32(f + 0x68) == 0x010802E0u && be32(f + 0x6C) == 0x00080210u) return 2;
    return 0;
}
int plPICSetContextFromImage(PLContext *c, const unsigned char *f) {
    static const int RGB[4][3] = {{8, 16, 0xFF}, {8, 8, 0xFF}, {8, 0, 0xFF}, {0, 0, 0}};
    static const int RGBA[4][3] = {{8, 16, 0xFF}, {8, 8, 0xFF}, {8, 0, 0xFF}, {8, 24, 0xFF}};
    uint32_t n = pic_packets(f);
    if (!n) return 0;
    c->bpp = n == 1 ? 3 : 4;
    c->width = (int)be16(f + 0x5C);
    c->height = (int)be16(f + 0x5E);
    c->pitch = c->bpp * c->width;
    c->desc = 0;
    channels(c, n == 1 ? RGB : RGBA);
    return 1;
}
const unsigned char *plPICGetPixelAddressFromImage(const unsigned char *f) {
    uint32_t n = pic_packets(f);
    return n ? f + 0x68 + 4 * n : 0;
}

/* ---- BMP: 24-bit only (+0 "BM", +A pixel offset, +12/+16 w/h, +1C bit count) ---- */
int plBMPSetContextFromImage(PLContext *c, const unsigned char *f) {
    static const int BGR[4][3] = {{8, 16, 0xFF}, {8, 8, 0xFF}, {8, 0, 0xFF}, {0, 0, 0}};
    if (rd16(f) != 0x4D42) { fprintf(stderr, "plBMPSetContextFromImage: not a BMP\n"); return 0; }
    c->width = (int)rd32(f + 0x12);
    c->height = (int)rd32(f + 0x16);
    if (rd16(f + 0x1C) != 0x18) { fprintf(stderr, "plBMPSetContextFromImage: not 24-bit\n"); return 0; }
    c->bpp = 3;
    c->pitch = c->width * 3;
    channels(c, BGR);
    c->desc = 0;
    return 1;
}
const unsigned char *plBMPGetPixelAddressFromImage(const unsigned char *f) {
    if (rd16(f) != 0x4D42) { fprintf(stderr, "plBMPGetPixelAddressFromImage: not a BMP\n"); return 0; }
    return f + rd32(f + 0xA);
}
