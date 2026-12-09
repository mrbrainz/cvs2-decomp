#include "common.h"
#include "plw.h"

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
    u32 unk0;
    f32 unk4[4];
    f32 unk14[4];
    f32 unk24[4];
    f32 unk34[3];
    u8 pad40[0x1C];
} FLAM_LIGHT;
typedef struct {
    u32 tag[4];
    u32 vif[4];
    f32 col[4];
    FLMAT viewproj;
    FLMAT clipproj;
    f32 ldir[3][4];
    f32 lcol[3][4];
    f32 lamb[4];
    u32 mscal[4];
} FLAM_0000;
typedef struct { unsigned __int128 q[4]; } FLAM_QMAT;
extern u32 flAmbient;
extern FLMAT flMATRIX[];
extern FLMAT flPS2VIEWPROJ;
extern FLMAT flPS2CLIPPROJ;
extern FLAM_LIGHT flLIGHT[];
void flmatInit(FLMAT *);
void flmatTranspose(FLMAT *);
void flmatMul33(FLMAT *, FLMAT *, FLMAT *);
void flvecNormalize(f32 *);
void *flPS2AddMatrix_0000(FLAM_OBJ *obj, s32 prog);
void *flPS2AddMatrix_0000(FLAM_OBJ *obj, s32 prog);
void *flPS2AddMatrix_0000(FLAM_OBJ *obj, s32 prog) {
    FLMAT m;
    FLMAT l;
    void *p;
    u32 adr;
    s32 i;
    s32 j;

    adr = (u32)flPS2GetSystemBuffAdrs(obj->unk1C);
    p = (void *)flPS2GetSystemTmpBuff(0x130, 0x10);
    flPS2DmaAddNextTag(p, 0x12, adr, 0, 0);
    flPS2VIF1CodeAddUnpack((u8 *)p + 0x10, 0x10, 0);
    ((FLAM_0000 *)p)->vif[0] = 0x13000000;
    ((FLAM_0000 *)p)->col[0] = (f32)((flAmbient >> 16) & 0xFF) / 255.0f * obj->unk40->unk28;
    ((FLAM_0000 *)p)->col[1] = (f32)((flAmbient >> 8) & 0xFF) / 255.0f * obj->unk40->unk28;
    ((FLAM_0000 *)p)->col[2] = (f32)(flAmbient & 0xFF) / 255.0f * obj->unk40->unk28;
    ((FLAM_0000 *)p)->col[3] = 0.5f * (f32)((flAmbient >> 24) & 0xFF);
    flmatMul(&m, &flMATRIX[0], &flMATRIX[33]);
    flmatMul(&((FLAM_0000 *)p)->viewproj, &m, &flPS2VIEWPROJ);
    flmatMul(&((FLAM_0000 *)p)->clipproj, &m, &flPS2CLIPPROJ);
    flmatInit(&l);
    for (i = 0; i < 3; i++) {
        l.m[i][0] = -flLIGHT[i].unk34[0];
        l.m[i][1] = -flLIGHT[i].unk34[1];
        l.m[i][2] = -flLIGHT[i].unk34[2];
        l.m[i][3] = 0.0f;
    }
    *(FLAM_QMAT *)&m = *(FLAM_QMAT *)&flMATRIX[0];
    m.m[3][0] = 0.0f;
    m.m[3][1] = 0.0f;
    m.m[3][2] = 0.0f;
    flmatTranspose(&m);
    flmatMul33(&l, &l, &m);
    flvecNormalize(l.m[0]);
    flvecNormalize(l.m[1]);
    flvecNormalize(l.m[2]);
    flmatTranspose(&l);
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 4; j++) {
            ((FLAM_0000 *)p)->ldir[i][j] = l.m[i][j];
        }
    }
    for (i = 0; i < 3; i++) {
        ((FLAM_0000 *)p)->lcol[i][0] = flLIGHT[i].unk4[0];
        ((FLAM_0000 *)p)->lcol[i][1] = flLIGHT[i].unk4[1];
        ((FLAM_0000 *)p)->lcol[i][2] = flLIGHT[i].unk4[2];
        ((FLAM_0000 *)p)->lcol[i][3] = flLIGHT[i].unk4[3];
    }
    ((FLAM_0000 *)p)->lamb[0] = obj->unk40->unk28 * (flLIGHT[0].unk24[0] + flLIGHT[1].unk24[0] + flLIGHT[2].unk24[0]);
    ((FLAM_0000 *)p)->lamb[1] = obj->unk40->unk28 * (flLIGHT[0].unk24[1] + flLIGHT[1].unk24[1] + flLIGHT[2].unk24[1]);
    ((FLAM_0000 *)p)->lamb[2] = obj->unk40->unk28 * (flLIGHT[0].unk24[2] + flLIGHT[1].unk24[2] + flLIGHT[2].unk24[2]);
    ((FLAM_0000 *)p)->lamb[3] = 128.0f;
    flPS2VIF1CodeAddMscalf(((FLAM_0000 *)p)->mscal, prog);
    return p;
}

void flmatCopy(FLMAT *, FLMAT *);
typedef struct {
    u32 tag[4];
    u32 vif[4];
    f32 col[4];
    FLMAT viewproj;
    FLMAT clipproj;
    f32 light[3][4];
    f32 lcol[3][4];
    f32 amb[4];
    FLMAT bone[32];
    u32 mscal[4];
} FLAM_0001;
extern s32 flMATRIXFLAG;
void *flPS2AddMatrix_0001(FLAM_OBJ *obj, s32 prog);
void *flPS2AddMatrix_0001(FLAM_OBJ *obj, s32 prog);
void *flPS2AddMatrix_0001(FLAM_OBJ *obj, s32 prog) {
    FLMAT l;
    void *p;
    u32 adr;
    s32 i;
    s32 j;

    adr = (u32)flPS2GetSystemBuffAdrs(obj->unk1C);
    p = (void *)flPS2GetSystemTmpBuff(0x930, 0x10);
    flPS2DmaAddNextTag(p, 0x92, adr, 0, 0);
    flPS2VIF1CodeAddUnpack((u8 *)p + 0x10, 0x90, 0);
    ((FLAM_0001 *)p)->vif[0] = 0x13000000;
    ((FLAM_0001 *)p)->col[0] = (f32)((flAmbient >> 16) & 0xFF) / 255.0f * obj->unk40->unk28;
    ((FLAM_0001 *)p)->col[1] = (f32)((flAmbient >> 8) & 0xFF) / 255.0f * obj->unk40->unk28;
    ((FLAM_0001 *)p)->col[2] = (f32)(flAmbient & 0xFF) / 255.0f * obj->unk40->unk28;
    ((FLAM_0001 *)p)->col[3] = 0.5f * (f32)((flAmbient >> 24) & 0xFF);
    flmatCopy(&((FLAM_0001 *)p)->viewproj, &flPS2VIEWPROJ);
    for (i = 0; i < 32; i++) {
        if (flMATRIXFLAG & (1 << i)) {
            flmatMul(&flMATRIX[i], &flMATRIX[i], &flMATRIX[33]);
        }
        flmatCopy(&((FLAM_0001 *)p)->bone[i], &flMATRIX[i]);
    }
    ((FLAM_0001 *)p)->clipproj = flPS2CLIPPROJ;
    flmatInit(&l);
    for (i = 0; i < 3; i++) {
        l.m[i][0] = -flLIGHT[i].unk34[0];
        l.m[i][1] = -flLIGHT[i].unk34[1];
        l.m[i][2] = -flLIGHT[i].unk34[2];
        l.m[i][3] = 0.0f;
    }
    flmatMul33(&l, &l, &flMATRIX[33]);
    flvecNormalize(l.m[0]);
    flvecNormalize(l.m[1]);
    flvecNormalize(l.m[2]);
    flmatTranspose(&l);
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 4; j++) {
            ((FLAM_0001 *)p)->light[i][j] = l.m[i][j];
        }
    }
    for (i = 0; i < 3; i++) {
        ((FLAM_0001 *)p)->lcol[i][0] = flLIGHT[i].unk4[0];
        ((FLAM_0001 *)p)->lcol[i][1] = flLIGHT[i].unk4[1];
        ((FLAM_0001 *)p)->lcol[i][2] = flLIGHT[i].unk4[2];
        ((FLAM_0001 *)p)->lcol[i][3] = flLIGHT[i].unk4[3];
    }
    ((FLAM_0001 *)p)->amb[0] = obj->unk40->unk28 * (flLIGHT[0].unk24[0] + flLIGHT[1].unk24[0] + flLIGHT[2].unk24[0]);
    ((FLAM_0001 *)p)->amb[1] = obj->unk40->unk28 * (flLIGHT[0].unk24[1] + flLIGHT[1].unk24[1] + flLIGHT[2].unk24[1]);
    ((FLAM_0001 *)p)->amb[2] = obj->unk40->unk28 * (flLIGHT[0].unk24[2] + flLIGHT[1].unk24[2] + flLIGHT[2].unk24[2]);
    ((FLAM_0001 *)p)->amb[3] = 128.0f;
    flPS2VIF1CodeAddMscalf(((FLAM_0001 *)p)->mscal, prog);
    return p;
}

