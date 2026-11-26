#include "common.h"
#include "plw.h"
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/convertmodelmeshamo", plInitPostureHierarchy);

s32 plAHIGetTreeModelNum(s32, s32);
s32 plGetInitMotionSetSizeFromAHI(s32 arg0, s32 arg1);
s32 plGetInitMotionSetSizeFromAHI(s32 arg0, s32 arg1) {
    if (arg1 >= plAHIGetTreeNum(arg0)) {
        return 0;
    }
    return (plAHIGetTreeModelNum(arg0, arg1) << 6) + 0x10;
}

INCLUDE_ASM("asm/nonmatchings/convertmodelmeshamo", plCreateInitMotionSetFromAHI);

INCLUDE_ASM("asm/nonmatchings/convertmodelmeshamo", plAMOGetModelNum);

INCLUDE_ASM("asm/nonmatchings/convertmodelmeshamo", plAMOGetModelHead);

INCLUDE_ASM("asm/nonmatchings/convertmodelmeshamo", plAMOGetMaterialNum);

INCLUDE_ASM("asm/nonmatchings/convertmodelmeshamo", plAMOGetMaterialData);

INCLUDE_ASM("asm/nonmatchings/convertmodelmeshamo", plAMOSetMaterialData);

INCLUDE_ASM("asm/nonmatchings/convertmodelmeshamo", plAMOGetTextureData);

void *GetMeshAttrHeadAMOModelMesh(u8 *, M2C_UNK);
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

s32 GetFileHeadAMO(s32 arg0);
s32 GetFileHeadAMO(s32 arg0) {
    return arg0;
}

INCLUDE_ASM("asm/nonmatchings/convertmodelmeshamo", GetDataHeadAMO);

INCLUDE_ASM("asm/nonmatchings/convertmodelmeshamo", GetMeshAttrHeadAMOModelMesh);

INCLUDE_ASM("asm/nonmatchings/convertmodelmeshamo", GetPrimitiveNumAMOModelMesh);

INCLUDE_ASM("asm/nonmatchings/convertmodelmeshamo", GetVertexNumAMOModelMesh);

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

INCLUDE_ASM("asm/nonmatchings/convertmodelmeshamo", ConvertModelMeshAMO);

INCLUDE_ASM("asm/nonmatchings/convertmodelmeshamo", ConvertModelMeshAMO_NormalModel2);

INCLUDE_ASM("asm/nonmatchings/convertmodelmeshamo", ConvertModelMeshAMO_NormalModel);

INCLUDE_ASM("asm/nonmatchings/convertmodelmeshamo", ConvertModelMeshAMO_WeightModel);

INCLUDE_ASM("asm/nonmatchings/convertmodelmeshamo", CheckMaterialChangeAMO);
