/* P165: the host side of the module's renderer HAL imports (port/shims/host_gpu_import.c). Guest pointers are
 * offsets into the module memory; PortHalState / PortHalVertex arrays are read in place (their layout is the same
 * under ILP32 and LP64, asserted here and in the module). Served by the SDL3 GPU backend
 * (port/shims/host_gpu_sdl3.c, compiled in with -DPORT_HAVE_SDL3_GPU); without it create fails and the module keeps
 * its CPU path. A window shows each frame at end_frame; closing it ends the run (exit 0). When the backend finds no
 * GPU (no Vulkan driver) the window shows the module's CPU frames instead (nh_cpu_present, P103).
 * PORT_HAL_TRACE=N prints the first N textured batches. */
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "wasm_host.h"
#include "port_hal.h"
#include "wasm_host_texpack.h"

_Static_assert(sizeof(PortHalVertex) == 32, "PortHalVertex layout crosses the module boundary");
_Static_assert(sizeof(PortHalState) == 56 && offsetof(PortHalState, umin) == 42 && offsetof(PortHalState, tex_scale) == 51 &&
               offsetof(PortHalState, zscale) == 52,
               "PortHalState layout crosses the module boundary");

#ifdef PORT_HAVE_SDL3_GPU
#include <SDL3/SDL.h>
#endif

static const PortHalGpu *gpu;
static int windowed;

/* P196 PORT_HAL_STATS=1: every 300 frames, on stderr: frame period (median, max), host time in end_frame and in
   texture create/update (count, ms) per frame, so a slow windowed flip can be placed. */
#ifdef PORT_HAVE_SDL3_GPU
static int hs_on = -1;
static double hs_end, hs_create, hs_update, hs_period[300], hs_end_max;
static long hs_ncreate, hs_nupdate, hs_frames;
static Uint64 hs_last;
static int hs_cmp(const void *a, const void *b) { double x = *(const double *)a, y = *(const double *)b; return (x > y) - (x < y); }
static int hs(void) { if (hs_on < 0) { const char *e = getenv("PORT_HAL_STATS"); hs_on = e && *e == '1'; } return hs_on; }
static void hs_frame(double end_ms) {
    Uint64 now = SDL_GetTicksNS();
    if (hs_last) hs_period[hs_frames++] = (now - hs_last) / 1e6;
    hs_last = now; hs_end += end_ms; if (end_ms > hs_end_max) hs_end_max = end_ms;
    if (hs_frames == 300) {
        qsort(hs_period, 300, sizeof *hs_period, hs_cmp);
        fprintf(stderr, "[hal-host] period median %.2f p95 %.2f max %.2f ms; end_frame %.2f ms (max %.2f); "
                "create %.2f/frame %.2f ms; update %.2f/frame %.2f ms\n", hs_period[150], hs_period[285], hs_period[299],
                hs_end / 300, hs_end_max, hs_ncreate / 300.0, hs_create / 300, hs_nupdate / 300.0, hs_update / 300);
        hs_frames = 0; hs_end = hs_end_max = hs_create = hs_update = 0; hs_ncreate = hs_nupdate = 0;
    }
}
#define HS_T0 Uint64 hs_t0 = hs() ? SDL_GetTicksNS() : 0
#define HS_MS ((SDL_GetTicksNS() - hs_t0) / 1e6)
#else
#define HS_T0 (void)0
#endif

uint32_t *nh_gpu_last_frame(int *w, int *h);
static void *at(uint32_t off, uint64_t bytes) {
    if (!off) return NULL;
    if ((uint64_t)off + bytes > nh_mem_size()) { fprintf(stderr, "[hal-host] offset %#x + %llu outside memory\n", off, (unsigned long long)bytes); abort(); }
    return nh_mem() + off;
}

/* P199: the Options VIDEO settings (port/shims/host_options.c). A change waits for the next begin_frame, as the target
   can only be remade between frames. A target the module itself scales (PORT_GPU_SCALE) is left alone. */
