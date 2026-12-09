/* SDL3 GPU backend for the renderer HAL (P23): Metal on macOS, Vulkan (SPIR-V) on Linux, Direct3D 11
 * (host_gpu_d3d11.c, under the same calls) on Windows with Vulkan as the second choice.
 *
 * GS maths in the shaders (port_hal_shaders.h): MODULATE/DECAL/HIGHLIGHT(2) on 0..255 values with the GS >> 7,
 * alpha test with AREF/AFAIL. Blending is fixed function: out = (A - B) * C + D is split into a factor on the
 * source colour and one on the destination colour (each 0, 1, C, 1 - C or -C, a negative factor picks a
 * subtract op). Alpha is stored in the target as a / 128 (0x80 -> 1.0), so C = As or Ad is SRC/DST_ALPHA
 * and C = FIX is the blend constant FIX / 128. Readback converts alpha back to the GS range.
 */
#include "port_hal.h"
#include "port_gfx.h"

#ifdef PORT_HAVE_SDL3_GPU
#include <SDL3/SDL.h>
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "host_gpu_d3d11.h"
#include "port_hal_shaders.h"
#ifdef _WIN32
#include "port_hal_dxbc.h"
#endif
#include "port_hal_rtz.h"
#include <stddef.h>

#define MAX_TEX 4096
#define MAX_PIPE 64
#define VBUF_BYTES (32u << 20)

/* sx, sy: per-sprite STQ values for the exact texel path (shader snap 2): unclipped x0, span, u0f, du (and y);
 * for GS triangles (snap 3) the setup from port_rtz_tri_setup. ta/tb/tq: per-vertex s, t, q (FST: raw u, v in 1/16
 * texels) with fog in w; c0..c2: vertex colours (0..255); zz: vertex z. All flat. */
typedef struct GpuVtx { float x, y, z, u, v, q; uint8_t rgba[4]; uint8_t fog[4]; float sx[4], sy[4];
                        float ta[4], tb[4], tq[4], c0[4], c1[4], c2[4], zz[4]; } GpuVtx;
typedef struct FragUni { int32_t has_tex, tfx, tcc, atst, aref, afail, persp, snap; float tex_w, tex_h, linear, cbias; float fogc[4];
                         int32_t zero; float inv_scale, p2, p3; int32_t wu, wv, umin, umax, vmin, vmax, wp0, wp1;
                         int32_t xblend, xa, xb, xc, xd, xfix, xp0, xp1; } FragUni;
typedef struct VertUni { float inv_w, inv_h, pad0, pad1; } VertUni;
typedef struct PipeKey { uint8_t src, dst, op, mask, ztst, zwrite, valid, xblend; } PipeKey;

static SDL_GPUDevice *dev;
static SDL_Window *win;
static SDL_Renderer *cpu_ren;   /* P103: presents CPU frames when there is no device (port_hal_sdl3_cpu_window) */
static SDL_Texture *cpu_tex;
static SDL_GPUTexture *rt, *rtc, *depth, *dummy;
static unsigned long xruns;   /* P171: target copies (render-pass breaks; P197: one per level), PORT_HAL_XBLEND_STATS */
static SDL_GPUSampler *samp[2][2][2];   /* [linear][clamp_u][clamp_v] */
static SDL_GPUShader *vs, *fs;
static SDL_GPUBuffer *vbuf;
static SDL_GPUTransferBuffer *vup, *rdback;
static SDL_GPUGraphicsPipeline *pipes[MAX_PIPE];
static PipeKey keys[MAX_PIPE];
static int npipes;
static bool s_depth_valid;
/* alpha: P197 texel alpha bytes seen (bit 0: 0, bit 1: 0x80, bit 2: any other value) */
/* hi: P199 Scale2x copies (k = 2, 4) made when a draw asks; px: the texels, kept only while a SCALE filter is set */
/* pk: P198 the texture at its pack's scale, made when a draw asks (pctx, pops: port_hal_sdl3_hires); pused: its last frame */
static struct { SDL_GPUTexture *t, *hi[2], *pk; uint32_t *px; void *pctx; const PortHalHires *pops; uint32_t pused; int w, h; uint8_t alpha; } tex[MAX_TEX];
static size_t pk_bytes;         /* P198: held by tex[].pk */
static uint32_t pk_frame;
static Uint64 pk_spent;         /* P198: time this frame's pack textures took */
#define PK_MAX ((size_t)1024 << 20)
#define PK_BUDGET_NS 5000000ull
static int tfilter[2];          /* P199: PORT_TF_* of 2D and 3D draws (port_hal_sdl3_set_video) */
static int rb_virtual;          /* P199: the VIDEO scale is in force, readback stays at the virtual size */
static SDL_GPUTexture *rbt;     /* the target shrunk to the virtual size, for that readback */
static int vw, vh, tw_, th_;
static float scale = 1.0f, scale_y = 1.0f;
static int fast_math;   /* P143: above 1x the shader's RTZ helpers use plain float maths (CVS2_GS_EXACT=1 keeps them exact) */
static bool headless;
static SDL_GPUCommandBuffer *cmd;
static SDL_GPURenderPass *pass;
static GpuVtx *vmap;
static uint32_t vused;   /* vertices written this frame */
static SDL_GPUBufferRegion pending[1];
/* P143 field weave state (port_hal_sdl3_weave) */
static SDL_GPUTexture *fieldtex[2], *wout, *store[4];
static int field_ok[2], fpw, fph, store_ok[4];
static SDL_GPUShader *wvs, *wfs;
static SDL_GPUGraphicsPipeline *wpipe;
static SDL_GPUSampler *wsamp;

static const char *drv_name(void) { return dev ? SDL_GetGPUDeviceDriver(dev) : "none"; }

static SDL_GPUShader *mk_shader(SDL_GPUShaderStage stage, int samplers, int uniforms) {
    SDL_GPUShaderFormat fmts = SDL_GetGPUShaderFormats(dev);
    SDL_GPUShaderCreateInfo ci = {0};
    ci.stage = stage;
    ci.num_samplers = (Uint32)samplers;
    ci.num_uniform_buffers = (Uint32)uniforms;
    if (fmts & SDL_GPU_SHADERFORMAT_MSL) {
        ci.format = SDL_GPU_SHADERFORMAT_MSL;
        ci.code = (const Uint8 *)port_hal_msl;
        ci.code_size = strlen(port_hal_msl);
        ci.entrypoint = stage == SDL_GPU_SHADERSTAGE_VERTEX ? "hal_vs" : "hal_fs";
#ifdef _WIN32
    } else if (fmts & SDL_GPU_SHADERFORMAT_DXBC) {
        ci.format = SDL_GPU_SHADERFORMAT_DXBC;
        ci.code = (const Uint8 *)(stage == SDL_GPU_SHADERSTAGE_VERTEX ? port_hal_vs_dxbc : port_hal_fs_dxbc);
        ci.code_size = stage == SDL_GPU_SHADERSTAGE_VERTEX ? sizeof port_hal_vs_dxbc : sizeof port_hal_fs_dxbc;
        ci.entrypoint = "main";
#endif
    } else if (fmts & SDL_GPU_SHADERFORMAT_SPIRV) {
#ifndef __APPLE__
        ci.format = SDL_GPU_SHADERFORMAT_SPIRV;
        ci.code = (const Uint8 *)(stage == SDL_GPU_SHADERSTAGE_VERTEX ? port_hal_vs_spv : port_hal_fs_spv);
        ci.code_size = stage == SDL_GPU_SHADERSTAGE_VERTEX ? sizeof port_hal_vs_spv : sizeof port_hal_fs_spv;
        ci.entrypoint = "main";
#else
        fprintf(stderr, "[hal-sdl3] SPIR-V shaders not built in\n");
        return NULL;
#endif
    } else {
        fprintf(stderr, "[hal-sdl3] no supported shader format (0x%x)\n", (unsigned)fmts);
        return NULL;
    }
    SDL_GPUShader *s = SDL_CreateGPUShader(dev, &ci);
    if (!s) fprintf(stderr, "[hal-sdl3] shader: %s\n", SDL_GetError());
    return s;
}

/* P205: the window and how the frame is presented (the recomp's P99 options), read from the environment when the
 * window opens; the native player sets them from game.ini (tools/wasm_host_player.c). PORT_WINDOW_SIZE=WxH (points,
 * default 960x720), PORT_FULLSCREEN=1 (borderless desktop fullscreen, no macOS Space; F11 / Cmd+Ctrl+F toggle it,
 * port_hal_sdl3_key), PORT_ASPECT=4:3|stretch, PORT_SCALE=fit|integer (whole multiples of the 448 lines, else fit),
 * PORT_FILTER=linear|nearest (the scale-up), PORT_VSYNC=1|0 (swapchain present mode; the game paces itself either
 * way), PORT_HIDPI=1|0 (draw at the display's pixel density). Presentation only: the render target, its readback
 * and the state trace come before it. */
static int vo_aspect43 = 1, vo_integer, vo_linear = 1, vo_fs, vo_win_w, vo_win_h;
static int env_is(const char *name, const char *value, int dflt) {
    const char *e = getenv(name);
    return e && *e ? !strcmp(e, value) : dflt;
}
static bool open_window(const char *title) {
    int ww = 960, wh = 720, vsync = !env_is("PORT_VSYNC", "0", 0);
    SDL_WindowFlags flags = SDL_WINDOW_RESIZABLE;
    const char *size = getenv("PORT_WINDOW_SIZE");
    if (size && *size) {
        int sw = 0, sh = 0;
        if (sscanf(size, "%dx%d", &sw, &sh) == 2 && sw >= 320 && sh >= 240 && sw <= 7680 && sh <= 4320) ww = sw, wh = sh;
        else fprintf(stderr, "[video] ignoring PORT_WINDOW_SIZE=%s (WxH, 320x240 to 7680x4320)\n", size);
    }
    vo_fs = env_is("PORT_FULLSCREEN", "1", 0);
    vo_aspect43 = !env_is("PORT_ASPECT", "stretch", 0);
    vo_integer = env_is("PORT_SCALE", "integer", 0);
    vo_linear = !env_is("PORT_FILTER", "nearest", 0);
    if (!env_is("PORT_HIDPI", "0", 0)) flags |= SDL_WINDOW_HIGH_PIXEL_DENSITY;
    SDL_SetHint(SDL_HINT_VIDEO_MAC_FULLSCREEN_SPACES, "0");   /* borderless fullscreen window, no Space */
    win = SDL_CreateWindow(title, ww, wh, flags);
    if (!win || (dev ? !SDL_ClaimWindowForGPUDevice(dev, win) : !(cpu_ren = SDL_CreateRenderer(win, NULL)))) { fprintf(stderr, "[hal-sdl3] window: %s\n", SDL_GetError()); return false; }
    vo_win_w = ww; vo_win_h = wh;
    /* As F11 does, from the windowed size: created with SDL_WINDOW_FULLSCREEN, macOS showed a screen-wide window for the
       first 20 frames (SDL 3.4.20), which was saved as the windowed size and came back on leaving fullscreen. */
    /* Only once the window has the keyboard: going fullscreen while macOS is still activating the game gave the
       keyboard back to the app used before, and no key worked until a click. The window is invisible meanwhile. */
    if (vo_fs) {
        Uint64 until = SDL_GetTicks() + 1500;
        SDL_SetWindowOpacity(win, 0.0f);
        SDL_RaiseWindow(win);
        while (!(SDL_GetWindowFlags(win) & SDL_WINDOW_INPUT_FOCUS) && SDL_GetTicks() < until) { SDL_PumpEvents(); SDL_Delay(5); }
        if (SDL_SetWindowFullscreen(win, true)) SDL_SyncWindow(win);
        else { fprintf(stderr, "[video] fullscreen: %s\n", SDL_GetError()); vo_fs = 0; }
        SDL_SetWindowOpacity(win, 1.0f);
    }
    if (cpu_ren) { if (!SDL_SetRenderVSync(cpu_ren, vsync)) vsync = 0; }
    else if (!vsync) {
        SDL_GPUPresentMode m = SDL_WindowSupportsGPUPresentMode(dev, win, SDL_GPU_PRESENTMODE_IMMEDIATE) ? SDL_GPU_PRESENTMODE_IMMEDIATE
                             : SDL_WindowSupportsGPUPresentMode(dev, win, SDL_GPU_PRESENTMODE_MAILBOX) ? SDL_GPU_PRESENTMODE_MAILBOX
                             : SDL_GPU_PRESENTMODE_VSYNC;
        if (m == SDL_GPU_PRESENTMODE_VSYNC || !SDL_SetGPUSwapchainParameters(dev, win, SDL_GPU_SWAPCHAINCOMPOSITION_SDR, m)) {
            fprintf(stderr, "[video] vsync off not supported here, keeping vsync\n");
            vsync = 1;
        }
    }
    fprintf(stderr, "[video] window %dx%d%s aspect=%s scale=%s filter=%s vsync=%s hidpi=%s density=%.2f\n", ww, wh,
            vo_fs ? " fullscreen" : "", vo_aspect43 ? "4:3" : "stretch", vo_integer ? "integer" : "fit",
            vo_linear ? "linear" : "nearest", vsync ? "on" : "off", (flags & SDL_WINDOW_HIGH_PIXEL_DENSITY) ? "on" : "off",
            (double)SDL_GetWindowPixelDensity(win));
    return true;
}
/* The host's event loop hands each key-down here: F11 or Cmd+Ctrl+F toggles fullscreen (Enter is Start, so not
 * Alt+Enter). Returns 1 when the key was taken. */
