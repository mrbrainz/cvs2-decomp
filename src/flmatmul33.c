#include "common.h"
#include "plw.h"
#include "m2c.h"

extern void mflRelease(void);
void flPS2ReleaseSystemMemory(void);
void flPS2ReleaseSystemMemory(void)
{
    mflRelease();
}

extern void *mflRetrieve(s32);
void *flPS2GetSystemBuffAdrs(s32 handle);
void *flPS2GetSystemBuffAdrs(s32 handle)
{
    return mflRetrieve(handle);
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

typedef struct {
    u8 unk_000[0x3E0];
    u32 tmp_end;
    u32 tmp_now;
    s32 tmp_handle[2];
} FLPS2STATE_TMP;
extern u32 flPs2State[];
s32 flPS2GetSystemMemoryHandle(s32, s32);
void flPS2SystemTmpBuffFlush(void);
void flPS2SystemTmpBuffInit(void);
void flPS2SystemTmpBuffInit(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        ((FLPS2STATE_TMP *)flPs2State)->tmp_handle[i] = flPS2GetSystemMemoryHandle(0x80000, 1);
    }
    flPS2SystemTmpBuffFlush();
}

void flPS2SystemTmpBuffFlush(void) {
    switch (flPs2State[245]) {
    case 0:
    case 2:
    case 1:
        flPs2State[247] = (u32)flPS2GetSystemBuffAdrs(flPs2State[250 + flPs2State[246]]);
        flPs2State[249] = flPs2State[247];
        flPs2State[248] = flPs2State[247] + 0x80000;
        break;
    }
}

extern u32 flPs2State[];
void flPS2DmaWait(void);
void flFlip(s32);
u32 flPS2GetSystemTmpBuff(s32 size, s32 align);
u32 flPS2GetSystemTmpBuff(s32 size, s32 align) {
    u32 now; u32 next;
    now = flPs2State[249];
    now = ~(align - 1) & (now + align - 1);
    next = now + size;
    if (next > flPs2State[248]) { flPS2DmaWait(); while (1) { flFlip(0); } }
    flPs2State[249] = next;
    return now;
}

void flPS2ConvertAlpha(u8 *pix, s32 w, s32 h);
void flPS2ConvertAlpha(u8 *pix, s32 w, s32 h) {
    s32 x;
    s32 y;
    u8 a;

    for (y = 0; y < h; y++) {
        for (x = 0; x < w; x++) {
            a = pix[3];
            if (a == 0xFF) {
                a = 0x80;
            } else if (a != 0) {
                a >>= 1;
                if (a == 0) {
                    a = 1;
                }
            }
            pix[3] = a;
            pix += 4;
        }
    }
}

typedef struct {
    f32 m[4][4];
} FLMAT;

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

extern FLMAT flMATRIX[];
extern FLMAT flPS2VIEWPROJ;
extern FLMAT flACRVIEWPROJ;
extern FLMAT flACRVIEWPORT;
void flmatMakeProjection(FLMAT *mat, f32 zn, f32 zf, f32 fov, f32 aspect);
void flPS2MakeClipProjection(FLMAT *proj);
void flmatMul(FLMAT *, FLMAT *, FLMAT *);
void flmatrMakeProjection(s32 no, f32 zn, f32 zf, f32 fov, f32 aspect);
void flmatrMakeProjection(s32 no, f32 zn, f32 zf, f32 fov, f32 aspect) {
    flmatMakeProjection(&flMATRIX[no], zn, zf, fov, aspect);
    flPS2MakeClipProjection(&flMATRIX[no]);
    flmatMul(&flPS2VIEWPROJ, &flMATRIX[32], &flMATRIX[34]);
    flmatMul(&flACRVIEWPROJ, &flMATRIX[32], &flACRVIEWPORT);
}

