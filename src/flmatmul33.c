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

void flmatMakeScale33(f32 *, f32, f32, f32);
void flmatMul33_2(void *, f32 *);
void flmatScaleFactor33(void *arg0, f32 arg1, f32 arg2, f32 arg3);
void flmatScaleFactor33(void *arg0, f32 arg1, f32 arg2, f32 arg3) {
    f32 sp20[16];

    flmatMakeScale33(sp20, arg1, arg2, arg3);
    flmatMul33_2(arg0, sp20);
}

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flmatSetTrans);

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flmatRotX33);

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flmatRotY33);

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flmatRotZ33);

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flmatSetXYZ33);

void flmatRotX33(void *, f32);
void flmatRotY33(void *, f32);
void flmatRotZ33(void *, f32);
void flmatRotXYZ33(void *mat, f32 rx, f32 ry, f32 rz);
void flmatRotXYZ33(void *mat, f32 rx, f32 ry, f32 rz) {
    flmatRotX33(mat, rx);
    flmatRotY33(mat, ry);
    flmatRotZ33(mat, rz);
}

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flmatMakeLookAt);

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flmatTranspose);

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flmatMul);

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flmatMul33);

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flmatMul33_2);

typedef struct {
    f32 m[4][4];
} FLMAT;
void flmatCopy(FLMAT *dst, const FLMAT *src);
void flmatCopy(FLMAT *dst, const FLMAT *src) {
    *dst = *src;
}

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

f32 cosf(f32);
f32 flCos(f32 arg0);
f32 flCos(f32 arg0) {
    return cosf(arg0);
}

f32 sinf(f32);
void flSinCos(f32 *arg0, f32 *arg1, f32 arg2);
void flSinCos(f32 *arg0, f32 *arg1, f32 arg2) {
    *arg0 = sinf(arg2);
    *arg1 = cosf(arg2);
}

f32 powf(f32, f32);
f32 flPow(f32 x, f32 y);
f32 flPow(f32 x, f32 y) {
    return powf(x, y);
}

f32 flRoundOff(f32 arg0);
f32 flRoundOff(f32 arg0) {
    return arg0;
}

f32 flSin(f32 arg0);
f32 flSin(f32 arg0) {
    return sinf(arg0);
}

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flSqrt);

f32 tanf(f32);
f32 flTan(f32 x);
f32 flTan(f32 x) {
    return tanf(x);
}

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flCreateInitMotionSetHandle);

s32 flReleaseInitMotionSetHandle(s32 arg0);
s32 flReleaseInitMotionSetHandle(s32 arg0) {
    flPS2ReleaseSystemMemory();
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flGetHierarchy);

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flGetHierarchyData);