#define VID_WIDE_W 854          /* P145: 640 + 2 * 107 columns, 16:9 at the 4:3 picture's pixel shape */
static int vid[4] = { 1, 0, 0, 0 }, vid_ok, vid_dirty, vid_own, vid_wide;   /* vid_wide: the target is that wide */
static const char *vid_from[2] = { "default", "default" };
#ifdef PORT_HAVE_SDL3_GPU
static void video_apply(void) {
    static const char *const f[] = { "native", "nearest", "bilinear", "scale2x", "scale4x" };
    int n = vid[0] == 6 ? port_hal_sdl3_fit_scale() : vid[0];
    vid_dirty = 0;
    if (vid_wide != vid[3]) {
        if (!port_hal_sdl3_set_width(vid[3] ? VID_WIDE_W : 640, n)) fprintf(stderr, "[video] widescreen %s not applied\n", vid[3] ? "on" : "off");
        else fprintf(stderr, "[video] widescreen %s\n", (vid_wide = vid[3]) ? "on" : "off");
    }
    if (!port_hal_sdl3_set_video(n, vid[1], vid[2])) { fprintf(stderr, "[video] render scale %dx not applied\n", n); return; }
    fprintf(stderr, "[video] render scale %dx%s (%s), textures sprite=%s,poly=%s (%s)\n", n, vid[0] == 6 ? " fit" : "", vid_from[0],
            f[vid[1]], f[vid[2]], vid_from[1]);
}
#endif
int32_t nh_hal_video(int32_t op, int32_t value) {
    if (op == 4) nh_quit("EXIT GAME on the mode select");   /* port/shims/host_options.c */
    int fit = 1;
    if (!vid_ok) { nh_video_load(vid, vid_from); vid_ok = 1; }
    if (op == 3) return vid_wide << 6;   /* each frame, after begin_frame (port/shims/host_wide.c) */
    if (op) {
        const int v[4] = { value & 0x3F, value >> 8 & 0xFF, value >> 16 & 0xFF, value >> 7 & 1 };
        if (v[0] < 1 || v[0] > 6 || v[1] > 4 || v[2] > 4) return 0;
        if (memcmp(v, vid, sizeof v)) { if (memcmp(v, vid, 3 * sizeof *v)) vid_from[0] = vid_from[1] = "Options"; memcpy(vid, v, sizeof v); vid_dirty = 1; }
        if (op == 2) nh_video_store(vid);
    }
#ifdef PORT_HAVE_SDL3_GPU
    fit = port_hal_sdl3_fit_scale();
#endif
    return vid[0] | vid_wide << 6 | vid[3] << 7 | vid[1] << 8 | vid[2] << 16 | fit << 24;
}

#ifdef PORT_HAVE_SDL3_GPU
/* Escape: a dialog asks first (the game waits while it is open); F12 quits at once. */
static void ask_quit(void) {
    static const SDL_MessageBoxButtonData b[2] = {
        { SDL_MESSAGEBOX_BUTTON_ESCAPEKEY_DEFAULT, 0, "Keep playing" },
        { SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT, 1, "Quit" } };
    SDL_MessageBoxData d = { SDL_MESSAGEBOX_INFORMATION, SDL_GetKeyboardFocus(), "Capcom vs. SNK 2", "Quit the game?", 2, b, NULL };
    int id = 0;
    nh_hold_watchdog(1);
    if (!SDL_ShowMessageBox(&d, &id)) fprintf(stderr, "[hal-host] quit dialog: %s\n", SDL_GetError());
    nh_hold_watchdog(0);
    if (id == 1) nh_quit("Escape, confirmed");
}

static void pump_events(void) {
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
        if (e.type == SDL_EVENT_QUIT || e.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED) { fprintf(stderr, "[hal-host] window closed\n"); exit(0); }
        if (e.type == SDL_EVENT_KEY_DOWN && !e.key.repeat && e.key.scancode == SDL_SCANCODE_F12) nh_quit("F12");
        if (e.type == SDL_EVENT_KEY_DOWN && !e.key.repeat && e.key.scancode == SDL_SCANCODE_ESCAPE) { ask_quit(); continue; }
        if (e.type == SDL_EVENT_WINDOW_FOCUS_GAINED || e.type == SDL_EVENT_WINDOW_FOCUS_LOST)
            fprintf(stderr, "[video] keyboard focus %s at %.1f s\n", e.type == SDL_EVENT_WINDOW_FOCUS_GAINED ? "gained" : "lost", SDL_GetTicks() / 1000.0);
        if (e.type == SDL_EVENT_KEY_DOWN) port_hal_sdl3_key((int)e.key.key, (int)e.key.mod, e.key.repeat);   /* P205 */
    }
}
#endif

/* P103: each frame of the CPU path, when its window is open */
static int cpu_window;
void nh_cpu_present(const void *rgba, int w, int h) {
#ifdef PORT_HAVE_SDL3_GPU
    if (!cpu_window) return;
    port_hal_sdl3_cpu_present(rgba, w, h);
    pump_events();
#else
    (void)rgba; (void)w; (void)h;
#endif
}

