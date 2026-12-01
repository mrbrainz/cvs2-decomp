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
 * Decoded: the four base families (render state 0x102/0x100/0x2/0x0, kinds 0x25/0x35) and the variant bits fade
 * 0x20000, texture matrix 0x4000, fog 0x8000, clipper 0x40, specular 0x4 (both passes).
 * Top byte 1 (param_0100 sphere map) and 6 (param_0500 skinned toon + outline); top-byte-0 k235 diffuse and specular skinning. */
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port_gfx.h"

typedef float FMATRIX[4][4];
extern FMATRIX flMATRIX[35], flPS2VIEWPROJ, flPS2CLIPPROJ, flPS2VIEWPORT;
extern unsigned flAmbient, flFadeColor;
extern float flFogStart, flFogEnd;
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

/* Return a complete strip's end only after all its words fit in pbytes. */
static const uint16_t *clay_strip_end(const FLClay *c, const uint16_t *p) {
    size_t left, words, used;
    if (!c->ml.prims || c->ml.pbytes < 0) return NULL;
    used = (size_t)(p - (const uint16_t *)c->ml.prims);
    left = (size_t)c->ml.pbytes / 2;
    if (used >= left) return NULL;
    left -= used;
    words = 1 + ((c->ml.type & 0x400000) ? 1 : 0) + ((c->ml.type & 0x100000) ? 2 : 0);
    if (c->ml.type & 0x1000) words += p[0] & 0x3FFF;
    if (words > left) return NULL;
    return p + words;
}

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
        int n;
        if (!clay_strip_end(c, p)) { fprintf(stderr, "clay: truncated primitive %d\n", i); break; }
        n = p[0] & 0x3FFF;
        c->nidx += n;
        c->ntri += n - 2;
        p++;
        if (c->ml.type & 0x400000) mat = *p++;
        if (c->ml.type & 0x100000) p += 2;
        if (c->ml.type & 0x1000) p += n;
        if (mat != last) { last = mat; c->nmatchg++; if (mat < 32) used[mat] = 1;
            else fprintf(stderr, "clay: unsupported material %d (maximum 31)\n", mat); }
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
   Host: no VU packets; the shader id is kept for flExecuteClay's family choice (clay_draw). flPS2ConvClayData copies
   the strips and vertices into the clay's packet handle (+0x1C) at create, so the PS2 never reads the caller's buffers
   again; the host draws from the MLCLAY itself, so it copies them for every flags value (P175: ar.c creates with
   flags 6 from frame memory that flReleaseFrame frees right after). */
