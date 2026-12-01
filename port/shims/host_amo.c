/* Host AMO container parser, MLCLAY converter, and plVertexGetSize
 * (from asm/nonmatchings/convertmodelmeshamo and asm/nonmatchings/plvertexgetsize).
 * convertmodelmeshamo and plvertexgetsize are library TUs not linked into the native game slice. */
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "port_gfx.h"

void *flAllocMemory(int size);

static uint32_t rd32(const void *p) {
    uint32_t v;
    memcpy(&v, p, 4);
    return v;
}

static float rdf32(const void *p) {
    float v;
    memcpy(&v, p, 4);
    return v;
}

static uint32_t fptoui_u32(float f) {
    return (f > 0.0f) ? (uint32_t)f : 0u;
}

const void *GetFileHeadAMO(const void *amo) {
    return amo;
}

const void *GetDataHeadAMO(const void *amo, uint32_t type) {
    const uint8_t *f = (const uint8_t *)GetFileHeadAMO(amo);
    uint32_t n, i;
    const uint8_t *p;
    if (!f || !(rd32(f) & type))
        return NULL;
    n = rd32(f + 4);
    p = f + 0xC;
    for (i = 0; i < n; i++) {
        if (rd32(p) & type)
            return p;
        p += rd32(p + 8);
    }
    return NULL;
}

int plAMOGetModelNum(const void *amo) {
    const uint8_t *d;
    if (!amo || !(rd32(GetFileHeadAMO(amo)) & 1u))
        return 0;
    d = (const uint8_t *)GetDataHeadAMO(amo, 1u);
    return d ? (int)rd32(d + 4) : 0;
}

const void *plAMOGetModelHead(const void *amo, int idx) {
    const uint8_t *d = (const uint8_t *)GetDataHeadAMO(GetFileHeadAMO(amo), 1u);
    const uint8_t *p;
    int i;
    if (!d || (uint32_t)idx >= rd32(d + 4))
        return NULL;
    p = d + 0xC;
    for (i = 0; i < idx; i++)
        p += rd32(p + 8);
    return p;
}

int plAMOGetMaterialNum(const void *amo) {
    const uint8_t *d;
    if (!amo || !(rd32(GetFileHeadAMO(amo)) & 2u))
        return 0;
    d = (const uint8_t *)GetDataHeadAMO(amo, 2u);
    return d ? (int)rd32(d + 4) : 0;
}

const void *plAMOGetMaterialData(const void *amo, int idx) {
    const uint8_t *d = (const uint8_t *)GetDataHeadAMO(GetFileHeadAMO(amo), 2u);
    const uint8_t *p;
    int i;
    if (!d || (uint32_t)idx >= rd32(d + 4))
        return NULL;
    p = d + 0xC;
    for (i = 0; i < idx; i++)
        p += rd32(p + 8);
    return p + 0xC;
}

const void *plAMOGetTextureData(const void *amo, int idx) {
    const uint8_t *d = (const uint8_t *)GetDataHeadAMO(GetFileHeadAMO(amo), 4u);
    const uint8_t *p;
    int i;
    if (!d || (uint32_t)idx >= rd32(d + 4))
        return NULL;
    p = d + 0xC;
    for (i = 0; i < idx; i++)
        p += rd32(p + 8);
    return p + 0xC;
}

int plAMOSetMaterialData(const void *amo, int idx, void *dst) {
    const uint8_t *src = (const uint8_t *)plAMOGetMaterialData(amo, idx);
    uint8_t *d = (uint8_t *)dst;
    int32_t tex = 0;
    int32_t shininess;
    if (!src || !d)
        return 0;
    memset(d, 0, 0x4C);
    if (rd32(src + 0x34) != 0) {
        int32_t tex_idx = (int32_t)rd32(src + 0x100);
        const void *tp = plAMOGetTextureData(amo, tex_idx);
        if (tp)
            tex = (int32_t)rd32(tp);
    }
    memcpy(d + 0x44, &tex, 4);
    memcpy(d + 0x04, src + 0x10, 16);
    memcpy(d + 0x14, src + 0x20, 16);
    memcpy(d + 0x24, src + 0x00, 16);
    shininess = (int32_t)rdf32(src + 0x30);
    memcpy(d + 0x48, &shininess, 4);
    return 1;
}