uint32_t nh_hal_create(int32_t w, int32_t h, float scale, float scale_y, int32_t headless) {
    PortHalTargetDesc d = { w, h, scale, scale_y, headless != 0, "Capcom vs. SNK 2 (native)" };
    if (gpu) return 1;
    gpu = port_hal_gpu_sdl3();
    if (!gpu) { fprintf(stderr, "[hal-host] no GPU backend in this executable\n"); return 0; }
    if (!gpu->create(&d)) {
        gpu->destroy();   /* what a half-made backend holds, its window too */
        gpu = NULL;
#ifdef PORT_HAVE_SDL3_GPU
        if (!headless && !cpu_window) {
            nh_no_gpu_notice();
            windowed = cpu_window = port_hal_sdl3_cpu_window(d.window_title);
            if (!cpu_window) nh_no_window();
        }
#endif
        return 0;
    }
    windowed = !headless;
    vid_own = scale == 1.0f && (scale_y == 0.0f || scale_y == 1.0f);
    nh_hal_video(0, 0);
    vid_dirty = 1;
    {   /* P198 */
        const char *save = getenv("PORT_SAVE_DIR");
        if (save && *save) texpack_load(save, getenv("CVS2_PLUGIN_DIR"));
    }
    fprintf(stderr, "[hal-host] %s (%s) %dx%d scale %.2f%s\n", gpu->name, gpu->driver(), w, h, scale, headless ? " headless" : "");
    return 1;
}
void nh_hal_destroy(void) { if (gpu) gpu->destroy(); gpu = NULL; }
uint32_t nh_hal_texture_create(int32_t w, int32_t h, uint32_t rgba) {
    const uint32_t *px = at(rgba, (uint64_t)w * h * 4);
    HS_T0;
    uint32_t t = gpu ? gpu->texture_create(w, h, px) : 0;
#ifdef PORT_HAVE_SDL3_GPU
    if (hs_t0) { hs_create += HS_MS; ++hs_ncreate; }
#endif
    if (getenv("PORT_HAL_TRACE") && px) {   /* texel summary: non-zero colour, non-zero alpha */
        long rgb = 0, alpha = 0;
        for (long i = 0; i < (long)w * h; i++) { rgb += (px[i] & 0xFFFFFF) != 0; alpha += (px[i] >> 24) != 0; }
        fprintf(stderr, "[hal-host] texture %u %dx%d: %ld texels with colour, %ld with alpha\n", t, w, h, rgb, alpha);
    }
    return t;
}
/* The size of an update is the texture's own; the host backend reads w*h texels it already knows. */
void nh_hal_texture_update(uint32_t handle, uint32_t rgba) {
    HS_T0;
    if (gpu) gpu->texture_update(handle, at(rgba, 4));
#ifdef PORT_HAVE_SDL3_GPU
    if (hs_t0) { hs_update += HS_MS; ++hs_nupdate; }
#endif
}
void nh_hal_texture_destroy(uint32_t handle) { if (gpu) gpu->texture_destroy(handle); }
/* P198: the palette indices behind a texture; the enabled texture pack's images for it, if any, go to the backend. */
void nh_hal_texture_source(uint32_t handle, uint32_t pix, int32_t stride, int32_t psm, int32_t rx, int32_t ry, int32_t rw, int32_t rh,
                           uint32_t clut, int32_t cpsm) {
#ifdef PORT_HAVE_SDL3_GPU
    static PortHalHires ops = { 0, texpack_make, texpack_drop };
    const int t8 = psm == 0x13;
    TexPackTex *t;
    if (!gpu || !(ops.scale = texpack_scale()) || (!t8 && psm != 0x14) || rx < 0 || ry < 0 || rw < 1 || rh < 1 || stride < rx + rw) return;
    t = texpack_match(at(pix, ((uint64_t)stride * rh + 1) / (t8 ? 1 : 2)), stride, psm, rx, ry, rw, rh,
                      at(clut, (t8 ? 256u : 16u) * (cpsm == 0 ? 4u : cpsm == 1 ? 3u : 2u)), cpsm);
    if (t) port_hal_sdl3_hires(handle, t, &ops);
#else
    (void)handle; (void)pix; (void)stride; (void)psm; (void)rx; (void)ry; (void)rw; (void)rh; (void)clut; (void)cpsm;
#endif
}
void nh_hal_begin_frame(int32_t clear, uint32_t rgba) {
    if (getenv("PORT_HAL_TRACE_ALL")) fprintf(stderr, "[hal-host] begin_frame clear %d\n", clear);
#ifdef PORT_HAVE_SDL3_GPU
    if (gpu && vid_own && vid_dirty) video_apply();
#endif
    if (gpu) gpu->begin_frame(clear != 0, rgba);
}
void nh_hal_draw(int32_t prim, uint32_t st, uint32_t v, uint32_t count) {
    PortHalBatch b;
    if (!gpu) return;
    b.prim = (PortHalPrim)prim;
    memcpy(&b.state, at(st, sizeof b.state), sizeof b.state);
    b.vertices = at(v, (uint64_t)count * sizeof(PortHalVertex));
    b.count = count;
    {   /* PORT_HAL_TRACE=N: the first N textured batches (state and first vertices) to stderr */
        static int left = -1;
        if (left < 0) { const char *e = getenv("PORT_HAL_TRACE"); left = e ? atoi(e) : 0; }
        if (left > 0 && (b.state.texture || getenv("PORT_HAL_TRACE_ALL"))) {
            const PortHalVertex *q = b.vertices;
            left--;
            fprintf(stderr, "[hal-host] batch prim %d n %u tex %u tfx %d tcc %d blend %d(%d%d%d%d fix %d) atst %d aref %d ztst %d zw %d mask %#x sc %d,%d-%d,%d\n",
                    prim, count, b.state.texture, b.state.tfx, b.state.tcc, b.state.blend, b.state.blend_a, b.state.blend_b,
                    b.state.blend_c, b.state.blend_d, b.state.blend_fix, b.state.atst, b.state.aref, b.state.ztst, b.state.zwrite, b.state.colour_mask,
                    b.state.sx0, b.state.sy0, b.state.sx1, b.state.sy1);
            for (uint32_t k = 0; k < count && k < 2; k++)
                fprintf(stderr, "[hal-host]   v (%.1f,%.1f) z %.6f uv (%.3f,%.3f) rgba %02x%02x%02x%02x\n", q[k].x, q[k].y, q[k].z, q[k].u, q[k].v,
                        q[k].r, q[k].g, q[k].b, q[k].a);
        }
    }
    gpu->draw(&b);
}
void nh_hal_end_frame(uint32_t out, uint32_t pw, uint32_t ph) {
    int w = 0, h = 0;
    if (!gpu) return;
    if (getenv("PORT_HAL_TRACE_ALL")) fprintf(stderr, "[hal-host] end_frame%s\n", out ? " readback" : "");
    /* readback only at scale 1 (host_gpu_front.c): the module's frame buffer size */
    {
        HS_T0;
        gpu->end_frame(out ? at(out, 4) : NULL, &w, &h);
#ifdef PORT_HAVE_SDL3_GPU
        if (hs_t0) hs_frame(HS_MS);
#endif
    }
    {   /* P199 PORT_HAL_SHOTS=frame,...: the target at its render scale as hal_<frame>.ppm (PORT_BOOT_SHOTS are 640x448) */
        static const char *shots;
        static uint32_t done;
        char key[16];
        uint32_t f = nh_current_frame();
        if (!shots) { const char *e = getenv("PORT_HAL_SHOTS"); shots = e ? e : ""; }
        snprintf(key, sizeof key, "%u", f);
        for (const char *p = *shots && f && f != done ? shots : NULL; p; p = strchr(p, ',') ? strchr(p, ',') + 1 : NULL) {
            size_t n = strlen(key);
            uint32_t *px;
            int sw, sh;
            char name[32];
            FILE *o;
            if (strncmp(p, key, n) || (p[n] && p[n] != ',')) continue;
            done = f;
            snprintf(name, sizeof name, "hal_%u.ppm", f);
            if ((px = nh_gpu_last_frame(&sw, &sh)) && (o = fopen(name, "wb"))) {
                fprintf(o, "P6\n%d %d\n255\n", sw, sh);
                for (int i = 0; i < sw * sh; i++) fwrite(&px[i], 1, 3, o);
                fclose(o);
            }
            free(px);
            break;
        }
    }
    if (pw) memcpy(at(pw, 4), &w, 4);
    if (ph) memcpy(at(ph, 4), &h, 4);
#ifdef PORT_HAVE_SDL3_GPU
    if (windowed) pump_events();
#endif
}

