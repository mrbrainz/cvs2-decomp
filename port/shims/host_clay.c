/* flib clay (model) pipeline (FLIB.md "Clay pipeline"), from asm/nonmatchings/flps2setmaterialdata (flCreateClayHandle,
 * flExecuteClay, flPS2CreateClay, flPS2GetMLCLAY, flPS2GetClaySize, flPS2ClayMakeTextureList, flPS2SetMaterialData*),
 * flreleaseclayhandle (flReleaseClayHandle, flCompactClay, flPS2SetShaderParam), flps2addmatrix (flPS2AddMatrix_00xx)
 * and convertmodelmeshamo (ConvertModelMeshAMO_NormalModel/2: the MLCLAY producer).
 *
 * On the PS2 a clay is a VU1 program: flPS2SetShaderParam picks a shader descriptor (param_XXXX_YYYY: VU1 microcode,
 * AddMatrix uploader, material packet type) from the render state and model kind, flPS2ConvClayData packs the strips
 * into VIF packets, and flExecuteClay queues the material packets + the AddMatrix matrices + the clay for VU1, which
 * transforms, lights, clips and kicks GIF triangles. The host keeps the MLCLAY (strips + 0x24-byte vertices) and does
 * the VU1 part on the CPU with port_draw_triangle: transform per the AddMatrix uploads (flMATRIX[0] * flMATRIX[33] *
 * flPS2VIEWPROJ for clip, * flACRVIEWPROJ for screen), materials from flMATERIAL[], textures from material +0x44.
 * The VU1 microcode was not read: lighting, culling and clipping below are UNVERIFIED approximations. */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port_gfx.h"

typedef float FMATRIX[4][4];
extern FMATRIX flMATRIX[35], flPS2VIEWPROJ, flACRVIEWPROJ;
extern unsigned flAmbient;
extern unsigned char flPs2State[0x420];
extern unsigned char flMATERIAL[32][0x4C], flLIGHT[3][0x5C];
void flmatMul(FMATRIX d, FMATRIX a, FMATRIX b);
int flPS2GetSystemMemoryHandle(int size, int type);
void *flPS2GetSystemBuffAdrs(int h);
int flPS2ReleaseSystemMemory(int h);

static FLClay clay[FL_CLAY_MAX];
static float st_off(int off) { int v; memcpy(&v, flPs2State + off, 4); return (float)v; }

FLClay *port_clay(unsigned h) { return (h && h <= FL_CLAY_MAX && clay[h - 1].type) ? &clay[h - 1] : 0; }

/* flPS2GetClaySize: walks the strips; counts triangles (+0x30, sum n-2), strip vertices (+0x34) and material
   changes (+0x38); the distinct material ids (< 32) go to +0x50 in ascending order, their count to +0x28.
   Header u16: n = & 0x3FFF, 0x8000 culled / 0x4000 not; then u16 material if type & 0x400000, 4 bytes if
   type & 0x100000 (weight models), u16 idx[n] if type & 0x1000. Host: no DMA size or VU buffers. */
static void clay_size(FLClay *c) {
    const uint16_t *p = c->ml.prims;
    char used[32];
    int i, mat = 0, last = -1;
    memset(used, 0, sizeof used);
    c->ntri = c->nidx = c->nmatchg = 0;
    for (i = 0; i < c->ml.nprim; i++) {
        int n = p[0] & 0x3FFF;
        c->nidx += n;
        c->ntri += n - 2;
        p++;
        if (c->ml.type & 0x400000) mat = *p++;
        if (c->ml.type & 0x100000) p += 2;
        if (c->ml.type & 0x1000) p += n;
        if (mat != last) { last = mat; c->nmatchg++; if (mat < 32) used[mat] = 1; }
    }
    c->nmat = 0;
    for (i = 0; i < 32; i++)
        if (used[i]) c->mat[c->nmat++] = (unsigned char)i;
}

/* flPS2ClayMakeTextureList: per material the texture handle at flMATERIAL[m]+0x44 (+0x70[i]); distinct non-zero
   handles go to +0xF0, except handles whose texture (or, when indexed, palette) entry has flags == 3. */
