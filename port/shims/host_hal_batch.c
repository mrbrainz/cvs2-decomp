/* Renderer HAL shared GPU-side helpers (P23): GS register decoders and the merging submitter. */
#include "port_hal.h"
#include <stdlib.h>
#include <string.h>

/* ---- P23 GPU interface helpers ------------------------------------------------------------------------- */

void port_hal_decode_alpha(uint64_t a, bool abe, PortHalState *st) {
    st->blend = abe ? 1 : 0;
    st->blend_a = (uint8_t)(a & 3);
    st->blend_b = (uint8_t)((a >> 2) & 3);
    st->blend_c = (uint8_t)((a >> 4) & 3);
    st->blend_d = (uint8_t)((a >> 6) & 3);
    st->blend_fix = (uint8_t)((a >> 32) & 0xFF);
    if (st->blend_a == 3) st->blend_a = PORT_HAL_SEL_ZERO;   /* GS reserved value: treated as 0 */
    if (st->blend_b == 3) st->blend_b = PORT_HAL_SEL_ZERO;
    if (st->blend_d == 3) st->blend_d = PORT_HAL_SEL_ZERO;
    if (st->blend_c == 3) st->blend_c = 2;
}

void port_hal_decode_test(uint64_t t, PortHalState *st) {
    st->atst = (t & 1) ? (uint8_t)((t >> 1) & 7) : PORT_HAL_ATST_ALWAYS;
    st->aref = (uint8_t)((t >> 4) & 0xFF);
    st->afail = (uint8_t)((t >> 12) & 3);
    st->ztst = (t & 0x10000) ? (uint8_t)((t >> 17) & 3) : PORT_HAL_Z_ALWAYS;
}

void port_hal_decode_clamp(uint64_t c, PortHalState *st) {
    st->clamp_u = (c & 3) ? 1 : 0;           /* REPEAT 0; CLAMP / REGION_* approximated as clamp */
    st->clamp_v = ((c >> 2) & 3) ? 1 : 0;
}

#define HAL_QUEUE_MAX 8192   /* vertices per merged draw */
static const PortHalGpu *s_q_gpu;
static PortHalVertex s_q_vtx[HAL_QUEUE_MAX];
static uint32_t s_q_count, s_q_draws;
static PortHalState s_q_state;
static PortHalPrim s_q_prim;
static int s_q_nomerge;   /* CVS2_HAL_NOMERGE=1: one draw call per primitive (measures per-call cost) */

static void hal_q_flush(void) {
    if (s_q_count && s_q_gpu) {
        PortHalBatch b = { s_q_prim, s_q_state, s_q_vtx, s_q_count };
        s_q_gpu->draw(&b);
        s_q_draws++;
    }
    s_q_count = 0;
}

void port_hal_submit_begin(const PortHalGpu *gpu) {
    s_q_gpu = gpu;
    s_q_count = 0;
    s_q_draws = 0;
    s_q_nomerge = getenv("CVS2_HAL_NOMERGE") != NULL;
}

void port_hal_submit(PortHalPrim prim, const PortHalState *st, const PortHalVertex *v, uint32_t count) {
    /* A blend that reads the destination needs no barrier on a GPU (blending is ordered per pixel), so state
     * equality is the only merge condition. */
    if (s_q_count && (s_q_nomerge || prim != s_q_prim || memcmp(st, &s_q_state, sizeof *st) != 0 || s_q_count + count > HAL_QUEUE_MAX))
        hal_q_flush();
    if (!s_q_count) { s_q_prim = prim; s_q_state = *st; }
    memcpy(&s_q_vtx[s_q_count], v, count * sizeof *v);
    s_q_count += count;
}

uint32_t port_hal_submit_end(void) {
    hal_q_flush();
    return s_q_draws;
}

#ifndef PORT_HAVE_SDL3_GPU
const PortHalGpu *port_hal_gpu_sdl3(void) { return NULL; }
#endif
#ifndef PORT_HAVE_BGFX
const PortHalGpu *port_hal_gpu_bgfx(void) { return NULL; }
#endif
#ifndef PORT_HAVE_GL
const PortHalGpu *port_hal_gpu_gl(void) { return NULL; }
#endif
