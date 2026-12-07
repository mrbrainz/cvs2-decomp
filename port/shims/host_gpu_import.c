/* P165: the renderer HAL across the wasm module boundary (docs/native-port.md Native picture; route port_hal, user
 * 2026-11-28). In the wasm build, port_hal_gpu_import() is a PortHalGpu whose calls are module imports: the host
 * (port/tools/wasm_host_hal.c in the wasm2c / w2c2 executable) serves them with its own GPU backend (SDL3 GPU).
 * Only plain data crosses: sizes, handles, RGBA8 texel arrays, PortHalState and PortHalVertex arrays (fixed-width
 * fields, no pointers, the same layout under ILP32 and LP64: checked below and on the host side), and the
 * readback buffer. Guest pointers cross as 32-bit offsets into the module memory. No flib or guest struct crosses.
 * Under node the imports report no GPU (tools/wasm_sleep.js), so port_gpu_enable() falls back to the CPU path. */
#include "port_hal.h"

#if defined(__EMSCRIPTEN__)
#include <stddef.h>

_Static_assert(sizeof(PortHalVertex) == 32, "PortHalVertex layout crosses the module boundary");
_Static_assert(sizeof(PortHalState) == 56 && offsetof(PortHalState, umin) == 42 && offsetof(PortHalState, tex_scale) == 51 &&
               offsetof(PortHalState, zscale) == 52,
               "PortHalState layout crosses the module boundary");

#define IMPORT(ret, name, args) __attribute__((import_module("env"), import_name(#name))) ret name args
IMPORT(int, port_hal_host_create, (int w, int h, float scale, float scale_y, int headless));
IMPORT(void, port_hal_host_destroy, (void));
IMPORT(unsigned, port_hal_host_texture_create, (int w, int h, const uint32_t *rgba));
IMPORT(void, port_hal_host_texture_update, (unsigned handle, const uint32_t *rgba));
IMPORT(void, port_hal_host_texture_destroy, (unsigned handle));
IMPORT(void, port_hal_host_texture_source, (unsigned handle, const void *pix, int stride, int psm, int rx, int ry, int rw,
                                            int rh, const void *clut, int cpsm));
IMPORT(void, port_hal_host_begin_frame, (int clear, unsigned clear_rgba));
IMPORT(void, port_hal_host_draw, (int prim, const PortHalState *st, const PortHalVertex *v, unsigned count));
IMPORT(void, port_hal_host_end_frame, (uint32_t *out, int *w, int *h));

static bool i_create(const PortHalTargetDesc *d) {
    return port_hal_host_create(d->width, d->height, d->render_scale, d->render_scale_y, d->headless) != 0;
}
static void i_destroy(void) { port_hal_host_destroy(); }
static const char *i_driver(void) { return "host import"; }
static uint32_t i_texture_create(int w, int h, const uint32_t *rgba) { return port_hal_host_texture_create(w, h, rgba); }
static void i_texture_update(uint32_t h, const uint32_t *rgba) { port_hal_host_texture_update(h, rgba); }
static void i_texture_destroy(uint32_t h) { port_hal_host_texture_destroy(h); }
static void i_texture_source(uint32_t h, const void *pix, int stride, int psm, int rx, int ry, int rw, int rh, const void *clut, int cpsm) {
    port_hal_host_texture_source(h, pix, stride, psm, rx, ry, rw, rh, clut, cpsm);
}
static void i_begin_frame(bool clear, uint32_t rgba) { port_hal_host_begin_frame(clear, rgba); }
static void i_draw(const PortHalBatch *b) { port_hal_host_draw((int)b->prim, &b->state, b->vertices, b->count); }
static void i_end_frame(uint32_t *out, int *w, int *h) { port_hal_host_end_frame(out, w, h); }

static const PortHalGpu import_gpu = {
    "host-import", i_create, i_destroy, i_driver, i_texture_create, i_texture_update, i_texture_destroy,
    i_begin_frame, i_draw, i_end_frame, i_texture_source,
};
const PortHalGpu *port_hal_gpu_import(void) { return &import_gpu; }
#else
const PortHalGpu *port_hal_gpu_import(void) { return NULL; }
#endif