f32 flCos(f32 arg0);
f32 flSin(f32 arg0);
void flmatMakeProjection(FLMAT *mat, f32 zn, f32 zf, f32 fov, f32 aspect) {
    f32 c;
    f32 s;
    f32 cot;

    fov *= 0.5f;
    s = flSin(fov);
    c = flCos(fov);
    flmatInit(mat);
    cot = c / s;
    mat->m[0][0] = cot / aspect;
    mat->m[1][1] = cot;
    mat->m[2][2] = -(zn + zf) / (zn - zf);
    mat->m[2][3] = -1.0f;
    mat->m[3][2] = -(2.0f * zn * zf) / (zn - zf);
    mat->m[3][3] = 0.0f;
}

void flmatCopy(FLMAT *dst, const FLMAT *src);
extern FLMAT flPS2CLIPPROJ;
extern f32 flViewportDW;
extern f32 flViewportDH;
extern f32 flViewportLX;
extern f32 flViewportLY;
void flPS2MakeClipProjection(FLMAT *proj) {
    f32 sx;
    f32 sy;

    flmatCopy(&flPS2CLIPPROJ, proj);
    sx = flViewportLX / (0.5f * flViewportDW);
    sy = flViewportLY / (0.5f * flViewportDH);
    flPS2CLIPPROJ.m[0][0] = 2.0f * flPS2CLIPPROJ.m[0][0] / sx;
    flPS2CLIPPROJ.m[1][1] = 2.0f * flPS2CLIPPROJ.m[1][1] / sy;
    flPS2CLIPPROJ.m[0][0] /= 1.333333f;
}

void flmatMakeViewport(FLMAT *, s32, s32, s32, s32);
void flPS2SendRenderState_SCISSOR(s32, s32, s32, s32, s32);
void flmatrMakeViewport(s32 no, s32 x, s32 y, s32 w, s32 h);
void flmatrMakeViewport(s32 no, s32 x, s32 y, s32 w, s32 h) {
    flmatMakeViewport(&flMATRIX[no], x, y, w, h);
    flPS2MakeClipProjection(&flMATRIX[32]);
    flmatMul(&flPS2VIEWPROJ, &flMATRIX[32], &flMATRIX[34]);
    flmatMul(&flACRVIEWPROJ, &flMATRIX[32], &flACRVIEWPORT);
    if (flPs2State[0] == 0) {
        y /= 2;
        h /= 2;
    }
    flPS2SendRenderState_SCISSOR(x, y, w, h, 0);
}

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flmatMakeViewport);

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flmatMakeClipViewport);

void flmatMakeScale(f32 *mat, f32 x, f32 y, f32 z);
void flmatMakeScale(f32 *mat, f32 x, f32 y, f32 z) {
    flmatInit(mat);
    mat[0] = x;
    mat[5] = y;
    mat[10] = z;
}

void flmatMakeScale33(f32 *mat, f32 x, f32 y, f32 z);
void flmatMakeScale33(f32 *mat, f32 x, f32 y, f32 z) {
    flmatInit33(mat);
    mat[0] = x;
    mat[5] = y;
    mat[10] = z;
}

void flmatMakeTrans(f32 *mat, f32 x, f32 y, f32 z);
void flmatMakeTrans(f32 *mat, f32 x, f32 y, f32 z) {
    mat[0] = 1.0f;
    mat[1] = 0.0f;
    mat[2] = 0.0f;
    mat[3] = 0.0f;
    mat[4] = 0.0f;
    mat[5] = 1.0f;
    mat[6] = 0.0f;
    mat[7] = 0.0f;
    mat[8] = 0.0f;
    mat[9] = 0.0f;
    mat[10] = 1.0f;
    mat[11] = 0.0f;
    mat[12] = x;
    mat[13] = y;
    mat[14] = z;
    mat[15] = 1.0f;
}

void flmatMakeScale33(f32 *mat, f32 x, f32 y, f32 z);
void flmatMul33_2(void *mat, f32 *src);
void flmatScaleFactor33(void *arg0, f32 arg1, f32 arg2, f32 arg3);
void flmatScaleFactor33(void *arg0, f32 arg1, f32 arg2, f32 arg3) {
    f32 sp20[16];

    flmatMakeScale33(sp20, arg1, arg2, arg3);
    flmatMul33_2(arg0, sp20);
}