typedef struct {
    u32 tag[4];
    u32 vif[4];
    f32 col[4];
    FLMAT viewproj;
    FLMAT clipproj;
    f32 light[3][4];
    f32 lcol[3][4];
    f32 amb[4];
    f32 sdir[3][4];
    f32 scol[3][4];
    FLMAT bone[32];
    u32 mscal[4];
} FLAM_0002;
void *flPS2AddMatrix_0002(FLAM_OBJ *obj, s32 prog);
void *flPS2AddMatrix_0002(FLAM_OBJ *obj, s32 prog);
void *flPS2AddMatrix_0002(FLAM_OBJ *obj, s32 prog) {
    FLMAT l;
    void *p;
    u32 adr;
    s32 i;
    s32 j;

    adr = (u32)flPS2GetSystemBuffAdrs(obj->unk1C);
    p = (void *)flPS2GetSystemTmpBuff(0x990, 0x10);
    flPS2DmaAddNextTag(p, 0x98, adr, 0, 0);
    flPS2VIF1CodeAddUnpack((u8 *)p + 0x10, 0x96, 0);
    ((FLAM_0002 *)p)->vif[0] = 0x13000000;
    ((FLAM_0002 *)p)->col[0] = (f32)((flAmbient >> 16) & 0xFF) / 255.0f * obj->unk40->unk28;
    ((FLAM_0002 *)p)->col[1] = (f32)((flAmbient >> 8) & 0xFF) / 255.0f * obj->unk40->unk28;
    ((FLAM_0002 *)p)->col[2] = (f32)(flAmbient & 0xFF) / 255.0f * obj->unk40->unk28;
    ((FLAM_0002 *)p)->col[3] = 0.5f * (f32)((flAmbient >> 24) & 0xFF);
    flmatCopy(&((FLAM_0002 *)p)->viewproj, &flPS2VIEWPROJ);
    for (i = 0; i < 32; i++) {
        if (flMATRIXFLAG & (1 << i)) {
            flmatMul(&flMATRIX[i], &flMATRIX[i], &flMATRIX[33]);
        }
        flmatCopy(&((FLAM_0002 *)p)->bone[i], &flMATRIX[i]);
    }
    ((FLAM_0002 *)p)->clipproj = flPS2CLIPPROJ;
    flmatInit(&l);
    for (i = 0; i < 3; i++) {
        l.m[i][0] = -flLIGHT[i].unk34[0];
        l.m[i][1] = -flLIGHT[i].unk34[1];
        l.m[i][2] = -flLIGHT[i].unk34[2];
        l.m[i][3] = 0.0f;
    }
    flmatMul33(&l, &l, &flMATRIX[33]);
    flvecNormalize(l.m[0]);
    flvecNormalize(l.m[1]);
    flvecNormalize(l.m[2]);
    flmatTranspose(&l);
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 4; j++) {
            ((FLAM_0002 *)p)->light[i][j] = l.m[i][j];
        }
    }
    for (i = 0; i < 3; i++) {
        ((FLAM_0002 *)p)->lcol[i][0] = flLIGHT[i].unk4[0];
        ((FLAM_0002 *)p)->lcol[i][1] = flLIGHT[i].unk4[1];
        ((FLAM_0002 *)p)->lcol[i][2] = flLIGHT[i].unk4[2];
        ((FLAM_0002 *)p)->lcol[i][3] = flLIGHT[i].unk4[3];
    }
    ((FLAM_0002 *)p)->amb[0] = obj->unk40->unk28 * (flLIGHT[0].unk24[0] + flLIGHT[1].unk24[0] + flLIGHT[2].unk24[0]);
    ((FLAM_0002 *)p)->amb[1] = obj->unk40->unk28 * (flLIGHT[0].unk24[1] + flLIGHT[1].unk24[1] + flLIGHT[2].unk24[1]);
    ((FLAM_0002 *)p)->amb[2] = obj->unk40->unk28 * (flLIGHT[0].unk24[2] + flLIGHT[1].unk24[2] + flLIGHT[2].unk24[2]);
    ((FLAM_0002 *)p)->amb[3] = 128.0f;
    flmatInit(&l);
    for (i = 0; i < 3; i++) {
        l.m[i][0] = flLIGHT[i].unk34[0];
        l.m[i][1] = flLIGHT[i].unk34[1];
        l.m[i][2] = flLIGHT[i].unk34[2];
        l.m[i][3] = 0.0f;
    }
    flmatMul33(&l, &l, &flMATRIX[33]);
    flvecNormalize(l.m[0]);
    flvecNormalize(l.m[1]);
    flvecNormalize(l.m[2]);
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 4; j++) {
            ((FLAM_0002 *)p)->sdir[i][j] = l.m[i][j];
        }
    }
    for (i = 0; i < 3; i++) {
        ((FLAM_0002 *)p)->scol[i][0] = flLIGHT[i].unk14[0];
        ((FLAM_0002 *)p)->scol[i][1] = flLIGHT[i].unk14[1];
        ((FLAM_0002 *)p)->scol[i][2] = flLIGHT[i].unk14[2];
        ((FLAM_0002 *)p)->scol[i][3] = flLIGHT[i].unk14[3];
    }
    flPS2VIF1CodeAddMscalf(((FLAM_0002 *)p)->mscal, prog);
    return p;
}

typedef struct {
    u32 tag[4];
    u32 vif[4];
    f32 col[4];
    FLMAT world;
    FLMAT viewproj;
    FLMAT clipproj;
    f32 light[3][4];
    f32 lcol[3][4];
    f32 amb[4];
    f32 sdir[3][4];
    f32 scol[3][4];
    u32 mscal[4];
} FLAM_0003;
void *flPS2AddMatrix_0003(FLAM_OBJ *obj, s32 prog);
void *flPS2AddMatrix_0003(FLAM_OBJ *obj, s32 prog);
void *flPS2AddMatrix_0003(FLAM_OBJ *obj, s32 prog) {
    FLMAT l;
    void *p;
    FLAM_0003 *q;
    u32 adr;
    s32 i;
    s32 j;

    adr = (u32)flPS2GetSystemBuffAdrs(obj->unk1C);
    p = (void *)flPS2GetSystemTmpBuff(0x1D0, 0x10);
    flPS2DmaAddNextTag(p, 0x1C, adr, 0, 0);
    q = (FLAM_0003 *)p;
    flPS2VIF1CodeAddUnpack(q->vif, 0x1A, 0);
    q->vif[0] = 0x13000000;
    q->col[0] = (f32)((flAmbient >> 16) & 0xFF) / 255.0f * obj->unk40->unk28;
    q->col[1] = (f32)((flAmbient >> 8) & 0xFF) / 255.0f * obj->unk40->unk28;
    q->col[2] = (f32)(flAmbient & 0xFF) / 255.0f * obj->unk40->unk28;
    q->col[3] = 0.5f * (f32)((flAmbient >> 24) & 0xFF);
    flmatMul(&q->world, &flMATRIX[0], &flMATRIX[33]);
    flmatMul(&q->viewproj, &q->world, &flPS2VIEWPROJ);
    flmatMul(&q->clipproj, &q->world, &flPS2CLIPPROJ);
    flmatInit(&l);
    for (i = 0; i < 3; i++) {
        l.m[i][0] = -flLIGHT[i].unk34[0];
        l.m[i][1] = -flLIGHT[i].unk34[1];
        l.m[i][2] = -flLIGHT[i].unk34[2];
        l.m[i][3] = 0.0f;
    }
    flmatMul33(&l, &l, &flMATRIX[33]);
    flvecNormalize(l.m[0]);
    flvecNormalize(l.m[1]);
    flvecNormalize(l.m[2]);
    flmatTranspose(&l);
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 4; j++) {
            q->light[i][j] = l.m[i][j];
        }
    }
    for (i = 0; i < 3; i++) {
        q->lcol[i][0] = flLIGHT[i].unk4[0];
        q->lcol[i][1] = flLIGHT[i].unk4[1];
        q->lcol[i][2] = flLIGHT[i].unk4[2];
        q->lcol[i][3] = flLIGHT[i].unk4[3];
    }
    q->amb[0] = obj->unk40->unk28 * (flLIGHT[0].unk24[0] + flLIGHT[1].unk24[0] + flLIGHT[2].unk24[0]);
    q->amb[1] = obj->unk40->unk28 * (flLIGHT[0].unk24[1] + flLIGHT[1].unk24[1] + flLIGHT[2].unk24[1]);
    q->amb[2] = obj->unk40->unk28 * (flLIGHT[0].unk24[2] + flLIGHT[1].unk24[2] + flLIGHT[2].unk24[2]);
    q->amb[3] = 128.0f;
    flmatInit(&l);
    for (i = 0; i < 3; i++) {
        l.m[i][0] = flLIGHT[i].unk34[0];
        l.m[i][1] = flLIGHT[i].unk34[1];
        l.m[i][2] = flLIGHT[i].unk34[2];
        l.m[i][3] = 0.0f;
    }
    flmatMul33(&l, &l, &flMATRIX[33]);
    flvecNormalize(l.m[0]);
    flvecNormalize(l.m[1]);
    flvecNormalize(l.m[2]);
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 4; j++) {
            ((FLAM_0003 *)p)->sdir[i][j] = l.m[i][j];
        }
    }
    for (i = 0; i < 3; i++) {
        ((FLAM_0003 *)p)->scol[i][0] = flLIGHT[i].unk14[0];
        ((FLAM_0003 *)p)->scol[i][1] = flLIGHT[i].unk14[1];
        ((FLAM_0003 *)p)->scol[i][2] = flLIGHT[i].unk14[2];
        ((FLAM_0003 *)p)->scol[i][3] = flLIGHT[i].unk14[3];
    }
    flPS2VIF1CodeAddMscalf(((FLAM_0003 *)p)->mscal, prog);
    return p;
}




typedef struct {
    u32 tag[4];
    u32 vif[4];
    f32 col[4];
    FLMAT viewproj;
    FLMAT clipproj;
    u32 mscal[4];
} FLAM_0005;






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