int port_hal_sdl3_key(int key, int mod, int repeat) {
    if (!win || repeat) return 0;
    if (!(key == SDLK_F11 || (key == SDLK_F && (mod & SDL_KMOD_GUI) && (mod & SDL_KMOD_CTRL)))) return 0;
    if (!SDL_SetWindowFullscreen(win, !vo_fs)) { fprintf(stderr, "[video] fullscreen: %s\n", SDL_GetError()); return 1; }
    vo_fs = !vo_fs;
    SDL_SyncWindow(win);
    fprintf(stderr, "[video] fullscreen %s\n", vo_fs ? "on" : "off");
    return 1;
}
/* After each frame's events: the windowed size (points) while not fullscreen, and the fullscreen state (also the
 * green button). */
static void track_window(void) {
    if (!(SDL_GetWindowFlags(win) & SDL_WINDOW_FULLSCREEN)) {
        int w = 0, h = 0;
        if (SDL_GetWindowSize(win, &w, &h) && w > 0 && h > 0) { vo_win_w = w; vo_win_h = h; }
        vo_fs = 0;
    } else vo_fs = 1;
}
/* Saved on exit by the player: windowed size in points (the last one while fullscreen) and fullscreen. 0: no window. */
int port_hal_sdl3_window_state(int *w, int *h, int *fullscreen) {
    if (!win || vo_win_w <= 0) return 0;
    *w = vo_win_w; *h = vo_win_h; *fullscreen = vo_fs;
    return 1;
}

/* P103: no GPU device: the same window with SDL's 2D renderer (Direct3D 11, OpenGL or software). */
int port_hal_sdl3_cpu_window(const char *title) {
    if (dev || win) return 0;
    if (!SDL_InitSubSystem(SDL_INIT_VIDEO)) { fprintf(stderr, "[hal-sdl3] video init: %s\n", SDL_GetError()); return 0; }
    if (!open_window(title)) {
        if (win) SDL_DestroyWindow(win);
        win = NULL;
        return 0;
    }
    fprintf(stderr, "[video] CPU frames shown by SDL renderer %s\n", SDL_GetRendererName(cpu_ren));
    return 1;
}
void port_hal_sdl3_cpu_present(const uint32_t *rgba, int w, int h) {
    int ow = 0, oh = 0, r[4];
    if (!cpu_ren) return;
    track_window();
    if (!cpu_tex || cpu_tex->w != w || cpu_tex->h != h) {
        if (cpu_tex) SDL_DestroyTexture(cpu_tex);
        cpu_tex = SDL_CreateTexture(cpu_ren, SDL_PIXELFORMAT_RGBA32, SDL_TEXTUREACCESS_STREAMING, w, h);
        if (!cpu_tex) { fprintf(stderr, "[hal-sdl3] frame texture: %s\n", SDL_GetError()); return; }
        SDL_SetTextureBlendMode(cpu_tex, SDL_BLENDMODE_NONE);   /* GS alpha */
    }
    SDL_UpdateTexture(cpu_tex, NULL, rgba, w * 4);
    SDL_GetCurrentRenderOutputSize(cpu_ren, &ow, &oh);
    port_gfx_fit_rect(ow, oh, w, h, vo_aspect43, vo_integer, r);
    SDL_SetTextureScaleMode(cpu_tex, vo_linear || r[2] < w ? SDL_SCALEMODE_LINEAR : SDL_SCALEMODE_NEAREST);
    SDL_SetRenderDrawColor(cpu_ren, 0, 0, 0, 255);
    SDL_RenderClear(cpu_ren);   /* black bars */
    SDL_RenderTexture(cpu_ren, cpu_tex, NULL, &(SDL_FRect){ (float)r[0], (float)r[1], (float)r[2], (float)r[3] });
    SDL_RenderPresent(cpu_ren);
}

static bool create_on(const PortHalTargetDesc *d, int d3d11) {
    vw = d->width; vh = d->height;
    scale = d->render_scale > 0 ? d->render_scale : 1.0f;
    scale_y = d->render_scale_y > 0 ? d->render_scale_y : scale;
    tw_ = (int)lroundf(vw * scale); th_ = (int)lroundf(vh * scale_y);
    { const char *e = getenv("CVS2_GS_EXACT"); fast_math = (scale > 1.0f || scale_y > 1.0f) && !(e && *e == '1'); }
    headless = d->headless;
    (void)d3d11;
    /* the GPU device needs video even with no window */
    if (!SDL_InitSubSystem(SDL_INIT_VIDEO)) { fprintf(stderr, "[hal-sdl3] video init: %s\n", SDL_GetError()); return false; }
#ifdef _WIN32
    if (d3d11) { if (!(dev = port_d3d11_create())) return false; }
    else
#endif
    dev = SDL_CreateGPUDevice(SDL_GPU_SHADERFORMAT_MSL | SDL_GPU_SHADERFORMAT_SPIRV, getenv("CVS2_HAL_DEBUG") != NULL, NULL);
    if (!dev) { fprintf(stderr, "[hal-sdl3] device: %s\n", SDL_GetError()); return false; }
    if (!headless && !open_window(d->window_title ? d->window_title : "CVS2")) return false;
    SDL_GPUTextureCreateInfo tci = {0};
    tci.type = SDL_GPU_TEXTURETYPE_2D; tci.format = SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM;
    tci.usage = SDL_GPU_TEXTUREUSAGE_COLOR_TARGET | SDL_GPU_TEXTUREUSAGE_SAMPLER;
    tci.width = (Uint32)tw_; tci.height = (Uint32)th_; tci.layer_count_or_depth = 1; tci.num_levels = 1;
    rt = SDL_CreateGPUTexture(dev, &tci);
    tci.format = SDL_GPU_TEXTUREFORMAT_D32_FLOAT; tci.usage = SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET;
    depth = SDL_CreateGPUTexture(dev, &tci);
    tci.format = SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM; tci.usage = SDL_GPU_TEXTUREUSAGE_SAMPLER; tci.width = tci.height = 1;
    dummy = SDL_CreateGPUTexture(dev, &tci);
    for (int l = 0; l < 2; l++) for (int cu = 0; cu < 2; cu++) for (int cv = 0; cv < 2; cv++) {
        SDL_GPUSamplerCreateInfo sci = {0};
        sci.min_filter = sci.mag_filter = l ? SDL_GPU_FILTER_LINEAR : SDL_GPU_FILTER_NEAREST;
        sci.mipmap_mode = SDL_GPU_SAMPLERMIPMAPMODE_NEAREST;
        sci.address_mode_u = cu ? SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE : SDL_GPU_SAMPLERADDRESSMODE_REPEAT;
        sci.address_mode_v = cv ? SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE : SDL_GPU_SAMPLERADDRESSMODE_REPEAT;
        sci.address_mode_w = SDL_GPU_SAMPLERADDRESSMODE_REPEAT;
        samp[l][cu][cv] = SDL_CreateGPUSampler(dev, &sci);
    }
    vs = mk_shader(SDL_GPU_SHADERSTAGE_VERTEX, 0, 1);
    fs = mk_shader(SDL_GPU_SHADERSTAGE_FRAGMENT, 2, 1);
    tci.usage = SDL_GPU_TEXTUREUSAGE_SAMPLER; tci.width = (Uint32)tw_; tci.height = (Uint32)th_;
    rtc = SDL_CreateGPUTexture(dev, &tci);   /* P171: the target as it was before a shader-blended run */
    if (!rt || !rtc || !depth || !vs || !fs) return false;
    SDL_GPUBufferCreateInfo bci = { SDL_GPU_BUFFERUSAGE_VERTEX, VBUF_BYTES, 0 };
    vbuf = SDL_CreateGPUBuffer(dev, &bci);
    SDL_GPUTransferBufferCreateInfo up = { SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD, VBUF_BYTES, 0 };
    vup = SDL_CreateGPUTransferBuffer(dev, &up);
    SDL_GPUTransferBufferCreateInfo dn = { SDL_GPU_TRANSFERBUFFERUSAGE_DOWNLOAD, (Uint32)(tw_ * th_ * 4), 0 };
    rdback = SDL_CreateGPUTransferBuffer(dev, &dn);
    return vbuf && vup && rdback;
}

static void s_destroy(void);
/* P103: on Windows Direct3D 11, then Vulkan. SDL_GPU_DRIVER=direct3d11 or vulkan takes only that one. */
static bool s_create(const PortHalTargetDesc *d) {
#ifdef _WIN32
    const char *want = SDL_GetHint(SDL_HINT_GPU_DRIVER);
    if (!want || !*want || !SDL_strcasecmp(want, "direct3d11")) {
        if (create_on(d, 1)) return true;
        s_destroy();
        if (want && *want) return false;
    }
#endif
    return create_on(d, 0);
}

static void s_tex_destroy(uint32_t h);
static void s_destroy(void) {
    if (!dev) return;
    SDL_WaitForGPUIdle(dev);
    for (int i = 0; i < npipes; i++) SDL_ReleaseGPUGraphicsPipeline(dev, pipes[i]);
    for (int i = 1; i < MAX_TEX; i++) s_tex_destroy((uint32_t)i);
    if (rbt) SDL_ReleaseGPUTexture(dev, rbt);
    rbt = NULL; rb_virtual = 0;
    npipes = 0;
    SDL_ReleaseGPUTexture(dev, rt); SDL_ReleaseGPUTexture(dev, rtc); rtc = NULL; SDL_ReleaseGPUTexture(dev, depth); SDL_ReleaseGPUTexture(dev, dummy);
    for (int l = 0; l < 8; l++) SDL_ReleaseGPUSampler(dev, (&samp[0][0][0])[l]);
    SDL_ReleaseGPUShader(dev, vs); SDL_ReleaseGPUShader(dev, fs);
    for (int i = 0; i < 2; i++) if (fieldtex[i]) SDL_ReleaseGPUTexture(dev, fieldtex[i]);
    if (wout) SDL_ReleaseGPUTexture(dev, wout);
    if (wpipe) SDL_ReleaseGPUGraphicsPipeline(dev, wpipe);
    if (wvs) SDL_ReleaseGPUShader(dev, wvs);
    if (wfs) SDL_ReleaseGPUShader(dev, wfs);
    if (wsamp) SDL_ReleaseGPUSampler(dev, wsamp);
    for (int i = 0; i < 4; i++) { if (store[i]) SDL_ReleaseGPUTexture(dev, store[i]); store[i] = NULL; store_ok[i] = 0; }
    fieldtex[0] = fieldtex[1] = wout = NULL; wpipe = NULL; wvs = wfs = NULL; wsamp = NULL; fpw = fph = 0; field_ok[0] = field_ok[1] = 0;
    SDL_ReleaseGPUBuffer(dev, vbuf); SDL_ReleaseGPUTransferBuffer(dev, vup); SDL_ReleaseGPUTransferBuffer(dev, rdback);
    rt = depth = dummy = NULL; memset(samp, 0, sizeof samp); vs = fs = NULL; vbuf = NULL; vup = rdback = NULL; s_depth_valid = false;
    if (win) { SDL_ReleaseWindowFromGPUDevice(dev, win); SDL_DestroyWindow(win); win = NULL; }
    SDL_DestroyGPUDevice(dev); dev = NULL;
}

static void upload_tex(SDL_GPUTexture *t, int w, int h, const uint32_t *rgba) {
    /* Texels keep the GS value (alpha 0..0x80) as unorm bytes; the shader works on value * 255. */
    SDL_GPUTransferBufferCreateInfo ci = { SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD, (Uint32)(w * h * 4), 0 };
    SDL_GPUTransferBuffer *tb = SDL_CreateGPUTransferBuffer(dev, &ci);
    memcpy(SDL_MapGPUTransferBuffer(dev, tb, false), rgba, (size_t)w * h * 4);
    SDL_UnmapGPUTransferBuffer(dev, tb);
    SDL_GPUCommandBuffer *c = SDL_AcquireGPUCommandBuffer(dev);
    SDL_GPUCopyPass *cp = SDL_BeginGPUCopyPass(c);
    SDL_GPUTextureTransferInfo src = { tb, 0, (Uint32)w, (Uint32)h };
    SDL_GPUTextureRegion dst = { t, 0, 0, 0, 0, 0, (Uint32)w, (Uint32)h, 1 };
    SDL_UploadToGPUTexture(cp, &src, &dst, false);
    SDL_EndGPUCopyPass(cp);
    SDL_SubmitGPUCommandBuffer(c);
    SDL_ReleaseGPUTransferBuffer(dev, tb);
}

