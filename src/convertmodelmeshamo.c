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

typedef struct {
    s16 unk_00;
    s16 model_num;
    s32 data_ofs;
    void *image;
    s32 size;
} PL_MOTION_SET;
typedef struct {
    s16 id;
    s16 unk_02;
    s16 unk_04;
    s16 child;
    s16 sibling;
    s16 unk_0A;
    s32 unk_0C;
    f32 unk_10[4];
    f32 unk_20[4];
    f32 unk_30[4];
} PL_MOTION_MODEL;
typedef struct {
    u32 id;
    u32 unk_04;
    u32 child;
    u32 sibling;
    f32 unk_10[12];
    u32 unk_40;
    u32 unk_44;
} AHI_MODEL;
AHI_MODEL *GetModelDataAHI(s32, s32);
s32 plAHIGetTreeRootModel(s32, s32);
s32 plCreateInitMotionSetFromAHI(PL_MOTION_SET *arg0, PL_MOTION_SET *arg1, s32 arg2, s32 arg3);
s32 plCreateInitMotionSetFromAHI(PL_MOTION_SET *arg0, PL_MOTION_SET *arg1, s32 arg2, s32 arg3) {
    s32 num;
    s32 root;
    PL_MOTION_MODEL *dst;
    s32 i;
    AHI_MODEL *src;
    s32 j;

    if (arg3 >= plAHIGetTreeNum(arg2)) {
        return 0;
    }
    arg1->size = plGetInitMotionSetSizeFromAHI(arg2, arg3);
    num = plAHIGetTreeModelNum(arg2, arg3);
    arg1->model_num = num;
    arg1->data_ofs = 0x10;
    arg1->image = 0;
    dst = (PL_MOTION_MODEL *)(arg1 + 1);
    for (i = 0; i < num; i++) {
        for (j = 0; j < 4; j++) {
            dst[i].unk_10[j] = 0.0f;
            dst[i].unk_20[j] = 0.0f;
            dst[i].unk_30[j] = 0.0f;
        }
    }
    root = plAHIGetTreeRootModel(arg2, arg3);
    for (i = 0; i < num; i++) {
        src = GetModelDataAHI(arg2, i + root);
        dst->id = src->id;
        dst->unk_02 = src->unk_44;
        dst->child = src->child;
        dst->sibling = src->sibling;
        if (dst->child != -1) {
            dst->child -= root;
        }
        if (dst->sibling != -1) {
            dst->sibling -= root;
        }
        dst->unk_0A = src->unk_40;
        for (j = 0; j < 4; j++) {
            dst->unk_10[j] = *(f32 *)((s32)src + (j * 4 + 0x10));
            dst->unk_20[j] = *(f32 *)((s32)src + (j * 4 + 0x20));
            dst->unk_30[j] = *(f32 *)((s32)src + (j * 4 + 0x30));
        }
        dst++;
    }
    *arg0 = *arg1;
    arg0->image = arg1;
    return 1;
}

static s32 GetFileHeadAMO(s32 arg0);
void *GetDataHeadAMO(s32 arg0, s32 arg1);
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

u8 *plAMOGetModelHead(s32 arg0, s32 arg1);
u8 *plAMOGetModelHead(s32 arg0, s32 arg1) {
    u8 *head;
    s32 size;
    s32 i;

    GetFileHeadAMO(arg0);
    head = GetDataHeadAMO(arg0, 1);
    if (head == 0) {
        return 0;
    }
    if (*(u32 *)(head + 4) <= arg1) {
        return 0;
    }
    head += 0xC;
    for (i = 0; i < arg1; i++) {
        size = ((s32 *)head)[2];
        head += size;
    }
    return head;
}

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

