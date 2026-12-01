#include "common.h"
#include "plw.h"
#include "m2c.h"
extern union { u8 v_u8[0xC00 / 1]; s8 v_s8[0xC00 / 1]; } TexCtrlWork;

extern void flmatrMakeProjection(f32, f32, f32, f32, s32);
extern s32 acr_viewport[];
void AR_camera_init(void);
void AR_camera_init(void) {
    flmatrMakeProjection(3000.0f, 1.0f, 1.2870018f, 1.0f, 0x20);
    acr_viewport[0] = 0;
    acr_viewport[1] = 0;
    acr_viewport[2] = 0x280;
    acr_viewport[3] = 0x1C0;
    acr_viewport[4] = 0;
    acr_viewport[5] = 0x3F800000;
    flSetRenderState(0x18, (s32) (void *)acr_viewport);
}

extern s32 (*plmalloc)(s32);
typedef struct { s32 unk0; s32 unk4; } PalWorkEntry;
extern PalWorkEntry PalWork[];
extern s32 PalWorkPtr;
extern s32 TexWork[];
extern s32 TexWorkPtr;
void AR_texture_work_start(void);
void AR_texture_work_start(void) {
    PalWorkEntry *p;
    s32 i;
    s32 *t;
    s32 m;
    t = TexWork;
    for (i = 0; i < 0x80; i++) {
        *t++ = m = -1;
    }
    p = PalWork;
    for (i = 0; i < 0x40; i++) {
        p->unk0 = m;
        p->unk4 = 0;
        p++;
    }
    TexWorkPtr = 0;
    PalWorkPtr = 0;
    memset((s32) (void *)TexCtrlWork.v_u8, m, 0xC00);
}


extern s32 TexWork[];
extern s32 TexWorkPtr;
void AR_free_texture_all(void);
void AR_free_texture_all(void) {
    s32 var_s0;
    s32 *var_s1;
    s32 temp_v1;
    u16 temp_a0_2;
    u32 temp_a0;

    var_s1 = TexWork;
    for (var_s0 = 0; var_s0 < TexWorkPtr; var_s1++, var_s0++) {
        temp_v1 = *var_s1;
        if (temp_v1 != -1) {
            temp_a0 = (u32) (temp_v1 & 0xFFFF0000) >> 0x10;
            if (temp_a0 != 0xFFFF) {
                flReleasePaletteHandle(temp_a0);
                *var_s1 |= 0xFFFF0000;
            }
            temp_a0_2 = (u16) *var_s1;
            if ((temp_a0_2 != 0xFFFF) && (flReleaseTextureHandle(temp_a0_2) == 1)) {
                *var_s1 |= 0xFFFF;
            }
        }
    }
    TexWorkPtr = 0;
    memset((s32) (void *)TexCtrlWork.v_u8, -1, 0xC00);
    flCompact();
}

extern PalWorkEntry PalWork[];
extern s32 PalWorkPtr;
void AR_free_palette_all(void) {
    s32 i;
    PalWorkEntry *work;
    work = PalWork;
    for (i = 0; i < PalWorkPtr; work++, i++) {
        work->unk0 = -1;
        work->unk4 = 0;
    }
    PalWorkPtr = 0;
}

s32 AR_load_texture_from_memory(void *arg0);
s32 AR_load_texture_memory(s32 arg0, void *arg1);
s32 AR_load_texture_memory(s32 arg0, void *arg1) {
    s8 *var_s0;
    s32 idx;
    s32 r;
    s32 *tex;
    PalWorkEntry *pal;

    var_s0 = (s8 *)TexCtrlWork.v_u8 + arg0;
    while (M2C_FIELD(arg1, s16 *, 0) > 0) {
        if (*var_s0 != -1) {
            return -1;
        }
        if (TexWorkPtr == 0x80) {
            return -1;
        }
        r = AR_load_texture_from_memory(arg1);
        idx = TexWorkPtr;
        tex = &TexWork[idx];
        *tex = r;
        if (M2C_FIELD(arg1, s32 *, 4) & 0xF0) {
            if (PalWorkPtr == 0x40) {
                return -1;
            }
            pal = &PalWork[PalWorkPtr];
            if (pal->unk0 != -1) {
                return -1;
            }
            pal->unk0 = *tex;
            pal->unk4 = M2C_FIELD(arg1, s32 *, 0xC) >> 0x10;
            PalWorkPtr += 1;
        }
        *var_s0 = (s8) idx;
        var_s0 += 1;
        arg1 = (u8 *)arg1 + 0x10;
        TexWorkPtr += 1;
    }
    return 0;
}