void flmatSetTrans(f32 *mat, f32 x, f32 y, f32 z);
void flmatSetTrans(f32 *mat, f32 x, f32 y, f32 z) {
    mat[12] = x;
    mat[13] = y;
    mat[14] = z;
}

void flSinCos(f32 *arg0, f32 *arg1, f32 arg2);
void flmatRotX33(void *arg0, f32 rot);
void flmatRotX33(void *arg0, f32 rot) {
    f32 *mat = arg0;
    f32 s;
    f32 c;
    f32 a;
    f32 b;

    flSinCos(&s, &c, rot);
    a = mat[1];
    b = mat[2];
    mat[1] = c * a - s * b;
    mat[2] = s * a + c * b;
    a = mat[5];
    b = mat[6];
    mat[5] = c * a - s * b;
    mat[6] = s * a + c * b;
    a = mat[9];
    b = mat[10];
    mat[9] = c * a - s * b;
    mat[10] = s * a + c * b;
}

void flmatRotY33(void *arg0, f32 rot);
void flmatRotY33(void *arg0, f32 rot) {
    f32 *mat = arg0;
    f32 s;
    f32 c;
    f32 a;
    f32 b;

    flSinCos(&s, &c, rot);
    a = mat[0];
    b = mat[2];
    mat[0] = c * a + s * b;
    mat[2] = -s * a + c * b;
    a = mat[4];
    b = mat[6];
    mat[4] = c * a + s * b;
    mat[6] = -s * a + c * b;
    a = mat[8];
    b = mat[10];
    mat[8] = c * a + s * b;
    mat[10] = -s * a + c * b;
}

void flmatRotZ33(void *arg0, f32 rot);
void flmatRotZ33(void *arg0, f32 rot) {
    f32 *mat = arg0;
    f32 s;
    f32 c;
    f32 a;
    f32 b;

    flSinCos(&s, &c, rot);
    a = mat[0];
    b = mat[1];
    mat[0] = c * a - s * b;
    mat[1] = s * a + c * b;
    a = mat[4];
    b = mat[5];
    mat[4] = c * a - s * b;
    mat[5] = s * a + c * b;
    a = mat[8];
    b = mat[9];
    mat[8] = c * a - s * b;
    mat[9] = s * a + c * b;
}

void flmatSetXYZ33(f32 *mat, f32 rx, f32 ry, f32 rz);
void flmatSetXYZ33(f32 *mat, f32 rx, f32 ry, f32 rz) {
    f32 sx = flSin(rx);
    f32 cx = flCos(rx);
    f32 sy = flSin(ry);
    f32 cy = flCos(ry);
    f32 sz = flSin(rz);
    f32 cz = flCos(rz);

    mat[0] = cz * cy;
    mat[4] = -sz * cx + sx * (sy * cz);
    mat[8] = sx * sz + cx * (sy * cz);
    mat[1] = sz * cy;
    mat[5] = sx * (sy * sz) + cz * cx;
    mat[9] = -sx * cz + cx * (sy * sz);
    mat[2] = -sy;
    mat[6] = sx * cy;
    mat[10] = cy * cx;
}

void flmatRotX33(void *arg0, f32 rot);
void flmatRotY33(void *arg0, f32 rot);
void flmatRotZ33(void *arg0, f32 rot);
void flmatRotXYZ33(void *mat, f32 rx, f32 ry, f32 rz);
void flmatRotXYZ33(void *mat, f32 rx, f32 ry, f32 rz) {
    flmatRotX33(mat, rx);
    flmatRotY33(mat, ry);
    flmatRotZ33(mat, rz);
}

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flmatMakeLookAt);