const void *GetMeshAttrHeadAMOModelMesh(const void *mesh, uint32_t attr) {
    const uint8_t *m = (const uint8_t *)mesh;
    uint32_t n, i;
    const uint8_t *p;
    if (!m || !(rd32(m) & attr))
        return NULL;
    n = rd32(m + 4);
    p = m + 0xC;
    for (i = 0; i < n; i++) {
        if (rd32(p) == attr)
            return p;
        p += rd32(p + 8);
    }
    return NULL;
}

int plAMOGetMaterialListNum(const void *amo, int idx) {
    const uint8_t *m = (const uint8_t *)plAMOGetModelHead(amo, idx);
    const uint8_t *a;
    if (!m || m[0] != 2)
        return 0;
    a = (const uint8_t *)GetMeshAttrHeadAMOModelMesh(m, 0x200u);
    return a ? (int)rd32(a + 4) : 0;
}

int plAMOGetMaterialList(const void *amo, int idx, void *out) {
    const uint8_t *m = (const uint8_t *)plAMOGetModelHead(amo, idx);
    const uint8_t *a;
    uint32_t n;
    if (!m || m[0] != 2)
        return 0;
    a = (const uint8_t *)GetMeshAttrHeadAMOModelMesh(m, 0x200u);
    if (!a)
        return 0;
    n = rd32(a + 4);
    memcpy(out, a + 0xC, (size_t)n * 4);
    return 1;
}

int GetPrimitiveNumAMOModelMesh(const void *mesh) {
    const uint8_t *a = (const uint8_t *)GetMeshAttrHeadAMOModelMesh(mesh, 0x100u);
    return a ? (int)rd32(a + 4) : -1;
}

int GetVertexNumAMOModelMesh(const void *mesh) {
    const uint8_t *a = (const uint8_t *)GetMeshAttrHeadAMOModelMesh(mesh, 0x800u);
    return a ? (int)rd32(a + 4) : -1;
}

int GetMaterialIndexAMOModelMesh(const void *mesh, int prim) {
    const uint8_t *a = (const uint8_t *)GetMeshAttrHeadAMOModelMesh(mesh, 0x400u);
    return a ? (int)rd32(a + 0xC + (size_t)prim * 4) : -1;
}

static const uint8_t *amo_prim_ptr(const void *mesh, int prim) {
    const uint8_t *a = (const uint8_t *)GetMeshAttrHeadAMOModelMesh(mesh, 0x100u);
    const uint8_t *p;
    int i;
    if (!a || prim < 0)
        return NULL;
    p = a + 0xC;
    for (i = 0; i < prim; i++)
        p += 4 + (size_t)(rd32(p) & 0x7FFFFFFFu) * 4;
    return p;
}

int GetPrimVertexNumAMOModelMesh(const void *mesh, int prim) {
    const uint8_t *p = amo_prim_ptr(mesh, prim);
    return p ? (int)(rd32(p) & 0x7FFFFFFFu) : -1;
}

int GetPrimCullTypeAMOModelMesh(const void *mesh, int prim) {
    const uint8_t *p = amo_prim_ptr(mesh, prim);
    return p ? (int)((rd32(p) >> 31) & 1u) : -1;
}

int GetPrimVertexIndexAMOModelMesh(const void *mesh, int prim, int idx) {
    const uint8_t *p = amo_prim_ptr(mesh, prim);
    uint32_t n;
    if (!p)
        return -1;
    n = rd32(p) & 0x7FFFFFFFu;
    if ((uint32_t)idx >= n)
        return -1;
    return (int)rd32(p + 4 + (size_t)idx * 4);
}

