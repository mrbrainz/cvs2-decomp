#include "common.h"
#include "plw.h"
#include "m2c.h"
s32 flPS2GetTextureHandle(void);
s32 flPS2GetPaletteInfoFromContext(s32 *arg0, s32 arg1, s32 arg2);
s32 flPS2CreatePaletteHandle(s32 arg0, s32 arg1);

extern u8 flTexture[];
M2C_UNK flPS2ConvertTextureFromContext(s32 *, void *, M2C_UNK);
M2C_UNK flPS2GetVramFreeArea(s32 *, M2C_UNK);
s32 flCreateTextureHandle(s32 *arg0, s32 arg1);
s32 flCreateTextureHandle(s32 *arg0, s32 arg1) {
    s32 sp4C;
    void *temp_s2;

    sp4C = flPS2GetTextureHandle();
    temp_s2 = flTexture + (((sp4C & 0xFFFF) - 1) << 6);
    flPS2GetTextureInfoFromContext(arg0, sp4C, arg1);
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        flPS2GetVramFreeArea(&sp4C, 1);
        M2C_FIELD(temp_s2, s32 *, 0x28) = flPS2GetSystemMemoryHandle(M2C_FIELD(temp_s2, s32 *, 8), 2);
    } else {
        flPS2ConvertTextureFromContext(arg0, temp_s2, 0);
        flPS2CreateTextureHandle(sp4C, arg1);
    }
    return sp4C;
}

INCLUDE_ASM("asm/nonmatchings/flcreatetexturehandle", flPS2GetTextureInfoFromContext);

INCLUDE_ASM("asm/nonmatchings/flcreatetexturehandle", flPS2CreateTextureHandle);

extern s32 flCTNum;
s32 flPS2GetTextureHandle(void) {
    s32 i;
    u8 *p;

    p = flTexture;
    for (i = 0; i < 0x100; i++) {
        if (M2C_FIELD(p, s16 *, 0x2C) == 0) {
            break;
        }
        p += 0x40;
    }
    flCTNum += 1;
    return i + 1;
}

s32 flPS2GetPaletteHandle(void);
extern u8 flPalette[];
u32 flCreatePaletteHandle(s32 *arg0, s32 arg1);
u32 flCreatePaletteHandle(s32 *arg0, s32 arg1) {
    s32 sp4C;
    void *temp_s2;

    sp4C = flPS2GetPaletteHandle();
    temp_s2 = flPalette + ((((u32) (sp4C & 0xFFFF0000) >> 0x10) - 1) << 6);
    flPS2GetPaletteInfoFromContext(arg0, sp4C, arg1);
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        flPS2GetVramFreeArea(&sp4C, 1);
        M2C_FIELD(temp_s2, s32 *, 0x28) = flPS2GetSystemMemoryHandle(M2C_FIELD(temp_s2, s32 *, 8), 2);
    } else {
        if (M2C_FIELD(arg0, s32 *, 4) == 0x100) {
            flPS2ConvertTextureFromContext(arg0, temp_s2, 1);
        } else {
            flPS2ConvertTextureFromContext(arg0, temp_s2, 0);
        }
        flPS2CreatePaletteHandle(sp4C, arg1);
    }
    return (u32) sp4C >> 0x10;
}

