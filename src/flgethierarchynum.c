#include "common.h"
#include "plw.h"
#include "m2c.h"

s32 flGetHierarchyNum(s32 arg0);
s32 flGetHierarchyNum(s32 arg0) {
    s32 temp_v0;

    temp_v0 = flPS2GetSystemBuffAdrs(arg0);
    if (temp_v0 != 0) {
        return (s32) M2C_FIELD(temp_v0, s16 *, 2);
    }
    return 0;
}

extern u8 flPs2VIF1Control[];
u32 flPS2GetSystemTmpBuff(s32, s32);
void flPS2DmaAddQueue(u32, void *);
s32 flpsAddQueue(u32 *data);
s32 flpsAddQueue(u32 *data) {
    u32 size;
    u32 qwc;
    u32 buf;
    u32 *dst;
    u32 i;

    qwc = (data[0] & 0x7FFF) + 1;
    size = qwc * 16;
    buf = flPS2GetSystemTmpBuff(size, 0x10);
    data[0] |= 0x80000000;
    data[2] = 0x13000000;
    data[3] = (qwc - 1) | 0x51000000;
    i = 0;
    dst = (u32 *)buf;
    goto check;
copy:
    i++;
    *dst++ = *data++;
check:
    if (i < size) {
        goto copy;
    }
    flPS2DmaAddQueue((buf & 0x0FFFFFFF) | 0x30000000, flPs2VIF1Control);
    return 1;
}

typedef struct {
    s32 unk_000;
    s32 pad_004[11];
    f32 z_scale;
    s32 pad_034[212];
    s32 unk_384;
    s32 unk_388;
    s32 cx;
    s32 cy;
} FLPS2STATE_PRIM;
typedef struct {
    s32 unk_00[4];
    s16 unk_10;
    s16 unk_12;
    s32 unk_14[11];
} FLTEXTURE_PRIM;
extern FLPS2STATE_PRIM flPs2State;
extern s32 flCTH;
extern s32 flSystemRenderOperation;
u32 flPS2ConvColor(u32, s32);
f32 flPS2ConvScreenFX(f32);
f32 flPS2ConvScreenFY(f32);
f32 flPS2ConvScreenFZ(f32);
s32 flPS2Set_TEX0_CLAMP_Register(s32, void *, void *, s32);
s32 flpsAddQueue(u32 *data);
extern FLTEXTURE_PRIM flTexture[];
extern u64 DrawTri3DTF_data__187[14];
extern char anon_200[];
void flLogOut(char *, ...);
s32 flps0600(f32 *prim);
s32 flps0600(f32 *prim) {
    u64 *p;
    u32 col;
    f32 x;
    f32 y;
    f32 z;
    f32 s;
    f32 t;
    FLTEXTURE_PRIM *tex;

    tex = &flTexture[(flCTH & 0xFFFF) - 1];
    if (tex->unk_12 == 0) {
        flLogOut(anon_200);
        return 0;
    }
    if (flPS2Set_TEX0_CLAMP_Register(flCTH, &DrawTri3DTF_data__187[5], &DrawTri3DTF_data__187[6], flSystemRenderOperation) == 0) {
        return 0;
    }
    p = &DrawTri3DTF_data__187[7];
    col = flPS2ConvColor(((u32 *)prim)[12], 0);
    p[0] = ((col >> 16) & 0xFF) | ((u64)((col >> 8) & 0xFF) << 8) | ((u64)(col & 0xFF) << 16) | ((u64)((col >> 24) & 0xFF) << 24) | ((u64)((u32 *)prim)[3] << 32);
    s = prim[13] * prim[3];
    t = prim[14] * prim[3];
    p[1] = *(u32 *)&s | ((u64)*(u32 *)&t << 32);
    x = flPS2ConvScreenFX(prim[0]);
    y = flPS2ConvScreenFY(prim[1]);
    z = flPS2ConvScreenFZ(prim[2]);
    p[2] = ((s32)(flPs2State.unk_384 + x) << 4) | ((u64)((s32)(flPs2State.unk_388 + y) << 4) << 16) | ((u64)(u32)z << 32);
    s = prim[15] * prim[7];
    t = prim[16] * prim[7];
    p[3] = *(u32 *)&s | ((u64)*(u32 *)&t << 32);
    x = flPS2ConvScreenFX(prim[4]);
    y = flPS2ConvScreenFY(prim[5]);
    z = flPS2ConvScreenFZ(prim[6]);
    p[4] = ((s32)(flPs2State.unk_384 + x) << 4) | ((u64)((s32)(flPs2State.unk_388 + y) << 4) << 16) | ((u64)(u32)z << 32);
    s = prim[17] * prim[11];
    t = prim[18] * prim[11];
    p[5] = *(u32 *)&s | ((u64)*(u32 *)&t << 32);
    x = flPS2ConvScreenFX(prim[8]);
    y = flPS2ConvScreenFY(prim[9]);
    z = flPS2ConvScreenFZ(prim[10]);
    p[6] = ((s32)(flPs2State.unk_384 + x) << 4) | ((u64)((s32)(flPs2State.unk_388 + y) << 4) << 16) | ((u64)(u32)z << 32);
    flpsAddQueue((u32 *)DrawTri3DTF_data__187);
    return 1;
}