const void *GetVertexAMOModelMesh(const void *mesh, int idx) {
    const uint8_t *a = (const uint8_t *)GetMeshAttrHeadAMOModelMesh(mesh, 0x800u);
    return a ? (a + 0xC + (size_t)idx * 12) : NULL;
}

const void *GetNormalAMOModelMesh(const void *mesh, int idx) {
    const uint8_t *a = (const uint8_t *)GetMeshAttrHeadAMOModelMesh(mesh, 0x1000u);
    return a ? (a + 0xC + (size_t)idx * 12) : NULL;
}

const void *GetStAMOModelMesh(const void *mesh, int idx) {
    const uint8_t *a = (const uint8_t *)GetMeshAttrHeadAMOModelMesh(mesh, 0x4000u);
    return a ? (a + 0xC + (size_t)idx * 8) : NULL;
}

const void *GetVertexColorAMOModelMesh(const void *mesh, int idx) {
    const uint8_t *a = (const uint8_t *)GetMeshAttrHeadAMOModelMesh(mesh, 0x8000u);
    return a ? (a + 0xC + (size_t)idx * 16) : NULL;
}

static const uint8_t *amo_weight_ptr(const void *mesh, int vtx) {
    const uint8_t *a = (const uint8_t *)GetMeshAttrHeadAMOModelMesh(mesh, 0x10000u);
    const uint8_t *p;
    int i;
    if (!a || vtx < 0)
        return NULL;
    p = a + 0xC;
    for (i = 0; i < vtx; i++)
        p += 4 + (size_t)rd32(p) * 8;
    return p;
}

int GetWeightNumAMOModelMesh(const void *mesh, int vtx) {
    const uint8_t *p = amo_weight_ptr(mesh, vtx);
    return p ? (int)rd32(p) : -1;
}

const void *GetWeightAMOModelMesh(const void *mesh, int vtx, int idx) {
    const uint8_t *p = amo_weight_ptr(mesh, vtx);
    if (!p || (uint32_t)idx >= rd32(p))
        return NULL;
    return p + 4 + (size_t)idx * 8;
}

static const uint8_t *amo_matidx_ptr(const void *mesh, int prim) {
    const uint8_t *a = (const uint8_t *)GetMeshAttrHeadAMOModelMesh(mesh, 0x20000u);
    const uint8_t *p;
    int i;
    if (!a || prim < 0)
        return NULL;
    p = a + 0xC;
    for (i = 0; i < prim; i++)
        p += 4 + (size_t)rd32(p) * 4;
    return p;
}

int GetMatrixIndexNumAMOModelMesh(const void *mesh, int prim) {
    const uint8_t *p = amo_matidx_ptr(mesh, prim);
    return p ? (int)rd32(p) : 0;
}

int GetMatrixIndexAMOModelMesh(const void *mesh, int prim, int idx) {
    const uint8_t *p = amo_matidx_ptr(mesh, prim);
    if (!p || (uint32_t)idx >= rd32(p))
        return 0;
    return (int)rd32(p + 4 + (size_t)idx * 4);
}

int CheckMaterialChangeAMO(const void *mesh) {
    int n = GetPrimitiveNumAMOModelMesh(mesh);
    int m0 = GetMaterialIndexAMOModelMesh(mesh, 0);
    int i;
    if (n < 2)
        return 0;
    for (i = 1; i < n; i++) {
        if (GetMaterialIndexAMOModelMesh(mesh, i) != m0)
            return 1;
    }
    return 0;
}

static uint32_t pack_vtx_color(const void *mesh, int idx) {
    const uint8_t *c = (const uint8_t *)GetVertexColorAMOModelMesh(mesh, idx);
    uint32_t a = fptoui_u32(rdf32(c + 0xC));
    uint32_t r = fptoui_u32(rdf32(c + 0x0));
    uint32_t g = fptoui_u32(rdf32(c + 0x4));
    uint32_t b = fptoui_u32(rdf32(c + 0x8));
    return (a << 24) | (r << 16) | (g << 8) | b;
}