M2C_UNK flLogOut(M2C_UNK *);
s32 flPS2GetTextureBuffWidth(s16 arg0);
s32 flPS2GetTextureBuffWidth(s16 arg0);
static s16 flPS2GetPaletteVramBlock(void *tex);
static s16 flPS2GetPaletteVramBlock(void *tex);
extern u8 anon_115[];
extern u8 anon_116[];
s32 flPS2GetTextureSize(void *tex);
s32 flPS2GetPaletteInfoFromContext(s32 *arg0, s32 arg1, s32 arg2) {
    void *tex;

    tex = flPalette + ((((u32) (arg1 & 0xFFFF0000) >> 0x10) - 1) << 6);
    if (arg0[2] != 1) {
        flLogOut((void *)anon_115);
        return 0;
    }
    switch (arg0[5]) {
    default:
        flLogOut((void *)anon_116);
        return 0;
    case 2:
        M2C_FIELD(tex, s32 *, 0x1C) = 2;
        M2C_FIELD(tex, s32 *, 0xC) = 2;
        break;
    case 3:
        M2C_FIELD(tex, s32 *, 0x1C) = 1;
        M2C_FIELD(tex, s32 *, 0xC) = 3;
        break;
    case 4:
        M2C_FIELD(tex, s32 *, 0x1C) = 0;
        M2C_FIELD(tex, s32 *, 0xC) = 4;
        break;
    }
    if (arg0[1] == 0x100) {
        M2C_FIELD(tex, s16 *, 0x18) = 0x10;
        M2C_FIELD(tex, s16 *, 0x1A) = 0x10;
    } else {
        M2C_FIELD(tex, s16 *, 0x18) = 8;
        M2C_FIELD(tex, s16 *, 0x1A) = 2;
    }
    M2C_FIELD(tex, s32 *, 4) = arg0[0];
    M2C_FIELD(tex, s32 *, 0) = arg2;
    M2C_FIELD(tex, s16 *, 0x2C) = 1;
    M2C_FIELD(tex, s16 *, 0x14) = flPS2GetTextureBuffWidth(M2C_FIELD(tex, s16 *, 0x18));
    M2C_FIELD(tex, s16 *, 0x16) = flPS2GetTextureBuffWidth(M2C_FIELD(tex, s16 *, 0x1A));
    M2C_FIELD(tex, s16 *, 0x10) = flPS2GetPaletteVramBlock(tex);
    M2C_FIELD(tex, s32 *, 8) = flPS2GetTextureSize(tex);
    M2C_FIELD(tex, s32 *, 0x20) = 0;
    M2C_FIELD(tex, s32 *, 0x28) = 0;
    M2C_FIELD(tex, s32 *, 0x30) = 0;
    M2C_FIELD(tex, s32 *, 0x34) = 0;
    return 1;
}

typedef struct {
    s32 unk_00;
    s32 unk_04;
    s32 size;
    s32 unk_0C;
    s16 unk_10;
    s16 unk_12;
    s16 unk_14;
    s16 unk_16;
    s16 w;
    s16 h;
    s32 fmt;
    s32 unk_20;
    s32 unk_24;
    s32 mem;
    s16 unk_2C;
    s16 unk_2E;
    s32 unk_30;
    s32 unk_34;
    s32 unk_38;
    s32 unk_3C;
} FLPalTex;
extern u8 flPs2VIF1Control[];
void *flPS2GetSystemBuffAdrs(s32);
u32 flPS2VIF1CalcLoadImageSize(u32);
u32 flPS2GetSystemTmpBuff(s32, s32);
void flPS2VIF1MakeLoadImage(u32, s32, void *, s32, s16, s16, s16, s32, s32, s32, s32);
void flPS2DmaAddQueue(u32, void *);
s32 flPS2CreatePaletteHandle(s32 arg0, s32 arg1) {
    FLPalTex *tex;
    void *src;
    u32 buf;

    tex = (FLPalTex *)(flPalette + ((((u32) (arg0 & 0xFFFF0000) >> 0x10) - 1) << 6));
    switch (arg1) {
    case 1:
    case 4:
        break;
    default:
    case 5:
    case 2:
    case 3:
        flPS2GetVramFreeArea(&arg0, 1);
        src = flPS2GetSystemBuffAdrs(tex->mem);
        buf = flPS2GetSystemTmpBuff(flPS2VIF1CalcLoadImageSize(tex->size), 0x10);
        flPS2VIF1MakeLoadImage(buf, 1, src, tex->size, tex->unk_12, tex->w / 64, tex->fmt, 0, 0, tex->w, tex->h);
        flPS2DmaAddQueue((buf & 0x0FFFFFFF) | 0x10000000, flPs2VIF1Control);
        break;
    }
    return 1;
}

