#include "common.h"
#include "plw.h"
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/flcreatetexturehandle", flCreateTextureHandle);

INCLUDE_ASM("asm/nonmatchings/flcreatetexturehandle", flPS2GetTextureInfoFromContext);

INCLUDE_ASM("asm/nonmatchings/flcreatetexturehandle", flPS2CreateTextureHandle);

INCLUDE_ASM("asm/nonmatchings/flcreatetexturehandle", flPS2GetTextureHandle);

INCLUDE_ASM("asm/nonmatchings/flcreatetexturehandle", flCreatePaletteHandle);

INCLUDE_ASM("asm/nonmatchings/flcreatetexturehandle", flPS2GetPaletteInfoFromContext);

INCLUDE_ASM("asm/nonmatchings/flcreatetexturehandle", flPS2CreatePaletteHandle);

INCLUDE_ASM("asm/nonmatchings/flcreatetexturehandle", flPS2GetPaletteHandle);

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