static int build_strip_stream(FLMLClay *ml, const void *mesh, int has_weights) {
    int nprim = ml->nprim;
    int total_idx = 0;
    int pbytes;
    uint16_t *dst;
    int i, j;

    for (i = 0; i < nprim; i++)
        total_idx += GetPrimVertexNumAMOModelMesh(mesh, i);

    pbytes = (nprim + total_idx) * 2;
    if (ml->type & 0x400000u)
        pbytes += nprim * 2;
    if (ml->type & 0x100000u)
        pbytes += nprim * 4;

    ml->prims = flAllocMemory(pbytes);
    if (!ml->prims)
        return 0;
    ml->pbytes = pbytes;

    dst = (uint16_t *)ml->prims;
    for (i = 0; i < nprim; i++) {
        int nv = GetPrimVertexNumAMOModelMesh(mesh, i);
        int cull = GetPrimCullTypeAMOModelMesh(mesh, i);
        *dst++ = (uint16_t)(nv | (cull ? 0x8000 : 0x4000));
        if (ml->type & 0x400000u)
            *dst++ = (uint16_t)GetMaterialIndexAMOModelMesh(mesh, i);
        if (has_weights && (ml->type & 0x100000u)) {
            uint32_t nm = (uint32_t)GetMatrixIndexNumAMOModelMesh(mesh, i);
            uint32_t mat[4] = { 0, 0, 0, 0 };
            uint32_t k;
            if (nm >= 5u)
                return 0;
            for (k = 0; k < nm; k++)
                mat[k] = (uint32_t)GetMatrixIndexAMOModelMesh(mesh, i, (int)k);
            *dst++ = (uint16_t)(((mat[0] & 0xFFFFu) << 8) | (mat[1] & 0xFFFFu));
            *dst++ = (uint16_t)(((mat[2] & 0xFFFFu) << 8) | (mat[3] & 0xFFFFu));
        }
        if (ml->type & 0x1000u) {
            for (j = 0; j < nv; j++)
                *dst++ = (uint16_t)GetPrimVertexIndexAMOModelMesh(mesh, i, j);
        }
    }
    return 1;
}

static int convert_normal_common(FLMLClay *ml, const void *mesh, uint32_t kind, int has_st) {
    int nvert, vbytes, i;
    uint8_t *dst;
    int stride = has_st ? 0x24 : 0x1C;

    ml->type = 0x21000u;
    ml->nprim = GetPrimitiveNumAMOModelMesh(mesh);
    if (CheckMaterialChangeAMO(mesh) == 1)
        ml->type |= 0x400000u;

    if (!build_strip_stream(ml, mesh, 0))
        return 0;

    ml->kind = kind;
    nvert = GetVertexNumAMOModelMesh(mesh);
    ml->nvert = nvert;
    vbytes = nvert * stride;
    ml->verts = flAllocMemory(vbytes);
    if (!ml->verts)
        return 0;
    ml->vbytes = vbytes;

    dst = (uint8_t *)ml->verts;
    for (i = 0; i < nvert; i++) {
        uint32_t col = pack_vtx_color(mesh, i);
        memcpy(dst + 0x00, GetVertexAMOModelMesh(mesh, i), 12);
        memcpy(dst + 0x0C, GetNormalAMOModelMesh(mesh, i), 12);
        memcpy(dst + 0x18, &col, 4);
        if (has_st)
            memcpy(dst + 0x1C, GetStAMOModelMesh(mesh, i), 8);
        dst += stride;
    }
    return 1;
}

int ConvertModelMeshAMO_NormalModel(FLMLClay *ml, const void *mesh) {
    return convert_normal_common(ml, mesh, 0x35u, 1);
}

int ConvertModelMeshAMO_NormalModel2(FLMLClay *ml, const void *mesh) {
    return convert_normal_common(ml, mesh, 0x25u, 0);
}

