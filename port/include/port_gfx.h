#ifndef PORT_GFX_H
#define PORT_GFX_H
/* flib render frame/state + texture handles (FLIB.md step 6). Layouts keep the PS2 offsets
   (asm/nonmatchings/flcreatetexturehandle, flcreatetexturefrommemory, flps2sendrenderstate, flps2vraminit). */
#include <stddef.h>
#include <stdint.h>

/* plContext (0x48): pixel-buffer description, filled by plMEMSetContextFromThd / flLockTexture. */
typedef struct {
    uint32_t desc;      /* +00 bit 2: indexed (4/8-bit), bit 1: locked */
    int32_t  width;     /* +04 (palette: entry count 16/256) */
    int32_t  height;    /* +08 (palette: 1) */
    int32_t  pitch;     /* +0C bytes per line (4-bit: width/2) */
    void    *ptr;       /* +10 pixels (32-bit pointer on the PS2) */
    int32_t  bpp;       /* +14 bytes per pixel: 4/3/2/1, 0 = 4-bit */
    int32_t  ch[4][3];  /* +18 R,G,B,A x {bits, shift, mask} */
} PLContext;

/* flTexture / flPalette entry (0x40). Handles are index+1 (palette: index+1 in the high half from
   flPS2GetPaletteHandle; flCreatePaletteHandle returns it shifted down). */
typedef struct {
    uint32_t flags;     /* +00 caller's create flags */
    uint32_t desc;      /* +04 context desc */
    int32_t  size;      /* +08 bytes */
    int32_t  bpp;       /* +0C context bpp (4/3/2/1/0) */
    int16_t  blocks;    /* +10 VRAM blocks (256-byte units / 8: flPS2GetTextureVramBlock) */
    int16_t  tbp;       /* +12 VRAM base (PS2 only) */
    int16_t  tw, th;    /* +14 log2 width/height (flPS2GetTextureBuffWidth) */
    int16_t  width;     /* +18 */
    int16_t  height;    /* +1A */
    int32_t  psm;       /* +1C GS format: 0 CT32, 1 CT24, 2 CT16, 0x13 T8, 0x14 T4 */
    int32_t  vram;      /* +20 in-VRAM state (PS2 only) */
    int16_t  vw, vh;    /* +24 */
    int32_t  mem;       /* +28 system-memory handle holding the pixels (host: linear, unswizzled) */
    int16_t  used;      /* +2C */
    int16_t  dirty;     /* +2E host: set by unlock/reload, cleared by the renderer upload */
    void    *lockptr;   /* +30 */
    int32_t  lockmode;  /* +34 */
    uint32_t pad[2];
} FLTexture;

#define FL_TEXTURE_MAX 256
extern FLTexture flTexture[FL_TEXTURE_MAX];
extern FLTexture flPalette[FL_TEXTURE_MAX];
extern int flCTNum;

/* Texture-from-memory header (thd): +0 s16 w, +2 s16 h, +4 format (low nibble bytes/pixel,
   high nibble 0 direct / 0x10 4-bit indexed / 0x20 8-bit indexed), +8 pixels; the CLUT follows the pixels. */
typedef struct { int16_t w, h; uint32_t format; void *pixels; } FLThd;

/* GS swizzles (Sony sample code): linear PSMT4/PSMT8 -> the PSMCT32 image that reads back as T4/T8. */
void Conv4to32(int w, int h, const unsigned char *src, unsigned char *dst);
void Conv8to32(int w, int h, const unsigned char *src, unsigned char *dst);
int flPS2Conv4_8_32(int w, int h, const unsigned char *src, unsigned char *dst, int type);
void flPS2ConvertAlpha(unsigned char *rgba, int w, int h);

