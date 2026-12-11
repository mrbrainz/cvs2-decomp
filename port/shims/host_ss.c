/* flib "SS" sprite sets (asm/nonmatchings/fpcmp: flCreateSSHandle, flReleaseSSHandle, flUpdateSSSystem, flTransSS
   and its helpers lz_ext3, check_cache, set_texture, calc_vertex, apply_mat). Game callers: flMeltTrans* (st09).
   See FLIB.md "Sprite sets (flTransSS)".
   Host: the per-tile GIF packet (tri strip, TEX0 from set_texture, CLAMP REGION_CLAMP, RGBAQ, 4x ST/XYZ2) is drawn
   directly with port_draw_triangle; cache textures are ordinary T4 flTexture handles (linear pixels). */
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "port_gfx.h"

extern unsigned char flPs2State[0x420];
int flPS2GetSystemMemoryHandle(int size, int type);
void *flPS2GetSystemBuffAdrs(int h);
int flPS2ReleaseSystemMemory(int h);
void port_sampler_region(void *s, int u0, int u1, int v0, int v1);   /* host_draw.c */

/* SeqSpHandle[16] (fpcmp .bss, 0x100): data copy, cache table (0x240 x {u16 key+1, s16 age}), 48 texture
   handles, 16 palette handles; all system-memory handles. */
int SeqSpHandle[16][4];

/* Sub-tile placement inside a cache slot, in tile units (x, y): 4x4 Morton order (tst__135, 0x3C1AB0). */
static const float tst[16][2] = {
    {0, 0}, {0, 1}, {1, 0}, {1, 1}, {0, 2}, {0, 3}, {1, 2}, {1, 3},
    {2, 0}, {2, 1}, {3, 0}, {3, 1}, {2, 2}, {2, 3}, {3, 2}, {3, 3},
};

/* MeltBuff on the PS2 is a game pointer; the host decompresses into its own buffer (largest char: s2/2 bytes). */
static unsigned char melt_buf[0x10000];

static int rd32(const unsigned char *p) { int v; memcpy(&v, p, 4); return v; }
static int rd16(const unsigned char *p) { short v; memcpy(&v, p, 2); return v; }
static float st_f(int off) { float v; memcpy(&v, flPs2State + off, 4); return v; }
static int st_i(int off) { int v; memcpy(&v, flPs2State + off, 4); return v; }

/* lz_ext3: flag byte MSB first; 1 = byte b: copy (b & 15) + 2 bytes from dst - ((b >> 4) + 1); 0 = literal.
   Runs until dst >= end (checked after each token). */
void lz_ext3(const unsigned char *src, unsigned char *dst, unsigned char *end) {
    unsigned flag = 0, mask = 0;
    do {
        if (!mask) { flag = *src++; mask = 0x80; }
        if (flag & mask) {
            unsigned b = *src++;
            const unsigned char *r = dst - ((b >> 4) + 1);
            int n = (int)(b & 0xF) + 2;
            while (n--) *dst++ = *r++;
        } else
            *dst++ = *src++;
        mask >>= 1;
    } while (dst < end);
}

/* check_cache(table, n, key): entries 1..n-1 at table + 4*i = {u16 key + 1, s16 age}. Hit: age = 0x18,
   returns i | 0x80000000 (no upload). Miss: the lowest-index free entry (`bgez t0` has a nop delay slot, so
   `paddub t0,a3` only runs while t0 < 0: the first free entry wins) gets key + 1 and age 0x18, returns i. No free entry:
   0x80000000 (no upload; draws from slot 0). */
int check_cache(unsigned char *table, int n, int key) {
    int free_i = -1, a3 = n - 1;
    unsigned char *e = table + 4;
    while (a3 != 0) {
        unsigned short k;
        memcpy(&k, e, 2);
        if (k == (unsigned short)(key + 1)) {
            short age = 0x18;
            memcpy(e + 2, &age, 2);
            return (int)((unsigned)(n - a3) | 0x80000000u);
        }
        if (k == 0 && free_i < 0) free_i = a3;
        a3--;
        e += 4;
    }
    if (free_i < 0) return (int)0x80000000u;
    {
        unsigned short k = (unsigned short)(key + 1);
        short age = 0x18;
        memcpy(table + (n - free_i) * 4, &k, 2);
        memcpy(table + (n - free_i) * 4 + 2, &age, 2);
    }
    return n - free_i;
}

