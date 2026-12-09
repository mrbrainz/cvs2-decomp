#include "common.h"
#include "plw.h"
#include "m2c.h"

typedef struct {
    u32 DX : 12;
    u32 DY : 11;
    u32 MAGH : 4;
    u32 MAGV : 2;
    u32 p0 : 3;
    u32 DW : 12;
    u32 DH : 11;
    u32 p1 : 9;
} FL_GS_DISPLAY;
typedef struct {
    u64 pmode;
    u64 smode2;
    u64 dispfb;
    FL_GS_DISPLAY display;
    u64 bgcolor;
} FL_GS_DISPENV;
typedef struct {
    s32 unk_000;
    s32 pad_004[11];
    f32 z_scale;
    s32 pad_034[7];
    FL_GS_DISPENV disp[2];
    s32 pad_0A0[187];
    s32 cx;
    s32 cy;
    s32 unk_394;
    s32 unk_398;
    s32 pad_39C[10];
    s32 unk_3C4;
    u32 unk_3C8;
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

u32 flPS2ConvColor(u32 color, s32 mode);
u32 flPS2ConvColor(u32 color, s32 mode);
u32 flPS2ConvColor(u32 color, s32 mode) {
    u8 col[4];
    s32 i;

    col[0] = color >> 16;
    col[1] = color >> 8;
    col[2] = color;
    col[3] = color >> 24;
    if (mode == 0) {
        for (i = 0; i < 4; i++) {
            if (col[i] == 0xFF) {
                col[i] = 0x80;
            } else if (col[i] != 0) {
                col[i] >>= 1;
                if (col[i] == 0) {
                    col[i] = 1;
                }
            }
        }
    } else {
        if (col[3] == 0xFF) {
            col[3] = 0x80;
        } else if (col[3] != 0) {
            col[3] >>= 1;
            if (col[3] == 0) {
                col[3] = 1;
            }
        }
    }
    return (col[3] << 24) | (col[0] << 16) | (col[1] << 8) | col[2];
}

typedef struct FLTEXWORK {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08[2];
    /* 0x10 */ s16 unk_10;
    /* 0x12 */ s16 unk_12;
    /* 0x14 */ s16 unk_14;
    /* 0x16 */ s16 unk_16;
    /* 0x18 */ s16 unk_18;
    /* 0x1A */ s16 unk_1A;
    /* 0x1C */ u32 unk_1C;
    /* 0x20 */ s32 unk_20[8];
} FLTEXWORK;
extern FLTEXWORK flTexture[];
extern FLTEXWORK flPalette[];
s32 flPS2Set_TEX0_CLAMP_Register(s32, s32, s32, s32);
s32 flPS2Set_TEX0_CLAMP_Register(s32 handle, s32 tex0, s32 clamp, s32 ope);
s32 flPS2Set_TEX0_CLAMP_Register(s32 handle, s32 tex0, s32 clamp, s32 ope) {
    FLTEXWORK *tex;
    FLTEXWORK *pal;
    s16 tbw;
    s16 tbp;
    u32 no;

    no = handle & 0xFFFF;
    tex = &flTexture[no - 1];
    if (no == 0) {
        return 0;
    }
    tbp = tex->unk_12;
    if (tbp == 0) {
        return 0;
    }
    tbw = tex->unk_18 / 64;
    if (tbw == 0) {
        tbw = 1;
    }
    if (tex->unk_04 & 4) {
        pal = &flPalette[((handle & 0xFFFF0000) >> 16) - 1];
        *(u64 *)tex0 = (u64)tbp | ((u64)tbw << 14) | ((u64)tex->unk_1C << 20) | ((u64)tex->unk_14 << 26) |
            ((u64)tex->unk_16 << 30) | ((u64)1 << 34) | ((u64)pal->unk_12 << 37) | ((u64)pal->unk_1C << 51) | ((u64)2 << 61);
    } else {
        *(u64 *)tex0 = (u64)tbp | ((u64)tbw << 14) | ((u64)tex->unk_1C << 20) | ((u64)tex->unk_14 << 26) |
            ((u64)tex->unk_16 << 30) | ((u64)1 << 34);
    }
    switch (ope & 0x60000) {
    case 0:
        *(u64 *)clamp = 0;
        break;
    case 0x20000:
    default:
        *(u64 *)clamp = 2 | (2 << 2) | ((u64)tex->unk_18 << 14) | ((u64)tex->unk_1A << 34);
        break;
    }
    return 1;
}

extern s32 flWidth;
void flPS2SetDispalyXY(s32 x, s32 y);
void flPS2SetDispalyXY(s32 x, s32 y);
void flPS2SetDispalyXY(s32 x, s32 y) {
#pragma divbyzerocheck on
    FL_GS_DISPENV *disp0;
    FL_GS_DISPENV *disp1;
    s32 mag;

    disp0 = &flPs2State.disp[0];
    disp1 = &flPs2State.disp[1];
    mag = disp0->display.DW + 1;
    mag /= flWidth;
    x = flPs2State.unk_394 + x * mag;
    y = (flPs2State.unk_398 + y) & ~1;
    disp0->display.DX = x;
    disp0->display.DY = y;
    disp1->display.DX = x;
    disp1->display.DY = y;
}
#pragma divbyzerocheck off

typedef struct {
    u8 pad[0x3C];
    s32 shader;
} FL_CLAY_SRC;
s32 flPS2CreateClay(FL_CLAY_SRC *arg0, s32 arg1);
void *flPS2GetSystemBuffAdrs(s32);
typedef struct FLPS2SHADER {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u32 unk_08;
    /* 0x0C */ u32 unk_0C;
    /* 0x10 */ s32 (*unk_10)();
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ u32 unk_20;
} FLPS2SHADER;
typedef struct FLPS2CLAY {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ FLPS2SHADER *unk_40;
    /* 0x44 */ s32 unk_44[3];
    /* 0x50 */ u8 unk_50[0x20];
    /* 0x70 */ s32 unk_70[0x20];
    /* 0xF0 */ s32 unk_F0[0x20];
} FLPS2CLAY;
typedef struct FLMLCLAY {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u16 *unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ void *unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
} FLMLCLAY;
extern FLPS2CLAY flPS2Clay[];
extern s32 flSystemRenderState;
s32 flPS2GetSystemMemoryHandle(s32, s32);
void flReleaseClayHandle(u32);
void flPS2MakeMaterialDmaData(s32 num, s32 type, u8 *dst, u8 *list);
void flPS2ClayMakeTextureList(FLPS2CLAY *clay, s32 arg1);
u32 flCreateClayHandle(FLMLCLAY *ml, u32 flag);
u32 flCreateClayHandle(FLMLCLAY *ml, u32 flag);
u32 flCreateClayHandle(FLMLCLAY *ml, u32 flag) {
    u32 i;
    FLPS2CLAY *clay;
    u8 *ptr;

    for (i = 0; i < 0x400; i++) {
        if (flPS2Clay[i].unk_04 == 0) {
            break;
        }
    }
    clay = &flPS2Clay[i];
    plMemset(clay, 0, 0x170);
    clay->unk_04 = ml->unk_00;
    clay->unk_08 = ml->unk_0C;
    clay->unk_00 = flag;
    if (!(flag & 4)) {
        clay->unk_10 = 0x30;
        clay->unk_10 += (ml->unk_1C + 0xF) & ~0xF;
        clay->unk_10 += (ml->unk_18 + 0xF) & ~0xF;
        clay->unk_14 = flPS2GetSystemMemoryHandle(clay->unk_10, 3);
        ptr = flPS2GetSystemBuffAdrs(clay->unk_14);
        flMemcpy(ptr, ml, 0x24);
        ptr += 0x30;
        flMemcpy(ptr, ml->unk_08, ml->unk_1C);
        ptr += (ml->unk_1C + 0xF) & ~0xF;
        flMemcpy(ptr, ml->unk_10, ml->unk_18);
    }
    clay->unk_0C = flSystemRenderState;
    if (flPS2CreateClay((FL_CLAY_SRC *)clay, (s32)ml) == 0) {
        flReleaseClayHandle(i + 1);
        return 0;
    }
    flPS2MakeMaterialDmaData(clay->unk_28, clay->unk_40->unk_14, flPS2GetSystemBuffAdrs(clay->unk_20), clay->unk_50);
    flPS2ClayMakeTextureList(clay, 0);
    return i + 1;
}

void flPS2SetShaderParam(void *);
void flPS2GetClaySize(s32 arg0, void *arg1, s32 arg2);
void flPS2ConvClayData(s32, void *);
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

typedef struct MDL_INPUT_DATA {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ s32 unk_04;
} MDL_INPUT_DATA;
extern MDL_INPUT_DATA mdl_input_data[];
extern u32 material_data_size[];
void flMemset(void *, s32, s32);
void flPS2GetClaySize(s32 arg0, void *arg1, s32 arg2) {
#pragma divbyzerocheck on
    s8 use[0x20];
    u32 total;
    u32 size;
    FLPS2SHADER *shader;
    FLPS2CLAY *clay;
    FLMLCLAY *ml;
    s32 i;
    s32 j;
    u32 vtx;
    u32 limit;
    s32 old;
    s32 mat;
    s32 count;
    s32 num;
    u16 *strip;
    s32 len;
    u32 unit;

    ml = (FLMLCLAY *)arg0;
    clay = arg1;
    shader = clay->unk_40;
    total = 0;
    size = 0;
    flMemset(use, 0, 0x20);
    num = ml->unk_04;
    strip = ml->unk_08;
    old = -1;
    size += 0x10;
    mat = 0;
    vtx = 0;
    count = 0;
    clay->unk_34 = 0;
    clay->unk_30 = 0;
    clay->unk_38 = 0;
    limit = shader->unk_20 + 0x20;
    for (i = 0; i < num; i++) {
        len = *strip;
        len &= 0x3FFF;
        clay->unk_34 += len;
        clay->unk_30 += len - 2;
        strip++;
        if (ml->unk_00 & 0x400000) {
            mat = *strip++;
        }
        if (ml->unk_00 & 0x100000) {
            strip += 2;
        }
        if (ml->unk_00 & 0x1000) {
            strip += len;
        }
        if (old != mat) {
            old = mat;
            clay->unk_38++;
            use[mat] = 1;
            if (count != 0) {
                size += vtx;
                total += size;
            }
            size = 0x10;
            total += 0x10;
            size += 0x20;
            vtx = 0x10;
            vtx += 0x10;
        }
        for (j = 0; j < len; j++) {
            unit = mdl_input_data[shader->unk_18].unk_00;
            if (vtx + unit >= shader->unk_20) {
                size += vtx;
                if (size + limit >= 0x100000) {
                    total += size;
                    size = 0x10;
                }
                vtx = 0x10;
                size += 0x20;
                vtx += 0x10;
            }
            count += unit / mdl_input_data[shader->unk_18].unk_00;
            vtx += unit;
        }
    }
    size += vtx;
    total += size;
    clay->unk_18 = total;
    clay->unk_28 = 0;
    for (i = 0; i < 0x20; i++) {
        if (use[i] != 0) {
            clay->unk_50[clay->unk_28++] = i;
        }
    }
    clay->unk_20 = flPS2GetSystemMemoryHandle(clay->unk_28 * material_data_size[shader->unk_14], 3);
    clay->unk_1C = flPS2GetSystemMemoryHandle(clay->unk_18, 3);
    clay->unk_24 = flPS2GetSystemMemoryHandle(clay->unk_38 * 4, 3);
}
#pragma divbyzerocheck off

INCLUDE_ASM("asm/nonmatchings/flps2setmaterialdata", flPS2ConvClayData);

void flPS2SetMaterialDmaData(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void flPS2SetMaterialDmaData(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    flMemcpy(arg1, arg2, arg0, arg3);
}

extern u32 material_data_size[];
void flPS2SetMaterialData(u8 *dst, s32 type, s32 no);
void flPS2MakeMaterialDmaData(s32 num, s32 type, u8 *dst, u8 *list) {
    s32 i;
    s32 size;

    size = material_data_size[type];
    for (i = 0; i < num; i++) {
        flPS2SetMaterialData(dst, type, list[i]);
        dst += size;
    }
}

void flPS2SetMaterialData_sub(s32 a0, s32 a1, s32 a2);
void flPS2SetMaterialData_sub_mult(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1);
typedef struct {
    s32 unk_00;
    f32 unk_04[4];
    f32 unk_14[4];
    f32 unk_24[4];
    u8 pad_34[0x10];
    s32 unk_44;
    s32 unk_48;
} FLMATERIAL;
typedef struct {
    u32 vif[4];
    u32 pad10[4];
    u64 giftag;
    u32 regs[2];
    u32 unk30[4];
    u32 unk40[4];
    f32 unk50[4];
    f32 unk60[4];
    u32 mscnt[4];
} FL_MTLDATA0;
typedef struct {
    u32 vif[4];
    u32 pad10[4];
    u64 giftag;
    u32 regs[2];
    u32 unk30[4];
    u32 unk40[4];
    f32 unk50[4];
    f32 unk60[4];
    f32 unk70[4];
    s32 unk80[4];
    u32 mscnt[4];
} FL_MTLDATA2;
typedef struct {
    u32 vif[4];
    u32 pad10[4];
    u64 giftag;
    u32 regs[2];
    u32 unk30[4];
    u32 unk40[4];
    u32 mscnt[4];
} FL_MTLDATA3;
typedef struct {
    u32 vif[4];
    u32 pad10[4];
    u64 giftag;
    u32 regs[2];
    u32 unk30[4];
    u32 unk40[4];
    u32 unk50[4];
    u32 mscnt[4];
} FL_MTLDATA4;
typedef struct {
    u32 vif[4];
    u32 pad10[4];
    u64 giftag;
    u32 regs[2];
    u32 unk30[4];
    u32 unk40[4];
    u32 unk50[4];
    u32 unk60[4];
    f32 unk70[4];
    u32 mscnt[4];
} FL_MTLDATA5;
extern FLMATERIAL flMATERIAL[];
extern s32 flTextureStage[2];
void *flPS2VIF1CodeAddUnpackr(void *, s32, s32);
void *flPS2VIF1CodeAddMscnt(void *);
void flPS2SetMaterialData(u8 *dst, s32 type, s32 no) {
    FLMATERIAL *mat;
    FL_MTLDATA0 *p0;
    FL_MTLDATA0 *p1;
    FL_MTLDATA2 *p2;
    FL_MTLDATA3 *p3;
    FL_MTLDATA4 *p4;
    FL_MTLDATA5 *p5;
    s32 a;
    s32 b;

    mat = &flMATERIAL[no];
    switch (type) {
    case 0:
        p0 = (FL_MTLDATA0 *)dst;
        flPS2VIF1CodeAddUnpackr(p0->vif, 6, 0);
        p0->pad10[0] = 0;
        p0->pad10[1] = 0;
        p0->pad10[2] = 0;
        p0->pad10[3] = 0;
        p0->giftag = ((u64)1 << 60) | 0x8002;
        p0->regs[0] = 0xE;
        p0->regs[1] = 0;
        flPS2SetMaterialData_sub(mat->unk_44, (s32)p0->unk40, (s32)p0->unk30);
        p0->unk50[0] = mat->unk_04[0];
        p0->unk50[1] = mat->unk_04[1];
        p0->unk50[2] = mat->unk_04[2];
        p0->unk50[3] = 128.0f * mat->unk_04[3];
        p0->unk60[0] = mat->unk_24[0];
        p0->unk60[1] = mat->unk_24[1];
        p0->unk60[2] = mat->unk_24[2];
        p0->unk60[3] = mat->unk_24[3];
        flPS2VIF1CodeAddMscnt(p0->mscnt);
        break;
    case 1:
        p1 = (FL_MTLDATA0 *)dst;
        flPS2VIF1CodeAddUnpackr(p1->vif, 6, 0);
        p1->pad10[0] = 0;
        p1->pad10[1] = 0;
        p1->pad10[2] = 0;
        p1->pad10[3] = 0;
        p1->giftag = ((u64)1 << 60) | 0x8002;
        p1->regs[0] = 0xE;
        p1->regs[1] = 0;
        flPS2SetMaterialData_sub(0, (s32)p1->unk40, (s32)p1->unk30);
        p1->unk50[0] = mat->unk_04[0];
        p1->unk50[1] = mat->unk_04[1];
        p1->unk50[2] = mat->unk_04[2];
        p1->unk50[3] = 128.0f * mat->unk_04[3];
        p1->unk60[0] = mat->unk_24[0];
        p1->unk60[1] = mat->unk_24[1];
        p1->unk60[2] = mat->unk_24[2];
        p1->unk60[3] = mat->unk_24[3];
        flPS2VIF1CodeAddMscnt(p1->mscnt);
        break;
    case 2:
        p2 = (FL_MTLDATA2 *)dst;
        flPS2VIF1CodeAddUnpackr(p2->vif, 8, 0);
        p2->pad10[0] = 0;
        p2->pad10[1] = 0;
        p2->pad10[2] = 0;
        p2->pad10[3] = 0;
        p2->giftag = ((u64)1 << 60) | 0x8002;
        p2->regs[0] = 0xE;
        p2->regs[1] = 0;
        flPS2SetMaterialData_sub(mat->unk_44, (s32)p2->unk40, (s32)p2->unk30);
        p2->unk50[0] = mat->unk_04[0];
        p2->unk50[1] = mat->unk_04[1];
        p2->unk50[2] = mat->unk_04[2];
        p2->unk50[3] = 128.0f * mat->unk_04[3];
        p2->unk60[0] = mat->unk_24[0];
        p2->unk60[1] = mat->unk_24[1];
        p2->unk60[2] = mat->unk_24[2];
        p2->unk60[3] = mat->unk_24[3];
        p2->unk70[0] = mat->unk_14[0];
        p2->unk70[1] = mat->unk_14[1];
        p2->unk70[2] = mat->unk_14[2];
        p2->unk70[3] = mat->unk_14[3];
        switch (mat->unk_48) {
        case 0:
        case 1:
        case 2:
            a = 1;
            b = 1;
            break;
        case 4:
            a = 2;
            b = 1;
            break;
        case 8:
            a = 3;
            b = 1;
            break;
        case 16:
            a = 4;
            b = 1;
            break;
        case 32:
            a = 5;
            b = 1;
            break;
        case 64:
            a = 6;
            b = 1;
            break;
        case 128:
            a = 7;
            b = 1;
            break;
        case 256:
            a = 8;
            b = 1;
            break;
        default:
            a = mat->unk_48 - 1;
            b = 0;
            break;
        }
        p2->unk80[0] = a;
        p2->unk80[1] = b;
        p2->unk80[2] = 0;
        p2->unk80[3] = 0;
        flPS2VIF1CodeAddMscnt(p2->mscnt);
        break;
    case 3:
        p3 = (FL_MTLDATA3 *)dst;
        flPS2VIF1CodeAddUnpackr(p3->vif, 4, 0);
        p3->pad10[0] = 0;
        p3->pad10[1] = 0;
        p3->pad10[2] = 0;
        p3->pad10[3] = 0;
        p3->giftag = ((u64)1 << 60) | 0x8002;
        p3->regs[0] = 0xE;
        p3->regs[1] = 0;
        flPS2SetMaterialData_sub(mat->unk_44, (s32)p3->unk40, (s32)p3->unk30);
        flPS2VIF1CodeAddMscnt(p3->mscnt);
        break;
    case 4:
        p4 = (FL_MTLDATA4 *)dst;
        flPS2VIF1CodeAddUnpackr(p4->vif, 5, 0);
        p4->pad10[0] = 0;
        p4->pad10[1] = 0;
        p4->pad10[2] = 0;
        p4->pad10[3] = 0;
        p4->giftag = ((u64)1 << 60) | 0x8002;
        p4->regs[0] = 0xE;
        p4->regs[1] = 0;
        flPS2SetMaterialData_sub(0, (s32)p4->unk40, (s32)p4->unk30);
        p4->unk50[0] = 0;
        p4->unk50[1] = 0;
        p4->unk50[2] = 0;
        p4->unk50[3] = 0;
        flPS2VIF1CodeAddMscnt(p4->mscnt);
        break;
    case 5:
        p5 = (FL_MTLDATA5 *)dst;
        flPS2VIF1CodeAddUnpackr(p5->vif, 7, 0);
        p5->pad10[0] = 0;
        p5->pad10[1] = 0;
        p5->pad10[2] = 0;
        p5->pad10[3] = 0;
        p5->giftag = ((u64)1 << 60) | 0x8004;
        p5->regs[0] = 0xE;
        p5->regs[1] = 0;
        flPS2SetMaterialData_sub_mult(mat->unk_44, (s32)p5->unk40, (s32)p5->unk30, flTextureStage[1], (s32)p5->unk60, (s32)p5->unk50);
        p5->unk70[0] = mat->unk_04[0];
        p5->unk70[1] = mat->unk_04[1];
        p5->unk70[2] = mat->unk_04[2];
        p5->unk70[3] = 128.0f * mat->unk_04[3];
        flPS2VIF1CodeAddMscnt(p5->mscnt);
        break;
    }
}

extern s32 flTextureStage[2];
void flPS2RetouchMaterialTexData(s32 num, s32 type, s32 dst, s32 *tex);
void flPS2RetouchMaterialTexData(s32 num, s32 type, s32 dst, s32 *tex);
void flPS2RetouchMaterialTexData(s32 num, s32 type, s32 dst, s32 *tex) {
    s32 i;
    s32 size;

    size = material_data_size[type];
    switch (type) {
    case 0:
        for (i = 0; i < num; i++) {
            flPS2SetMaterialData_sub(*tex, dst + 0x40, dst + 0x30);
            dst += size;
            tex++;
        }
        break;
    case 1:
        break;
    case 2:
        for (i = 0; i < num; i++) {
            flPS2SetMaterialData_sub(*tex, dst + 0x40, dst + 0x30);
            dst += size;
            tex++;
        }
        break;
    case 3:
        for (i = 0; i < num; i++) {
            flPS2SetMaterialData_sub(*tex, dst + 0x40, dst + 0x30);
            dst += size;
            tex++;
        }
        break;
    case 4:
        break;
    case 5:
        for (i = 0; i < num; i++) {
            flPS2SetMaterialData_sub_mult(*tex, dst + 0x40, dst + 0x30, flTextureStage[1], dst + 0x60, dst + 0x50);
            dst += size;
            tex++;
        }
        break;
    }
}

extern s32 a0;
s32 flPS2Set_TEX0_CLAMP_Register(s32 handle, s32 tex0, s32 clamp, s32 ope);
extern s32 flSystemRenderOperation;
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

void flPS2SetMaterialData_sub_mult(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1) {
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
    if (a3 != 0) {
        flPS2Set_TEX0_CLAMP_Register(a3, t0, t1, flSystemRenderOperation);
        M2C_FIELD(a2, s64 *, 8) = 9;
        M2C_FIELD(a1, s64 *, 8) = 7;
    } else {
        M2C_FIELD(t1, s64 *, 0) = 0;
        M2C_FIELD(t1, s64 *, 8) = 9;
        M2C_FIELD(t0, s64 *, 0) = 0;
        M2C_FIELD(t0, s64 *, 8) = 7;
    }
}

INCLUDE_ASM("asm/nonmatchings/flps2setmaterialdata", flPS2ClayMakeTextureList);

void flPS2ClayRetouchMaterialTag_sub(FLPS2CLAY *clay);
void flPS2ClayRetouchMaterialTag(void);
void flPS2ClayRetouchMaterialTag(void);
void flPS2ClayRetouchMaterialTag(void) {
    s32 i;
    FLPS2CLAY *clay;

    clay = flPS2Clay;
    for (i = 0; i < 0x400; i++, clay++) {
        if (clay->unk_04 != 0) {
            flPS2ClayRetouchMaterialTag_sub(clay);
        }
    }
}

extern u32 material_data_size[];
void *flPS2DmaAddRefTag(void *tag, s32 qwc, u32 adr, s32 irq, s32 arg4);
void flPS2ClayRetouchMaterialTag_sub(FLPS2CLAY *clay) {
    u32 *tag;
    u32 *next;
    s32 *list;
    s32 no;
    u32 adr;
    u32 size;

    next = flPS2GetSystemBuffAdrs(clay->unk_1C);
    list = flPS2GetSystemBuffAdrs(clay->unk_24);
    for (;;) {
        tag = next;
        next += 4;
        switch (*tag & 0x70000000) {
        case 0x30000000:
            no = *list++;
            adr = (u32)flPS2GetSystemBuffAdrs(clay->unk_20);
            size = material_data_size[clay->unk_40->unk_14];
            adr += no * size;
            flPS2DmaAddRefTag(tag, size >> 4, adr, 0, 0);
            continue;
        case 0x70000000:
            return;
        }
            next += (*tag & 0xFFFF) * 4;
    }
}

extern u32 material_data_size[];
extern u8 flPs2VIF1Control[];
extern s32 flMATRIXFLAG;
void flPS2DmaTerminate(void);
void flPS2ReleaseSystemMemory(s32);
void flCompact(void);
u32 flPS2GetSystemTmpBuff(s32, s32);
void flPS2DmaAddQueue(u32, void *);
void flReloadTexture(s32, s32 *);
void flPS2RetouchMaterialTexData(s32 num, s32 type, s32 dst, s32 *tex);
s32 flExecuteClay(u32 handle);
s32 flExecuteClay(u32 handle);
s32 flExecuteClay(u32 handle) {
    FLPS2CLAY *clay;
    FLMLCLAY ml;
    s32 *work;
    u32 mat;
    s32 vu;

    clay = &flPS2Clay[handle - 1];
    if (!(clay->unk_00 & 4)) {
        if (clay->unk_0C != flSystemRenderState) {
            flPS2DmaTerminate();
            clay->unk_0C = flSystemRenderState;
            if (clay->unk_1C != 0) {
                flPS2ReleaseSystemMemory(clay->unk_1C);
            }
            if (clay->unk_20 != 0) {
                flPS2ReleaseSystemMemory(clay->unk_20);
            }
            if (clay->unk_24 != 0) {
                flPS2ReleaseSystemMemory(clay->unk_24);
            }
            flPS2GetMLCLAY((MLCLAY_IN *)clay, (MLCLAY_OUT *)&ml);
            if (flPS2CreateClay((FL_CLAY_SRC *)clay, (s32)&ml) == 0) {
                return 0;
            }
            flCompact();
            mat = flPS2GetSystemTmpBuff(clay->unk_28 * material_data_size[clay->unk_40->unk_14], 0x10);
            flPS2MakeMaterialDmaData(clay->unk_28, clay->unk_40->unk_14, (u8 *)mat, clay->unk_50);
            flPS2ClayMakeTextureList(clay, 0);
        } else if (clay->unk_00 & 2) {
            mat = (u32)flPS2GetSystemBuffAdrs(clay->unk_20);
        } else {
            mat = flPS2GetSystemTmpBuff(clay->unk_28 * material_data_size[clay->unk_40->unk_14], 0x10);
            flPS2MakeMaterialDmaData(clay->unk_28, clay->unk_40->unk_14, (u8 *)mat, clay->unk_50);
            flPS2ClayMakeTextureList(clay, 0);
        }
    } else if (clay->unk_00 & 2) {
        mat = (u32)flPS2GetSystemBuffAdrs(clay->unk_20);
    } else {
        mat = flPS2GetSystemTmpBuff(clay->unk_28 * material_data_size[clay->unk_40->unk_14], 0x10);
        flPS2MakeMaterialDmaData(clay->unk_28, clay->unk_40->unk_14, (u8 *)mat, clay->unk_50);
        flPS2ClayMakeTextureList(clay, 0);
    }
    if (clay->unk_2C != 0) {
        flReloadTexture(clay->unk_2C, clay->unk_F0);
        flPS2RetouchMaterialTexData(clay->unk_28, clay->unk_40->unk_14, mat, clay->unk_70);
    }
    flPs2State.unk_3C8 = (clay->unk_40->unk_0C - clay->unk_40->unk_08) >> 3;
    vu = clay->unk_40->unk_10(clay, (clay->unk_40->unk_04 - clay->unk_40->unk_08) >> 3);
    flMATRIXFLAG = 0;
    if (flPs2State.unk_3C4 != clay->unk_3C) {
        flPs2State.unk_3C4 = clay->unk_3C;
        flPS2DmaAddQueue(clay->unk_40->unk_00 & 0x0FFFFFFF, flPs2VIF1Control);
    }
    work = (s32 *)flPS2GetSystemTmpBuff(0x10, 0x10);
    work[1] = 0;
    work[2] = 0;
    work[3] = 0;
    work[0] = vu;
    if (mat != 0) {
        work[1] = (s32)flPS2GetSystemBuffAdrs(clay->unk_20);
        work[2] = clay->unk_28 * material_data_size[clay->unk_40->unk_14];
        work[3] = mat;
    }
    flPS2DmaAddQueue(((u32)work & 0x0FFFFFFF) | 0x20000000, flPs2VIF1Control);
    return 1;
}
