#include "common.h"
#include "plw.h"
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/flps2setmaterialdata", flPS2ConvScreenFX);

INCLUDE_ASM("asm/nonmatchings/flps2setmaterialdata", flPS2ConvScreenFY);

INCLUDE_ASM("asm/nonmatchings/flps2setmaterialdata", flPS2ConvScreenFZ);

INCLUDE_ASM("asm/nonmatchings/flps2setmaterialdata", flPS2ConvColor);

INCLUDE_ASM("asm/nonmatchings/flps2setmaterialdata", flPS2Set_TEX0_CLAMP_Register);

INCLUDE_ASM("asm/nonmatchings/flps2setmaterialdata", flPS2SetDispalyXY);

INCLUDE_ASM("asm/nonmatchings/flps2setmaterialdata", flCreateClayHandle);

INCLUDE_ASM("asm/nonmatchings/flps2setmaterialdata", flPS2CreateClay);

INCLUDE_ASM("asm/nonmatchings/flps2setmaterialdata", flPS2GetMLCLAY);

INCLUDE_ASM("asm/nonmatchings/flps2setmaterialdata", flPS2GetClaySize);

INCLUDE_ASM("asm/nonmatchings/flps2setmaterialdata", flPS2ConvClayData);

void flPS2SetMaterialDmaData(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void flPS2SetMaterialDmaData(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    flMemcpy(arg1, arg2, arg0, arg3);
}

INCLUDE_ASM("asm/nonmatchings/flps2setmaterialdata", flPS2MakeMaterialDmaData);

INCLUDE_ASM("asm/nonmatchings/flps2setmaterialdata", flPS2SetMaterialData);

INCLUDE_ASM("asm/nonmatchings/flps2setmaterialdata", flPS2RetouchMaterialTexData);

extern s32 a0;
void flPS2Set_TEX0_CLAMP_Register(s32, s32, s32, s32);
extern s32 flSystemRenderOperation;
void flPS2SetMaterialData_sub(s32 a0, s32 a1, s32 a2);
void flPS2SetMaterialData_sub(s32 a0, s32 a1, s32 a2) {
    if (a0 != 0) {
        flPS2Set_TEX0_CLAMP_Register(a0, a1, a2, flSystemRenderOperation);
        M2C_FIELD(a2, s64 *, 8) = 8;
        M2C_FIELD(a1, s64 *, 8) = 6;
    } else {
        M2C_FIELD(a2, s64 *, 0) = 0;
        M2C_FIELD(a2, s64 *, 8) = 8;
        M2C_FIELD(a1, s64 *, 0) = 0;
        M2C_FIELD(a1, s64 *, 8) = 6;
    }
}

INCLUDE_ASM("asm/nonmatchings/flps2setmaterialdata", flPS2SetMaterialData_sub_mult);

INCLUDE_ASM("asm/nonmatchings/flps2setmaterialdata", flPS2ClayMakeTextureList);

INCLUDE_ASM("asm/nonmatchings/flps2setmaterialdata", flPS2ClayRetouchMaterialTag);

INCLUDE_ASM("asm/nonmatchings/flps2setmaterialdata", flPS2ClayRetouchMaterialTag_sub);

INCLUDE_ASM("asm/nonmatchings/flps2setmaterialdata", flExecuteClay);