s32 AR_load_texture_once_memory(s32 arg0, void *arg1);
s32 AR_load_texture_once_memory(s32 arg0, void *arg1) {
    s8 *var_s0;
    s32 n;

    var_s0 = &TexCtrlWork.v_s8[arg0];
    if (*var_s0 != -1) {
        return -1;
    }
    if (TexWorkPtr == 0x80) {
        return -1;
    }
    TexWork[TexWorkPtr] = AR_load_texture_from_memory(arg1);
    if (M2C_FIELD(arg1, s32 *, 4) & 0xF0) {
        n = PalWorkPtr;
        if (n == 0x40) {
            return -1;
        }
        if (PalWork[n].unk0 != -1) {
            return -1;
        }
        PalWork[n].unk0 = TexWork[TexWorkPtr];
        PalWork[n].unk4 = M2C_FIELD(arg1, s32 *, 0xC) >> 0x10;
        PalWorkPtr += 1;
    }
    *var_s0 = TexWorkPtr;
    TexWorkPtr += 1;
    return 0;
}

s32 flCreateTextureFromBMP_2(s32, M2C_UNK);
s32 flCreateTextureFromMemory(void *, M2C_UNK);
s32 flCreateTextureFromPIC_2(s32, M2C_UNK);
s32 flCreateTextureFromTIM2_2(s32, M2C_UNK);
s32 AR_load_texture_from_memory(void *arg0) {
    s32 temp_v1;

    temp_v1 = M2C_FIELD(arg0, s32 *, 4) & 0xFFFF0000;
    switch (temp_v1) {
    case 0x0:
        return flCreateTextureFromMemory(arg0, 4);
    case 0x10000:
        return flCreateTextureFromTIM2_2(M2C_FIELD(arg0, s32 *, 8), 4);
    case 0x20000:
        return flCreateTextureFromPIC_2(M2C_FIELD(arg0, s32 *, 8), 4);
    case 0x30000:
        return flCreateTextureFromBMP_2(M2C_FIELD(arg0, s32 *, 8), 4);
    default:
        return 0;
    }
}

extern u8 MaterialWork[];
extern s32 MaterialWorkPtr;
void AR_material_work_start(void);
void AR_material_work_start(void) {
    MaterialWorkPtr = 0;
    memset(MaterialWork, 0, 0xF700);
}

extern u8 MaterialWork[0xF700];
extern s32 MaterialWorkPtr;
void AR_free_material_all(void);
void AR_free_material_all(void) {
    MaterialWorkPtr = 0;
    memset((s32) &MaterialWork, 0, 0xF700);
}

s16 plAMOGetMaterialNum(s32);
void plAMOSetMaterialData(s32, s32, s32);
s32 AR_set_material(void *arg0, s32 *arg1, s32 arg2);
s32 AR_set_material(void *arg0, s32 *arg1, s32 arg2) {
    s32 i;
    s32 temp_s1;
    s16 n;
    s32 base;
    u8 *p;

    temp_s1 = *arg1;
    n = plAMOGetMaterialNum(temp_s1);
    base = MaterialWorkPtr;
    if (base + n >= 0x340) {
        return -1;
    }
    M2C_FIELD(arg0, s16 *, 2) = (s16) base;
    p = MaterialWork + base * 0x4C;
    M2C_FIELD(arg0, s16 *, 0) = n;
    M2C_FIELD(arg0, void **, 4) = p;
    MaterialWorkPtr += n;
    i = 0;
    while (i < n) {
        plAMOSetMaterialData(temp_s1, i, (s32) p);
        M2C_FIELD(p, s32 *, 0x44) = TexWork[TexCtrlWork.v_s8[arg2 + M2C_FIELD(p, s16 *, 0x44)]];
        i++;
        p += 0x4C;
    }
    return 0;
}

