/* flib texture/palette handles + GS swizzles (FLIB.md step 6), from asm/nonmatchings/flcreatetexturehandle,
 * flcreatetexturefrommemory and flmatmul33 (flPS2ConvertAlpha).
 *
 * Swizzles: Conv4to32/Conv8to32 and their Page/Block helpers are the Sony GS sample code; ported 1:1 with
 * the tables read from the ELF (idx32_h/v, block_table4/8, column_tbl4/8 via clm_tbl*_ptr).
 *
 * Handles: flTexture/flPalette are 256 x 0x40 entries (include/port_gfx.h). Creation follows the asm
 * (GetXxxHandle -> GetXxxInfoFromContext -> pixels into a system-memory handle at +0x28), but the host keeps
 * the pixels linear in their source format: no VRAM list, no swizzle, no DMA upload. Palettes stay in the
 * file's entry order, as on the PS2 (PaletteConvertRECtoNATIVE, src/camera_142AB0.c, is flMemcpy + flPS2ConvertAlpha);
 * the GS's CSM1 entry order for 8-bit textures is applied when sampling (host_draw.c texel, P170).
 * Lock hands out the buffer itself (the PS2 copies into a temporary and converts per lock mode; modes 1-3
 * are logged once and treated as 0). Unlock/flReloadTexture set +0x2E dirty for the renderer. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port_gfx.h"
/* P167: bumped by every call that can change texture or palette memory (create, lock/unlock, reload, release): on the
   PS2 the GS sees new texels only after such a call. host_gpu_front.c memoises texture lookups while it is unchanged. */
unsigned port_tex_epoch;

int flPS2GetSystemMemoryHandle(int size, int type);
void *flPS2GetSystemBuffAdrs(int h);
int flPS2ReleaseSystemMemory(int h);

FLTexture flTexture[FL_TEXTURE_MAX];
FLTexture flPalette[FL_TEXTURE_MAX];
int flCTNum;

/* ---- swizzles ---- */
static const int idx32_h[32] = {0,1,0,1,2,3,2,3,0,1,0,1,2,3,2,3,4,5,4,5,6,7,6,7,4,5,4,5,6,7,6,7};
static const int idx32_v[32] = {0,0,1,1,0,0,1,1,2,2,3,3,2,2,3,3,0,0,1,1,0,0,1,1,2,2,3,3,2,2,3,3};
static const int block_table4[32] = {0,2,8,10,1,3,9,11,4,6,12,14,5,7,13,15,16,18,24,26,17,19,25,27,20,22,28,30,21,23,29,31};
static const int block_table8[32] = {0,1,4,5,16,17,20,21,2,3,6,7,18,19,22,23,8,9,12,13,24,25,28,29,10,11,14,15,26,27,30,31};
static const short col4_a[128] = {0,260,8,268,16,276,24,284,1,261,9,269,17,277,25,285,2,262,10,270,18,278,26,286,3,263,11,271,19,279,27,287,4,256,12,264,20,272,28,280,5,257,13,265,21,273,29,281,6,258,14,266,22,274,30,282,7,259,15,267,23,275,31,283,128,388,136,396,144,404,152,412,129,389,137,397,145,405,153,413,130,390,138,398,146,406,154,414,131,391,139,399,147,407,155,415,132,384,140,392,148,400,156,408,133,385,141,393,149,401,157,409,134,386,142,394,150,402,158,410,135,387,143,395,151,403,159,411};
static const short col4_b[128] = {4,256,12,264,20,272,28,280,5,257,13,265,21,273,29,281,6,258,14,266,22,274,30,282,7,259,15,267,23,275,31,283,0,260,8,268,16,276,24,284,1,261,9,269,17,277,25,285,2,262,10,270,18,278,26,286,3,263,11,271,19,279,27,287,132,384,140,392,148,400,156,408,133,385,141,393,149,401,157,409,134,386,142,394,150,402,158,410,135,387,143,395,151,403,159,411,128,388,136,396,144,404,152,412,129,389,137,397,145,405,153,413,130,390,138,398,146,406,154,414,131,391,139,399,147,407,155,415};
static const short col8_a[64] = {0,260,8,268,1,261,9,269,2,262,10,270,3,263,11,271,4,256,12,264,5,257,13,265,6,258,14,266,7,259,15,267,128,388,136,396,129,389,137,397,130,390,138,398,131,391,139,399,132,384,140,392,133,385,141,393,134,386,142,394,135,387,143,395};
static const short col8_b[64] = {4,256,12,264,5,257,13,265,6,258,14,266,7,259,15,267,0,260,8,268,1,261,9,269,2,262,10,270,3,263,11,271,132,384,140,392,133,385,141,393,134,386,142,394,135,387,143,395,128,388,136,396,129,389,137,397,130,390,138,398,131,391,139,399};
static const short *const clm_tbl4_ptr[4] = {col4_a, col4_b, col4_a, col4_b};
static const short *const clm_tbl8_ptr[4] = {col8_a, col8_b, col8_a, col8_b};

