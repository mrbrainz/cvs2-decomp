#include "common.h"
#include "plw.h"
#include "m2c.h"

s32 plInitPostureHierarchy(u8 *arg0, u8 *arg1);
s32 plInitPostureHierarchy(u8 *arg0, u8 *arg1) {
    plmatMul(arg0 + 0xA0, arg0 + 0x60, arg1);
    plmatInvert(arg0 + 0xE0, arg0 + 0xA0);
    if (*(u8 **)(arg0 + 0x14) != 0) {
        plInitPostureHierarchy(*(u8 **)(arg0 + 0x14), arg0 + 0xA0);
    }
    if (*(u8 **)(arg0 + 0x10) != 0) {
        plInitPostureHierarchy(*(u8 **)(arg0 + 0x10), arg1);
    }
    return 1;
}

s32 plAHIGetTreeModelNum(s32, s32);
s32 plGetInitMotionSetSizeFromAHI(s32 arg0, s32 arg1);
s32 plGetInitMotionSetSizeFromAHI(s32 arg0, s32 arg1) {
    if (arg1 >= plAHIGetTreeNum(arg0)) {
        return 0;
    }
    return (plAHIGetTreeModelNum(arg0, arg1) << 6) + 0x10;
}

INCLUDE_ASM("asm/nonmatchings/convertmodelmeshamo", plCreateInitMotionSetFromAHI);