static uint8_t alpha_set(int w, int h, const uint32_t *rgba) {
    uint8_t m = 0;
    for (size_t i = 0, n = (size_t)w * h; i < n && m != 7; i++) {
        uint32_t a = rgba[i] >> 24;
        m |= a == 0 ? 1 : a == 0x80 ? 2 : 4;
    }
    return m;
}

/* P199 SCALE2X / SCALE4X. The texels are kept only while such a filter is set; a texture made before that is read
 * back once. drop_hi: the texels changed or the texture goes. */
static void drop_pk(int i) {
    if (!tex[i].pk) return;
    SDL_ReleaseGPUTexture(dev, tex[i].pk); tex[i].pk = NULL;
    pk_bytes -= (size_t)tex[i].w * tex[i].h * 4 * tex[i].pops->scale * tex[i].pops->scale;
}
static void drop_hires(int i) {
    drop_pk(i);
    if (tex[i].pctx) tex[i].pops->drop(tex[i].pctx);
    tex[i].pctx = NULL;
}
static void drop_hi(int i) {
    drop_hires(i);
    for (int k = 0; k < 2; k++) { if (tex[i].hi[k]) SDL_ReleaseGPUTexture(dev, tex[i].hi[k]); tex[i].hi[k] = NULL; }
    free(tex[i].px); tex[i].px = NULL;
}
static void keep_px(int i, const uint32_t *rgba) {
    const size_t n = (size_t)tex[i].w * tex[i].h * 4;
    if (tfilter[0] < PORT_TF_SCALE2X && tfilter[1] < PORT_TF_SCALE2X) return;
    if ((tex[i].px = malloc(n))) memcpy(tex[i].px, rgba, n);
}
/* Scale2x (AdvMAME2x), edges repeat the border texel: only existing texel values come out, so colours and the alpha
 * test stay exact */
static uint32_t *scale2x(const uint32_t *in, int w, int h) {
    uint32_t *out = malloc((size_t)w * h * 16);
    if (!out) return NULL;
    for (int y = 0; y < h; y++) {
        const uint32_t *r = in + (size_t)y * w, *up = y ? r - w : r, *dn = y + 1 < h ? r + w : r;
        uint32_t *o0 = out + (size_t)y * w * 4, *o1 = o0 + w * 2;
        for (int x = 0; x < w; x++) {
            const uint32_t p = r[x], a = up[x], d = dn[x], c = r[x ? x - 1 : x], b = r[x + 1 < w ? x + 1 : x];
            const int on = a != d && c != b;
            o0[2 * x] = on && c == a ? a : p; o0[2 * x + 1] = on && a == b ? b : p;
            o1[2 * x] = on && c == d ? c : p; o1[2 * x + 1] = on && b == d ? d : p;
        }
    }
    return out;
}
/* texture i upscaled k (2 or 4) times, or NULL: over 2048 x 2048 texels or out of memory */
static SDL_GPUTexture *tex_hi(int i, int k) {
    const int w = tex[i].w, h = tex[i].h, s = k == 4;
    if (tex[i].hi[s]) return tex[i].hi[s];
    if ((size_t)w * k * h * k > 2048u * 2048u) return NULL;
    if (!tex[i].px) {
        if (!(tex[i].px = malloc((size_t)w * h * 4))) return NULL;
        if (!port_hal_sdl3_download(tex[i].t, w, h, tex[i].px)) { free(tex[i].px); tex[i].px = NULL; return NULL; }
    }
    uint32_t *big = scale2x(tex[i].px, w, h);
    if (big && k == 4) { uint32_t *b2 = scale2x(big, w * 2, h * 2); free(big); big = b2; }
    if (!big) return NULL;
    SDL_GPUTextureCreateInfo tci = {0};
    tci.type = SDL_GPU_TEXTURETYPE_2D; tci.format = SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM;
    tci.usage = SDL_GPU_TEXTUREUSAGE_SAMPLER; tci.width = (Uint32)(w * k); tci.height = (Uint32)(h * k);
    tci.layer_count_or_depth = 1; tci.num_levels = 1;
    if ((tex[i].hi[s] = SDL_CreateGPUTexture(dev, &tci))) upload_tex(tex[i].hi[s], w * k, h * k, big);
    free(big);
    free(tex[i].px); tex[i].px = NULL;
    return tex[i].hi[s];
}

void port_hal_sdl3_hires(uint32_t h, void *ctx, const PortHalHires *ops) {
    if (!h || h >= MAX_TEX || !tex[h].t) { ops->drop(ctx); return; }
    drop_hires((int)h);
    tex[h].pctx = ctx; tex[h].pops = ops;
}
/* P198: texture i from its pack, or NULL: none, not read yet, or this frame has spent its time on others (the original
 * is drawn meanwhile). The ones drawn longest ago make room. */
static SDL_GPUTexture *tex_pk(int i, int passes) {
    const int k = tex[i].pctx ? tex[i].pops->scale : 1;
    const size_t bytes = (size_t)tex[i].w * tex[i].h * 4 * k * k;
    uint32_t *px = NULL;
    int r;
    if (!tex[i].pctx) return NULL;
    tex[i].pused = pk_frame;
    if (tex[i].pk) return tex[i].pk;
    if (pk_spent > PK_BUDGET_NS) return NULL;
    const Uint64 t0 = SDL_GetTicksNS();
    if ((r = tex[i].pops->make(tex[i].pctx, passes, &px)) < 0) drop_hires(i);
    if (r > 0) {
        while (pk_bytes + bytes > PK_MAX) {
            int old = 0;
            for (int j = 1; j < MAX_TEX; j++) if (tex[j].pk && tex[j].pused != pk_frame && (!old || tex[j].pused < tex[old].pused)) old = j;
            if (!old) break;
            drop_pk(old);
        }
        SDL_GPUTextureCreateInfo tci = {0};
        tci.type = SDL_GPU_TEXTURETYPE_2D; tci.format = SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM;
        tci.usage = SDL_GPU_TEXTUREUSAGE_SAMPLER; tci.width = (Uint32)(tex[i].w * k); tci.height = (Uint32)(tex[i].h * k);
        tci.layer_count_or_depth = 1; tci.num_levels = 1;
        if ((tex[i].pk = SDL_CreateGPUTexture(dev, &tci))) { upload_tex(tex[i].pk, tex[i].w * k, tex[i].h * k, px); pk_bytes += bytes; }
        free(px);
    }
    pk_spent += SDL_GetTicksNS() - t0;
    return tex[i].pk;
}

static uint32_t s_tex_create(int w, int h, const uint32_t *rgba) {
    int i = 1;
    while (i < MAX_TEX && tex[i].t) i++;
    if (i >= MAX_TEX) return 0;
    SDL_GPUTextureCreateInfo tci = {0};
    tci.type = SDL_GPU_TEXTURETYPE_2D; tci.format = SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM;
    tci.usage = SDL_GPU_TEXTUREUSAGE_SAMPLER; tci.width = (Uint32)w; tci.height = (Uint32)h;
    tci.layer_count_or_depth = 1; tci.num_levels = 1;
    tex[i].t = SDL_CreateGPUTexture(dev, &tci);
    tex[i].w = w; tex[i].h = h;
    if (!tex[i].t) return 0;
    upload_tex(tex[i].t, w, h, rgba);
    tex[i].alpha = alpha_set(w, h, rgba);
    keep_px(i, rgba);
    return (uint32_t)i;
}

static void s_tex_update(uint32_t h, const uint32_t *rgba) {
    if (!h || h >= MAX_TEX || !tex[h].t) return;
    upload_tex(tex[h].t, tex[h].w, tex[h].h, rgba); tex[h].alpha = alpha_set(tex[h].w, tex[h].h, rgba);
    drop_hi((int)h); keep_px((int)h, rgba);
}

static void s_tex_destroy(uint32_t h) {
    if (h && h < MAX_TEX && tex[h].t) { drop_hi((int)h); SDL_ReleaseGPUTexture(dev, tex[h].t); tex[h].t = NULL; }
}

/* coefficient on colour X (S or D): c * C + k, c in {-1,0,1}, k in {0,1} */
static void coef(const PortHalState *st, int x, int *c, int *k) {
    *c = (st->blend_a == x) - (st->blend_b == x);
    *k = st->blend_d == x;
}

static SDL_GPUBlendFactor factor(int c, int k, int csel) {
    SDL_GPUBlendFactor C = csel == 0 ? SDL_GPU_BLENDFACTOR_SRC_ALPHA : csel == 1 ? SDL_GPU_BLENDFACTOR_DST_ALPHA : SDL_GPU_BLENDFACTOR_CONSTANT_COLOR;
    SDL_GPUBlendFactor IC = csel == 0 ? SDL_GPU_BLENDFACTOR_ONE_MINUS_SRC_ALPHA : csel == 1 ? SDL_GPU_BLENDFACTOR_ONE_MINUS_DST_ALPHA : SDL_GPU_BLENDFACTOR_ONE_MINUS_CONSTANT_COLOR;
    if (c == 0) return k ? SDL_GPU_BLENDFACTOR_ONE : SDL_GPU_BLENDFACTOR_ZERO;
    if (c > 0) return k ? SDL_GPU_BLENDFACTOR_ONE : C;   /* 1 + C is not expressible: UNVERIFIED approximation */
    return k ? IC : C;                                      /* -C: caller flips the op */
}

static SDL_GPUGraphicsPipeline *pipe_for(const PortHalState *st, int xblend) {
    PipeKey key = {0};
    key.valid = 1;
    if (st->blend && xblend) {   /* P171: the shader writes the blended colour */
        key.xblend = 1; key.src = SDL_GPU_BLENDFACTOR_ONE; key.dst = SDL_GPU_BLENDFACTOR_ZERO; key.op = SDL_GPU_BLENDOP_ADD;
    } else if (st->blend) {
        int cs, ks, cd, kd;
        coef(st, PORT_HAL_SEL_SRC, &cs, &ks);
        coef(st, PORT_HAL_SEL_DST, &cd, &kd);
        key.src = (uint8_t)factor(cs, ks, st->blend_c);
        key.dst = (uint8_t)factor(cd, kd, st->blend_c);
        key.op = (cs < 0 && !ks) ? SDL_GPU_BLENDOP_REVERSE_SUBTRACT : (cd < 0 && !kd) ? SDL_GPU_BLENDOP_SUBTRACT : SDL_GPU_BLENDOP_ADD;
    } else {
        key.src = SDL_GPU_BLENDFACTOR_ONE; key.dst = SDL_GPU_BLENDFACTOR_ZERO; key.op = SDL_GPU_BLENDOP_ADD;
    }
    uint32_t m = st->colour_mask;
    key.mask = (uint8_t)(((m & 0xFF) != 0xFF ? 1 : 0) | (((m >> 8) & 0xFF) != 0xFF ? 2 : 0) | (((m >> 16) & 0xFF) != 0xFF ? 4 : 0) | ((m >> 24) != 0xFF ? 8 : 0));
    if (st->afail == 3) key.mask &= 7;   /* RGB_ONLY: alpha never written on a failing pixel; approximated for all */
    key.ztst = st->ztst; key.zwrite = st->zwrite;
    for (int i = 0; i < npipes; i++) if (!memcmp(&keys[i], &key, sizeof key)) return pipes[i];
    if (npipes == MAX_PIPE) return pipes[0];

    SDL_GPUVertexBufferDescription vbd = { 0, sizeof(GpuVtx), SDL_GPU_VERTEXINPUTRATE_VERTEX, 0 };
    SDL_GPUVertexAttribute va[13] = {
        { 0, 0, SDL_GPU_VERTEXELEMENTFORMAT_FLOAT3, 0 },
        { 1, 0, SDL_GPU_VERTEXELEMENTFORMAT_FLOAT3, 12 },
        { 2, 0, SDL_GPU_VERTEXELEMENTFORMAT_UBYTE4_NORM, 24 },
        { 3, 0, SDL_GPU_VERTEXELEMENTFORMAT_UBYTE4_NORM, 28 },
        { 4, 0, SDL_GPU_VERTEXELEMENTFORMAT_FLOAT4, 32 },
        { 5, 0, SDL_GPU_VERTEXELEMENTFORMAT_FLOAT4, 48 },
        { 6, 0, SDL_GPU_VERTEXELEMENTFORMAT_FLOAT4, 64 },
        { 7, 0, SDL_GPU_VERTEXELEMENTFORMAT_FLOAT4, 80 },
        { 8, 0, SDL_GPU_VERTEXELEMENTFORMAT_FLOAT4, 96 },
        { 9, 0, SDL_GPU_VERTEXELEMENTFORMAT_FLOAT4, 112 },
        { 10, 0, SDL_GPU_VERTEXELEMENTFORMAT_FLOAT4, 128 },
        { 11, 0, SDL_GPU_VERTEXELEMENTFORMAT_FLOAT4, 144 },
        { 12, 0, SDL_GPU_VERTEXELEMENTFORMAT_FLOAT4, 160 },
    };
    SDL_GPUColorTargetDescription ctd = {0};
    ctd.format = SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM;
    ctd.blend_state.enable_blend = true;
    ctd.blend_state.src_color_blendfactor = (SDL_GPUBlendFactor)key.src;
    ctd.blend_state.dst_color_blendfactor = (SDL_GPUBlendFactor)key.dst;
    ctd.blend_state.color_blend_op = (SDL_GPUBlendOp)key.op;
    ctd.blend_state.src_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ONE;   /* GS writes As to the frame */
    ctd.blend_state.dst_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ZERO;
    ctd.blend_state.alpha_blend_op = SDL_GPU_BLENDOP_ADD;
    ctd.blend_state.enable_color_write_mask = true;
    ctd.blend_state.color_write_mask = key.mask;
    SDL_GPUGraphicsPipelineCreateInfo pci = {0};
    pci.vertex_shader = vs; pci.fragment_shader = fs;
    pci.vertex_input_state.vertex_buffer_descriptions = &vbd; pci.vertex_input_state.num_vertex_buffers = 1;
    pci.vertex_input_state.vertex_attributes = va; pci.vertex_input_state.num_vertex_attributes = 13;
    pci.primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;
    pci.rasterizer_state.fill_mode = SDL_GPU_FILLMODE_FILL;
    pci.rasterizer_state.cull_mode = SDL_GPU_CULLMODE_NONE;
    static const SDL_GPUCompareOp zop[4] = { SDL_GPU_COMPAREOP_NEVER, SDL_GPU_COMPAREOP_ALWAYS, SDL_GPU_COMPAREOP_GREATER_OR_EQUAL, SDL_GPU_COMPAREOP_GREATER };
    pci.depth_stencil_state.enable_depth_test = true;
    pci.depth_stencil_state.compare_op = zop[key.ztst & 3];
    pci.depth_stencil_state.enable_depth_write = key.zwrite != 0;
    pci.target_info.color_target_descriptions = &ctd; pci.target_info.num_color_targets = 1;
    pci.target_info.depth_stencil_format = SDL_GPU_TEXTUREFORMAT_D32_FLOAT; pci.target_info.has_depth_stencil_target = true;
    SDL_GPUGraphicsPipeline *p = SDL_CreateGPUGraphicsPipeline(dev, &pci);
    if (!p) { fprintf(stderr, "[hal-sdl3] pipeline: %s\n", SDL_GetError()); return npipes ? pipes[0] : NULL; }
    keys[npipes] = key; pipes[npipes++] = p;
    return p;
}

