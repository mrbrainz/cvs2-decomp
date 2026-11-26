#include "common.h"
#include "plw.h"
#include "m2c.h"

extern void mflRelease(void);
void flPS2ReleaseSystemMemory(void);
void flPS2ReleaseSystemMemory(void)
{
    mflRelease();
}

extern void *mflRetrieve(void);
void *flPS2GetSystemBuffAdrs(void);
void *flPS2GetSystemBuffAdrs(void)
{
    return mflRetrieve();
}

extern void flPS2DmaTerminate(void);
extern void mflCompact(void);
extern void flPS2ClayRetouchMaterialTag(void);
void flCompact(void);
void flCompact(void) {
    flPS2DmaTerminate();
    mflCompact();
    flPS2ClayRetouchMaterialTag();
}

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flPS2SystemTmpBuffInit);

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flPS2SystemTmpBuffFlush);

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flPS2GetSystemTmpBuff);

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flPS2ConvertAlpha);

void flmatInit(void *arg0);
void flmatInit(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0) = 0x3F800000;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    M2C_FIELD(arg0, s32 *, 0x14) = 0x3F800000;
    M2C_FIELD(arg0, s32 *, 0x18) = 0;
    M2C_FIELD(arg0, s32 *, 0x1C) = 0;
    M2C_FIELD(arg0, s32 *, 0x20) = 0;
    M2C_FIELD(arg0, s32 *, 0x24) = 0;
    M2C_FIELD(arg0, s32 *, 0x28) = 0x3F800000;
    M2C_FIELD(arg0, s32 *, 0x2C) = 0;
    M2C_FIELD(arg0, s32 *, 0x30) = 0;
    M2C_FIELD(arg0, s32 *, 0x34) = 0;
    M2C_FIELD(arg0, s32 *, 0x38) = 0;
    M2C_FIELD(arg0, s32 *, 0x3C) = 0x3F800000;
}

void flmatInit33(void *arg0);
void flmatInit33(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0) = 0x3F800000;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    M2C_FIELD(arg0, s32 *, 0x14) = 0x3F800000;
    M2C_FIELD(arg0, s32 *, 0x18) = 0;
    M2C_FIELD(arg0, s32 *, 0x20) = 0;
    M2C_FIELD(arg0, s32 *, 0x24) = 0;
    M2C_FIELD(arg0, s32 *, 0x28) = 0x3F800000;
}

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flmatrMakeProjection);

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flmatMakeProjection);

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flPS2MakeClipProjection);

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flmatrMakeViewport);

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flmatMakeViewport);

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flmatMakeClipViewport);

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flmatMakeScale);

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flmatMakeScale33);

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flmatMakeTrans);

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flmatScaleFactor33);

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flmatSetTrans);

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flmatRotX33);

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flmatRotY33);

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flmatRotZ33);

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flmatSetXYZ33);

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flmatRotXYZ33);

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flmatMakeLookAt);

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flmatTranspose);

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flmatMul);

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flmatMul33);

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flmatMul33_2);

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flmatCopy);

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flvecApplyMat33);

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flvecApplyMat);

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flvecApplyMatTrans);

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flvecNormalize);

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flvecInnerProduct);

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flvecOuterProduct);

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flmatrLoad);

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flvecrRotTransPers);

extern float atanf(float);
float flArcTan(float x);
float flArcTan(float x)
{
    return atanf(x);
}

void cosf(void);
void flCos(f32 arg0);
void flCos(f32 arg0) {
    cosf();
}

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flSinCos);

M2C_UNK powf();
void flPow(void);
void flPow(void) {
    powf();
}

f32 flRoundOff(f32 arg0);
f32 flRoundOff(f32 arg0) {
    return arg0;
}

void sinf(void);
void flSin(f32 arg0);
void flSin(f32 arg0) {
    sinf();
}

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flSqrt);

M2C_UNK tanf();
void flTan(void);
void flTan(void) {
    tanf();
}

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flCreateInitMotionSetHandle);

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flReleaseInitMotionSetHandle);

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flGetHierarchy);

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flGetHierarchyData);
