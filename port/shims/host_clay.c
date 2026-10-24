/* flib clay (model) pipeline (FLIB.md "Clay pipeline"), from asm/nonmatchings/flps2setmaterialdata (flCreateClayHandle,
 * flExecuteClay, flPS2CreateClay, flPS2GetMLCLAY, flPS2GetClaySize, flPS2ClayMakeTextureList, flPS2SetMaterialData*),
 * flreleaseclayhandle (flReleaseClayHandle, flCompactClay, flPS2SetShaderParam), flps2addmatrix (flPS2AddMatrix_00xx)
 * and convertmodelmeshamo (ConvertModelMeshAMO_NormalModel/2: the MLCLAY producer).
 *
 * On the PS2 a clay is a VU1 program: flPS2SetShaderParam picks a shader descriptor (param_XXXX_YYYY: VU1 microcode,
 * AddMatrix uploader, material packet type) from the render state and model kind, flPS2ConvClayData packs the strips
 * into VIF packets, and flExecuteClay queues the material packets + the AddMatrix matrices + the clay for VU1, which
 * transforms, lights, clip-rejects and kicks GIF triangle strips. The host keeps the MLCLAY and runs the VU1 programs
 * as C (vu1_* below, read from the microcode with tools/vudis.py: FLIB.md "VU1 microcode") into port_draw_triangle.
 * Decoded exactly: the four base families (render state 0x102/0x100/0x2/0x0, param_0001/0008/0010/000f, kinds
 * 0x25/0x35); the other shaders are mapped onto them (UNVERIFIED). */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port_gfx.h"

typedef float FMATRIX[4][4];
extern FMATRIX flMATRIX[35], flPS2VIEWPROJ, flPS2CLIPPROJ;
extern unsigned flAmbient;
extern unsigned char flPs2State[0x420];
extern unsigned char flMATERIAL[32][0x4C], flLIGHT[3][0x5C];
void flmatMul(FMATRIX d, FMATRIX a, FMATRIX b);
int flPS2GetSystemMemoryHandle(int size, int type);
void *flPS2GetSystemBuffAdrs(int h);
int flPS2ReleaseSystemMemory(int h);

static FLClay clay[FL_CLAY_MAX];
static int clay_shader(unsigned state, unsigned type, unsigned kind);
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
   Host: no VU packets; the shader id is kept for flExecuteClay's family choice (clay_draw). */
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
    c->shader = clay_shader(c->state, c->type, c->kind);
    if (c->shader < 0) { flReleaseClayHandle(i + 1); return 0; }   /* flPS2SetShaderParam: no descriptor */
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

/* ---- VU1 microcode in C (FLIB.md "Clay pipeline", "VU1 microcode"; tools/vudis.py --chain <desc+0>) ----
   flPS2SetShaderParam: key = render state & 0xFFFFFF (top byte 0; 1 and 6 pick one shader each), then type | kind.
   Returns the shader id (+0x3C) or -1 (no descriptor: flPS2CreateClay fails). */
typedef struct { unsigned key; short id25, id35, id235; } ShaderKey;   /* -1 = that model kind has no shader */
static const ShaderKey shader_keys[] = {
    {0x2C140, -1, 47, -1}, {0x2C040, -1, 46, -1}, {0x28040, -1, 45, -1}, {0x2C000, -1, 44, -1},
    {0x0C000, -1, 42, -1}, {0x2C002, -1, 41, -1}, {0x0C002, -1, 40, -1}, {0x2C100, -1, 39, -1},
    {0x0C100, -1, 38, -1}, {0x2C102, -1, 37, -1}, {0x0C102, -1, 36, -1}, {0x24000, -1, 35, -1},
    {0x04000, -1, 34, -1}, {0x24002, -1, 33, -1}, {0x04002, -1, 32, -1}, {0x24100, -1, 31, -1},
    {0x04100, -1, 30, -1}, {0x24102, -1, 29, -1}, {0x04102, -1, 28, -1}, {0x28002, -1, 27, -1},
    {0x28000, -1, 26, -1}, {0x28100, -1, 25, -1}, {0x08002, -1, 24, -1}, {0x08000, -1, 23, -1},
    {0x08100, -1, 22, -1}, {0x28102, -1, 21, -1}, {0x08102, -1, 20, -1}, {0x00142, -1, 19, -1},
    {0x20002, 18, 17, -1}, {0x20000, 16, 15, -1}, {0x00002, 14, 13, -1}, {0x00000, 12, 11, -1},
    {0x20100, 10, 9, -1},  {0x00100, 8, 7, -1},   {0x00106, -1, 5, 6},   {0x20102, 4, 3, -1},
    {0x00102, 2, 0, 1},
};
static int clay_shader(unsigned state, unsigned type, unsigned kind) {
    unsigned tk = type | kind, top = state & 0xFF000000u, key = state & 0xFFFFFF;
    int i, k25 = tk == 0x21025 || tk == 0x421025, k35 = tk == 0x21035 || tk == 0x421035,
        k235 = tk == 0x121235 || tk == 0x521235;
    if (top == 0x1000000) return k25 ? 48 : -1;     /* param_0100_0006 (AddMatrix_000C) */
    if (top == 0x6000000) return k235 ? 49 : -1;    /* param_0500_0004 (AddMatrix_000D) */
    if (top) return -1;
    for (i = 0; i < (int)(sizeof shader_keys / sizeof shader_keys[0]); i++)
        if (shader_keys[i].key == key)
            return k25 ? shader_keys[i].id25 : k35 ? shader_keys[i].id35 : k235 ? shader_keys[i].id235 : -1;
    return -1;
}