extern u8 flPalette[];
extern u8 anon_148[];
extern s32 flCTNum;
s32 flPS2GetPaletteHandle(void) {
    s32 var_v1;
    u8 *var_a0;

    var_a0 = flPalette;
    var_v1 = 0;
loop_1:
    if (M2C_FIELD(var_a0, s16 *, 0x2C) != 0) {
        var_v1 += 1;
        var_a0 += 0x40;
        if (var_v1 >= 0x100) {

        } else {
            goto loop_1;
        }
    }
    if (var_v1 == 0x100) {
        flLogOut((void *)anon_148);
        return 0;
    }
    flCTNum += 1;
    return (var_v1 + 1) << 0x10;
}

void flPS2DmaTerminate(void);
void flPS2DeleteVramList(void *);
void flPS2ReleaseSystemMemory(s32);
void plMemset(void *, s32, s32);
s32 flReleaseTextureHandle(u32 arg0);
s32 flReleaseTextureHandle(u32 arg0) {
    u8 *p;

    p = flTexture + ((arg0 - 1) << 6);
    if (arg0 == 0) {
        return 0;
    }
    if (arg0 > 0x100U) {
        return 0;
    }
    if (*(s16 *)(p + 0x2C) == 0) {
        return 0;
    }
    flPS2DmaTerminate();
    flPS2DeleteVramList(p);
    if (*(s32 *)(p + 0x28) != 0) {
        flPS2ReleaseSystemMemory(*(s32 *)(p + 0x28));
    }
    plMemset(p, 0, 0x40);
    flCTNum -= 1;
    return 1;
}

s32 flReleasePaletteHandle(u32 arg0);
s32 flReleasePaletteHandle(u32 arg0) {
    u8 *p;

    p = flPalette + ((arg0 - 1) << 6);
    if (arg0 == 0) {
        return 0;
    }
    if (arg0 > 0x100U) {
        return 0;
    }
    if (*(s16 *)(p + 0x2C) == 0) {
        return 0;
    }
    flPS2DmaTerminate();
    flPS2DeleteVramList(p);
    if (*(s32 *)(p + 0x28) != 0) {
        flPS2ReleaseSystemMemory(*(s32 *)(p + 0x28));
    }
    plMemset(p, 0, 0x40);
    flCTNum -= 1;
    return 1;
}

s32 flPS2LockTexture(s32 *, void *, s32 *, s32, s32);
s32 flLockTexture(s32 *arg0, u32 arg1, s32 *arg2, s32 arg3);
s32 flLockTexture(s32 *arg0, u32 arg1, s32 *arg2, s32 arg3);
s32 flLockTexture(s32 *arg0, u32 arg1, s32 *arg2, s32 arg3) {
    u8 *p;

    p = flTexture + ((arg1 - 1) << 6);
    if (arg1 > 0x100U) {
        return 0;
    }
    if (*(s16 *)(p + 0x2C) != 0) {
        return flPS2LockTexture(arg0, p, arg2, arg3, 0);
    }
    return 0;
}