static void clay_texlist(FLClay *c) {
    int i, j;
    c->ntex = 0;
    for (i = 0; i < c->nmat; i++) {
        unsigned h, ti, pi;
        memcpy(&h, c->mats[i] + 0x44, 4);
        c->mtex[i] = h;
        if (!h) continue;
        for (j = 0; j < c->ntex && c->tex[j] != h; j++) {}
        if (j < c->ntex) continue;
        ti = h & 0xFFFF; pi = h >> 16;
        if (ti && ti <= FL_TEXTURE_MAX && flTexture[ti - 1].flags == 3 &&
            (!pi || (pi <= FL_TEXTURE_MAX && flPalette[pi - 1].flags == 3)))
            continue;
        c->tex[c->ntex++] = h;
    }
}
static void clay_materials(FLClay *c) {
    int i;
    for (i = 0; i < c->nmat; i++) memcpy(c->mats[i], flMATERIAL[c->mat[i]], 0x4C);
    clay_texlist(c);
}

/* flCreateClayHandle(ml, flags): first free of 0x400 entries (+4 == 0; 0x170 bytes on the PS2), cleared; +0 flags,
   +4 ml->type, +8 ml->kind, +0xC flSystemRenderState. Without flags & 4 the MLCLAY is copied into a system-memory
   handle (0x24 header at +0, strips at +0x30, vertices after the strips 16-aligned; +0x10 size, +0x14 handle) and
   later read back through flPS2GetMLCLAY; with flags & 4 the caller's buffers are used in place. Then flPS2CreateClay
   (shader select + sizes + VU packets: 0 -> release, return 0), material packets, texture list; returns index+1.
   Host: no shader table (every state is accepted; lighting = state bit 0x100, see port_clay_draw). */
unsigned flCreateClayHandle(const FLMLClay *ml, unsigned flags) {
    FLClay *c;
    int i;
    for (i = 0; i < FL_CLAY_MAX && clay[i].type; i++) {}
    if (i == FL_CLAY_MAX) return 0;   /* PS2: index 0x400 overruns the table */
    c = &clay[i];
    memset(c, 0, sizeof *c);
    c->flags = flags;
    c->type = ml->type;
    c->kind = ml->kind;
    c->state = flSystemRenderState;
    c->ml = *ml;
    if (!(flags & 4)) {
        int pb = (ml->pbytes + 15) & ~15, vb = (ml->vbytes + 15) & ~15;
        unsigned char *p;
        c->size = 0x30 + pb + vb;
        c->mem = flPS2GetSystemMemoryHandle(c->size, 3);
        p = flPS2GetSystemBuffAdrs(c->mem);
        if (!p) { flReleaseClayHandle(i + 1); return 0; }
        memcpy(p + 0x30, ml->prims, (size_t)ml->pbytes);
        memcpy(p + 0x30 + pb, ml->verts, (size_t)ml->vbytes);
        c->ml.prims = p + 0x30;
        c->ml.verts = p + 0x30 + pb;
    }
    if (!c->ml.prims || !c->ml.verts) { flReleaseClayHandle(i + 1); return 0; }
    c->shader = 0;
    clay_size(c);
    clay_materials(c);
    return (unsigned)i + 1;
}

/* flReleaseClayHandle: 0 if the entry is free, else frees handles +0x14/+0x1C/+0x20/+0x24, clears it, 1. */
int flReleaseClayHandle(unsigned h) {
    FLClay *c = port_clay(h);
    if (!c) return 0;
    if (c->mem) flPS2ReleaseSystemMemory(c->mem);
    memset(c, 0, sizeof *c);
    return 1;
}
int flCompactClay(void) { return 1; }

