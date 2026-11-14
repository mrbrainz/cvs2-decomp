#include "common.h"
#include "plw.h"
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/plmatinit", plmatInit);

INCLUDE_ASM("asm/nonmatchings/plmatinit", plmatRotX33);

INCLUDE_ASM("asm/nonmatchings/plmatinit", plmatRotY33);

INCLUDE_ASM("asm/nonmatchings/plmatinit", plmatRotZ33);

INCLUDE_ASM("asm/nonmatchings/plmatinit", plmatRotXYZ33);

INCLUDE_ASM("asm/nonmatchings/plmatinit", plmatMul);

INCLUDE_ASM("asm/nonmatchings/plmatinit", plmatInvert);

INCLUDE_ASM("asm/nonmatchings/plmatinit", plvecRotX);

INCLUDE_ASM("asm/nonmatchings/plmatinit", plvecRotY);

INCLUDE_ASM("asm/nonmatchings/plmatinit", plvecRotZ);

INCLUDE_ASM("asm/nonmatchings/plmatinit", plPICSetContextFromImage);

INCLUDE_ASM("asm/nonmatchings/plmatinit", plPICGetPixelAddressFromImage);

INCLUDE_ASM("asm/nonmatchings/plmatinit", plTIM2SetContextFromImage);

INCLUDE_ASM("asm/nonmatchings/plmatinit", plTIM2SetPaletteContextFromImage);

INCLUDE_ASM("asm/nonmatchings/plmatinit", plTIM2GetPixelAddressFromImage);

INCLUDE_ASM("asm/nonmatchings/plmatinit", plTIM2GetPaletteAddressFromImage);

INCLUDE_ASM("asm/nonmatchings/plmatinit", CheckTIM2FileHeader);

static u32 InputTim2AlignRegulation(u8 *arg0, u32 arg1);
static u32 InputTim2AlignRegulation(u8 *arg0, u32 arg1) {
#pragma divbyzerocheck on
    u32 n;

    n = arg0[5] == 0 ? 0x10 : 0x80;
    if (arg1 % n != 0) {
        arg1 = arg1 + (n - (arg1 - (arg1 / n) * n) % n);
    }
    return arg1;
}
#pragma divbyzerocheck off

INCLUDE_ASM("asm/nonmatchings/plmatinit", GetTim2PictureHead);

INCLUDE_ASM("asm/nonmatchings/plmatinit", GetTim2PictureData);

INCLUDE_ASM("asm/nonmatchings/plmatinit", GetTim2ClutData);
