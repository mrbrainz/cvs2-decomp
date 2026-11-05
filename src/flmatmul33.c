#include "common.h"
#include "plw.h"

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

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flmatInit);

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flmatInit33);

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

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flCos);

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flSinCos);

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flPow);

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flRoundOff);

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flSin);

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flSqrt);

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flTan);

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flCreateInitMotionSetHandle);

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flReleaseInitMotionSetHandle);

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flGetHierarchy);

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flGetHierarchyData);
