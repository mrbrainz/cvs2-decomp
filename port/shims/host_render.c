/* flib render state + frame (FLIB.md step 6), from asm/nonmatchings/flps2sendrenderstate and flps2vraminit.
 *
 * flSetRenderState/flGetRenderState keep the PS2 globals and bit layout (FLIB.md "Render state"); the
 * flPS2SendRenderState_* GS packets are dropped (the host renderer reads the globals). The frame is a host
 * RGBA buffer (flWidth x flHeight): flClear fills it, flFlip presents it through SDL2 (SDL_Renderer, a
 * streaming texture), paces to 60 Hz with sceGsSyncV, bumps flFrame, flips + flushes the TmpBuff and, like
 * the PS2, clears the next frame to the clear colour when it is non-zero. No window is opened without SDL,
 * with PORT_HEADLESS=1, or after port_gfx_set_headless(1). 2D primitives are drawn by host_draw.c; models come with step 7. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port_gfx.h"
#include "port_host.h"
#ifdef PORT_HAVE_SDL
#include <SDL3/SDL.h>
#endif

typedef float FMATRIX[4][4];
extern FMATRIX flMATRIX[35], flPS2VIEWPROJ, flACRVIEWPROJ, flACRVIEWPORT;
extern unsigned char flPs2State[0x420];
void flmatMul(FMATRIX d, FMATRIX a, FMATRIX b);
void flmatrMakeViewport(int idx, int x, int y, int w, int h, float n, float f);
void flvecNormalize(float *v);
void flPS2SystemTmpBuffInit(void);
void flPS2SystemTmpBuffFlush(void);
int sceGsSyncV(int mode);

/* Globals at 0x3F1F00.. on the PS2 (flWidth/flHeight live in host_math.c). */
int flFrame;
unsigned flSystemRenderState, flSystemRenderOperation, flMATRIXFLAG;
unsigned flTextureStage[2];
int flCTH, flAlphaRefValue, flPs2ZOpe;
unsigned flFadeColor, flAmbient, flFogColor;
float flFogStart, flFogEnd;
unsigned char flMATERIAL[32][0x4C]; /* states 0x39..0x58, 19 words each */
unsigned char flLIGHT[3][0x5C];     /* states 0x59..0x5B, 23 words; +0x34 direction (normalised on set) */
static unsigned vram_slots[2];      /* states 6/7: flVramNum/flVramList on the PS2 (aliased by the asm) */

static int st_i(int off) { int v; memcpy(&v, flPs2State + off, 4); return v; }
static void st_set(int off, int v) { memcpy(flPs2State + off, &v, 4); }

void flPS2SetClearColor(unsigned argb) { st_set(0x380, (int)argb); }
unsigned flPS2GetClearColor(void) { return (unsigned)st_i(0x380); }

static unsigned *stage_slot(int s) { return s < 6 ? &flTextureStage[s - 4] : &vram_slots[s - 6]; }

