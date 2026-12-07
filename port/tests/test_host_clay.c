/* Clay pipeline tests (host_clay.c). The file includes host_clay.c itself to reach the VU1 functions
   (vu1_vertex, clay_shader). ref_xform is the CPU stand-in host_clay.c had before the VU1 microcode was read: it is
   compared with the VU1 version where both should agree (screen xy, lit/unlit colours at kind 0x35 with white
   materials); the rest checks what the microcode does differently (FLIB.md "VU1 microcode"). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../shims/host_clay.c"

static int fails;
#define CHECK(c) do { if (!(c)) { fprintf(stderr, "%s:%d: CHECK(%s) failed\n", __FILE__, __LINE__, #c); fails++; } } while (0)
#define NEAR(a, b, e) (fabsf((float)(a) - (float)(b)) <= (e))

extern FMATRIX flACRVIEWPROJ;
static uint32_t px(int x, int y) { return port_framebuffer()[y * flWidth + x]; }
static void ident(FMATRIX m) { memset(m, 0, 0x40); m[0][0] = m[1][1] = m[2][2] = m[3][3] = 1; }
static void setf(unsigned char *p, int off, float a, float b, float c, float d) {
    float v[4]; v[0] = a; v[1] = b; v[2] = c; v[3] = d; memcpy(p + off, v, 16);
}
typedef struct { float p[3], n[3]; unsigned col; float st[2]; } ClayV;   /* kind 0x35: 0x24 */
typedef struct { float p[3], n[3]; unsigned col; } ClayV25;              /* kind 0x25: 0x1C */

/* ---- the old stand-in (host_clay.c before the microcode was read), per vertex ---- */
static float fbyte(unsigned v, int sh) { return (float)((v >> sh) & 0xFF) / 255.0f; }
static unsigned char cbyte(float f) { f *= 128.0f; return (unsigned char)(f < 0 ? 0 : f > 255 ? 255 : f + 0.5f); }
static PortVtx ref_xform(const unsigned char *vx, const unsigned char *mat, int lit) {
    FMATRIX w, scrm;
    PortVtx r;
    float p[4], sc[4], col[4], l[3], ld[3][3];
    unsigned argb;
    int i, j;
    memset(&r, 0, sizeof r);
    flmatMul(w, flMATRIX[0], flMATRIX[33]);
    flmatMul(scrm, w, flACRVIEWPROJ);
    p[0] = rdf(vx, 0); p[1] = rdf(vx, 4); p[2] = rdf(vx, 8); p[3] = 1.0f;
    vmul(sc, p, scrm);
    r.x = sc[0] / sc[3] - st_off(0x38C);
    r.y = sc[1] / sc[3] - st_off(0x390);
    memcpy(&argb, vx + 0x18, 4);
    l[0] = l[1] = l[2] = 1.0f;
    if (lit) {
        float n[3];
        for (i = 0; i < 3; i++) {
            float len;
            for (j = 0; j < 3; j++)
                ld[i][j] = -(rdf(flLIGHT[i], 0x34) * flMATRIX[0][j][0] + rdf(flLIGHT[i], 0x38) * flMATRIX[0][j][1] +
                             rdf(flLIGHT[i], 0x3C) * flMATRIX[0][j][2]);
            len = ld[i][0] * ld[i][0] + ld[i][1] * ld[i][1] + ld[i][2] * ld[i][2];
            len = len > 0 ? 1.0f / sqrtf(len) : 0;
            for (j = 0; j < 3; j++) ld[i][j] *= len;
        }
        n[0] = rdf(vx, 0xC); n[1] = rdf(vx, 0x10); n[2] = rdf(vx, 0x14);
        l[0] = fbyte(flAmbient, 16); l[1] = fbyte(flAmbient, 8); l[2] = fbyte(flAmbient, 0);
        for (i = 0; i < 3; i++) {
            float d = n[0] * ld[i][0] + n[1] * ld[i][1] + n[2] * ld[i][2];
            if (d > 0) {
                l[0] += d * rdf(flLIGHT[i], 4); l[1] += d * rdf(flLIGHT[i], 8); l[2] += d * rdf(flLIGHT[i], 0xC);
            }
        }
    }
    col[0] = fbyte(argb, 16) * rdf(mat, 4) * l[0];
    col[1] = fbyte(argb, 8) * rdf(mat, 8) * l[1];
    col[2] = fbyte(argb, 0) * rdf(mat, 0xC) * l[2];
    col[3] = fbyte(argb, 24) * rdf(mat, 0x10);
    for (i = 0; i < 4; i++) r.c[i] = cbyte(col[i]);
    return r;
}

/* screen = (100 + 100x, 100 - 100y) in host frame pixels: ACR directly, PS2 with the GS offset */
static void set_view(void) {
    int one = 1;
    memcpy(flPs2State, &one, 4);   /* frame mode: no field halving */
    memset(flPs2State + 0x38C, 0, 8);
    ident(flMATRIX[0]); ident(flMATRIX[33]); ident(flPS2CLIPPROJ);
    ident(flACRVIEWPROJ);
    flACRVIEWPROJ[0][0] = 100; flACRVIEWPROJ[1][1] = -100; flACRVIEWPROJ[3][0] = 100; flACRVIEWPROJ[3][1] = 100;
    memcpy(flPS2VIEWPROJ, flACRVIEWPROJ, 0x40);
    flPS2VIEWPROJ[3][0] += (float)(0x800 - flWidth / 2);
    flPS2VIEWPROJ[3][1] += (float)(0x800 - flHeight / 2);
}

static VUOut vv(VU1 *u, const unsigned char *vx, unsigned kind, unsigned st) { u->st = st; return vu1_vertex(u, vx, kind); }

static void test_shader_select(void) {
    CHECK(clay_shader(0x102, 0x21000, 0x35) == 0 && clay_shader(0x102, 0x21000, 0x25) == 2);
    CHECK(clay_shader(0x102, 0x121200, 0x35) == 1 && clay_shader(0x102, 0x421000, 0x35) == 0);
    CHECK(clay_shader(0x100, 0x21000, 0x35) == 7 && clay_shader(0x100, 0x21000, 0x25) == 8);
    CHECK(clay_shader(0, 0x21000, 0x35) == 11 && clay_shader(2, 0x21000, 0x25) == 14);
    CHECK(clay_shader(0x8100, 0x21000, 0x35) == 22 && clay_shader(0x8100, 0x21000, 0x25) == -1);
    CHECK(clay_shader(0x104, 0x21000, 0x35) == -1);   /* state 2 bits are not in any key */
    CHECK(clay_shader(0x1000102, 0x21000, 0x25) == 48 && clay_shader(0x1000000, 0x21000, 0x35) == -1);
    CHECK(clay_shader(0x6000000, 0x121200, 0x35) == 49 && clay_shader(0x2000000, 0x21000, 0x35) == -1);
}

