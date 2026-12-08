/* P180: flTransSS for the GE. The sprite set's tile cache is a few 128x128 T4
 * textures in system memory; the GE reads them in place, so the tiles of one
 * sprite go out as one batch per texture and palette. A cache slot keeps its
 * tile for 24 frames after its last draw (flUpdateSSSystem), longer than any
 * list runs. host_ss.c documents the format and stays the path for filtered
 * sprites and other palettes. Small on purpose: 16 KB of I-cache. */
#include <math.h>
#include <stdint.h>
#include <string.h>
#include "port_gfx.h"
#include "psp_gu_2d.h"
#include "psp_ss.h"

extern unsigned char flPs2State[0x420];
extern unsigned flSystemRenderOperation;
extern int SeqSpHandle[16][4];
void *flPS2GetSystemBuffAdrs(int h);
int check_cache(unsigned char *table, int n, int key);
unsigned char *port_ss_melt(const unsigned char *ch, int bytes);   /* host_ss.c */
void psp_dcache_writeback_range(const void *p, unsigned n);
void psp_gu_present_wait(void);
void psp_gpu_bridge_ss_state(void);

/* Sub-tile place in a slot: 4x4 Morton order (host_ss.c tst). */
static const unsigned char mx[16] = { 0, 0, 1, 1, 0, 0, 1, 1, 2, 2, 3, 3, 2, 2, 3, 3 };
static const unsigned char my[16] = { 0, 1, 0, 1, 2, 3, 2, 3, 0, 1, 0, 1, 2, 3, 2, 3 };

static inline int rd16(const unsigned char *p) { return (int16_t)(p[0] | p[1] << 8); }
static inline int rd32(const unsigned char *p) { return (int)((unsigned)p[0] | (unsigned)p[1] << 8 | (unsigned)p[2] << 16 | (unsigned)p[3] << 24); }
static inline int st_i(int off) { return *(const int *)(const void *)(flPs2State + off); }

/* GE copies of 16-colour palettes. A copy is never rewritten while a list that
 * may use it runs: not until two frames after its last use. */
#define CLUTS 128
static uint32_t clut_ge[CLUTS][16] __attribute__((aligned(64)));
static uint32_t clut_raw[CLUTS][16];
static const uint32_t *clut_src[CLUTS];
static unsigned clut_used[CLUTS], clut_next, frame_no = 2;

void psp_ss_frame(void) { frame_no++; }

static __attribute__((noinline)) const uint32_t *clut_make(const uint32_t *src)
{
    unsigned i, k;
    for (i = 0; i < CLUTS; i++) {
        k = clut_next++ % CLUTS;
        if (frame_no - clut_used[k] >= 2u) break;
    }
    if (i == CLUTS) return NULL;
    for (i = 0; i < 16; i++) {
        uint32_t c = src[i], a = c >> 24;
        clut_raw[k][i] = c;
        clut_ge[k][i]  = (c & 0xFFFFFFu) | (a >= 0x80u ? 0xFFu : (a * 255u + 64u) >> 7) << 24;
    }
    psp_dcache_writeback_range(clut_ge[k], 64);
    clut_src[k]  = src;
    clut_used[k] = frame_no;
    return clut_ge[k];
}

static const uint32_t *clut_get(const uint32_t *src)
{
    static unsigned char hint[64];
    unsigned char *h = &hint[((uintptr_t)src >> 6) & 63u];
    unsigned k = *h, i;
    const uint32_t *r;
    if (clut_src[k] == src) {
        for (i = 0; i < 16 && clut_raw[k][i] == src[i]; i++) {}
        if (i == 16) {
            clut_used[k] = frame_no;
            return clut_ge[k];
        }
    }
    r = clut_make(src);
    if (r) *h = (unsigned char)((r - clut_ge[0]) / 16);
    return r;
}

/* check_cache with the last place of each key tried first */
static inline int cache_slot(unsigned char *table, int n, int key)
{
    static uint16_t hint[256];
    uint16_t *h = &hint[(key ^ (int)((uintptr_t)table >> 4)) & 255];
    int i = *h, r;
    if (i && i < n && *(uint16_t *)(void *)(table + i * 4) == (uint16_t)(key + 1)) {
        *(int16_t *)(void *)(table + i * 4 + 2) = 0x18;
        return (int)((unsigned)i | 0x80000000u);
    }
    r = check_cache(table, n, key);
    *h = (uint16_t)(r & 0x7FFF);
    return r;
}

