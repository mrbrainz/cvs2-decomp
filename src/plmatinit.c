#include "common.h"
#include "plw.h"
#include "m2c.h"

void plmatInit(u8 *arg0);
void plmatInit(u8 *arg0) {
    plMemset(arg0, 0, 0x40);
    M2C_FIELD(arg0, s32 *, 0) = 0x3F800000;
    M2C_FIELD(arg0, s32 *, 0x14) = 0x3F800000;
    M2C_FIELD(arg0, s32 *, 0x28) = 0x3F800000;
    M2C_FIELD(arg0, s32 *, 0x3C) = 0x3F800000;
}

INCLUDE_ASM("asm/nonmatchings/plmatinit", plmatRotX33);

INCLUDE_ASM("asm/nonmatchings/plmatinit", plmatRotY33);

INCLUDE_ASM("asm/nonmatchings/plmatinit", plmatRotZ33);

void plmatRotX33(void *, f32);
void plmatRotY33(void *, f32);
void plmatRotZ33(void *, f32);
void plmatRotXYZ33(void *mat, f32 rx, f32 ry, f32 rz);
void plmatRotXYZ33(void *mat, f32 rx, f32 ry, f32 rz) {
    plmatRotX33(mat, rx);
    plmatRotY33(mat, ry);
    plmatRotZ33(mat, rz);
}

INCLUDE_ASM("asm/nonmatchings/plmatinit", plmatMul);

INCLUDE_ASM("asm/nonmatchings/plmatinit", plmatInvert);

INCLUDE_ASM("asm/nonmatchings/plmatinit", plvecRotX);

INCLUDE_ASM("asm/nonmatchings/plmatinit", plvecRotY);

INCLUDE_ASM("asm/nonmatchings/plmatinit", plvecRotZ);

INCLUDE_ASM("asm/nonmatchings/plmatinit", plPICSetContextFromImage);

INCLUDE_ASM("asm/nonmatchings/plmatinit", plPICGetPixelAddressFromImage);

INCLUDE_ASM("asm/nonmatchings/plmatinit", plTIM2SetContextFromImage);

INCLUDE_ASM("asm/nonmatchings/plmatinit", plTIM2SetPaletteContextFromImage);

s32 CheckTIM2FileHeader();
s32 GetTim2PictureData(s32, M2C_UNK, M2C_UNK);
s32 plTIM2GetPixelAddressFromImage(s32 arg0);
s32 plTIM2GetPixelAddressFromImage(s32 arg0) {
    if (CheckTIM2FileHeader() == 0) {
        return 0;
    }
    return GetTim2PictureData(arg0, 0, 0);
}

s32 GetTim2ClutData(s32, M2C_UNK);
s32 plTIM2GetPaletteAddressFromImage(s32 arg0);
s32 plTIM2GetPaletteAddressFromImage(s32 arg0) {
    if (CheckTIM2FileHeader() == 0) {
        return 0;
    }
    return GetTim2ClutData(arg0, 0);
}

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