typedef struct {
    f32 specular[4];
    f32 diffuse[4];
    f32 ambient[4];
    f32 shininess;
    s32 has_tex;
    u8 pad[0xC8];
    s32 tex_idx;
} AMOMatSrc;
AMOMatSrc *plAMOGetMaterialData(s32 arg0, s32 arg1);
AMOMatSrc *plAMOGetMaterialData(s32 arg0, s32 arg1) {
    u8 *head;
    s32 size;
    s32 i;

    GetFileHeadAMO(arg0);
    head = GetDataHeadAMO(arg0, 2);
    if (head == 0) {
        return 0;
    }
    if (*(u32 *)(head + 4) <= arg1) {
        return 0;
    }
    head += 0xC;
    for (i = 0; i < arg1; i++) {
        size = ((s32 *)head)[2];
        head += size;
    }
    return (AMOMatSrc *)(head + 0xC);
}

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
AMOMatSrc *plAMOGetMaterialData(s32 arg0, s32 arg1);
s32 *plAMOGetTextureData(s32 arg0, s32 arg1);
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

s32 *plAMOGetTextureData(s32 arg0, s32 arg1) {
    u8 *head;
    s32 size;
    s32 i;

    GetFileHeadAMO(arg0);
    head = GetDataHeadAMO(arg0, 4);
    if (head == 0) {
        return 0;
    }
    if (*(u32 *)(head + 4) <= arg1) {
        return 0;
    }
    head += 0xC;
    for (i = 0; i < arg1; i++) {
        size = ((s32 *)head)[2];
        head += size;
    }
    return (s32 *)(head + 0xC);
}

static void *GetMeshAttrHeadAMOModelMesh(u8 *arg0, s32 arg1);
u8 *plAMOGetModelHead(s32 arg0, s32 arg1);
s32 plAMOGetMaterialListNum(s32 arg0, s32 arg1);
s32 plAMOGetMaterialListNum(s32 arg0, s32 arg1) {
    u8 *temp_v0_2;
    void *temp_v0;

    temp_v0_2 = plAMOGetModelHead(arg0, arg1);
    if (*temp_v0_2 != 2) {
        return 0;
    }
    temp_v0 = GetMeshAttrHeadAMOModelMesh(temp_v0_2, 0x200);
    if (temp_v0 == 0) {
        return 0;
    }
    return M2C_FIELD(temp_v0, s32 *, 4);
}

s32 plAMOGetMaterialList(s32 arg0, s32 arg1, s32 *arg2);
s32 plAMOGetMaterialList(s32 arg0, s32 arg1, s32 *arg2) {
    u8 *model;
    u8 *head;
    u32 i;
    s32 *p;

    model = plAMOGetModelHead(arg0, arg1);
    if (*model != 2) {
        return 0;
    }
    head = GetMeshAttrHeadAMOModelMesh(model, 0x200);
    if (head == 0) {
        return 0;
    }
    p = (s32 *)(head + 0xC);
    for (i = 0; i < *(u32 *)(head + 4); i++) {
        *arg2++ = *p++;
    }
    return 1;
}

static s32 GetFileHeadAMO(s32 arg0) {
    return arg0;
}

void *GetDataHeadAMO(s32 arg0, s32 arg1) {
    u32 *head;
    u32 i;

    head = (u32 *)GetFileHeadAMO(arg0);
    if (head[0] & arg1) {
        arg0 += 0xC;
        for (i = 0; i < head[1]; i++) {
            if (*(u32 *)arg0 & arg1) {
                return (void *)arg0;
            }
            arg0 += ((u32 *)arg0)[2];
        }
    }
    return 0;
}