static __attribute__((noinline)) int melt(const unsigned char *ch, unsigned ti, unsigned char *pix, int area, int tiles, int ts, int sx, int sy)
{
    const unsigned char *src = port_ss_melt(ch, area / 2);
    unsigned char *dst = pix + sy * 64 + sx / 2;
    PLContext l;
    int t, row;
    if (!src) return 0;
    psp_gu_present_wait();   /* the GE may still read it */
    flLockTexture(0, ti, &l, 0);   /* the other path keys its copies on this */
    for (t = 0; t < tiles; t++) {
        unsigned char *d = dst + ts * my[t] * 64 + ts * mx[t] / 2;
        for (row = 0; row < ts; row++, d += 64, src += ts / 2) memcpy(d, src, (size_t)ts / 2);
    }
    flUnlockTexture(ti);
    psp_dcache_writeback_range(pix + sy * 64, 64u * 64u <= (unsigned)(128 - sy) * 64u ? 64u * 64u : (unsigned)(128 - sy) * 64u);
    return 1;
}

/* 1 = every texture and palette of the set is one the GE can read in place */
static int set_ok(const int *tex, const int *pal)
{
    int i;
    for (i = 0; i < 48; i++) {
        const unsigned ti = (unsigned)tex[i] & 0xFFFFu;
        const FLTexture *t = &flTexture[ti - 1u];
        if (!ti || ti > FL_TEXTURE_MAX || !t->used || !t->mem || t->psm != 0x14 || t->width != 128 || t->height != 128 ||
            ((uintptr_t)flPS2GetSystemBuffAdrs(t->mem) & 15u)) return 0;
    }
    for (i = 0; i < 16; i++) {
        const unsigned pi = (unsigned)pal[i] & 0xFFFFu;
        const FLTexture *p = &flPalette[pi - 1u];
        if (!pi || pi > FL_TEXTURE_MAX || !p->used || !p->mem || p->psm != 0 || ((uintptr_t)flPS2GetSystemBuffAdrs(p->mem) & 3u)) return 0;
    }
    return 1;
}

