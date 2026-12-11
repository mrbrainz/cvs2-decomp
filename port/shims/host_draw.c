/* flib 2D draw path (FLIB.md "Draw path"), from asm/nonmatchings/flgethierarchynum (flpsAddQueue, flps0600/0D00/0F00)
 * and flps2setmaterialdata (flPS2ConvColor, flPS2ConvScreenF*, flPS2Set_TEX0_CLAMP_Register), flps2sendrenderstate
 * (flPS2SendRenderState_ALPHA).
 *
 * On the PS2 each flps* builds one GIF packet (PRIM with ABE, TEX0/CLAMP from flCTH, RGBAQ, ST, XYZ2) into
 * TmpBuff and queues it with flpsAddQueue. The host rasterises the same primitive straight into
 * port_framebuffer(): point-sampled from the linear texture/palette pixels, TFX MODULATE + TCC (colour and alpha
 * scaled by vertex/0x80), then the GS ALPHA blend that flPS2SendRenderState_ALPHA derives from
 * flSystemRenderOperation. GS TEST (Z + alpha test, port_gs_test from flSetRenderState 0x67) and TEX1 bilinear
 * (operation bit 0x10000 clear) are applied; fog is not. Coordinates are the frame's own
 * pixels: x - flPs2State+0x38C, y - flPs2State+0x390 (the PS2 also halves y in field mode; the host frame is
 * always flWidth x flHeight). */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port_gfx.h"

extern unsigned char flPs2State[0x420];
extern unsigned flFogColor;
void *flPS2GetSystemBuffAdrs(int h);

static int st_i(int off) { int v; memcpy(&v, flPs2State + off, 4); return v; }

/* 0xAARRGGBB -> 0xAARRGGBB with PS2 halving (0xFF -> 0x80, else v/2, at least 1, 0 stays 0) of all four bytes
   (mode 0, textured: vertex colour 0x80 = 1.0) or alpha only (mode != 0, flat colour). */
static unsigned half(unsigned v) { return v == 0xFF ? 0x80 : v == 0 ? 0 : (v >> 1) ? (v >> 1) : 1; }
unsigned flPS2ConvColor(unsigned argb, int mode) {
    unsigned a = argb >> 24, r = (argb >> 16) & 0xFF, g = (argb >> 8) & 0xFF, b = argb & 0xFF;
    if (mode == 0) { r = half(r); g = half(g); b = half(b); }
    a = half(a);
    return a << 24 | r << 16 | g << 8 | b;
}
float flPS2ConvScreenFX(float x) { return x - (float)st_i(0x38C); }
float flPS2ConvScreenFY(float y) {
    y -= (float)st_i(0x390);
    return st_i(0) ? y : 0.5f * y;
}
float flPS2ConvScreenFZ(float z) {
    float r; memcpy(&r, flPs2State + 0x30, 4);
    return -0.5f * (z - 1.0f) * r;
}

/* ALPHA register (A | B<<2 | C<<4 | D<<6 | FIX<<32) for operation low byte: low nibble = mode, high nibble = variant
   (jump table anon_361). -1 = unknown (the PS2 sends nothing, the previous ALPHA stays). */
long long port_alpha_reg(unsigned op) {
    const long long F = 0x80LL << 32;
    unsigned v = op & 0xF0;
    switch (op & 0xF) {
    case 0:
        switch (v) { case 0x50: return 0x56; case 0x40: return 0x99; case 0x30: return 0x46; case 0x20: return 0x89;
                     case 0x00: return F | 0xAA; case 0x10: return F | 0x6A; }
        break;
    case 1:
        switch (v) { case 0x50: return 0x16; case 0x40: return 0x19; case 0x30: return 0x06; case 0x20: return 0x09;
                     case 0x00: return F | 0xA8;
                     case 0x10: switch (op & 0xC00) { case 0x400: return F | 0xA4; case 0: return F | 0x29; } break; }
        break;
    case 2: switch (v) { case 0x30: return 0x44; case 0x00: return 0x88; case 0x10: return 0x48; } break;
    case 3: switch (v) { case 0x20: return 0x01; case 0x00: return 0x02; } break;
    case 4: switch (v) { case 0x50: return 0x54; case 0x00: return 0x98; case 0x10: return 0x58; } break;
    case 5: switch (v) { case 0x40: return 0x11; case 0x00: return 0x12; } break;
    }
    return -1;
}
static long long cur_alpha(void) {
    static long long last = 0x44;   /* flPS2InitRenderState: Cs*As + Cd*(1-As) */
    long long a = port_alpha_reg(flSystemRenderOperation & 0xFFF);
    if (a >= 0) last = a;
    return last;
}