/* One 16x16 T8 block (src: 128-byte rows) -> 8x8 CT32 pixels (dst row stride pw*256). */
static void BlockConv8to32(const unsigned char *src, unsigned char *dst, int pw) {
    int t, r, i, k = 0;
    for (t = 0; t < 4; t++, src += 0x200) {
        const short *tbl = clm_tbl8_ptr[t];
        for (k = 0, r = 0; r < 2; r++, dst += pw * 256 - 32)
            for (i = 0; i < 32; i++) *dst++ = src[tbl[k++]];
    }
}
/* One 32x16 T4 block (src: 64-byte rows) -> 8x8 CT32 pixels. */
static void BlockConv4to32(const unsigned char *src, unsigned char *dst, int pw) {
    int t, r, i, k;
    for (t = 0; t < 4; t++, src += 0x100) {
        const short *tbl = clm_tbl4_ptr[t];
        for (k = 0, r = 0; r < 2; r++, dst += pw * 256 - 32)
            for (i = 0; i < 32; i++, k += 2) {
                int a = tbl[k], b = tbl[k + 1];
                int lo = (a & 1) ? src[a >> 1] >> 4 : src[a >> 1] & 0xF;
                int hi = (b & 1) ? src[b >> 1] >> 4 : src[b >> 1] & 0xF;
                *dst++ = (unsigned char)(lo | hi << 4);
            }
    }
}
static void PageConv8to32(const unsigned char *page, unsigned char *dst, int pw) {
    int by, bx;
    for (by = 0; by < 4; by++)
        for (bx = 0; bx < 8; bx++) {
            int b = block_table8[by * 8 + bx];
            BlockConv8to32(page + by * 16 * 128 + bx * 16, dst + idx32_v[b] * 2048 * pw + idx32_h[b] * 32, pw);
        }
}
static void PageConv4to32(const unsigned char *page, unsigned char *dst, int pw) {
    int by, bx;
    for (by = 0; by < 8; by++)
        for (bx = 0; bx < 4; bx++) {
            int b = block_table4[by * 4 + bx];
            BlockConv4to32(page + by * 16 * 64 + bx * 16, dst + idx32_v[b] * 2048 * pw + idx32_h[b] * 32, pw);
        }
}
/* Pages: T8 128x64, T4 128x128; both become one 64x32 CT32 page (0x2000 bytes). Source rows are
   pw*128 (T8) / pw*64 (T4) bytes; w/h round up to whole pages, as on the PS2. */
