#ifndef PORT_HAL_H
#define PORT_HAL_H

/* Platform/Renderer Hardware Abstraction Layer (HAL) Interface (P23).
 *
 * Provides a clean interface separating Capcom flib draw/render calls
 * (flps0F00 sprites, flps0D00 quads, flps0600 triangles, flExecuteClay models,
 * flClear, flFlip, texture upload/binding, render state) from host windowing
 * and graphics backends (SDL3 GPU Metal/Vulkan/D3D12, bgfx, OpenGL, PSP GU).
 *
 * Render target scale is a first-class parameter to support integer & fractional
 * upscaling (e.g. 1x native 640x448/224, 2x 1080p, 4x 4K) without redesign.
 */

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include "port_gfx.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum PortBackendType {
    PORT_BACKEND_HEADLESS = 0,
    PORT_BACKEND_SOFTWARE = 1,
    PORT_BACKEND_SDL2     = 2,
    PORT_BACKEND_SDL3_GPU = 3,
    PORT_BACKEND_OPENGL   = 4,
    PORT_BACKEND_PSP_GU   = 5
} PortBackendType;

typedef struct PortGfxConfig {
    const char     *window_title;
    int             virtual_width;     /* base display width, e.g. 640 */
    int             virtual_height;    /* base display height, e.g. 448 (or 224 in field mode) */
    float           render_scale;      /* render target scale factor (1.0 = native, 2.0 = 2x, 4.0 = 4K) */
    bool            aspect_ratio_4_3;  /* stretch/preserve 4:3 presentation */
    bool            headless;          /* run without opening a host window */
    bool            vsync;
    PortBackendType preferred_backend;
} PortGfxConfig;

typedef struct PortHalRenderer {
    const char *backend_name;
    PortBackendType backend_type;

    /* Lifecycle */
    bool (*init)(const PortGfxConfig *cfg);
    void (*shutdown)(void);

    /* Frame boundaries */
    bool (*begin_frame)(void);
    void (*end_frame)(void);
    void (*clear)(int mode, uint32_t argb);
    void (*flip)(int mode);
    void (*present_frame)(const uint32_t *pixels, int w, int h);

    /* Render target and viewport */
    void (*set_viewport)(int x, int y, int width, int height);
    void (*set_render_scale)(float scale);
    float (*get_render_scale)(void);

    /* Textures & Samplers */
    bool (*texture_upload)(uint32_t handle, int w, int h, int format, const void *pixels, const void *clut);
    void (*texture_unload)(uint32_t handle);
    bool (*texture_bind)(uint32_t handle);

    /* Render State */
    void (*set_render_state)(int state, uintptr_t value);
    void (*set_alpha_blend)(long long gs_alpha_reg);
    void (*set_test)(unsigned gs_test_reg);

    /* Primitives */
    void (*draw_sprite_flat)(const FLPSSprF *spr);
    void (*draw_sprite_textured)(const FLPSSprT *spr);
    void (*draw_tri_textured)(const FLPSTriT *tri);
    void (*draw_triangles)(const PortVtx *vertices, size_t count, const unsigned char *fog, const PortGsCtx *ctx);

    /* Direct frame buffer access (software fallback / test harness) */
    uint32_t *(*get_framebuffer)(void);
    float    *(*get_zbuffer)(void);
} PortHalRenderer;

/* Global HAL management */
const PortHalRenderer *port_hal_get_renderer(void);
bool port_hal_set_renderer(const PortHalRenderer *renderer);
bool port_hal_init(const PortGfxConfig *cfg);
void port_hal_shutdown(void);

#ifdef __cplusplus
}
#endif

#endif /* PORT_HAL_H */