/* ---- texture sampling (RGBA bytes, alpha in PS2 0..0x80) ---- */
typedef struct {
    const unsigned char *pix, *clut;
    int w, h, psm, cpsm, repeat;
    int rgn, u0, u1, v0, v1;   /* REGION_CLAMP (flTransSS): texel x in u0..u1, y in v0..v1 */
} Sampler;

static void unpack(int psm, const unsigned char *p, unsigned char o[4]) {
    switch (psm) {
    case 0: memcpy(o, p, 4); break;
    case 1: o[0] = p[0]; o[1] = p[1]; o[2] = p[2]; o[3] = 0x80; break;     /* TEXA.TA0 */
    default: {                                                               /* CT16 5:5:5:1, TEXA 0 / 0x80 */
        unsigned v = (unsigned)p[0] | (unsigned)p[1] << 8;
        o[0] = (unsigned char)((v & 0x1F) << 3); o[1] = (unsigned char)(((v >> 5) & 0x1F) << 3);
        o[2] = (unsigned char)(((v >> 10) & 0x1F) << 3); o[3] = (v & 0x8000) ? 0x80 : 0;
    }
    }
}
static int bytes_of(int psm) { return psm == 0 ? 4 : psm == 1 ? 3 : 2; }

/* Bind flCTH (texture | palette << 16) as flPS2Set_TEX0_CLAMP_Register does; CLAMP from operation bits 0x60000
   (0: REPEAT, else REGION_CLAMP to the image). 0 = no texture (the PS2 checks the VRAM base, the host `used`). */
static int bind(unsigned cth, Sampler *s) {
    unsigned ti = cth & 0xFFFF, pi = cth >> 16;
    FLTexture *t;
    if (ti == 0 || ti > FL_TEXTURE_MAX) return 0;
    t = &flTexture[ti - 1];
    if (!t->used || !t->mem) return 0;
    s->pix = flPS2GetSystemBuffAdrs(t->mem);
    s->w = t->width; s->h = t->height; s->psm = t->psm;
    s->repeat = (flSystemRenderOperation & 0x60000) == 0;
    s->clut = 0; s->cpsm = 0; s->rgn = 0;
    if (t->desc & 4) {
        FLTexture *p = (pi && pi <= FL_TEXTURE_MAX) ? &flPalette[pi - 1] : 0;
        if (!p || !p->used || !p->mem) return 0;
        s->clut = flPS2GetSystemBuffAdrs(p->mem);
        s->cpsm = p->psm;
    }
    return s->pix != 0;
}
static int wrap(int i, int n, int repeat) {
    if (repeat) return i & (n - 1);
    return i < 0 ? 0 : i >= n ? n - 1 : i;
}
static void texel(const Sampler *s, int x, int y, unsigned char o[4]) {
    unsigned idx;
    if (s->rgn) {
        x = x < s->u0 ? s->u0 : x > s->u1 ? s->u1 : x;
        y = y < s->v0 ? s->v0 : y > s->v1 ? s->v1 : y;
    } else {
        x = wrap(x, s->w, s->repeat);
        y = wrap(y, s->h, s->repeat);
    }
    switch (s->psm) {
    case 0x13:   /* CSM1 (flPS2Set_TEX0_CLAMP_Register 0x127EE0 never sets TEX0.CSM): entry i of the 16x16 CLUT
                    image is read at i with bits 3 and 4 swapped (gs_raster.cpp swizzleClutIndexCSM1) */
        idx = s->pix[y * s->w + x];
        idx = (idx & 0xE7u) | ((idx & 0x08u) << 1) | ((idx & 0x10u) >> 1);
        break;
    case 0x14: idx = (s->pix[(y * s->w + x) >> 1] >> ((x & 1) * 4)) & 0xF; break;   /* low nibble first */
    default: unpack(s->psm, s->pix + (size_t)(y * s->w + x) * (size_t)bytes_of(s->psm), o); return;
    }
    unpack(s->cpsm, s->clut + (size_t)idx * (size_t)bytes_of(s->cpsm), o);   /* CLUT bytes as loaded (T8 index swapped above), alpha as stored */
}
/* TEX1 (flPS2SendRenderState_TEX1 0x127C70, bne at 0x127CD8): operation bit 0x10000 set -> MMAG/MMIN = NEAREST (0),
   clear -> LINEAR (0x60); draw_bilinear_set(on) passes 0 for on.
   Linear = GS bilinear over the 2x2 texels around (u*w - 0.5, v*h - 0.5), CLAMP/REPEAT per texel. */