int flPS2GetTextureBuffWidth(int n);
int flPS2GetTextureSize(FLTexture *t);
int flPS2GetTextureVramBlock(FLTexture *t);
int flPS2GetPaletteVramBlock(FLTexture *t);
unsigned flPS2GetTextureHandle(void);
unsigned flPS2GetPaletteHandle(void);
int flPS2GetTextureInfoFromContext(PLContext *c, unsigned h, unsigned flags);
int flPS2GetPaletteInfoFromContext(PLContext *c, unsigned h, unsigned flags);
int plMEMSetContextFromThd(PLContext *c, const FLThd *thd);
int plMEMSetPaletteContextFromThd(PLContext *c, const FLThd *thd);
unsigned flCreateTextureHandle(PLContext *c, unsigned flags);
unsigned flCreatePaletteHandle(PLContext *c, unsigned flags);
unsigned flCreateTextureFromMemory(const FLThd *thd, unsigned flags);
int flReleaseTextureHandle(unsigned h);
int flReleasePaletteHandle(unsigned h);
int flLockTexture(void *rect, unsigned h, PLContext *out, int mode);
int flUnlockTexture(unsigned h);
int flLockPalette(void *rect, unsigned h, PLContext *out, int mode);
int flUnlockPalette(unsigned h);
int flReloadTexture(int n, unsigned *handles);
void *port_texture_pixels(unsigned h);   /* host: linear pixels of a texture handle (0 if free) */

/* render state / frame */
extern int flWidth, flHeight, flFrame;
extern unsigned flSystemRenderState, flSystemRenderOperation, flMATRIXFLAG;
extern unsigned flTextureStage[2];
int flSetRenderState(int state, uintptr_t value);
uintptr_t flGetRenderState(int state);
void flPS2SetClearColor(unsigned argb);
unsigned flPS2GetClearColor(void);
int flBeginRender(void);
int flEndRender(void);
int flClear(int mode, unsigned argb);
int flFlip(int mode);
int flInitialize(void);
void flPS2SetDispalyXY(int x, int y);

/* host frame buffer: flWidth x flHeight RGBA8888 (R in the low byte), presented by flFlip */
uint32_t *port_framebuffer(void);
void port_display_offset(int *x, int *y);
void port_gfx_set_headless(int on);   /* no window (tests / PORT_HEADLESS=1) */

/* 2D draw path (host_draw.c): flps* argument blocks keep the PS2 offsets. Corners/vertices are x, y, z, q;
   colours 0xAARRGGBB (textured: 0x80 = 1.0 after flPS2ConvColor halving); ST normalised (0..1). */
typedef struct { float x0, y0, z0, q0, x1, y1, z1, q1; unsigned col; float s0, t0, s1, t1; } FLPSSprT;   /* 0x34 */
typedef struct { float x0, y0, z0, q0, x1, y1, z1, q1; unsigned col; } FLPSSprF;                          /* 0x24 */
typedef struct { float v[3][4]; unsigned col; float st[3][2]; } FLPSTriT;                                 /* 0x4C */
extern int flCTH;
int flps0F00(const FLPSSprT *p);   /* textured sprite with flCTH */
int flps0D00(const FLPSSprF *p);   /* flat sprite */
int flps0600(const FLPSTriT *p);   /* textured triangle with flCTH */
int flpsAddQueue(void *packet);
unsigned flPS2ConvColor(unsigned argb, int mode);
float flPS2ConvScreenFX(float x);
float flPS2ConvScreenFY(float y);
float flPS2ConvScreenFZ(float z);
long long port_alpha_reg(unsigned op);   /* GS ALPHA for flSystemRenderOperation (-1: none) */
/* GS TEST + host Z buffer (host_draw.c): flSetRenderState 0x67 -> port_gs_send_test(flPs2ZOpe). */
extern unsigned port_gs_test;             /* last TEST value sent, 0 = none (no Z/alpha test) */
void port_gs_send_test(int zope);
float *port_zbuffer(void);                /* flWidth x flHeight, larger = nearer */
void port_zbuffer_clear(void);
/* Shared rasteriser: frame pixels, GS Z, STQ (st normalised), RGBA bytes with 0x80 = 1.0 (Gouraud). */
typedef struct { float x, y, z, q, s, t; unsigned char c[4]; } PortVtx;
void port_draw_triangle(const PortVtx v[3], const void *sampler);   /* sampler from port_bind_texture or NULL */
int port_bind_texture(unsigned cth, void *sampler);                  /* 0 if cth has no texture */
size_t port_sampler_size(void);
#endif