typedef struct {
    u32 tag[4];
    u32 vif[4];
    f32 col[4];
    FLMAT viewproj;
    FLMAT clipproj;
    f32 light[3][4];
    f32 lcol[3][4];
    f32 amb[4];
    f32 fog[4];
    u32 mscal[4];
} FLAM_0006;
extern f32 flFogStart;
extern f32 flFogEnd;
void *flPS2AddMatrix_0006(FLAM_OBJ *obj, s32 prog);
void *flPS2AddMatrix_0006(FLAM_OBJ *obj, s32 prog);
void *flPS2AddMatrix_0006(FLAM_OBJ *obj, s32 prog) {
    FLMAT m;
    FLMAT l;
    void *p;
    u32 adr;
    s32 i;
    s32 j;

    adr = (u32)flPS2GetSystemBuffAdrs(obj->unk1C);
    p = (void *)flPS2GetSystemTmpBuff(0x140, 0x10);
    flPS2DmaAddNextTag(p, 0x13, adr, 0, 0);
    flPS2VIF1CodeAddUnpack((u8 *)p + 0x10, 0x11, 0);
    ((FLAM_0006 *)p)->vif[0] = 0x13000000;
    ((FLAM_0006 *)p)->col[0] = (f32)((flAmbient >> 16) & 0xFF) / 255.0f * obj->unk40->unk28;
    ((FLAM_0006 *)p)->col[1] = (f32)((flAmbient >> 8) & 0xFF) / 255.0f * obj->unk40->unk28;
    ((FLAM_0006 *)p)->col[2] = (f32)(flAmbient & 0xFF) / 255.0f * obj->unk40->unk28;
    ((FLAM_0006 *)p)->col[3] = 0.5f * (f32)((flAmbient >> 24) & 0xFF);
    flmatMul(&m, &flMATRIX[0], &flMATRIX[33]);
    flmatMul(&((FLAM_0006 *)p)->viewproj, &m, &flPS2VIEWPROJ);
    flmatMul(&((FLAM_0006 *)p)->clipproj, &m, &flPS2CLIPPROJ);
    flmatInit(&l);
    for (i = 0; i < 3; i++) {
        l.m[i][0] = -flLIGHT[i].unk34[0];
        l.m[i][1] = -flLIGHT[i].unk34[1];
        l.m[i][2] = -flLIGHT[i].unk34[2];
        l.m[i][3] = 0.0f;
    }
    *(FLAM_QMAT *)&m = *(FLAM_QMAT *)&flMATRIX[0];
    m.m[3][0] = 0.0f;
    m.m[3][1] = 0.0f;
    m.m[3][2] = 0.0f;
    flmatTranspose(&m);
    flmatMul33(&l, &l, &m);
    flvecNormalize(l.m[0]);
    flvecNormalize(l.m[1]);
    flvecNormalize(l.m[2]);
    flmatTranspose(&l);
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 4; j++) {
            ((FLAM_0006 *)p)->light[i][j] = l.m[i][j];
        }
    }
    for (i = 0; i < 3; i++) {
        ((FLAM_0006 *)p)->lcol[i][0] = flLIGHT[i].unk4[0];
        ((FLAM_0006 *)p)->lcol[i][1] = flLIGHT[i].unk4[1];
        ((FLAM_0006 *)p)->lcol[i][2] = flLIGHT[i].unk4[2];
        ((FLAM_0006 *)p)->lcol[i][3] = flLIGHT[i].unk4[3];
    }
    ((FLAM_0006 *)p)->amb[0] = obj->unk40->unk28 * (flLIGHT[0].unk24[0] + flLIGHT[1].unk24[0] + flLIGHT[2].unk24[0]);
    ((FLAM_0006 *)p)->amb[1] = obj->unk40->unk28 * (flLIGHT[0].unk24[1] + flLIGHT[1].unk24[1] + flLIGHT[2].unk24[1]);
    ((FLAM_0006 *)p)->amb[2] = obj->unk40->unk28 * (flLIGHT[0].unk24[2] + flLIGHT[1].unk24[2] + flLIGHT[2].unk24[2]);
    ((FLAM_0006 *)p)->amb[3] = 128.0f;
    ((FLAM_0006 *)p)->fog[0] = flFogEnd;
    ((FLAM_0006 *)p)->fog[1] = 1.0f / (flFogEnd - flFogStart);
    ((FLAM_0006 *)p)->fog[2] = 0.0f;
    ((FLAM_0006 *)p)->fog[3] = 0.0f;
    flPS2VIF1CodeAddMscalf(((FLAM_0006 *)p)->mscal, prog);
    return p;
}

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

typedef struct {
    u32 tag[4];
    u32 vif[4];
    f32 col[4];
    FLMAT viewproj;
    FLMAT clipproj;
    f32 light[3][4];
    f32 lcol[3][4];
    f32 amb[4];
    f32 lm[2][4];
    f32 lv[4];
    u32 mscal[4];
} FLAM_0008;
void *flPS2AddMatrix_0008(FLAM_OBJ *obj, s32 prog);
void *flPS2AddMatrix_0008(FLAM_OBJ *obj, s32 prog);
void *flPS2AddMatrix_0008(FLAM_OBJ *obj, s32 prog) {
    FLMAT m;
    FLMAT l;
    void *p;
    u32 adr;
    s32 i;
    s32 j;

    adr = (u32)flPS2GetSystemBuffAdrs(obj->unk1C);
    p = (void *)flPS2GetSystemTmpBuff(0x160, 0x10);
    flPS2DmaAddNextTag(p, 0x15, adr, 0, 0);
    flPS2VIF1CodeAddUnpack((u8 *)p + 0x10, 0x13, 0);
    ((FLAM_0008 *)p)->vif[0] = 0x13000000;
    ((FLAM_0008 *)p)->col[0] = (f32)((flAmbient >> 16) & 0xFF) / 255.0f * obj->unk40->unk28;
    ((FLAM_0008 *)p)->col[1] = (f32)((flAmbient >> 8) & 0xFF) / 255.0f * obj->unk40->unk28;
    ((FLAM_0008 *)p)->col[2] = (f32)(flAmbient & 0xFF) / 255.0f * obj->unk40->unk28;
    ((FLAM_0008 *)p)->col[3] = 0.5f * (f32)((flAmbient >> 24) & 0xFF);
    flmatMul(&m, &flMATRIX[0], &flMATRIX[33]);
    flmatMul(&((FLAM_0008 *)p)->viewproj, &m, &flPS2VIEWPROJ);
    flmatMul(&((FLAM_0008 *)p)->clipproj, &m, &flPS2CLIPPROJ);
    flmatInit(&l);
    for (i = 0; i < 3; i++) {
        l.m[i][0] = -flLIGHT[i].unk34[0];
        l.m[i][1] = -flLIGHT[i].unk34[1];
        l.m[i][2] = -flLIGHT[i].unk34[2];
        l.m[i][3] = 0.0f;
    }
    *(FLAM_QMAT *)&m = *(FLAM_QMAT *)&flMATRIX[0];
    m.m[3][0] = 0.0f;
    m.m[3][1] = 0.0f;
    m.m[3][2] = 0.0f;
    flmatTranspose(&m);
    flmatMul33(&l, &l, &m);
    flvecNormalize(l.m[0]);
    flvecNormalize(l.m[1]);
    flvecNormalize(l.m[2]);
    flmatTranspose(&l);
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 4; j++) {
            ((FLAM_0008 *)p)->light[i][j] = l.m[i][j];
        }
    }
    for (i = 0; i < 3; i++) {
        ((FLAM_0008 *)p)->lcol[i][0] = flLIGHT[i].unk4[0];
        ((FLAM_0008 *)p)->lcol[i][1] = flLIGHT[i].unk4[1];
        ((FLAM_0008 *)p)->lcol[i][2] = flLIGHT[i].unk4[2];
        ((FLAM_0008 *)p)->lcol[i][3] = flLIGHT[i].unk4[3];
    }
    ((FLAM_0008 *)p)->amb[0] = obj->unk40->unk28 * (flLIGHT[0].unk24[0] + flLIGHT[1].unk24[0] + flLIGHT[2].unk24[0]);
    ((FLAM_0008 *)p)->amb[1] = obj->unk40->unk28 * (flLIGHT[0].unk24[1] + flLIGHT[1].unk24[1] + flLIGHT[2].unk24[1]);
    ((FLAM_0008 *)p)->amb[2] = obj->unk40->unk28 * (flLIGHT[0].unk24[2] + flLIGHT[1].unk24[2] + flLIGHT[2].unk24[2]);
    ((FLAM_0008 *)p)->amb[3] = 128.0f;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 4; j++) {
            ((FLAM_0008 *)p)->lm[i][j] = flMATRIX[1].m[i][j];
        }
    }
    for (j = 0; j < 4; j++) {
        ((FLAM_0008 *)p)->lv[j] = flMATRIX[1].m[3][j];
    }
    flPS2VIF1CodeAddMscalf(((FLAM_0008 *)p)->mscal, prog);
    return p;
}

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