void flmatTranspose(FLMAT *mat);
void flmatTranspose(FLMAT *mat) {
    FLMAT tmp = *mat;

    mat->m[0][1] = tmp.m[1][0];
    mat->m[0][2] = tmp.m[2][0];
    mat->m[0][3] = tmp.m[3][0];
    mat->m[1][0] = tmp.m[0][1];
    mat->m[1][2] = tmp.m[2][1];
    mat->m[1][3] = tmp.m[3][1];
    mat->m[2][0] = tmp.m[0][2];
    mat->m[2][1] = tmp.m[1][2];
    mat->m[2][3] = tmp.m[3][2];
    mat->m[3][0] = tmp.m[0][3];
    mat->m[3][1] = tmp.m[1][3];
    mat->m[3][2] = tmp.m[2][3];
}

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flmatMul);

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flmatMul33);

void flmatMul33(FLMAT *, f32 *, FLMAT *);
void flmatMul33_2(void *mat, f32 *src) {
    FLMAT tmp = *(FLMAT *)mat;

    flmatMul33(&tmp, src, (FLMAT *)mat);
    *(FLMAT *)mat = tmp;
}

void flmatCopy(FLMAT *dst, const FLMAT *src) {
    *dst = *src;
}

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flvecApplyMat33);

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flvecApplyMat);

void flvecApplyMat(f32 *, f32 *, FLMAT *);
void flvecApplyMatTrans(f32 *dst, f32 *src, FLMAT *mat);
void flvecApplyMatTrans(f32 *dst, f32 *src, FLMAT *mat) {
    f32 v[4];
    f32 rw;

    v[0] = src[0];
    v[1] = src[1];
    v[2] = src[2];
    v[3] = 1.0f;
    flvecApplyMat(dst, v, mat);
    if (dst[3] != 0.0f) {
        rw = 1.0f / dst[3];
        dst[0] *= rw;
        dst[1] *= rw;
        dst[2] *= rw;
    } else {
        dst[0] = dst[1] = dst[2] = dst[3] = 0.0f;
    }
}

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flvecNormalize);

f32 flvecInnerProduct(f32 *a, f32 *b);
f32 flvecInnerProduct(f32 *a, f32 *b) {
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flvecOuterProduct);

extern FLMAT flMATRIX[];
void flmatrLoad(FLMAT *dst, s32 no);
void flmatrLoad(FLMAT *dst, s32 no) {
    *dst = flMATRIX[no];
}

void flvecrRotTransPers(f32 *dst, f32 *src);
void flvecrRotTransPers(f32 *dst, f32 *src) {
    FLMAT mat;

    flmatMul(&mat, &flMATRIX[0], &flMATRIX[33]);
    flmatMul(&mat, &mat, &flACRVIEWPROJ);
    flvecApplyMatTrans(dst, src, &mat);
}

extern float atanf(float);
float flArcTan(float x);
float flArcTan(float x)
{
    return atanf(x);
}

f32 cosf(f32);
f32 flCos(f32 arg0) {
    return cosf(arg0);
}

f32 sinf(f32);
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

f32 flSin(f32 arg0) {
    return sinf(arg0);
}

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flSqrt);

f32 tanf(f32);
f32 flTan(f32 x);
f32 flTan(f32 x) {
    return tanf(x);
}

typedef struct {
    u8 unk_00[0xC];
    u32 size;
} FLMOTIONSET;
typedef struct {
    u8 unk_00[8];
    FLMOTIONSET *set;
} FLMOTIONSETINFO;
s32 flCreateInitMotionSetHandle(FLMOTIONSETINFO *info);
s32 flCreateInitMotionSetHandle(FLMOTIONSETINFO *info) {
    s32 handle;
    FLMOTIONSET *set;
    u8 *dst;
    u32 i;
    u8 *src;

    set = info->set;
    handle = flPS2GetSystemMemoryHandle(set->size, 3);
    dst = flPS2GetSystemBuffAdrs(handle);
    src = (u8 *)set;
    for (i = 0; i < set->size; i++) {
        *dst = *src;
        dst++;
        src++;
    }
    return handle;
}

s32 flReleaseInitMotionSetHandle(s32 arg0);
s32 flReleaseInitMotionSetHandle(s32 arg0) {
    flPS2ReleaseSystemMemory();
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flGetHierarchy);

INCLUDE_ASM("asm/nonmatchings/flmatmul33", flGetHierarchyData);