static void sample(const Sampler *s, float u, float v, unsigned char o[4]) {
    float fu = u * s->w, fv = v * s->h;
    if (!(flSystemRenderOperation & 0x10000)) {
        unsigned char t[4][4];
        int x0, y0, i;
        float ax, ay;
        fu -= 0.5f; fv -= 0.5f;
        x0 = (int)floorf(fu); y0 = (int)floorf(fv);
        ax = fu - (float)x0; ay = fv - (float)y0;
        texel(s, x0, y0, t[0]); texel(s, x0 + 1, y0, t[1]);
        texel(s, x0, y0 + 1, t[2]); texel(s, x0 + 1, y0 + 1, t[3]);
        for (i = 0; i < 4; i++) {
            float top = t[0][i] + (t[1][i] - t[0][i]) * ax, bot = t[2][i] + (t[3][i] - t[2][i]) * ax;
            o[i] = (unsigned char)(top + (bot - top) * ay + 0.5f);
        }
        return;
    }
    texel(s, (int)floorf(fu), (int)floorf(fv), o);
}

/* ---- pixel pipeline ---- */
/* GS TEST as last sent by flPS2SendRenderState_TEST (test_reg_tbl__286 via flPs2ZOpe: 0 -> 0x1000F, 1 -> 0x5000F,
   3 -> 0x7000F, 7 -> 0x3000F). 0 = never sent (host start: no tests). All table values have ATE=1, ATST=NOTEQUAL,
   AREF=0, AFAIL=KEEP (drop As == 0) and ZTE=1 with ZTST bits 17-18: 0 NEVER, 1 ALWAYS, 2 GEQUAL, 3 GREATER. */
unsigned port_gs_test;
static const unsigned test_tbl[4] = {0x7000F, 0x5000F, 0x3000F, 0x1000F};
void port_gs_send_test(int zope) {
    switch (zope) {
    case 0: port_gs_test = test_tbl[3]; break;
    case 1: port_gs_test = test_tbl[1]; break;
    case 3: port_gs_test = test_tbl[0]; break;
    case 7: port_gs_test = test_tbl[2]; break;
    }
}
/* Host Z buffer (GS Z as float, larger = nearer: flPS2ConvScreenFZ maps z -1..1 to r..0). Cleared to 0 by
   flClear mode 0 and the flFlip clear. Written on every pixel that passes (ZBUF.ZMSK assumed 0, UNVERIFIED). */
static float *zbuf;
static int zbuf_n;
float *port_zbuffer(void) {
    int n = flWidth * flHeight;
    if (n != zbuf_n) { free(zbuf); zbuf = calloc((size_t)n, sizeof *zbuf); zbuf_n = zbuf ? n : 0; }
    return zbuf;
}
/* P234: with port_cpu_fb_lazy a buffer not made yet stays unmade (calloc gives it cleared when first used). */
void port_zbuffer_clear(void) {
    float *z;
    if (port_cpu_fb_lazy && !zbuf) return;
    if ((z = port_zbuffer())) memset(z, 0, (size_t)zbuf_n * sizeof *z);
}
/* 1 if the pixel at index i with source alpha `as` and depth z is drawn (and its Z written). */
static int test_pass(unsigned t, int i, int as, float z) {
    float *zb;
    if (!t) return 1;
    if ((t & 1) && ((t >> 1) & 7) == 7 && as == ((t >> 4) & 0xFF)) return 0;   /* ATST NOTEQUAL AREF */
    if (!(t & 0x10000) || !(zb = port_zbuffer())) return 1;
    switch ((t >> 17) & 3) {
    case 0: return 0;
    case 2: if (z < zb[i]) return 0; break;
    case 3: if (z <= zb[i]) return 0; break;
    }
    zb[i] = z;
    return 1;
}
static int clamp255(int v) { return v < 0 ? 0 : v > 255 ? 255 : v; }
/* GS: ((A - B) * C >> 7) + D per channel; A/B/D: 0 Cs, 1 Cd, 2 zero; C: 0 As, 1 Ad, 2 FIX. Frame alpha = As. */
static void put(uint32_t *d, const unsigned char s[4], long long alpha) {
    unsigned char dc[4];
    int i, a = (int)(alpha & 3), b = (int)(alpha >> 2 & 3), c = (int)(alpha >> 4 & 3), dd = (int)(alpha >> 6 & 3);
    int ad = (int)(*d >> 24), as = s[3], fix = (int)(alpha >> 32 & 0xFF);
    int cv = c == 0 ? as : c == 1 ? ad : fix;
    memcpy(dc, d, 4);
    for (i = 0; i < 3; i++) {
        int va = a == 0 ? s[i] : a == 1 ? dc[i] : 0, vb = b == 0 ? s[i] : b == 1 ? dc[i] : 0;
        int vd = dd == 0 ? s[i] : dd == 1 ? dc[i] : 0;
        dc[i] = (unsigned char)clamp255(((va - vb) * cv >> 7) + vd);
    }
    dc[3] = (unsigned char)as;
    memcpy(d, dc, 4);
}
static void modulate(unsigned char t[4], const unsigned char f[4]) {
    int i;
    for (i = 0; i < 4; i++) t[i] = (unsigned char)clamp255(t[i] * f[i] >> 7);
}
static void rgba_of(unsigned argb, unsigned char o[4]) {
    o[0] = (unsigned char)(argb >> 16); o[1] = (unsigned char)(argb >> 8); o[2] = (unsigned char)argb;
    o[3] = (unsigned char)(argb >> 24);
}
static float sx(float x) { return x - (float)st_i(0x38C); }
static float sy(float y) { return y - (float)st_i(0x390); }