typedef struct {
    u32 tag[4];
    u32 vif[4];
    f32 col[4];
    FLMAT viewproj;
    FLMAT clipproj;
    f32 light[3][4];
    f32 lcol[3][4];
    f32 amb[4];
    f32 lm[2][4];
    f32 lv[4];
    f32 fog[4];
    u32 mscal[4];
} FLAM_000A;
void *flPS2AddMatrix_000A(FLAM_OBJ *obj, s32 prog);
void *flPS2AddMatrix_000A(FLAM_OBJ *obj, s32 prog);
void *flPS2AddMatrix_000A(FLAM_OBJ *obj, s32 prog) {
    FLMAT m;
    FLMAT l;
    void *p;
    u32 adr;
    s32 i;
    s32 j;

    adr = (u32)flPS2GetSystemBuffAdrs(obj->unk1C);
    p = (void *)flPS2GetSystemTmpBuff(0x170, 0x10);
    flPS2DmaAddNextTag(p, 0x16, adr, 0, 0);
    flPS2VIF1CodeAddUnpack((u8 *)p + 0x10, 0x14, 0);
    ((FLAM_000A *)p)->vif[0] = 0x13000000;
    ((FLAM_000A *)p)->col[0] = (f32)((flAmbient >> 16) & 0xFF) / 255.0f * obj->unk40->unk28;
    ((FLAM_000A *)p)->col[1] = (f32)((flAmbient >> 8) & 0xFF) / 255.0f * obj->unk40->unk28;
    ((FLAM_000A *)p)->col[2] = (f32)(flAmbient & 0xFF) / 255.0f * obj->unk40->unk28;
    ((FLAM_000A *)p)->col[3] = 0.5f * (f32)((flAmbient >> 24) & 0xFF);
    flmatMul(&m, &flMATRIX[0], &flMATRIX[33]);
    flmatMul(&((FLAM_000A *)p)->viewproj, &m, &flPS2VIEWPROJ);
    flmatMul(&((FLAM_000A *)p)->clipproj, &m, &flPS2CLIPPROJ);
    flmatInit(&l);
    for (i = 0; i < 3; i++) {
        l.m[i][0] = -flLIGHT[i].unk34[0];
        l.m[i][1] = -flLIGHT[i].unk34[1];
        l.m[i][2] = -flLIGHT[i].unk34[2];
        l.m[i][3] = 0.0f;
    }
    *(FLAM_QMAT *)&m = *(FLAM_QMAT *)&flMATRIX[0];
    m.m[3][0] = 0.0f;
    m.m[3][1] = 0.0f;
    m.m[3][2] = 0.0f;
    flmatTranspose(&m);
    flmatMul33(&l, &l, &m);
    flvecNormalize(l.m[0]);
    flvecNormalize(l.m[1]);
    flvecNormalize(l.m[2]);
    flmatTranspose(&l);
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 4; j++) {
            ((FLAM_000A *)p)->light[i][j] = l.m[i][j];
        }
    }
    for (i = 0; i < 3; i++) {
        ((FLAM_000A *)p)->lcol[i][0] = flLIGHT[i].unk4[0];
        ((FLAM_000A *)p)->lcol[i][1] = flLIGHT[i].unk4[1];
        ((FLAM_000A *)p)->lcol[i][2] = flLIGHT[i].unk4[2];
        ((FLAM_000A *)p)->lcol[i][3] = flLIGHT[i].unk4[3];
    }
    ((FLAM_000A *)p)->amb[0] = obj->unk40->unk28 * (flLIGHT[0].unk24[0] + flLIGHT[1].unk24[0] + flLIGHT[2].unk24[0]);
    ((FLAM_000A *)p)->amb[1] = obj->unk40->unk28 * (flLIGHT[0].unk24[1] + flLIGHT[1].unk24[1] + flLIGHT[2].unk24[1]);
    ((FLAM_000A *)p)->amb[2] = obj->unk40->unk28 * (flLIGHT[0].unk24[2] + flLIGHT[1].unk24[2] + flLIGHT[2].unk24[2]);
    ((FLAM_000A *)p)->amb[3] = 128.0f;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 4; j++) {
            ((FLAM_000A *)p)->lm[i][j] = flMATRIX[1].m[i][j];
        }
    }
    for (j = 0; j < 4; j++) {
        ((FLAM_000A *)p)->lv[j] = flMATRIX[1].m[3][j];
    }
    ((FLAM_000A *)p)->fog[0] = flFogEnd;
    ((FLAM_000A *)p)->fog[1] = 1.0f / (flFogEnd - flFogStart);
    ((FLAM_000A *)p)->fog[2] = 0.0f;
    ((FLAM_000A *)p)->fog[3] = 0.0f;
    flPS2VIF1CodeAddMscalf(((FLAM_000A *)p)->mscal, prog);
    return p;
}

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

typedef struct {
    u32 tag[4];
    u32 vif[4];
    f32 col[4];
    FLMAT viewproj;
    FLMAT clipproj;
    f32 ldir[4];
    f32 lpos[4];
    f32 lcol[4];
    u8 padE0[0x20];
    FLMAT bone[32];
    u32 mscal[4];
} FLAM_000D;
void *flPS2AddMatrix_000D(FLAM_OBJ *obj, s32 prog);
void *flPS2AddMatrix_000D(FLAM_OBJ *obj, s32 prog) {
    u32 adr;
    s32 i;
    FLMAT *mat;
    FLMAT *dst;
    FLAM_000D *p;

    adr = (u32)flPS2GetSystemBuffAdrs(obj->unk1C);
    p = (FLAM_000D *)flPS2GetSystemTmpBuff(0x910, 0x10);
    flPS2DmaAddNextTag(p, 0x90, adr, 0, 0);
    flPS2VIF1CodeAddUnpack(p->vif, 0x8E, 0);
    p->vif[0] = 0x13000000;
    p->col[0] = (f32)((flAmbient >> 16) & 0xFF) / 255.0f * obj->unk40->unk28;
    p->col[1] = (f32)((flAmbient >> 8) & 0xFF) / 255.0f * obj->unk40->unk28;
    p->col[2] = (f32)(flAmbient & 0xFF) / 255.0f * obj->unk40->unk28;
    p->col[3] = 0.5f * (f32)((flAmbient >> 24) & 0xFF);
    flmatCopy(&p->viewproj, &flPS2VIEWPROJ);
    mat = flMATRIX;
    for (i = 0, dst = (FLMAT *)p; i < 32; i++, mat++, dst++) {
        if (flMATRIXFLAG & (1 << i)) {
            flmatMul(mat, mat, &flMATRIX[33]);
        }
        flmatCopy(&dst[4], mat);
    }
    p->clipproj = flPS2CLIPPROJ;
    p->ldir[0] = -flLIGHT[0].unk34[0];
    p->ldir[1] = -flLIGHT[0].unk34[1];
    p->ldir[2] = -flLIGHT[0].unk34[2];
    p->ldir[3] = 0.0f;
    p->lpos[0] = flLIGHT[0].unk4[0];
    p->lpos[1] = flLIGHT[0].unk4[1];
    p->lpos[2] = flLIGHT[0].unk4[2];
    p->lpos[3] = flLIGHT[0].unk4[3];
    p->lcol[0] = flLIGHT[0].unk24[0] * obj->unk40->unk28;
    p->lcol[1] = flLIGHT[0].unk24[1] * obj->unk40->unk28;
    p->lcol[2] = flLIGHT[0].unk24[2] * obj->unk40->unk28;
    p->lcol[3] = 128.0f;
    flPS2VIF1CodeAddMscalf(p->mscal, prog);
    return p;
}

typedef struct {
    u32 tag[4];
    u32 vif[4];
    f32 col[4];
    f32 fade[4];
    FLMAT viewproj;
    FLMAT clipproj;
    f32 light[3][4];
    f32 lcol[3][4];
    f32 amb[4];
    u32 mscal[4];
} FLAM_000E;
extern u32 flFadeColor;
void *flPS2AddMatrix_000E(FLAM_OBJ *obj, s32 prog);
void *flPS2AddMatrix_000E(FLAM_OBJ *obj, s32 prog);
void *flPS2AddMatrix_000E(FLAM_OBJ *obj, s32 prog) {
    FLMAT m;
    FLMAT l;
    void *p;
    u32 adr;
    s32 i;
    s32 j;

    adr = (u32)flPS2GetSystemBuffAdrs(obj->unk1C);
    p = (void *)flPS2GetSystemTmpBuff(0x140, 0x10);
    flPS2DmaAddNextTag(p, 0x13, adr, 0, 0);
    flPS2VIF1CodeAddUnpack((u8 *)p + 0x10, 0x11, 0);
    ((FLAM_000E *)p)->vif[0] = 0x13000000;
    ((FLAM_000E *)p)->col[0] = (f32)((flAmbient >> 16) & 0xFF) / 255.0f * obj->unk40->unk28;
    ((FLAM_000E *)p)->col[1] = (f32)((flAmbient >> 8) & 0xFF) / 255.0f * obj->unk40->unk28;
    ((FLAM_000E *)p)->col[2] = (f32)(flAmbient & 0xFF) / 255.0f * obj->unk40->unk28;
    ((FLAM_000E *)p)->col[3] = 0.5f * (f32)((flAmbient >> 24) & 0xFF);
    ((FLAM_000E *)p)->fade[0] = (f32)((flFadeColor >> 16) & 0xFF) / 255.0f;
    ((FLAM_000E *)p)->fade[1] = (f32)((flFadeColor >> 8) & 0xFF) / 255.0f;
    ((FLAM_000E *)p)->fade[2] = (f32)(flFadeColor & 0xFF) / 255.0f;
    ((FLAM_000E *)p)->fade[3] = (f32)((flFadeColor >> 24) & 0xFF) / 255.0f;
    flmatMul(&m, &flMATRIX[0], &flMATRIX[33]);
    flmatMul(&((FLAM_000E *)p)->viewproj, &m, &flPS2VIEWPROJ);
    flmatMul(&((FLAM_000E *)p)->clipproj, &m, &flPS2CLIPPROJ);
    flmatInit(&l);
    for (i = 0; i < 3; i++) {
        l.m[i][0] = -flLIGHT[i].unk34[0];
        l.m[i][1] = -flLIGHT[i].unk34[1];
        l.m[i][2] = -flLIGHT[i].unk34[2];
        l.m[i][3] = 0.0f;
    }
    *(FLAM_QMAT *)&m = *(FLAM_QMAT *)&flMATRIX[0];
    m.m[3][0] = 0.0f;
    m.m[3][1] = 0.0f;
    m.m[3][2] = 0.0f;
    flmatTranspose(&m);
    flmatMul33(&l, &l, &m);
    flvecNormalize(l.m[0]);
    flvecNormalize(l.m[1]);
    flvecNormalize(l.m[2]);
    flmatTranspose(&l);
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 4; j++) {
            ((FLAM_000E *)p)->light[i][j] = l.m[i][j];
        }
    }
    for (i = 0; i < 3; i++) {
        ((FLAM_000E *)p)->lcol[i][0] = flLIGHT[i].unk4[0];
        ((FLAM_000E *)p)->lcol[i][1] = flLIGHT[i].unk4[1];
        ((FLAM_000E *)p)->lcol[i][2] = flLIGHT[i].unk4[2];
        ((FLAM_000E *)p)->lcol[i][3] = flLIGHT[i].unk4[3];
    }
    ((FLAM_000E *)p)->amb[0] = obj->unk40->unk28 * (flLIGHT[0].unk24[0] + flLIGHT[1].unk24[0] + flLIGHT[2].unk24[0]);
    ((FLAM_000E *)p)->amb[1] = obj->unk40->unk28 * (flLIGHT[0].unk24[1] + flLIGHT[1].unk24[1] + flLIGHT[2].unk24[1]);
    ((FLAM_000E *)p)->amb[2] = obj->unk40->unk28 * (flLIGHT[0].unk24[2] + flLIGHT[1].unk24[2] + flLIGHT[2].unk24[2]);
    ((FLAM_000E *)p)->amb[3] = 128.0f;
    flPS2VIF1CodeAddMscalf(((FLAM_000E *)p)->mscal, prog);
    return p;
}

