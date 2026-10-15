/* flib 2D draw path (FLIB.md "Draw path"), from asm/nonmatchings/flgethierarchynum (flpsAddQueue, flps0600/0D00/0F00)
 * and flps2setmaterialdata (flPS2ConvColor, flPS2ConvScreenF*, flPS2Set_TEX0_CLAMP_Register), flps2sendrenderstate
 * (flPS2SendRenderState_ALPHA).
 *
 * On the PS2 each flps* builds one GIF packet (PRIM with ABE, TEX0/CLAMP from flCTH, RGBAQ, ST, XYZ2) into
 * TmpBuff and queues it with flpsAddQueue. The host rasterises the same primitive straight into
 * port_framebuffer(): point-sampled from the linear texture/palette pixels, TFX MODULATE + TCC (colour and alpha
 * scaled by vertex/0x80), then the GS ALPHA blend that flPS2SendRenderState_ALPHA derives from
 * flSystemRenderOperation. No Z test, alpha test, fog or bilinear (TEX1) yet. Coordinates are the frame's own
 * pixels: x - flPs2State+0x38C, y - flPs2State+0x390 (the PS2 also halves y in field mode; the host frame is
 * always flWidth x flHeight). */
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "port_gfx.h"

extern unsigned char flPs2State[0x420];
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
} Sampler;

static void unpack(int psm, const unsigned char *p, unsigned char o[4]) {
    switch (psm) {
    case 0: memcpy(o, p, 4); break;
    case 1: o[0] = p[0]; o[1] = p[1]; o[2] = p[2]; o[3] = 0x80; break;     /* TEXA.TA0 */
    default: {                                                               /* CT16 5:5:5:1, TEXA 0 / 0x80 */
        unsigned v = p[0] | p[1] << 8;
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
    s->clut = 0; s->cpsm = 0;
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
static void sample(const Sampler *s, float u, float v, unsigned char o[4]) {
    int x = wrap((int)(u * s->w + (u < 0 ? -1.0f : 0.0f)), s->w, s->repeat);
    int y = wrap((int)(v * s->h + (v < 0 ? -1.0f : 0.0f)), s->h, s->repeat);
    unsigned idx;
    switch (s->psm) {
    case 0x13: idx = s->pix[y * s->w + x]; break;
    case 0x14: idx = (s->pix[(y * s->w + x) >> 1] >> ((x & 1) * 4)) & 0xF; break;   /* low nibble first */
    default: unpack(s->psm, s->pix + (size_t)(y * s->w + x) * bytes_of(s->psm), o); return;
    }
    unpack(s->cpsm, s->clut + idx * bytes_of(s->cpsm), o);   /* CLUT in file order, alpha as stored */
}

/* ---- pixel pipeline ---- */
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

/* GS SPRITE: pixels with x0 <= px < x1, y0 <= py < y1 (sampled at pixel corners), UV linear across. */
static void sprite(float x0, float y0, float x1, float y1, float u0, float v0, float u1, float v1,
                   const unsigned char col[4], const Sampler *tex) {
    uint32_t *fb = port_framebuffer();
    long long al = cur_alpha();
    int px, py, ix0, iy0, ix1, iy1;
    float t;
    if (x1 < x0) { t = x0; x0 = x1; x1 = t; t = u0; u0 = u1; u1 = t; }
    if (y1 < y0) { t = y0; y0 = y1; y1 = t; t = v0; v0 = v1; v1 = t; }
    if (x1 <= x0 || y1 <= y0) return;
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
            put(&fb[py * flWidth + px], c, al);
        }
    }
}


int flps0F00(const FLPSSprT *p) {
    Sampler s;
    unsigned char col[4];
    if (!bind((unsigned)flCTH, &s)) return 0;
    rgba_of(flPS2ConvColor(p->col, 0), col);
    sprite(sx(p->x0), sy(p->y0), sx(p->x1), sy(p->y1), p->s0, p->t0, p->s1, p->t1, col, &s);
    return 1;
}
int flps0D00(const FLPSSprF *p) {
    unsigned char col[4];
    rgba_of(flPS2ConvColor(p->col, 1), col);
    sprite(sx(p->x0), sy(p->y0), sx(p->x1), sy(p->y1), 0, 0, 0, 0, col, 0);
    return 1;
}

/* Triangle: edge functions with a top-left rule at pixel centres; STQ interpolated as s*q, t*q, q (perspective). */
static float edge(float ax, float ay, float bx, float by, float px, float py) {
    return (bx - ax) * (py - ay) - (by - ay) * (px - ax);
}
int flps0600(const FLPSTriT *p) {
    Sampler s;
    unsigned char col[4];
    uint32_t *fb;
    long long al;
    float x[3], y[3], area, minx, miny, maxx, maxy;
    int i, px, py;
    if (!bind((unsigned)flCTH, &s)) return 0;
    rgba_of(flPS2ConvColor(p->col, 0), col);
    for (i = 0; i < 3; i++) { x[i] = sx(p->v[i][0]); y[i] = sy(p->v[i][1]); }
    area = edge(x[0], y[0], x[1], y[1], x[2], y[2]);
    if (area == 0) return 1;
    minx = maxx = x[0]; miny = maxy = y[0];
    for (i = 1; i < 3; i++) {
        if (x[i] < minx) minx = x[i];
        if (x[i] > maxx) maxx = x[i];
        if (y[i] < miny) miny = y[i];
        if (y[i] > maxy) maxy = y[i];
    }
    if (minx < 0) minx = 0;
    if (miny < 0) miny = 0;
    if (maxx > flWidth) maxx = (float)flWidth;
    if (maxy > flHeight) maxy = (float)flHeight;
    fb = port_framebuffer();
    al = cur_alpha();
    for (py = (int)miny; py < (int)ceilf(maxy); py++)
        for (px = (int)minx; px < (int)ceilf(maxx); px++) {
            float cx = (float)px + 0.5f, cy = (float)py + 0.5f, w[3], q, u, v;
            unsigned char c[4];
            int k, in = 1;
            for (k = 0; k < 3; k++) {
                int a = (k + 1) % 3, b = (k + 2) % 3;
                w[k] = edge(x[a], y[a], x[b], y[b], cx, cy) / area;
                if (w[k] < 0 || (w[k] == 0 && !(y[a] == y[b] ? (area > 0) == (x[b] < x[a]) : (area > 0) == (y[b] > y[a]))))
                    in = 0;
            }
            if (!in) continue;
            q = u = v = 0;
            for (k = 0; k < 3; k++) {
                q += w[k] * p->v[k][3];
                u += w[k] * p->st[k][0] * p->v[k][3];
                v += w[k] * p->st[k][1] * p->v[k][3];
            }
            if (q != 0) { u /= q; v /= q; }
            sample(&s, u, v, c);
            modulate(c, col);
            put(&fb[py * flWidth + px], c, al);
        }
    return 1;
}

/* Queues a VIF/GIF packet for DMA. The host draws in flps* directly, so other raw packets are dropped. */
int flpsAddQueue(void *packet) {
    static int seen;
    (void)packet;
    if (!seen++) fprintf(stderr, "flpsAddQueue: raw GIF packet dropped\n");
    return 1;
}
