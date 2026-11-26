#include "common.h"
#include "plw.h"
#include "m2c.h"

typedef struct {
    s32 unk_000;
    s32 pad_004[11];
    f32 z_scale;
    s32 pad_034[214];
    s32 cx;
    s32 cy;
} FlPs2State;
extern FlPs2State flPs2State;
f32 flPS2ConvScreenFX(f32 arg0);
f32 flPS2ConvScreenFX(f32 arg0) {
    arg0 -= (f32)flPs2State.cx;
    return arg0;
}

f32 flPS2ConvScreenFY(f32 arg0);
f32 flPS2ConvScreenFY(f32 arg0) {
    arg0 -= (f32)flPs2State.cy;
    if (flPs2State.unk_000 == 0) {
        arg0 = 0.5f * arg0;
    }
    return arg0;
}

f32 flPS2ConvScreenFZ(f32 arg0);
f32 flPS2ConvScreenFZ(f32 arg0);
f32 flPS2ConvScreenFZ(f32 arg0) {
    arg0 -= 1.0f;
    arg0 = -0.5f * arg0;
    arg0 *= flPs2State.z_scale;
    return arg0;
}

INCLUDE_ASM("asm/nonmatchings/flps2setmaterialdata", flPS2ConvColor);

INCLUDE_ASM("asm/nonmatchings/flps2setmaterialdata", flPS2Set_TEX0_CLAMP_Register);

INCLUDE_ASM("asm/nonmatchings/flps2setmaterialdata", flPS2SetDispalyXY);

INCLUDE_ASM("asm/nonmatchings/flps2setmaterialdata", flCreateClayHandle);

typedef struct {
    u8 pad[0x3C];
    s32 shader;
} FL_CLAY_SRC;
void flPS2SetShaderParam(void *);
void flPS2GetClaySize(s32, void *, s32);
void flPS2ConvClayData(s32, void *);
s32 flPS2CreateClay(FL_CLAY_SRC *arg0, s32 arg1);
s32 flPS2CreateClay(FL_CLAY_SRC *arg0, s32 arg1) {
    flPS2SetShaderParam(arg0);
    if (arg0->shader != -1) {
        flPS2GetClaySize(arg1, arg0, 0);
        flPS2ConvClayData(arg1, arg0);
    } else {
        return 0;
    }
    return 1;
}

typedef struct {
    u8 pad[0x14];
    s32 unk_14;
} MLCLAY_IN;
typedef struct {
    u8 pad[0x1C];
    s32 unk_1C;
} MLCLAY_BUF;
typedef struct {
    s32 unk_00;
    s32 unk_04;
    void *unk_08;
    s32 unk_0C;
    void *unk_10;
} MLCLAY_OUT;
void *flPS2GetSystemBuffAdrs(s32);
void flPS2GetMLCLAY(MLCLAY_IN *arg0, MLCLAY_OUT *arg1);
void flPS2GetMLCLAY(MLCLAY_IN *arg0, MLCLAY_OUT *arg1) {
    MLCLAY_BUF *src;
    u8 *ptr;

    ptr = (u8 *)flPS2GetSystemBuffAdrs(arg0->unk_14);
    src = (MLCLAY_BUF *)ptr;
    ptr += 0x30;
    flMemcpy(arg1, src, 0x24);
    arg1->unk_08 = ptr;
    ptr += (src->unk_1C + 0xF) & ~0xF;
    arg1->unk_10 = ptr;
}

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
