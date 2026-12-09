#include "common.h"
#include "plw.h"

INCLUDE_ASM("asm/nonmatchings/flps2addmatrix", flPS2AddMatrix_0000);

INCLUDE_ASM("asm/nonmatchings/flps2addmatrix", flPS2AddMatrix_0001);

INCLUDE_ASM("asm/nonmatchings/flps2addmatrix", flPS2AddMatrix_0002);

INCLUDE_ASM("asm/nonmatchings/flps2addmatrix", flPS2AddMatrix_0003);

typedef struct { f32 m[4][4]; } FLMAT;
typedef struct {
    u8 pad0[0x28];
    f32 unk28;
} FLAM_MTL;
typedef struct {
    u8 pad0[0x1C];
    s32 unk1C;
    u8 pad20[0x20];
    FLAM_MTL *unk40;
} FLAM_OBJ;
typedef struct {
    u32 tag[4];
    u32 vif[4];
    f32 col[4];
    FLMAT viewproj;
    FLMAT clipproj;
    u32 mscal[4];
} FLAM_0005;
void *flPS2GetSystemBuffAdrs(s32);
u32 flPS2GetSystemTmpBuff(s32, s32);
void *flPS2DmaAddNextTag(void *tag, s32 qwc, u32 adr, s32 irq, s32 arg4);
void *flPS2VIF1CodeAddUnpack(void *arg0, s32 arg1, s32 arg2);
void *flPS2VIF1CodeAddMscalf(void *arg0, s32 arg1);
void flmatMul(FLMAT *, FLMAT *, FLMAT *);
extern u32 flAmbient;
extern FLMAT flMATRIX[];
extern FLMAT flPS2VIEWPROJ;
extern FLMAT flPS2CLIPPROJ;
void *flPS2AddMatrix_0005(FLAM_OBJ *obj, s32 prog);
void *flPS2AddMatrix_0005(FLAM_OBJ *obj, s32 prog) {
    FLMAT m;
    FLAM_0005 *p;
    u32 adr;

    adr = (u32)flPS2GetSystemBuffAdrs(obj->unk1C);
    p = (FLAM_0005 *)flPS2GetSystemTmpBuff(0xC0, 0x10);
    flPS2DmaAddNextTag(p, 0xB, adr, 0, 0);
    flPS2VIF1CodeAddUnpack(p->vif, 9, 0);
    p->vif[0] = 0x13000000;
    p->col[0] = (f32)((flAmbient >> 16) & 0xFF) / 255.0f * obj->unk40->unk28;
    p->col[1] = (f32)((flAmbient >> 8) & 0xFF) / 255.0f * obj->unk40->unk28;
    p->col[2] = (f32)(flAmbient & 0xFF) / 255.0f * obj->unk40->unk28;
    p->col[3] = 0.5f * (f32)((flAmbient >> 24) & 0xFF);
    flmatMul(&m, &flMATRIX[0], &flMATRIX[33]);
    flmatMul(&p->viewproj, &m, &flPS2VIEWPROJ);
    flmatMul(&p->clipproj, &m, &flPS2CLIPPROJ);
    flPS2VIF1CodeAddMscalf(p->mscal, prog);
    return p;
}

INCLUDE_ASM("asm/nonmatchings/flps2addmatrix", flPS2AddMatrix_0006);

typedef struct {
    u32 tag[4];
    u32 vif[4];
    f32 col[4];
    FLMAT viewproj;
    FLMAT clipproj;
    f32 fog[4];
    u32 mscal[4];
} FLAM_0007;
extern f32 flFogStart;
extern f32 flFogEnd;
void *flPS2AddMatrix_0007(FLAM_OBJ *obj, s32 prog);
void *flPS2AddMatrix_0007(FLAM_OBJ *obj, s32 prog) {
    FLMAT m;
    FLAM_0007 *p;
    u32 adr;

    adr = (u32)flPS2GetSystemBuffAdrs(obj->unk1C);
    p = (FLAM_0007 *)flPS2GetSystemTmpBuff(0xD0, 0x10);
    flPS2DmaAddNextTag(p, 0xC, adr, 0, 0);
    flPS2VIF1CodeAddUnpack(p->vif, 0xA, 0);
    p->vif[0] = 0x13000000;
    p->col[0] = (f32)((flAmbient >> 16) & 0xFF) / 255.0f * obj->unk40->unk28;
    p->col[1] = (f32)((flAmbient >> 8) & 0xFF) / 255.0f * obj->unk40->unk28;
    p->col[2] = (f32)(flAmbient & 0xFF) / 255.0f * obj->unk40->unk28;
    p->col[3] = 0.5f * (f32)((flAmbient >> 24) & 0xFF);
    flmatMul(&m, &flMATRIX[0], &flMATRIX[33]);
    flmatMul(&p->viewproj, &m, &flPS2VIEWPROJ);
    flmatMul(&p->clipproj, &m, &flPS2CLIPPROJ);
    p->fog[0] = flFogEnd;
    p->fog[1] = 1.0f / (flFogEnd - flFogStart);
    p->fog[2] = 0.0f;
    p->fog[3] = 0.0f;
    flPS2VIF1CodeAddMscalf(p->mscal, prog);
    return p;
}