static void s_begin(bool clear, uint32_t rgba) {
    cmd = SDL_AcquireGPUCommandBuffer(dev);
    vmap = (GpuVtx *)SDL_MapGPUTransferBuffer(dev, vup, true);
    vused = 0;
    (void)pending;
    SDL_GPUColorTargetInfo cti = {0};
    cti.texture = rt;
    cti.clear_color.r = (rgba & 0xFF) / 255.0f; cti.clear_color.g = ((rgba >> 8) & 0xFF) / 255.0f;
    cti.clear_color.b = ((rgba >> 16) & 0xFF) / 255.0f; cti.clear_color.a = fminf(1.0f, (rgba >> 24) / 128.0f);
    cti.load_op = clear ? SDL_GPU_LOADOP_CLEAR : SDL_GPU_LOADOP_LOAD;
    cti.store_op = SDL_GPU_STOREOP_STORE;
    SDL_GPUDepthStencilTargetInfo dti = {0};
    dti.texture = depth; dti.clear_depth = 0.0f; dti.load_op = SDL_GPU_LOADOP_CLEAR; dti.store_op = SDL_GPU_STOREOP_DONT_CARE;
    dti.stencil_load_op = SDL_GPU_LOADOP_DONT_CARE; dti.stencil_store_op = SDL_GPU_STOREOP_DONT_CARE;
    /* Vertex data is recorded first, then copied before the render pass in end_frame: draws are deferred. */
    (void)cti; (void)dti;
}

/* level (P197): the pass the entry draws in; see "Levels" below */
typedef struct Deferred { SDL_GPUGraphicsPipeline *p; SDL_GPUTexture *hi; PortHalState st; uint32_t first, count, level; int sprite, xblend; } Deferred;
static Deferred *dq; static uint32_t ndq, capdq;
static bool s_clear; static uint32_t s_clear_rgba;
static int xany;           /* P197: a shader-blended draw is queued this frame (levels are tracked from it on) */
static uint32_t maxlevel;   /* P197: highest level queued this frame */

static void s_begin_frame(bool clear, uint32_t rgba) { s_begin(clear, rgba); s_clear = clear; s_clear_rgba = rgba; ndq = 0; xany = 0; maxlevel = 0; pk_frame++; pk_spent = 0; }

static void emit(GpuVtx *o, const PortHalVertex *v, float u, float vv, const uint8_t *col) {
    o->x = v->x; o->y = v->y; o->z = v->z; o->u = u; o->v = vv; o->q = v->q;
    memcpy(o->rgba, col, 4);
    o->fog[0] = v->fog; o->fog[1] = o->fog[2] = o->fog[3] = 0;
    memset(o->sx, 0, sizeof *o - offsetof(GpuVtx, sx));
}

/* GS triangle (rules 1): the pixel bounding box as two triangles carrying the CPU raster's setup and the vertex values
 * (shader snap 3 tests coverage and shades every pixel like gs_raster.cpp drawTriangle). Returns 0 for a triangle the
 * raster skips. */
static float zrange(const PortHalState *st) { return st->zfmt == 0 ? 4294967296.0f : st->zfmt == 1 ? 16777216.0f : 65536.0f; }

/* P141: GS texture size of a draw's texture (an upscaled texture is tex_scale times larger on the GPU) */
static int gs_tex_w(const PortHalState *st) { return st->texture ? tex[st->texture].w / (st->tex_scale > 1 ? st->tex_scale : 1) : 1; }
static int gs_tex_h(const PortHalState *st) { return st->texture ? tex[st->texture].h / (st->tex_scale > 1 ? st->tex_scale : 1) : 1; }
static int tri_exact(GpuVtx *o, const PortHalVertex *v, const PortHalState *st) {
    float fx[3] = { v[0].x, v[1].x, v[2].x }, fy[3] = { v[0].y, v[1].y, v[2].y }, t[8];
    if (!port_rtz_tri_setup(fx, fy, t)) return 0;
    const int tw = gs_tex_w(st), th = gs_tex_h(st);
    GpuVtx k;
    memset(&k, 0, sizeof k);
    memcpy(k.sx, t, sizeof k.sx); memcpy(k.sy, t + 4, sizeof k.sy);
    float *a[3] = { k.ta, k.tb, k.tq }, *c[3] = { k.c0, k.c1, k.c2 };
    for (int i = 0; i < 3; i++) {
        if (st->perspective) { k.ta[i] = v[i].u; k.tb[i] = v[i].v; k.tq[i] = v[i].q; }
        else { k.ta[i] = v[i].u * (float)tw * 16.0f; k.tb[i] = v[i].v * (float)th * 16.0f; }   /* FST: raw GS u, v */
        a[i][3] = v[i].fog;
        c[i][0] = v[i].r; c[i][1] = v[i].g; c[i][2] = v[i].b; c[i][3] = v[i].a;
        k.zz[i] = v[i].z * zrange(st);   /* GS units (exact for Z < 2^24) */
    }
    const float x0 = floorf(fminf(fx[0], fminf(fx[1], fx[2]))), x1 = ceilf(fmaxf(fx[0], fmaxf(fx[1], fx[2]))) + 1.0f;
    const float y0 = floorf(fminf(fy[0], fminf(fy[1], fy[2]))), y1 = ceilf(fmaxf(fy[0], fmaxf(fy[1], fy[2]))) + 1.0f;
    const float qx[6] = { x0, x1, x0, x1, x1, x0 }, qy[6] = { y0, y0, y1, y0, y1, y1 };
    for (int i = 0; i < 6; i++) {
        o[i] = k;
        o[i].x = qx[i]; o[i].y = qy[i]; o[i].z = 0.5f; o[i].q = 1.0f;
    }
    return 1;
}

/* P175: native triangle (rules 0, texel_floor 3) at 1x: the pixel bounding box as two triangles carrying
 * port_draw_triangle_x's inputs flat (sx = x0 y0 x1 y1, sy = x2 y2, ta/tb/tq = s, t, q of the three vertices with the
 * fog bytes in w, c0-c2 colours, zz raw GS z); shader snap 5 tests coverage and shades every pixel as the CPU raster. */
static void tri_native(GpuVtx *o, const PortHalVertex *v) {
    GpuVtx k;
    memset(&k, 0, sizeof k);
    k.sx[0] = v[0].x; k.sx[1] = v[0].y; k.sx[2] = v[1].x; k.sx[3] = v[1].y; k.sy[0] = v[2].x; k.sy[1] = v[2].y;
    float *c[3] = { k.c0, k.c1, k.c2 };
    for (int i = 0; i < 3; i++) {
        k.ta[i] = v[i].u; k.tb[i] = v[i].v; k.tq[i] = v[i].q; k.zz[i] = v[i].z;
        c[i][0] = v[i].r; c[i][1] = v[i].g; c[i][2] = v[i].b; c[i][3] = v[i].a;
    }
    k.ta[3] = v[0].fog; k.tb[3] = v[1].fog; k.tq[3] = v[2].fog;
    const float x0 = floorf(fminf(v[0].x, fminf(v[1].x, v[2].x))), x1 = ceilf(fmaxf(v[0].x, fmaxf(v[1].x, v[2].x))) + 1.0f;
    const float y0 = floorf(fminf(v[0].y, fminf(v[1].y, v[2].y))), y1 = ceilf(fmaxf(v[0].y, fmaxf(v[1].y, v[2].y))) + 1.0f;
    const float qx[6] = { x0, x1, x0, x1, x1, x0 }, qy[6] = { y0, y0, y1, y0, y1, y1 };
    for (int i = 0; i < 6; i++) {
        o[i] = k;
        o[i].x = qx[i]; o[i].y = qy[i]; o[i].z = 0.5f; o[i].q = 1.0f;
    }
}

/* STQ sprite (texel_floor): the CPU raster's per-sprite values, each step rounded toward zero (gs_raster.cpp drawSprite):
 * x0 = min x, span = max(1, |x1 - x0|), u0f = u(first vertex) * size, du = u1f - u0f; the vertex u is already
 * RTZ(s / q) (port_gscap_hal.h). */
static void stq_axis(float *o, float a, float c, float ua, float uc, float size) {
    o[0] = fminf(a, c);
    o[1] = fmaxf(1.0f, fabsf(c - a));
    o[2] = port_rtz_hw('*', ua, size);
    o[3] = port_rtz_hw('-', port_rtz_hw('*', uc, size), o[2]);
}

static SDL_GPUTexture *draw_hi;   /* the enlarged copy the batch samples (tex_scale times), NULL = the texture itself */
static void push_dq(const PortHalState *st, uint32_t first, uint32_t count, int sprite, int xblend, uint32_t level) {
    if (!count) return;
    if (ndq == capdq) { capdq = capdq ? capdq * 2 : 1024; dq = realloc(dq, capdq * sizeof *dq); }
    Deferred *d = &dq[ndq++];
    d->hi = draw_hi;
    d->p = pipe_for(st, xblend); d->st = *st; d->first = first; d->count = count;
    d->sprite = sprite; d->xblend = xblend; d->level = level;
    if (level > maxlevel) maxlevel = level;
}

/* P197: the GS alpha blend (Cs - Cd) * As >> 7 + Cd (A Cs, B Cd, C As, D Cd) is Cd at As 0 and Cs at As 0x80, which
 * SRC_ALPHA / ONE_MINUS_SRC_ALPHA gives exactly (the shader writes alpha As / 128). Every pixel's As is 0 or 0x80 when
 * the batch's vertex alpha is one value V of those (the shader's Gouraud alpha of three equal values is that value) and,
 * where the texture's alpha takes part (TCC with MODULATE or DECAL), its texels hold only 0 and 0x80, or one of them
 * under bilinear filtering. As = tex * V >> 7 under MODULATE. The stage models (st00, st01) draw this way. */
static int ff_exact(const PortHalBatch *b) {
    const PortHalState *st = &b->state;
    if (st->blend_a != PORT_HAL_SEL_SRC || st->blend_b != PORT_HAL_SEL_DST || st->blend_c != 0 || st->blend_d != PORT_HAL_SEL_DST)
        return 0;
    if (!b->count) return 1;
    const uint8_t v = b->vertices[0].a;
    if (v != 0 && v != 0x80) return 0;
    for (uint32_t i = 1; i < b->count; i++) if (b->vertices[i].a != v) return 0;
    if (!st->texture || !st->tcc || (st->tfx == 0 && v == 0)) return 1;   /* As = V */
    if (st->tfx > 1 || st->texture >= MAX_TEX || !tex[st->texture].t) return 0;
    const uint8_t m = tex[st->texture].alpha;
    return !(m & 4) && (!st->linear || m != 3);
}
/* P171: native (rules 0) sprite batches that blend at 1x blend in the shader, from a copy of the target taken before
 * their level (s_end_frame, P197), so the result floors like the CPU raster's put(). FIX 0 / 0x80 blends are exact in
 * fixed function. */