#ifdef __PSP__
extern int psp_ss_share;                   /* psp_memprofile.c, switch SS_SHARE */
int psp_mem_borrow(const void *p);         /* psp_mem.c: a handle on memory it does not own */
#endif
int flCreateSSHandle(const unsigned char *data, int mode) {
    int i, j;
    for (i = 0; i < 16; i++) {
        int size, h, *tex, *pal;
        unsigned char *cache;
        const unsigned char *src;
        PLContext c;
        if (SeqSpHandle[i][0]) continue;
        size = rd32(data + 0x14);
#ifdef __PSP__
        if (psp_ss_share && !((uintptr_t)data & 15u)) h = psp_mem_borrow(data);   /* P233: no second copy on the PSP-1000 */
        else
#endif
        {
            h = flPS2GetSystemMemoryHandle(size, 1);
            memcpy(flPS2GetSystemBuffAdrs(h), data, (size_t)size);
        }
        if (mode != 1) {   /* PS2 quirk: the copy stays allocated and the slot stays free */
            fprintf(stderr, "flCreateSSHandle: mode %d -> 0\n", mode);
            return 0;
        }
        SeqSpHandle[i][1] = flPS2GetSystemMemoryHandle(0x900, 1);
        SeqSpHandle[i][2] = flPS2GetSystemMemoryHandle(0xC0, 1);
        SeqSpHandle[i][3] = flPS2GetSystemMemoryHandle(0x40, 1);
        cache = flPS2GetSystemBuffAdrs(SeqSpHandle[i][1]);
        tex = flPS2GetSystemBuffAdrs(SeqSpHandle[i][2]);
        pal = flPS2GetSystemBuffAdrs(SeqSpHandle[i][3]);
        memset(cache, 0, 0x900);
        memset(&c, 0, sizeof c);
        c.desc = 0x14; c.width = 0x80; c.height = 0x80; c.pitch = 0x40; c.bpp = 0;   /* T4 128x128 */
        for (j = 0; j < 48; j++) tex[j] = (int)flCreateTextureHandle(&c, 3);
        memset(&c, 0, sizeof c);
        c.width = 0x10; c.height = 1; c.pitch = 0x40; c.bpp = 4;
        c.ch[0][0] = 8; c.ch[0][1] = 16; c.ch[0][2] = 0xFF;
        c.ch[1][0] = 8; c.ch[1][1] = 8; c.ch[1][2] = 0xFF;
        c.ch[2][0] = 8; c.ch[2][1] = 0; c.ch[2][2] = 0xFF;
        c.ch[3][0] = 8; c.ch[3][1] = 24; c.ch[3][2] = 0xFF;
        /* 16 palettes x 16 BGR555 colours follow the data (at data + size, outside the copy). The PS2 writes
           A<<31 | R<<19 | G<<11 | B<<3 words through an ARGB lock context; the host CLUT is R,G,B,A bytes. */
        src = data + size;
        for (j = 0; j < 16; j++, src += 0x20) {
            PLContext l;
            int k;
            pal[j] = (int)flCreatePaletteHandle(&c, 3);
            flLockPalette(0, (unsigned)pal[j], &l, 0);   /* PS2: mode 3 (ARGB context) */
            for (k = 0; k < 16; k++) {
                unsigned v = (unsigned)(src[k * 2] | src[k * 2 + 1] << 8);
                unsigned char *o = (unsigned char *)l.ptr + k * 4;
                o[0] = (unsigned char)((v & 0x1F) << 3);
                o[1] = (unsigned char)(((v >> 5) & 0x1F) << 3);
                o[2] = (unsigned char)(((v >> 10) & 0x1F) << 3);
                o[3] = (v & 0x8000) ? 0x80 : 0;
            }
            flUnlockPalette((unsigned)pal[j]);
        }
        SeqSpHandle[i][0] = h;
        return i + 1;
    }
    return 0;
}

int flReleaseSSHandle(int n) {
    int *s, j, *t;
    if ((unsigned)(n - 1) >= 16) return 0;
    s = SeqSpHandle[n - 1];
    if (!s[0]) return 1;
    /* flPS2DmaTerminate: nothing in flight on the host */
    t = flPS2GetSystemBuffAdrs(s[3]);
    for (j = 0; j < 16; j++) flReleasePaletteHandle((unsigned)t[j]);
    flPS2ReleaseSystemMemory(s[3]); s[3] = 0;
    t = flPS2GetSystemBuffAdrs(s[2]);
    for (j = 0; j < 48; j++) flReleaseTextureHandle((unsigned)t[j]);
    flPS2ReleaseSystemMemory(s[2]); s[2] = 0;
    flPS2ReleaseSystemMemory(s[1]); s[1] = 0;
    flPS2ReleaseSystemMemory(s[0]); s[0] = 0;
    return 1;
}