INCLUDE_ASM("asm/nonmatchings/flps2addmatrix", flPS2AddMatrix_0008);

typedef struct {
    u32 tag[4];
    u32 vif[4];
    f32 col[4];
    FLMAT viewproj;
    FLMAT clipproj;
    f32 lm[2][4];
    f32 lv[4];
    u32 mscal[4];
} FLAM_0009;
void *flPS2AddMatrix_0009(FLAM_OBJ *obj, s32 prog);
void *flPS2AddMatrix_0009(FLAM_OBJ *obj, s32 prog) {
    FLMAT m;
    FLAM_0009 *p;
    u32 adr;
    s32 i;
    s32 j;

    adr = (u32)flPS2GetSystemBuffAdrs(obj->unk1C);
    p = (FLAM_0009 *)flPS2GetSystemTmpBuff(0xF0, 0x10);
    flPS2DmaAddNextTag(p, 0xE, adr, 0, 0);
    flPS2VIF1CodeAddUnpack(p->vif, 0xC, 0);
    p->vif[0] = 0x13000000;
    p->col[0] = (f32)((flAmbient >> 16) & 0xFF) / 255.0f * obj->unk40->unk28;
    p->col[1] = (f32)((flAmbient >> 8) & 0xFF) / 255.0f * obj->unk40->unk28;
    p->col[2] = (f32)(flAmbient & 0xFF) / 255.0f * obj->unk40->unk28;
    p->col[3] = 0.5f * (f32)((flAmbient >> 24) & 0xFF);
    flmatMul(&m, &flMATRIX[0], &flMATRIX[33]);
    flmatMul(&p->viewproj, &m, &flPS2VIEWPROJ);
    flmatMul(&p->clipproj, &m, &flPS2CLIPPROJ);
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 4; j++) {
            p->lm[i][j] = flMATRIX[1].m[i][j];
        }
    }
    for (j = 0; j < 4; j++) {
        p->lv[j] = flMATRIX[1].m[3][j];
    }
    flPS2VIF1CodeAddMscalf(p->mscal, prog);
    return p;
}

INCLUDE_ASM("asm/nonmatchings/flps2addmatrix", flPS2AddMatrix_000A);

typedef struct {
    u32 tag[4];
    u32 vif[4];
    f32 col[4];
    FLMAT viewproj;
    FLMAT clipproj;
    f32 lm[2][4];
    f32 lv[4];
    f32 fog[4];
    u32 mscal[4];
} FLAM_000B;
void *flPS2AddMatrix_000B(FLAM_OBJ *obj, s32 prog);
void *flPS2AddMatrix_000B(FLAM_OBJ *obj, s32 prog) {
    FLMAT m;
    FLAM_000B *p;
    u32 adr;
    s32 i;
    s32 j;

    adr = (u32)flPS2GetSystemBuffAdrs(obj->unk1C);
    p = (FLAM_000B *)flPS2GetSystemTmpBuff(0x100, 0x10);
    flPS2DmaAddNextTag(p, 0xF, adr, 0, 0);
    flPS2VIF1CodeAddUnpack(p->vif, 0xD, 0);
    p->vif[0] = 0x13000000;
    p->col[0] = (f32)((flAmbient >> 16) & 0xFF) / 255.0f * obj->unk40->unk28;
    p->col[1] = (f32)((flAmbient >> 8) & 0xFF) / 255.0f * obj->unk40->unk28;
    p->col[2] = (f32)(flAmbient & 0xFF) / 255.0f * obj->unk40->unk28;
    p->col[3] = 0.5f * (f32)((flAmbient >> 24) & 0xFF);
    flmatMul(&m, &flMATRIX[0], &flMATRIX[33]);
    flmatMul(&p->viewproj, &m, &flPS2VIEWPROJ);
    flmatMul(&p->clipproj, &m, &flPS2CLIPPROJ);
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 4; j++) {
            p->lm[i][j] = flMATRIX[1].m[i][j];
        }
    }
    for (j = 0; j < 4; j++) {
        p->lv[j] = flMATRIX[1].m[3][j];
    }
    p->fog[0] = flFogEnd;
    p->fog[1] = 1.0f / (flFogEnd - flFogStart);
    p->fog[2] = 0.0f;
    p->fog[3] = 0.0f;
    flPS2VIF1CodeAddMscalf(p->mscal, prog);
    return p;
}