/* P205: the window's size (points, windowed) and fullscreen state for the player to save on exit; 0 = no window. */
int nh_window_state(int *w, int *h, int *fullscreen) {
#ifdef PORT_HAVE_SDL3_GPU
    return windowed ? port_hal_sdl3_window_state(w, h, fullscreen) : 0;
#else
    (void)w; (void)h; (void)fullscreen;
    return 0;
#endif
}

/* P208: the last frame the GPU drew (RGBA8, malloc'd, at the render scale), read back only when a report asks; NULL
   without one. Any thread: it records its own command buffer. */
uint32_t *nh_gpu_last_frame(int *w, int *h) {
#ifdef PORT_HAVE_SDL3_GPU
    void *t = gpu ? port_hal_sdl3_last_frame(w, h) : NULL;
    uint32_t *px = t ? malloc((size_t)*w * *h * 4) : NULL;
    if (px && !port_hal_sdl3_download(t, *w, *h, px)) { free(px); px = NULL; }
    return px;
#else
    (void)w; (void)h;
    return NULL;
#endif
}

/* P160: the player's error and report dialog (wasm_host_player.c); stderr already has the message. */
void nh_error_dialog(const char *message) {
#ifdef PORT_HAVE_SDL3_GPU
    SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Capcom vs. SNK 2", message, NULL);
#else
    (void)message;
#endif
}