static float rdf(const unsigned char *p, int off) { float f; memcpy(&f, p + off, 4); return f; }
static float minf(float a, float b) { return a < b ? a : b; }   /* VU MINI */
static void vmul(float d[4], const float v[4], FMATRIX m) {   /* row vector: d = v * m (MULAx/MADDAy/MADDAz/MADDw) */
    int j;
    for (j = 0; j < 4; j++) d[j] = v[0] * m[0][j] + v[1] * m[1][j] + v[2] * m[2][j] + v[3] * m[3][j];
}
static unsigned char ftoi0(float f) { return (unsigned char)(int)f; }   /* FTOI0 truncates; GIF PACKED keeps 8 bits */

/* VU1 data memory as AddMatrix_0000 (lit) / _0005 (unlit) upload it at qw 0..15, plus the material registers the
   material packet loads (vf29/vf30 of the program). I = descriptor +0x28: 128.0 for kind 0x35 (textured, MODULATE),
   255.0 for kind 0x25 (untextured). */
typedef struct {
    float I;
    FMATRIX m1, m2;               /* qw1-4 W*flPS2VIEWPROJ (screen), qw5-8 W*flPS2CLIPPROJ (CLIPW) */
    float ldir[3][3];             /* qw9-11 transposed: object-space directions, n . ldir[i] */
    float lcol[3][4];             /* qw12-14 flLIGHT[i]+0x04 */
    float amb[4];                 /* qw0 + qw15: flAmbient RGB/255 * I + sum flLIGHT[i]+0x24 * I */
    /* per material (material packet branch) */
    float d[3][4], a[4];          /* lit + material colour: diffuse per light, ambient */
    unsigned char mc[4];          /* material RGBA (unlit material colour; lit: alpha only) */
} VU1;

static void vu1_matrices(VU1 *u, int lit) {
    FMATRIX w;
    int i, j;
    flmatMul(w, flMATRIX[0], flMATRIX[33]);
    flmatMul(u->m1, w, flPS2VIEWPROJ);
    flmatMul(u->m2, w, flPS2CLIPPROJ);
    u->amb[0] = (float)((flAmbient >> 16) & 0xFF) / 255.0f * u->I;
    u->amb[1] = (float)((flAmbient >> 8) & 0xFF) / 255.0f * u->I;
    u->amb[2] = (float)(flAmbient & 0xFF) / 255.0f * u->I;
    u->amb[3] = 0;   /* qw0.w = A/255 * 0.5, qw15.w = 128: only reach the w lane, which the output never uses */
    if (!lit) return;
    for (i = 0; i < 3; i++) {   /* -dir * transpose(world 3x3), normalised (flmatMul33 + flvecNormalize) */
        float d[3], len;
        for (j = 0; j < 3; j++)
            d[j] = -(rdf(flLIGHT[i], 0x34) * flMATRIX[0][j][0] + rdf(flLIGHT[i], 0x38) * flMATRIX[0][j][1] +
                     rdf(flLIGHT[i], 0x3C) * flMATRIX[0][j][2]);
        len = d[0] * d[0] + d[1] * d[1] + d[2] * d[2];
        len = len > 0 ? 1.0f / sqrtf(len) : 0;
        for (j = 0; j < 3; j++) u->ldir[i][j] = d[j] * len;
        for (j = 0; j < 4; j++) u->lcol[i][j] = rdf(flLIGHT[i], 4 + 4 * j);
        for (j = 0; j < 3; j++) u->amb[j] += rdf(flLIGHT[i], 0x24 + 4 * j) * u->I;
    }
}