unsigned flCreateClayHandle(const FLMLClay *ml, unsigned flags) {
    FLClay *c;
    int i;
    if (!ml || !ml->prims || !ml->verts || ml->pbytes < 0 || ml->vbytes < 0 ||
        (uint64_t)ml->pbytes + (uint64_t)ml->vbytes + 0x4E > INT_MAX) return 0;
    for (i = 0; i < FL_CLAY_MAX && clay[i].type; i++) {}
    if (i == FL_CLAY_MAX) return 0;   /* PS2: index 0x400 overruns the table */
    c = &clay[i];
    memset(c, 0, sizeof *c);
    c->flags = flags;
    c->type = ml->type;
    c->kind = ml->kind;
    c->state = flSystemRenderState;
    c->ml = *ml;
    {   /* PS2: the +0x14 MLCLAY copy (flags without 4) or the +0x1C VU packets (always); host: one copy */
        int pb = (ml->pbytes + 15) & ~15, vb = (ml->vbytes + 15) & ~15;
        unsigned char *p;
        c->size = 0x30 + pb + vb;
        c->mem = flPS2GetSystemMemoryHandle(c->size, 3);
        p = flPS2GetSystemBuffAdrs(c->mem);
        if (!p) { flReleaseClayHandle((unsigned)(i + 1)); return 0; }
        memcpy(p + 0x30, ml->prims, (size_t)ml->pbytes);
        memcpy(p + 0x30 + pb, ml->verts, (size_t)ml->vbytes);
        c->ml.prims = p + 0x30;
        c->ml.verts = p + 0x30 + pb;
    }
    if (!c->ml.prims || !c->ml.verts) { flReleaseClayHandle((unsigned)(i + 1)); return 0; }
    c->shader = clay_shader(c->state, c->type, c->kind);
    if (c->shader < 0) { flReleaseClayHandle((unsigned)(i + 1)); return 0; }   /* flPS2SetShaderParam: no descriptor */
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
static void vnorm(float v[3]) {   /* MUL/ADDy/ADDz + RSQRT Q, vf0w (flvecNormalize on the CPU side) */
    float l = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
    l = l > 0 ? 1.0f / sqrtf(l) : 0;
    v[0] *= l; v[1] *= l; v[2] *= l;
}
static unsigned char ftoi0(float f) { return (unsigned char)(int)f; }   /* FTOI0 truncates; GIF PACKED keeps 8 bits */
static float byte_f(unsigned v, int sh) { return (float)((v >> sh) & 0xFF); }

/* Render state bits the shaders are built from (FLIB.md "VU1 microcode", shader select): */
#define VU_MATCOL   0x2       /* material colour instead of vertex colour (state 0x15 = 2) */
#define VU_SPECULAR 0x4       /* second, specular pass (state 2 = 1; key 0x106 only) */
#define VU_CLIP     0x40      /* polygon clipper instead of CLIPW reject (state 0xC = 1) */
#define VU_LIT      0x100     /* 3 directional lights (state 1 = 1) */
#define VU_TEXMAT   0x4000    /* st through flMATRIX[1] */
#define VU_FOG      0x8000    /* per-vertex fog factor (state 0x12) */
#define VU_FADE     0x20000   /* final RGBA * flFadeColor / 255 */

/* VU1 data memory as the AddMatrix uploaders fill it, plus the material registers the material packet loads.
   I = descriptor +0x28: 128.0 for kind 0x35 (textured, MODULATE), 255.0 for kind 0x25 (untextured). The qw numbers
   move with the variant (0x20000 inserts the fade colour at qw1, lit fog puts its pair at qw16, ...); the values do
   not. */
typedef struct {
    unsigned st;                  /* render state (the shader's bits) */
    float I;
    FMATRIX mv;                   /* specular: W = flMATRIX[0] * flMATRIX[33] (view-space position and normal) */
    FMATRIX m1, m2;               /* W*flPS2VIEWPROJ (screen), W*flPS2CLIPPROJ (CLIPW / clipper space) */
    float ldir[3][3];             /* n . ldir[i]: object space (base), view space (specular) */
    float hdir[3][3];             /* specular: normalise(flLIGHT[i]+0x34 * flMATRIX[33] 3x3), V - hdir = half vector */
    float lcol[3][4];             /* flLIGHT[i]+0x04 */
    float lspec[3][4];            /* specular: flLIGHT[i]+0x14 */
    float amb[4];                 /* flAmbient RGB/255 * I + sum flLIGHT[i]+0x24 * I */
    float fade[4];                /* 0x20000: flFadeColor R, G, B, A / 255 */
    float fog_end, fog_k;         /* 0x8000: flFogEnd, 1 / (flFogEnd - flFogStart) */
    float texm[3][2];             /* 0x4000: flMATRIX[1] rows 0, 1, 3 (x, y) */
    /* per material (material packet branch) */
    float d[3][4], a[4];          /* lit + material colour: diffuse per light, ambient */
    float md[4];                  /* material diffuse RGB, alpha * 128 */
    float sc[3][4];               /* specular: min(255, lspec_i * material +0x14 * 255) */
    int pow_n, pow_sq;            /* specular power: n squarings (power 2^n) or n multiplies (power n + 1) */
    /* param_0500 (AddMatrix_000D): qw14 + 4i = bone i, qw9 = -flLIGHT[0]+0x34 (not normalised) */
    int weighted, bones[4];       /* top-byte-0 param_0001/0007_0004, strip-local bone ids */
    FMATRIX bone[32];
    float tl[3];
} VU1;

static void vu1_matrices(VU1 *u, unsigned st) {
    FMATRIX w;
    int i, j;
    u->st = st;
    u->weighted = 0;
    flmatMul(w, flMATRIX[0], flMATRIX[33]);
    memcpy(u->mv, w, sizeof w);
    flmatMul(u->m1, w, flPS2VIEWPROJ);
    flmatMul(u->m2, w, flPS2CLIPPROJ);
    u->amb[0] = byte_f(flAmbient, 16) / 255.0f * u->I;
    u->amb[1] = byte_f(flAmbient, 8) / 255.0f * u->I;
    u->amb[2] = byte_f(flAmbient, 0) / 255.0f * u->I;
    u->amb[3] = 0;   /* qw0.w = A/255 * 0.5, light-ambient w = 128: only reach the w lane, which the output never uses */
    u->fade[0] = byte_f(flFadeColor, 16) / 255.0f; u->fade[1] = byte_f(flFadeColor, 8) / 255.0f;
    u->fade[2] = byte_f(flFadeColor, 0) / 255.0f; u->fade[3] = byte_f(flFadeColor, 24) / 255.0f;
    u->fog_end = flFogEnd;
    u->fog_k = 1.0f / (flFogEnd - flFogStart);
    for (j = 0; j < 2; j++) {
        u->texm[0][j] = flMATRIX[1][0][j]; u->texm[1][j] = flMATRIX[1][1][j]; u->texm[2][j] = flMATRIX[1][3][j];
    }
    if (!(st & VU_LIT)) return;
    for (i = 0; i < 3; i++) {
        float d[3];
        for (j = 0; j < 3; j++)
            if (st & VU_SPECULAR)   /* -dir * flMATRIX[33] 3x3 (flmatMul33 with the view matrix) */
                d[j] = -(rdf(flLIGHT[i], 0x34) * flMATRIX[33][0][j] + rdf(flLIGHT[i], 0x38) * flMATRIX[33][1][j] +
                         rdf(flLIGHT[i], 0x3C) * flMATRIX[33][2][j]);
            else                    /* -dir * transpose(world 3x3) */
                d[j] = -(rdf(flLIGHT[i], 0x34) * flMATRIX[0][j][0] + rdf(flLIGHT[i], 0x38) * flMATRIX[0][j][1] +
                         rdf(flLIGHT[i], 0x3C) * flMATRIX[0][j][2]);
        vnorm(d);
        memcpy(u->ldir[i], d, sizeof d);
        for (j = 0; j < 3; j++) u->hdir[i][j] = -d[j];
        for (j = 0; j < 4; j++) u->lcol[i][j] = rdf(flLIGHT[i], 4 + 4 * j);
        for (j = 0; j < 4; j++) u->lspec[i][j] = rdf(flLIGHT[i], 0x14 + 4 * j);
        for (j = 0; j < 3; j++) u->amb[j] += rdf(flLIGHT[i], 0x24 + 4 * j) * u->I;
    }
}

/* AddMatrix_000D (0x12DCB0; param_0500): qw0 ambient (unused by the program), qw1-4 flPS2VIEWPROJ, qw5-8
   flPS2CLIPPROJ, qw9 -flLIGHT[0]+0x34 (w 0), qw10 flLIGHT[0]+0x04, qw11 flLIGHT[0]+0x24..0x2C * I (w 128), qw14 + 4i
   for the 32 bones: flMATRIX[i] = flMATRIX[i] * flMATRIX[33] in place when flMATRIXFLAG bit i is set (the caller then
   clears flMATRIXFLAG), so a bone is in view space. */
static void vu1_bones(VU1 *u) {
    int i;
    memcpy(u->m1, flPS2VIEWPROJ, sizeof(FMATRIX));
    memcpy(u->m2, flPS2CLIPPROJ, sizeof(FMATRIX));
    for (i = 0; i < 32; i++) {
        if (flMATRIXFLAG & (1u << i)) {
            FMATRIX t;
            flmatMul(t, flMATRIX[i], flMATRIX[33]);
            memcpy(flMATRIX[i], t, sizeof t);
        }
        memcpy(u->bone[i], flMATRIX[i], sizeof(FMATRIX));
    }
    for (i = 0; i < 3; i++) u->tl[i] = -rdf(flLIGHT[0], 0x34 + 4 * i);
}

/* Shared weighted matrix/normal path: param_0001_0004 VU 0x01C0..0x03C0,
   param_0007_0004 0x0240..0x0438 and param_0500. Weight bytes are not renormalised. */
static void vu1_skin_math(const VU1 *u, const unsigned char *vx, const int bones[4], float q[4], float n[3]) {
    float p[4], m[4][4], w[4];
    unsigned wt;
    int i, j, k;
    memcpy(&wt, vx + 0x24, 4);
    for (k = 0; k < 4; k++) w[k] = (float)((wt >> (8 * (3 - k))) & 0xFF) / 255.0f;
    for (i = 0; i < 4; i++)
        for (j = 0; j < 4; j++)
            m[i][j] = w[0] * u->bone[bones[0]][i][j] + w[1] * u->bone[bones[1]][i][j] +
                      w[2] * u->bone[bones[2]][i][j] + w[3] * u->bone[bones[3]][i][j];
    p[0] = rdf(vx, 0); p[1] = rdf(vx, 4); p[2] = rdf(vx, 8); p[3] = 1.0f;
    vmul(q, p, m);
    q[3] = 1.0f;                 /* projection uses vf0.w, not the blended matrix's w */
    for (j = 0; j < 3; j++) n[j] = rdf(vx, 0xC) * m[0][j] + rdf(vx, 0x10) * m[1][j] + rdf(vx, 0x14) * m[2][j];
    vnorm(n);
}

/* AddMatrix_0001 (0x12B400) / _0002 (0x12B850): projection without world/view;
   bones already include view, lights are normalised in view space. Bases qw16 / qw22. */
static void vu1_weighted_matrices(VU1 *u, unsigned st) {
    vu1_matrices(u, st | VU_SPECULAR);
    u->st = st;
    u->weighted = 1;
    vu1_bones(u);
    memset(u->mv, 0, sizeof u->mv);
    u->mv[0][0] = u->mv[1][1] = u->mv[2][2] = u->mv[3][3] = 1;
}

/* Material packet (flPS2SetMaterialData types 0/1/2): vf29 = (+0x04, +0x08, +0x0C, +0x10 * 128), vf30 = +0x24..+0x30;
   type 2 (specular) adds vf31 = +0x14..+0x20 and the power word from +0x48: 0..2 -> 1 squaring, 2^n (n 2..8) -> n
   squarings, anything else -> power - 1 multiplies. */
static void vu1_material(VU1 *u, const unsigned char *mat) {
    int i, j, pw;
    for (j = 0; j < 3; j++) u->md[j] = rdf(mat, 4 + 4 * j);
    u->md[3] = rdf(mat, 0x10) * 128.0f;
    if (u->st & VU_LIT)
        for (j = 0; j < 4; j++) {
            for (i = 0; i < 3; i++) u->d[i][j] = minf(u->lcol[i][j] * u->md[j] * u->I, u->I);
            u->a[j] = minf(u->amb[j] * rdf(mat, 0x24 + 4 * j), u->I);
        }
    if (!(u->st & VU_SPECULAR)) return;
    for (i = 0; i < 3; i++)
        for (j = 0; j < 4; j++) u->sc[i][j] = minf(u->lspec[i][j] * rdf(mat, 0x14 + 4 * j) * 255.0f, 255.0f);
    memcpy(&pw, mat + 0x48, 4);
    u->pow_sq = 1;
    if (pw >= 0 && pw <= 2) u->pow_n = 1;
    else if (pw <= 0x100 && !(pw & (pw - 1))) for (u->pow_n = 0; (1 << u->pow_n) < pw; u->pow_n++) {}
    else { u->pow_n = pw - 1; u->pow_sq = 0; }
}

/* One vertex through the program: ConvClayData's VU input (pos, normal (w 1.0), colour, st (1.0, 0)) -> STQ, RGBA,
   XYZ2 + CLIPW flags (+ the fog byte and the specular pass colour). Colour by family:
     0x102  min(I, A + sum max(0, n . l_i) * D_i), A/D_i from vu1_material, alpha = material alpha * 128
     0x100  min(I, min(I, amb) + sum max(0, n . l_i) * lcol_i * vcol), alpha = vcol.a
     0x002  min(I, material RGB * I), alpha = material alpha * 128
     0x000  vcol
   vcol = ConvClayData's float colour: kind 0x35 (R, G, B, A) * 0.5; kind 0x25 (R, G, B, A * 0.5).
   0x20000 multiplies the final four lanes by fade before FTOI0. 0x4 (0x106 only): n = normalise(n * W 3x3), lights
   in view space; pass 2 colour = min(255, sum s_i * sc_i) with s_i = max(0, normalise(V - hdir_i) . n)^power,
   V = normalise(-p * W), alpha 0x80. */
typedef struct {
    PortVtx v;
    int clip;
    float c[4];                   /* W*flPS2CLIPPROJ position (clipper) */
    float s0, t0;                 /* st before Q (after the 0x4000 matrix) */
    float col[4];                 /* colour before FTOI0 (clipper lerps this) */
    unsigned char fog;            /* 0x8000: XYZF2 F (255 = no fog) */
    unsigned char spec[4];        /* 0x4: pass 2 RGBA */
} VUOut;

static void vu1_screen(const VU1 *u, VUOut *r, const float s[4]) {
    float q = 1.0f / s[3];   /* DIV Q, vf0w, w */
    int j;
    if (!isfinite(q)) { q = 0; r->clip |= 0x40; }
    /* XYZ2 = ftoi4(s * q): GS window coords (2048-centred, y halved in field mode) -> host frame pixels */
    r->v.x = s[0] * q - (float)(0x800 - (flWidth >> 1)) - st_off(0x38C);
    r->v.y = s[1] * q - (float)(0x800 - (flHeight >> 1));
    if (st_off(0) == 0) r->v.y *= 2.0f;   /* field mode: flmatMakeViewport halved y */
    r->v.y -= st_off(0x390);
    r->v.z = s[2] * q;   /* the VU sends ftoi4(z * q) = 16 * this (FLIB.md: open) */
    r->v.q = q;
    r->v.s = r->s0; r->v.t = r->t0;
    if (u->st & VU_FOG) {   /* (flFogEnd - w) / (end - start) * 255, MINI 255, MAX 0, FTOI4 into F */
        float f = (u->fog_end - s[3]) * u->fog_k * 255.0f;
        r->fog = ftoi0(f < 0 ? 0 : minf(f, 255.0f));
    }
    for (j = 0; j < 4; j++) r->v.c[j] = ftoi0(r->col[j]);
}

static VUOut vu1_vertex(const VU1 *u, const unsigned char *vx, unsigned kind) {
    VUOut r;
    float p[4], s[4], vc[4], skn[3], *col = r.col;
    unsigned argb, st = u->st;
    int j;
    memset(&r, 0, sizeof r);
    p[0] = rdf(vx, 0); p[1] = rdf(vx, 4); p[2] = rdf(vx, 8); p[3] = 1.0f;
    if (u->weighted) vu1_skin_math(u, vx, u->bones, p, skn);
    vmul(s, p, (float (*)[4])u->m1);
    vmul(r.c, p, (float (*)[4])u->m2);
    for (j = 0; j < 3; j++) {   /* CLIP: +x > |w|, -x < -|w| per axis */
        float aw = fabsf(r.c[3]);
        if (r.c[j] > aw) r.clip |= 1 << (2 * j);
        if (r.c[j] < -aw) r.clip |= 2 << (2 * j);
    }
    if (kind == FL_CLAY_KIND_ST) {
        r.s0 = rdf(vx, 0x1C); r.t0 = rdf(vx, 0x20);
        if (st & VU_TEXMAT) {   /* MULAx/MADDAy/MADDw.xy: (s, t, 1) * (row0, row1, row3) */
            float s1 = r.s0 * u->texm[0][0] + r.t0 * u->texm[1][0] + u->texm[2][0];
            r.t0 = r.s0 * u->texm[0][1] + r.t0 * u->texm[1][1] + u->texm[2][1];
            r.s0 = s1;
        }
    }
    memcpy(&argb, vx + 0x18, 4);
    vc[0] = byte_f(argb, 16); vc[1] = byte_f(argb, 8); vc[2] = byte_f(argb, 0); vc[3] = byte_f(argb, 24) * 0.5f;
    if (kind == FL_CLAY_KIND_ST) for (j = 0; j < 3; j++) vc[j] *= 0.5f;
    if (st & VU_LIT) {
        float n[3], dl[3];
        int i;
        n[0] = rdf(vx, 0xC); n[1] = rdf(vx, 0x10); n[2] = rdf(vx, 0x14);
        if (u->weighted) memcpy(n, skn, sizeof n);
        if (st & VU_SPECULAR) {
            float t[3];
            for (j = 0; j < 3; j++) t[j] = n[0] * u->mv[0][j] + n[1] * u->mv[1][j] + n[2] * u->mv[2][j];
            vnorm(t);
            memcpy(n, t, sizeof t);
        }
        for (i = 0; i < 3; i++) {
            dl[i] = n[0] * u->ldir[i][0] + n[1] * u->ldir[i][1] + n[2] * u->ldir[i][2];
            if (dl[i] < 0) dl[i] = 0;   /* MAXx vf0 */
        }
        for (j = 0; j < 3; j++) {
            if (st & VU_MATCOL) col[j] = u->a[j] + dl[0] * u->d[0][j] + dl[1] * u->d[1][j] + dl[2] * u->d[2][j];
            else col[j] = minf(u->amb[j], u->I) +
                          (dl[0] * u->lcol[0][j] + dl[1] * u->lcol[1][j] + dl[2] * u->lcol[2][j]) * vc[j];
            col[j] = minf(col[j], u->I);
        }
        col[3] = (st & VU_MATCOL) ? u->md[3] : vc[3];
        if (st & VU_SPECULAR) {
            float v[3], sp[3], e[3];
            int k;
            vmul(e, p, (float (*)[4])u->mv);   /* view-space position (e[3] unused) */
            for (j = 0; j < 3; j++) v[j] = -e[j];
            vnorm(v);
            for (i = 0; i < 3; i++) {
                float h[3];
                for (j = 0; j < 3; j++) h[j] = v[j] - u->hdir[i][j];
                vnorm(h);
                sp[i] = h[0] * n[0] + h[1] * n[1] + h[2] * n[2];
                if (sp[i] < 0) sp[i] = 0;
            }
            for (i = 0; i < 3; i++) {
                float b = sp[i];
                for (k = 0; k < u->pow_n; k++) sp[i] = u->pow_sq ? sp[i] * sp[i] : sp[i] * b;
            }
            for (j = 0; j < 3; j++)
                r.spec[j] = ftoi0(minf(sp[0] * u->sc[0][j] + sp[1] * u->sc[1][j] + sp[2] * u->sc[2][j], 255.0f));
            r.spec[3] = 0x80;
        }
    } else if (st & VU_MATCOL) {
        for (j = 0; j < 3; j++) col[j] = minf(u->md[j] * u->I, u->I);
        col[3] = u->md[3];
    } else
        memcpy(col, vc, sizeof vc);
    if (st & VU_FADE) for (j = 0; j < 4; j++) col[j] *= u->fade[j];
    vu1_screen(u, &r, s);
    return r;
}

/* Top byte 1: param_0100_0006 (kind 0x25 only, AddMatrix_000C 0x12DA70: qw0 ambient, qw1-4 W, qw5-8 W*flPS2VIEWPROJ,
   qw9-12 W*flPS2CLIPPROJ; VU input pos + normal; GIF format 0: PRIM 0x5C STQ RGBA XYZ2; material type 0). A sphere
   map: ST = (n * W 3x3).xy * 0.5 + 0.5 with the raw normal, Q = 1.0 (no perspective); RGB = FTOI0(min(128,
   material +0x04..+0x0C * 128)), alpha = FTOI0(material +0x10 * 128); texture = material +0x44 (TEX0_1). */
static VUOut vu1_vertex_env(const VU1 *u, const unsigned char *vx) {
    VUOut r;
    float p[4], s[4], n[3];
    int j;
    memset(&r, 0, sizeof r);
    p[0] = rdf(vx, 0); p[1] = rdf(vx, 4); p[2] = rdf(vx, 8); p[3] = 1.0f;
    n[0] = rdf(vx, 0xC); n[1] = rdf(vx, 0x10); n[2] = rdf(vx, 0x14);
    vmul(s, p, (float (*)[4])u->m1);
    vmul(r.c, p, (float (*)[4])u->m2);
    for (j = 0; j < 3; j++) {
        float aw = fabsf(r.c[3]);
        if (r.c[j] > aw) r.clip |= 1 << (2 * j);
        if (r.c[j] < -aw) r.clip |= 2 << (2 * j);
    }
    r.s0 = (n[0] * u->mv[0][0] + n[1] * u->mv[1][0] + n[2] * u->mv[2][0]) * 0.5f + 0.5f;
    r.t0 = (n[0] * u->mv[0][1] + n[1] * u->mv[1][1] + n[2] * u->mv[2][1]) * 0.5f + 0.5f;
    for (j = 0; j < 3; j++) r.col[j] = minf(u->md[j] * 128.0f, 128.0f);
    r.col[3] = u->md[3];
    vu1_screen(u, &r, s);
    r.v.q = 1.0f;   /* STQ q = 1.0 (ADDi.z vf0, 1.0), not Q */
    return r;
}

/* Top byte 6: param_0500_0004 (weight models type 0x121200 | 0x35, AddMatrix_000D; VU input format 9 = pos, normal,
   colour, st, 4 bone addresses, 4 weights; material type 5 = TEX0_1/CLAMP_1 from material +0x44 and TEX0_2/CLAMP_2
   from flTextureStage[1]). ConvClayData, per strip, reads the 4 header bytes as bone ids b = (byte1, byte0, byte3,
   byte2) and stores VU addresses descriptor +0x24 (14) + 4 * b; per vertex the weights are the 0x28-byte vertex's
   u32 at +0x24, bytes 3, 2, 1, 0 / 255 (colour halved as for kind 0x35). The program skins M = sum w_k * bone_k
   (rows), p' = p * M, n' = normalise(n * M 3x3), and writes three GIF streams per batch, kicked in this order:
   A (the batch tag, PRIM 0x5C): STQ = st * Q, RGBA = (FTOI0 vcol.rgb, 0x80), XYZ2 = p' * flPS2VIEWPROJ, ADC as usual;
   B (tag from VU 1007): an outline: e = p' + n', XYZ = e * flPS2VIEWPROJ, RGBA (0, 0, 0, 0x80); its own CLIPW/FCAND
   over e, and a facing test against the two previous e: f = (e1 - e0) x (e2 - e0), s = -1 if f . n' < 0 else 1,
   kicked only if f.z * s < 0;
   C (tag from VU 1006): a toon ramp: STQ = (0, (n' . qw9 + 1) * 0.5, 1), RGBA as A, XYZ and ADC as A.
   The tags come from the shader's own chain (UNPACK 0x6C0203EE at 0x378084: 2 qw to VU 0x3EE): 1006 = EOP PRE PRIM
   0x254 (strip, TME, ABE, CTXT 1) NREG 3 STQ RGBAQ XYZF2; 1007 = PRE PRIM 0x4 (flat strip, context 1, no blend)
   NREG 2 RGBAQ XYZF2. The chain sets no context-2 ALPHA/TEST: every ALPHA_2/TEST_2/TEX1_2 write in the ELF is the
   same A+D triple (0x29 | 0x80 << 32 additive, 0x5000F, 0x60: 0x36BAE0, 0x36D8F0, 0x36E240, 0x3765E0) and
   flPS2SendRenderState_ALPHA/TEST are only called for context 1, so C draws with the current port_ctx2 (whatever the
   last A+D chain or flFlip left; host_draw.c). The material registers this program computes (qw10-13 * material) are unused. */
typedef struct { VUOut a, b, c; int bclip, bkick; float e[3], n[3]; } SkinOut;
static void vu1_vertex_skin(const VU1 *u, const unsigned char *vx, const int bones[4], SkinOut *o) {
    float q[4], s[4], e[4], vc[4];
    unsigned argb;
    int j;
    memset(o, 0, sizeof *o);
    vu1_skin_math(u, vx, bones, q, o->n);
    memcpy(&argb, vx + 0x18, 4);
    vc[0] = byte_f(argb, 16) * 0.5f; vc[1] = byte_f(argb, 8) * 0.5f; vc[2] = byte_f(argb, 0) * 0.5f; vc[3] = 128.0f;
    /* A */
    q[3] = 1.0f;
    vmul(s, q, (float (*)[4])u->m1);
    vmul(o->a.c, q, (float (*)[4])u->m2);
    for (j = 0; j < 3; j++) {
        float aw = fabsf(o->a.c[3]);
        if (o->a.c[j] > aw) o->a.clip |= 1 << (2 * j);
        if (o->a.c[j] < -aw) o->a.clip |= 2 << (2 * j);
    }
    o->a.s0 = rdf(vx, 0x1C); o->a.t0 = rdf(vx, 0x20);
    memcpy(o->a.col, vc, sizeof vc);
    vu1_screen(u, &o->a, s);
    /* C: same position, ramp coordinate, q = 1 */
    o->c = o->a;
    o->c.v.s = 0;
    o->c.v.t = ((o->n[0] * u->tl[0] + o->n[1] * u->tl[1] + o->n[2] * u->tl[2]) + 1.0f) * 0.5f;
    o->c.v.q = 1.0f;
    /* B: extruded along n', black */
    for (j = 0; j < 3; j++) e[j] = q[j] + o->n[j];
    e[3] = 1.0f;
    memcpy(o->e, e, sizeof o->e);
    vmul(s, e, (float (*)[4])u->m1);
    vmul(o->b.c, e, (float (*)[4])u->m2);
    for (j = 0; j < 3; j++) {
        float aw = fabsf(o->b.c[3]);
        if (o->b.c[j] > aw) o->b.clip |= 1 << (2 * j);
        if (o->b.c[j] < -aw) o->b.clip |= 2 << (2 * j);
    }
    vu1_screen(u, &o->b, s);
    for (j = 0; j < 3; j++) o->b.v.c[j] = 0;
    o->b.v.c[3] = 0x80;
}
/* B's facing test for the triangle ending at t[2] (the vertex normal is t[2]'s). */
static int skin_outline_kick(const SkinOut t[3]) {
    float a[3], b[3], f[3], d, sg;
    int j;
    for (j = 0; j < 3; j++) { a[j] = t[2].e[j] - t[0].e[j]; b[j] = t[1].e[j] - t[0].e[j]; }
    f[0] = b[1] * a[2] - b[2] * a[1];   /* OPMULA/OPMSUB vf29 = vf21 x vf20 */
    f[1] = b[2] * a[0] - b[0] * a[2];
    f[2] = b[0] * a[1] - b[1] * a[0];
    vnorm(f);
    d = f[0] * t[2].n[0] + f[1] * t[2].n[1] + f[2] * t[2].n[2];
    sg = d < 0 ? -1.0f : 1.0f;
    return f[2] * sg < 0;
}
static void skin_strip(const VU1 *u, const SkinOut *o, int n, const void *tex, const void *ramp) {
    int k, i;
    for (k = 2; k < n; k++) {   /* A */
        PortVtx v[3];
        if (o[k - 2].a.clip | o[k - 1].a.clip | o[k].a.clip) continue;
        for (i = 0; i < 3; i++) v[i] = o[k - 2 + i].a.v;
        port_draw_triangle_x(v, tex, 0, 0);
    }
    for (k = 2; k < n; k++) {   /* B: context 1, untextured; ALPHA from the PRIM's ABE = 0: plain write */
        static const PortGsCtx outline = { 0x2A, 0 };
        PortGsCtx cx = outline;
        PortVtx v[3];
        if (o[k - 2].b.clip | o[k - 1].b.clip | o[k].b.clip) continue;
        if (!skin_outline_kick(&o[k - 2])) continue;
        cx.test = port_gs_test;
        for (i = 0; i < 3; i++) v[i] = o[k - 2 + i].b.v;
        port_draw_triangle_x(v, 0, 0, &cx);
    }
    if (!ramp) return;
    for (k = 2; k < n; k++) {   /* C */
        PortVtx v[3];
        if (o[k - 2].a.clip | o[k - 1].a.clip | o[k].a.clip) continue;
        for (i = 0; i < 3; i++) v[i] = o[k - 2 + i].c.v;
        port_draw_triangle_x(v, ramp, 0, &port_ctx2);   /* no DIRECT: inherits context 2 */
    }
    (void)u;
}

/* 0x40 clipper (param_0015/0030-0032; 6 plane routines, UNVERIFIED in detail): a triangle whose three vertices are
   outside the same plane is dropped (FCOR per plane), otherwise it is clipped against |x|, |y|, |z| <= w in
   W*flPS2CLIPPROJ space and the pieces go to the screen through flPS2VIEWPORT (the guard-band viewport, which maps
   that space onto the same GS window coordinates as W*flPS2VIEWPROJ). Attributes are lerped linearly in clip space. */
#define CLIP_MAX 9
static void lerp_out(VUOut *d, const VUOut *a, const VUOut *b, float t) {
    int j;
    *d = *a;
    for (j = 0; j < 4; j++) { d->c[j] = a->c[j] + (b->c[j] - a->c[j]) * t; d->col[j] = a->col[j] + (b->col[j] - a->col[j]) * t; }
    d->s0 = a->s0 + (b->s0 - a->s0) * t;
    d->t0 = a->t0 + (b->t0 - a->t0) * t;
    d->fog = (unsigned char)(a->fog + (b->fog - a->fog) * t + 0.5f);
}
/* Pass 2 of the specular shader (param_0007_0002 / _0004): its own DMA packet, after the MPGs, does BASE 0x1A,
   OFFSET 0x1EA, STCYCL 4/4, UNPACK V4-32 one qw to VU 0x3EF (= 1007: the pass-2 GIF tag, 0x36D8C4 / 0x36E214) and
   DIRECT A+D TEX1_2 0x60, TEST_2 0x5000F, ALPHA_2 0x80_00000029. Tag: EOP, PRE, PRIM 0x24C (tri-strip, Gouraud,
   ABE, CTXT 1, no TME), NREG 2 RGBAQ XYZF2. So pass 2 = untextured Gouraud triangles at the same XYZ, colour
   VUOut.spec, blend (Cd - 0) * 0x80 / 0x80 + Cs (additive), alpha test NOTEQUAL 0, Z GEQUAL. */
static void tri_draw(const VU1 *u, const VUOut t[3], const void *sampler) {
    PortVtx v[3];
    unsigned char f[3];
    int i;
    for (i = 0; i < 3; i++) { v[i] = t[i].v; f[i] = t[i].fog; }
    port_draw_triangle_x(v, sampler, (u->st & VU_FOG) ? f : 0, 0);
    if (u->st & VU_SPECULAR) {
        for (i = 0; i < 3; i++) { memcpy(v[i].c, t[i].spec, 4); v[i].q = 1; v[i].s = v[i].t = 0; }
        port_ctx2_ad_chain();   /* pass-2 packet DIRECT (0x36D8F0 / 0x36E240) */
        port_draw_triangle_x(v, 0, 0, &port_ctx2);
    }
}
static void clip_draw(const VU1 *u, const VUOut t[3], const void *sampler) {
    VUOut buf[2][CLIP_MAX];
    int n = 3, plane, i;
    if (t[0].clip & t[1].clip & t[2].clip & 0x3F) return;
    if (!((t[0].clip | t[1].clip | t[2].clip) & 0x3F)) {
        tri_draw(u, t, sampler);
        return;
    }
    memcpy(buf[0], t, 3 * sizeof *t);
    for (plane = 0; plane < 6 && n >= 3; plane++) {
        VUOut *in = buf[plane & 1], *out = buf[(plane & 1) ^ 1];
        int ax = plane >> 1, m = 0;
        float sg = (plane & 1) ? -1.0f : 1.0f;
        for (i = 0; i < n; i++) {
            const VUOut *a = &in[i], *b = &in[(i + 1) % n];
            float da = a->c[3] - sg * a->c[ax], db = b->c[3] - sg * b->c[ax];
            if (da >= 0 && m < CLIP_MAX) out[m++] = *a;
            if ((da >= 0) != (db >= 0) && m < CLIP_MAX) lerp_out(&out[m++], a, b, da / (da - db));
        }
        n = m;
    }
    if (n < 3) return;
    {
        VUOut *poly = buf[0];   /* 6 planes: the result is back in buf[0] */
        for (i = 0; i < n; i++) {
            float s[4];
            vmul(s, poly[i].c, flPS2VIEWPORT);
            vu1_screen(u, &poly[i], s);
        }
        for (i = 1; i + 1 < n; i++) {
            VUOut tt[3];
            tt[0] = poly[0]; tt[1] = poly[i]; tt[2] = poly[i + 1];
            tri_draw(u, tt, sampler);
        }
    }
}

/* Draws clay h with the current matrices/lights (flExecuteClay's AddMatrix + VU1 kick). Every strip is one GS
   triangle strip (PRIM 0x5C textured for kind 0x35, 0x4C untextured for 0x25; both ABE, no culling: the
   0x8000/0x4000 strip header bits are masked off by flPS2ConvClayData). A vertex is kicked (ADC clear) unless it is
   one of the first two of its strip (pos.w = 0x8000) or it or either of the two vertices before it failed CLIPW
   against W*flPS2CLIPPROJ (FCAND vi1, 0x3FFFF): triangles touching the guard band are dropped, unless the shader
   has the 0x40 clipper (clip_draw). Fog (0x8000) goes to port_draw_triangle_x as the F bytes; specular (0x4) draws
   pass 2 after each triangle (tri_draw; per triangle instead of per batch gives the same pixels: additive, Z
   GEQUAL, pass 2 has no texture). Top byte 1 (shader 48) = vu1_vertex_env, top byte 6
   (49) = vu1_vertex_skin + skin_strip (A, B, C per strip). Top-byte-0 weighted ids 1/6 share the skin matrix/normal math, then run the diffuse/specular families. */
static void clay_draw(FLClay *c) {
    VU1 u;
    const uint16_t *p = c->ml.prims;
    const unsigned char *verts = c->ml.verts;
    unsigned char sampler[256], ramp[256];
    int i, k, next = 0, mat = 0, last = -1, tex = 0, ramp_ok = 0, env = c->shader == 48, skin = c->shader == 49;
    int bones[4] = {0, 0, 0, 0};
    size_t stride = (c->type & 0x100000) ? 0x28 : c->kind == FL_CLAY_KIND_ST ? 0x24 : 0x1C;
    memset(&u, 0, sizeof u);
    u.I = (c->kind == FL_CLAY_KIND_ST || env) ? 128.0f : 255.0f;   /* descriptor +0x28 (param_0100: 128.0) */
    vu1_matrices(&u, (env || skin) ? 0 : c->state & 0xFFFFFF);
    if (c->shader == 1 || c->shader == 6) vu1_weighted_matrices(&u, c->state & 0xFFFFFF);
    if (skin) {
        vu1_bones(&u);
        ramp_ok = port_sampler_size() <= sizeof ramp && port_bind_texture(flTextureStage[1], ramp);
    }
    for (i = 0; i < c->ml.nprim; i++) {
        int n, m;
        if (!clay_strip_end(c, p)) { fprintf(stderr, "clay: truncated draw primitive %d\n", i); break; }
        n = p[0] & 0x3FFF;
        const uint16_t *idx;
        VUOut t[3];
        p++;
        if (c->ml.type & 0x400000) mat = *p++;
        if (c->ml.type & 0x100000) {   /* bone ids: (byte1, byte0, byte3, byte2) of the two u16 */
            bones[0] = (p[0] >> 8) & 31; bones[1] = p[0] & 31; bones[2] = (p[1] >> 8) & 31; bones[3] = p[1] & 31;
            p += 2;
        }
        memcpy(u.bones, bones, sizeof bones);
        idx = (c->ml.type & 0x1000) ? p : 0;
        if (idx) p += n;
        if (mat >= 32) { if (!idx) next += n; continue; }
        if (mat != last) {   /* material change: a material packet before the strip */
            const unsigned char *md;
            last = mat;
            for (m = 0; m < c->nmat && c->mat[m] != mat; m++) {}
            md = (c->flags & 2) && m < c->nmat ? c->mats[m] : flMATERIAL[mat & 31];
            vu1_material(&u, md);
            tex = 0;
            if (c->kind == FL_CLAY_KIND_ST || env) {
                unsigned th;
                memcpy(&th, md + 0x44, 4);
                tex = port_sampler_size() <= sizeof sampler && port_bind_texture(th, sampler);
            }
        }
        if (skin) {
            SkinOut *o = n > 0 ? malloc((size_t)n * sizeof *o) : 0;
            int got = 0;
            for (k = 0; o && k < n; k++) {
                int vi = idx ? idx[k] : next + k;
                if (vi >= c->ml.nvert) break;
                vu1_vertex_skin(&u, verts + (size_t)vi * stride, bones, &o[got++]);
            }
            if (o) skin_strip(&u, o, got, tex ? sampler : 0, ramp_ok ? ramp : 0);
            free(o);
            if (!idx) next += n;
            continue;
        }
        for (k = 0; k < n; k++) {
            int vi = idx ? idx[k] : next + k;
            VUOut cur;
            if (vi >= c->ml.nvert) break;
            cur = env ? vu1_vertex_env(&u, verts + (size_t)vi * stride) : vu1_vertex(&u, verts + (size_t)vi * stride, c->kind);
            if (k > 2) { t[0] = t[1]; t[1] = t[2]; }
            t[k < 2 ? k : 2] = cur;
            if (k < 2) continue;
            if (u.st & VU_CLIP) clip_draw(&u, t, tex ? sampler : 0);
            else if (!(t[0].clip | t[1].clip | t[2].clip)) tri_draw(&u, t, tex ? sampler : 0);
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