void Conv8to32(int w, int h, const unsigned char *src, unsigned char *dst) {
    static unsigned char page[128 * 64];
    int pw = (w - 1) / 128 + 1, ph = (h - 1) / 64 + 1, py, px, r;
    for (py = 0; py < ph; py++)
        for (px = 0; px < pw; px++) {
            const unsigned char *s = src + py * pw * 0x2000 + px * 128;
            for (r = 0; r < 64; r++) memcpy(page + r * 128, s + r * pw * 128, 128);
            PageConv8to32(page, dst + py * pw * 0x2000 + px * 0x100, pw);
        }
}
void Conv4to32(int w, int h, const unsigned char *src, unsigned char *dst) {
    static unsigned char page[64 * 128];
    int pw = (w - 1) / 128 + 1, ph = (h - 1) / 128 + 1, py, px, r;
    for (py = 0; py < ph; py++)
        for (px = 0; px < pw; px++) {
            const unsigned char *s = src + py * pw * 0x2000 + px * 64;
            for (r = 0; r < 128; r++) memcpy(page + r * 64, s + r * pw * 64, 64);
            PageConv4to32(page, dst + py * pw * 0x2000 + px * 0x100, pw);
        }
}
/* type 0: 4-bit, 1: 8-bit; else -1. */
int flPS2Conv4_8_32(int w, int h, const unsigned char *src, unsigned char *dst, int type) {
    if (type == 1) { Conv8to32(w, h, src, dst); return 0; }
    if (type == 0) { Conv4to32(w, h, src, dst); return 0; }
    return -1;
}
/* RGBA32 alpha 0..255 -> GS 0..0x80: 0xFF -> 0x80, 0 stays, else a/2 (at least 1). */
void flPS2ConvertAlpha(unsigned char *p, int w, int h) {
    int n = w > 0 && h > 0 ? w * h : 0;
    for (; n > 0; n--, p += 4) {
        unsigned a = p[3];
        if (a == 0xFF) p[3] = 0x80;
        else if (a) p[3] = (unsigned char)(a >> 1 ? a >> 1 : 1);
    }
}

/* ---- sizes ---- */
/* Smallest v in 1..10 with (1 << v) >= n; 1 when n > 1024. */
int flPS2GetTextureBuffWidth(int n) {
    int v;
    n = (short)n;
    for (v = 1; v < 11; v++)
        if ((1 << v) >= n) return v;
    return 1;
}
int flPS2GetTextureSize(FLTexture *t) {
    int n = t->width * t->height;
    switch (t->psm) {
    case 0: return n * 4;
    case 1: return n * 3;
    case 2: return n * 2;
    case 0x13: return n;
    case 0x14: return n >> 1;
    }
    return 0;
}
/* VRAM pages (CT32/24 64x32, CT16 64x64, T8 128x64, T4 128x128) x 32 blocks. */
int flPS2GetTextureVramBlock(FLTexture *t) {
    int pw, ph;
    switch (t->psm) {
    case 0x14: pw = 128; ph = 128; break;
    case 0x13: pw = 128; ph = 64; break;
    case 2: pw = 64; ph = 64; break;
    default: pw = 64; ph = 32; break;
    }
    return (short)(((t->width + pw - 1) / pw) * ((t->height + ph - 1) / ph) * 32);
}
int flPS2GetPaletteVramBlock(FLTexture *t) { return t->height == 1 ? 2 : 4; }

/* ---- handles ---- */
static int free_slot(FLTexture *tab) {
    int i;
    for (i = 0; i < FL_TEXTURE_MAX; i++)
        if (!tab[i].used) return i;
    return -1;
}
/* Next free index+1 (does not claim it; GetTextureInfoFromContext sets +0x2C). Full: 257, as the asm. */
unsigned flPS2GetTextureHandle(void) {
    int i = free_slot(flTexture);
    flCTNum++;
    return i < 0 ? FL_TEXTURE_MAX + 1 : (unsigned)(i + 1);
}
/* Palette handle in the high half; full -> 0 (flLogOut on the PS2). */
unsigned flPS2GetPaletteHandle(void) {
    int i = free_slot(flPalette);
    if (i < 0) { fprintf(stderr, "flPS2GetPaletteHandle: no free palette\n"); return 0; }
    flCTNum++;
    return (unsigned)(i + 1) << 16;
}
static FLTexture *tex_at(unsigned h) { return (h - 1u) < FL_TEXTURE_MAX ? &flTexture[h - 1] : 0; }
static FLTexture *pal_at(unsigned h) { return (h - 1u) < FL_TEXTURE_MAX ? &flPalette[h - 1] : 0; }

static int psm_of_bpp(int bpp) {
    switch (bpp) { case 4: return 0; case 3: return 1; case 2: return 2; case 1: return 0x13; case 0: return 0x14; }
    return -1;
}
static int pow2_ok(int n) { return n == 32 || n == 64 || n == 128 || n == 256 || n == 512 || n == 1024; }

