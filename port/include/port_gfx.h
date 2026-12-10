#ifndef PORT_GFX_H
#define PORT_GFX_H
/* flib render frame/state + texture handles (FLIB.md step 6). Layouts keep the PS2 offsets
   (asm/nonmatchings/flcreatetexturehandle, flcreatetexturefrommemory, flps2sendrenderstate, flps2vraminit). */
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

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
void port_frame_clear(void);   /* host_render.c: the buffer swap's clear, before a frame's first draw */
int flEndRender(void);
int flClear(int mode, unsigned argb);
int flFlip(int mode);
int flInitialize(void);
void flPS2SetDispalyXY(int x, int y);

/* P145 16:9 (host_wide.c, desktop module with the GPU path only): the frame is port_wide pixels wider than flWidth on each
   side. Elsewhere constant 0. */
#if defined(__wasm__)
extern int port_wide;
void port_wide_begin_frame(void);                   /* after the host's begin_frame: takes over its width */
#else
enum { port_wide };
#endif
/* host frame buffer: flWidth (+ 2 port_wide) x flHeight RGBA8888 (R in the low byte), presented by flFlip */
uint32_t *port_framebuffer(void);
void port_display_offset(int *x, int *y);
void port_gfx_set_headless(int on);   /* no window (tests / PORT_HEADLESS=1) */
void port_gfx_present(void);          /* present current port_framebuffer to host window */
void port_gfx_present_frame(const uint32_t *px, int w, int h); /* present an RGBA8 frame scaled to 4:3 (P42) */
void port_gfx_present_gpu(void *gpu_device, void *gpu_texture, int w, int h); /* P143: present an SDL_GPUTexture made on gpu_device, no CPU copy */
/* P99: destination rect {x, y, w, h} of a fw x fh frame in an out_w x out_h output (4:3 pillarbox/letterbox or
   stretch, fit or integer scale); window state for saving settings (0 without a window). */
void port_gfx_fit_rect(int out_w, int out_h, int fw, int fh, int aspect43, int integer, int r[4]);
int port_gfx_window_state(int *w, int *h, int *fullscreen);
int port_gfx_display_lines(void);   /* P141: pixel lines of the display the window is on (main display before), 0 = unknown */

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
extern int port_cpu_fb_lazy;   /* P234: CPU frame and Z buffers made on first use (host_render.c) */
/* Shared rasteriser: frame pixels, GS Z, STQ (st normalised), RGBA bytes with 0x80 = 1.0 (Gouraud). */
typedef struct { float x, y, z, q, s, t; unsigned char c[4]; } PortVtx;
void port_draw_triangle(const PortVtx v[3], const void *sampler);   /* sampler from port_bind_texture or NULL */
/* GS context-2 registers for a CTXT=1 PRIM (ALPHA_2 as port_alpha_reg, TEST_2 as port_gs_test). */
typedef struct { long long alpha; unsigned test; } PortGsCtx;
/* + PRIM FGE fog (fog[3] = XYZF2 F per vertex, 255 = none; NULL = FGE off) and an optional context-2 override. */
/* Current context-2 state (FLIB "Context 2 is order-dependent"). port_ctx2_ad_chain = the A+D triple every context-2
   chain writes (ALPHA_2 0x80_00000029, TEST_2 0x5000F, TEX1_2 0x60); port_ctx2_flip_reset = flFlip's reset table
   (A+D 0x380720: TEST_2 0x7000F only). Chains without DIRECT (toon 0x3771F0) draw with whatever is current. */
extern PortGsCtx port_ctx2;
extern unsigned long long port_ctx2_tex1;
void port_ctx2_ad_chain(void);
void port_ctx2_flip_reset(void);
void port_draw_triangle_x(const PortVtx v[3], const void *sampler, const unsigned char *fog, const PortGsCtx *ctx);
int port_bind_texture(unsigned cth, void *sampler);                  /* 0 if cth has no texture */
size_t port_sampler_size(void);

/* Clay (model) pipeline (host_clay.c). FLMLClay = the 0x24-byte MLCLAY built by ConvertModelMeshAMO_NormalModel/2
   (host: native pointers). Vertex 0x24: f32 pos[3], f32 normal[3], u32 0xAARRGGBB colour (+0x18), f32 st[2]
   (+0x1C, kind 0x35 only). Strip stream: see clay_size in host_clay.c. */
typedef struct {
    uint32_t type;      /* +00 0x21000 (0x1000 index lists), | 0x400000 per-strip material, 0x100000 weights */
    int32_t  nprim;     /* +04 strips */
    void    *prims;     /* +08 u16 stream */
    uint32_t kind;      /* +0C 0x35 textured (st), 0x25 untextured */
    void    *verts;     /* +10 */
    int32_t  nvert;     /* +14 */
    int32_t  vbytes;    /* +18 */
    int32_t  pbytes;    /* +1C */
    int16_t  nmatlist;  /* +20 plAMOGetMaterialListNum */
} FLMLClay;
#define FL_CLAY_KIND_ST 0x35
#define FL_CLAY_MAX 0x400
/* flPS2Clay entry (0x170 on the PS2; PS2 offsets in the comments). */
typedef struct {
    uint32_t flags;     /* +00 create flags: 2 materials built once, 4 never re-created (host copies the MLCLAY for every value) */
    uint32_t type;      /* +04 MLCLAY type (0 = free) */
    uint32_t kind;      /* +08 MLCLAY kind */
    uint32_t state;     /* +0C flSystemRenderState at create / last execute */
    int32_t  size;      /* +10 */
    int32_t  mem;       /* +14 MLCLAY copy handle */
    int32_t  nmat;      /* +28 */
    int32_t  ntex;      /* +2C */
    int32_t  ntri;      /* +30 */
    int32_t  nidx;      /* +34 */
    int32_t  nmatchg;   /* +38 */
    int32_t  shader;    /* +3C shader id (host: 0) */
    unsigned char mat[32];        /* +50 material ids (flMATERIAL slots) */
    unsigned mtex[32];            /* +70 texture handle per material */
    unsigned tex[32];             /* +F0 distinct textures for flReloadTexture */
    FLMLClay ml;                  /* host: MLCLAY with pointers into the copy */
    unsigned char mats[32][0x4C]; /* host: material snapshot (PS2: packets at +0x20) */
} FLClay;
extern unsigned char flMATERIAL[32][0x4C];
unsigned flCreateClayHandle(const FLMLClay *ml, unsigned flags);
int flExecuteClay(unsigned h);
int flReleaseClayHandle(unsigned h);
int flCompactClay(void);
FLClay *port_clay(unsigned h);

#ifdef __cplusplus
}
#endif

#endif