extern u64 DrawSpr3DF_data__272[8];
s32 flps0D00(f32 *prim);
s32 flps0D00(f32 *prim) {
    u64 *p;
    u32 col;
    f32 x;
    f32 y;
    f32 z;

    p = &DrawSpr3DF_data__272[5];
    col = flPS2ConvColor(((u32 *)prim)[8], 1);
    p[0] = ((col >> 16) & 0xFF) | ((u64)((col >> 8) & 0xFF) << 8) | ((u64)(col & 0xFF) << 16) | ((u64)((col >> 24) & 0xFF) << 24) | ((u64)((u32 *)prim)[3] << 32);
    x = flPS2ConvScreenFX(prim[0]);
    y = flPS2ConvScreenFY(prim[1]);
    z = flPS2ConvScreenFZ(prim[2]);
    p[1] = ((s32)(flPs2State.unk_384 + x) << 4) | ((u64)((s32)(flPs2State.unk_388 + y) << 4) << 16) | ((u64)(u32)z << 32);
    x = flPS2ConvScreenFX(prim[4]);
    y = flPS2ConvScreenFY(prim[5]);
    z = flPS2ConvScreenFZ(prim[6]);
    p[2] = ((s32)(flPs2State.unk_384 + x) << 4) | ((u64)((s32)(flPs2State.unk_388 + y) << 4) << 16) | ((u64)(u32)z << 32);
    flpsAddQueue((u32 *)DrawSpr3DF_data__272);
    return 1;
}

extern u64 DrawSpr3DTF_data__284[12];
void *flMemcpy(void *, void *, s32);
s32 flps0F00(f32 *prim);
s32 flps0F00(f32 *prim) {
    u32 col;
    f32 x;
    f32 tmp;
    f32 y;
    f32 y2;
    f32 z2;
    f32 s;
    f32 t;

    flMemcpy((void *)0x70000000, DrawSpr3DTF_data__284, 0x28);
    if (flPS2Set_TEX0_CLAMP_Register(flCTH, (void *)0x70000028, (void *)0x70000030, flSystemRenderOperation) == 0) {
        return 0;
    }
    col = flPS2ConvColor(((u32 *)prim)[8], 0);
    *(u64 *)0x70000038 = ((col >> 16) & 0xFF) | ((u64)((col >> 8) & 0xFF) << 8) | ((u64)(col & 0xFF) << 16) | ((u64)((col >> 24) & 0xFF) << 24) | ((u64)((u32 *)prim)[3] << 32);
    s = prim[9] * prim[3];
    t = prim[10] * prim[3];
    *(u64 *)0x70000040 = *(u32 *)&s | ((u64)*(u32 *)&t << 32);
    x = prim[0] - (f32)flPs2State.cx;
    if (flPs2State.unk_000 == 0) {
        y = 0.5f * (prim[1] - (f32)flPs2State.cy);
    } else {
        y = prim[1] - (f32)flPs2State.cy;
    }
    tmp = -0.5f * (prim[2] - 1.0f) * flPs2State.z_scale;
    *(u64 *)0x70000048 = ((s32)(flPs2State.unk_384 + x) << 4) | ((u64)((s32)(flPs2State.unk_388 + y) << 4) << 16) | ((u64)(u32)tmp << 32);
    s = prim[11] * prim[7];
    t = prim[12] * prim[7];
    *(u64 *)0x70000050 = *(u32 *)&s | ((u64)*(u32 *)&t << 32);
    tmp = prim[4] - (f32)flPs2State.cx;
    if (flPs2State.unk_000 == 0) {
        y2 = 0.5f * (prim[5] - (f32)flPs2State.cy);
    } else {
        y2 = prim[5] - (f32)flPs2State.cy;
    }
    z2 = -0.5f * (prim[6] - 1.0f) * flPs2State.z_scale;
    *(u64 *)0x70000058 = ((s32)(flPs2State.unk_384 + tmp) << 4) | ((u64)((s32)(flPs2State.unk_388 + y2) << 4) << 16) | ((u64)(u32)z2 << 32);
    flpsAddQueue((u32 *)0x70000000);
    return 1;
}