/* ---- host VU1 stand-in ---- */
static float fbyte(unsigned v, int sh) { return (float)((v >> sh) & 0xFF) / 255.0f; }
static float rdf(const unsigned char *p, int off) { float f; memcpy(&f, p + off, 4); return f; }
static void vmul(float d[4], const float v[4], FMATRIX m) {   /* row vector: d = v * m */
    int j;
    for (j = 0; j < 4; j++) d[j] = v[0] * m[0][j] + v[1] * m[1][j] + v[2] * m[2][j] + v[3] * m[3][j];
}
static unsigned char cbyte(float f) { f *= 128.0f; return (unsigned char)(f < 0 ? 0 : f > 255 ? 255 : f + 0.5f); }

typedef struct { int ok; PortVtx v; } XV;

/* Transform + light one vertex. Screen x/y = v * W * flACRVIEWPROJ / w (as flvecrRotTransPers), GS Z from the
   clip-space z / w through flPS2ConvScreenFZ, q = 1/w. Colour (UNVERIFIED, VU1 not read): vertex RGBA/255 *
   material +0x04 (diffuse RGBA) * light, light = 1 when unlit, else flAmbient RGB/255 + sum of max(0, n . -dir)
   * flLIGHT[i]+0x04 RGB over the 3 lights, with the light directions taken into object space through W's 3x3
   (AddMatrix_0000: -flLIGHT+0x34 * transpose(world)). 0x80 = 1.0 like the 2D path. */
static XV xform(const FLClay *c, const unsigned char *vx, FMATRIX clipm, FMATRIX scrm, const float ldir[3][3],
                const unsigned char *mat, int lit) {
    XV r;
    float p[4], cl[4], sc[4], col[4], l[3];
    unsigned argb;
    int i;
    memset(&r, 0, sizeof r);
    p[0] = rdf(vx, 0); p[1] = rdf(vx, 4); p[2] = rdf(vx, 8); p[3] = 1.0f;
    vmul(cl, p, clipm);
    vmul(sc, p, scrm);
    if (cl[3] <= 0.0f || sc[3] == 0.0f) return r;   /* behind the eye: dropped (VU1 clipping not emulated) */
    r.ok = 1;
    r.v.x = sc[0] / sc[3] - st_off(0x38C);   /* frame pixels, as the 2D path */
    r.v.y = sc[1] / sc[3] - st_off(0x390);
    r.v.z = flPS2ConvScreenFZ(cl[2] / cl[3]);
    r.v.q = 1.0f / cl[3];
    if (c->kind == FL_CLAY_KIND_ST) { r.v.s = rdf(vx, 0x1C); r.v.t = rdf(vx, 0x20); }
    memcpy(&argb, vx + 0x18, 4);
    l[0] = l[1] = l[2] = 1.0f;
    if (lit) {
        float n[3];
        n[0] = rdf(vx, 0xC); n[1] = rdf(vx, 0x10); n[2] = rdf(vx, 0x14);
        l[0] = fbyte(flAmbient, 16); l[1] = fbyte(flAmbient, 8); l[2] = fbyte(flAmbient, 0);
        for (i = 0; i < 3; i++) {
            float d = n[0] * ldir[i][0] + n[1] * ldir[i][1] + n[2] * ldir[i][2];
            if (d > 0) {
                l[0] += d * rdf(flLIGHT[i], 4); l[1] += d * rdf(flLIGHT[i], 8); l[2] += d * rdf(flLIGHT[i], 0xC);
            }
        }
    }
    col[0] = fbyte(argb, 16) * rdf(mat, 4) * l[0];
    col[1] = fbyte(argb, 8) * rdf(mat, 8) * l[1];
    col[2] = fbyte(argb, 0) * rdf(mat, 0xC) * l[2];
    col[3] = fbyte(argb, 24) * rdf(mat, 0x10);
    for (i = 0; i < 4; i++) r.v.c[i] = cbyte(col[i]);
    return r;
}

/* Draws clay h with the current matrices/lights. Strips: triangle k = (k, k+1, k+2), odd ones re-wound; a strip whose
   header has 0x8000 drops back faces (keeps triangles that are counter-clockwise on screen with y up, i.e. GL front faces;
   UNVERIFIED: VU1 culling not read), 0x4000 draws both.
   Without type & 0x1000 the strip vertices are consecutive. Weight models (0x100000) use flMATRIX[0] only. */