int flSetRenderState(int s, uintptr_t value) {
    unsigned v = (unsigned)value;
    if (s >= 0x19 && s < 0x39) {                 /* world matrices: copy + flag bit, NULL clears the bit */
        if (value) { memcpy(flMATRIX[s - 0x19], (void *)value, 0x40); flMATRIXFLAG |= 1u << (s - 0x19); }
        else flMATRIXFLAG &= ~(1u << (s - 0x19));
        return 1;
    }
    if (s >= 0x39 && s < 0x59) { memcpy(flMATERIAL[s - 0x39], (void *)value, 0x4C); return 1; }
    if (s >= 0x59 && s < 0x5C) {
        memcpy(flLIGHT[s - 0x59], (void *)value, 0x5C);
        flvecNormalize((float *)(flLIGHT[s - 0x59] + 0x34));
        return 1;
    }
    switch (s) {
    case 1:                                       /* bits 0x380: 1 -> 0x100, 2 -> 0x80 */
        flSystemRenderState &= ~0x380u;
        if (v == 1) flSystemRenderState |= 0x100; else if (v == 2) flSystemRenderState |= 0x80;
        break;
    case 2:                                       /* bits 0xC: 1 -> 4, 2 -> 8 */
        flSystemRenderState &= ~0xCu;
        if (v == 1) flSystemRenderState |= 4; else if (v == 2) flSystemRenderState |= 8;
        break;
    case 4: flCTH = (int)v; /* fall through */
    case 5: case 6: case 7: *stage_slot(s) = v; break;
    case 0xC: flSystemRenderState &= ~0x40u; if (v == 1) flSystemRenderState |= 0x40; break;
    case 0xD: flSystemRenderOperation = (flSystemRenderOperation & ~0xC00u) | v; break;
    case 0xE: flAmbient = v; break;
    case 0xF: flFogColor = v; break;
    case 0x10: memcpy(&flFogStart, &v, 4); break;
    case 0x11: memcpy(&flFogEnd, &v, 4); break;
    case 0x12: flSystemRenderState &= ~0x18000u; if (v) flSystemRenderState |= 0x8000; break;
    case 0x14: flPS2SetClearColor(v); break;
    case 0x15: flSystemRenderState &= ~3u; if (v == 2) flSystemRenderState |= 2; break;
    case 0x16: memcpy(flMATRIX[33], (void *)value, 0x40); flMATRIXFLAG = ~0u; break;
    case 0x17:
        memcpy(flMATRIX[32], (void *)value, 0x40);
        flMATRIXFLAG = ~0u;
        flmatMul(flPS2VIEWPROJ, flMATRIX[32], flMATRIX[34]);
        flmatMul(flACRVIEWPROJ, flMATRIX[32], flACRVIEWPORT);
        break;
    case 0x18: {                                  /* {x, y, w, h, float near, float far} */
        const int *p = (const int *)value;
        float n, f;
        memcpy(&n, p + 4, 4); memcpy(&f, p + 5, 4);
        flmatrMakeViewport(0x22, p[0], p[1], p[2], p[3], n, f);
        flMATRIXFLAG = ~0u;
        break;
    }
    case 0x5C: flSystemRenderState = (flSystemRenderState & 0xFFFFFFu) | v; break;
    case 0x5D: flSystemRenderOperation = (flSystemRenderOperation & ~0xFFu) | v; break;
    case 0x5F: flAlphaRefValue = (int)v; break;
    case 0x60: flSystemRenderState &= ~0x4000u; if (v) flSystemRenderState |= 0x4000; break;
    case 0x61: flSystemRenderOperation &= ~0x10000u; if (v == 0x10000) flSystemRenderOperation |= 0x10000; break;
    case 0x62: flSystemRenderOperation &= ~0x60000u; if (v == 0x20000) flSystemRenderOperation |= 0x20000; break;
    case 0x64: flSystemRenderState &= ~0x20000u; if (v) flSystemRenderState |= 0x20000; break;
    case 0x65: flFadeColor = v; break;
    case 0x67: /* 0,1,3,7: GS TEST, sent only on change */
        if (v < 8 && ((0x8Bu >> v) & 1) && (int)v != flPs2ZOpe) { flPs2ZOpe = (int)v; port_gs_send_test((int)v); }
        break;
    }
    return 1;
}

uintptr_t flGetRenderState(int s) {
    unsigned r;
    if (s < 0 || s >= 0x5C) return 0;
    if (s >= 0x19 && s < 0x39) return (uintptr_t)flMATRIX[s - 0x19];
    if (s >= 0x39 && s < 0x59) return (uintptr_t)flMATERIAL[s - 0x39];
    switch (s) {
    case 1: r = flSystemRenderState & 0x380; return r == 0x80 ? 2 : r == 0x100 ? 1 : 0;
    case 4: case 5: case 6: case 7: return *stage_slot(s);
    case 0x14: return flPS2GetClearColor();
    case 0x15: r = flSystemRenderState & 3; return r == 0 ? 1 : r;
    case 0x16: return (uintptr_t)flMATRIX[33];
    case 0x17: return (uintptr_t)flMATRIX[32];
    case 0x18: return (uintptr_t)flACRVIEWPORT;
    }
    return 0;
}

int flBeginRender(void) { st_set(0x3D4, 1); return 1; }
int flEndRender(void) { st_set(0x3D4, 2); return 1; }

/* ---- frame buffer + window ---- */
static uint32_t *fb;
static int fb_w, fb_h, headless = -1, disp_x, disp_y;
#ifdef PORT_HAVE_SDL
static SDL_Window *win;
static SDL_Renderer *ren;
static SDL_Texture *tex;
#endif

void port_gfx_set_headless(int on) { headless = on; }
static int is_headless(void) {
    if (headless < 0) { const char *e = getenv("PORT_HEADLESS"); headless = e && *e && *e != '0'; }
    return headless;
}
void port_gpu_sync(void);
int port_gpu_active(void);
uint32_t *port_framebuffer_raw(void);
/* P60: with the GPU path in readback mode, asking for the frame buffer finishes the GPU work and reads it back, so
   CPU code (tests, plDrawPixel) sees every draw; the GPU front end uses port_framebuffer_raw(). */