static int needs_xblend(const PortHalBatch *b) {
    const PortHalState *st = &b->state;
    static int tri_off = -1;   /* P175: PORT_HAL_TRI_XBLEND=0 keeps fixed-function blending for triangles (cost checks) */
    if (tri_off < 0) { const char *e = getenv("PORT_HAL_TRI_XBLEND"); tri_off = e && *e == '0'; }
    if (b->prim == PORT_HAL_TRIANGLES && tri_off) return 0;
    if ((b->prim != PORT_HAL_SPRITES && b->prim != PORT_HAL_TRIANGLES) || st->rules != 0 || !st->blend || fast_math ||
        scale != 1.0f || scale_y != 1.0f) return 0;
    if (st->blend_c == 2 && (st->blend_fix == 0 || st->blend_fix == 0x80)) return 0;
    return !ff_exact(b);
}

/* P197 levels. A shader-blended primitive reads the target from a copy, so it must not meet a pixel a draw queued
 * after that copy writes; P171/P175 split runs there and took a copy and a render-pass break per run (st00 fight:
 * about 330 a frame, each storing and reloading the whole colour and depth targets: 13-21 ms of GPU a frame).
 * Draws whose pixels do not meet commute, so each primitive gets a level instead: a shader-blended one one above
 * the highest level among the pixels it covers, any other the highest level itself (so it stays after whatever it
 * covers). s_end_frame draws level by level, in queue order within a level, with one copy before each level >= 1:
 * every pixel still sees its draws in queue order, and a blended draw's copy holds every earlier draw on its pixels.
 * Until the frame's first shader-blended draw nothing is stamped: every pixel counts as level 0. Coverage is a
 * superset: sprites [floor x0, ceil x1) x [floor y0, ceil y1) (port_draw_sprite covers [ceil x0, ceil x1)); native
 * triangles at snap 5 the row spans below; anything else its box one pixel wider on every side. */
static uint32_t *lvb;   /* level per pixel */
static int lvb_w, lvb_h;
static struct { int x0, y0, x1, y1; } *lrect;   /* per level: the box its shader-blended primitives read */
static uint32_t caplrect;
#define XMARGIN 0.015625f
/* port_draw_triangle_x's own test of one pixel centre (weights by division, its tie rule) */
static int xtri_in(const PortHalVertex *v, float area, float cx, float cy) {
    for (int k = 0; k < 3; k++) {
        const PortHalVertex *a = &v[(k + 1) % 3], *b = &v[(k + 2) % 3];
        float w = ((b->x - a->x) * (cy - a->y) - (b->y - a->y) * (cx - a->x)) / area;
        if (w < 0 || (w == 0 && !(a->y == b->y ? (area > 0) == (b->x < a->x) : (area > 0) == (b->y > a->y)))) return 0;
    }
    return 1;
}
/* Row span of centres that may be inside; *exact = 1 when a horizontal edge lies within the margin of the row centre
 * (every pixel of the row then takes the exact test). P175: the span holds every pixel centre host_draw.c
 * port_draw_triangle_x covers (edge crossings widened by 1/64 pixel, well above the crossing's rounding error), so
 * shared strip edges with centres on them are not counted twice. */
static int xtri_span(const PortHalVertex *v, float cy, float area, float *lo, float *hi, int *exact) {
    for (int k = 0; k < 3; k++) {
        const PortHalVertex *a = &v[(k + 1) % 3], *b = &v[(k + 2) % 3];
        float dy = b->y - a->y, dx = b->x - a->x;
        if (dy == 0.0f) {   /* horizontal edge: the whole row is on one side */
            if (fabsf(cy - a->y) < XMARGIN) { *exact = 1; continue; }
            if ((area > 0) != (dx * (cy - a->y) > 0)) return 0;
            continue;
        }
        float x = a->x + dx * (cy - a->y) / dy;   /* inside: (area > 0) == (dy < 0) keeps x >= crossing */
        if ((area > 0) == (dy < 0)) *lo = fmaxf(*lo, x - XMARGIN); else *hi = fminf(*hi, x + XMARGIN);
    }
    return *lo <= *hi;
}
static int lvx0, lvx1;   /* P145: the batch's scissor columns: nothing is drawn, so nothing stamped, outside */
/* the highest level among pixels [x0, x1) x [y0, y1) (set: write level there instead) */
static uint32_t lv_rect(float fx0, float fy0, float fx1, float fy1, int set, uint32_t level) {
    if (!(fx0 == fx0 && fy0 == fy0 && fx1 == fx1 && fy1 == fy1)) { fx0 = fy0 = 0.0f; fx1 = (float)lvb_w; fy1 = (float)lvb_h; }   /* NaN: all */
    int x0 = (int)fmaxf((float)lvx0, fx0), y0 = (int)fmaxf(0.0f, fy0);
    int x1 = (int)fminf((float)lvx1, fx1), y1 = (int)fminf((float)lvb_h, fy1);
    uint32_t m = 0;
    for (int y = y0; y < y1; y++) {
        uint32_t *row = lvb + (size_t)y * lvb_w;
        if (set) for (int x = x0; x < x1; x++) row[x] = level;
        else for (int x = x0; x < x1; x++) m = row[x] > m ? row[x] : m;
    }
    return m;
}
/* a native triangle's pixels as row spans [sx0, sx1) of rows sy (P175 spans; the ends are trimmed with the exact test,
 * and a row stays one span: a superset if the test ever left a gap) */
static int *spy, *spx0, *spx1, capsp;
static int tri_spans(const PortHalVertex *v) {
    float area = (v[1].x - v[0].x) * (v[2].y - v[0].y) - (v[1].y - v[0].y) * (v[2].x - v[0].x);
    float miny = fminf(v[0].y, fminf(v[1].y, v[2].y)), maxy = fmaxf(v[0].y, fmaxf(v[1].y, v[2].y));
    float minx = fminf(v[0].x, fminf(v[1].x, v[2].x)), maxx = fmaxf(v[0].x, fmaxf(v[1].x, v[2].x));
    if (capsp < lvb_h) {
        capsp = lvb_h;
        spy = realloc(spy, capsp * sizeof *spy); spx0 = realloc(spx0, capsp * sizeof *spx0); spx1 = realloc(spx1, capsp * sizeof *spx1);
    }
    if (!isfinite(area) || !isfinite(minx) || !isfinite(maxx) || !isfinite(miny) || !isfinite(maxy)) {   /* all */
        for (int y = 0; y < lvb_h; y++) { spy[y] = y; spx0[y] = lvx0; spx1[y] = lvx1; }
        return lvb_h;
    }
    if (area == 0) return 0;
    int n = 0, y0 = (int)fmaxf(0.0f, floorf(miny) - 1.0f), y1 = (int)fminf((float)lvb_h, ceilf(maxy) + 1.0f);
    for (int py = y0; py < y1; py++) {
        float lo = minx - XMARGIN, hi = maxx + XMARGIN, cy = (float)py + 0.5f;
        int exact = 0;
        if (!xtri_span(v, cy, area, &lo, &hi, &exact)) continue;
        int x0 = (int)fmaxf(0.0f, ceilf(lo - 0.5f)), x1 = (int)fminf((float)lvb_w, floorf(hi - 0.5f) + 1.0f);   /* centres in [lo, hi] */
        /* only centres within 2 margins of an end (or every one, on a horizontal edge) take the exact test */
        while (x0 < x1) {
            float cx = (float)x0 + 0.5f;
            if (!(exact || cx - lo < 2 * XMARGIN || hi - cx < 2 * XMARGIN) || xtri_in(v, area, cx, cy)) break;
            x0++;
        }
        while (x1 > x0) {
            float cx = (float)(x1 - 1) + 0.5f;
            if (!(exact || cx - lo < 2 * XMARGIN || hi - cx < 2 * XMARGIN) || xtri_in(v, area, cx, cy)) break;
            x1--;
        }
        if (x0 < lvx0) x0 = lvx0;
        if (x1 > lvx1) x1 = lvx1;
        if (x0 < x1) { spy[n] = py; spx0[n] = x0; spx1[n] = x1; n++; }
    }
    return n;
}
/* level of one primitive, stamped; x* is its pixel superset box, tri3 a native triangle drawn by its spans */
static uint32_t lv_prim(int xb, const PortHalVertex *tri3, float x0, float y0, float x1, float y1) {
    uint32_t level;
    if (tri3) {
        const int n = tri_spans(tri3);
        uint32_t m = 0;
        for (int k = 0; k < n; k++) {
            const uint32_t *row = lvb + (size_t)spy[k] * lvb_w;
            for (int x = spx0[k]; x < spx1[k]; x++) m = row[x] > m ? row[x] : m;
        }
        level = m + (xb ? 1u : 0u);
        for (int k = 0; k < n; k++) {
            uint32_t *row = lvb + (size_t)spy[k] * lvb_w;
            for (int x = spx0[k]; x < spx1[k]; x++) row[x] = level;
        }
    } else {
        level = lv_rect(x0, y0, x1, y1, 0, 0) + (xb ? 1u : 0u);
        lv_rect(x0, y0, x1, y1, 1, level);
    }
    if (xb) {
        if (level >= caplrect) {
            uint32_t n = caplrect ? caplrect : 64;
            while (n <= level) n *= 2;
            lrect = realloc(lrect, n * sizeof *lrect);
            for (uint32_t i = caplrect; i < n; i++) { lrect[i].x0 = lrect[i].y0 = INT_MAX; lrect[i].x1 = lrect[i].y1 = INT_MIN; }
            caplrect = n;
        }
        const int ix0 = (int)fmaxf((float)lvx0, x0), iy0 = (int)fmaxf(0.0f, y0);
        const int ix1 = (int)fminf((float)lvx1, x1), iy1 = (int)fminf((float)lvb_h, y1);
        if (ix0 < ix1 && iy0 < iy1) {
            if (ix0 < lrect[level].x0) lrect[level].x0 = ix0;
            if (iy0 < lrect[level].y0) lrect[level].y0 = iy0;
            if (ix1 > lrect[level].x1) lrect[level].x1 = ix1;
            if (iy1 > lrect[level].y1) lrect[level].y1 = iy1;
        }
    }
    return level;
}
/* the frame's first shader-blended draw: every pixel at level 0 */
static void lv_start(void) {
    if (lvb_w != tw_ || lvb_h != th_) { free(lvb); lvb_w = tw_; lvb_h = th_; lvb = malloc((size_t)tw_ * th_ * sizeof *lvb); }
    memset(lvb, 0, (size_t)lvb_w * lvb_h * sizeof *lvb);
    for (uint32_t i = 0; i < caplrect; i++) { lrect[i].x0 = lrect[i].y0 = INT_MAX; lrect[i].x1 = lrect[i].y1 = INT_MIN; }
    xany = 1;
}
static float bx0(const PortHalVertex *v, int n) { float m = v[0].x; for (int i = 1; i < n; i++) m = fminf(m, v[i].x); return floorf(m) - 1.0f; }
static float by0(const PortHalVertex *v, int n) { float m = v[0].y; for (int i = 1; i < n; i++) m = fminf(m, v[i].y); return floorf(m) - 1.0f; }
static float bx1(const PortHalVertex *v, int n) { float m = v[0].x; for (int i = 1; i < n; i++) m = fmaxf(m, v[i].x); return ceilf(m) + 2.0f; }
static float by1(const PortHalVertex *v, int n) { float m = v[0].y; for (int i = 1; i < n; i++) m = fmaxf(m, v[i].y); return ceilf(m) + 2.0f; }

typedef struct { uint32_t first, n, level; } LvPrim;   /* a primitive's vertices in the batch's output, its level */
static LvPrim *lvp; static uint32_t caplvp;
static GpuVtx *lvtmp; static uint32_t caplvtmp;
static uint32_t *lvcnt; static uint32_t caplvcnt;

/* P199 texture filter of a native (rules 0) textured batch. 2D: sprites, and triangles with one q on all three
 * vertices (the fighters, HUD and menus); a batch with any other triangle is 3D (the stage models). Scale2x needs a
 * target above 1x, else it is NEAREST. */
static void video_filter(PortHalBatch *b) {
    int f, poly = 0;
    draw_hi = NULL;
    if (b->state.rules || !b->state.texture || b->state.texture >= MAX_TEX || !tex[b->state.texture].t) return;
    if (!(tfilter[0] | tfilter[1]) && !(tex[b->state.texture].pctx && scale > 1.0f)) return;
    if (b->prim == PORT_HAL_TRIANGLES)
        for (uint32_t i = 0; i + 2 < b->count && !poly; i += 3)
            poly = b->vertices[i].q != b->vertices[i + 1].q || b->vertices[i].q != b->vertices[i + 2].q;
    if ((f = tfilter[poly]) != 0) b->state.linear = f == PORT_TF_BILINEAR;
    if (scale > 1.0f && (draw_hi = tex_pk((int)b->state.texture, f < PORT_TF_SCALE2X ? 0 : f - PORT_TF_SCALE2X + 1)) != NULL) {
        b->state.tex_scale = (uint8_t)tex[b->state.texture].pops->scale;   /* P198: a pack needs a target above 1x too */
        return;
    }
    if (f >= PORT_TF_SCALE2X && scale > 1.0f) {
        int k = f == PORT_TF_SCALE4X ? 4 : 2;
        while (k > 1 && !tex_hi((int)b->state.texture, k)) k /= 2;
        b->state.tex_scale = (uint8_t)k;
        if (k > 1) draw_hi = tex[b->state.texture].hi[k == 4];
    }
}