int flPS2GetTextureInfoFromContext(PLContext *c, unsigned h, unsigned flags) {
    FLTexture *t = tex_at(h & 0xFFFF);
    if (!t) return 0;
    t->used = 1;
    t->flags = flags;
    t->desc = c->desc;
    t->width = (short)c->width;
    t->height = (short)c->height;
    t->vram = t->mem = 0;
    t->lockptr = 0; t->lockmode = 0;
    t->psm = psm_of_bpp(c->bpp);
    t->bpp = c->bpp;
    if (!pow2_ok(c->width)) { fprintf(stderr, "flPS2GetTextureInfoFromContext: width %d\n", c->width); return 0; }
    t->tw = (short)flPS2GetTextureBuffWidth(t->width);
    if (!pow2_ok(c->height)) { fprintf(stderr, "flPS2GetTextureInfoFromContext: height %d\n", c->height); return 0; }
    t->th = (short)flPS2GetTextureBuffWidth(t->height);
    t->blocks = (short)flPS2GetTextureVramBlock(t);
    t->size = flPS2GetTextureSize(t);
    return 1;
}
/* Palette as a 16x16 (256 colours) or 8x2 (16) texture of the CLUT format (bpp 4/3/2 only). */
int flPS2GetPaletteInfoFromContext(PLContext *c, unsigned h, unsigned flags) {
    FLTexture *t = pal_at(h >> 16);
    if (!t) return 0;
    if (c->height != 1) { fprintf(stderr, "flPS2GetPaletteInfoFromContext: height %d\n", c->height); return 0; }
    if (c->bpp < 2 || c->bpp > 4) { fprintf(stderr, "flPS2GetPaletteInfoFromContext: bpp %d\n", c->bpp); return 0; }
    t->psm = psm_of_bpp(c->bpp);
    t->bpp = c->bpp;
    if (c->width == 0x100) t->width = t->height = 16;
    else { t->width = 8; t->height = 2; }
    t->desc = c->desc;
    t->flags = flags;
    t->used = 1;
    t->tw = (short)flPS2GetTextureBuffWidth(t->width);
    t->th = (short)flPS2GetTextureBuffWidth(t->height);
    t->blocks = (short)flPS2GetPaletteVramBlock(t);
    t->size = flPS2GetTextureSize(t);
    t->vram = t->mem = 0;
    t->lockptr = 0; t->lockmode = 0;
    return 1;
}

/* Channel layout per bytes/pixel, as plMEMSetContextFromThd writes it (R shift 0, B shift 10/16). */
static void set_channels(PLContext *c) {
    static const int ch16[4][3] = {{5, 0, 0x1F}, {5, 5, 0x1F}, {5, 10, 0x1F}, {1, 15, 1}};
    static const int ch24[4][3] = {{8, 0, 0xFF}, {8, 8, 0xFF}, {8, 16, 0xFF}, {0, 0, 0}};
    static const int ch32[4][3] = {{8, 0, 0xFF}, {8, 8, 0xFF}, {8, 16, 0xFF}, {8, 24, 0xFF}};
    const int (*s)[3] = c->bpp == 2 ? ch16 : c->bpp == 3 ? ch24 : c->bpp == 4 ? ch32 : 0;
    if (s) memcpy(c->ch, s, sizeof c->ch);
    else memset(c->ch, 0, sizeof c->ch);
}
int plMEMSetContextFromThd(PLContext *c, const FLThd *thd) {
    c->desc = 0;
    c->width = thd->w;
    c->height = thd->h;
    c->ptr = thd->pixels;
    switch (thd->format & 0xF0) {
    case 0x00:
        c->bpp = thd->format & 0xF;
        if (c->bpp < 2 || c->bpp > 4) return 0;
        c->pitch = c->bpp * c->width;
        break;
    case 0x10: c->desc |= 4; c->bpp = 0; c->pitch = c->width >> 1; break;
    case 0x20: c->desc |= 4; c->bpp = 1; c->pitch = c->width; break;
    default: return 0;
    }
    set_channels(c);
    return 1;
}
int plMEMSetPaletteContextFromThd(PLContext *c, const FLThd *thd) {
    int n = thd->w * thd->h;
    c->desc = 0;
    switch (thd->format & 0xF0) {
    case 0x10: c->width = 0x10; c->ptr = (unsigned char *)thd->pixels + n / 2; break;
    case 0x20: c->width = 0x100; c->ptr = (unsigned char *)thd->pixels + n; break;
    default: return 0;
    }
    c->height = 1;
    c->bpp = thd->format & 0xF;
    if (c->bpp < 2 || c->bpp > 4) return 0;
    set_channels(c);
    c->pitch = c->bpp * c->width;
    return 1;
}