static void test_vertex(void) {
    static unsigned char mat[0x4C], light[0x5C];
    ClayV v;
    ClayV25 v25;
    VU1 u;
    VUOut o;
    PortVtx r;
    int i;
    set_view();
    memset(&v, 0, sizeof v);
    v.p[0] = 0.5f; v.p[1] = 0.25f; v.n[2] = 1; v.col = 0xFE804020; v.st[0] = 0.5f; v.st[1] = 0.75f;
    memset(mat, 0, sizeof mat);
    setf(mat, 4, 1, 1, 1, 1);
    /* unlit vertex colour (state 0), kind 0x35: vcol = RGBA * 0.5 ~ stand-in byte/255 * 128 */
    memset(&u, 0, sizeof u); u.I = 128;
    vu1_matrices(&u, 0); vu1_material(&u, mat);
    o = vv(&u, (unsigned char *)&v, 0x35, 0);
    r = ref_xform((unsigned char *)&v, mat, 0);
    CHECK(o.clip == 0 && NEAR(o.v.x, r.x, 1e-3f) && NEAR(o.v.y, r.y, 1e-3f) && NEAR(o.v.x, 150, 1e-3f));
    for (i = 0; i < 4; i++) CHECK(NEAR(o.v.c[i], r.c[i], 1));
    CHECK(o.v.c[0] == 0x40 && o.v.c[1] == 0x20 && o.v.c[2] == 0x10 && o.v.c[3] == 0x7F);
    CHECK(NEAR(o.v.q, 1, 1e-6f) && o.v.s == 0.5f && o.v.t == 0.75f);
    /* lit material colour (0x102), kind 0x35, white material, no light ambient: 128 * (amb + d * lcol), as the
       stand-in with a white vertex; alpha = material alpha * 128 */
    v.col = 0xFFFFFFFF;
    flAmbient = 0x00202020;
    memset(light, 0, sizeof light);
    setf(light, 4, 0.5f, 0.25f, 0.125f, 1);
    setf(light, 0x34, 0, 0, -1, 0);
    memcpy(flLIGHT[0], light, sizeof light);
    memset(flLIGHT[1], 0, 0x5C); memset(flLIGHT[2], 0, 0x5C);
    setf(mat, 0x24, 1, 1, 1, 1);
    memset(&u, 0, sizeof u); u.I = 128;
    vu1_matrices(&u, VU_LIT); vu1_material(&u, mat);
    o = vv(&u, (unsigned char *)&v, 0x35, 0x102);
    r = ref_xform((unsigned char *)&v, mat, 1);
    for (i = 0; i < 3; i++) CHECK(NEAR(o.v.c[i], r.c[i], 1));
    CHECK(o.v.c[0] == (int)(128 * (32 / 255.0f) + 64) && o.v.c[3] == 128);
    /* differences from the stand-in: */
    /* per-light ambient flLIGHT[i]+0x24 (* I) and material ambient +0x24 scale the ambient term */
    setf(light, 0x24, 0.25f, 0, 0, 0); memcpy(flLIGHT[0], light, sizeof light);
    setf(mat, 0x24, 0.5f, 1, 1, 1);
    vu1_matrices(&u, VU_LIT); vu1_material(&u, mat);
    o = vv(&u, (unsigned char *)&v, 0x35, 0x102);
    CHECK(o.v.c[0] == (int)((128 * (32 / 255.0f) + 32) * 0.5f + 64));
    /* saturation: each diffuse term and the ambient clamp at I, and the sum too */
    setf(light, 4, 4, 4, 4, 1); setf(light, 0x24, 0, 0, 0, 0); memcpy(flLIGHT[0], light, sizeof light);
    vu1_matrices(&u, VU_LIT); vu1_material(&u, mat);
    o = vv(&u, (unsigned char *)&v, 0x35, 0x102);
    CHECK(o.v.c[0] == 128 && o.v.c[1] == 128);
    /* lit vertex colour (0x100): ambient is added unmodulated, diffuse = lcol * vcol (no I factor) */
    setf(light, 4, 0.5f, 0.5f, 0.5f, 1); memcpy(flLIGHT[0], light, sizeof light);
    v.col = 0x80404040;   /* vcol 32 (kind 0x35 halves) */
    vu1_matrices(&u, VU_LIT); vu1_material(&u, mat);
    o = vv(&u, (unsigned char *)&v, 0x35, 0x100);
    CHECK(o.v.c[0] == (int)(128 * (32 / 255.0f) + 16) && o.v.c[3] == 0x40);
    /* back-facing normal: max(0, n . l) leaves the ambient only */
    v.n[2] = -1;
    o = vv(&u, (unsigned char *)&v, 0x35, 0x100);
    CHECK(o.v.c[0] == (int)(128 * (32 / 255.0f)));
    v.n[2] = 1;
    /* unlit material colour (0x2): material RGB * I, alpha * 128; kind 0x25 has I = 255 and 0x1C-byte vertices */
    setf(mat, 4, 1, 0.5f, 0, 0.5f);
    memset(&v25, 0, sizeof v25);
    v25.p[0] = 0.5f; v25.col = 0xFFFF0000;
    memset(&u, 0, sizeof u); u.I = 255;
    vu1_matrices(&u, 0); vu1_material(&u, mat);
    o = vv(&u, (unsigned char *)&v25, 0x25, 2);
    CHECK(o.v.c[0] == 255 && o.v.c[1] == 127 && o.v.c[2] == 0 && o.v.c[3] == 64);
    o = vv(&u, (unsigned char *)&v25, 0x25, 0);   /* kind 0x25 vertex colour: RGB as is, A * 0.5 */
    CHECK(o.v.c[0] == 255 && o.v.c[1] == 0 && o.v.c[3] == 127);
    /* CLIPW against W * flPS2CLIPPROJ: outside |w| flags the vertex */
    v.p[0] = 1.5f;
    o = vv(&u, (unsigned char *)&v, 0x35, 0);
    CHECK(o.clip == 1);
    v.p[0] = -1.5f; v.p[2] = 2;
    o = vv(&u, (unsigned char *)&v, 0x35, 0);
    CHECK(o.clip == (2 | 0x10));
    flAmbient = 0;
}

static void test_draw(void) {
    static ClayV vtx[8];
    static ClayV25 v25[8];
    static unsigned char rgba[32 * 32 * 4], mat[0x4C];
    uint16_t strip[16], strip2[16];
    FLMLClay ml;
    FLClay *c;
    float r = 65535.0f;
    unsigned h, h2, th;
    int i;
    flInitialize();
    set_view();
    memcpy(flPs2State + 0x30, &r, 4);
    /* unit quad as one strip 0,1,2,3, kind 0x25 (0x1C vertices), red */
    for (i = 0; i < 4; i++) {
        memset(&v25[i], 0, sizeof v25[i]);
        v25[i].p[0] = (float)(i & 1); v25[i].p[1] = (float)(i >> 1); v25[i].n[2] = 1; v25[i].col = 0xFFFF0000;
    }
    strip[0] = 0x4000 | 4; strip[1] = 0; strip[2] = 1; strip[3] = 2; strip[4] = 3;
    memset(&ml, 0, sizeof ml);
    ml.type = 0x21000; ml.nprim = 1; ml.prims = strip; ml.kind = 0x25; ml.verts = v25; ml.nvert = 4;
    ml.vbytes = 4 * 0x1C; ml.pbytes = 10;
    memset(mat, 0, sizeof mat);
    setf(mat, 4, 1, 1, 1, 1);
    flSetRenderState(0x39, (uintptr_t)mat);   /* flMATERIAL[0] */
    flSetRenderState(1, 0); flSetRenderState(2, 0); flSetRenderState(0x15, 0); flSetRenderState(0x12, 0);
    flSetRenderState(0x5D, 1);
    h = flCreateClayHandle(&ml, 0);
    CHECK(h == 1 && (c = port_clay(h)) != 0);
    CHECK(c->shader == 12 && c->nmat == 1 && c->ntri == 2 && c->nidx == 4 && c->mem != 0);
    flClear(1, 0);
    flMATRIXFLAG = 3;
    CHECK(flExecuteClay(h) == 1 && flMATRIXFLAG == 0);
    CHECK((px(150, 50) & 0xFFFFFF) == 0xFF && (px(110, 90) & 0xFFFFFF) == 0xFF && px(250, 50) == 0xFF000000u);
    /* a render state without a shader: the re-create fails, nothing is drawn */
    flSetRenderState(2, 1);
    flClear(1, 0);
    CHECK(flExecuteClay(h) == 0 && px(150, 50) == 0xFF000000u);
    flSetRenderState(2, 0);
    CHECK(flCreateClayHandle(&ml, 0) == 2 && flReleaseClayHandle(2) == 1);
    flSetRenderState(2, 1);
    CHECK(flCreateClayHandle(&ml, 0) == 0 && port_clay(2) == 0);
    flSetRenderState(2, 0);
    /* no culling: the 0x8000 header bit is ignored, both windings draw */
    strip2[0] = 0x8000 | 3; strip2[1] = 0; strip2[2] = 1; strip2[3] = 2;
    ml.prims = strip2; ml.pbytes = 8;
    h2 = flCreateClayHandle(&ml, 0);
    flClear(1, 0); flExecuteClay(h2);
    CHECK(px(120, 80) != 0xFF000000u);
    flReleaseClayHandle(h2);
    strip2[2] = 2; strip2[3] = 1;
    h2 = flCreateClayHandle(&ml, 0);
    flClear(1, 0); flExecuteClay(h2);
    CHECK(px(120, 80) != 0xFF000000u);
    flReleaseClayHandle(h2);
    /* clip reject: vertex 3 outside the clip box drops both triangles that use it, not the first */
    v25[3].p[0] = 3;
    ml.prims = strip; ml.pbytes = 10;
    h2 = flCreateClayHandle(&ml, 0);
    flClear(1, 0); flExecuteClay(h2);
    CHECK(px(110, 90) != 0xFF000000u && px(190, 10) == 0xFF000000u);
    flReleaseClayHandle(h2);
    v25[3].p[0] = 1;
    /* per-strip materials (0x400000) with the material colour family (state 0x15 = 2): ids 5 then 2 */
    strip2[0] = 0x4000 | 3; strip2[1] = 5; strip2[2] = 0; strip2[3] = 1; strip2[4] = 2;
    strip2[5] = 0x4000 | 3; strip2[6] = 2; strip2[7] = 1; strip2[8] = 3; strip2[9] = 2;
    ml.type = 0x421000; ml.nprim = 2; ml.prims = strip2; ml.pbytes = 20;
    setf(mat, 4, 1, 1, 1, 1); flSetRenderState(0x39 + 5, (uintptr_t)mat);
    setf(mat, 4, 0, 1, 0, 1); flSetRenderState(0x39 + 2, (uintptr_t)mat);   /* green */
    flSetRenderState(0x15, 2);
    h2 = flCreateClayHandle(&ml, 4);
    c = port_clay(h2);
    CHECK(c && c->shader == 14 && c->nmat == 2 && c->mat[0] == 2 && c->mat[1] == 5 && c->nmatchg == 2);
    flClear(1, 0); flExecuteClay(h2);
    /* Constant vertex colour: v2 + edge gradients keeps 0xFF exact (a three-term sum truncated to 0xFE). */
    CHECK((px(110, 90) & 0xFFFFFF) == 0xFFFFFF && (px(190, 10) & 0xFFFFFF) == 0xFF00);
    flReleaseClayHandle(h2);
    flSetRenderState(0x15, 0);
    /* textured (kind 0x35): material +0x44 texture, st from the vertices, vertex colour 0xFF -> 0x7F (~1.0) */
    for (i = 0; i < 4; i++) {
        memset(&vtx[i], 0, sizeof vtx[i]);
        vtx[i].p[0] = (float)(i & 1); vtx[i].p[1] = (float)(i >> 1); vtx[i].n[2] = 1;
        vtx[i].col = 0xFFFFFFFF; vtx[i].st[0] = (float)(i & 1); vtx[i].st[1] = (float)(i >> 1);
    }
    for (i = 0; i < 32 * 32; i++) { rgba[i * 4] = 0; rgba[i * 4 + 1] = 0xFF; rgba[i * 4 + 2] = 0; rgba[i * 4 + 3] = 0xFF; }
    {
        FLThd thd;
        thd.w = 32; thd.h = 32; thd.format = 4; thd.pixels = rgba;
        th = flCreateTextureFromMemory(&thd, 0);
    }
    setf(mat, 4, 1, 1, 1, 1);
    memcpy(mat + 0x44, &th, 4);
    flSetRenderState(0x39, (uintptr_t)mat);
    flReleaseClayHandle(h);
    ml.type = 0x21000; ml.nprim = 1; ml.prims = strip; ml.pbytes = 10; ml.kind = 0x35; ml.verts = vtx;
    ml.vbytes = 4 * 0x24;
    h = flCreateClayHandle(&ml, 2);
    c = port_clay(h);
    CHECK(h == 1 && c->shader == 11 && c->ntex == 1 && c->tex[0] == th);
    flClear(1, 0); flExecuteClay(h);
    CHECK(((px(150, 50) >> 8) & 0xFF) >= 0xFC && (px(150, 50) & 0xFF00FF) == 0);
    flReleaseClayHandle(h);
    flReleaseTextureHandle(th);
}