static void s_draw(const PortHalBatch *batch) {
    PortHalBatch fb = *batch;
    const PortHalBatch *b = &fb;
    video_filter(&fb);
    const int tri = b->prim == PORT_HAL_TRIANGLES && b->state.rules == 1;
    const int ntri = b->prim == PORT_HAL_TRIANGLES && b->state.rules == 0 && b->state.texel_floor == 3;
    const int nex = ntri && !fast_math && scale == 1.0f && scale_y == 1.0f;   /* P175: snap 5 */
    uint32_t need = b->prim == PORT_HAL_SPRITES || tri || nex ? b->count / (tri || nex ? 3 : 2) * 6 : b->count;
    if ((vused + need) * sizeof(GpuVtx) > VBUF_BYTES) return;
    GpuVtx *o = vmap + vused;
    const int stq = b->prim == PORT_HAL_SPRITES && b->state.rules == 1 && b->state.texel_floor && b->state.texture &&
                    b->state.texture < MAX_TEX && tex[b->state.texture].t;
    const int xb = needs_xblend(b);
    /* P171: native bilinear sprite (texel_floor 2): at 1x the shader repeats sprite() + sample() (snap 4) from the
       flat sx = (x0, x1, u0, u1), sy = (y0, y1, v0, v1); otherwise the half-pixel shift gpu_sprite() used to apply */
    const int nat = b->prim == PORT_HAL_SPRITES && b->state.rules == 0 && b->state.texel_floor == 2;
    const int nat_exact = nat && !fast_math && scale == 1.0f && scale_y == 1.0f;
    const int snap = tri ? 3 : nex ? 5 : stq ? 2 : nat_exact ? 4 : b->prim == PORT_HAL_SPRITES && b->state.rules == 1 && !b->state.texel_floor;
    if (xb && !xany) lv_start();
    if (xany) {
        lvx0 = (int)fmaxf(0.0f, floorf(b->state.sx0 * scale));
        lvx1 = (int)fminf((float)lvb_w, ceilf((b->state.sx1 + 1) * scale));
    }
    const int lv = xany;   /* P197: levels from the frame's first shader-blended draw on */
    const uint32_t np_max = b->count / (b->prim == PORT_HAL_SPRITES ? 2 : 3);
    if (lv && np_max > caplvp) { caplvp = np_max * 2; lvp = realloc(lvp, caplvp * sizeof *lvp); }
    /* with levels the vertices go to host memory first: the mapped transfer buffer is slow to read back */
    if (lv && need > caplvtmp) { caplvtmp = need * 2; lvtmp = realloc(lvtmp, caplvtmp * sizeof *lvtmp); }
    if (lv) o = lvtmp;
    GpuVtx *const base = o;
    uint32_t np = 0;
#define LV_ADD(nv, lvl) do { lvp[np].first = (uint32_t)(o - base) - (nv); lvp[np].n = (nv); lvp[np].level = (lvl); np++; } while (0)
    if (b->prim == PORT_HAL_SPRITES) {
        for (uint32_t i = 0; i + 1 < b->count; i += 2) {
            const PortHalVertex *a = &b->vertices[i], *c = &b->vertices[i + 1];
            uint32_t level = 0;
            if (lv) level = xb ? lv_prim(1, NULL, floorf(fminf(a->x, c->x)), floorf(fminf(a->y, c->y)), ceilf(fmaxf(a->x, c->x)), ceilf(fmaxf(a->y, c->y)))
                               : lv_prim(0, NULL, bx0(a, 2), by0(a, 2), bx1(a, 2), by1(a, 2));
            const uint8_t col[4] = { c->r, c->g, c->b, c->a };   /* sprite colour and Z come from the second vertex */
            PortHalVertex p[4] = { *a, *c, *a, *c };
            p[0].z = p[1].z = p[2].z = p[3].z = c->z;
            p[1].x = c->x; p[1].y = a->y; p[2].x = a->x; p[2].y = c->y;
            float u0 = a->u, v0 = a->v, u1 = c->u, v1 = c->v;
            GpuVtx *q0 = o;
            if (nat && !nat_exact && b->state.wrap_u == 2) {   /* P167 region sprite: texels -> the uploaded region */
                float rw = (float)(b->state.umax - b->state.umin + 1), rh = (float)(b->state.vmax - b->state.vmin + 1);
                u0 = (u0 - b->state.umin) / rw; u1 = (u1 - b->state.umin) / rw;
                v0 = (v0 - b->state.vmin) / rh; v1 = (v1 - b->state.vmin) / rh;
            }
            if (scale != 1.0f && b->state.rules == 0) {
                /* P199: above 1x the edges are drawn where they are. The half pixel is the 1x rule (a pixel is drawn
                   when its corner is inside); scaled up it would leave the left and top half pixel bare. */
                if (a->pad[0]) {
                    const float du = (u1 - u0) * 0.5f / (c->x - a->x), dv = (v1 - v0) * 0.5f / (c->y - a->y);
                    for (int k = 0; k < 4; k++) { p[k].x -= 0.5f; p[k].y -= 0.5f; }
                    u0 -= du; v0 -= dv; u1 -= du; v1 -= dv;
                }
            } else if (nat) {
                float du = (u1 - u0) * 0.5f / (c->x - a->x), dv = (v1 - v0) * 0.5f / (c->y - a->y);
                for (int k = 0; k < 4; k++) { p[k].x += 0.5f; p[k].y += 0.5f; }
                u0 += du; v0 += dv; u1 += du; v1 += dv;
            }
            emit(o++, &p[0], u0, v0, col); emit(o++, &p[1], u1, v0, col); emit(o++, &p[2], u0, v1, col);
            emit(o++, &p[1], u1, v0, col); emit(o++, &p[3], u1, v1, col); emit(o++, &p[2], u0, v1, col);
            if (nat_exact) {
                const float sx[4] = { a->x, c->x, a->u, c->u }, sy[4] = { a->y, c->y, a->v, c->v };
                for (int k = 0; k < 6; k++) { memcpy(q0[k].sx, sx, sizeof sx); memcpy(q0[k].sy, sy, sizeof sy); }
            }
            if (stq) {
                float sx[4], sy[4];
                stq_axis(sx, a->x, c->x, u0, u1, gs_tex_w(&b->state));
                stq_axis(sy, a->y, c->y, v0, v1, gs_tex_h(&b->state));
                for (int k = 0; k < 6; k++) { memcpy(q0[k].sx, sx, sizeof sx); memcpy(q0[k].sy, sy, sizeof sy); }
            }
            if (lv) LV_ADD(6, level);
        }
    } else if (tri) {
        GpuVtx *o0 = o;
        for (uint32_t i = 0; i + 2 < b->count; i += 3) {
            const PortHalVertex *v = &b->vertices[i];
            if (!tri_exact(o, v, &b->state)) continue;
            o += 6;
            if (lv) LV_ADD(6, lv_prim(0, NULL, bx0(v, 3), by0(v, 3), bx1(v, 3), by1(v, 3)));
        }
        need = (uint32_t)(o - o0);
        if (!need) return;
    } else {
        for (uint32_t i = 0; i < b->count; i++) {
            const PortHalVertex *v = &b->vertices[i];
            uint32_t level = 0;
            if (lv && i % 3 == 0 && i + 2 < b->count)
                level = xb && nex ? lv_prim(1, v, bx0(v, 3), by0(v, 3), bx1(v, 3), by1(v, 3)) : lv_prim(xb, NULL, bx0(v, 3), by0(v, 3), bx1(v, 3), by1(v, 3));
            if (nex) {
                if (i % 3 == 0 && i + 2 < b->count) { tri_native(o, v); o += 6; if (lv) LV_ADD(6, level); }
                continue;
            }
            if (lv && i % 3 == 0 && i + 2 < b->count) { lvp[np].first = (uint32_t)(o - base); lvp[np].n = 3; lvp[np].level = level; np++; }
            PortHalVertex pv = *v;
            if (ntri) {   /* P175 fallback (scaled or fast maths): s * q, t * q interpolated, z / zscale */
                pv.u = v->u * v->q; pv.v = v->v * v->q;
                if (b->state.wrap_u == 2) {   /* P167 region: texels of the whole texture -> the uploaded region */
                    pv.u = (v->u - b->state.umin) / (float)(b->state.umax - b->state.umin + 1) * v->q;
                    pv.v = (v->v - b->state.vmin) / (float)(b->state.vmax - b->state.vmin + 1) * v->q;
                }
                pv.z = b->state.zscale > 0 ? v->z / b->state.zscale : v->z;
            }
            const uint8_t col[4] = { v->r, v->g, v->b, v->a };
            emit(o++, &pv, pv.u, pv.v, col);
        }
    }
#undef LV_ADD
    uint32_t lo = UINT32_MAX, hi = 0;
    for (uint32_t k = 0; k < np; k++) { lo = lvp[k].level < lo ? lvp[k].level : lo; hi = lvp[k].level > hi ? lvp[k].level : hi; }
    if (!np || lo == hi) {   /* one level: the batch as it is */
        if (lv) memcpy(vmap + vused, lvtmp, need * sizeof *lvtmp);
        push_dq(&b->state, vused, need, snap, xb, np ? lo : 0);
        vused += need;
        return;
    }
    /* P197: the primitives regrouped by level (queue order kept within a level), one entry per level. The trailing
       vertices of an incomplete triangle draw nothing and are dropped. */
    const uint32_t range = hi - lo + 1;
    if (range + 1 > caplvcnt) { caplvcnt = (range + 1) * 2; lvcnt = realloc(lvcnt, caplvcnt * sizeof *lvcnt); }
    memset(lvcnt, 0, (range + 1) * sizeof *lvcnt);
    for (uint32_t k = 0; k < np; k++) lvcnt[lvp[k].level - lo + 1] += lvp[k].n;
    for (uint32_t r = 1; r <= range; r++) lvcnt[r] += lvcnt[r - 1];   /* lvcnt[r] = first vertex of level lo + r */
    const uint32_t total = lvcnt[range];
    for (uint32_t r = 0; r < range; r++)
        push_dq(&b->state, vused + lvcnt[r], (r + 1 < range ? lvcnt[r + 1] : total) - lvcnt[r], snap, xb, lo + r);
    for (uint32_t k = 0; k < np; k++) {
        uint32_t *at = &lvcnt[lvp[k].level - lo];
        memcpy(vmap + vused + *at, lvtmp + lvp[k].first, lvp[k].n * sizeof *lvtmp);
        *at += lvp[k].n;
    }
    vused += total;
}