typedef struct {
    u32 tag[4];
    u32 vif[4];
    f32 col[4];
    f32 fade[4];
    FLMAT viewproj;
    FLMAT clipproj;
    u32 mscal[4];
} FLAM_000F;
extern u32 flFadeColor;
void *flPS2AddMatrix_000F(FLAM_OBJ *obj, s32 prog);
void *flPS2AddMatrix_000F(FLAM_OBJ *obj, s32 prog);
void *flPS2AddMatrix_000F(FLAM_OBJ *obj, s32 prog) {
    FLMAT m;
    FLAM_000F *p;
    u32 adr;

    adr = (u32)flPS2GetSystemBuffAdrs(obj->unk1C);
    p = (FLAM_000F *)flPS2GetSystemTmpBuff(0xD0, 0x10);
    flPS2DmaAddNextTag(p, 0xC, adr, 0, 0);
    flPS2VIF1CodeAddUnpack(p->vif, 0xA, 0);
    p->vif[0] = 0x13000000;
    p->col[0] = (f32)((flAmbient >> 16) & 0xFF) / 255.0f * obj->unk40->unk28;
    p->col[1] = (f32)((flAmbient >> 8) & 0xFF) / 255.0f * obj->unk40->unk28;
    p->col[2] = (f32)(flAmbient & 0xFF) / 255.0f * obj->unk40->unk28;
    p->col[3] = 0.5f * (f32)((flAmbient >> 24) & 0xFF);
    p->fade[0] = (f32)((flFadeColor >> 16) & 0xFF) / 255.0f;
    p->fade[1] = (f32)((flFadeColor >> 8) & 0xFF) / 255.0f;
    p->fade[2] = (f32)(flFadeColor & 0xFF) / 255.0f;
    p->fade[3] = (f32)((flFadeColor >> 24) & 0xFF) / 255.0f;
    flmatMul(&m, &flMATRIX[0], &flMATRIX[33]);
    flmatMul(&p->viewproj, &m, &flPS2VIEWPROJ);
    flmatMul(&p->clipproj, &m, &flPS2CLIPPROJ);
    flPS2VIF1CodeAddMscalf(p->mscal, prog);
    return p;
}

typedef struct {
    u32 tag[4];
    u32 vif[4];
    f32 col[4];
    f32 fade[4];
    FLMAT viewproj;
    FLMAT clipproj;
    f32 light[3][4];
    f32 lcol[3][4];
    f32 amb[4];
    f32 fog[4];
    u32 mscal[4];
} FLAM_0010;
void *flPS2AddMatrix_0010(FLAM_OBJ *obj, s32 prog);
void *flPS2AddMatrix_0010(FLAM_OBJ *obj, s32 prog);
void *flPS2AddMatrix_0010(FLAM_OBJ *obj, s32 prog) {
    FLMAT m;
    FLMAT l;
    void *p;
    u32 adr;
    s32 i;
    s32 j;

    adr = (u32)flPS2GetSystemBuffAdrs(obj->unk1C);
    p = (void *)flPS2GetSystemTmpBuff(0x150, 0x10);
    flPS2DmaAddNextTag(p, 0x14, adr, 0, 0);
    flPS2VIF1CodeAddUnpack((u8 *)p + 0x10, 0x12, 0);
    ((FLAM_0010 *)p)->vif[0] = 0x13000000;
    ((FLAM_0010 *)p)->col[0] = (f32)((flAmbient >> 16) & 0xFF) / 255.0f * obj->unk40->unk28;
    ((FLAM_0010 *)p)->col[1] = (f32)((flAmbient >> 8) & 0xFF) / 255.0f * obj->unk40->unk28;
    ((FLAM_0010 *)p)->col[2] = (f32)(flAmbient & 0xFF) / 255.0f * obj->unk40->unk28;
    ((FLAM_0010 *)p)->col[3] = 0.5f * (f32)((flAmbient >> 24) & 0xFF);
    ((FLAM_0010 *)p)->fade[0] = (f32)((flFadeColor >> 16) & 0xFF) / 255.0f;
    ((FLAM_0010 *)p)->fade[1] = (f32)((flFadeColor >> 8) & 0xFF) / 255.0f;
    ((FLAM_0010 *)p)->fade[2] = (f32)(flFadeColor & 0xFF) / 255.0f;
    ((FLAM_0010 *)p)->fade[3] = (f32)((flFadeColor >> 24) & 0xFF) / 255.0f;
    flmatMul(&m, &flMATRIX[0], &flMATRIX[33]);
    flmatMul(&((FLAM_0010 *)p)->viewproj, &m, &flPS2VIEWPROJ);
    flmatMul(&((FLAM_0010 *)p)->clipproj, &m, &flPS2CLIPPROJ);
    flmatInit(&l);
    for (i = 0; i < 3; i++) {
        l.m[i][0] = -flLIGHT[i].unk34[0];
        l.m[i][1] = -flLIGHT[i].unk34[1];
        l.m[i][2] = -flLIGHT[i].unk34[2];
        l.m[i][3] = 0.0f;
    }
    *(FLAM_QMAT *)&m = *(FLAM_QMAT *)&flMATRIX[0];
    m.m[3][0] = 0.0f;
    m.m[3][1] = 0.0f;
    m.m[3][2] = 0.0f;
    flmatTranspose(&m);
    flmatMul33(&l, &l, &m);
    flvecNormalize(l.m[0]);
    flvecNormalize(l.m[1]);
    flvecNormalize(l.m[2]);
    flmatTranspose(&l);
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 4; j++) {
            ((FLAM_0010 *)p)->light[i][j] = l.m[i][j];
        }
    }
    for (i = 0; i < 3; i++) {
        ((FLAM_0010 *)p)->lcol[i][0] = flLIGHT[i].unk4[0];
        ((FLAM_0010 *)p)->lcol[i][1] = flLIGHT[i].unk4[1];
        ((FLAM_0010 *)p)->lcol[i][2] = flLIGHT[i].unk4[2];
        ((FLAM_0010 *)p)->lcol[i][3] = flLIGHT[i].unk4[3];
    }
    ((FLAM_0010 *)p)->amb[0] = obj->unk40->unk28 * (flLIGHT[0].unk24[0] + flLIGHT[1].unk24[0] + flLIGHT[2].unk24[0]);
    ((FLAM_0010 *)p)->amb[1] = obj->unk40->unk28 * (flLIGHT[0].unk24[1] + flLIGHT[1].unk24[1] + flLIGHT[2].unk24[1]);
    ((FLAM_0010 *)p)->amb[2] = obj->unk40->unk28 * (flLIGHT[0].unk24[2] + flLIGHT[1].unk24[2] + flLIGHT[2].unk24[2]);
    ((FLAM_0010 *)p)->amb[3] = 128.0f;
    ((FLAM_0010 *)p)->fog[0] = flFogEnd;
    ((FLAM_0010 *)p)->fog[1] = 1.0f / (flFogEnd - flFogStart);
    ((FLAM_0010 *)p)->fog[2] = 0.0f;
    ((FLAM_0010 *)p)->fog[3] = 0.0f;
    flPS2VIF1CodeAddMscalf(((FLAM_0010 *)p)->mscal, prog);
    return p;
}