static void test_variants(void) {
    static unsigned char mat[0x4C], light[0x5C];
    ClayV v;
    VU1 u;
    VUOut o, b;
    int pw;
    set_view();
    memset(&v, 0, sizeof v);
    v.p[0] = 0.5f; v.p[1] = 0.25f; v.n[2] = 1; v.col = 0xFE804020; v.st[0] = 0.5f; v.st[1] = 0.75f;
    memset(mat, 0, sizeof mat);
    setf(mat, 4, 1, 0.5f, 1, 1);
    memset(&u, 0, sizeof u); u.I = 128;
    /* 0x20000 fade: final RGBA * flFadeColor/255 before FTOI0 (alpha too) */
    flFadeColor = 0x80FF8000;   /* A 0x80, R 0xFF, G 0x80, B 0 */
    vu1_matrices(&u, VU_FADE); vu1_material(&u, mat);
    o = vv(&u, (unsigned char *)&v, 0x35, VU_FADE);
    CHECK(o.v.c[0] == 0x40 && o.v.c[1] == (int)(0x20 * (128 / 255.0f)) && o.v.c[2] == 0 &&
          o.v.c[3] == (int)(127 * (128 / 255.0f)));
    o = vv(&u, (unsigned char *)&v, 0x35, VU_FADE | VU_MATCOL);   /* min(I, mat * I) * fade, alpha 128 * fade.a */
    CHECK(o.v.c[0] == 128 && o.v.c[1] == (int)(64 * (128 / 255.0f)) && o.v.c[3] == (int)(128 * (128 / 255.0f)));
    flFadeColor = 0;
    /* 0x4000: st' = (s, t, 1) * flMATRIX[1] rows 0, 1, 3 */
    ident(flMATRIX[1]);
    flMATRIX[1][0][0] = 2; flMATRIX[1][1][0] = 1; flMATRIX[1][3][0] = 0.25f; flMATRIX[1][3][1] = -0.5f;
    vu1_matrices(&u, VU_TEXMAT);
    o = vv(&u, (unsigned char *)&v, 0x35, VU_TEXMAT);
    CHECK(o.v.s == 2 * 0.5f + 0.75f + 0.25f && o.v.t == 0.75f - 0.5f);
    ident(flMATRIX[1]);
    /* 0x8000 fog byte: clamp((end - w) / (end - start) * 255, 0, 255); colour and position unchanged */
    flFogStart = 0; flFogEnd = 4;
    flPS2VIEWPROJ[2][3] = 1;   /* w = 1 + z */
    v.p[2] = 1;
    vu1_matrices(&u, VU_FOG);
    o = vv(&u, (unsigned char *)&v, 0x35, VU_FOG);
    b = vv(&u, (unsigned char *)&v, 0x35, 0);
    CHECK(o.fog == (int)((4 - 2) / 4.0f * 255) && b.fog == 0);
    CHECK(o.v.x == b.v.x && o.v.c[0] == b.v.c[0]);
    v.p[2] = 9;
    o = vv(&u, (unsigned char *)&v, 0x35, VU_FOG);
    CHECK(o.fog == 0);
    v.p[2] = -0.5f;                         /* w = 0.5 < start 1: (4 - 0.5) / 3 * 255 > 255 */
    flFogStart = 1; vu1_matrices(&u, VU_FOG);
    o = vv(&u, (unsigned char *)&v, 0x35, VU_FOG);
    CHECK(o.fog == 255);
    v.p[2] = 0;
    set_view();
    /* 0x106 specular: pass 1 = 0x102 with view-space normal (normalised), pass 2 = Blinn per light, power */
    memset(light, 0, sizeof light);
    setf(light, 4, 0.5f, 0.5f, 0.5f, 1);
    setf(light, 0x14, 1, 0.5f, 0.25f, 1);
    setf(light, 0x34, 0, 0, -1, 0);       /* light along -z: toward the eye at +z; V = -p ~ -z ... */
    memcpy(flLIGHT[0], light, sizeof light);
    memset(flLIGHT[1], 0, 0x5C); memset(flLIGHT[2], 0, 0x5C);
    flAmbient = 0;
    setf(mat, 4, 1, 1, 1, 1);
    setf(mat, 0x14, 1, 1, 1, 1);
    setf(mat, 0x24, 1, 1, 1, 1);
    pw = 4; memcpy(mat + 0x48, &pw, 4);
    memset(&v, 0, sizeof v);
    v.p[2] = -1; v.n[2] = 2;                /* unnormalised normal: specular normalises, base does not */
    vu1_matrices(&u, VU_LIT | VU_MATCOL | VU_SPECULAR); vu1_material(&u, mat);
    CHECK(u.pow_n == 2 && u.pow_sq == 1);
    o = vv(&u, (unsigned char *)&v, 0x35, VU_LIT | VU_MATCOL | VU_SPECULAR);
    CHECK(o.v.c[0] == 64);                  /* n . l = 1 after normalising: 0.5 * 128 */
    /* V = normalise(-(0,0,-1)) = +z, hdir = dir = -z, H = normalise(V - hdir) = +z, n . H = 1 -> full spec colour */
    CHECK(o.spec[0] == 255 && o.spec[1] == 127 && o.spec[2] == 63 && o.spec[3] == 0x80);
    vu1_matrices(&u, VU_LIT | VU_MATCOL); vu1_material(&u, mat);
    b = vv(&u, (unsigned char *)&v, 0x35, VU_LIT | VU_MATCOL);
    CHECK(b.v.c[0] == 128 && b.spec[0] == 0);   /* base: raw |n| = 2 doubles the diffuse (clamped) */
    /* power encodings */
    vu1_matrices(&u, VU_LIT | VU_MATCOL | VU_SPECULAR);
    pw = 1; memcpy(mat + 0x48, &pw, 4); vu1_material(&u, mat); CHECK(u.pow_n == 1 && u.pow_sq);
    pw = 0x100; memcpy(mat + 0x48, &pw, 4); vu1_material(&u, mat); CHECK(u.pow_n == 8 && u.pow_sq);
    pw = 5; memcpy(mat + 0x48, &pw, 4); vu1_material(&u, mat); CHECK(u.pow_n == 4 && !u.pow_sq);
    /* off-axis: n . H = cos 45 -> ^5 */
    v.n[0] = 1; v.n[2] = 1;
    o = vv(&u, (unsigned char *)&v, 0x35, VU_LIT | VU_MATCOL | VU_SPECULAR);
    CHECK(NEAR(o.spec[0], 255 * powf(sqrtf(0.5f), 5), 1));
}