int ConvertModelMeshAMO_WeightModel(FLMLClay *ml, const void *mesh) {
    int nvert, vbytes, i, k;
    int stride = 0x28;
    uint8_t *dst;

    ml->type = 0x21000u;
    ml->nprim = GetPrimitiveNumAMOModelMesh(mesh);
    if (CheckMaterialChangeAMO(mesh) == 1)
        ml->type |= 0x400000u;
    ml->type |= 0x100000u;

    if (!build_strip_stream(ml, mesh, 1))
        return 0;

    ml->kind = 0x235u;
    nvert = GetVertexNumAMOModelMesh(mesh);
    ml->nvert = nvert;
    vbytes = nvert * stride;
    ml->verts = flAllocMemory(vbytes);
    if (!ml->verts)
        return 0;
    ml->vbytes = vbytes;

    dst = (uint8_t *)ml->verts;
    for (i = 0; i < nvert; i++) {
        uint32_t col = pack_vtx_color(mesh, i);
        uint32_t weights = 0;
        int nw = GetWeightNumAMOModelMesh(mesh, i);
        memcpy(dst + 0x00, GetVertexAMOModelMesh(mesh, i), 12);
        memcpy(dst + 0x0C, GetNormalAMOModelMesh(mesh, i), 12);
        memcpy(dst + 0x1C, GetStAMOModelMesh(mesh, i), 8);
        memcpy(dst + 0x18, &col, 4);
        for (k = 0; k < nw; k++) {
            const uint8_t *w = (const uint8_t *)GetWeightAMOModelMesh(mesh, i, k);
            uint32_t bone = rd32(w);
            if (bone < 4u) {
                int32_t iv = (int32_t)(255.0f * rdf32(w + 4) / 100.0f);
                weights |= ((uint32_t)iv & 0xFFu) << (24u - bone * 8u);
            }
        }
        memcpy(dst + 0x24, &weights, 4);
        dst += stride;
    }
    return 1;
}

int ConvertModelMeshAMO(FLMLClay *ml, const void *mesh) {
    switch (rd32(mesh) & 0xFFF3FF00u) {
    case 0xDF00u:
        return ConvertModelMeshAMO_NormalModel(ml, mesh);
    case 0x9F00u:
        return ConvertModelMeshAMO_NormalModel2(ml, mesh);
    case 0x3DF00u:
        return ConvertModelMeshAMO_WeightModel(ml, mesh);
    }
    return 0;
}

int plAMOCreateClayFromImage(FLMLClay *ml, const void *amo, int idx) {
    const uint8_t *d = (const uint8_t *)GetDataHeadAMO(GetFileHeadAMO(amo), 1u);
    const uint8_t *m;
    if (!d || (uint32_t)idx >= rd32(d + 4))
        return 0;
    m = (const uint8_t *)plAMOGetModelHead(amo, idx);
    if (!m || m[0] != 2)
        return 0;
    ml->nmatlist = (int16_t)plAMOGetMaterialListNum(amo, idx);
    return ConvertModelMeshAMO(ml, m);
}

int plVertexGetSize(const void *kind_ptr) {
    const uint32_t *p = (const uint32_t *)kind_ptr;
    uint32_t kind = p[0];
    int32_t nvert = (int32_t)p[2];
    int stride = 0;
    uint32_t bone_fmt;
    if (kind & 0x1u)
        stride += 0xC;
    if (kind & 0x4u)
        stride += 0xC;
    if (kind & 0x20u)
        stride += 0x4;
    if (kind & 0x10u)
        stride += 0x8;
    if (kind & 0x80u)
        stride += 0x10;
    bone_fmt = kind & 0xF00u;
    if (bone_fmt == 0x100u || bone_fmt == 0x200u)
        stride += 0x4;
    if (kind & 0x8u) {
        fprintf(stderr, "plVertexGetSize: unsupported flag 0x8\n");
        return 0;
    }
    return stride * nvert;
}