/* Per frame (game side): every cache entry's age counts down; at 0 the entry is freed. */
void flUpdateSSSystem(void) {
    int i, j;
    for (i = 0; i < 16; i++) {
        unsigned char *e;
        if (!SeqSpHandle[i][0] || !SeqSpHandle[i][1]) continue;
        e = flPS2GetSystemBuffAdrs(SeqSpHandle[i][1]);
        for (j = 0; j < 0x240; j++, e += 4) {
            short age;
            memcpy(&age, e + 2, 2);
            if (!age) continue;
            if (--age == 0) memset(e, 0, 4);
            else memcpy(e + 2, &age, 2);
        }
    }
}

/* apply_mat: row vector * M (VU0 ACC chain), vftoi4 on x/y (12.4, truncating). */
static void apply_mat(const float m[4][4], float x, float y, int *ox, int *oy) {
    *ox = (int)((x * m[0][0] + y * m[1][0] + m[3][0]) * 16.0f);
    *oy = (int)((x * m[0][1] + y * m[1][1] + m[3][1]) * 16.0f);
}

/* calc_vertex + the flpsAddQueue of the strip: corners (x, y), (x+e, y), (x, y+e), (x+e, y+e) through mtx;
   culled (0) unless every GS X/Y (offset + coordinate - display origin, 12.4) is < 0x10000. ST: (s, t) base,
   extent size/128, arranged by attr bits 0x8000 (H flip) / 0x4000 (V flip); the base s/t move back by f3
   (size/128 / screen edge length / 128) when attr ^ the matrix's own mirroring says so. */
static int draw_tile(const float m[4][4], float x, float y, float size, int attr, float s, float t,
                     float z, const unsigned char col[4], void *smp) {
    static const float cx[4] = {0, 1, 0, 1}, cy[4] = {0, 0, 1, 1};
    int X[4], Y[4], i, dx = st_i(0x38C) << 4, dy = st_i(0x390) << 4, ox = st_i(0x384) << 4, oy = st_i(0x388) << 4;
    int raw[4][2], flip = 0, bias;
    float e = size * (1.0f / 128), f3, len2, st[4][2];
    PortVtx v[4];
    for (i = 0; i < 4; i++) {
        apply_mat(m, x + cx[i] * size, y + cy[i] * size, &raw[i][0], &raw[i][1]);
        X[i] = ox + raw[i][0] - dx;
        Y[i] = oy + raw[i][1] - dy;   /* field-mode >> 1 skipped: the host frame is full height */
    }
    {
        int ddx = ((unsigned short)raw[1][0] - (unsigned short)raw[0][0]) >> 4;
        int ddy = ((unsigned short)raw[1][1] - (unsigned short)raw[0][1]) >> 4;
        len2 = (float)ddx * ddx + (float)ddy * ddy;
    }
    if (len2 == 0) return 0;   /* PS2 rsqrt by 0 gives a huge bias; degenerate tile not drawn on the host */
    f3 = e / sqrtf(len2) * (1.0f / 128);
    if (X[0] == X[1]) {
        if ((unsigned)Y[1] < (unsigned)Y[0]) flip |= 0x8000;
        if ((unsigned)X[2] < (unsigned)X[0]) flip |= 0x4000;
    }
    if (X[0] == X[2]) {
        if ((unsigned)Y[2] < (unsigned)Y[0]) flip |= 0x4000;
        if ((unsigned)X[1] < (unsigned)X[0]) flip |= 0x8000;
    }
    bias = attr ^ flip;
    if (bias & 0x8000) s -= f3;
    if (bias & 0x4000) t -= f3;
    for (i = 0; i < 4; i++) {
        int hx = (attr & 0x8000) != 0, vy = (attr & 0x4000) != 0;
        st[i][0] = s + ((cx[i] != 0) != hx ? e : 0);
        st[i][1] = t + ((cy[i] != 0) != vy ? e : 0);
    }
    for (i = 0; i < 4; i++)
        if ((unsigned)X[i] >= 0x10000 || (unsigned)Y[i] >= 0x10000) return 0;
    for (i = 0; i < 4; i++) {
        v[i].x = (float)(X[i] - ox) / 16.0f;
        v[i].y = (float)(Y[i] - oy) / 16.0f;
        v[i].z = z; v[i].q = 1.0f;
        v[i].s = st[i][0]; v[i].t = st[i][1];
        memcpy(v[i].c, col, 4);
    }
    port_draw_triangle(&v[0], smp);
    port_draw_triangle(&v[1], smp);
    return 1;
}