/* 0x40 clipper: a triangle crossing x = w is cut, not dropped; one fully outside a plane is dropped */
static void test_clipper(void) {
    static ClayV25 v[3];
    static unsigned char mat[0x4C];
    uint16_t strip[4];
    FLMLClay ml;
    unsigned h;
    int i;
    set_view();
    memcpy(flPS2VIEWPORT, flPS2VIEWPROJ, 0x40);   /* CLIPPROJ = identity: clip space -> screen as VIEWPROJ */
    for (i = 0; i < 3; i++) memset(&v[i], 0, sizeof v[i]);
    v[0].p[0] = 0; v[0].p[1] = 0;
    v[1].p[0] = 3; v[1].p[1] = 0;               /* outside x <= w */
    v[2].p[0] = 0; v[2].p[1] = 1;
    for (i = 0; i < 3; i++) v[i].col = 0xFFFFFFFF;
    strip[0] = 3; strip[1] = 0; strip[2] = 1; strip[3] = 2;
    memset(&ml, 0, sizeof ml);
    ml.type = 0x21000; ml.nprim = 1; ml.prims = strip; ml.kind = 0x25; ml.verts = v; ml.nvert = 3;
    ml.vbytes = 3 * 0x1C; ml.pbytes = 8;
    memset(mat, 0, sizeof mat); setf(mat, 4, 1, 1, 1, 1);
    flSetRenderState(0x39, (uintptr_t)mat);
    flSetRenderState(1, 0); flSetRenderState(2, 0); flSetRenderState(0x15, 0); flSetRenderState(0x12, 0);
    flSetRenderState(0xC, 0);
    h = flCreateClayHandle(&ml, 0);
    flClear(1, 0); flExecuteClay(h);
    CHECK(px(110, 95) == 0xFF000000u);           /* plain shader: the triangle touching the outside vertex is dropped */
    flReleaseClayHandle(h);
    flSetRenderState(0xC, 1);                    /* state 0x40: key 0x40 alone has no shader */
    CHECK(flCreateClayHandle(&ml, 0) == 0);
    {
        VU1 u;
        VUOut t[3];
        memset(&u, 0, sizeof u); u.I = 255;
        vu1_matrices(&u, VU_CLIP); vu1_material(&u, mat);
        for (i = 0; i < 3; i++) t[i] = vu1_vertex(&u, (unsigned char *)&v[i], 0x25);
        CHECK(t[1].clip == 1 && !t[0].clip && !t[2].clip);
        flClear(1, 0); clip_draw(&u, t, 0);
        CHECK(px(110, 95) != 0xFF000000u && px(195, 99) != 0xFF000000u && px(205, 99) == 0xFF000000u);
        v[0].p[0] = v[2].p[0] = 2;                /* all three outside x <= w: dropped */
        for (i = 0; i < 3; i++) t[i] = vu1_vertex(&u, (unsigned char *)&v[i], 0x25);
        flClear(1, 0); clip_draw(&u, t, 0);
        CHECK(px(250, 95) == 0xFF000000u && px(110, 95) == 0xFF000000u);
    }
    flSetRenderState(0xC, 0);
}

/* Fog (port_draw_triangle_x) and specular pass 2 (tri_draw): one big triangle over pixel (20, 20). */
extern unsigned flFogColor;
static void pxb(int x, int y, unsigned char o[4]) { uint32_t v = px(x, y); memcpy(o, &v, 4); }
static void test_fog_spec(void) {
    static const PortGsCtx cs = { 0x2A, 0 };   /* (0 - 0) * FIX + Cs: plain write, no test */
    PortVtx v[3];
    VUOut t[3];
    VU1 u;
    unsigned char f[3], o[4];
    int i;
    flInitialize();
    memset(v, 0, sizeof v);
    v[0].x = 0; v[0].y = 0; v[1].x = 100; v[1].y = 0; v[2].x = 0; v[2].y = 100;
    for (i = 0; i < 3; i++) { v[i].q = 1; v[i].c[0] = 200; v[i].c[1] = 100; v[i].c[2] = 0; v[i].c[3] = 0x80; }
    flFogColor = 0x0010FF40;   /* FOGCOL R 0x10, G 0xFF, B 0x40 */
    f[0] = f[1] = f[2] = 255;   /* GS raster fog (F * C >> 8): F = 255 still drops C by one level */
    flClear(1, 0); port_draw_triangle_x(v, 0, f, &cs); pxb(20, 20, o);
    CHECK(o[0] == 199 && o[1] == 99 && o[2] == 0);
    f[0] = f[1] = f[2] = 0;     /* full fog */
    flClear(1, 0); port_draw_triangle_x(v, 0, f, &cs); pxb(20, 20, o);
    CHECK(o[0] == 0x0F && o[1] == 0xFE && o[2] == 0x3F && o[3] == 0x80);   /* (255 * FOGCOL) >> 8 */
    f[0] = f[1] = f[2] = 128;
    flClear(1, 0); port_draw_triangle_x(v, 0, f, &cs); pxb(20, 20, o);
    CHECK(o[0] == ((128 * 200) >> 8) + ((127 * 0x10) >> 8) && o[1] == ((128 * 100) >> 8) + ((127 * 255) >> 8) && o[2] == (127 * 0x40) >> 8);
    f[0] = 0; f[1] = f[2] = 255;   /* F interpolated: near vertex 0 mostly fogged */
    flClear(1, 0); port_draw_triangle_x(v, 0, f, &cs); pxb(1, 1, o);
    CHECK(o[1] > 240);
    /* specular: pass 1 then pass 2 additive (ALPHA_2 0x80_00000029, TEST_2 0x5000F: Z GEQUAL, so same Z passes) */
    memset(&u, 0, sizeof u);
    u.st = VU_SPECULAR;
    memset(t, 0, sizeof t);
    for (i = 0; i < 3; i++) {
        t[i].v = v[i]; t[i].v.c[0] = 100; t[i].v.c[1] = 20; t[i].v.c[2] = 0;
        t[i].spec[0] = 100; t[i].spec[1] = 50; t[i].spec[2] = 30; t[i].spec[3] = 0x80;
    }
    port_gs_test = 0;
    flSystemRenderOperation = 0x01;   /* ALPHA F|0xA8: (0 - 0) * FIX + Cs */
    flClear(1, 0); tri_draw(&u, t, 0); pxb(20, 20, o);
    CHECK(o[0] == 200 && o[1] == 70 && o[2] == 30);
    t[0].spec[0] = t[1].spec[0] = t[2].spec[0] = 200;   /* clamps at 255 */
    flClear(1, 0); tri_draw(&u, t, 0); pxb(20, 20, o);
    CHECK(o[0] == 255);
    flSystemRenderOperation = 0;
}

