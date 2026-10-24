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
    vu1_matrices(&u, 0); vu1_material(&u, mat, 0);
    o = vu1_vertex(&u, (unsigned char *)&v, 0x35, 0);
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
    vu1_matrices(&u, 1); vu1_material(&u, mat, 1);
    o = vu1_vertex(&u, (unsigned char *)&v, 0x35, 0x102);
    r = ref_xform((unsigned char *)&v, mat, 1);
    for (i = 0; i < 3; i++) CHECK(NEAR(o.v.c[i], r.c[i], 1));
    CHECK(o.v.c[0] == (int)(128 * (32 / 255.0f) + 64) && o.v.c[3] == 128);
    /* differences from the stand-in: */
    /* per-light ambient flLIGHT[i]+0x24 (* I) and material ambient +0x24 scale the ambient term */
    setf(light, 0x24, 0.25f, 0, 0, 0); memcpy(flLIGHT[0], light, sizeof light);
    setf(mat, 0x24, 0.5f, 1, 1, 1);
    vu1_matrices(&u, 1); vu1_material(&u, mat, 1);
    o = vu1_vertex(&u, (unsigned char *)&v, 0x35, 0x102);
    CHECK(o.v.c[0] == (int)((128 * (32 / 255.0f) + 32) * 0.5f + 64));
    /* saturation: each diffuse term and the ambient clamp at I, and the sum too */
    setf(light, 4, 4, 4, 4, 1); setf(light, 0x24, 0, 0, 0, 0); memcpy(flLIGHT[0], light, sizeof light);
    vu1_matrices(&u, 1); vu1_material(&u, mat, 1);
    o = vu1_vertex(&u, (unsigned char *)&v, 0x35, 0x102);
    CHECK(o.v.c[0] == 128 && o.v.c[1] == 128);
    /* lit vertex colour (0x100): ambient is added unmodulated, diffuse = lcol * vcol (no I factor) */
    setf(light, 4, 0.5f, 0.5f, 0.5f, 1); memcpy(flLIGHT[0], light, sizeof light);
    v.col = 0x80404040;   /* vcol 32 (kind 0x35 halves) */
    vu1_matrices(&u, 1); vu1_material(&u, mat, 1);
    o = vu1_vertex(&u, (unsigned char *)&v, 0x35, 0x100);
    CHECK(o.v.c[0] == (int)(128 * (32 / 255.0f) + 16) && o.v.c[3] == 0x40);
    /* back-facing normal: max(0, n . l) leaves the ambient only */
    v.n[2] = -1;
    o = vu1_vertex(&u, (unsigned char *)&v, 0x35, 0x100);
    CHECK(o.v.c[0] == (int)(128 * (32 / 255.0f)));
    v.n[2] = 1;
    /* unlit material colour (0x2): material RGB * I, alpha * 128; kind 0x25 has I = 255 and 0x1C-byte vertices */
    setf(mat, 4, 1, 0.5f, 0, 0.5f);
    memset(&v25, 0, sizeof v25);
    v25.p[0] = 0.5f; v25.col = 0xFFFF0000;
    memset(&u, 0, sizeof u); u.I = 255;
    vu1_matrices(&u, 0); vu1_material(&u, mat, 0);
    o = vu1_vertex(&u, (unsigned char *)&v25, 0x25, 2);
    CHECK(o.v.c[0] == 255 && o.v.c[1] == 127 && o.v.c[2] == 0 && o.v.c[3] == 64);
    o = vu1_vertex(&u, (unsigned char *)&v25, 0x25, 0);   /* kind 0x25 vertex colour: RGB as is, A * 0.5 */
    CHECK(o.v.c[0] == 255 && o.v.c[1] == 0 && o.v.c[3] == 127);
    /* CLIPW against W * flPS2CLIPPROJ: outside |w| flags the vertex */
    v.p[0] = 1.5f;
    o = vu1_vertex(&u, (unsigned char *)&v, 0x35, 0);
    CHECK(o.clip == 1);
    v.p[0] = -1.5f; v.p[2] = 2;
    o = vu1_vertex(&u, (unsigned char *)&v, 0x35, 0);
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
    flClear(0, 0);
    flMATRIXFLAG = 3;
    CHECK(flExecuteClay(h) == 1 && flMATRIXFLAG == 0);
    CHECK((px(150, 50) & 0xFFFFFF) == 0xFF && (px(110, 90) & 0xFFFFFF) == 0xFF && px(250, 50) == 0xFF000000u);
    /* a render state without a shader: the re-create fails, nothing is drawn */
    flSetRenderState(2, 1);
    flClear(0, 0);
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
    flClear(0, 0); flExecuteClay(h2);
    CHECK(px(120, 80) != 0xFF000000u);
    flReleaseClayHandle(h2);
    strip2[2] = 2; strip2[3] = 1;
    h2 = flCreateClayHandle(&ml, 0);
    flClear(0, 0); flExecuteClay(h2);
    CHECK(px(120, 80) != 0xFF000000u);
    flReleaseClayHandle(h2);
    /* clip reject: vertex 3 outside the clip box drops both triangles that use it, not the first */
    v25[3].p[0] = 3;
    ml.prims = strip; ml.pbytes = 10;
    h2 = flCreateClayHandle(&ml, 0);
    flClear(0, 0); flExecuteClay(h2);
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
    flClear(0, 0); flExecuteClay(h2);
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
    flClear(0, 0); flExecuteClay(h);
    CHECK(((px(150, 50) >> 8) & 0xFF) >= 0xFC && (px(150, 50) & 0xFF00FF) == 0);
    flReleaseClayHandle(h);
    flReleaseTextureHandle(th);
}

int main(void) {
    test_shader_select();
    test_vertex();
    test_draw();
    if (fails) { fprintf(stderr, "test_host_clay: %d failures\n", fails); return 1; }
    printf("test_host_clay: OK\n");
    return 0;
}