s32 flLockPalette(s32 *arg0, u32 arg1, s32 *arg2, s32 arg3);
s32 flLockPalette(s32 *arg0, u32 arg1, s32 *arg2, s32 arg3);
s32 flLockPalette(s32 *arg0, u32 arg1, s32 *arg2, s32 arg3) {
    u8 *p;

    p = flPalette + ((arg1 - 1) << 6);
    if (arg1 > 0x100U) {
        return 0;
    }
    if (*(s16 *)(p + 0x2C) == 0) {
        return 0;
    }
    if (flPS2LockTexture(arg0, p, arg2, arg3, 1) == 0) {
        return 0;
    }
    if (*(s16 *)(p + 0x18) == 0x10 && *(s16 *)(p + 0x1A) == 0x10) {
        arg2[1] = 0x100;
        arg2[2] = 1;
    } else {
        arg2[1] = 0x10;
        arg2[2] = 1;
    }
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/flcreatetexturehandle", flPS2LockTexture);

s32 flPS2UnlockTexture(void *);
s32 flUnlockTexture(u32 arg0);
s32 flUnlockTexture(u32 arg0);
s32 flUnlockTexture(u32 arg0) {
    u8 *p;

    p = flTexture + ((arg0 - 1) << 6);
    if (arg0 > 0x100U) {
        return 0;
    }
    if (*(s16 *)(p + 0x2C) != 0) {
        return flPS2UnlockTexture(p);
    }
    return 0;
}

s32 flUnlockPalette(u32 arg0);
s32 flUnlockPalette(u32 arg0);
s32 flUnlockPalette(u32 arg0) {
    u8 *p;

    p = flPalette + ((arg0 - 1) << 6);
    if (arg0 > 0x100U) {
        return 0;
    }
    if (*(s16 *)(p + 0x2C) != 0) {
        return flPS2UnlockTexture(p);
    }
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/flcreatetexturehandle", flPS2UnlockTexture);

INCLUDE_ASM("asm/nonmatchings/flcreatetexturehandle", flReloadTexture);

s32 flPS2GetTextureSize(void *tex) {
    s32 size;

    switch (M2C_FIELD(tex, s32 *, 0x1C)) {
    case 0:
        size = M2C_FIELD(tex, s16 *, 0x18) * M2C_FIELD(tex, s16 *, 0x1A) * 4;
        break;
    case 1:
        size = M2C_FIELD(tex, s16 *, 0x18) * M2C_FIELD(tex, s16 *, 0x1A) * 3;
        break;
    case 2:
        size = M2C_FIELD(tex, s16 *, 0x18) * M2C_FIELD(tex, s16 *, 0x1A) * 2;
        break;
    case 0x13:
        size = M2C_FIELD(tex, s16 *, 0x18) * M2C_FIELD(tex, s16 *, 0x1A);
        break;
    case 0x14:
        size = (M2C_FIELD(tex, s16 *, 0x18) * M2C_FIELD(tex, s16 *, 0x1A)) >> 1;
        break;
    }
    return size;
}

s32 flPS2GetTextureBuffWidth(s16 arg0) {
    s32 i;

    for (i = 1; i <= 10; i++) {
        if ((1 << i) >= arg0) {
            return i;
        }
    }
    return 1;
}

static s16 flPS2GetTextureVramBlock(void *tex);
static s16 flPS2GetTextureVramBlock(void *tex) {
#pragma divbyzerocheck on
    s16 bw;
    s16 bh;

    switch (M2C_FIELD(tex, s32 *, 0x1C)) {
    case 0:
    case 1:
        bw = 0x40;
        bh = 0x20;
        break;
    case 2:
        bw = 0x40;
        bh = 0x40;
        break;
    case 0x13:
        bw = 0x80;
        bh = 0x40;
        break;
    case 0x14:
        bw = 0x80;
        bh = 0x80;
        break;
    }
    return (((M2C_FIELD(tex, s16 *, 0x18) + bw - 1) / bw) * ((M2C_FIELD(tex, s16 *, 0x1A) + bh - 1) / bh)) << 5;
}
#pragma divbyzerocheck off

static s16 flPS2GetPaletteVramBlock(void *tex) {
    s16 n;

    if (M2C_FIELD(tex, s16 *, 0x1A) == 1) {
        return 2;
    }
    switch (M2C_FIELD(tex, s32 *, 0x1C)) {
    case 0:
    case 1:
        n = 4;
        break;
    case 2:
        n = 4;
        break;
    }
    return n;
}

INCLUDE_ASM("asm/nonmatchings/flcreatetexturehandle", flPS2ConvertTextureFromContext);

INCLUDE_ASM("asm/nonmatchings/flcreatetexturehandle", flPS2ConvertContext);

void Conv4to32(s32, s32, void *, void *);
void Conv8to32(s32, s32, void *, void *);
s32 flPS2Conv4_8_32(s32 w, s32 h, void *src, void *dst, s32 mode);
s32 flPS2Conv4_8_32(s32 w, s32 h, void *src, void *dst, s32 mode) {
    switch (mode) {
    case 0:
        Conv4to32(w, h, src, dst);
        return 0;
    case 1:
        Conv8to32(w, h, src, dst);
        return 0;
    }
    return -1;
}

INCLUDE_ASM("asm/nonmatchings/flcreatetexturehandle", Conv4to32);

void BlockConv4to32(u8 *src, u8 *dst, s32 bw);
void BlockConv4to32(u8 *src, u8 *dst, s32 bw);
extern s32 block_table4[];
extern s32 idx32_h[];
extern s32 idx32_v[];
void PageConv4to32(u8 *src, u8 *dst, s32 bw);
void PageConv4to32(u8 *src, u8 *dst, s32 bw);
void PageConv4to32(u8 *src, u8 *dst, s32 bw) {
    s32 i;
    s32 j;
    s32 *tbl;
    s32 n;
    s32 y;

    tbl = block_table4;
    for (i = 0; i < 8; i++) {
        y = i * 16;
        for (j = 0; j < 4; j++) {
            n = *tbl++;
            BlockConv4to32(src + (y << 6) + (j << 4), dst + bw * (idx32_v[n] << 11) + (idx32_h[n] << 5), bw);
        }
    }
}

extern s32 *clm_tbl4_ptr[4];
void BlockConv4to32(u8 *src, u8 *dst, s32 bw) {
    s32 j;
    s32 k;
    s32 i;
    s32 **ptr;
    s32 *tbl;
    s32 n;
    u8 lo;
    u8 hi;

    ptr = clm_tbl4_ptr;
    for (i = 0; i < 4; i++) {
        tbl = *ptr++;
        for (j = 0; j < 2; j++) {
            for (k = 0; k < 0x20; k++) {
                n = *tbl++;
                if ((n & 1) == 0) {
                    lo = src[n / 2] & 0xF;
                } else {
                    lo = (src[n / 2] & 0xF0) >> 4;
                }
                n = *tbl++;
                if ((n & 1) == 0) {
                    hi = (src[n / 2] & 0xF) << 4;
                } else {
                    hi = src[n / 2] & 0xF0;
                }
                *dst++ = lo | hi;
            }
            dst += (bw << 8) - 0x20;
        }
        src += 0x100;
    }
}

INCLUDE_ASM("asm/nonmatchings/flcreatetexturehandle", Conv8to32);

void BlockConv8to32(u8 *src, u8 *dst, s32 bw);
void BlockConv8to32(u8 *src, u8 *dst, s32 bw);
extern s32 block_table8[];void BlockConv8to32(u8 *src, u8 *dst, s32 bw);
void PageConv8to32(u8 *src, u8 *dst, s32 bw);
void PageConv8to32(u8 *src, u8 *dst, s32 bw);
void PageConv8to32(u8 *src, u8 *dst, s32 bw) {
    s32 i;
    s32 j;
    s32 *tbl;
    s32 n;
    s32 y;

    tbl = block_table8;
    for (i = 0; i < 4; i++) {
        y = i * 16;
        for (j = 0; j < 8; j++) {
            n = *tbl++;
            BlockConv8to32(src + (y << 7) + (j << 4), dst + bw * (idx32_v[n] << 11) + (idx32_h[n] << 5), bw);
        }
    }
}

extern s32 *clm_tbl8_ptr[4];
void BlockConv8to32(u8 *src, u8 *dst, s32 bw) {
    s32 j;
    s32 k;
    s32 i;
    s32 **ptr;
    s32 *tbl;

    ptr = clm_tbl8_ptr;
    for (i = 0; i < 4; i++) {
        tbl = *ptr++;
        for (j = 0; j < 2; j++) {
            for (k = 0; k < 0x20; k++) {
                *dst++ = src[*tbl++];
            }
            dst += (bw << 8) - 0x20;
        }
        src += 0x200;
    }
}