/* Top byte 1 (sphere map) and 6 (skinned: A base, B outline, C toon ramp). */
typedef struct { float p[3], n[3]; unsigned col; float st[2]; unsigned w; } ClayV235;   /* 0x28 */
static void test_env_skin(void) {
    static unsigned char mat[0x4C];
    ClayV25 e;
    ClayV235 w;
    VU1 u;
    VUOut o;
    SkinOut so, tri[3];
    int bones[4] = {1, 2, 0, 0}, i;
    set_view();
    memset(&u, 0, sizeof u);
    u.I = 128.0f;
    vu1_matrices(&u, 0);
    memset(mat, 0, sizeof mat);
    setf(mat, 4, 0.5f, 2.0f, 0.25f, 1.0f);
    vu1_material(&u, mat);
    memset(&e, 0, sizeof e);
    e.n[0] = 1; e.n[1] = -0.5f;   /* raw normal, not normalised: ST = n.xy * 0.5 + 0.5 */
    o = vu1_vertex_env(&u, (const unsigned char *)&e);
    CHECK(NEAR(o.v.s, 1.0f, 1e-6f) && NEAR(o.v.t, 0.25f, 1e-6f) && o.v.q == 1.0f);
    CHECK(o.v.c[0] == 64 && o.v.c[1] == 128 && o.v.c[2] == 32 && o.v.c[3] == 128);
    CHECK(NEAR(o.v.x, 100, 1e-3f) && NEAR(o.v.y, 100, 1e-3f));   /* origin -> viewport centre as the base shaders */
    /* skin: bone 1 = translate x +1, bone 2 = translate y +1, weights 0.6 / 0.4 */
    ident(flMATRIX[1]); ident(flMATRIX[2]);
    flMATRIX[1][3][0] = 1; flMATRIX[2][3][1] = 1;
    flMATRIXFLAG = 0x6;   /* bits 1, 2: times flMATRIX[33] (identity) in place */
    memset(flLIGHT, 0, sizeof flLIGHT);
    { float d = -1.0f; memcpy(flLIGHT[0] + 0x3C, &d, 4); }   /* qw9 = -dir = (0, 0, 1) */
    vu1_bones(&u);
    flMATRIXFLAG = 0;
    memset(&w, 0, sizeof w);
    w.n[2] = 2;                       /* normalised by the program */
    w.col = 0xFF804020; w.st[0] = 0.25f; w.st[1] = 0.75f;
    w.w = (153u << 24) | (102u << 16);   /* bytes 3, 2 = weights of bones[0], bones[1] */
    vu1_vertex_skin(&u, (const unsigned char *)&w, bones, &so);
    /* p' = (0.6, 0.4, 0): screen x = 100 + 60, y = 100 - 40 */
    CHECK(NEAR(so.a.v.x, 160, 0.01f) && NEAR(so.a.v.y, 60, 0.01f));
    CHECK(so.a.v.c[0] == 64 && so.a.v.c[1] == 32 && so.a.v.c[2] == 16 && so.a.v.c[3] == 0x80);
    CHECK(NEAR(so.a.v.s, 0.25f, 1e-6f) && NEAR(so.a.v.t, 0.75f, 1e-6f));
    CHECK(NEAR(so.n[2], 1, 1e-6f) && NEAR(so.c.v.t, 1.0f, 1e-6f) && so.c.v.s == 0 && so.c.v.q == 1.0f);
    CHECK(NEAR(so.e[2], 1, 1e-6f) && so.b.v.c[0] == 0 && so.b.v.c[3] == 0x80);   /* outline: p' + n' */
    /* outline facing: f = (e1 - e0) x (e2 - e0) oriented by n'; kicked iff its z is negative */
    memset(tri, 0, sizeof tri);
    tri[1].e[0] = 1; tri[2].e[1] = 1;   /* f = (1, 0, 0) x (0, 1, 0) = (0, 0, 1) */
    tri[2].n[2] = -1;                   /* f . n' < 0: s = -1, f.z * s < 0 -> kick */
    CHECK(skin_outline_kick(tri));
    tri[2].n[2] = 1;                    /* f . n' > 0: s = 1, f.z * s > 0 -> no kick */
    CHECK(!skin_outline_kick(tri));
    for (i = 0; i < 3; i++) memset(flMATRIX[i], 0, sizeof(FMATRIX));
}

/* The only top-byte-0 weighted descriptors are ids 1/6. Four distinct bones,
   non-unit normals and a non-identity view catch world/view applied twice. */
static void test_weighted(void) {
    VU1 u;
    VUOut o;
    ClayV235 v[3];
    unsigned char mat[0x4C];
    unsigned keys[] = {0x20102, 0x100, 0x20100, 0, 2, 0x20000, 0x20002};
    int bones[4] = {1, 2, 3, 31}, i, spec;
    uint16_t strip[] = {3, 0x0102, 0x031F, 0, 1, 2};
    FLMLClay ml;
    unsigned h;
    set_view();
    for (i = 0; i < 7; i++) CHECK(clay_shader(keys[i], 0x121200, 0x35) == -1);
    memset(mat, 0, sizeof mat); setf(mat, 4, 0.5f, 0.25f, 1, 1);
    setf(mat, 0x14, 1, 0.5f, 0.25f, 1); setf(mat, 0x24, 1, 1, 1, 1);
    memset(flLIGHT, 0, sizeof flLIGHT); flAmbient = 0;
    setf(flLIGHT[0], 4, 1, 1, 1, 1); setf(flLIGHT[0], 0x14, 1, 1, 1, 1);
    setf(flLIGHT[0], 0x34, 0, 0, -1, 0);
    for (i = 0; i < 32; i++) ident(flMATRIX[i]);
    flMATRIX[0][3][0] = 10;  /* unused world matrix must not move a weighted vertex */
    for (i = 0; i < 4; i++) flMATRIX[bones[i]][3][0] = (float)i * 0.2f;
    flMATRIX[33][3][1] = 0.1f;
    memset(v, 0, sizeof v);
    v[0].p[2] = -0.5f; v[0].n[2] = 4; v[0].w = 0x66334C1A; /* 102,51,76,26: sum 255 */
    v[0].st[0] = 0.25f; v[0].st[1] = 0.75f;
    for (spec = 0; spec < 2; spec++) {
        unsigned st = 0x102 | (spec ? VU_SPECULAR : 0);
        memset(&u, 0, sizeof u); u.I = 128;
        flMATRIXFLAG = spec ? 0 : 0x8000000Eu;
        vu1_weighted_matrices(&u, st); flMATRIXFLAG = 0;
        memcpy(u.bones, bones, sizeof bones); vu1_material(&u, mat);
        o = vu1_vertex(&u, (unsigned char *)v, 0x35);
        CHECK(NEAR(o.v.x, 100 + 100 * (51 * 0.2f + 76 * 0.4f + 26 * 0.6f) / 255, 0.01f));
        CHECK(NEAR(o.v.y, 90, 0.01f) && NEAR(o.v.z, -0.5f, 1e-6f));
        CHECK(o.v.c[0] == 64 && o.v.c[1] == 32 && o.v.c[2] == 128 && o.v.c[3] == 128);
        CHECK(NEAR(o.v.s, 0.25f, 1e-6f) && NEAR(o.v.t, 0.75f, 1e-6f) && !o.clip);
        if (spec) CHECK(o.spec[0] > 200 && o.spec[1] > 100 && o.spec[3] == 128);
        else CHECK(o.spec[0] == 0);
    }
    /* Packed weights are not normalised to sum 1. */
    v[0].w = 0x80000000;
    o = vu1_vertex(&u, (unsigned char *)v, 0x35);
    CHECK(NEAR(o.v.y, 100 - 10 * 128.0f / 255, 0.01f));
    /* Handle path consumes strip-local ids and 0x28 stride; moves the triangle to x=150. */
    set_view();
    for (i = 0; i < 32; i++) ident(flMATRIX[i]);
    flMATRIX[0][3][0] = 10; flMATRIX[1][3][0] = 0.5f;
    for (i = 0; i < 3; i++) {
        memset(&v[i], 0, sizeof v[i]); v[i].n[2] = 3; v[i].w = 0xFF000000;
    }
    v[1].p[0] = 0.4f; v[2].p[1] = 0.4f;
    memset(&ml, 0, sizeof ml); ml.type = 0x121200; ml.kind = 0x35;
    ml.nprim = 1; ml.prims = strip; ml.pbytes = sizeof strip;
    ml.nvert = 3; ml.verts = v; ml.vbytes = sizeof v;
    flSetRenderState(0x39, (uintptr_t)mat);
    flSystemRenderState = 0x102; flSystemRenderOperation = 1; port_gs_test = 0;
    h = flCreateClayHandle(&ml, 0); CHECK(h && port_clay(h)->shader == 1);
    flMATRIXFLAG = 2; flClear(1, 0); CHECK(flExecuteClay(h) && flMATRIXFLAG == 0);
    CHECK(px(155, 95) != 0xFF000000u && px(105, 95) == 0xFF000000u);
    flReleaseClayHandle(h);
    flSystemRenderState = 0;
}

