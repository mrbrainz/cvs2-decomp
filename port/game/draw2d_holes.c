/* P166: host bodies for the 2D draw functions on the title/menu/fight path that are still INCLUDE_ASM:
     ExpandFont     0x19A800 (src/check_19A440.c) 2-bit glyph -> 32x32 CT16 cell, on a cache miss of nfDisp_Sprite
     plDrawPixel    0x13B5A0 (src/cs_13B5A0.c)     pixel write into a surface/texture buffer
   (FontPut in src/fog.c, nfDisp_Sprite in src/nfreload.c, plCalcAddress in src/cs_13B5A0.c and
   net_patch_overlay_tbl in src/net_1A1A30.c are now matched C.)
   Each body is from the matching queue's best draft (best_diff 6 and 14); every remaining difference is
   a register name or independent-instruction order. Weak: the matched definition wins once it exists. */
#include "common.h"
#include "m2c.h"

void *plCalcAddress(s32 arg0, s32 arg1, s32 *arg2);
extern s32 np;
extern u16 font_color_tbl[];

__attribute__((weak)) void ExpandFont(s16 arg0, u16 *arg1, s32 arg2, s32 arg3) {
    s32 y;
    u16 c0, c1, c2, c3;
    u16 *dst;
    u16 *row;
    u8 *src;
    s32 x, k, mask, sh, v;
    s32 off = arg3 * 8;
    s32 i4;

    c0 = *(u16 *)((u8 *)&font_color_tbl[0] + off);
    c1 = *(u16 *)((u8 *)&font_color_tbl[1] + off);
    c2 = *(u16 *)((u8 *)&font_color_tbl[2] + off);
    c3 = *(u16 *)((u8 *)&font_color_tbl[3] + off);
    dst = arg1;
    for (k = 0; k < 0x400; k += 2) {
        dst[0] = c0;
        dst[1] = c0;
        dst += 2;
    }
    row = arg1 + 0x21;
    i4 = arg2 * 4;
    {
        u8 *q = (u8 *)i4 + np;
        src = (u8 *)(*(s32 *)(q + 0x14A0) + *(s32 *)(q + 0x1498) * arg0);
    }
    for (y = 0; y < *(s32 *)((u8 *)i4 + np + 0x1488); y++) {
        dst = row;
        for (x = 0; x < *(s32 *)((u8 *)i4 + np + 0x1490); x++) {
            u8 b = *src++;
            mask = 0xC0;
            sh = 6;
            for (k = 0; k < 4; k++) {
                v = (b & mask) >> sh;
                if (v-- == 0) {
                    *dst = c0;
                } else if (v-- == 0) {
                    *dst = c1;
                } else if (v == 0) {
                    *dst = c2;
                } else {
                    *dst = c3;
                }
                dst++;
                sh -= 2;
                mask >>= 2;
            }
        }
        row += 0x20;
    }
}

__attribute__((weak)) s32 plDrawPixel(s32 arg0, void *arg1) {
    typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; s32 x10; s32 x14; s32 x18; s32 x1C; s32 x20; s32 x24; s32 x28; s32 x2C; s32 x30; s32 x34; s32 x38; s32 x3C; s32 x40; s32 x44; } PF;
    PF *f = (PF *)arg0;
    u8 *p;
    s32 flags;
    u32 col;
    u32 val;
    s32 lo;
    s32 c;

    p = plCalcAddress(M2C_FIELD(arg1, s16 *, 0), M2C_FIELD(arg1, s16 *, 2), (s32 *)arg0);
    if (p == 0) {
        return 0;
    }
    flags = M2C_FIELD(arg0, s32 *, 0);
    if (flags & 4) {
        switch (M2C_FIELD(arg0, s32 *, 0x14)) {
        case 4:
            *(u32 *)p = M2C_FIELD(arg1, u32 *, 4);
            break;
        case 2:
            *(u16 *)p = M2C_FIELD(arg1, u32 *, 4);
            break;
        case 1:
            *p = M2C_FIELD(arg1, u32 *, 4);
            break;
        case 0:
            if (flags & 0x40) {
                *p = M2C_FIELD(arg1, u32 *, 4);
            } else {
                col = M2C_FIELD(arg1, u32 *, 4);
                c = *p;
                if (((M2C_FIELD(arg1, s16 *, 0) & 1) ^ (flags & 0x10)) != 0) {
                    lo = c & 0xF0;
                    col = col & 0xF;
                } else {
                    lo = c & 0xF;
                    col = (col & 0xF) << 4;
                }
                *p = (lo & 0xFF) | col;
            }
            break;
        }
    } else {
        col = M2C_FIELD(arg1, u32 *, 4);
        val = ((f->x2C & ((s32)((col >> 8) & 0xFF) >> (8 - f->x24))) << f->x28)
            | ((f->x20 & ((s32)((col >> 16) & 0xFF) >> (8 - f->x18))) << f->x1C)
            | ((f->x38 & ((s32)(col & 0xFF) >> (8 - f->x30))) << f->x34)
            | ((f->x44 & ((s32)((col >> 24) & 0xFF) >> (8 - f->x3C))) << f->x40);
        switch (M2C_FIELD(arg0, s32 *, 0x14)) {
        case 2:
            *(u16 *)p = val;
            break;
        case 3:
            p[0] = val;
            p[1] = val >> 8;
            p[2] = val >> 16;
            break;
        case 4:
            *(u32 *)p = val;
            break;
        }
    }
    return 1;
}
