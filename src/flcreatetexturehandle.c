#include "common.h"
#include "plw.h"
#include "m2c.h"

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

INCLUDE_ASM("asm/nonmatchings/flcreatetexturehandle", flPS2GetTextureHandle);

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

INCLUDE_ASM("asm/nonmatchings/flcreatetexturehandle", flPS2GetPaletteInfoFromContext);

INCLUDE_ASM("asm/nonmatchings/flcreatetexturehandle", flPS2CreatePaletteHandle);

extern u8 flPalette[];
M2C_UNK flLogOut(M2C_UNK *);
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

INCLUDE_ASM("asm/nonmatchings/flcreatetexturehandle", flReleaseTextureHandle);

INCLUDE_ASM("asm/nonmatchings/flcreatetexturehandle", flReleasePaletteHandle);

INCLUDE_ASM("asm/nonmatchings/flcreatetexturehandle", flLockTexture);

INCLUDE_ASM("asm/nonmatchings/flcreatetexturehandle", flLockPalette);

INCLUDE_ASM("asm/nonmatchings/flcreatetexturehandle", flPS2LockTexture);

INCLUDE_ASM("asm/nonmatchings/flcreatetexturehandle", flUnlockTexture);

INCLUDE_ASM("asm/nonmatchings/flcreatetexturehandle", flUnlockPalette);

INCLUDE_ASM("asm/nonmatchings/flcreatetexturehandle", flPS2UnlockTexture);

INCLUDE_ASM("asm/nonmatchings/flcreatetexturehandle", flReloadTexture);

INCLUDE_ASM("asm/nonmatchings/flcreatetexturehandle", flPS2GetTextureSize);

INCLUDE_ASM("asm/nonmatchings/flcreatetexturehandle", flPS2GetTextureBuffWidth);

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

INCLUDE_ASM("asm/nonmatchings/flcreatetexturehandle", flPS2GetPaletteVramBlock);

INCLUDE_ASM("asm/nonmatchings/flcreatetexturehandle", flPS2ConvertTextureFromContext);

INCLUDE_ASM("asm/nonmatchings/flcreatetexturehandle", flPS2ConvertContext);

INCLUDE_ASM("asm/nonmatchings/flcreatetexturehandle", flPS2Conv4_8_32);

INCLUDE_ASM("asm/nonmatchings/flcreatetexturehandle", Conv4to32);

INCLUDE_ASM("asm/nonmatchings/flcreatetexturehandle", PageConv4to32);

INCLUDE_ASM("asm/nonmatchings/flcreatetexturehandle", BlockConv4to32);

INCLUDE_ASM("asm/nonmatchings/flcreatetexturehandle", Conv8to32);

INCLUDE_ASM("asm/nonmatchings/flcreatetexturehandle", PageConv8to32);

INCLUDE_ASM("asm/nonmatchings/flcreatetexturehandle", BlockConv8to32);