/* Context 2 order (FLIB "Context 2 is order-dependent"). ELF: every A+D chain that writes context 2 (0x36BAE0,
   0x36D8F0, 0x36E240, 0x3765E0) sets ALPHA_2 = 0x80_00000029 (additive), TEST_2 = 0x5000F (Z GEQUAL), TEX1_2 = 0x60;
   flFlip's reset table (A+D at 0x380720) sets TEST_2 = 0x7000F (Z GREATER) only; the toon chain 0x3771F0 has no
   DIRECT and draws with whatever is current (port_ctx2). Specular pass 2 is the host's A+D chain. */
static void test_ctx2_order(void) {
    static const PortGsCtx base = { 0x2A, 0x5000F };   /* plain write, Z GEQUAL: sets Z */
    const long long add = (0x80LL << 32) | 0x29;
    PortVtx v[3], w[3];
    VUOut t[3];
    VU1 u;
    unsigned char o[4];
    int i;
    flInitialize();
    CHECK(port_ctx2.alpha == add && port_ctx2.test == 0x5000F && port_ctx2_tex1 == 0x60);
    flFlip(0);
    CHECK(port_ctx2.alpha == add && port_ctx2.test == 0x7000F && port_ctx2_tex1 == 0x60);   /* TEST_2 only */
    memset(v, 0, sizeof v);
    v[0].x = 0; v[0].y = 0; v[1].x = 100; v[1].y = 0; v[2].x = 0; v[2].y = 100;
    for (i = 0; i < 3; i++) { v[i].z = 1000; v[i].q = 1; v[i].c[0] = 100; v[i].c[1] = 20; v[i].c[3] = 0x80; }
    memcpy(w, v, sizeof w);
    for (i = 0; i < 3; i++) { w[i].c[0] = 50; w[i].c[1] = 50; w[i].c[2] = 50; }
    /* after a flip (toon inherits): same Z fails GREATER, nearer Z passes */
    flClear(1, 0); port_zbuffer_clear();
    port_draw_triangle_x(v, 0, 0, &base); port_draw_triangle_x(w, 0, 0, &port_ctx2); pxb(20, 20, o);
    CHECK(o[0] == 100 && o[1] == 20 && o[2] == 0);
    for (i = 0; i < 3; i++) w[i].z = 1001;
    port_draw_triangle_x(w, 0, 0, &port_ctx2); pxb(20, 20, o);
    CHECK(o[0] == 150 && o[1] == 70 && o[2] == 50);
    /* specular pass 2 (A+D chain) restores GEQUAL; a following toon-style draw at the same Z then passes */
    memset(&u, 0, sizeof u);
    u.st = VU_SPECULAR;
    memset(t, 0, sizeof t);
    for (i = 0; i < 3; i++) { t[i].v = v[i]; t[i].spec[3] = 0x80; }
    port_gs_test = 0;
    flSystemRenderOperation = 0x01;   /* pass 1 plain write */
    flClear(1, 0); port_zbuffer_clear();
    tri_draw(&u, t, 0);
    flSystemRenderOperation = 0;
    CHECK(port_ctx2.test == 0x5000F && port_ctx2.alpha == add && port_ctx2_tex1 == 0x60);
    for (i = 0; i < 3; i++) w[i].z = 1000;
    port_draw_triangle_x(w, 0, 0, &port_ctx2); pxb(20, 20, o);
    CHECK(o[0] == 150 && o[1] == 70 && o[2] == 50);
}

/* Mixed 2D/3D scene depth and Context-2 ramp ordering (P12).
 * Verifies that interleaved 2D sprites (Context 1) and 3D clay models (Context 2 toon ramp / specular)
 * render with correct depth arbitration and Z-testing against GS dump state semantics. */
static void test_mixed_scene_depth(void) {
    PortVtx spr[3], clay_base[3], clay_ramp[3];
    unsigned char o[4];
    int i;

    flInitialize();
    flClear(1, 0);
    port_zbuffer_clear();
    flSystemRenderOperation = 0x01; /* ALPHA F|0xA8: (0 - 0) * FIX + Cs */

    /* 1. 3D Clay base pass at Z=500.0f (context 1, plain write) */
    memset(clay_base, 0, sizeof clay_base);
    clay_base[0].x = 10; clay_base[0].y = 10;
    clay_base[1].x = 80; clay_base[1].y = 10;
    clay_base[2].x = 10; clay_base[2].y = 80;
    for (i = 0; i < 3; i++) {
        clay_base[i].z = 500.0f;
        clay_base[i].q = 1.0f;
        clay_base[i].c[0] = 120; clay_base[i].c[1] = 40; clay_base[i].c[2] = 20; clay_base[i].c[3] = 0x80;
    }
    port_gs_send_test(1); /* 0x5000F: Z GEQUAL */
    port_draw_triangle_x(clay_base, 0, 0, 0);

    pxb(20, 20, o);
    CHECK(o[0] == 120 && o[1] == 40 && o[2] == 20);

    /* 2. Context-2 Toon Ramp pass at same Z=500.0f (inherits context 2, additive blending) */
    memcpy(clay_ramp, clay_base, sizeof clay_ramp);
    for (i = 0; i < 3; i++) {
        clay_ramp[i].c[0] = 30; clay_ramp[i].c[1] = 30; clay_ramp[i].c[2] = 30; clay_ramp[i].c[3] = 0x80;
    }
    port_ctx2_ad_chain(); /* Sets additive blend + 0x5000F Z GEQUAL */
    port_draw_triangle_x(clay_ramp, 0, 0, &port_ctx2);

    pxb(20, 20, o);
    /* Color should be additive: 120+30=150, 40+30=70, 20+30=50 */
    CHECK(o[0] == 150 && o[1] == 70 && o[2] == 50);

    /* 3. Interleaved 2D sprite at occluding nearer Z=600.0f (higher Z = nearer in PS2 GS) */
    memset(spr, 0, sizeof spr);
    spr[0].x = 10; spr[0].y = 10;
    spr[1].x = 50; spr[1].y = 10;
    spr[2].x = 10; spr[2].y = 50;
    for (i = 0; i < 3; i++) {
        spr[i].z = 600.0f; /* Nearer */
        spr[i].q = 1.0f;
        spr[i].c[0] = 10; spr[i].c[1] = 200; spr[i].c[2] = 10; spr[i].c[3] = 0x80;
    }
    flSystemRenderOperation = 0x01; /* plain replace */
    port_gs_send_test(1);           /* 0x5000F: Z GEQUAL */
    port_draw_triangle_x(spr, 0, 0, 0);

    /* Overlapped region (20, 20) should now show the nearer 2D sprite */
    pxb(20, 20, o);
    CHECK(o[0] == 10 && o[1] == 200 && o[2] == 10);

    /* Non-overlapped region (60, 20) should still show the clay model */
    pxb(60, 20, o);
    CHECK(o[0] == 150 && o[1] == 70 && o[2] == 50);

    /* 4. Occluded 2D sprite behind at Z=400.0f (should fail Z GEQUAL test and not overwrite) */
    for (i = 0; i < 3; i++) {
        spr[i].z = 400.0f; /* Further */
        spr[i].c[0] = 255; spr[i].c[1] = 0; spr[i].c[2] = 255;
    }
    port_draw_triangle_x(spr, 0, 0, 0);

    pxb(60, 20, o);
    CHECK(o[0] == 150 && o[1] == 70 && o[2] == 50);

    flSystemRenderOperation = 0;
}

static void test_primitive_bounds(void) {
    FLClay c;
    uint16_t strip[] = { 3, 32, 0, 1, 2 };
    int size;
    memset(&c, 0, sizeof c);
    c.ml.type = 0x401000; c.ml.nprim = 2; c.ml.prims = strip;
    for (size = 0; size < (int)sizeof strip; size++) {
        c.ml.pbytes = size;
        CHECK(clay_strip_end(&c, strip) == NULL);
        clay_size(&c);
        CHECK(c.nidx == 0 && c.nmat == 0);
    }
    c.ml.pbytes = sizeof strip;
    CHECK(clay_strip_end(&c, strip) == strip + 5);
    CHECK(clay_strip_end(&c, strip + 5) == NULL);
    clay_size(&c); /* material 32 is reported and excluded; second primitive is truncated */
    CHECK(c.nidx == 3 && c.nmat == 0 && c.ntri == 1);
    c.ml.pbytes = -1;
    CHECK(clay_strip_end(&c, strip) == NULL);
    CHECK(flCreateClayHandle(NULL, 0) == 0);
    c.ml.verts = strip;
    CHECK(flCreateClayHandle(&c.ml, 0) == 0);
    c.ml.pbytes = 0x7FFFFFFF;
    CHECK(flCreateClayHandle(&c.ml, 0) == 0);
}