s32 GetFileHeadAMO(s32 arg0);
void *GetDataHeadAMO(s32, s32);
s32 plAMOGetModelNum(s32 arg0);
s32 plAMOGetModelNum(s32 arg0) {
    void *temp_v0;

    if (*(s32 *)GetFileHeadAMO(arg0) & 1) {
        temp_v0 = GetDataHeadAMO(arg0, 1);
        if (temp_v0 != 0) {
            return M2C_FIELD(temp_v0, s32 *, 4);
        }
    }
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/convertmodelmeshamo", plAMOGetModelHead);

s32 plAMOGetMaterialNum(s32 arg0);
s32 plAMOGetMaterialNum(s32 arg0) {
    void *temp_v0;

    if (*(s32 *)GetFileHeadAMO(arg0) & 2) {
        temp_v0 = GetDataHeadAMO(arg0, 2);
        if (temp_v0 != 0) {
            return M2C_FIELD(temp_v0, s32 *, 4);
        }
    }
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/convertmodelmeshamo", plAMOGetMaterialData);

typedef struct {
    f32 specular[4];
    f32 diffuse[4];
    f32 ambient[4];
    f32 shininess;
    s32 has_tex;
    u8 pad[0xC8];
    s32 tex_idx;
} AMOMatSrc;
typedef struct {
    s32 unk_00;
    f32 diffuse[4];
    f32 ambient[4];
    f32 specular[4];
    s32 unk_34;
    s32 unk_38;
    s32 unk_3C;
    s32 unk_40;
    s32 tex;
    s32 shininess;
} AMOMatDst;
AMOMatSrc *plAMOGetMaterialData(s32, s32);
s32 *plAMOGetTextureData(s32, s32);
s32 plAMOSetMaterialData(s32 arg0, s32 arg1, AMOMatDst *arg2);
s32 plAMOSetMaterialData(s32 arg0, s32 arg1, AMOMatDst *arg2) {
    AMOMatSrc *src;

    src = plAMOGetMaterialData(arg0, arg1);
    plMemset((u8 *)arg2, 0, 0x4C);
    if (src->has_tex != 0) {
        arg2->tex = *plAMOGetTextureData(arg0, src->tex_idx);
    } else {
        arg2->tex = 0;
    }
    arg2->diffuse[0] = src->diffuse[0];
    arg2->diffuse[1] = src->diffuse[1];
    arg2->diffuse[2] = src->diffuse[2];
    arg2->diffuse[3] = src->diffuse[3];
    arg2->specular[0] = src->specular[0];
    arg2->specular[1] = src->specular[1];
    arg2->specular[2] = src->specular[2];
    arg2->specular[3] = src->specular[3];
    arg2->ambient[0] = src->ambient[0];
    arg2->ambient[1] = src->ambient[1];
    arg2->ambient[2] = src->ambient[2];
    arg2->ambient[3] = src->ambient[3];
    arg2->unk_34 = 0;
    arg2->unk_38 = 0;
    arg2->unk_3C = 0;
    arg2->unk_40 = 0;
    arg2->shininess = (s32)src->shininess;
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/convertmodelmeshamo", plAMOGetTextureData);

void *GetMeshAttrHeadAMOModelMesh(u8 *arg0, s32 arg1);
u8 *plAMOGetModelHead();
s32 plAMOGetMaterialListNum(s32 arg0, s32 arg1);
s32 plAMOGetMaterialListNum(s32 arg0, s32 arg1) {
    u8 *temp_v0_2;
    void *temp_v0;

    temp_v0_2 = plAMOGetModelHead();
    if (*temp_v0_2 != 2) {
        return 0;
    }
    temp_v0 = GetMeshAttrHeadAMOModelMesh(temp_v0_2, 0x200);
    if (temp_v0 == 0) {
        return 0;
    }
    return M2C_FIELD(temp_v0, s32 *, 4);
}

INCLUDE_ASM("asm/nonmatchings/convertmodelmeshamo", plAMOGetMaterialList);

s32 GetFileHeadAMO(s32 arg0) {
    return arg0;
}

INCLUDE_ASM("asm/nonmatchings/convertmodelmeshamo", GetDataHeadAMO);

void *GetMeshAttrHeadAMOModelMesh(u8 *arg0, s32 arg1) {
    u8 *p;
    u32 i;

    p = arg0;
    if (*(u32 *)arg0 & arg1) {
        p += 0xC;
        for (i = 0; i < *(u32 *)(arg0 + 4); i++) {
            if (*(u32 *)p == arg1) {
                return p;
            }
            p += *(u32 *)(p + 8);
        }
    }
    return 0;
}

s32 GetPrimitiveNumAMOModelMesh(u8 *arg0);
s32 GetPrimitiveNumAMOModelMesh(u8 *arg0) {
    void *temp_v0;

    temp_v0 = GetMeshAttrHeadAMOModelMesh(arg0, 0x100);
    if (temp_v0 == 0) {
        return -1;
    }
    return M2C_FIELD(temp_v0, s32 *, 4);
}

s32 GetVertexNumAMOModelMesh(u8 *arg0);
s32 GetVertexNumAMOModelMesh(u8 *arg0) {
    void *temp_v0;

    temp_v0 = GetMeshAttrHeadAMOModelMesh(arg0, 0x800);
    if (temp_v0 != 0) {
        return M2C_FIELD(temp_v0, s32 *, 4);
    }
    return -1;
}

INCLUDE_ASM("asm/nonmatchings/convertmodelmeshamo", GetMaterialIndexAMOModelMesh);

INCLUDE_ASM("asm/nonmatchings/convertmodelmeshamo", GetPrimVertexNumAMOModelMesh);

INCLUDE_ASM("asm/nonmatchings/convertmodelmeshamo", GetPrimCullTypeAMOModelMesh);

INCLUDE_ASM("asm/nonmatchings/convertmodelmeshamo", GetPrimVertexIndexAMOModelMesh);

INCLUDE_ASM("asm/nonmatchings/convertmodelmeshamo", GetVertexAMOModelMesh);

INCLUDE_ASM("asm/nonmatchings/convertmodelmeshamo", GetNormalAMOModelMesh);

INCLUDE_ASM("asm/nonmatchings/convertmodelmeshamo", GetStAMOModelMesh);

INCLUDE_ASM("asm/nonmatchings/convertmodelmeshamo", GetVertexColorAMOModelMesh);

INCLUDE_ASM("asm/nonmatchings/convertmodelmeshamo", GetWeightNumAMOModelMesh);

INCLUDE_ASM("asm/nonmatchings/convertmodelmeshamo", GetWeightAMOModelMesh);

INCLUDE_ASM("asm/nonmatchings/convertmodelmeshamo", GetMatrixIndexNumAMOModelMesh);

INCLUDE_ASM("asm/nonmatchings/convertmodelmeshamo", GetMatrixIndexAMOModelMesh);

INCLUDE_ASM("asm/nonmatchings/convertmodelmeshamo", plAMOCreateClayFromImage);

s32 ConvertModelMeshAMO_NormalModel(void *, u32 *);
s32 ConvertModelMeshAMO_NormalModel2(void *, u32 *);
s32 ConvertModelMeshAMO_WeightModel(void *, u32 *);
s32 ConvertModelMeshAMO(void *arg0, u32 *arg1);
s32 ConvertModelMeshAMO(void *arg0, u32 *arg1) {
    switch (*arg1 & 0xFFF3FF00) {
    case 0xDF00:
        return ConvertModelMeshAMO_NormalModel(arg0, arg1);
    case 0x9F00:
        return ConvertModelMeshAMO_NormalModel2(arg0, arg1);
    case 0x3DF00:
        return ConvertModelMeshAMO_WeightModel(arg0, arg1);
    }
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/convertmodelmeshamo", ConvertModelMeshAMO_NormalModel2);

INCLUDE_ASM("asm/nonmatchings/convertmodelmeshamo", ConvertModelMeshAMO_NormalModel);

INCLUDE_ASM("asm/nonmatchings/convertmodelmeshamo", ConvertModelMeshAMO_WeightModel);

INCLUDE_ASM("asm/nonmatchings/convertmodelmeshamo", CheckMaterialChangeAMO);