typedef struct {
    u32 tag[4];
    u32 vif[4];
    f32 col[4];
    f32 fade[4];
    FLMAT viewproj;
    FLMAT clipproj;
    f32 fog[4];
    u32 mscal[4];
} FLAM_0011;
void *flPS2AddMatrix_0011(FLAM_OBJ *obj, s32 prog);
void *flPS2AddMatrix_0011(FLAM_OBJ *obj, s32 prog);
void *flPS2AddMatrix_0011(FLAM_OBJ *obj, s32 prog) {
    FLMAT m;
    FLAM_0011 *p;
    u32 adr;

    adr = (u32)flPS2GetSystemBuffAdrs(obj->unk1C);
    p = (FLAM_0011 *)flPS2GetSystemTmpBuff(0xE0, 0x10);
    flPS2DmaAddNextTag(p, 0xD, adr, 0, 0);
    flPS2VIF1CodeAddUnpack(p->vif, 0xB, 0);
    p->vif[0] = 0x13000000;
    p->col[0] = (f32)((flAmbient >> 16) & 0xFF) / 255.0f * obj->unk40->unk28;
    p->col[1] = (f32)((flAmbient >> 8) & 0xFF) / 255.0f * obj->unk40->unk28;
    p->col[2] = (f32)(flAmbient & 0xFF) / 255.0f * obj->unk40->unk28;
    p->col[3] = 0.5f * (f32)((flAmbient >> 24) & 0xFF);
    p->fade[0] = (f32)((flFadeColor >> 16) & 0xFF) / 255.0f;
    p->fade[1] = (f32)((flFadeColor >> 8) & 0xFF) / 255.0f;
    p->fade[2] = (f32)(flFadeColor & 0xFF) / 255.0f;
    p->fade[3] = (f32)((flFadeColor >> 24) & 0xFF) / 255.0f;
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

typedef struct {
    u32 tag[4];
    u32 vif[4];
    f32 col[4];
    f32 fade[4];
    FLMAT viewproj;
    FLMAT clipproj;
    f32 light[3][4];
    f32 lcol[3][4];
    f32 amb[4];
    f32 lm[2][4];
    f32 lv[4];
    u32 mscal[4];
} FLAM_0012;
void *flPS2AddMatrix_0012(FLAM_OBJ *obj, s32 prog);
void *flPS2AddMatrix_0012(FLAM_OBJ *obj, s32 prog);
void *flPS2AddMatrix_0012(FLAM_OBJ *obj, s32 prog) {
    FLMAT m;
    FLMAT l;
    void *p;
    u32 adr;
    s32 i;
    s32 j;

    adr = (u32)flPS2GetSystemBuffAdrs(obj->unk1C);
    p = (void *)flPS2GetSystemTmpBuff(0x170, 0x10);
    flPS2DmaAddNextTag(p, 0x16, adr, 0, 0);
    flPS2VIF1CodeAddUnpack((u8 *)p + 0x10, 0x14, 0);
    ((FLAM_0012 *)p)->vif[0] = 0x13000000;
    ((FLAM_0012 *)p)->col[0] = (f32)((flAmbient >> 16) & 0xFF) / 255.0f * obj->unk40->unk28;
    ((FLAM_0012 *)p)->col[1] = (f32)((flAmbient >> 8) & 0xFF) / 255.0f * obj->unk40->unk28;
    ((FLAM_0012 *)p)->col[2] = (f32)(flAmbient & 0xFF) / 255.0f * obj->unk40->unk28;
    ((FLAM_0012 *)p)->col[3] = 0.5f * (f32)((flAmbient >> 24) & 0xFF);
    ((FLAM_0012 *)p)->fade[0] = (f32)((flFadeColor >> 16) & 0xFF) / 255.0f;
    ((FLAM_0012 *)p)->fade[1] = (f32)((flFadeColor >> 8) & 0xFF) / 255.0f;
    ((FLAM_0012 *)p)->fade[2] = (f32)(flFadeColor & 0xFF) / 255.0f;
    ((FLAM_0012 *)p)->fade[3] = (f32)((flFadeColor >> 24) & 0xFF) / 255.0f;
    flmatMul(&m, &flMATRIX[0], &flMATRIX[33]);
    flmatMul(&((FLAM_0012 *)p)->viewproj, &m, &flPS2VIEWPROJ);
    flmatMul(&((FLAM_0012 *)p)->clipproj, &m, &flPS2CLIPPROJ);
    flmatInit(&l);
    for (i = 0; i < 3; i++) {
        l.m[i][0] = -flLIGHT[i].unk34[0];
        l.m[i][1] = -flLIGHT[i].unk34[1];
        l.m[i][2] = -flLIGHT[i].unk34[2];
        l.m[i][3] = 0.0f;
    }
    *(FLAM_QMAT *)&m = *(FLAM_QMAT *)&flMATRIX[0];
    m.m[3][0] = 0.0f;
    m.m[3][1] = 0.0f;
    m.m[3][2] = 0.0f;
    flmatTranspose(&m);
    flmatMul33(&l, &l, &m);
    flvecNormalize(l.m[0]);
    flvecNormalize(l.m[1]);
    flvecNormalize(l.m[2]);
    flmatTranspose(&l);
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 4; j++) {
            ((FLAM_0012 *)p)->light[i][j] = l.m[i][j];
        }
    }
    for (i = 0; i < 3; i++) {
        ((FLAM_0012 *)p)->lcol[i][0] = flLIGHT[i].unk4[0];
        ((FLAM_0012 *)p)->lcol[i][1] = flLIGHT[i].unk4[1];
        ((FLAM_0012 *)p)->lcol[i][2] = flLIGHT[i].unk4[2];
        ((FLAM_0012 *)p)->lcol[i][3] = flLIGHT[i].unk4[3];
    }
    ((FLAM_0012 *)p)->amb[0] = obj->unk40->unk28 * (flLIGHT[0].unk24[0] + flLIGHT[1].unk24[0] + flLIGHT[2].unk24[0]);
    ((FLAM_0012 *)p)->amb[1] = obj->unk40->unk28 * (flLIGHT[0].unk24[1] + flLIGHT[1].unk24[1] + flLIGHT[2].unk24[1]);
    ((FLAM_0012 *)p)->amb[2] = obj->unk40->unk28 * (flLIGHT[0].unk24[2] + flLIGHT[1].unk24[2] + flLIGHT[2].unk24[2]);
    ((FLAM_0012 *)p)->amb[3] = 128.0f;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 4; j++) {
            ((FLAM_0012 *)p)->lm[i][j] = flMATRIX[1].m[i][j];
        }
    }
    for (j = 0; j < 4; j++) {
        ((FLAM_0012 *)p)->lv[j] = flMATRIX[1].m[3][j];
    }
    flPS2VIF1CodeAddMscalf(((FLAM_0012 *)p)->mscal, prog);
    return p;
}