int plAMOGetModelNum(const void *amo);
int plAMOGetMaterialNum(const void *amo);
int plAMOSetMaterialData(const void *amo, int idx, void *dst);
int plAMOGetMaterialListNum(const void *amo, int idx);
int plAMOGetMaterialList(const void *amo, int idx, void *out);
int plAMOCreateClayFromImage(FLMLClay *ml, const void *amo, int idx);
int ConvertModelMeshAMO(FLMLClay *ml, const void *mesh);
int plVertexGetSize(const void *kind_ptr);
typedef struct { uintptr_t ptr; int index; } FMSFrame;   /* as host_mem.c */
int flGetFrame(FMSFrame *f);
void flReleaseFrame(FMSFrame *f);

typedef struct {
    unsigned char buf[4096];
    int pos;
} AmoBuf;

static int amo_u32(AmoBuf *b, uint32_t v) {
    int p = b->pos;
    memcpy(b->buf + p, &v, 4);
    b->pos += 4;
    return p;
}

static int amo_f32(AmoBuf *b, float v) {
    int p = b->pos;
    memcpy(b->buf + p, &v, 4);
    b->pos += 4;
    return p;
}

static void amo_patch(AmoBuf *b, int off, uint32_t v) {
    memcpy(b->buf + off, &v, 4);
}