/* As flTransSS; -1 = draw it with the shared path. */
int psp_trans_ss(int n, int frame, const float m[4][4], unsigned argb, int palbase)
{
    static const struct { short first, count, texbase, size, xm, ys, ym, tsh; } path[3] = {
        { 0x000, 0x100, 0, 16, 7, 3, 7, 6 },
        { 0x100, 0x0C0, 4, 32, 3, 2, 3, 4 },
        { 0x1C0, 0x080, 16, 64, 1, 1, 1, 2 },
    };
    static int ok_h[16], ok_frame[16];   /* set_ok's answer holds for the frame */
    const int *ss, *tex, *pal;
    unsigned char *base, *chars, *frames, *cache, *part;
    const int ox = st_i(0x384) << 4, oy = st_i(0x388) << 4, dx = st_i(0x38C) << 4, dy = st_i(0x390) << 4;
    const int flat = m[0][1] == 0.0f && m[1][0] == 0.0f;
    float px = 0, py = 0, z, zs;
    unsigned col;
    int count;

    if ((unsigned)(n - 1) >= 16 || !(flSystemRenderOperation & 0x10000)) return -1;
    ss = SeqSpHandle[n - 1];
    if (!ss[0]) return 0;
    tex = flPS2GetSystemBuffAdrs(ss[2]);
    pal = flPS2GetSystemBuffAdrs(ss[3]);
    if (ok_frame[n - 1] != (int)frame_no) {
        ok_h[n - 1] = set_ok(tex, pal);
        ok_frame[n - 1] = (int)frame_no;
    }
    if (!ok_h[n - 1]) return -1;
    base   = flPS2GetSystemBuffAdrs(ss[0]);
    chars  = base + rd32(base + 4);
    frames = base + rd32(base + 0xC);
    cache  = flPS2GetSystemBuffAdrs(ss[1]);

    memcpy(&zs, flPs2State + 0x30, 4);
    z   = (float)(unsigned)(-0.5f * (m[3][2] - 1.0f) * zs);
    z   = psp_gu_2d_depth(zs > 0.0f ? z / zs : z) * 65535.0f;
    col = psp_ss_colour((((argb >> 16) & 0xFF) + 1) >> 1, (((argb >> 8) & 0xFF) + 1) >> 1, ((argb & 0xFF) + 1) >> 1,
                        (((argb >> 24) & 0xFF) + 1) >> 1);
    psp_gpu_bridge_ss_state();

    part  = frames + rd32(frames + frame * 4);
    count = rd16(part);
    part += 2;
    do {
        const int attr = rd16(part + 4), key = rd16(part + 6), hf = attr & 0x8000, vf = attr & 0x4000;
        const unsigned char *ch = chars + rd32(chars + key * 4);
        const int w = ch[2] << 3, h = ch[3] << 3, area = w * h, wide = w >= h, ts = wide ? h : w, tiles = wide ? w / h : h / w;
        const int sel = area <= 0x100 ? 0 : area <= 0x400 ? 1 : 2;
        const float size = (float)ts;
        float x, y, stepx = wide ? size : 0.0f, stepy = wide ? 0.0f : size;
        const uint32_t *clut;
        unsigned char *pix;
        unsigned ti;
        int r, sx, sy, k;

        px -= (float)rd16(part);
        py -= (float)rd16(part + 2);
        x = px;
        y = py;
        if (hf) { stepx = -stepx; x += (float)(ch[0] << 3) - size; }
        if (vf) { stepy = -stepy; y += (float)(ch[1] << 3) - size; }
        part += 8;

        r   = cache_slot(cache + path[sel].first * 4, path[sel].count, key);
        ti  = (unsigned)tex[path[sel].texbase + ((r >> path[sel].tsh) & 0xFF)] & 0xFFFFu;
        sx  = (r & path[sel].xm) * path[sel].size;
        sy  = ((r >> path[sel].ys) & path[sel].ym) * path[sel].size;
        pix = flPS2GetSystemBuffAdrs(flTexture[ti - 1u].mem);
        if (r >= 0 && !melt(ch, ti, pix, area, tiles, ts, sx, sy)) return 1;
        clut = clut_get(flPS2GetSystemBuffAdrs(flPalette[((unsigned)pal[((attr >> 4) + palbase) & 0xF] & 0xFFFFu) - 1u].mem));
        if (!clut) continue;
        psp_gu_2d_bind_raw(pix, 128, 128, clut);

        for (k = 0; k < tiles; k++, x += stepx, y += stepy) {
            /* corners in 12.4 pixels, as the VU0 chain's vftoi4 */
            const float ax = x * m[0][0] + y * m[1][0] + m[3][0], ay = x * m[0][1] + y * m[1][1] + m[3][1];
            int X[4], Y[4], i;
            float u0 = (float)(sx + ts * mx[k]), v0 = (float)(sy + ts * my[k]), u1 = u0 + size, v1 = v0 + size;
            X[0] = (int)(ax * 16.0f) - dx;
            Y[0] = (int)(ay * 16.0f) - dy;
            X[3] = (int)((ax + size * (m[0][0] + m[1][0])) * 16.0f) - dx;
            Y[3] = (int)((ay + size * (m[0][1] + m[1][1])) * 16.0f) - dy;
            if (flat) {
                X[1] = X[3]; Y[1] = Y[0];
                X[2] = X[0]; Y[2] = Y[3];
            } else {
                X[1] = (int)((ax + size * m[0][0]) * 16.0f) - dx;
                Y[1] = (int)((ay + size * m[0][1]) * 16.0f) - dy;
                X[2] = (int)((ax + size * m[1][0]) * 16.0f) - dx;
                Y[2] = (int)((ay + size * m[1][1]) * 16.0f) - dy;
            }
            for (i = 0; i < 4 && (unsigned)(X[i] + ox) < 0x10000u && (unsigned)(Y[i] + oy) < 0x10000u; i++) {}
            if (i < 4 || (X[0] == X[1] && Y[0] == Y[1])) continue;
            /* just inside the tile: the neighbours in the texture never show */
            u0 += 1.0f / 128; v0 += 1.0f / 128;
            u1 -= 1.0f / 128; v1 -= 1.0f / 128;
            psp_gu_2d_quad(X, Y, z, hf ? u1 : u0, vf ? v1 : v0, hf ? u0 : u1, vf ? v0 : v1, col);
        }
    } while (--count > 0);
    return 1;
}