/* ---- P60: GPU path (host_gpu_front.c). Same inputs as the CPU pipeline below, as HAL batches. ---- */
#include "port_hal.h"
int port_gpu_active(void);
void port_gpu_submit(PortHalPrim prim, const PortHalState *st, const PortHalVertex *v, uint32_t n);
uint32_t port_gpu_texture(const void *pix, size_t src_bytes, const void *clut, size_t clut_bytes, int w, int h, int psm,
                          int cpsm, int rx, int ry, int rw, int rh, void (*expand)(const void *ctx, uint32_t *out),
                          const void *ctx);
static void texel(const Sampler *s, int x, int y, unsigned char o[4]);
typedef struct { const Sampler *s; int rx, ry, rw, rh; } Expand;
static void gpu_expand(const void *ctx, uint32_t *out) {
    const Expand *e = ctx;
    Sampler s = *e->s;
    int x, y;
    s.rgn = 0; s.repeat = 1;   /* texel() inside the image: no wrap or clamp needed */
    for (y = 0; y < e->rh; y++)
        for (x = 0; x < e->rw; x++) {
            unsigned char c[4];
            texel(&s, e->rx + x, e->ry + y, c);
            memcpy(&out[(size_t)y * e->rw + x], c, 4);
        }
}
/* Texture handle and the texel rectangle it covers (REGION_CLAMP uploads only the region). */
static uint32_t gpu_texture(const Sampler *s, int *rx, int *ry, int *rw, int *rh) {
    size_t src, clut = 0;
    Expand e;
    if (s->rgn) { *rx = s->u0; *ry = s->v0; *rw = s->u1 - s->u0 + 1; *rh = s->v1 - s->v0 + 1; }
    else { *rx = 0; *ry = 0; *rw = s->w; *rh = s->h; }
    if (*rw <= 0 || *rh <= 0) return 0;
    /* Hash the rows the rectangle covers (whole rows: T4 packs two texels a byte). Contents are hashed on every
       bind: the sprite-set cache rewrites the same texture memory with other tiles within a frame. */
    {
        size_t row = s->psm == 0x13 ? (size_t)s->w : s->psm == 0x14 ? (size_t)s->w / 2 : (size_t)s->w * bytes_of(s->psm);
        const unsigned char *first = s->pix + row * (size_t)*ry;
        src = row * (size_t)*rh;
        if (s->clut) clut = (size_t)(s->psm == 0x14 ? 16 : 256) * bytes_of(s->cpsm);
        e.s = s; e.rx = *rx; e.ry = *ry; e.rw = *rw; e.rh = *rh;
        return port_gpu_texture(first, src, s->clut, clut, s->w, s->h, s->psm, s->cpsm, *rx, *ry, *rw, *rh, gpu_expand, &e);
    }
}
static float gpu_zscale(void) { float r; memcpy(&r, flPs2State + 0x30, 4); return r > 0 ? r : 1.0f; }
static void gpu_state(PortHalState *st, long long alpha, unsigned test, const Sampler *tex, uint32_t handle) {
    memset(st, 0, sizeof *st);
    st->texture = handle;
    st->tfx = 0; st->tcc = 1;                                   /* TEX0: TCC=1, TFX=MODULATE */
    st->linear = (flSystemRenderOperation & 0x10000) ? 0 : 1;   /* as sample() */
    st->clamp_u = st->clamp_v = (tex && (tex->rgn || !tex->repeat)) ? 1 : 0;
    port_hal_decode_alpha((uint64_t)alpha, true, st);           /* put() always blends */
    if (test) {
        port_hal_decode_test(test, st);
        st->zwrite = (test & 0x10000) ? 1 : 0;                  /* test_pass writes Z when ZTE is on */
    } else { st->atst = PORT_HAL_ATST_ALWAYS; st->ztst = PORT_HAL_Z_ALWAYS; }
    st->sx0 = 0; st->sy0 = 0; st->sx1 = (int16_t)(flWidth - 1); st->sy1 = (int16_t)(flHeight - 1);
    st->rules = 0;
}
#if defined(__wasm__)   /* P145: 16:9 (host_wide.c) */
void port_wide_submit(PortHalPrim prim, PortHalState *st, PortHalVertex *v, int n);
void port_wide_full(float *x0, float *x1);
#else
#define port_wide_submit(prim, st, v, n) port_gpu_submit(prim, st, v, n)
#if defined(__PSP__)
void port_wide_full(float *x0, float *x1);
#else
#define port_wide_full(x0, x1) ((void)0)
#endif
#endif
static void gpu_sprite(float x0, float y0, float x1, float y1, float z, float u0, float v0, float u1, float v1,
                       const unsigned char col[4], const Sampler *tex) {
    PortHalState st;
    PortHalVertex v[2];
    uint32_t h = 0;
    int rx = 0, ry = 0, rw = 1, rh = 1;
    float zs = gpu_zscale(), du, dv;
    if (tex && !(h = gpu_texture(tex, &rx, &ry, &rw, &rh))) return;
    gpu_state(&st, cur_alpha(), port_gs_test, tex, h);
    /* CPU sprite: pixels with x0 <= px (corner rule), UV sampled at px + 0.5. The GPU covers pixel centres, so the
       quad moves by +0.5 and its UVs by the matching half pixel. */
    du = (u1 - u0) * 0.5f / (x1 - x0); dv = (v1 - v0) * 0.5f / (y1 - y0);
    memset(v, 0, sizeof v);
    v[0].x = x0 + 0.5f; v[0].y = y0 + 0.5f; v[1].x = x1 + 0.5f; v[1].y = y1 + 0.5f;
    v[0].u = u0 + du; v[0].v = v0 + dv; v[1].u = u1 + du; v[1].v = v1 + dv;
    if (tex) {
        int i;
        for (i = 0; i < 2; i++) {   /* texel space of the uploaded rectangle */
            v[i].u = (v[i].u * tex->w - rx) / rw;
            v[i].v = (v[i].v * tex->h - ry) / rh;
        }
    }
    /* P171/P167: the backend repeats sprite() + sample() from the CPU's own values, bilinear or point. A region-
       clamped sampler (flTransSS tiles) uploads only its region: u, v go as texels of the whole texture (u * w is
       exact for a power-of-two size, so the backend's u0 + (u1 - u0) * r gives the CPU's u * w bit for bit) and the
       region as wrap 2 with umin..vmax; other sizes keep the interpolated path. */
    if (tex && (!tex->rgn || (!(tex->w & (tex->w - 1)) && !(tex->h & (tex->h - 1))))) {
        st.texel_floor = 2;
        v[0].x = x0; v[0].y = y0; v[1].x = x1; v[1].y = y1;
        v[0].u = u0; v[0].v = v0; v[1].u = u1; v[1].v = v1;
        if (tex->rgn) {
            v[0].u = u0 * (float)tex->w; v[1].u = u1 * (float)tex->w;
            v[0].v = v0 * (float)tex->h; v[1].v = v1 * (float)tex->h;
            st.wrap_u = st.wrap_v = 2;
            st.umin = (uint16_t)tex->u0; st.umax = (uint16_t)tex->u1;
            st.vmin = (uint16_t)tex->v0; st.vmax = (uint16_t)tex->v1;
        }
    }
    v[0].pad[0] = st.texel_floor != 2;   /* P199: shifted by half a pixel, as above */
    v[0].z = v[1].z = z / zs; v[0].q = v[1].q = 1; v[0].fog = v[1].fog = 255;
    v[1].r = col[0]; v[1].g = col[1]; v[1].b = col[2]; v[1].a = col[3];
    port_wide_submit(PORT_HAL_SPRITES, &st, v, 2);
}
static void gpu_triangle(const PortVtx p[3], const Sampler *tex, const unsigned char *fog, const PortGsCtx *ctx) {
    PortHalState st;
    PortHalVertex v[3];
    uint32_t h = 0;
    int rx = 0, ry = 0, rw = 1, rh = 1, i;
    float zs = gpu_zscale();
    if (tex && !(h = gpu_texture(tex, &rx, &ry, &rw, &rh))) return;
    gpu_state(&st, ctx ? ctx->alpha : cur_alpha(), ctx ? ctx->test : port_gs_test, tex, h);
    if (fog) { st.fog = 1; st.fog_r = (uint8_t)(flFogColor >> 16); st.fog_g = (uint8_t)(flFogColor >> 8); st.fog_b = (uint8_t)flFogColor; }
    st.perspective = 1;
    memset(v, 0, sizeof v);
    /* P175: the CPU raster's own values; the backend repeats port_draw_triangle_x. P167: a region-clamped sampler
       (flTransSS tiles) sends s, t as texels of the whole texture (exact for power-of-two sizes, as gpu_sprite) and
       the region as wrap 2; other sizes keep the interpolated path. */
    if (!tex || !tex->rgn || (!(tex->w & (tex->w - 1)) && !(tex->h & (tex->h - 1)))) {
        const float ks = tex && tex->rgn ? (float)tex->w : 1.0f, kt = tex && tex->rgn ? (float)tex->h : 1.0f;
        st.texel_floor = 3; st.zscale = zs;
        if (tex && tex->rgn) {
            st.wrap_u = st.wrap_v = 2;
            st.umin = (uint16_t)tex->u0; st.umax = (uint16_t)tex->u1;
            st.vmin = (uint16_t)tex->v0; st.vmax = (uint16_t)tex->v1;
        }
        for (i = 0; i < 3; i++) {
            v[i].x = p[i].x; v[i].y = p[i].y; v[i].z = p[i].z;
            v[i].u = p[i].s * ks; v[i].v = p[i].t * kt; v[i].q = p[i].q;
            v[i].r = p[i].c[0]; v[i].g = p[i].c[1]; v[i].b = p[i].c[2]; v[i].a = p[i].c[3];
            v[i].fog = fog ? fog[i] : 255;
        }
        port_wide_submit(PORT_HAL_TRIANGLES, &st, v, 3);
        return;
    }
    for (i = 0; i < 3; i++) {
        float s = p[i].s, t = p[i].t;
        if (tex) { s = (s * tex->w - rx) / rw; t = (t * tex->h - ry) / rh; }
        v[i].x = p[i].x; v[i].y = p[i].y; v[i].z = p[i].z / zs;
        v[i].u = s * p[i].q; v[i].v = t * p[i].q; v[i].q = p[i].q;   /* s*q, t*q, q interpolated, divided per pixel */
        v[i].r = p[i].c[0]; v[i].g = p[i].c[1]; v[i].b = p[i].c[2]; v[i].a = p[i].c[3];
        v[i].fog = fog ? fog[i] : 255;
    }
    port_wide_submit(PORT_HAL_TRIANGLES, &st, v, 3);
}