static void test_amo_and_vertex_size(void) {
    uint32_t kv[3];
    AmoBuf a;
    int off_model_sec, off_m0, off_m1, off_mat_sec, off_mat0, off_mat1, off_tex_sec, off_t0;
    int off_attr, mat_list[2];
    unsigned char mat_dst[0x4C];
    FLMLClay ml;
    FMSFrame frame;
    unsigned h;
    float f;
    uint32_t col_u32;

    /* plVertexGetSize */
    kv[0] = 0x35; kv[1] = 0; kv[2] = 3;
    CHECK(plVertexGetSize(kv) == 3 * 0x24);
    kv[0] = 0x25; kv[2] = 4;
    CHECK(plVertexGetSize(kv) == 4 * 0x1C);
    kv[0] = 0x235; kv[2] = 2;
    CHECK(plVertexGetSize(kv) == 2 * 0x28);
    kv[0] = 0x81; kv[2] = 2;
    CHECK(plVertexGetSize(kv) == 2 * (12 + 16));
    kv[0] = 0x8; kv[2] = 2;
    CHECK(plVertexGetSize(kv) == 0);

    /* Synthetic AMO container: model section (2 meshes), material section (2), texture section (1) */
    memset(&a, 0, sizeof a);
    amo_u32(&a, 1 | 2 | 4); amo_u32(&a, 3); amo_u32(&a, 0xC);

    /* Section 1: models (2) */
    off_model_sec = a.pos;
    amo_u32(&a, 1); amo_u32(&a, 2); amo_u32(&a, 0);

    /* Model 0: NormalModel (0xDF00), 2 strips (mat 0 culled, mat 1 two-sided), 3 verts */
    off_m0 = a.pos;
    amo_u32(&a, 0xDF02); amo_u32(&a, 7); amo_u32(&a, 0);
    off_attr = a.pos; amo_u32(&a, 0x100); amo_u32(&a, 2); amo_u32(&a, 0); /* prims */
    amo_u32(&a, 0x80000003u); amo_u32(&a, 0); amo_u32(&a, 1); amo_u32(&a, 2);
    amo_u32(&a, 3u);          amo_u32(&a, 2); amo_u32(&a, 1); amo_u32(&a, 0);
    amo_patch(&a, off_attr + 8, (uint32_t)(a.pos - off_attr));

    off_attr = a.pos; amo_u32(&a, 0x200); amo_u32(&a, 2); amo_u32(&a, 0); /* matlist */
    amo_u32(&a, 0); amo_u32(&a, 1);
    amo_patch(&a, off_attr + 8, (uint32_t)(a.pos - off_attr));

    off_attr = a.pos; amo_u32(&a, 0x400); amo_u32(&a, 2); amo_u32(&a, 0); /* matidx */
    amo_u32(&a, 0); amo_u32(&a, 1);
    amo_patch(&a, off_attr + 8, (uint32_t)(a.pos - off_attr));

    off_attr = a.pos; amo_u32(&a, 0x800); amo_u32(&a, 3); amo_u32(&a, 0); /* pos */
    amo_f32(&a, 1.0f); amo_f32(&a, 2.0f); amo_f32(&a, 3.0f);
    amo_f32(&a, 4.0f); amo_f32(&a, 5.0f); amo_f32(&a, 6.0f);
    amo_f32(&a, 7.0f); amo_f32(&a, 8.0f); amo_f32(&a, 9.0f);
    amo_patch(&a, off_attr + 8, (uint32_t)(a.pos - off_attr));

    off_attr = a.pos; amo_u32(&a, 0x1000); amo_u32(&a, 3); amo_u32(&a, 0); /* normal */
    amo_f32(&a, 0.0f); amo_f32(&a, 0.0f); amo_f32(&a, 1.0f);
    amo_f32(&a, 0.0f); amo_f32(&a, 1.0f); amo_f32(&a, 0.0f);
    amo_f32(&a, 1.0f); amo_f32(&a, 0.0f); amo_f32(&a, 0.0f);
    amo_patch(&a, off_attr + 8, (uint32_t)(a.pos - off_attr));

    off_attr = a.pos; amo_u32(&a, 0x4000); amo_u32(&a, 3); amo_u32(&a, 0); /* st */
    amo_f32(&a, 0.25f); amo_f32(&a, 0.5f);
    amo_f32(&a, 0.75f); amo_f32(&a, 0.5f);
    amo_f32(&a, 0.5f);  amo_f32(&a, 1.0f);
    amo_patch(&a, off_attr + 8, (uint32_t)(a.pos - off_attr));

    off_attr = a.pos; amo_u32(&a, 0x8000); amo_u32(&a, 3); amo_u32(&a, 0); /* color */
    amo_f32(&a, 255.0f); amo_f32(&a, 128.0f); amo_f32(&a, 64.0f); amo_f32(&a, 32.0f);
    amo_f32(&a, 10.0f);  amo_f32(&a, 20.0f);  amo_f32(&a, 30.0f); amo_f32(&a, 40.0f);
    amo_f32(&a, 1.0f);   amo_f32(&a, 2.0f);   amo_f32(&a, 3.0f);  amo_f32(&a, 4.0f);
    amo_patch(&a, off_attr + 8, (uint32_t)(a.pos - off_attr));
    amo_patch(&a, off_m0 + 8, (uint32_t)(a.pos - off_m0));

    /* Model 1: NormalModel2 (0x9F00, no ST, single material) */
    off_m1 = a.pos;
    amo_u32(&a, 0x9F02); amo_u32(&a, 6); amo_u32(&a, 0);
    off_attr = a.pos; amo_u32(&a, 0x100); amo_u32(&a, 1); amo_u32(&a, 0);
    amo_u32(&a, 3u); amo_u32(&a, 0); amo_u32(&a, 1); amo_u32(&a, 2);
    amo_patch(&a, off_attr + 8, (uint32_t)(a.pos - off_attr));
    off_attr = a.pos; amo_u32(&a, 0x200); amo_u32(&a, 1); amo_u32(&a, 0);
    amo_u32(&a, 0);
    amo_patch(&a, off_attr + 8, (uint32_t)(a.pos - off_attr));
    off_attr = a.pos; amo_u32(&a, 0x400); amo_u32(&a, 1); amo_u32(&a, 0);
    amo_u32(&a, 0);
    amo_patch(&a, off_attr + 8, (uint32_t)(a.pos - off_attr));
    off_attr = a.pos; amo_u32(&a, 0x800); amo_u32(&a, 3); amo_u32(&a, 0);
    a.pos += 3 * 12;
    amo_patch(&a, off_attr + 8, (uint32_t)(a.pos - off_attr));
    off_attr = a.pos; amo_u32(&a, 0x1000); amo_u32(&a, 3); amo_u32(&a, 0);
    a.pos += 3 * 12;
    amo_patch(&a, off_attr + 8, (uint32_t)(a.pos - off_attr));
    off_attr = a.pos; amo_u32(&a, 0x8000); amo_u32(&a, 3); amo_u32(&a, 0);
    a.pos += 3 * 16;
    amo_patch(&a, off_attr + 8, (uint32_t)(a.pos - off_attr));
    amo_patch(&a, off_m1 + 8, (uint32_t)(a.pos - off_m1));
    amo_patch(&a, off_model_sec + 8, (uint32_t)(a.pos - off_model_sec));

    /* Section 2: materials (2) */
    off_mat_sec = a.pos;
    amo_u32(&a, 2); amo_u32(&a, 2); amo_u32(&a, 0);
    off_mat0 = a.pos;
    amo_u32(&a, 0); amo_u32(&a, 0); amo_u32(&a, 0);
    a.pos += 0x104;
    setf(a.buf, off_mat0 + 0xC + 0x00, 0.1f, 0.2f, 0.3f, 1.0f); /* specular */
    setf(a.buf, off_mat0 + 0xC + 0x10, 0.5f, 0.6f, 0.7f, 0.8f); /* diffuse */
    setf(a.buf, off_mat0 + 0xC + 0x20, 0.2f, 0.2f, 0.2f, 1.0f); /* ambient */
    f = 16.0f; memcpy(a.buf + off_mat0 + 0xC + 0x30, &f, 4);
    amo_patch(&a, off_mat0 + 0xC + 0x34, 1); /* has_tex */
    amo_patch(&a, off_mat0 + 0xC + 0x100, 0); /* tex_idx */
    amo_patch(&a, off_mat0 + 8, (uint32_t)(a.pos - off_mat0));

    off_mat1 = a.pos;
    amo_u32(&a, 0); amo_u32(&a, 0); amo_u32(&a, 0);
    a.pos += 0x104;
    amo_patch(&a, off_mat1 + 0xC + 0x34, 0); /* has_tex = 0 */
    amo_patch(&a, off_mat1 + 8, (uint32_t)(a.pos - off_mat1));
    amo_patch(&a, off_mat_sec + 8, (uint32_t)(a.pos - off_mat_sec));

    /* Section 4: textures (1) */
    off_tex_sec = a.pos;
    amo_u32(&a, 4); amo_u32(&a, 1); amo_u32(&a, 0);
    off_t0 = a.pos;
    amo_u32(&a, 0); amo_u32(&a, 0); amo_u32(&a, 0x10);
    amo_u32(&a, 0x12345u);
    amo_patch(&a, off_tex_sec + 8, (uint32_t)(a.pos - off_tex_sec));

    CHECK(plAMOGetModelNum(a.buf) == 2);
    CHECK(plAMOGetMaterialNum(a.buf) == 2);
    CHECK(plAMOGetMaterialListNum(a.buf, 0) == 2);
    CHECK(plAMOGetMaterialList(a.buf, 0, mat_list) == 1 && mat_list[0] == 0 && mat_list[1] == 1);
    CHECK(plAMOSetMaterialData(a.buf, 0, mat_dst) == 1);
    CHECK(*(int32_t *)(mat_dst + 0x44) == 0x12345 && *(int32_t *)(mat_dst + 0x48) == 16);
    CHECK(NEAR(rdf(mat_dst, 0x04), 0.5f, 1e-6f) && NEAR(rdf(mat_dst, 0x24), 0.1f, 1e-6f));
    CHECK(plAMOSetMaterialData(a.buf, 1, mat_dst) == 1 && *(int32_t *)(mat_dst + 0x44) == 0);

    flInitialize();
    flGetFrame(&frame);
    memset(&ml, 0, sizeof ml);
    CHECK(plAMOCreateClayFromImage(&ml, a.buf, 0) == 1);
    CHECK(ml.type == (0x21000u | 0x400000u) && ml.kind == 0x35u && ml.nprim == 2 && ml.nvert == 3 && ml.nmatlist == 2);
    CHECK(ml.vbytes == 3 * 0x24 && ml.pbytes == (2 + 6 + 2) * 2);
    CHECK(((const uint16_t *)ml.prims)[0] == 0x8003u && ((const uint16_t *)ml.prims)[1] == 0);
    CHECK(((const uint16_t *)ml.prims)[5] == 0x4003u && ((const uint16_t *)ml.prims)[6] == 1);
    memcpy(&col_u32, (const unsigned char *)ml.verts + 0x18, 4);
    CHECK(col_u32 == 0x20FF8040u);
    flSystemRenderState = 0x102;
    h = flCreateClayHandle(&ml, 6);
    CHECK(h != 0 && port_clay(h)->nmat == 2 && port_clay(h)->ntri == 2);
    flReleaseClayHandle(h);

    memset(&ml, 0, sizeof ml);
    CHECK(plAMOCreateClayFromImage(&ml, a.buf, 1) == 1);
    CHECK(ml.type == 0x21000u && ml.kind == 0x25u && ml.nprim == 1 && ml.nvert == 3 && ml.vbytes == 3 * 0x1C);
    flReleaseFrame(&frame);

    /* WeightModel (0x3DF00) */
    memset(&a, 0, sizeof a);
    off_m0 = a.pos;
    amo_u32(&a, 0x3DF02); amo_u32(&a, 8); amo_u32(&a, 0);
    off_attr = a.pos; amo_u32(&a, 0x100); amo_u32(&a, 1); amo_u32(&a, 0);
    amo_u32(&a, 3u); amo_u32(&a, 0); amo_u32(&a, 1); amo_u32(&a, 2);
    amo_patch(&a, off_attr + 8, (uint32_t)(a.pos - off_attr));
    off_attr = a.pos; amo_u32(&a, 0x400); amo_u32(&a, 1); amo_u32(&a, 0);
    amo_u32(&a, 0);
    amo_patch(&a, off_attr + 8, (uint32_t)(a.pos - off_attr));
    off_attr = a.pos; amo_u32(&a, 0x800); amo_u32(&a, 3); amo_u32(&a, 0);
    a.pos += 3 * 12;
    amo_patch(&a, off_attr + 8, (uint32_t)(a.pos - off_attr));
    off_attr = a.pos; amo_u32(&a, 0x1000); amo_u32(&a, 3); amo_u32(&a, 0);
    a.pos += 3 * 12;
    amo_patch(&a, off_attr + 8, (uint32_t)(a.pos - off_attr));
    off_attr = a.pos; amo_u32(&a, 0x4000); amo_u32(&a, 3); amo_u32(&a, 0);
    a.pos += 3 * 8;
    amo_patch(&a, off_attr + 8, (uint32_t)(a.pos - off_attr));
    off_attr = a.pos; amo_u32(&a, 0x8000); amo_u32(&a, 3); amo_u32(&a, 0);
    a.pos += 3 * 16;
    amo_patch(&a, off_attr + 8, (uint32_t)(a.pos - off_attr));
    off_attr = a.pos; amo_u32(&a, 0x10000); amo_u32(&a, 3); amo_u32(&a, 0); /* weights */
    amo_u32(&a, 2); amo_u32(&a, 0); amo_f32(&a, 50.0f); amo_u32(&a, 1); amo_f32(&a, 50.0f);
    amo_u32(&a, 1); amo_u32(&a, 2); amo_f32(&a, 100.0f);
    amo_u32(&a, 0);
    amo_patch(&a, off_attr + 8, (uint32_t)(a.pos - off_attr));
    off_attr = a.pos; amo_u32(&a, 0x20000); amo_u32(&a, 1); amo_u32(&a, 0); /* matrix indices */
    amo_u32(&a, 3); amo_u32(&a, 5); amo_u32(&a, 7); amo_u32(&a, 9);
    amo_patch(&a, off_attr + 8, (uint32_t)(a.pos - off_attr));

    flGetFrame(&frame);
    memset(&ml, 0, sizeof ml);
    CHECK(ConvertModelMeshAMO(&ml, a.buf) == 1);
    CHECK(ml.type == (0x21000u | 0x100000u) && ml.kind == 0x235u && ml.vbytes == 3 * 0x28);
    CHECK(((const uint16_t *)ml.prims)[1] == 0x0507u && ((const uint16_t *)ml.prims)[2] == 0x0900u);
    memcpy(&col_u32, (const unsigned char *)ml.verts + 0x24, 4);
    CHECK(col_u32 == 0x7F7F0000u);
    memcpy(&col_u32, (const unsigned char *)ml.verts + 0x28 + 0x24, 4);
    CHECK(col_u32 == 0x0000FF00u);
    flReleaseFrame(&frame);
}

int main(void) {
    test_shader_select();
    test_vertex();
    test_draw();
    test_variants();
    test_clipper();
    test_fog_spec();
    test_env_skin();
    test_weighted();
    test_ctx2_order();
    test_mixed_scene_depth();
    test_primitive_bounds();
    test_amo_and_vertex_size();
    if (fails) { fprintf(stderr, "test_host_clay: %d failures\n", fails); return 1; }
    printf("test_host_clay: OK\n");
    return 0;
}