/* Allocate the pixel buffer; copy from the context when it has pixels (4-bit/8-bit stay unswizzled). */
static void fill_from_context(FLTexture *t, const PLContext *c) {
    t->mem = flPS2GetSystemMemoryHandle(t->size, 2);
    if (c->ptr && t->mem) memcpy(flPS2GetSystemBuffAdrs(t->mem), c->ptr, (size_t)t->size);
    t->dirty = 1; port_tex_epoch++;
}
unsigned flCreateTextureHandle(PLContext *c, unsigned flags) {
    unsigned h = flPS2GetTextureHandle();
    if (!flPS2GetTextureInfoFromContext(c, h, flags)) return h;
    fill_from_context(tex_at(h), c);
    return h;
}
unsigned flCreatePaletteHandle(PLContext *c, unsigned flags) {
    unsigned h = flPS2GetPaletteHandle();
    if (!h) return 0;
    if (flPS2GetPaletteInfoFromContext(c, h, flags)) fill_from_context(pal_at(h >> 16), c);
    return h >> 16;
}
/* P164: the last step of the matched flCreateTextureFrom*_2 (src/esel.c), after the caller filled the entry and
 * its pixel buffer. The PS2 (flcreatetexturehandle asm) queues a VRAM load for flags other than 1 and 4 and
 * returns 1; the host has no VRAM, so it marks the entry for the renderer's upload.
 * PORT_TEX_DUMP=<prefix> writes each such entry's pixels to <prefix>_{t,p}<index>.bin and a line to <prefix>.txt
 * (kind, handle, flags, width, height, psm, bytes) for checks against the recomp. */
static void dump_entry(char kind, unsigned h, const FLTexture *t) {
    static const char *pre;
    static int once;
    char path[512];
    FILE *f;
    if (!once) { once = 1; pre = getenv("PORT_TEX_DUMP"); }
    if (!pre || !t->mem) return;
    snprintf(path, sizeof path, "%s.txt", pre);
    if ((f = fopen(path, "a"))) {
        fprintf(f, "%c %u flags %u %dx%d psm 0x%x size %d\n", kind, h, t->flags, t->width, t->height, t->psm, t->size);
        fclose(f);
    }
    snprintf(path, sizeof path, "%s_%c%u.bin", pre, kind, h);
    if ((f = fopen(path, "wb"))) { fwrite(flPS2GetSystemBuffAdrs(t->mem), 1, (size_t)t->size, f); fclose(f); }
}
int flPS2CreateTextureHandle(unsigned h, unsigned flags) {
    FLTexture *t = tex_at(h & 0xFFFF);
    (void)flags;
    if (t && t->used) { t->dirty = 1; port_tex_epoch++; dump_entry('t', h & 0xFFFF, t); }
    return 1;
}
int flPS2CreatePaletteHandle(unsigned h, unsigned flags) {
    FLTexture *p = pal_at(h >> 16);
    (void)flags;
    if (p && p->used) { p->dirty = 1; port_tex_epoch++; dump_entry('p', h >> 16, p); }
    return 1;
}
/* Returns palette handle << 16 | texture handle (palette part 0 for direct-colour images). */
unsigned flCreateTextureFromMemory(const FLThd *thd, unsigned flags) {
    PLContext c;
    unsigned th = flPS2GetTextureHandle(), ph = 0;
    FLTexture *t = tex_at(th);
    plMEMSetContextFromThd(&c, thd);
    flPS2GetTextureInfoFromContext(&c, th, flags);
    if (!t) return th;
    t->mem = flPS2GetSystemMemoryHandle(t->size, 2);
    if (!flPS2GetSystemBuffAdrs(t->mem) || (long)c.pitch * c.height > (long)t->size) {
        fprintf(stderr, "flCreateTextureFromMemory: %ld pixel bytes for a %ld-byte buffer\n",
                (long)c.pitch * c.height, (long)t->size);
        return th;
    }
    switch (thd->format & 0xF0) {
    case 0x00:
        memcpy(flPS2GetSystemBuffAdrs(t->mem), thd->pixels, (size_t)(c.pitch * c.height));
        if ((thd->format & 0xF) == 4) flPS2ConvertAlpha(flPS2GetSystemBuffAdrs(t->mem), t->width, t->height);
        break;
    case 0x10:
    case 0x20: {
        PLContext pc;
        FLTexture *p;
        memcpy(flPS2GetSystemBuffAdrs(t->mem), thd->pixels, (size_t)(c.pitch * c.height));
        ph = flPS2GetPaletteHandle();
        p = pal_at(ph >> 16);
        plMEMSetPaletteContextFromThd(&pc, thd);
        flPS2GetPaletteInfoFromContext(&pc, ph, flags);
        if (p) {
            p->mem = flPS2GetSystemMemoryHandle(p->size, 2);
            memcpy(flPS2GetSystemBuffAdrs(p->mem), pc.ptr, (size_t)p->size);
            p->dirty = 1; port_tex_epoch++;
        }
        break;
    }
    }
    t->dirty = 1; port_tex_epoch++;
    return ph | th;
}