/* GS SPRITE: Z (and colour) from the second vertex; pixels with x0 <= px < x1, y0 <= py < y1 (sampled at pixel corners), UV linear across. */
static void sprite(float x0, float y0, float x1, float y1, float z, float u0, float v0, float u1, float v1,
                   const unsigned char col[4], const Sampler *tex) {
    uint32_t *fb;
    long long al = cur_alpha();
    int px, py, ix0, iy0, ix1, iy1;
    float t;
    if (x1 < x0) { t = x0; x0 = x1; x1 = t; t = u0; u0 = u1; u1 = t; }
    if (y1 < y0) { t = y0; y0 = y1; y1 = t; t = v0; v0 = v1; v1 = t; }
    if (x1 <= x0 || y1 <= y0) return;
    port_frame_clear();
    if (port_gpu_active()) { gpu_sprite(x0, y0, x1, y1, z, u0, v0, u1, v1, col, tex); return; }
    fb = port_framebuffer();
    ix0 = (int)ceilf(x0); iy0 = (int)ceilf(y0); ix1 = (int)ceilf(x1); iy1 = (int)ceilf(y1);
    if (ix0 < 0) ix0 = 0;
    if (iy0 < 0) iy0 = 0;
    if (ix1 > flWidth) ix1 = flWidth;
    if (iy1 > flHeight) iy1 = flHeight;
    for (py = iy0; py < iy1; py++) {
        float v = v0 + (v1 - v0) * (((float)py + 0.5f - y0) / (y1 - y0));
        for (px = ix0; px < ix1; px++) {
            unsigned char c[4];
            if (tex) {
                sample(tex, u0 + (u1 - u0) * (((float)px + 0.5f - x0) / (x1 - x0)), v, c);
                modulate(c, col);
            } else memcpy(c, col, 4);
            if (test_pass(port_gs_test, py * flWidth + px, c[3], z)) put(&fb[py * flWidth + px], c, al);
        }
    }
}