extern u8 ClayWork[0x1D400];
extern s32 ClayWorkPtr;
extern u8 HierarchyWork[0x4AC00];
extern s32 HierarchyWorkPtr;
extern u8 RootIDWork[0xD00];
extern s32 RootIDWorkPtr;
void AR_model_work_start(void);
void AR_model_work_start(void) {
    HierarchyWorkPtr = 0;
    memset((s32) &HierarchyWork, 0, 0x4AC00);
    ClayWorkPtr = 0;
    memset((s32) &ClayWork, -1, 0x1D400);
    RootIDWorkPtr = 0;
    memset((s32) &RootIDWork, 0, 0xD00);
}

M2C_UNK flCompactClay();
M2C_UNK flReleaseClayHandle(u32);
void AR_free_model_all(void);
void AR_free_model_all(void) {
    s32 var_s0;
    u8 *var_s1;
    u32 temp_a0;

    var_s1 = ClayWork;
    for (var_s0 = 0; var_s0 < ClayWorkPtr; var_s0++) {
        temp_a0 = *(u32 *)var_s1;
        if ((temp_a0 != -1U) && (temp_a0 < 0x400U)) {
            flReleaseClayHandle(temp_a0);
        }
        var_s1 += 0x90;
    }
    HierarchyWorkPtr = 0;
    memset((s32) HierarchyWork, 0, 0x4AC00);
    ClayWorkPtr = 0;
    memset((s32) ClayWork, -1, 0x1D400);
    RootIDWorkPtr = 0;
    memset((s32) RootIDWork, 0, 0xD00);
    flCompactClay();
}

static void set_shader_status();
s32 flCreateClayHandle(void *, s32);
s32 flCreateInitMotionSetHandle(void *);
void flGetFrame(void *);
void flGetHierarchy(void *, s32);
s32 flGetHierarchyNum(s32);
s32 flGetRenderState(s32);
void flReleaseFrame(void *);
void flReleaseInitMotionSetHandle(s32);
s64 plAHIGetModelNum(s32);
s64 plAHIGetTreeNum(s32);
s32 plAMOCreateClayFromImage(void *, s32, s32);
void plAMOGetMaterialList(s32, s32, void *);
s32 plAMOGetMaterialListNum(s32, s32);
s64 plAMOGetModelNum(s32);
void plCreateInitMotionSetFromAHI(void *, void *, s32, s32);
s32 plGetInitMotionSetSizeFromAHI(s32, s32);