#ifdef __PSP__
int psp_trans_ss(int n, int frame, const float m[4][4], unsigned argb, int palbase);   /* psp_ss.c */
unsigned char *port_ss_melt(const unsigned char *ch, int bytes) {
    if (bytes > (int)sizeof melt_buf) return 0;
    lz_ext3(ch + 4, melt_buf, melt_buf + bytes);
    return melt_buf;
}
#endif

/* flTransSS(n, frame, mtx, argb, pal): draws frame `frame` of sprite set n (1-based). Returns 0 for a bad/free
   handle, else 1. */
int flTransSS(int n, int frame, const float mtx[4][4], unsigned argb, int palbase) {
    static const struct { int first, count, texbase, size, xs, xm, ys, ym, tsh; } path[3] = {
        {0x000, 0x100, 0, 16, 0, 7, 3, 7, 6},    /* W*H <= 0x100: 16x16 slots, 64 per texture, textures 0..3 */
        {0x100, 0x0C0, 4, 32, 0, 3, 2, 3, 4},    /* <= 0x400: 32x32 slots, 16 per texture, textures 4..15 */
        {0x1C0, 0x080, 16, 64, 0, 1, 1, 1, 2},   /* larger: 64x64 slots, 4 per texture, textures 16..47 */
    };
    int *ss, *tex, *pal, count, k;
    unsigned char *base, *chars, *frames, *cache, *part, col[4];
    float px = 0, py = 0, z;
#ifdef __PSP__
    if ((k = psp_trans_ss(n, frame, mtx, argb, palbase)) >= 0) return k;
#endif
    if ((unsigned)(n - 1) >= 16) return 0;
    ss = SeqSpHandle[n - 1];
    if (!ss[0]) return 0;
    base = flPS2GetSystemBuffAdrs(ss[0]);
    chars = base + rd32(base + 4);
    frames = base + rd32(base + 0xC);
    cache = flPS2GetSystemBuffAdrs(ss[1]);
    tex = flPS2GetSystemBuffAdrs(ss[2]);
    pal = flPS2GetSystemBuffAdrs(ss[3]);
    col[0] = (unsigned char)((((argb >> 16) & 0xFF) + 1) >> 1);
    col[1] = (unsigned char)((((argb >> 8) & 0xFF) + 1) >> 1);
    col[2] = (unsigned char)(((argb & 0xFF) + 1) >> 1);
    col[3] = (unsigned char)((((argb >> 24) & 0xFF) + 1) >> 1);
    z = (float)(unsigned)(-0.5f * (mtx[3][2] - 1.0f) * st_f(0x30));
    part = frames + rd32(frames + frame * 4);
    count = rd16(part);
    part += 2;
    do {
        int attr = rd16(part + 4), key = rd16(part + 6), w, h, tiles, area, r, sel, ti;
        unsigned char *ch;
        float tile, stepx, stepy, x, y;
        px -= (float)rd16(part);
        py -= (float)rd16(part + 2);
        ch = chars + rd32(chars + key * 4);
        w = ch[2] << 3; h = ch[3] << 3; area = w * h;
        if (w >= h) { tiles = w / h; tile = (float)h; stepx = 1; stepy = 0; }
        else { tiles = h / w; tile = (float)w; stepx = 0; stepy = 1; }
        if (attr & 0x8000) { stepx *= -tile; x = px + (float)(ch[0] << 3) - tile; }
        else { stepx *= tile; x = px; }
        if (attr & 0x4000) { stepy *= -tile; y = py + (float)(ch[1] << 3) - tile; }
        else { stepy *= tile; y = py; }
        sel = area <= 0x100 ? 0 : area <= 0x400 ? 1 : 2;
        r = check_cache(cache + path[sel].first * 4, path[sel].count, key);
        ti = tex[path[sel].texbase + ((r >> path[sel].tsh) & 0xFF)];
        {
            int sx = (r & path[sel].xm) * path[sel].size, sy = ((r >> path[sel].ys) & path[sel].ym) * path[sel].size;
            void *smp;
            unsigned char smpbuf[256];
            if (r >= 0) {   /* miss: decompress and copy the sub-tiles into the slot */
                PLContext l;
                unsigned char *dst, *src = melt_buf;
                int t, ts = (int)tile;
                if (area / 2 > (int)sizeof melt_buf) { fprintf(stderr, "flTransSS: char %d too large\n", key); return 1; }
                lz_ext3(ch + 4, melt_buf, melt_buf + area / 2);
                flLockTexture(0, (unsigned)ti, &l, 0);   /* PS2: mode 3; T4 bytes are native */
                dst = (unsigned char *)l.ptr + sy * l.pitch + sx / 2;
                for (t = 0; t < tiles; t++) {
                    unsigned char *d = dst + (int)(tile * tst[t][1]) * l.pitch + (int)(tile * tst[t][0]) / 2;
                    int row, b;
                    for (row = 0; row < ts; row++)
                        for (b = 0; b < ts / 2; b++) d[row * l.pitch + b] = *src++;
                }
                flUnlockTexture((unsigned)ti);
            }
            smp = port_sampler_size() <= sizeof smpbuf ? smpbuf : 0;
            if (!smp || !port_bind_texture((unsigned)ti | (unsigned)pal[((attr >> 4) + palbase) & 0xF] << 16, smp))
                smp = 0;
            for (k = 0; k < tiles; k++) {
                float u = (float)sx + tile * tst[k][0], v = (float)sy + tile * tst[k][1];
                if (smp) {
                    unsigned u0 = (unsigned)u, v0 = (unsigned)v;
                    port_sampler_region(smp, (int)u0, (int)(unsigned)((float)u0 + tile - 1),
                                        (int)v0, (int)(unsigned)((float)v0 + tile - 1));
                    draw_tile(mtx, x, y, tile, attr, u * (1.0f / 128), v * (1.0f / 128), z, col, smp);
                }
                x += stepx; y += stepy;
            }
        }
        part += 8;
    } while (--count > 0);
    return 1;
}