typedef struct {
    u32 tag[4];
    u32 vif[4];
    f32 col[4];
    FLMAT world;
    FLMAT viewproj;
    FLMAT clipproj;
    u32 mscal[4];
} FLAM_000C;
void flmatCopy(FLMAT *, FLMAT *);
void *flPS2AddMatrix_000C(FLAM_OBJ *obj, s32 prog);
void *flPS2AddMatrix_000C(FLAM_OBJ *obj, s32 prog) {
    FLMAT m;
    FLAM_000C *p;
    u32 adr;

    adr = (u32)flPS2GetSystemBuffAdrs(obj->unk1C);
    p = (FLAM_000C *)flPS2GetSystemTmpBuff(0x100, 0x10);
    flPS2DmaAddNextTag(p, 0xF, adr, 0, 0);
    flPS2VIF1CodeAddUnpack(p->vif, 0xD, 0);
    p->vif[0] = 0x13000000;
    p->col[0] = (f32)((flAmbient >> 16) & 0xFF) / 255.0f * obj->unk40->unk28;
    p->col[1] = (f32)((flAmbient >> 8) & 0xFF) / 255.0f * obj->unk40->unk28;
    p->col[2] = (f32)(flAmbient & 0xFF) / 255.0f * obj->unk40->unk28;
    p->col[3] = 0.5f * (f32)((flAmbient >> 24) & 0xFF);
    flmatMul(&m, &flMATRIX[0], &flMATRIX[33]);
    flmatCopy(&p->world, &m);
    flmatMul(&p->viewproj, &m, &flPS2VIEWPROJ);
    flmatMul(&p->clipproj, &m, &flPS2CLIPPROJ);
    flPS2VIF1CodeAddMscalf(p->mscal, prog);
    return p;
}

INCLUDE_ASM("asm/nonmatchings/flps2addmatrix", flPS2AddMatrix_000D);

INCLUDE_ASM("asm/nonmatchings/flps2addmatrix", flPS2AddMatrix_000E);

INCLUDE_ASM("asm/nonmatchings/flps2addmatrix", flPS2AddMatrix_000F);

INCLUDE_ASM("asm/nonmatchings/flps2addmatrix", flPS2AddMatrix_0010);

INCLUDE_ASM("asm/nonmatchings/flps2addmatrix", flPS2AddMatrix_0011);

INCLUDE_ASM("asm/nonmatchings/flps2addmatrix", flPS2AddMatrix_0012);

INCLUDE_ASM("asm/nonmatchings/flps2addmatrix", flPS2AddMatrix_0013);

INCLUDE_ASM("asm/nonmatchings/flps2addmatrix", flPS2AddMatrix_0014);

INCLUDE_ASM("asm/nonmatchings/flps2addmatrix", flPS2AddMatrix_0015);

INCLUDE_ASM("asm/nonmatchings/flps2addmatrix", flPS2AddMatrix_0016);

INCLUDE_ASM("asm/nonmatchings/flps2addmatrix", flPS2AddMatrix_0017);

INCLUDE_ASM("asm/nonmatchings/flps2addmatrix", flPS2AddMatrix_0018);

INCLUDE_ASM("asm/nonmatchings/flps2addmatrix", flPS2AddMatrix_0019);