typedef struct { s32 unk0; s32 unk4; s32 unk8; u32 unkC; s32 unk10[32]; } ClayEnt;
s32 AR_set_model(void *arg0, s32 *arg1) {
    u8 spB0[0x30];
    u8 spE0[0x10];
    u8 spF0[8];
    u8 spF8[8];
    s32 ahi;
    s32 rs;
    s32 i;
    s32 k;
    s16 n;
    s16 tree;
    ClayEnt *clay;
    ClayEnt *e;
    u8 *hier;
    s32 *root;
    s32 hn;
    s32 m;
    s32 base;
    s32 idx;

    m = arg1[0];
    n = plAMOGetModelNum(m);
    idx = ClayWorkPtr;
    if (idx + n >= 0x340) {
        return -1;
    }
    M2C_FIELD(arg0, s16 *, 0x12) = idx;
    clay = (ClayEnt *)(ClayWork + idx * 0x90);
    M2C_FIELD(arg0, s16 *, 0x10) = n;
    M2C_FIELD(arg0, ClayEnt **, 0x14) = clay;
    ClayWorkPtr += n;
    base = M2C_FIELD(arg0, s32 *, 4);
    for (i = 0, e = clay; i < n; i++) {
        e->unkC = plAMOGetMaterialListNum(m, i);
        plAMOGetMaterialList(m, i, e->unk10);
        e++;
    }
    for (i = 0; i < n; i++) {
        clay[i].unk4 = ((s32 *)arg1[2])[i];
        clay[i].unk8 = 0;
        set_shader_status(clay[i].unk4);
        for (k = 0; k < clay[i].unkC; k++) {
            flSetRenderState(k + 0x39, base + clay[i].unk10[k] * 0x4C);
        }
        rs = flGetRenderState(1);
        if (rs != 0) {
            if (flGetRenderState(0x15) == 1) {
                flSetRenderState(1, 0);
            }
        }
        flGetFrame(spF0);
        if (plAMOCreateClayFromImage(spB0, m, i) != 0) {
            clay[i].unk0 = flCreateClayHandle(spB0, 6);
        } else {
            clay[i].unk0 = -1;
        }
        flReleaseFrame(spF0);
        if (rs != 0) {
            flSetRenderState(1, rs);
        }
    }
    ahi = M2C_FIELD(arg1, s32 *, 4);
    n = plAHIGetModelNum(ahi);
    idx = HierarchyWorkPtr;
    if (idx + n >= 0x340) {
        return -1;
    }
    M2C_FIELD(arg0, s16 *, 0xA) = idx;
    hier = HierarchyWork + idx * 0x170;
    M2C_FIELD(arg0, s16 *, 8) = (s16) n;
    M2C_FIELD(arg0, u8 **, 0xC) = hier;
    HierarchyWorkPtr += n;
    tree = plAHIGetTreeNum(ahi);
    if (RootIDWorkPtr + tree >= 0x340) {
        return -1;
    }
    root = (s32 *)(RootIDWork + RootIDWorkPtr * 4);
    M2C_FIELD(arg0, s32 *, 0x18) = tree;
    M2C_FIELD(arg0, s32 **, 0x1C) = root;
    RootIDWorkPtr += tree;
    for (i = 0; i < tree; i++) {
        flGetFrame(spF8);
        plCreateInitMotionSetFromAHI(spE0, (void *)plmalloc(plGetInitMotionSetSizeFromAHI(ahi, i)), ahi, i);
        hn = flCreateInitMotionSetHandle(spE0);
        flReleaseFrame(spF8);
        flGetHierarchy(hier, hn);
        *root = (s32)hier;
        root++;
        hier += flGetHierarchyNum(hn) * 0x170;
        flReleaseInitMotionSetHandle(hn);
    }
    return 0;
}