static void s_end_frame(uint32_t *out, int *ow, int *oh) {
    SDL_UnmapGPUTransferBuffer(dev, vup);
    SDL_GPUCopyPass *cp = SDL_BeginGPUCopyPass(cmd);
    SDL_GPUTransferBufferLocation src = { vup, 0 };
    SDL_GPUBufferRegion dst = { vbuf, 0, vused * (Uint32)sizeof(GpuVtx) };
    if (vused) SDL_UploadToGPUBuffer(cp, &src, &dst, true);
    SDL_EndGPUCopyPass(cp);

    SDL_GPUColorTargetInfo cti = {0};
    cti.texture = rt;
    cti.clear_color.r = (s_clear_rgba & 0xFF) / 255.0f; cti.clear_color.g = ((s_clear_rgba >> 8) & 0xFF) / 255.0f;
    cti.clear_color.b = ((s_clear_rgba >> 16) & 0xFF) / 255.0f; cti.clear_color.a = fminf(1.0f, (s_clear_rgba >> 24) / 128.0f);
    cti.load_op = s_clear ? SDL_GPU_LOADOP_CLEAR : SDL_GPU_LOADOP_LOAD;
    cti.store_op = SDL_GPU_STOREOP_STORE;
    SDL_GPUDepthStencilTargetInfo dti = {0};
    /* Z persists across frames and passes like the GS Z buffer; only flClear / the flip clear reset it. */
    dti.texture = depth; dti.clear_depth = 0.0f; dti.load_op = s_depth_valid ? SDL_GPU_LOADOP_LOAD : SDL_GPU_LOADOP_CLEAR;
    dti.store_op = SDL_GPU_STOREOP_STORE;
    dti.stencil_load_op = SDL_GPU_LOADOP_DONT_CARE; dti.stencil_store_op = SDL_GPU_STOREOP_DONT_CARE;
    s_depth_valid = true;
    pass = SDL_BeginGPURenderPass(cmd, &cti, 1, &dti);
    SDL_GPUBufferBinding vb = { vbuf, 0 };
    SDL_BindGPUVertexBuffers(pass, 0, &vb, 1);
    VertUni vu = { 1.0f / vw, 1.0f / vh, 0, 0 };
    SDL_PushGPUVertexUniformData(cmd, 0, &vu, sizeof vu);
    SDL_GPUGraphicsPipeline *bound = NULL;
    /* P197: entries in level order (stable), so queue order holds within a level */
    static uint32_t *ord, capord, *lstart, caplstart;
    if (ndq > capord) { capord = ndq * 2; ord = realloc(ord, capord * sizeof *ord); }
    if (maxlevel + 2 > caplstart) { caplstart = (maxlevel + 2) * 2; lstart = realloc(lstart, caplstart * sizeof *lstart); }
    if (maxlevel) {
        memset(lstart, 0, (maxlevel + 2) * sizeof *lstart);
        for (uint32_t i = 0; i < ndq; i++) lstart[dq[i].level + 1]++;
        for (uint32_t l = 1; l <= maxlevel + 1; l++) lstart[l] += lstart[l - 1];
        for (uint32_t i = 0; i < ndq; i++) ord[lstart[dq[i].level]++] = i;
    } else for (uint32_t i = 0; i < ndq; i++) ord[i] = i;
    uint32_t cur = 0;
    for (uint32_t oi = 0; oi < ndq; oi++) {
        const Deferred *d = &dq[ord[oi]];
        const PortHalState *st = &d->st;
        if (d->level != cur && (cur = d->level) < caplrect && lrect[cur].x0 < lrect[cur].x1 && lrect[cur].y0 < lrect[cur].y1) {
            /* P171: the target so far, for the shader's Cd / Ad (P197: once per level, only the pixels it reads) */
            SDL_EndGPURenderPass(pass);
            SDL_GPUCopyPass *xc = SDL_BeginGPUCopyPass(cmd);
            SDL_GPUTextureLocation xs = { rt, 0, 0, (Uint32)lrect[cur].x0, (Uint32)lrect[cur].y0, 0 };
            SDL_GPUTextureLocation xd = { rtc, 0, 0, (Uint32)lrect[cur].x0, (Uint32)lrect[cur].y0, 0 };
            SDL_CopyGPUTextureToTexture(xc, &xs, &xd, (Uint32)(lrect[cur].x1 - lrect[cur].x0), (Uint32)(lrect[cur].y1 - lrect[cur].y0), 1, false);
            SDL_EndGPUCopyPass(xc);
            cti.load_op = SDL_GPU_LOADOP_LOAD; dti.load_op = SDL_GPU_LOADOP_LOAD;
            pass = SDL_BeginGPURenderPass(cmd, &cti, 1, &dti);
            SDL_BindGPUVertexBuffers(pass, 0, &vb, 1);
            SDL_PushGPUVertexUniformData(cmd, 0, &vu, sizeof vu);
            bound = NULL;
            xruns++;
        }
        if (!d->p) continue;
        if (d->p != bound) { SDL_BindGPUGraphicsPipeline(pass, d->p); bound = d->p; }
        if (st->blend && st->blend_c == 2) {
            float f = fminf(1.0f, st->blend_fix / 128.0f);
            SDL_FColor bc = { f, f, f, f };
            SDL_SetGPUBlendConstants(pass, bc);
        }
        SDL_Rect sc = { (int)floorf(st->sx0 * scale), (int)floorf(st->sy0 * scale_y),
                        (int)ceilf((st->sx1 - st->sx0 + 1) * scale), (int)ceilf((st->sy1 - st->sy0 + 1) * scale_y) };
        if (sc.x < 0) { sc.w += sc.x; sc.x = 0; }
        if (sc.y < 0) { sc.h += sc.y; sc.y = 0; }
        if (sc.x + sc.w > tw_) sc.w = tw_ - sc.x;
        if (sc.y + sc.h > th_) sc.h = th_ - sc.y;
        if (sc.w <= 0 || sc.h <= 0) continue;
        SDL_SetGPUScissor(pass, &sc);
        SDL_GPUTexture *t = (st->texture && st->texture < MAX_TEX && tex[st->texture].t) ? tex[st->texture].t : dummy;
        const int hi = d->hi && t != dummy;   /* P199 Scale2x copy, P198 pack image: sized as the original */
        const int ts_ = st->tex_scale > 1 && t != dummy ? st->tex_scale : 1;   /* P141 upscaled texture */
        if (hi) t = d->hi;
        SDL_GPUTextureSamplerBinding tsb[2] = { { t, samp[st->linear && !st->rules ? 1 : 0][st->clamp_u][st->clamp_v] },
                                                { d->xblend ? rtc : dummy, samp[0][1][1] } };
        if (d->sprite == 4 || d->sprite == 5) tsb[0].sampler = samp[0][st->clamp_u][st->clamp_v];   /* snap 4/5 take their own taps */
        SDL_BindGPUFragmentSamplers(pass, 0, tsb, 2);
        FragUni fu = { st->texture != 0, st->tfx, st->tcc, st->atst, st->aref, st->afail, st->perspective, d->sprite,
                        (float)(t == dummy ? 1 : tex[st->texture].w / (hi ? 1 : ts_)), (float)(t == dummy ? 1 : tex[st->texture].h / (hi ? 1 : ts_)), st->linear ? (st->rules ? 2.f : 1.f) : 0.f,
                        0.01f, { st->fog_r, st->fog_g, st->fog_b, st->fog ? 1.f : 0.f }, 0, 1.0f / scale,
                        d->sprite == 5 ? st->zscale : 1.0f / zrange(st), 1.0f / scale_y,
                        st->rules || d->sprite == 4 || d->sprite == 5 ? st->wrap_u : -1, st->rules || d->sprite == 4 || d->sprite == 5 ? st->wrap_v : -1, st->umin, st->umax, st->vmin, st->vmax, ts_, fast_math,
                        d->xblend, st->blend_a, st->blend_b, st->blend_c, st->blend_d, st->blend_fix, 0, 0 };
        SDL_PushGPUFragmentUniformData(cmd, 0, &fu, sizeof fu);
        SDL_DrawGPUPrimitives(pass, d->count, 1, d->first, 0);
    }
    SDL_EndGPURenderPass(pass);
    { static int st_ = -1; if (st_ < 0) st_ = getenv("PORT_HAL_XBLEND_STATS") != NULL;
      if (st_ && xruns) fprintf(stderr, "[hal-sdl3] shader-blend copies this frame: %lu\n", xruns); xruns = 0; }
    const int rw = rb_virtual ? vw : tw_, rh = rb_virtual ? vh : th_;
    if (out) {
        if (rb_virtual && rbt) {
            SDL_GPUBlitInfo bi = {0};
            bi.source.texture = rt; bi.source.w = (Uint32)tw_; bi.source.h = (Uint32)th_;
            bi.destination.texture = rbt; bi.destination.w = (Uint32)vw; bi.destination.h = (Uint32)vh;
            bi.load_op = SDL_GPU_LOADOP_DONT_CARE; bi.filter = SDL_GPU_FILTER_LINEAR;
            SDL_BlitGPUTexture(cmd, &bi);
        }
        SDL_GPUCopyPass *rp = SDL_BeginGPUCopyPass(cmd);
        SDL_GPUTextureRegion r = { rb_virtual && rbt ? rbt : rt, 0, 0, 0, 0, 0, (Uint32)rw, (Uint32)rh, 1 };
        SDL_GPUTextureTransferInfo ti = { rdback, 0, (Uint32)rw, (Uint32)rh };
        SDL_DownloadFromGPUTexture(rp, &r, &ti);
        SDL_EndGPUCopyPass(rp);
    }
    if (win) {
        SDL_GPUTexture *sw = NULL; Uint32 sw_w, sw_h;
        track_window();
        if (SDL_WaitAndAcquireGPUSwapchainTexture(cmd, win, &sw, &sw_w, &sw_h) && sw) {
            SDL_GPUBlitInfo bi = {0};
            int r[4];
            port_gfx_fit_rect((int)sw_w, (int)sw_h, vw, vh, vo_aspect43 && vw > 640 ? 2 : vo_aspect43, vo_integer, r);   /* P205: in 448-line units */
            bi.source.texture = rt; bi.source.w = (Uint32)tw_; bi.source.h = (Uint32)th_;
            bi.destination.texture = sw; bi.destination.x = (Uint32)r[0]; bi.destination.y = (Uint32)r[1];
            bi.destination.w = (Uint32)r[2]; bi.destination.h = (Uint32)r[3];
            bi.load_op = SDL_GPU_LOADOP_CLEAR;   /* black bars */
            bi.clear_color.a = 1.0f;
            bi.filter = vo_linear || r[2] < tw_ ? SDL_GPU_FILTER_LINEAR : SDL_GPU_FILTER_NEAREST;
            if (r[2] > 0 && r[3] > 0) SDL_BlitGPUTexture(cmd, &bi);
        }
    }
    if (!out) {   /* P143: nothing to read back, so the CPU does not wait for the GPU */
        SDL_SubmitGPUCommandBuffer(cmd);
        cmd = NULL;
        return;
    }
    SDL_GPUFence *fence = SDL_SubmitGPUCommandBufferAndAcquireFence(cmd);
    SDL_WaitForGPUFences(dev, true, &fence, 1);
    SDL_ReleaseGPUFence(dev, fence);
    cmd = NULL;
    if (out) {
        const uint8_t *p = SDL_MapGPUTransferBuffer(dev, rdback, false);
        for (int i = 0; i < rw * rh; i++) {
            uint32_t a = (uint32_t)lroundf(p[i * 4 + 3] * 128.0f / 255.0f);
            out[i] = (uint32_t)p[i * 4] | (uint32_t)p[i * 4 + 1] << 8 | (uint32_t)p[i * 4 + 2] << 16 | a << 24;
        }
        SDL_UnmapGPUTransferBuffer(dev, rdback);
        if (ow) *ow = rw;
        if (oh) *oh = rh;
    }
}

/* P143: the GPU field weave and the device for presenting. port_hal_sdl3_store keeps a drawn field (the render
 * target's top-left fw x fh virtual pixels at the integer render scale) per frame buffer; port_hal_sdl3_weave copies
 * the displayed one into the slot of its parity; mode 0 weaves it with the other parity, 1 is the P58 motion-adaptive
 * weave, 2 returns the field alone. The result stays on the GPU. */

void *port_hal_sdl3_device(void) { return dev; }

static int weave_init(void) {
    if (wpipe) return 1;
    if (!(SDL_GetGPUShaderFormats(dev) & SDL_GPU_SHADERFORMAT_MSL)) return 0;   /* no SPIR-V weave built (P143) */
    SDL_GPUShaderCreateInfo ci = {0};
    ci.format = SDL_GPU_SHADERFORMAT_MSL; ci.code = (const Uint8 *)port_hal_weave_msl; ci.code_size = strlen(port_hal_weave_msl);
    ci.stage = SDL_GPU_SHADERSTAGE_VERTEX; ci.entrypoint = "weave_vs";
    wvs = SDL_CreateGPUShader(dev, &ci);
    ci.stage = SDL_GPU_SHADERSTAGE_FRAGMENT; ci.entrypoint = "weave_fs"; ci.num_samplers = 2; ci.num_uniform_buffers = 1;
    wfs = SDL_CreateGPUShader(dev, &ci);
    if (!wvs || !wfs) { fprintf(stderr, "[hal-sdl3] weave shader: %s\n", SDL_GetError()); return 0; }
    SDL_GPUColorTargetDescription ctd = {0};
    ctd.format = SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM;
    SDL_GPUGraphicsPipelineCreateInfo pci = {0};
    pci.vertex_shader = wvs; pci.fragment_shader = wfs;
    pci.primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;
    pci.rasterizer_state.fill_mode = SDL_GPU_FILLMODE_FILL; pci.rasterizer_state.cull_mode = SDL_GPU_CULLMODE_NONE;
    pci.target_info.color_target_descriptions = &ctd; pci.target_info.num_color_targets = 1;
    wpipe = SDL_CreateGPUGraphicsPipeline(dev, &pci);
    SDL_GPUSamplerCreateInfo sci = {0};
    sci.address_mode_u = sci.address_mode_v = sci.address_mode_w = SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE;
    wsamp = SDL_CreateGPUSampler(dev, &sci);
    if (!wpipe || !wsamp) { fprintf(stderr, "[hal-sdl3] weave pipeline: %s\n", SDL_GetError()); return 0; }
    return 1;
}