uint32_t *port_framebuffer(void) {
    uint32_t *p = port_framebuffer_raw();
    if (port_gpu_active()) port_gpu_sync();
    return p;
}
uint32_t *port_framebuffer_raw(void) {
    if (!fb || fb_w != flWidth || fb_h != flHeight) {
        free(fb);
        fb_w = flWidth; fb_h = flHeight;
        fb = calloc((size_t)fb_w * (size_t)fb_h, 4);
    }
    return fb;
}
static uint32_t argb_to_host(unsigned c) {        /* GS RGBAQ from 0xAARRGGBB; host bytes R,G,B,A */
    return ((c >> 16) & 0xFF) | (c & 0xFF00) | (c & 0xFF) << 16 | 0xFF000000u;
}
static void fill(unsigned argb) {
    uint32_t *p = port_framebuffer(), c = argb_to_host(argb);
    size_t i, n = (size_t)fb_w * (size_t)fb_h;
    for (i = 0; i < n; i++) p[i] = c;
}
/* mode 0: colour + Z, 1: colour only (GS TEST 0x3200F / 0x30003); other modes do nothing. Returns 0. */
void port_gpu_clear(int mode, unsigned argb);
void port_gpu_flip(unsigned clear_argb);
int flClear(int mode, unsigned argb) {
    if (port_gpu_active()) { port_gpu_clear(mode, argb); return 0; }   /* P60 */
    if (mode == 0 || mode == 1) fill(argb);
    if (mode == 0) port_zbuffer_clear();
    return 0;
}
static void present(void) {
#ifdef PORT_HAVE_SDL
    if (is_headless()) return;
    if (!win) {
        if (!SDL_InitSubSystem(SDL_INIT_VIDEO)) { fprintf(stderr, "SDL video: %s\n", SDL_GetError()); headless = 1; return; }
        win = SDL_CreateWindow("Capcom vs. SNK 2", fb_w * 2, fb_h * 2, SDL_WINDOW_RESIZABLE);
        ren = win ? SDL_CreateRenderer(win, NULL) : 0;
        if (!ren) { fprintf(stderr, "SDL renderer: %s\n", SDL_GetError()); headless = 1; return; }
        SDL_SetRenderLogicalPresentation(ren, fb_w, fb_h, SDL_LOGICAL_PRESENTATION_LETTERBOX);
    }
    if (!tex) tex = SDL_CreateTexture(ren, SDL_PIXELFORMAT_ABGR8888, SDL_TEXTUREACCESS_STREAMING, fb_w, fb_h);
    SDL_UpdateTexture(tex, 0, fb, fb_w * 4);
    SDL_RenderClear(ren);
    {
        SDL_FRect d = {(float)disp_x, (float)disp_y, (float)fb_w, (float)fb_h};
        SDL_RenderTexture(ren, tex, NULL, &d);
    }
    SDL_RenderPresent(ren);
    SDL_PumpEvents();
#endif
}
void port_gfx_present(void) {
    present();
}
/* P94: present with host vsync unless PORT_VSYNC=0. */
#ifdef PORT_HAVE_SDL
static void set_vsync(void) {
    const char *v = getenv("PORT_VSYNC");
    if (ren && !SDL_SetRenderVSync(ren, v && *v == '0' ? 0 : 1)) fprintf(stderr, "SDL vsync: %s\n", SDL_GetError());
}
#endif
/* P94: refresh rate of the display the window is on, 0 with no window (headless) or when SDL cannot tell. */
double port_gfx_refresh_hz(void) {
#ifdef PORT_HAVE_SDL
    const SDL_DisplayMode *m;
    if (!win) return 0;
    m = SDL_GetCurrentDisplayMode(SDL_GetDisplayForWindow(win));
    if (!m) return 0;
    if (m->refresh_rate_numerator > 0 && m->refresh_rate_denominator > 0)
        return (double)m->refresh_rate_numerator / m->refresh_rate_denominator;
    return m->refresh_rate;
#else
    return 0;
#endif
}
/* Present an arbitrary RGBA8 (bytes R,G,B,A) host frame, e.g. the recomp GS output, scaled to 4:3.
 * The PS2 games here run 640x224 field modes that a TV stretches to 4:3 (P42), so the window logical size
 * is 640x480 whatever the frame height is, and the frame texture has its own size (no port_framebuffer). */
