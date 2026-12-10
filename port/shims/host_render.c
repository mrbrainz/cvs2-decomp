/* flib render state + frame (FLIB.md step 6), from asm/nonmatchings/flps2sendrenderstate and flps2vraminit.
 *
 * flSetRenderState/flGetRenderState keep the PS2 globals and bit layout (FLIB.md "Render state"); the
 * flPS2SendRenderState_* GS packets are dropped (the host renderer reads the globals). The frame is a host
 * RGBA buffer (flWidth x flHeight): flClear fills it, flFlip presents it through SDL2 (SDL_Renderer, a
 * streaming texture), paces to 60 Hz with sceGsSyncV, bumps flFrame, flips + flushes the TmpBuff and, like
 * the PS2, clears each frame to the clear colour, black by default (port_frame_clear). No window is opened without SDL,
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
        if (value) { memcpy(flMATRIX[s - 0x19], (const float *)value, 0x40); flMATRIXFLAG |= 1u << (s - 0x19); }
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
/* P234: 1 = the CPU frame buffer is made on first use instead of at flInitialize (PSP-1000 profile, where the GE
   draws and a 640x448 buffer costs 1,120 KB it never uses); 0 = at flInitialize, as before. Either way the buffer
   starts as flInitialize's fill(0) left it. */