/* Material packet (flPS2SetMaterialData types 0/1): vf29 = (+0x04, +0x08, +0x0C, +0x10 * 128), vf30 = +0x24..+0x30. */
static void vu1_material(VU1 *u, const unsigned char *mat, int lit) {
    float md[4];
    int i, j;
    for (j = 0; j < 3; j++) md[j] = rdf(mat, 4 + 4 * j);
    md[3] = rdf(mat, 0x10) * 128.0f;
    u->mc[3] = ftoi0(md[3]);
    for (j = 0; j < 3; j++) u->mc[j] = ftoi0(minf(md[j] * u->I, u->I));
    if (lit)
        for (j = 0; j < 4; j++) {
            for (i = 0; i < 3; i++) u->d[i][j] = minf(u->lcol[i][j] * md[j] * u->I, u->I);
            u->a[j] = minf(u->amb[j] * rdf(mat, 0x24 + 4 * j), u->I);
        }
}

/* One vertex through the program: ConvClayData's VU input (pos, normal (w 1.0), colour, st (w 1.0)) -> STQ, RGBA,
   XYZ2 + CLIPW flags. Colour by family (render state bits 0x100 lit, 0x2 material colour):
     0x102  min(I, A + sum max(0, n . l_i) * D_i), A/D_i from vu1_material, alpha = material alpha * 128
     0x100  min(I, min(I, amb) + sum max(0, n . l_i) * lcol_i * vcol), alpha = vcol.a
     0x002  material RGB * I (min I), alpha = material alpha * 128
     0x000  vcol
   vcol = ConvClayData's float colour: kind 0x35 (R, G, B, A) * 0.5; kind 0x25 (R, G, B, A * 0.5). */
typedef struct { PortVtx v; int clip; } VUOut;
static VUOut vu1_vertex(const VU1 *u, const unsigned char *vx, unsigned kind, unsigned fam) {
    VUOut r;
    float p[4], s[4], c[4], vc[4], col[4], q;
    unsigned argb;
    int j;
    memset(&r, 0, sizeof r);
    p[0] = rdf(vx, 0); p[1] = rdf(vx, 4); p[2] = rdf(vx, 8); p[3] = 1.0f;
    vmul(s, p, (float (*)[4])u->m1);
    vmul(c, p, (float (*)[4])u->m2);
    for (j = 0; j < 3; j++) {   /* CLIP: +x > |w|, -x < -|w| per axis */
        float aw = fabsf(c[3]);
        if (c[j] > aw) r.clip |= 1 << (2 * j);
        if (c[j] < -aw) r.clip |= 2 << (2 * j);
    }
    q = 1.0f / s[3];   /* DIV Q, vf0w, w */
    if (!isfinite(q)) { q = 0; r.clip |= 0x40; }
    /* XYZ2 = ftoi4(s * q): GS window coords (2048-centred, y halved in field mode) -> host frame pixels */
    r.v.x = s[0] * q - (float)(0x800 - (flWidth >> 1)) - st_off(0x38C);
    r.v.y = s[1] * q - (float)(0x800 - (flHeight >> 1));
    if (st_off(0) == 0) r.v.y *= 2.0f;   /* field mode: flmatMakeViewport halved y */
    r.v.y -= st_off(0x390);
    r.v.z = s[2] * q;   /* the VU sends ftoi4(z * q) = 16 * this (FLIB.md: open) */
    r.v.q = q;
    if (kind == FL_CLAY_KIND_ST) { r.v.s = rdf(vx, 0x1C); r.v.t = rdf(vx, 0x20); }
    memcpy(&argb, vx + 0x18, 4);
    vc[0] = (float)((argb >> 16) & 0xFF); vc[1] = (float)((argb >> 8) & 0xFF);
    vc[2] = (float)(argb & 0xFF); vc[3] = (float)(argb >> 24) * 0.5f;
    if (kind == FL_CLAY_KIND_ST) for (j = 0; j < 3; j++) vc[j] *= 0.5f;
    if (fam & 0x100) {
        float n[3], dl[3];
        int i;
        n[0] = rdf(vx, 0xC); n[1] = rdf(vx, 0x10); n[2] = rdf(vx, 0x14);
        for (i = 0; i < 3; i++) {
            dl[i] = n[0] * u->ldir[i][0] + n[1] * u->ldir[i][1] + n[2] * u->ldir[i][2];
            if (dl[i] < 0) dl[i] = 0;   /* MAXx vf0 */
        }
        for (j = 0; j < 3; j++) {
            if (fam & 2) col[j] = u->a[j] + dl[0] * u->d[0][j] + dl[1] * u->d[1][j] + dl[2] * u->d[2][j];
            else col[j] = minf(u->amb[j], u->I) +
                          (dl[0] * u->lcol[0][j] + dl[1] * u->lcol[1][j] + dl[2] * u->lcol[2][j]) * vc[j];
            r.v.c[j] = ftoi0(minf(col[j], u->I));
        }
        r.v.c[3] = (fam & 2) ? u->mc[3] : ftoi0(vc[3]);
    } else if (fam & 2) {
        memcpy(r.v.c, u->mc, 4);
    } else
        for (j = 0; j < 4; j++) r.v.c[j] = ftoi0(vc[j]);
    return r;
}