typedef struct {
    u32 tag[4];
    u32 vif[4];
    f32 col[4];
    f32 fade[4];
    FLMAT viewproj;
    FLMAT clipproj;
    f32 lm[2][4];
    f32 lv[4];
    u32 mscal[4];
} FLAM_0013;
void *flPS2AddMatrix_0013(FLAM_OBJ *obj, s32 prog);
void *flPS2AddMatrix_0013(FLAM_OBJ *obj, s32 prog);
void *flPS2AddMatrix_0013(FLAM_OBJ *obj, s32 prog) {
    FLMAT m;
    FLAM_0013 *p;
    u32 adr;
    s32 i;
    s32 j;

    adr = (u32)flPS2GetSystemBuffAdrs(obj->unk1C);
    p = (FLAM_0013 *)flPS2GetSystemTmpBuff(0x100, 0x10);
    flPS2DmaAddNextTag(p, 0xF, adr, 0, 0);
    flPS2VIF1CodeAddUnpack(p->vif, 0xD, 0);
    p->vif[0] = 0x13000000;
    p->col[0] = (f32)((flAmbient >> 16) & 0xFF) / 255.0f * obj->unk40->unk28;
    p->col[1] = (f32)((flAmbient >> 8) & 0xFF) / 255.0f * obj->unk40->unk28;
    p->col[2] = (f32)(flAmbient & 0xFF) / 255.0f * obj->unk40->unk28;
    p->col[3] = 0.5f * (f32)((flAmbient >> 24) & 0xFF);
    p->fade[0] = (f32)((flFadeColor >> 16) & 0xFF) / 255.0f;
    p->fade[1] = (f32)((flFadeColor >> 8) & 0xFF) / 255.0f;
    p->fade[2] = (f32)(flFadeColor & 0xFF) / 255.0f;
    p->fade[3] = (f32)((flFadeColor >> 24) & 0xFF) / 255.0f;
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

typedef struct {
    u32 tag[4];
    u32 vif[4];
    f32 col[4];
    f32 fade[4];
    FLMAT viewproj;
    FLMAT clipproj;
    f32 light[3][4];
    f32 lcol[3][4];
    f32 amb[4];
    f32 lm[2][4];
    f32 lv[4];
    f32 fog[4];
    u32 mscal[4];
} FLAM_0014;
void *flPS2AddMatrix_0014(FLAM_OBJ *obj, s32 prog);
void *flPS2AddMatrix_0014(FLAM_OBJ *obj, s32 prog) {
    FLMAT m;
    FLMAT l;
    void *p;
    u32 adr;
    s32 i;
    s32 j;

    adr = (u32)flPS2GetSystemBuffAdrs(obj->unk1C);
    p = (void *)flPS2GetSystemTmpBuff(0x180, 0x10);
    flPS2DmaAddNextTag(p, 0x17, adr, 0, 0);
    flPS2VIF1CodeAddUnpack((u8 *)p + 0x10, 0x15, 0);
    ((FLAM_0014 *)p)->vif[0] = 0x13000000;
    ((FLAM_0014 *)p)->col[0] = (f32)((flAmbient >> 16) & 0xFF) / 255.0f * obj->unk40->unk28;
    ((FLAM_0014 *)p)->col[1] = (f32)((flAmbient >> 8) & 0xFF) / 255.0f * obj->unk40->unk28;
    ((FLAM_0014 *)p)->col[2] = (f32)(flAmbient & 0xFF) / 255.0f * obj->unk40->unk28;
    ((FLAM_0014 *)p)->col[3] = 0.5f * (f32)((flAmbient >> 24) & 0xFF);
    ((FLAM_0014 *)p)->fade[0] = (f32)((flFadeColor >> 16) & 0xFF) / 255.0f;
    ((FLAM_0014 *)p)->fade[1] = (f32)((flFadeColor >> 8) & 0xFF) / 255.0f;
    ((FLAM_0014 *)p)->fade[2] = (f32)(flFadeColor & 0xFF) / 255.0f;
    ((FLAM_0014 *)p)->fade[3] = (f32)((flFadeColor >> 24) & 0xFF) / 255.0f;
    flmatMul(&m, &flMATRIX[0], &flMATRIX[33]);
    flmatMul(&((FLAM_0014 *)p)->viewproj, &m, &flPS2VIEWPROJ);
    flmatMul(&((FLAM_0014 *)p)->clipproj, &m, &flPS2CLIPPROJ);
    flmatInit(&l);
    for (i = 0; i < 3; i++) {
        l.m[i][0] = -flLIGHT[i].unk34[0];
        l.m[i][1] = -flLIGHT[i].unk34[1];
        l.m[i][2] = -flLIGHT[i].unk34[2];
        l.m[i][3] = 0.0f;
    }
    *(FLAM_QMAT *)&m = *(FLAM_QMAT *)&flMATRIX[0];
    m.m[3][0] = 0.0f;
    m.m[3][1] = 0.0f;
    m.m[3][2] = 0.0f;
    flmatTranspose(&m);
    flmatMul33(&l, &l, &m);
    flvecNormalize(l.m[0]);
    flvecNormalize(l.m[1]);
    flvecNormalize(l.m[2]);
    flmatTranspose(&l);
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 4; j++) {
            ((FLAM_0014 *)p)->light[i][j] = l.m[i][j];
        }
    }
    for (i = 0; i < 3; i++) {
        ((FLAM_0014 *)p)->lcol[i][0] = flLIGHT[i].unk4[0];
        ((FLAM_0014 *)p)->lcol[i][1] = flLIGHT[i].unk4[1];
        ((FLAM_0014 *)p)->lcol[i][2] = flLIGHT[i].unk4[2];
        ((FLAM_0014 *)p)->lcol[i][3] = flLIGHT[i].unk4[3];
    }
    ((FLAM_0014 *)p)->amb[0] = obj->unk40->unk28 * (flLIGHT[0].unk24[0] + flLIGHT[1].unk24[0] + flLIGHT[2].unk24[0]);
    ((FLAM_0014 *)p)->amb[1] = obj->unk40->unk28 * (flLIGHT[0].unk24[1] + flLIGHT[1].unk24[1] + flLIGHT[2].unk24[1]);
    ((FLAM_0014 *)p)->amb[2] = obj->unk40->unk28 * (flLIGHT[0].unk24[2] + flLIGHT[1].unk24[2] + flLIGHT[2].unk24[2]);
    ((FLAM_0014 *)p)->amb[3] = 128.0f;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 4; j++) {
            ((FLAM_0014 *)p)->lm[i][j] = flMATRIX[1].m[i][j];
        }
    }
    for (j = 0; j < 4; j++) {
        ((FLAM_0014 *)p)->lv[j] = flMATRIX[1].m[3][j];
    }
    ((FLAM_0014 *)p)->fog[0] = flFogEnd;
    ((FLAM_0014 *)p)->fog[1] = 1.0f / (flFogEnd - flFogStart);
    ((FLAM_0014 *)p)->fog[2] = 0.0f;
    ((FLAM_0014 *)p)->fog[3] = 0.0f;
    flPS2VIF1CodeAddMscalf(((FLAM_0014 *)p)->mscal, prog);
    return p;
}

typedef struct {
    u32 tag[4];
    u32 vif[4];
    f32 col[4];
    f32 fade[4];
    FLMAT viewproj;
    FLMAT clipproj;
    f32 lm[2][4];
    f32 lv[4];
    f32 fog[4];
    u32 mscal[4];
} FLAM_0015;
void *flPS2AddMatrix_0015(FLAM_OBJ *obj, s32 prog);
void *flPS2AddMatrix_0015(FLAM_OBJ *obj, s32 prog);
void *flPS2AddMatrix_0015(FLAM_OBJ *obj, s32 prog) {
    FLMAT m;
    FLAM_0015 *p;
    u32 adr;
    s32 i;
    s32 j;

    adr = (u32)flPS2GetSystemBuffAdrs(obj->unk1C);
    p = (FLAM_0015 *)flPS2GetSystemTmpBuff(0x110, 0x10);
    flPS2DmaAddNextTag(p, 0x10, adr, 0, 0);
    flPS2VIF1CodeAddUnpack(p->vif, 0xE, 0);
    p->vif[0] = 0x13000000;
    p->col[0] = (f32)((flAmbient >> 16) & 0xFF) / 255.0f * obj->unk40->unk28;
    p->col[1] = (f32)((flAmbient >> 8) & 0xFF) / 255.0f * obj->unk40->unk28;
    p->col[2] = (f32)(flAmbient & 0xFF) / 255.0f * obj->unk40->unk28;
    p->col[3] = 0.5f * (f32)((flAmbient >> 24) & 0xFF);
    p->fade[0] = (f32)((flFadeColor >> 16) & 0xFF) / 255.0f;
    p->fade[1] = (f32)((flFadeColor >> 8) & 0xFF) / 255.0f;
    p->fade[2] = (f32)(flFadeColor & 0xFF) / 255.0f;
    p->fade[3] = (f32)((flFadeColor >> 24) & 0xFF) / 255.0f;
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
    f32 fade[4];
    FLMAT viewproj;
    FLMAT clipproj;
    f32 fog[4];
    FLMAT viewport;
    u32 mscal[4];
} FLAM_0016;
extern FLMAT flPS2VIEWPORT;
void *flPS2AddMatrix_0016(FLAM_OBJ *obj, s32 prog);
void *flPS2AddMatrix_0016(FLAM_OBJ *obj, s32 prog);
void *flPS2AddMatrix_0016(FLAM_OBJ *obj, s32 prog) {
    FLMAT m;
    FLAM_0016 *p;
    u32 adr;

    adr = (u32)flPS2GetSystemBuffAdrs(obj->unk1C);
    p = (FLAM_0016 *)flPS2GetSystemTmpBuff(0x120, 0x10);
    flPS2DmaAddNextTag(p, 0x11, adr, 0, 0);
    flPS2VIF1CodeAddUnpack(p->vif, 0xF, 0);
    p->vif[0] = 0x10000000;
    p->col[0] = (f32)((flAmbient >> 16) & 0xFF) / 255.0f * obj->unk40->unk28;
    p->col[1] = (f32)((flAmbient >> 8) & 0xFF) / 255.0f * obj->unk40->unk28;
    p->col[2] = (f32)(flAmbient & 0xFF) / 255.0f * obj->unk40->unk28;
    p->col[3] = 0.5f * (f32)((flAmbient >> 24) & 0xFF);
    p->fade[0] = (f32)((flFadeColor >> 16) & 0xFF) / 255.0f;
    p->fade[1] = (f32)((flFadeColor >> 8) & 0xFF) / 255.0f;
    p->fade[2] = (f32)(flFadeColor & 0xFF) / 255.0f;
    p->fade[3] = (f32)((flFadeColor >> 24) & 0xFF) / 255.0f;
    flmatMul(&m, &flMATRIX[0], &flMATRIX[33]);
    flmatMul(&p->viewproj, &m, &flPS2VIEWPROJ);
    flmatMul(&p->clipproj, &m, &flPS2CLIPPROJ);
    flmatCopy(&p->viewport, &flPS2VIEWPORT);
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
    f32 fade[4];
    FLMAT viewproj;
    FLMAT clipproj;
    f32 lm[2][4];
    f32 lv[4];
    f32 fog[4];
    FLMAT viewport;
    u32 mscal[4];
} FLAM_0017;
void *flPS2AddMatrix_0017(FLAM_OBJ *obj, s32 prog);
void *flPS2AddMatrix_0017(FLAM_OBJ *obj, s32 prog);
void *flPS2AddMatrix_0017(FLAM_OBJ *obj, s32 prog) {
    FLMAT m;
    FLAM_0017 *p;
    u32 adr;
    s32 i;
    s32 j;

    adr = (u32)flPS2GetSystemBuffAdrs(obj->unk1C);
    p = (FLAM_0017 *)flPS2GetSystemTmpBuff(0x150, 0x10);
    flPS2DmaAddNextTag(p, 0x14, adr, 0, 0);
    flPS2VIF1CodeAddUnpack(p->vif, 0x12, 0);
    p->vif[0] = 0x10000000;
    p->col[0] = (f32)((flAmbient >> 16) & 0xFF) / 255.0f * obj->unk40->unk28;
    p->col[1] = (f32)((flAmbient >> 8) & 0xFF) / 255.0f * obj->unk40->unk28;
    p->col[2] = (f32)(flAmbient & 0xFF) / 255.0f * obj->unk40->unk28;
    p->col[3] = 0.5f * (f32)((flAmbient >> 24) & 0xFF);
    p->fade[0] = (f32)((flFadeColor >> 16) & 0xFF) / 255.0f;
    p->fade[1] = (f32)((flFadeColor >> 8) & 0xFF) / 255.0f;
    p->fade[2] = (f32)(flFadeColor & 0xFF) / 255.0f;
    p->fade[3] = (f32)((flFadeColor >> 24) & 0xFF) / 255.0f;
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
    flmatCopy(&p->viewport, &flPS2VIEWPORT);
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
    FLMAT viewproj;
    FLMAT clipproj;
    f32 ldir[3][4];
    f32 lcol[3][4];
    f32 lamb[4];
    FLMAT viewport;
    u32 mscal[4];
} FLAM_0018;
void *flPS2AddMatrix_0018(FLAM_OBJ *obj, s32 prog);
void *flPS2AddMatrix_0018(FLAM_OBJ *obj, s32 prog);
void *flPS2AddMatrix_0018(FLAM_OBJ *obj, s32 prog) {
    FLMAT m;
    FLMAT l;
    void *p;
    u32 adr;
    s32 i;
    s32 j;

    adr = (u32)flPS2GetSystemBuffAdrs(obj->unk1C);
    p = (void *)flPS2GetSystemTmpBuff(0x170, 0x10);
    flPS2DmaAddNextTag(p, 0x16, adr, 0, 0);
    flPS2VIF1CodeAddUnpack((u8 *)p + 0x10, 0x14, 0);
    ((FLAM_0018 *)p)->vif[0] = 0x10000000;
    ((FLAM_0018 *)p)->col[0] = (f32)((flAmbient >> 16) & 0xFF) / 255.0f * obj->unk40->unk28;
    ((FLAM_0018 *)p)->col[1] = (f32)((flAmbient >> 8) & 0xFF) / 255.0f * obj->unk40->unk28;
    ((FLAM_0018 *)p)->col[2] = (f32)(flAmbient & 0xFF) / 255.0f * obj->unk40->unk28;
    ((FLAM_0018 *)p)->col[3] = 0.5f * (f32)((flAmbient >> 24) & 0xFF);
    flmatMul(&m, &flMATRIX[0], &flMATRIX[33]);
    flmatMul(&((FLAM_0018 *)p)->viewproj, &m, &flPS2VIEWPROJ);
    flmatMul(&((FLAM_0018 *)p)->clipproj, &m, &flPS2CLIPPROJ);
    flmatInit(&l);
    for (i = 0; i < 3; i++) {
        l.m[i][0] = -flLIGHT[i].unk34[0];
        l.m[i][1] = -flLIGHT[i].unk34[1];
        l.m[i][2] = -flLIGHT[i].unk34[2];
        l.m[i][3] = 0.0f;
    }
    *(FLAM_QMAT *)&m = *(FLAM_QMAT *)&flMATRIX[0];
    m.m[3][0] = 0.0f;
    m.m[3][1] = 0.0f;
    m.m[3][2] = 0.0f;
    flmatTranspose(&m);
    flmatMul33(&l, &l, &m);
    flvecNormalize(l.m[0]);
    flvecNormalize(l.m[1]);
    flvecNormalize(l.m[2]);
    flmatTranspose(&l);
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 4; j++) {
            ((FLAM_0018 *)p)->ldir[i][j] = l.m[i][j];
        }
    }
    for (i = 0; i < 3; i++) {
        ((FLAM_0018 *)p)->lcol[i][0] = flLIGHT[i].unk4[0];
        ((FLAM_0018 *)p)->lcol[i][1] = flLIGHT[i].unk4[1];
        ((FLAM_0018 *)p)->lcol[i][2] = flLIGHT[i].unk4[2];
        ((FLAM_0018 *)p)->lcol[i][3] = flLIGHT[i].unk4[3];
    }
    ((FLAM_0018 *)p)->lamb[0] = obj->unk40->unk28 * (flLIGHT[0].unk24[0] + flLIGHT[1].unk24[0] + flLIGHT[2].unk24[0]);
    ((FLAM_0018 *)p)->lamb[1] = obj->unk40->unk28 * (flLIGHT[0].unk24[1] + flLIGHT[1].unk24[1] + flLIGHT[2].unk24[1]);
    ((FLAM_0018 *)p)->lamb[2] = obj->unk40->unk28 * (flLIGHT[0].unk24[2] + flLIGHT[1].unk24[2] + flLIGHT[2].unk24[2]);
    ((FLAM_0018 *)p)->lamb[3] = 128.0f;
    flmatCopy(&((FLAM_0018 *)p)->viewport, &flPS2VIEWPORT);
    flPS2VIF1CodeAddMscalf(((FLAM_0018 *)p)->mscal, prog);
    return p;
}