static void set_shader_status();
s32 AR_set_effect_model(void *arg0, s32 *arg1, u8 *buf);
s32 AR_set_effect_model(void *arg0, s32 *arg1, u8 *buf) {
    typedef struct { f32 f[9]; } CH;
    typedef struct { s32 unk0; s32 unk4; u8 *unk8; s32 unkC; u8 *unk10; s32 unk14[4]; } CHF;
    extern s32 plClayGetPrimitiveSize(void *);
    extern s32 plVertexGetSize(void *);
    extern void flMemcpy(void *, void *, s32);
    u8 *spC0[12];
    u8 spF0[0x10];
    u8 sp100[8];
    u8 sp108[8];
    s32 ahi;
    s32 i;
    s32 k;
    s16 n;
    s16 tree;
    ClayEnt *clay;
    ClayEnt *e;
    u8 *hier;
    s32 *root;
    s32 hn;
    s32 m;
    s32 base;
    s32 idx;
    s32 ps;
    s32 vs;
    CHF *h;
    u8 *d;

    m = arg1[0];
    n = plAMOGetModelNum(m);
    idx = ClayWorkPtr;
    if (idx + n >= 0x340) {
        return -1;
    }
    M2C_FIELD(arg0, s16 *, 0x12) = idx;
    clay = (ClayEnt *)(ClayWork + idx * 0x90);
    M2C_FIELD(arg0, s16 *, 0x10) = n;
    M2C_FIELD(arg0, ClayEnt **, 0x14) = clay;
    ClayWorkPtr += n;
    base = M2C_FIELD(arg0, s32 *, 4);
    for (i = 0, e = clay; i < n; i++) {
        e->unkC = plAMOGetMaterialListNum(m, i);
        plAMOGetMaterialList(m, i, e->unk10);
        e++;
    }
    for (i = 0; i < n; i++) {
        clay[i].unk4 = ((s32 *)arg1[2])[i];
        clay[i].unk8 = 0;
        set_shader_status(clay[i].unk4);
        for (k = 0; k < clay[i].unkC; k++) {
            flSetRenderState(k + 0x39, base + clay[i].unk10[k] * 0x4C);
        }
        flGetFrame(sp100);
        if (plAMOCreateClayFromImage(spC0, m, i) != 0) {
            clay[i].unk0 = (s32)buf;
            h = (CHF *)buf;
            hn = plClayGetPrimitiveSize(spC0);
            ps = (hn + 3) & (k = ~3);
            vs = (plVertexGetSize(&spC0[3]) + 3) & ~3;
            buf += ps + 0x24 + vs;
            *(CH *)h = *(CH *)spC0;
            d = (u8 *)h + 0x24;
            h->unk8 = d;
            h->unk10 = d + ps;
            flMemcpy(h->unk8, spC0[2], ps);
            flMemcpy(h->unk10, spC0[4], vs);
        } else {
            clay[i].unk0 = -1;
        }
        flReleaseFrame(sp100);
    }
    ahi = M2C_FIELD(arg1, s32 *, 4);
    n = plAHIGetModelNum(ahi);
    idx = HierarchyWorkPtr;
    if (idx + n >= 0x340) {
        return -1;
    }
    M2C_FIELD(arg0, s16 *, 0xA) = idx;
    hier = HierarchyWork + idx * 0x170;
    M2C_FIELD(arg0, s16 *, 8) = (s16) n;
    M2C_FIELD(arg0, u8 **, 0xC) = hier;
    HierarchyWorkPtr += n;
    tree = plAHIGetTreeNum(ahi);
    if (RootIDWorkPtr + tree >= 0x340) {
        return -1;
    }
    root = (s32 *)(RootIDWork + RootIDWorkPtr * 4);
    M2C_FIELD(arg0, s32 *, 0x18) = tree;
    M2C_FIELD(arg0, s32 **, 0x1C) = root;
    RootIDWorkPtr += tree;
    for (i = 0; i < tree; i++) {
        flGetFrame(sp108);
        plCreateInitMotionSetFromAHI(spF0, (void *)plmalloc(plGetInitMotionSetSizeFromAHI(ahi, i)), ahi, i);
        hn = flCreateInitMotionSetHandle(spF0);
        flReleaseFrame(sp108);
        flGetHierarchy(hier, hn);
        *root = (s32)hier;
        root++;
        hier += flGetHierarchyNum(hn) * 0x170;
        flReleaseInitMotionSetHandle(hn);
    }
    return 0;
}

extern s32 AR_scissor_flag;
extern s8 fog_w[];
static void set_shader_status(s32 arg0) {
    s32 temp_s0;
    s32 temp_s1;
    s32 var_a1;
    s32 var_s2;

    flSetRenderState(0x64, 1);
    temp_s0 = !(arg0 & 1) ? 2 : 1;
    flSetRenderState(0x15, temp_s0);
    temp_s1 = !(arg0 & 2) ? 0 : 1;
    flSetRenderState(0x60, temp_s1);
    var_a1 = 0;
    if (fog_w[0] != 0) {
        if (arg0 & 4) {
            var_a1 = 0x8000;
        }
        if (temp_s1 == 0) {
            var_a1 = 0;
        }
    }
    flSetRenderState(0x12, var_a1);
    if (AR_scissor_flag == 0) {
        var_s2 = 0;
    } else {
        var_s2 = 0;
        if (temp_s0 == 1) {
            if (temp_s1 == 1) {
                var_s2 = 1;
                flSetRenderState(0x12, 0x8000);
            }
        }
    }
    flSetRenderState(0xC, var_s2);
}