int flps0F00(const FLPSSprT *p) {
    Sampler s;
    unsigned char col[4];
    if (!bind((unsigned)flCTH, &s)) return 0;
    rgba_of(flPS2ConvColor(p->col, 0), col);
    sprite(sx(p->x0), sy(p->y0), sx(p->x1), sy(p->y1), flPS2ConvScreenFZ(p->z1), p->s0, p->t0, p->s1, p->t1, col, &s);
    return 1;
}
int flps0D00(const FLPSSprF *p) {
    unsigned char col[4];
    float x0 = sx(p->x0), x1 = sx(p->x1);
    port_wide_full(&x0, &x1);
    rgba_of(flPS2ConvColor(p->col, 1), col);
    sprite(x0, sy(p->y0), x1, sy(p->y1), flPS2ConvScreenFZ(p->z1), 0, 0, 0, 0, col, 0);
    return 1;
}

/* Triangle: edge functions with a top-left rule at pixel centres; STQ interpolated as s*q, t*q, q (perspective). */
static float edge(float ax, float ay, float bx, float by, float px, float py) {
    return (bx - ax) * (py - ay) - (by - ay) * (px - ax);
}
/* Shared triangle: frame-pixel x/y, GS Z, q (STQ), normalised st, per-vertex RGBA (GS bytes, 0x80 = 1.0; Gouraud),
   optional texture (MODULATE). Used by flps0600 (flat colour) and the clay renderer (host_clay.c).
   port_draw_triangle_x adds the PRIM FGE fog (fog = the three XYZF2 F bytes, NULL = off): F interpolated, then
   C' = (F * C >> 8) + ((255 - F) * FOGCOL >> 8) on RGB (gs_raster.cpp; F = 255 still drops C by one) after the texture function (GS order: texture, fog, alpha test,
   blend); FOGCOL = flFogColor 0x00RRGGBB (flPS2SendRenderState_FOGCOL 0x127BC0). ctx != NULL = a context-2 PRIM
   (CTXT) with its own ALPHA_2/TEST_2 instead of flSystemRenderOperation / port_gs_test. */