typedef struct {
    u32 tag[4];
    u32 vif[4];
    f32 col[4];
    f32 fade[4];
    FLMAT viewproj;
    FLMAT clipproj;
    f32 light[3][4];
    f32 lcol[3][4];
    f32 amb[4];
    f32 lm[2][4];
    f32 lv[4];
    f32 fog[4];
    FLMAT viewport;
    u32 mscal[4];
} FLAM_0019;
void *flPS2AddMatrix_0019(FLAM_OBJ *obj, s32 prog);
void *flPS2AddMatrix_0019(FLAM_OBJ *obj, s32 prog) {
    FLMAT m;
    FLMAT l;
    void *p;
    u32 adr;
    s32 i;
    s32 j;

    adr = (u32)flPS2GetSystemBuffAdrs(obj->unk1C);
    p = (void *)flPS2GetSystemTmpBuff(0x1C0, 0x10);
    flPS2DmaAddNextTag(p, 0x1B, adr, 0, 0);
    flPS2VIF1CodeAddUnpack((u8 *)p + 0x10, 0x19, 0);
    ((FLAM_0019 *)p)->vif[0] = 0x10000000;
    ((FLAM_0019 *)p)->col[0] = (f32)((flAmbient >> 16) & 0xFF) / 255.0f * obj->unk40->unk28;
    ((FLAM_0019 *)p)->col[1] = (f32)((flAmbient >> 8) & 0xFF) / 255.0f * obj->unk40->unk28;
    ((FLAM_0019 *)p)->col[2] = (f32)(flAmbient & 0xFF) / 255.0f * obj->unk40->unk28;
    ((FLAM_0019 *)p)->col[3] = 0.5f * (f32)((flAmbient >> 24) & 0xFF);
    ((FLAM_0019 *)p)->fade[0] = (f32)((flFadeColor >> 16) & 0xFF) / 255.0f;
    ((FLAM_0019 *)p)->fade[1] = (f32)((flFadeColor >> 8) & 0xFF) / 255.0f;
    ((FLAM_0019 *)p)->fade[2] = (f32)(flFadeColor & 0xFF) / 255.0f;
    ((FLAM_0019 *)p)->fade[3] = (f32)((flFadeColor >> 24) & 0xFF) / 255.0f;
    flmatMul(&m, &flMATRIX[0], &flMATRIX[33]);
    flmatMul(&((FLAM_0019 *)p)->viewproj, &m, &flPS2VIEWPROJ);
    flmatMul(&((FLAM_0019 *)p)->clipproj, &m, &flPS2CLIPPROJ);
    flmatInit(&l);
    for (i = 0; i < 3; i++) {
        l.m[i][0] = -flLIGHT[i].unk34[0];
        l.m[i][1] = -flLIGHT[i].unk34[1];
        l.m[i][2] = -flLIGHT[i].unk34[2];
        l.m[i][3] = 0.0f;
    }
    *(FLAM_QMAT *)&m = *(FLAM_QMAT *)&flMATRIX[0];
    m.m[3][0] = 0.0f;
    m.m[3][1] = 0.0f;
    m.m[3][2] = 0.0f;
    flmatTranspose(&m);
    flmatMul33(&l, &l, &m);
    flvecNormalize(l.m[0]);
    flvecNormalize(l.m[1]);
    flvecNormalize(l.m[2]);
    flmatTranspose(&l);
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 4; j++) {
            ((FLAM_0019 *)p)->light[i][j] = l.m[i][j];
        }
    }
    for (i = 0; i < 3; i++) {
        ((FLAM_0019 *)p)->lcol[i][0] = flLIGHT[i].unk4[0];
        ((FLAM_0019 *)p)->lcol[i][1] = flLIGHT[i].unk4[1];
        ((FLAM_0019 *)p)->lcol[i][2] = flLIGHT[i].unk4[2];
        ((FLAM_0019 *)p)->lcol[i][3] = flLIGHT[i].unk4[3];
    }
    ((FLAM_0019 *)p)->amb[0] = obj->unk40->unk28 * (flLIGHT[0].unk24[0] + flLIGHT[1].unk24[0] + flLIGHT[2].unk24[0]);
    ((FLAM_0019 *)p)->amb[1] = obj->unk40->unk28 * (flLIGHT[0].unk24[1] + flLIGHT[1].unk24[1] + flLIGHT[2].unk24[1]);
    ((FLAM_0019 *)p)->amb[2] = obj->unk40->unk28 * (flLIGHT[0].unk24[2] + flLIGHT[1].unk24[2] + flLIGHT[2].unk24[2]);
    ((FLAM_0019 *)p)->amb[3] = 128.0f;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 4; j++) {
            ((FLAM_0019 *)p)->lm[i][j] = flMATRIX[1].m[i][j];
        }
    }
    for (j = 0; j < 4; j++) {
        ((FLAM_0019 *)p)->lv[j] = flMATRIX[1].m[3][j];
    }
    ((FLAM_0019 *)p)->fog[0] = flFogEnd;
    ((FLAM_0019 *)p)->fog[1] = 1.0f / (flFogEnd - flFogStart);
    ((FLAM_0019 *)p)->fog[2] = 0.0f;
    ((FLAM_0019 *)p)->fog[3] = 0.0f;
    flmatCopy(&((FLAM_0019 *)p)->viewport, &flPS2VIEWPORT);
    flPS2VIF1CodeAddMscalf(((FLAM_0019 *)p)->mscal, prog);
    return p;
}
