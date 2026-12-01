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
    uint32_t t = gpu ? gpu->texture_create(w, h, px) : 0;
    if (getenv("PORT_HAL_TRACE") && px) {   /* texel summary: non-zero colour, non-zero alpha */
        long rgb = 0, alpha = 0;
        for (long i = 0; i < (long)w * h; i++) { rgb += (px[i] & 0xFFFFFF) != 0; alpha += (px[i] >> 24) != 0; }
        fprintf(stderr, "[hal-host] texture %u %dx%d: %ld texels with colour, %ld with alpha\n", t, w, h, rgb, alpha);
    }
    return t;
}
/* The size of an update is the texture's own; the host backend reads w*h texels it already knows. */
void nh_hal_texture_update(uint32_t handle, uint32_t rgba) { if (gpu) gpu->texture_update(handle, at(rgba, 4)); }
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
    gpu->end_frame(out ? at(out, 4) : NULL, &w, &h);
    if (pw) memcpy(at(pw, 4), &w, 4);
    if (ph) memcpy(at(ph, 4), &h, 4);
#ifdef PORT_HAVE_SDL3_GPU
    if (windowed) {
        SDL_Event e;
        while (SDL_PollEvent(&e))
            if (e.type == SDL_EVENT_QUIT || e.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED) { fprintf(stderr, "[hal-host] window closed\n"); exit(0); }
    }
#endif
}