int port_cpu_fb_lazy;
static int fb_fill_due;
uint32_t *port_framebuffer_raw(void) {
    if (!fb || fb_w != flWidth + 2 * port_wide || fb_h != flHeight) {
        free(fb);
        fb_w = flWidth + 2 * port_wide; fb_h = flHeight;
        fb = calloc((size_t)fb_w * (size_t)fb_h, 4);
        if (fb && fb_fill_due) {   /* flInitialize's fill(0), put off */
            size_t i, n = (size_t)fb_w * (size_t)fb_h;
            for (i = 0; i < n; i++) fb[i] = 0xFF000000u;
        }
        fb_fill_due = 0;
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
void port_gpu_flip(void);
/* P165: flClear queues one full-screen sprite (flClear_prim__213 0x380800, recomp RAM): RGBAQ alpha 0, Z 0, under
   TEST_1 0x3200F for mode 0 (alpha test NOTEQUAL 0 fails, AFAIL ZB_ONLY: Z only, colour kept) or 0x30003 for mode 1
   (test ALWAYS: colour and Z; ZBUF ZMSK not checked, UNVERIFIED). The host filled colour in mode 0, which wiped the
   2D layers drawn before it (the CRI logo at frames ~150-450). */
int flClear(int mode, unsigned argb) {
    port_frame_clear();
    if (port_gpu_active()) { port_gpu_clear(mode, argb); return 0; }   /* P60 */
    if (mode == 1) fill(argb);
    if (mode == 0 || mode == 1) port_zbuffer_clear();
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
/* P141: pixel height of the display the window is on (the main display before the window opens), 0 when SDL cannot
 * tell. The GS GPU backend's render scale fit rounds this up to whole multiples of 448 lines. */
int port_gfx_display_lines(void) {
#ifdef PORT_HAVE_SDL
    SDL_DisplayID d = win ? SDL_GetDisplayForWindow(win) : 0;
    const SDL_DisplayMode *m;
    if (!d && SDL_InitSubSystem(SDL_INIT_VIDEO)) d = SDL_GetPrimaryDisplay();
    m = d ? SDL_GetDesktopDisplayMode(d) : NULL;
    if (!m) return 0;
    return (int)(m->h * (m->pixel_density > 0 ? m->pixel_density : 1.0f) + 0.5f);
#else
    return 0;
#endif
}
/* port_gfx_fit_rect (P99 destination rectangle) lives in host_fit.c: the native host links it too (P205). */
static int env_is(const char *name, const char *value, int dflt) {
    const char *e = getenv(name);
    return e && *e ? !strcmp(e, value) : dflt;
}
static int vo_fs_now = -1, vo_win_w, vo_win_h;   /* fullscreen state and last windowed size (points), P99 */
/* Window state for saving the settings: windowed size in points (the last one while fullscreen) and fullscreen
 * flag. Returns 0 when no window was opened. */
int port_gfx_window_state(int *w, int *h, int *fullscreen) {
    if (vo_fs_now < 0 || vo_win_w <= 0) return 0;
    *w = vo_win_w; *h = vo_win_h; *fullscreen = vo_fs_now;
    return 1;
}
#ifdef PORT_HAVE_SDL
/* F11 or Cmd+Ctrl+F (macOS) toggles borderless fullscreen. Only key-down events are taken from the queue; quit and
 * close events stay for port_pad_quit_requested. Enter is Start, so Alt+Enter is not used. */
static void video_events(void) {
    SDL_Event ev[16];
    int n, i;
    while ((n = SDL_PeepEvents(ev, 16, SDL_GETEVENT, SDL_EVENT_KEY_DOWN, SDL_EVENT_KEY_DOWN)) > 0)
        for (i = 0; i < n; i++) {
            const SDL_KeyboardEvent *k = &ev[i].key;
            if (k->repeat) continue;
            if (k->key == SDLK_F11 || (k->key == SDLK_F && (k->mod & SDL_KMOD_GUI) && (k->mod & SDL_KMOD_CTRL))) {
                if (!SDL_SetWindowFullscreen(win, !vo_fs_now)) fprintf(stderr, "SDL fullscreen: %s\n", SDL_GetError());
                else { vo_fs_now = !vo_fs_now; SDL_SyncWindow(win); fprintf(stderr, "[video] fullscreen %s\n", vo_fs_now ? "on" : "off"); fflush(stderr); }
            }
        }
    if (!(SDL_GetWindowFlags(win) & SDL_WINDOW_FULLSCREEN)) {
        int w = 0, h = 0;
        if (SDL_GetWindowSize(win, &w, &h) && w > 0 && h > 0) { vo_win_w = w; vo_win_h = h; }
        vo_fs_now = 0;
    } else vo_fs_now = 1;   /* also the green button */
}
#endif
/* Present an arbitrary RGBA8 (bytes R,G,B,A) host frame, e.g. the recomp GS output (P42: own size, shown at 4:3).
 * P99 settings, read when the window opens (the player sets them from game.ini): PORT_WINDOW_SIZE=WxH (points),
 * PORT_FULLSCREEN=1 (borderless desktop fullscreen; F11 / Cmd+Ctrl+F toggle), PORT_ASPECT=4:3|stretch,
 * PORT_SCALE=fit|integer, PORT_FILTER=linear|nearest, PORT_HIDPI=1|0 (draw at the display's pixel density),
 * PORT_VSYNC=1|0. Default: 960x720 windowed, 4:3, fit, linear, HiDPI, vsync. */
#ifdef PORT_HAVE_SDL
static SDL_Texture *ftex;
static int ftex_w, ftex_h, aspect43 = 1, integer, linear = 1;
static void *ren_gpu;   /* SDL_GPUDevice the renderer was created on (P143), NULL for SDL's own */
/* Open the P99 window once; with gpu_device, (re)create the renderer on that SDL_GPUDevice so its textures can be
 * presented directly (P143). Returns 0 when there is no window. */
static int open_window(void *gpu_device) {
    if (!win) {
        int ww = 960, wh = 720, fs = env_is("PORT_FULLSCREEN", "1", 0);
        SDL_WindowFlags flags = SDL_WINDOW_RESIZABLE;
        const char *size = getenv("PORT_WINDOW_SIZE");
        SDL_SetHint(SDL_HINT_VIDEO_MAC_FULLSCREEN_SPACES, "0");   /* borderless fullscreen window, no Space */
        if (!SDL_InitSubSystem(SDL_INIT_VIDEO)) { fprintf(stderr, "SDL video: %s\n", SDL_GetError()); headless = 1; return 0; }
        if (size) {
            int sw = 0, sh = 0;
            if (sscanf(size, "%dx%d", &sw, &sh) == 2 && sw >= 320 && sh >= 240 && sw <= 7680 && sh <= 4320)
                ww = sw, wh = sh;
        }
        aspect43 = !env_is("PORT_ASPECT", "stretch", 0);
        integer = env_is("PORT_SCALE", "integer", 0);
        linear = !env_is("PORT_FILTER", "nearest", 0);
        if (!env_is("PORT_HIDPI", "0", 0)) flags |= SDL_WINDOW_HIGH_PIXEL_DENSITY;
        if (fs) flags |= SDL_WINDOW_FULLSCREEN;
        win = SDL_CreateWindow("Capcom vs. SNK 2", ww, wh, flags);
        ren = !win ? 0 : gpu_device ? SDL_CreateGPURenderer((SDL_GPUDevice *)gpu_device, win) : SDL_CreateRenderer(win, NULL);
        if (!ren) { fprintf(stderr, "SDL renderer: %s\n", SDL_GetError()); headless = 1; return 0; }
        ren_gpu = gpu_device;
        vo_win_w = ww; vo_win_h = wh; vo_fs_now = fs;
        set_vsync();
        SDL_SetRenderLogicalPresentation(ren, 0, 0, SDL_LOGICAL_PRESENTATION_DISABLED);
        fprintf(stderr, "[video] window %dx%d%s aspect=%s scale=%s filter=%s hidpi=%s density=%.2f\n", ww, wh,
                fs ? " fullscreen" : "", aspect43 ? "4:3" : "stretch", integer ? "integer" : "fit",
                linear ? "linear" : "nearest", (flags & SDL_WINDOW_HIGH_PIXEL_DENSITY) ? "on" : "off",
                (double)SDL_GetWindowPixelDensity(win));
        fflush(stderr);
    }
    if (gpu_device && ren_gpu != gpu_device) {   /* boot frames came through SDL's renderer: move to the GS GPU device */
        if (ftex) SDL_DestroyTexture(ftex);
        ftex = NULL;
        SDL_DestroyRenderer(ren);
        ren = SDL_CreateGPURenderer((SDL_GPUDevice *)gpu_device, win);
        if (!ren) { fprintf(stderr, "SDL GPU renderer: %s\n", SDL_GetError()); headless = 1; return 0; }
        ren_gpu = gpu_device;
        set_vsync();
        SDL_SetRenderLogicalPresentation(ren, 0, 0, SDL_LOGICAL_PRESENTATION_DISABLED);
        fprintf(stderr, "[video] presenting from the GS GPU device\n");
        fflush(stderr);
    }
    video_events();
    return 1;
}

static void present_texture(SDL_Texture *t, int w, int h) {
    int ow = 0, oh = 0, r[4];
    SDL_SetRenderDrawColor(ren, 0, 0, 0, 255);
    SDL_RenderClear(ren);
    if (!SDL_GetCurrentRenderOutputSize(ren, &ow, &oh)) ow = oh = 0;
    port_gfx_fit_rect(ow, oh, w, h, aspect43, integer, r);
    {
        SDL_FRect d = {(float)r[0], (float)r[1], (float)r[2], (float)r[3]};
        SDL_RenderTexture(ren, t, NULL, &d);
    }
    SDL_RenderPresent(ren);
    SDL_PumpEvents();
}
#endif

/* P143: present an SDL_GPUTexture (R8G8B8A8, made on gpu_device, e.g. the GS GPU backend's woven frame) with the P99
 * options, without a CPU copy: the window's renderer runs on the same device. */
void port_gfx_present_gpu(void *gpu_device, void *gpu_texture, int w, int h) {
#ifdef PORT_HAVE_SDL
    static SDL_Texture *gt;
    static void *gt_src;
    static int gt_w, gt_h;
    if (!gpu_device || !gpu_texture || w <= 0 || h <= 0 || is_headless() || !open_window(gpu_device)) return;
    if (!gt || gt_src != gpu_texture || gt_w != w || gt_h != h) {
        if (gt) SDL_DestroyTexture(gt);
        SDL_PropertiesID p = SDL_CreateProperties();
        SDL_SetNumberProperty(p, SDL_PROP_TEXTURE_CREATE_FORMAT_NUMBER, SDL_PIXELFORMAT_ABGR8888);
        SDL_SetNumberProperty(p, SDL_PROP_TEXTURE_CREATE_ACCESS_NUMBER, SDL_TEXTUREACCESS_STATIC);
        SDL_SetNumberProperty(p, SDL_PROP_TEXTURE_CREATE_WIDTH_NUMBER, w);
        SDL_SetNumberProperty(p, SDL_PROP_TEXTURE_CREATE_HEIGHT_NUMBER, h);
        SDL_SetPointerProperty(p, SDL_PROP_TEXTURE_CREATE_GPU_TEXTURE_POINTER, gpu_texture);
        gt = SDL_CreateTextureWithProperties(ren, p);
        SDL_DestroyProperties(p);
        if (!gt) { fprintf(stderr, "SDL GPU texture: %s\n", SDL_GetError()); return; }
        SDL_SetTextureBlendMode(gt, SDL_BLENDMODE_NONE);
        SDL_SetTextureScaleMode(gt, linear ? SDL_SCALEMODE_LINEAR : SDL_SCALEMODE_NEAREST);
        gt_src = gpu_texture; gt_w = w; gt_h = h;
    }
    present_texture(gt, w, h);
#else
    (void)gpu_device; (void)gpu_texture; (void)w; (void)h;
#endif
}

void port_gfx_present_frame(const uint32_t *px, int w, int h) {
#ifdef PORT_HAVE_SDL
    if (!px || w <= 0 || h <= 0 || is_headless() || !open_window(NULL)) return;
    if (!ftex || ftex_w != w || ftex_h != h) {
        if (ftex) SDL_DestroyTexture(ftex);
        ftex = SDL_CreateTexture(ren, SDL_PIXELFORMAT_ABGR8888, SDL_TEXTUREACCESS_STREAMING, w, h);
        if (ftex) SDL_SetTextureScaleMode(ftex, linear ? SDL_SCALEMODE_LINEAR : SDL_SCALEMODE_NEAREST);
        ftex_w = w; ftex_h = h;
    }
    if (!ftex) return;
    SDL_UpdateTexture(ftex, 0, px, w * 4);
    present_texture(ftex, w, h);
#else
    (void)px; (void)w; (void)h;
#endif
}
/* Frame clear. Each PS2 buffer swap clears the new frame to black and Z 0: flInitialize calls sceGsSetDefDBuffDc with
   clear = 1 (0x1352DC), which builds sceGsSetDefClear(rgba 0, z 0) packets that sceGsSwapDBuffDc sends (interrupt
   0x1358B4). A non-zero clear colour (state 0x14) is filled over it: flFlip (0x1358F0) sends that packet, then kicks the
   display list the frame built, so a colour set during a frame (bg_set in Main_Loop) lies under that same frame. The
   host draws at once: it clears before the frame's first draw (sprite(), port_draw_triangle_x, flClear), or at the flip
   if there was none. That can be in Main_Loop (memory-card messages, before begin_render); a clear colour set later in
   such a frame shows one frame late. */
static int clear_due;
void port_frame_clear(void) {
    if (!clear_due) return;
    clear_due = 0;
    if (port_gpu_active()) port_gpu_clear(1, flPS2GetClearColor());
    else { fill(flPS2GetClearColor()); port_zbuffer_clear(); }
}
/* Present, wait for vsync, swap TmpBuff (flPs2State+0x3D8) and flush it. */
int flFlip(int mode) {
    (void)mode;
    port_frame_clear();
    if (port_gpu_active()) port_gpu_flip();   /* P60: present (window) or read back */
    else { port_framebuffer(); port_gfx_present(); }
    sceGsSyncV(0);
    flFrame++;
    st_set(0x3D8, st_i(0x3D8) ^ 1);
    port_tmpbuff_select(st_i(0x3D8));
    flPS2SystemTmpBuffFlush();
    port_ctx2_flip_reset();   /* giftag_reset_tbl__94 0x3806F0, A+D 0x380720 */
    clear_due = 1;
    return 1;
}
/* PS2: resets flPs2State, IOP, GS, DMA, the 0x1700000 frame heap and TmpBuff. Host: heap, TmpBuff,
   frame buffer and render globals (flWidth/flHeight keep 640x448; flPs2State+0 is left to the caller). */
int flInitialize(void) {
    port_mem_init(0x1700000);
    /* P165: depth range 16777000.0f (0x4B7FFF28), stored by both branches of the asm (flps2vraminit/flInitialize.s;
       recomp RAM 0x45EDD0+0x30 at flip 600). flPS2ConvScreenFZ and the projection scale by it; left 0, every Z
       was 0 and the Z test could not order the 2D layers. */
    st_set(0x30, 0x4B7FFF28);
    /* P195: the GS drawing offset, 0x800 - width/2 and 0x800 - height/2 (flInitialize.s 0x1350D8/0x1350E4; the asm's
       height is 0x1C0 in frame mode). flTransSS culls a tile unless offset + coordinate is in 0..0xFFFF (host_ss.c
       draw_tile); left 0, every tile crossing the left or top edge vanished (a fighter at the left wall). */
    st_set(0x384, 0x800 - (flWidth >> 1));
    st_set(0x388, 0x800 - (flHeight >> 1));
    flPS2SystemTmpBuffInit();
    st_set(0x3D8, 0);
    port_tmpbuff_select(0);
    flSystemRenderState = flSystemRenderOperation = flMATRIXFLAG = 0;
    flFrame = flCTNum = 0;
    flPs2ZOpe = 0; port_gs_test = 0; port_zbuffer_clear();
    port_ctx2_ad_chain();   /* start value, UNVERIFIED */
    memset(flTexture, 0, sizeof flTexture);
    memset(flPalette, 0, sizeof flPalette);
    if (port_cpu_fb_lazy && !fb) fb_fill_due = 1;   /* P234: made, and filled, on first use */
    else { port_framebuffer(); fill(0); }
    return 1;
}
/* GS DISPLAY offset; the host shifts the presented image by (x, y) frame pixels. */
void flPS2SetDispalyXY(int x, int y) { disp_x = x; disp_y = y; }
void port_display_offset(int *x, int *y) { *x = disp_x; *y = disp_y; }