/* plGetColor (cs_13B5A0) for a direct-colour context: the pixel at (x, y) widened to 8-bit channels,
   A<<24 | R<<16 | G<<8 | B (channel = (p >> shift) & mask << (8 - bits)). Indexed contexts return the index. */
static unsigned ss_get_color(const PLContext *c, int x, int y) {
    const unsigned char *p;
    unsigned v;
    int i, sh[4] = { 16, 8, 0, 24 };
    unsigned out = 0;
    if (x < 0 || y < 0 || x >= c->width || y >= c->height) return 0;
    if (c->desc & 4) {
        p = (const unsigned char *)c->ptr + y * c->pitch + (c->bpp ? x * c->bpp : x / 2);
        return c->bpp == 0 ? ((x & 1) ^ !!(c->desc & 0x10) ? *p >> 4 : *p & 0xF) : c->bpp == 2 ? (unsigned)(p[0] | p[1] << 8) : *p;
    }
    p = (const unsigned char *)c->ptr + y * c->pitch + x * c->bpp;
    v = c->bpp == 4 ? (unsigned)p[0] | (unsigned)p[1] << 8 | (unsigned)p[2] << 16 | (unsigned)p[3] << 24
      : c->bpp == 3 ? (unsigned)(p[0] | p[1] << 8 | p[2] << 16) : (unsigned)(p[0] | p[1] << 8);
    for (i = 0; i < 4; i++)
        out |= (((v >> c->ch[i][1]) & (unsigned)c->ch[i][2]) << (8 - c->ch[i][0]) & 0xFF) << sh[i];
    return out;
}

/* flUpdateSSPalette(n, pal, ctx) (asm/nonmatchings/flupdatesspalette, 0x122E00): n = flCreateSSHandle result
   (1..16, slot must be in use), pal 0..15; else 0. Locks SeqSpHandle palette `pal` (PS2: mode 3, ARGB), copies
   row 0, x = 0..15 of ctx through plGetColor -> plDrawPixel_3, unlocks, 1. Host CLUT bytes are R,G,B,A. */
int flUpdateSSPalette(unsigned n, int pal, const PLContext *ctx) {
    int *ph, k;
    PLContext l;
    if (n - 1 >= 16 || !SeqSpHandle[n - 1][0]) return 0;
    if (pal < 0 || pal >= 16) return 0;
    ph = flPS2GetSystemBuffAdrs(SeqSpHandle[n - 1][3]);
    flLockPalette(0, (unsigned)ph[pal], &l, 0);
    for (k = 0; k < 16; k++) {
        unsigned c = ss_get_color(ctx, k, 0);
        unsigned char *o = (unsigned char *)l.ptr + k * 4;
        o[0] = (unsigned char)(c >> 16); o[1] = (unsigned char)(c >> 8); o[2] = (unsigned char)c; o[3] = (unsigned char)(c >> 24);
    }
    flUnlockPalette((unsigned)ph[pal]);
    return 1;
}