/* (Re)create the field textures for a pw x ph field; 0 on failure. */
static int field_textures(int pw, int ph) {
    if (pw == fpw && ph == fph) return 1;
    {
        for (int i = 0; i < 2; i++) { if (fieldtex[i]) SDL_ReleaseGPUTexture(dev, fieldtex[i]); fieldtex[i] = NULL; field_ok[i] = 0; }
        for (int i = 0; i < 4; i++) { if (store[i]) SDL_ReleaseGPUTexture(dev, store[i]); store[i] = NULL; store_ok[i] = 0; }
        if (wout) SDL_ReleaseGPUTexture(dev, wout);
        wout = NULL;
        SDL_GPUTextureCreateInfo tci = {0};
        tci.type = SDL_GPU_TEXTURETYPE_2D; tci.format = SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM; tci.layer_count_or_depth = 1; tci.num_levels = 1;
        tci.usage = SDL_GPU_TEXTUREUSAGE_SAMPLER; tci.width = (Uint32)pw; tci.height = (Uint32)ph;
        fieldtex[0] = SDL_CreateGPUTexture(dev, &tci); fieldtex[1] = SDL_CreateGPUTexture(dev, &tci);
        for (int i = 0; i < 4; i++) store[i] = SDL_CreateGPUTexture(dev, &tci);
        tci.usage = SDL_GPU_TEXTUREUSAGE_SAMPLER | SDL_GPU_TEXTUREUSAGE_COLOR_TARGET; tci.height = (Uint32)ph * (scale_y > scale * 1.5f ? 1 : 2);
        wout = SDL_CreateGPUTexture(dev, &tci);
        if (!fieldtex[0] || !fieldtex[1] || !wout || !store[3]) { fprintf(stderr, "[hal-sdl3] field textures: %s\n", SDL_GetError()); fpw = fph = 0; return 0; }
        fpw = pw; fph = ph;
    }
    return 1;
}

/* Keep the frame just drawn (the render target's top-left field) in store slot 0..3, e.g. per frame buffer. */
int port_hal_sdl3_store(int slot, int fw, int fh) {
    const int pw = (int)lroundf(fw * scale), ph = (int)lroundf(fh * scale_y);
    if (!dev || slot < 0 || slot > 3 || fw <= 0 || fh <= 0 || pw > tw_ || ph > th_ || !field_textures(pw, ph)) return 0;
    SDL_GPUCommandBuffer *c = SDL_AcquireGPUCommandBuffer(dev);
    SDL_GPUCopyPass *cp = SDL_BeginGPUCopyPass(c);
    SDL_GPUTextureLocation src = { rt, 0, 0, 0, 0, 0 }, dst = { store[slot], 0, 0, 0, 0, 0 };
    SDL_CopyGPUTextureToTexture(cp, &src, &dst, (Uint32)pw, (Uint32)ph, 1, false);
    SDL_EndGPUCopyPass(cp);
    SDL_SubmitGPUCommandBuffer(c);
    store_ok[slot] = 1;
    return 1;
}

void *port_hal_sdl3_weave(int slot, int fw, int fh, int parity, int mode, int *ow, int *oh) {
    const int n = (int)lroundf(scale), pw = (int)lroundf(fw * scale), ph = (int)lroundf(fh * scale_y), prog = scale_y > scale * 1.5f;
    parity &= 1;
    if (!dev || slot < 0 || slot > 3 || pw != fpw || ph != fph || !store_ok[slot] || (mode != 2 && !weave_init())) return NULL;
    SDL_GPUCommandBuffer *c = SDL_AcquireGPUCommandBuffer(dev);
    SDL_GPUCopyPass *cp = SDL_BeginGPUCopyPass(c);
    SDL_GPUTextureLocation src = { store[slot], 0, 0, 0, 0, 0 }, dst = { fieldtex[parity], 0, 0, 0, 0, 0 };
    SDL_CopyGPUTextureToTexture(cp, &src, &dst, (Uint32)pw, (Uint32)ph, 1, false);
    SDL_EndGPUCopyPass(cp);
    field_ok[parity] = 1;
    if (mode == 2) { SDL_SubmitGPUCommandBuffer(c); *ow = pw; *oh = ph; return fieldtex[parity]; }
    SDL_GPUColorTargetInfo cti = {0};
    cti.texture = wout; cti.load_op = SDL_GPU_LOADOP_DONT_CARE; cti.store_op = SDL_GPU_STOREOP_STORE;
    SDL_GPURenderPass *rp = SDL_BeginGPURenderPass(c, &cti, 1, NULL);
    SDL_BindGPUGraphicsPipeline(rp, wpipe);
    SDL_GPUTextureSamplerBinding tsb[2] = { { fieldtex[parity], wsamp }, { field_ok[parity ^ 1] ? fieldtex[parity ^ 1] : fieldtex[parity], wsamp } };
    SDL_BindGPUFragmentSamplers(rp, 0, tsb, 2);
    const int32_t wu[8] = { n, parity, mode == 1, fh, field_ok[parity ^ 1], prog, mode, 0 };
    SDL_PushGPUFragmentUniformData(c, 0, wu, sizeof wu);
    SDL_DrawGPUPrimitives(rp, 3, 1, 0, 0);
    SDL_EndGPURenderPass(rp);
    SDL_SubmitGPUCommandBuffer(c);
    *ow = pw; *oh = prog ? ph : ph * 2;
    return wout;
}

/* P143: read an R8G8B8A8 GPU texture back (dumps and tests; waits for the GPU). */
int port_hal_sdl3_download(void *texture, int w, int h, uint32_t *out) {
    if (!dev || !texture || w <= 0 || h <= 0 || !out) return 0;
    SDL_GPUTransferBufferCreateInfo ci = { SDL_GPU_TRANSFERBUFFERUSAGE_DOWNLOAD, (Uint32)(w * h * 4), 0 };
    SDL_GPUTransferBuffer *tb = SDL_CreateGPUTransferBuffer(dev, &ci);
    if (!tb) return 0;
    SDL_GPUCommandBuffer *c = SDL_AcquireGPUCommandBuffer(dev);
    SDL_GPUCopyPass *cp = SDL_BeginGPUCopyPass(c);
    SDL_GPUTextureRegion r = { (SDL_GPUTexture *)texture, 0, 0, 0, 0, 0, (Uint32)w, (Uint32)h, 1 };
    SDL_GPUTextureTransferInfo ti = { tb, 0, (Uint32)w, (Uint32)h };
    SDL_DownloadFromGPUTexture(cp, &r, &ti);
    SDL_EndGPUCopyPass(cp);
    SDL_GPUFence *f = SDL_SubmitGPUCommandBufferAndAcquireFence(c);
    SDL_WaitForGPUFences(dev, true, &f, 1);
    SDL_ReleaseGPUFence(dev, f);
    memcpy(out, SDL_MapGPUTransferBuffer(dev, tb, false), (size_t)w * h * 4);
    SDL_UnmapGPUTransferBuffer(dev, tb);
    SDL_ReleaseGPUTransferBuffer(dev, tb);
    return 1;
}

/* P208: draws are only recorded until s_end_frame, so between frames the target holds the last one presented. */
void *port_hal_sdl3_last_frame(int *w, int *h) {
    if (!dev || !rt || !s_depth_valid) return NULL;
    *w = tw_; *h = th_;
    return rt;
}

/* P199: the Options VIDEO settings. Between frames only. The target is remade at n times the virtual size (the
 * picture so far carried over, as the next frame may load it); the caller's readback keeps the virtual size. */
int port_hal_sdl3_set_video(int n, int filter_2d, int filter_3d) {
    if (!dev || cmd || n < 1 || n > 5) return 0;
    if (tfilter[0] != filter_2d || tfilter[1] != filter_3d) for (int i = 1; i < MAX_TEX; i++) drop_pk(i);   /* P198: made for the old filter */
    tfilter[0] = filter_2d; tfilter[1] = filter_3d;
    return port_hal_sdl3_set_width(vw, n);
}
/* P145: the same for the virtual width; a frame of another width starts black. The window follows when it had the old
 * frame's shape. */
int port_hal_sdl3_set_width(int w, int n) {
    const int old = vw;
    if (!dev || cmd || n < 1 || n > 5) return 0;
    if (w == vw && tw_ == vw * n && th_ == vh * n) return 1;
    SDL_GPUTextureCreateInfo tci = {0};
    SDL_GPUTexture *nrt, *nrtc, *nd;
    tci.type = SDL_GPU_TEXTURETYPE_2D; tci.format = SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM;
    tci.usage = SDL_GPU_TEXTUREUSAGE_COLOR_TARGET | SDL_GPU_TEXTUREUSAGE_SAMPLER;
    tci.layer_count_or_depth = 1; tci.num_levels = 1;
    tci.width = (Uint32)w; tci.height = (Uint32)vh;
    if (w != old) {
        SDL_GPUTransferBufferCreateInfo dn = { SDL_GPU_TRANSFERBUFFERUSAGE_DOWNLOAD, (Uint32)(w * vh * 4), 0 };
        SDL_GPUTransferBuffer *nb = SDL_CreateGPUTransferBuffer(dev, &dn);
        SDL_GPUTexture *nt = nb ? SDL_CreateGPUTexture(dev, &tci) : NULL;
        if (!nt) { if (nb) SDL_ReleaseGPUTransferBuffer(dev, nb); return 0; }
        SDL_ReleaseGPUTransferBuffer(dev, rdback);
        if (rbt) SDL_ReleaseGPUTexture(dev, rbt);
        rdback = nb; rbt = nt;
    }
    if (!rbt && !(rbt = SDL_CreateGPUTexture(dev, &tci))) return 0;
    tci.width = (Uint32)(w * n); tci.height = (Uint32)(vh * n);
    nrt = SDL_CreateGPUTexture(dev, &tci);
    tci.usage = SDL_GPU_TEXTUREUSAGE_SAMPLER;
    nrtc = SDL_CreateGPUTexture(dev, &tci);
    tci.format = SDL_GPU_TEXTUREFORMAT_D32_FLOAT; tci.usage = SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET;
    nd = SDL_CreateGPUTexture(dev, &tci);
    if (!nrt || !nrtc || !nd) {   /* keep the old target */
        fprintf(stderr, "[video] render scale %dx: %s\n", n, SDL_GetError());
        if (w != old) { SDL_ReleaseGPUTexture(dev, rbt); rbt = NULL; }
        if (nrt) SDL_ReleaseGPUTexture(dev, nrt);
        if (nrtc) SDL_ReleaseGPUTexture(dev, nrtc);
        if (nd) SDL_ReleaseGPUTexture(dev, nd);
        return 0;
    }
    SDL_GPUCommandBuffer *c = SDL_AcquireGPUCommandBuffer(dev);
    if (w != old) {
        SDL_GPUColorTargetInfo ct = {0};
        ct.texture = nrt; ct.clear_color.a = 1.0f; ct.load_op = SDL_GPU_LOADOP_CLEAR; ct.store_op = SDL_GPU_STOREOP_STORE;
        SDL_EndGPURenderPass(SDL_BeginGPURenderPass(c, &ct, 1, NULL));
    } else if (s_depth_valid) {
        SDL_GPUBlitInfo bi = {0};
        bi.source.texture = rt; bi.source.w = (Uint32)tw_; bi.source.h = (Uint32)th_;
        bi.destination.texture = nrt; bi.destination.w = (Uint32)(vw * n); bi.destination.h = (Uint32)(vh * n);
        bi.load_op = SDL_GPU_LOADOP_DONT_CARE; bi.filter = SDL_GPU_FILTER_LINEAR;
        SDL_BlitGPUTexture(c, &bi);
    }
    SDL_SubmitGPUCommandBuffer(c);
    SDL_ReleaseGPUTexture(dev, rt); SDL_ReleaseGPUTexture(dev, rtc); SDL_ReleaseGPUTexture(dev, depth);
    rt = nrt; rtc = nrtc; depth = nd;
    s_depth_valid = false;
    vw = w;
    tw_ = vw * n; th_ = vh * n;
    if (w != old && win && !vo_fs) {
        int ww, wh;
        if (SDL_GetWindowSize(win, &ww, &wh) && abs(ww * 3 * 640 - wh * 4 * old) < 8 * 640)
            SDL_SetWindowSize(win, (wh * 4 * w + 960) / (3 * 640), wh);
    }
    scale = scale_y = (float)n;
    rb_virtual = n > 1;
    { const char *e = getenv("CVS2_GS_EXACT"); fast_math = n > 1 && !(e && *e == '1'); }
    return 1;
}
/* P199 FIT: the smallest whole multiple of 448 lines that covers the display (3 on 1080 lines, 5 on 2160), 1 to 5.
 * PORT_DISPLAY_LINES stands in for the display (tests). */
int port_hal_sdl3_fit_scale(void) {
    const char *e = getenv("PORT_DISPLAY_LINES");
    int lines = e ? atoi(e) : 0, n;
    if (lines <= 0) {
        const SDL_DisplayMode *m = dev ? SDL_GetDesktopDisplayMode(win ? SDL_GetDisplayForWindow(win) : SDL_GetPrimaryDisplay()) : NULL;
        lines = m ? (int)lroundf(m->h * (m->pixel_density > 0 ? m->pixel_density : 1.0f)) : 448;
    }
    n = (lines + 447) / 448;
    return n < 1 ? 1 : n > 5 ? 5 : n;
}

static const PortHalGpu sdl3_gpu = {
    "sdl3-gpu", s_create, s_destroy, drv_name, s_tex_create, s_tex_update, s_tex_destroy, s_begin_frame, s_draw, s_end_frame,
};

const PortHalGpu *port_hal_gpu_sdl3(void) { return &sdl3_gpu; }
#endif