static void *GetMeshAttrHeadAMOModelMesh(u8 *arg0, s32 arg1) {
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

static s32 GetPrimitiveNumAMOModelMesh(u8 *arg0);
static s32 GetPrimitiveNumAMOModelMesh(u8 *arg0) {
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

static s32 GetMaterialIndexAMOModelMesh(u8 *arg0, s32 arg1);
static s32 GetMaterialIndexAMOModelMesh(u8 *arg0, s32 arg1) {
    u8 *p;

    p = GetMeshAttrHeadAMOModelMesh(arg0, 0x400);
    if (p == 0) {
        return -1;
    }
    p += 0xC;
    return ((s32 *)p)[arg1];
}

static s32 GetPrimVertexNumAMOModelMesh(u8 *arg0, s32 arg1);
static s32 GetPrimVertexNumAMOModelMesh(u8 *arg0, s32 arg1) {
    u8 *head;
    u8 *p;
    u32 num;
    s32 i;

    head = GetMeshAttrHeadAMOModelMesh(arg0, 0x100);
    if (head != 0) {
        p = head + 0xC;
        for (i = 0; i <= arg1; i++) {
            num = *(u32 *)p & 0x7FFFFFFF;
            p += num * 4 + 4;
        }
        return num;
    }
    return -1;
}

static s32 GetPrimCullTypeAMOModelMesh(u8 *arg0, s32 arg1);
static s32 GetPrimCullTypeAMOModelMesh(u8 *arg0, s32 arg1) {
    u8 *head;
    u8 *p;
    u32 cull;
    s32 i;

    head = GetMeshAttrHeadAMOModelMesh(arg0, 0x100);
    if (head != 0) {
        p = head + 0xC;
        for (i = 0; i <= arg1; i++) {
            cull = *(u32 *)p & 0x80000000;
            p += (*(u32 *)p & 0x7FFFFFFF) * 4 + 4;
        }
        return cull != 0;
    }
    return -1;
}

static s32 GetPrimVertexIndexAMOModelMesh(u8 *arg0, s32 arg1, s32 arg2);
static s32 GetPrimVertexIndexAMOModelMesh(u8 *arg0, s32 arg1, s32 arg2) {
    u8 *head;
    u8 *p;
    u32 num;
    s32 i;

    head = GetMeshAttrHeadAMOModelMesh(arg0, 0x100);
    if (head != 0) {
        p = head + 0xC;
        for (i = 0; i < arg1; i++) {
            num = *(u32 *)p & 0x7FFFFFFF;
            p += num * 4 + 4;
        }
        if (arg2 >= (s32)(*(u32 *)p & 0x7FFFFFFF)) {
            return -1;
        }
        p += 4;
        return ((s32 *)p)[arg2];
    }
    return -1;
}

void *GetVertexAMOModelMesh(u8 *arg0, s32 arg1);
void *GetVertexAMOModelMesh(u8 *arg0, s32 arg1) {
    void *head;
    f32 (*vtx)[3];

    head = GetMeshAttrHeadAMOModelMesh(arg0, 0x800);
    if (head == 0) {
        return 0;
    }
    vtx = (f32 (*)[3])((u8 *)head + 0xC);
    return vtx[arg1];
}

void *GetNormalAMOModelMesh(u8 *arg0, s32 arg1);
void *GetNormalAMOModelMesh(u8 *arg0, s32 arg1) {
    void *head;
    f32 (*nrm)[3];

    head = GetMeshAttrHeadAMOModelMesh(arg0, 0x1000);
    if (head == 0) {
        return 0;
    }
    nrm = (f32 (*)[3])((u8 *)head + 0xC);
    return nrm[arg1];
}

void *GetStAMOModelMesh(u8 *arg0, s32 arg1);
void *GetStAMOModelMesh(u8 *arg0, s32 arg1) {
    void *head;
    f32 (*st)[2];

    head = GetMeshAttrHeadAMOModelMesh(arg0, 0x4000);
    if (head == 0) {
        return 0;
    }
    st = (f32 (*)[2])((u8 *)head + 0xC);
    return st[arg1];
}

void *GetVertexColorAMOModelMesh(u8 *arg0, s32 arg1);
void *GetVertexColorAMOModelMesh(u8 *arg0, s32 arg1) {
    void *head;
    f32 (*col)[4];

    head = GetMeshAttrHeadAMOModelMesh(arg0, 0x8000);
    if (head == 0) {
        return 0;
    }
    col = (f32 (*)[4])((u8 *)head + 0xC);
    return col[arg1];
}

s32 GetWeightNumAMOModelMesh(u8 *arg0, s32 arg1);
s32 GetWeightNumAMOModelMesh(u8 *arg0, s32 arg1) {
    u8 *head;
    s32 *p;
    s32 num;
    s32 i;

    head = GetMeshAttrHeadAMOModelMesh(arg0, 0x10000);
    if (head == 0) {
        return -1;
    }
    p = (s32 *)(head + 0xC);
    for (i = 0; i < arg1; i++) {
        num = *p++;
        p += num * 2;
    }
    return *p;
}

void *GetWeightAMOModelMesh(u8 *arg0, s32 arg1, s32 arg2);
void *GetWeightAMOModelMesh(u8 *arg0, s32 arg1, s32 arg2) {
    u8 *p;
    s32 num;
    s32 i;

    p = GetMeshAttrHeadAMOModelMesh(arg0, 0x10000);
    if (p == 0) {
        return 0;
    }
    p += 0xC;
    for (i = 0; i < arg1; i++) {
        num = *(s32 *)p;
        p += 4;
        p += num * 8;
    }
    if (arg2 >= *(s32 *)p) {
        return 0;
    }
    p += 4;
    p += arg2 * 8;
    return p;
}

static s32 GetMatrixIndexNumAMOModelMesh(u8 *arg0, s32 arg1);
static s32 GetMatrixIndexNumAMOModelMesh(u8 *arg0, s32 arg1) {
    u8 *head;
    s32 *p;
    s32 num;
    s32 i;

    head = GetMeshAttrHeadAMOModelMesh(arg0, 0x20000);
    if (head == 0) {
        return 0;
    }
    p = (s32 *)(head + 0xC);
    for (i = 0; i <= arg1; i++) {
        num = *p++;
        p += num;
    }
    return num;
}

static s32 GetMatrixIndexAMOModelMesh(u8 *arg0, s32 arg1, u32 arg2);
static s32 GetMatrixIndexAMOModelMesh(u8 *arg0, s32 arg1, u32 arg2) {
    u8 *head;
    u32 *p;
    u32 num;
    s32 i;

    head = GetMeshAttrHeadAMOModelMesh(arg0, 0x20000);
    if (head == 0) {
        return 0;
    }
    p = (u32 *)(head + 0xC);
    for (i = 0; i < arg1; i++) {
        num = *p++;
        p += num;
    }
    if (*p < arg2) {
        return 0;
    }
    return p[arg2 + 1];
}

s32 ConvertModelMeshAMO(void *arg0, u32 *arg1);
s32 plAMOCreateClayFromImage(void *arg0, s32 arg1, s32 arg2);
s32 plAMOCreateClayFromImage(void *arg0, s32 arg1, s32 arg2) {
    void *head;
    u8 *model;

    GetFileHeadAMO(arg1);
    head = GetDataHeadAMO(arg1, 1);
    if (head == 0) {
        return 0;
    }
    if (M2C_FIELD(head, u32 *, 4) <= arg2) {
        return 0;
    }
    if ((model = plAMOGetModelHead(arg1, arg2)) == 0) {
        return 0;
    }
    switch (*model) {
    case 1:
    case 3:
    case 4:
    case 5:
        return 0;
    case 2:
        M2C_FIELD(arg0, s16 *, 0x20) = plAMOGetMaterialListNum(arg1, arg2);
        return ConvertModelMeshAMO(arg0, (u32 *)model);
    }
    return 0;
}

typedef struct {
    u32 flag;
    s32 prim_num;
    u16 *prim;
    s32 format;
    f32 *vertex;
    s32 vertex_num;
    s32 vertex_size;
    s32 prim_size;
} PL_CLAY;
s32 ConvertModelMeshAMO_NormalModel(PL_CLAY *clay, u32 *arg1);
s32 ConvertModelMeshAMO_NormalModel2(PL_CLAY *clay, u32 *arg1);
s32 ConvertModelMeshAMO_WeightModel(PL_CLAY *clay, u32 *arg1);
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

s32 CheckMaterialChangeAMO(void *arg0);
extern void *(*plmalloc)(s32);
s32 ConvertModelMeshAMO_NormalModel2(PL_CLAY *clay, u32 *arg1) {
    s32 size;
    s32 n;
    s32 i;
    u16 *prim;
    s32 total;
    s32 k;
    s32 j;
    s32 num;
    f32 *vtx;
    f32 *src;

    clay->flag = 0x21000;
    clay->prim_num = GetPrimitiveNumAMOModelMesh((u8 *)arg1);
    if (CheckMaterialChangeAMO(arg1) == 1) {
        clay->flag |= 0x400000;
    }
    total = 0;
    for (i = 0; i < clay->prim_num; i++) {
        total += GetPrimVertexNumAMOModelMesh((u8 *)arg1, i);
    }
    size = (clay->prim_num + total) * 2;
    if (clay->flag & 0x400000) {
        size += clay->prim_num * 2;
    }
    if ((clay->prim = plmalloc(size)) == 0) {
        return 0;
    }
    clay->prim_size = size;
    prim = clay->prim;
    for (k = 0; k < clay->prim_num; k++) {
        num = GetPrimVertexNumAMOModelMesh((u8 *)arg1, k);
        *prim = num;
        if (GetPrimCullTypeAMOModelMesh((u8 *)arg1, k) != 0) {
            *prim |= 0x8000;
        } else {
            *prim |= 0x4000;
        }
        prim++;
        if (clay->flag & 0x400000) {
            *prim = GetMaterialIndexAMOModelMesh((u8 *)arg1, k);
            prim++;
        }
        if (clay->flag & 0x1000) {
            for (j = 0; j < num; j++) {
                *prim = GetPrimVertexIndexAMOModelMesh((u8 *)arg1, k, j);
                prim++;
            }
        }
    }
    clay->format = 0x25;
    clay->vertex_num = GetVertexNumAMOModelMesh((u8 *)arg1);
    size = clay->vertex_num * 0x1C;
    if ((clay->vertex = plmalloc(size)) == 0) {
        return 0;
    }
    clay->vertex_size = size;
    vtx = clay->vertex;
    for (n = 0; n < clay->vertex_num; n++) {
        src = GetVertexAMOModelMesh((u8 *)arg1, n);
        vtx[0] = src[0];
        vtx[1] = src[1];
        vtx[2] = src[2];
        src = GetNormalAMOModelMesh((u8 *)arg1, n);
        vtx[3] = src[0];
        vtx[4] = src[1];
        vtx[5] = src[2];
        src = GetVertexColorAMOModelMesh((u8 *)arg1, n);
        *(u32 *)&vtx[6] = ((u32)src[3] << 24) | ((u32)src[0] << 16) | ((u32)src[1] << 8) | (u32)src[2];
        vtx += 7;
    }
    return 1;
}

extern void *(*plmalloc)(s32);
s32 ConvertModelMeshAMO_NormalModel(PL_CLAY *clay, u32 *arg1) {
    s32 size;
    s32 n;
    s32 i;
    u16 *prim;
    s32 total;
    s32 k;
    s32 j;
    s32 num;
    f32 *vtx;
    f32 *src;

    clay->flag = 0x21000;
    clay->prim_num = GetPrimitiveNumAMOModelMesh((u8 *)arg1);
    if (CheckMaterialChangeAMO(arg1) == 1) {
        clay->flag |= 0x400000;
    }
    total = 0;
    for (i = 0; i < clay->prim_num; i++) {
        total += GetPrimVertexNumAMOModelMesh((u8 *)arg1, i);
    }
    size = (clay->prim_num + total) * 2;
    if (clay->flag & 0x400000) {
        size += clay->prim_num * 2;
    }
    if ((clay->prim = plmalloc(size)) == 0) {
        return 0;
    }
    clay->prim_size = size;
    prim = clay->prim;
    for (k = 0; k < clay->prim_num; k++) {
        num = GetPrimVertexNumAMOModelMesh((u8 *)arg1, k);
        *prim = num;
        if (GetPrimCullTypeAMOModelMesh((u8 *)arg1, k) != 0) {
            *prim |= 0x8000;
        } else {
            *prim |= 0x4000;
        }
        prim++;
        if (clay->flag & 0x400000) {
            *prim = GetMaterialIndexAMOModelMesh((u8 *)arg1, k);
            prim++;
        }
        if (clay->flag & 0x1000) {
            for (j = 0; j < num; j++) {
                *prim = GetPrimVertexIndexAMOModelMesh((u8 *)arg1, k, j);
                prim++;
            }
        }
    }
    clay->format = 0x35;
    clay->vertex_num = GetVertexNumAMOModelMesh((u8 *)arg1);
    size = clay->vertex_num * 0x24;
    if ((clay->vertex = plmalloc(size)) == 0) {
        return 0;
    }
    clay->vertex_size = size;
    vtx = clay->vertex;
    for (n = 0; n < clay->vertex_num; n++) {
        src = GetVertexAMOModelMesh((u8 *)arg1, n);
        vtx[0] = src[0];
        vtx[1] = src[1];
        vtx[2] = src[2];
        src = GetNormalAMOModelMesh((u8 *)arg1, n);
        vtx[3] = src[0];
        vtx[4] = src[1];
        vtx[5] = src[2];
        src = GetStAMOModelMesh((u8 *)arg1, n);
        vtx[7] = src[0];
        vtx[8] = src[1];
        src = GetVertexColorAMOModelMesh((u8 *)arg1, n);
        *(u32 *)&vtx[6] = ((u32)src[3] << 24) | ((u32)src[0] << 16) | ((u32)src[1] << 8) | (u32)src[2];
        vtx += 9;
    }
    return 1;
}

typedef struct {
    u32 idx;
    f32 weight;
} AMO_WEIGHT;
s32 fptosi(f32);
s32 ConvertModelMeshAMO_WeightModel(PL_CLAY *clay, u32 *arg1) {
    s32 size;
    s32 weight_num;
    s32 i;
    u32 mtx_num;
    s32 n;
    s32 stride;
    s32 j;
    f32 *vtx;
    s32 num;
    AMO_WEIGHT *weight;
    u32 idx;
    u32 mtx[4];
    u16 *prim;
    f32 *src;
    u32 *packed;
    s32 w;

    clay->flag = 0x21000;
    clay->prim_num = GetPrimitiveNumAMOModelMesh((u8 *)arg1);
    if (CheckMaterialChangeAMO(arg1) == 1) {
        clay->flag |= 0x400000;
    }
    clay->flag |= 0x100000;
    num = 0;
    for (i = 0; i < clay->prim_num; i++) {
        num += GetPrimVertexNumAMOModelMesh((u8 *)arg1, i);
    }
    size = (clay->prim_num + num) * 2;
    if (clay->flag & 0x400000) {
        size += clay->prim_num * 2;
    }
    if (clay->flag & 0x100000) {
        size += clay->prim_num * 4;
    }
    if ((clay->prim = plmalloc(size)) == 0) {
        return 0;
    }
    clay->prim_size = size;
    prim = clay->prim;
    for (i = 0; i < clay->prim_num; i++) {
        num = GetPrimVertexNumAMOModelMesh((u8 *)arg1, i);
        *prim = num;
        if (GetPrimCullTypeAMOModelMesh((u8 *)arg1, i) != 0) {
            *prim |= 0x8000;
        } else {
            *prim |= 0x4000;
        }
        prim++;
        if (clay->flag & 0x400000) {
            *prim = GetMaterialIndexAMOModelMesh((u8 *)arg1, i);
            prim++;
        }
        if (clay->flag & 0x100000) {
            *prim = 0;
            *(u16 *)((s32)prim + 2) = 0;
            mtx_num = GetMatrixIndexNumAMOModelMesh((u8 *)arg1, i);
            if (mtx_num > 4) {
                return 0;
            }
            mtx[0] = mtx[1] = mtx[2] = mtx[3] = 0;
            for (j = 0; j < (s32)mtx_num; j++) {
                mtx[j] = GetMatrixIndexAMOModelMesh((u8 *)arg1, i, j);
            }
            *prim = (mtx[0] << 8) | mtx[1];
            *(u16 *)((s32)prim + 2) = (mtx[2] << 8) | mtx[3];
            prim += 2;
        }
        if (clay->flag & 0x1000) {
            for (j = 0; j < num; j++) {
                *prim = GetPrimVertexIndexAMOModelMesh((u8 *)arg1, i, j);
                prim++;
            }
        }
    }
    clay->format = 0x35;
    clay->format |= 0x200;
    clay->vertex_num = GetVertexNumAMOModelMesh((u8 *)arg1);
    switch (clay->format & 0xF00) {
    case 0x100:
    case 0x200:
    case 0x300:
    case 0x400:
        stride = 0x28;
        break;
    }
    n = stride * clay->vertex_num;
    vtx = plmalloc(n);
    clay->vertex = vtx;
    if (vtx == 0) {
        return 0;
    }
    clay->vertex_size = n;
    vtx = clay->vertex;
    for (n = 0; n < clay->vertex_num; n++) {
        src = GetVertexAMOModelMesh((u8 *)arg1, n);
        vtx[0] = src[0];
        vtx[1] = src[1];
        vtx[2] = src[2];
        src = GetNormalAMOModelMesh((u8 *)arg1, n);
        vtx[3] = src[0];
        vtx[4] = src[1];
        vtx[5] = src[2];
        src = GetStAMOModelMesh((u8 *)arg1, n);
        vtx[7] = src[0];
        vtx[8] = src[1];
        src = GetVertexColorAMOModelMesh((u8 *)arg1, n);
        w = ((u32)src[3] << 24) | ((u32)src[0] << 16) | ((u32)src[1] << 8) | (u32)src[2];
        *(u32 *)&vtx[6] = w;
        packed = (u32 *)&vtx[9];
        *packed = 0;
        weight_num = GetWeightNumAMOModelMesh((u8 *)arg1, n);
        for (w = 0; w < weight_num; w++) {
            weight = GetWeightAMOModelMesh((u8 *)arg1, n, w);
            switch (clay->format & 0xF00) {
            case 0x100: {
                u32 idx = weight->idx;
                u32 val;

                if (idx < 2) {
                    val = fptosi(65535.0f * weight->weight / 100.0f) & 0xFFFF;
                    val <<= 16 - idx * 16;
                    *packed |= val;
                }
                break;
            }
            case 0x200: {
                u32 val;

                idx = weight->idx;
                if (idx < 4) {
                    val = fptosi(255.0f * weight->weight / 100.0f) & 0xFF;
                    val <<= 24 - idx * 8;
                    *packed |= val;
                }
                break;
            }
            case 0x300:
                break;
            case 0x400:
                break;
            }
        }
        vtx += 10;
    }
    return 1;
}

s32 CheckMaterialChangeAMO(void *arg0) {
    s32 i;
    s32 num;
    s32 mat;
    u8 *mesh = arg0;

    num = GetPrimitiveNumAMOModelMesh(mesh);
    mat = GetMaterialIndexAMOModelMesh(mesh, 0);
    for (i = 1; i < num; i++) {
        if (mat != GetMaterialIndexAMOModelMesh(mesh, i)) {
            return 1;
        }
    }
    return 0;
}
