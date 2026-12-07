/* PSP Live GE 2D/3D Graphics Bridge (clang o32).
 *
 * Connects port/shims/host_draw.c and port/shims/host_render.c to
 * psp_gu_2d, psp_tex_ge, and psp_gu_mesh when running in live mode
 * (!port_psp_fast_boot).
 */
#ifndef PSP_GPU_BRIDGE_H
#define PSP_GPU_BRIDGE_H

#include <stddef.h>
#include <stdint.h>
#include "port_gfx.h"
#include "port_hal.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Lifecycle */
void psp_gpu_bridge_init(int color16);
void psp_gpu_bridge_shutdown(void);

/* HAL GPU front-end hooks (called by host_draw.c and host_render.c) */
int      port_gpu_active(void);
void     port_gpu_sync(void);
void     port_gpu_clear(int mode, unsigned argb);
void     port_gpu_flip(void);
uint32_t port_gpu_texture(const void *pix, size_t src_bytes, const void *clut, size_t clut_bytes,
                          int w, int h, int psm, int cpsm, int rx, int ry, int rw, int rh,
                          void (*expand)(const void *ctx, uint32_t *out), const void *ctx);
void     port_gpu_submit(PortHalPrim prim, const PortHalState *st, const PortHalVertex *v, uint32_t n);

/* Blend, test and scissor state for a 3D model draw (psp_clay.c) */
void psp_gpu_bridge_mesh_state(void);

/* Fast path for flTransSS tile triangles (v: PortVtx[3], smp: host_draw.c Sampler); 0 = not handled */
int psp_gpu_bridge_triangle(const PortVtx v[3], const void *smp);

/* Telemetry */
void psp_gpu_bridge_stats(uint32_t *draws, uint32_t *tex_uploads, uint32_t *flips);

#ifdef __cplusplus
}
#endif

#endif /* PSP_GPU_BRIDGE_H */
