/* Platform/Renderer Hardware Abstraction Layer implementation (P23).
 *
 * Implements the HAL registry and default dispatchers.
 */

#include "port_hal.h"
#include "port_gfx.h"
#include "port_plugin.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static float s_render_scale = 1.0f;
static PortGfxConfig s_current_config;
static const PortHalRenderer *s_active_renderer = NULL;

/* Default software/fallback HAL renderer using host_render / host_draw */
static bool sw_init(const PortGfxConfig *cfg) {
    if (cfg) {
        s_current_config = *cfg;
        s_render_scale = cfg->render_scale > 0.0f ? cfg->render_scale : 1.0f;
        if (cfg->headless) {
            port_gfx_set_headless(1);
        }
    }
    return true;
}

static void sw_shutdown(void) {
}

static bool sw_begin_frame(void) {
    port_plugin_dispatch_frame_begin(flFrame);
    return true;
}

static void sw_end_frame(void) {
    port_plugin_dispatch_frame_end(flFrame);
}

static void sw_clear(int mode, uint32_t argb) {
    flClear(mode, (unsigned)argb);
}

static void sw_flip(int mode) {
    flFlip(mode);
}

static void sw_present_frame(const uint32_t *pixels, int w, int h) {
    port_gfx_present_frame(pixels, w, h);
}

static void sw_set_viewport(int x, int y, int width, int height) {
    (void)x; (void)y; (void)width; (void)height;
}

static void sw_set_render_scale(float scale) {
    if (scale > 0.0f) {
        s_render_scale = scale;
    }
}

static float sw_get_render_scale(void) {
    return port_plugin_dispatch_render_scale(s_render_scale);
}

static bool sw_texture_upload(uint32_t handle, int w, int h, int format, const void *pixels, const void *clut) {
    void *replacement = NULL;
    /* Compute simple hash of texture upload params */
    uint32_t hash = handle ^ ((uint32_t)w << 16) ^ ((uint32_t)h) ^ ((uint32_t)format << 8);
    if (port_plugin_dispatch_tex_upload(hash, w, h, pixels, &replacement)) {
        if (replacement) {
            pixels = replacement;
        }
    }
    (void)handle; (void)w; (void)h; (void)format; (void)pixels; (void)clut;
    return true;
}

static void sw_texture_unload(uint32_t handle) {
    (void)handle;
}

static bool sw_texture_bind(uint32_t handle) {
    (void)handle;
    return true;
}

static void sw_set_render_state(int state, uintptr_t value) {
    flSetRenderState(state, value);
}

static void sw_set_alpha_blend(long long gs_alpha_reg) {
    (void)gs_alpha_reg;
}

static void sw_set_test(unsigned gs_test_reg) {
    port_gs_test = gs_test_reg;
}

static void sw_draw_sprite_flat(const FLPSSprF *spr) {
    flps0D00(spr);
}

static void sw_draw_sprite_textured(const FLPSSprT *spr) {
    flps0F00(spr);
}

static void sw_draw_tri_textured(const FLPSTriT *tri) {
    flps0600(tri);
}

static void sw_draw_triangles(const PortVtx *vertices, size_t count, const unsigned char *fog, const PortGsCtx *ctx) {
    size_t i;
    for (i = 0; i + 2 < count; i += 3) {
        port_draw_triangle_x(&vertices[i], NULL, fog, ctx);
    }
}

static uint32_t *sw_get_framebuffer(void) {
    return port_framebuffer();
}

static float *sw_get_zbuffer(void) {
    return port_zbuffer();
}

static const PortHalRenderer s_default_renderer = {
    "software_default",
    PORT_BACKEND_SOFTWARE,
    sw_init,
    sw_shutdown,
    sw_begin_frame,
    sw_end_frame,
    sw_clear,
    sw_flip,
    sw_present_frame,
    sw_set_viewport,
    sw_set_render_scale,
    sw_get_render_scale,
    sw_texture_upload,
    sw_texture_unload,
    sw_texture_bind,
    sw_set_render_state,
    sw_set_alpha_blend,
    sw_set_test,
    sw_draw_sprite_flat,
    sw_draw_sprite_textured,
    sw_draw_tri_textured,
    sw_draw_triangles,
    sw_get_framebuffer,
    sw_get_zbuffer
};

const PortHalRenderer *port_hal_get_renderer(void) {
    if (!s_active_renderer) {
        s_active_renderer = &s_default_renderer;
    }
    return s_active_renderer;
}

bool port_hal_set_renderer(const PortHalRenderer *renderer) {
    s_active_renderer = renderer ? renderer : &s_default_renderer;
    return true;
}

bool port_hal_init(const PortGfxConfig *cfg) {
    const PortHalRenderer *r = port_hal_get_renderer();
    if (r && r->init) {
        return r->init(cfg);
    }
    return false;
}

void port_hal_shutdown(void) {
    if (s_active_renderer && s_active_renderer->shutdown) {
        s_active_renderer->shutdown();
    }
    s_active_renderer = NULL;
}