static int release(FLTexture *t) {
    if (!t || !t->used) return 0;
    port_tex_epoch++;
    if (t->mem) flPS2ReleaseSystemMemory(t->mem);
    memset(t, 0, sizeof *t);
    flCTNum--;
    return 1;
}
int flReleaseTextureHandle(unsigned h) { return release(tex_at(h)); }
int flReleasePaletteHandle(unsigned h) { return release(pal_at(h)); }

static int lock(FLTexture *t, PLContext *out, int mode) {
    if (!t || !t->used) return 0;
    port_tex_epoch++;
    {   /* once per mode */
        static unsigned char logged;
        if ((mode & 3) && !(logged >> (mode & 3) & 1)) {
            logged |= (unsigned char)(1 << (mode & 3));
            fprintf(stderr, "flLockTexture: mode %d treated as 0 on the host\n", mode & 3);
        }
    }
    t->lockmode = mode;
    out->desc = t->desc | 2;
    out->width = t->width;
    out->height = t->height;
    out->ptr = t->lockptr = flPS2GetSystemBuffAdrs(t->mem);
    out->bpp = t->psm == 0x14 ? 0 : t->psm == 0x13 ? 1 : t->psm == 2 ? 2 : t->psm == 1 ? 3 : 4;
    out->pitch = out->bpp ? out->bpp * out->width : out->width / 2;
    set_channels(out);
    return 1;
}
int flLockTexture(void *rect, unsigned h, PLContext *out, int mode) { (void)rect; return lock(tex_at(h), out, mode); }
/* The context of a locked palette reads as a 1-line CLUT: 256 (16x16) or 16 entries. */
int flLockPalette(void *rect, unsigned h, PLContext *out, int mode) {
    FLTexture *t = pal_at(h);
    (void)rect;
    if (!lock(t, out, mode)) return 0;
    out->width = (t->width == 16 && t->height == 16) ? 0x100 : 0x10;
    out->height = 1;
    out->pitch = out->bpp * out->width;
    return 1;
}
static int unlock(FLTexture *t) {
    if (!t || !t->used) return 0;
    t->lockptr = 0;
    t->dirty = 1; port_tex_epoch++;
    return 1;
}
int flUnlockTexture(unsigned h) { return unlock(tex_at(h)); }
int flUnlockPalette(unsigned h) { return unlock(pal_at(h)); }
/* PS2: makes the n handles resident in VRAM (low half texture, high half palette). Host: mark dirty. */
int flReloadTexture(int n, unsigned *handles) {
    int i;
    for (i = 0; i < n; i++) {
        FLTexture *t = tex_at(handles[i] & 0xFFFF), *p = pal_at(handles[i] >> 16);
        if (t && t->used) { t->dirty = 1; port_tex_epoch++; }
        if (p && p->used) { p->dirty = 1; port_tex_epoch++; }
    }
    return 1;
}
void *port_texture_pixels(unsigned h) {
    FLTexture *t = tex_at(h);
    return t && t->used ? flPS2GetSystemBuffAdrs(t->mem) : 0;
}