/* Start value = the A+D triple (UNVERIFIED: the GS state before any context-2 chain is not traced). */
PortGsCtx port_ctx2 = { (0x80LL << 32) | 0x29, 0x5000F };
unsigned long long port_ctx2_tex1 = 0x60;
void port_ctx2_ad_chain(void) { port_ctx2.alpha = (0x80LL << 32) | 0x29; port_ctx2.test = 0x5000F; port_ctx2_tex1 = 0x60; }
void port_ctx2_flip_reset(void) { port_ctx2.test = 0x7000F; }
void port_draw_triangle(const PortVtx v[3], const void *texp) { port_draw_triangle_x(v, texp, 0, 0); }
void port_draw_triangle_x(const PortVtx v[3], const void *texp, const unsigned char *fog, const PortGsCtx *ctx) {
    const Sampler *tex = texp;
    uint32_t *fb;
    long long al;
    unsigned tst = ctx ? ctx->test : port_gs_test;
    unsigned char fc[4];
    float area, minx, miny, maxx, maxy;
    int i, px, py;
    area = edge(v[0].x, v[0].y, v[1].x, v[1].y, v[2].x, v[2].y);
    if (area == 0) return;
    port_frame_clear();
    if (port_gpu_active()) { gpu_triangle(v, tex, fog, ctx); return; }
    minx = maxx = v[0].x; miny = maxy = v[0].y;
    for (i = 1; i < 3; i++) {
        if (v[i].x < minx) minx = v[i].x;
        if (v[i].x > maxx) maxx = v[i].x;
        if (v[i].y < miny) miny = v[i].y;
        if (v[i].y > maxy) maxy = v[i].y;
    }
    if (minx < 0) minx = 0;
    if (miny < 0) miny = 0;
    if (maxx > flWidth) maxx = (float)flWidth;
    if (maxy > flHeight) maxy = (float)flHeight;
    fb = port_framebuffer();
    al = ctx ? ctx->alpha : cur_alpha();
    if (fog) rgba_of(flFogColor, fc);
    for (py = (int)miny; py < (int)ceilf(maxy); py++)
        for (px = (int)minx; px < (int)ceilf(maxx); px++) {
            float cx = (float)px + 0.5f, cy = (float)py + 0.5f, w[3], q, u, t, z;
            unsigned char c[4], g[4];
            int k, in = 1;
            for (k = 0; k < 3; k++) {
                int a = (k + 1) % 3, b = (k + 2) % 3;
                w[k] = edge(v[a].x, v[a].y, v[b].x, v[b].y, cx, cy) / area;
                if (w[k] < 0 || (w[k] == 0 && !(v[a].y == v[b].y ? (area > 0) == (v[b].x < v[a].x)
                                                                  : (area > 0) == (v[b].y > v[a].y))))
                    in = 0;
            }
            if (!in) continue;
            /* GS raster computes the third weight from the first two. */
            w[2] = 1.0f - w[0] - w[1];
            q = u = t = z = 0;
            for (k = 0; k < 3; k++) {
                q += w[k] * v[k].q;
                u += w[k] * v[k].s * v[k].q;
                t += w[k] * v[k].t * v[k].q;
                z += w[k] * v[k].z;
            }
            for (i = 0; i < 4; i++)
                /* v2 plus the edge gradients, as gs_raster.cpp: a constant vertex colour stays
                   exact before the GS truncation (a three-term sum can give 127.99 for 128). */
                g[i] = (unsigned char)clamp255((int)(v[2].c[i] + (v[0].c[i] - v[2].c[i]) * w[0] + (v[1].c[i] - v[2].c[i]) * w[1]));
            if (tex) {
                if (q != 0) { u /= q; t /= q; }
                sample(tex, u, t, c);
                modulate(c, g);
            } else memcpy(c, g, 4);
            if (fog) {
                int f = clamp255((int)(fog[2] + (fog[0] - fog[2]) * w[0] + (fog[1] - fog[2]) * w[1]));   /* gs_raster: truncated */
                for (i = 0; i < 3; i++) c[i] = (unsigned char)(((f * c[i]) >> 8) + (((255 - f) * fc[i]) >> 8));
            }
            /* GS triangle Z interpolation writes uint32(z + 0.5) before TEST. */
            if (test_pass(tst, py * flWidth + px, c[3], floorf(z + 0.5f))) put(&fb[py * flWidth + px], c, al);
        }
}
int port_bind_texture(unsigned cth, void *s) { return bind(cth, s); }
size_t port_sampler_size(void) { return sizeof(Sampler); }
/* GS CLAMP REGION_CLAMP on a bound sampler (texel bounds inclusive); declared where used (host_ss.c). */
void port_sampler_region(void *sp, int u0, int u1, int v0, int v1) {
    Sampler *s = sp;
    s->rgn = 1; s->u0 = u0; s->u1 = u1; s->v0 = v0; s->v1 = v1;
}

int flps0600(const FLPSTriT *p) {
    Sampler s;
    PortVtx v[3];
    unsigned char col[4];
    int i;
    if (!bind((unsigned)flCTH, &s)) return 0;
    rgba_of(flPS2ConvColor(p->col, 0), col);
    for (i = 0; i < 3; i++) {
        v[i].x = sx(p->v[i][0]); v[i].y = sy(p->v[i][1]); v[i].z = flPS2ConvScreenFZ(p->v[i][2]);
        v[i].q = p->v[i][3]; v[i].s = p->st[i][0]; v[i].t = p->st[i][1];
        memcpy(v[i].c, col, 4);
    }
    port_draw_triangle(v, &s);
    return 1;
}

/* Queues a VIF/GIF packet for DMA. The host draws in flps* directly, so other raw packets are dropped. */
int flpsAddQueue(void *packet) {
    static int seen;
    (void)packet;
    if (!seen++) fprintf(stderr, "flpsAddQueue: raw GIF packet dropped\n");
    return 1;
}