/* Draws clay h with the current matrices/lights (flExecuteClay's AddMatrix + VU1 kick). Every strip is one GS
   triangle strip (PRIM 0x5C textured for kind 0x35, 0x4C untextured for 0x25; both ABE, no culling: the
   0x8000/0x4000 strip header bits are masked off by flPS2ConvClayData). A vertex is kicked (ADC clear) unless it is
   one of the first two of its strip (pos.w = 0x8000) or it or either of the two vertices before it failed CLIPW
   against W*flPS2CLIPPROJ (FCAND vi1, 0x3FFFF): no clipping, triangles touching the guard band are dropped.
   Families other than the four decoded ones (fog 0x8000, multi-matrix 0x4000/0x20000, 0x40, 0x106/0x142, the
   top-byte 1/6 shaders) are drawn with the family of their 0x102 bits (UNVERIFIED). Weight models (0x100000; vertex
   0x28 bytes, layout unread) use flMATRIX[0] only. */
static void clay_draw(FLClay *c) {
    VU1 u;
    const uint16_t *p = c->ml.prims;
    const unsigned char *verts = c->ml.verts;
    unsigned char sampler[256];
    unsigned fam = c->state & 0x102;
    int lit = (fam & 0x100) != 0, i, k, next = 0, mat = 0, last = -1, tex = 0;
    size_t stride = (c->type & 0x100000) ? 0x28 : c->kind == FL_CLAY_KIND_ST ? 0x24 : 0x1C;
    memset(&u, 0, sizeof u);
    u.I = c->kind == FL_CLAY_KIND_ST ? 128.0f : 255.0f;
    vu1_matrices(&u, lit);
    for (i = 0; i < c->ml.nprim; i++) {
        int n = p[0] & 0x3FFF, m;
        const uint16_t *idx;
        VUOut t[3];
        p++;
        if (c->ml.type & 0x400000) mat = *p++;
        if (c->ml.type & 0x100000) p += 2;
        idx = (c->ml.type & 0x1000) ? p : 0;
        if (idx) p += n;
        if (mat != last) {   /* material change: a material packet before the strip */
            const unsigned char *md;
            last = mat;
            for (m = 0; m < c->nmat && c->mat[m] != mat; m++) {}
            md = (c->flags & 2) && m < c->nmat ? c->mats[m] : flMATERIAL[mat & 31];
            vu1_material(&u, md, lit);
            tex = 0;
            if (c->kind == FL_CLAY_KIND_ST) {
                unsigned th;
                memcpy(&th, md + 0x44, 4);
                tex = port_sampler_size() <= sizeof sampler && port_bind_texture(th, sampler);
            }
        }
        for (k = 0; k < n; k++) {
            int vi = idx ? idx[k] : next + k;
            if (vi >= c->ml.nvert) break;
            VUOut cur = vu1_vertex(&u, verts + (size_t)vi * stride, c->kind, fam);
            if (k > 2) { t[0] = t[1]; t[1] = t[2]; }
            t[k < 2 ? k : 2] = cur;
            if (k >= 2 && !(t[0].clip | t[1].clip | t[2].clip)) {
                PortVtx v[3];
                v[0] = t[0].v; v[1] = t[1].v; v[2] = t[2].v;
                port_draw_triangle(v, tex ? sampler : 0);
            }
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
        c->shader = clay_shader(c->state, c->type, c->kind);
        if (c->shader < 0) return 0;
        clay_size(c);
        clay_materials(c);
    } else if (!(c->flags & 2))
        clay_materials(c);
    if (c->ntex) flReloadTexture(c->ntex, c->tex);
    clay_draw(c);
    flMATRIXFLAG = 0;
    return 1;
}
