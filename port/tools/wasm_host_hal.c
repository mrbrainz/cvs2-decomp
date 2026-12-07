/* P165: the host side of the module's renderer HAL imports (port/shims/host_gpu_import.c). Guest pointers are
 * offsets into the module memory; PortHalState / PortHalVertex arrays are read in place (their layout is the same
 * under ILP32 and LP64, asserted here and in the module). Served by the SDL3 GPU backend
 * (port/shims/host_gpu_sdl3.c, compiled in with -DPORT_HAVE_SDL3_GPU); without it create fails and the module keeps
 * its CPU path. A window shows each frame at end_frame; closing it ends the run (exit 0).
 * PORT_HAL_TRACE=N prints the first N textured batches. */
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "wasm_host.h"
#include "port_hal.h"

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

static void *at(uint32_t off, uint64_t bytes) {
    if (!off) return NULL;
    if ((uint64_t)off + bytes > nh_mem_size()) { fprintf(stderr, "[hal-host] offset %#x + %llu outside memory\n", off, (unsigned long long)bytes); abort(); }
    return nh_mem() + off;
}

uint32_t nh_hal_create(int32_t w, int32_t h, float scale, float scale_y, int32_t headless) {
    PortHalTargetDesc d = { w, h, scale, scale_y, headless != 0, "Capcom vs. SNK 2 (native)" };
    if (gpu) return 1;
    gpu = port_hal_gpu_sdl3();
    if (!gpu) { fprintf(stderr, "[hal-host] no GPU backend in this executable\n"); return 0; }
    if (!gpu->create(&d)) { gpu = NULL; return 0; }
    windowed = !headless;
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
void nh_hal_begin_frame(int32_t clear, uint32_t rgba) {
    if (getenv("PORT_HAL_TRACE_ALL")) fprintf(stderr, "[hal-host] begin_frame clear %d\n", clear);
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
    if (pw) memcpy(at(pw, 4), &w, 4);
    if (ph) memcpy(at(ph, 4), &h, 4);
#ifdef PORT_HAVE_SDL3_GPU
    if (windowed) {
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_EVENT_QUIT || e.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED) { fprintf(stderr, "[hal-host] window closed\n"); exit(0); }
            if (e.type == SDL_EVENT_WINDOW_FOCUS_GAINED || e.type == SDL_EVENT_WINDOW_FOCUS_LOST)
                fprintf(stderr, "[video] keyboard focus %s at %.1f s\n", e.type == SDL_EVENT_WINDOW_FOCUS_GAINED ? "gained" : "lost", SDL_GetTicks() / 1000.0);
            if (e.type == SDL_EVENT_KEY_DOWN) port_hal_sdl3_key((int)e.key.key, (int)e.key.mod, e.key.repeat);   /* P205 */
        }
    }
#endif
}

/* P205: the window's size (points, windowed) and fullscreen state for the player to save on exit; 0 = no window. */
int nh_window_state(int *w, int *h, int *fullscreen) {
#ifdef PORT_HAVE_SDL3_GPU
    return gpu && windowed ? port_hal_sdl3_window_state(w, h, fullscreen) : 0;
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