void port_gfx_present_frame(const uint32_t *px, int w, int h) {
#ifdef PORT_HAVE_SDL
    static SDL_Texture *ftex;
    static int ftex_w, ftex_h;
    if (!px || w <= 0 || h <= 0 || is_headless()) return;
    if (!win) {
        if (!SDL_InitSubSystem(SDL_INIT_VIDEO)) { fprintf(stderr, "SDL video: %s\n", SDL_GetError()); headless = 1; return; }
        int ww = 960, wh = 720;
        const char *size = getenv("PORT_WINDOW_SIZE");
        if (size) {
            int sw = 0, sh = 0;
            if (sscanf(size, "%dx%d", &sw, &sh) == 2 && sw >= 320 && sh >= 240 && sw <= 7680 && sh <= 4320)
                ww = sw, wh = sh;
        }
        win = SDL_CreateWindow("Capcom vs. SNK 2", ww, wh, SDL_WINDOW_RESIZABLE);
        ren = win ? SDL_CreateRenderer(win, NULL) : 0;
        if (!ren) { fprintf(stderr, "SDL renderer: %s\n", SDL_GetError()); headless = 1; return; }
        set_vsync();
    }
    SDL_SetRenderLogicalPresentation(ren, 640, 480, SDL_LOGICAL_PRESENTATION_STRETCH);
    if (!ftex || ftex_w != w || ftex_h != h) {
        if (ftex) SDL_DestroyTexture(ftex);
        ftex = SDL_CreateTexture(ren, SDL_PIXELFORMAT_ABGR8888, SDL_TEXTUREACCESS_STREAMING, w, h);
        if (ftex) SDL_SetTextureScaleMode(ftex, SDL_SCALEMODE_LINEAR);  /* bilinear when stretching the frame to the window */
        ftex_w = w; ftex_h = h;
    }
    if (!ftex) return;
    SDL_UpdateTexture(ftex, 0, px, w * 4);
    SDL_RenderClear(ren);
    SDL_RenderTexture(ren, ftex, NULL, NULL);  /* null dst: whole 640x480 logical area, i.e. stretched to 4:3 */
    SDL_RenderPresent(ren);
    SDL_PumpEvents();
#else
    (void)px; (void)w; (void)h;
#endif
}
/* Present, wait for vsync, swap TmpBuff (flPs2State+0x3D8) and flush it, clear the next frame. */
int flFlip(int mode) {
    (void)mode;
    if (port_gpu_active()) port_gpu_flip(flPS2GetClearColor());   /* P60: present (window) or read back */
    else { port_framebuffer(); port_gfx_present(); }
    sceGsSyncV(0);
    flFrame++;
    st_set(0x3D8, st_i(0x3D8) ^ 1);
    port_tmpbuff_select(st_i(0x3D8));
    flPS2SystemTmpBuffFlush();
    port_ctx2_flip_reset();   /* giftag_reset_tbl__94 0x3806F0, A+D 0x380720 */
    if (flPS2GetClearColor() && !port_gpu_active()) { fill(flPS2GetClearColor()); port_zbuffer_clear(); }   /* Z: UNVERIFIED */
    return 1;
}
/* PS2: resets flPs2State, IOP, GS, DMA, the 0x1700000 frame heap and TmpBuff. Host: heap, TmpBuff,
   frame buffer and render globals (flWidth/flHeight keep 640x448; flPs2State+0 is left to the caller). */
int flInitialize(void) {
    port_mem_init(0x1700000);
    flPS2SystemTmpBuffInit();
    st_set(0x3D8, 0);
    port_tmpbuff_select(0);
    flSystemRenderState = flSystemRenderOperation = flMATRIXFLAG = 0;
    flFrame = flCTNum = 0;
    flPs2ZOpe = 0; port_gs_test = 0; port_zbuffer_clear();
    port_ctx2_ad_chain();   /* start value, UNVERIFIED */
    memset(flTexture, 0, sizeof flTexture);
    memset(flPalette, 0, sizeof flPalette);
    port_framebuffer();
    fill(0);
    return 1;
}
/* GS DISPLAY offset; the host shifts the presented image by (x, y) frame pixels. */
void flPS2SetDispalyXY(int x, int y) { disp_x = x; disp_y = y; }
void port_display_offset(int *x, int *y) { *x = disp_x; *y = disp_y; }