static void clay_draw(FLClay *c) {
    FMATRIX w, clipm, scrm;
    float ldir[3][3];
    const uint16_t *p = c->ml.prims;
    const unsigned char *verts = c->ml.verts;
    unsigned char sampler[256];
    int lit = (c->state & 0x100) != 0, i, k, next = 0, mat = 0;
    flmatMul(w, flMATRIX[0], flMATRIX[33]);
    flmatMul(clipm, w, flPS2VIEWPROJ);
    flmatMul(scrm, w, flACRVIEWPROJ);
    for (i = 0; i < 3; i++) {   /* -dir * transpose(world 3x3), normalised */
        float d[3], len;
        int j;
        for (j = 0; j < 3; j++)
            d[j] = -(rdf(flLIGHT[i], 0x34) * flMATRIX[0][j][0] + rdf(flLIGHT[i], 0x38) * flMATRIX[0][j][1] +
                     rdf(flLIGHT[i], 0x3C) * flMATRIX[0][j][2]);
        len = d[0] * d[0] + d[1] * d[1] + d[2] * d[2];
        len = len > 0 ? 1.0f / sqrtf(len) : 0;
        for (j = 0; j < 3; j++) ldir[i][j] = d[j] * len;
    }
    for (i = 0; i < c->ml.nprim; i++) {
        int n = p[0] & 0x3FFF, cull = (p[0] & 0x8000) != 0, m, tex = 0;
        const uint16_t *idx;
        const unsigned char *md;
        p++;
        if (c->ml.type & 0x400000) mat = *p++;
        if (c->ml.type & 0x100000) p += 2;
        idx = (c->ml.type & 0x1000) ? p : 0;
        if (idx) p += n;
        for (m = 0; m < c->nmat && c->mat[m] != mat; m++) {}
        md = (c->flags & 2) && m < c->nmat ? c->mats[m] : flMATERIAL[mat & 31];
        if (c->kind == FL_CLAY_KIND_ST) {
            unsigned th;
            memcpy(&th, md + 0x44, 4);
            tex = port_sampler_size() <= sizeof sampler && port_bind_texture(th, sampler);
        }
        for (k = 0; k + 2 < n; k++) {
            XV t[3];
            PortVtx v[3];
            int j;
            for (j = 0; j < 3; j++) {
                int vi = idx ? idx[k + j] : next + k + j;
                if (vi >= c->ml.nvert) break;
                t[j] = xform(c, verts + (size_t)vi * 0x24, clipm, scrm, (const float (*)[3])ldir, md, lit);
                if (!t[j].ok) break;
            }
            if (j < 3) continue;
            if (k & 1) { v[0] = t[1].v; v[1] = t[0].v; } else { v[0] = t[0].v; v[1] = t[1].v; }
            v[2] = t[2].v;
            if (cull && (v[1].x - v[0].x) * (v[2].y - v[0].y) - (v[1].y - v[0].y) * (v[2].x - v[0].x) > 0) continue;
            port_draw_triangle(v, tex ? sampler : 0);
        }
        if (!idx) next += n;
    }
}

/* flExecuteClay(h): without flags & 4, a render-state change since the last call re-creates the clay (new shader,
   sizes, material packets; host: new state snapshot, material list, flags & 2 snapshot). Material packets are
   rebuilt from flMATERIAL each call unless flags & 2 (built once). A non-empty texture list goes through
   flReloadTexture. Then AddMatrix + the clay kick; flMATRIXFLAG = 0. Returns 1 (0 if the re-create fails). */
int flExecuteClay(unsigned h) {
    FLClay *c = port_clay(h);
    if (!c) return 0;
    if (!(c->flags & 4) && c->state != flSystemRenderState) {
        c->state = flSystemRenderState;
        clay_size(c);
        clay_materials(c);
    } else if (!(c->flags & 2))
        clay_materials(c);
    if (c->ntex) flReloadTexture(c->ntex, c->tex);
    clay_draw(c);
    flMATRIXFLAG = 0;
    return 1;
}
