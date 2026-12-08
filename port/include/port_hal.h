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

/* ---------------------------------------------------------------------------------------------------------------
 * GPU backend interface (P23). This is what a desktop (SDL3 GPU, bgfx, OpenGL) or PSP (sceGu) backend implements.
 * It sees only screen-space primitives in the 640x448 virtual frame plus decoded state; flib structs, GS
 * registers and backend handles never cross it. The flib front end (flps0F00 sprite, flps0D00 quad, flps0600 /
 * flExecuteClay triangles, flClear, flFlip, texture/CLUT API, render state) converts its calls into these batches
 * in shared code (port/shims/host_hal_batch.c), which also merges consecutive draws with equal state.
 * render_scale multiplies the render-target size only: coordinates stay in virtual pixels.
 * ------------------------------------------------------------------------------------------------------------- */

typedef enum PortHalPrim {
    PORT_HAL_SPRITES   = 0,   /* 2 vertices per axis-aligned rectangle (v0 top-left values, v1 bottom-right) */
    PORT_HAL_TRIANGLES = 1    /* 3 vertices per triangle */
} PortHalPrim;

typedef struct PortHalVertex {
    float x, y;           /* virtual frame pixels */
    float z;              /* 0..1, larger = nearer (GS convention, already normalised from the Z format range) */
    float u, v;           /* normalised texture coordinates (already divided by q when perspective is false) */
    float q;              /* perspective divisor for u, v (1 when not perspective) */
    uint8_t r, g, b, a;   /* GS colour range: 0x80 = 1.0 for both colour (MODULATE) and alpha */
    uint8_t fog;          /* GS F: 255 = no fog, 0 = fog colour (used when PortHalState.fog) */
    uint8_t pad[3];       /* pad[0] of a sprite's first vertex (P199): x, y and u, v carry the 1x half-pixel shift */
} PortHalVertex;

/* Blend: out = ((A - B) * C >> 7) + D per channel, A/B/D in {Cs, Cd, 0}, C in {As, Ad, FIX} (GS ALPHA). */
typedef enum PortHalBlendSel { PORT_HAL_SEL_SRC = 0, PORT_HAL_SEL_DST = 1, PORT_HAL_SEL_ZERO = 2 } PortHalBlendSel;
typedef enum PortHalAtst {
    PORT_HAL_ATST_NEVER = 0, PORT_HAL_ATST_ALWAYS, PORT_HAL_ATST_LESS, PORT_HAL_ATST_LEQUAL,
    PORT_HAL_ATST_EQUAL, PORT_HAL_ATST_GEQUAL, PORT_HAL_ATST_GREATER, PORT_HAL_ATST_NOTEQUAL
} PortHalAtst;
typedef enum PortHalZtst { PORT_HAL_Z_NEVER = 0, PORT_HAL_Z_ALWAYS, PORT_HAL_Z_GEQUAL, PORT_HAL_Z_GREATER } PortHalZtst;

typedef struct PortHalState {
    uint32_t texture;     /* 0 = untextured, else a handle from texture_create */
    uint8_t  tfx;         /* 0 MODULATE, 1 DECAL, 2 HIGHLIGHT, 3 HIGHLIGHT2 */
    uint8_t  tcc;         /* 1: alpha from texture */
    uint8_t  linear;      /* bilinear filter */
    uint8_t  clamp_u, clamp_v;   /* 0 repeat, 1 clamp */
    uint8_t  blend;       /* 0 = off (write source) */
    uint8_t  blend_a, blend_b, blend_c, blend_d;  /* PortHalBlendSel; blend_c 0 As, 1 Ad, 2 FIX */
    uint8_t  blend_fix;
    uint8_t  atst;        /* PortHalAtst; ALWAYS when the test is off */
    uint8_t  aref;
    uint8_t  afail;       /* 0 keep, 1 colour only (FB_ONLY), 2 Z only, 3 RGB only */
    uint8_t  ztst;        /* PortHalZtst; ALWAYS when the test is off */
    uint8_t  zwrite;      /* 1: write Z */
    uint8_t  perspective; /* 1: divide u, v by q per pixel */
    uint8_t  rules;       /* rounding rules: 0 = native front end (Gouraud colour rounded, texel = floor(uv * size)),
                           * 1 = GS (colour truncated, sprite texels snapped to 1/16 + 0.5 first), see host_draw.c */
    uint8_t  texel_floor; /* rules 1 sprites with STQ coordinates (PRIM FST 0): texel = floor(uv * size), no 1/16 snap
                           * (the GS raster truncates the interpolated texel coordinate; P104). Rules 0, value 2 (P171):
                           * a native textured sprite (bilinear or, P167, point) whose vertices carry host_draw.c
                           * sprite()'s own x/y and normalised u/v (no half-pixel shift); the SDL3 backend repeats
                           * sprite() + sample() per pixel at 1x. Rules 0, values 2 and 3 with wrap_u/v 2 (P167): a
                           * region-clamped texture (only the region uploaded); u/v (s/t) are texels of the whole
                           * texture and umin..vmax the region, so the backend clamps each tap and reads it at its offset.
                           * Rules 0 triangles, value 3 (P175): the vertices carry host_draw.c port_draw_triangle_x's
                           * own values (x, y, raw GS z, normalised s, t and q, not s * q); the SDL3 backend repeats
                           * it per pixel at 1x (shader snap 5) and converts to s * q, z / zscale otherwise */
    uint8_t  fog;         /* 1: C = (F * C >> 8) + ((255 - F) * fog_rgb >> 8) after the texture function (GS raster) */
    uint8_t  fog_r, fog_g, fog_b;
    uint32_t colour_mask; /* FRAME FBMSK as RGBA8 bits that are NOT written (0 = write all) */
    int16_t  sx0, sy0, sx1, sy1;  /* scissor in virtual pixels, inclusive */
    uint8_t  wrap_u, wrap_v;      /* GS CLAMP WMS/WMT: 0 repeat, 1 clamp, 2 region clamp, 3 region repeat (rules 1, P104;
                                   * rules 0 region sprites and triangles, P167: see texel_floor) */
    uint16_t umin, umax, vmin, vmax;  /* GS CLAMP MINU/MAXU/MINV/MAXV */
    uint8_t  zfmt;        /* GS Z format of a rules 1 draw: 0 Z32 (z = vertex z * 2^32), 1 Z24, 2 Z16 (P142: integer Z) */
    uint8_t  tex_scale;   /* P141: 0/1 = texture at GS size, k = upscaled k times at upload (sampled nearest per sub-texel) */
    float    zscale;      /* P175: rules 0 texel_floor 3 triangles: the native Z scale (flPs2State+0x30); depth = z / zscale */
} PortHalState;

typedef struct PortHalBatch {
    PortHalPrim          prim;
    PortHalState         state;
    const PortHalVertex *vertices;
    uint32_t             count;       /* vertex count: 2 * sprites or 3 * triangles */
} PortHalBatch;

typedef struct PortHalTargetDesc {
    int   width, height;  /* virtual size, e.g. 640x448 */
    float render_scale;   /* render target = round(width * scale) x round(height * scale_y) */
    float render_scale_y; /* vertical scale; 0 = render_scale (P143: GS fields at N x 2N for a progressive frame) */
    bool  headless;       /* offscreen only, no window (tests, CI, capture replay) */
    const char *window_title;
} PortHalTargetDesc;

typedef struct PortHalGpu {
    const char *name;     /* e.g. "sdl3-gpu" */
    bool     (*create)(const PortHalTargetDesc *desc);
    void     (*destroy)(void);
    const char *(*driver)(void);       /* underlying API in use, e.g. "metal", "vulkan" */
    /* RGBA8 texels in GS alpha range (0x80 = opaque); CLUT formats are expanded by the front end. */
    uint32_t (*texture_create)(int w, int h, const uint32_t *rgba);
    void     (*texture_update)(uint32_t handle, const uint32_t *rgba);
    void     (*texture_destroy)(uint32_t handle);
    void     (*begin_frame)(bool clear, uint32_t clear_rgba);
    void     (*draw)(const PortHalBatch *batch);
    /* Finish the frame; when out is non-NULL, read the render target back as RGBA8 (row-major, scaled size). */
    void     (*end_frame)(uint32_t *out, int *out_w, int *out_h);
    /* P198, may be NULL: what a texture just created was expanded from (texture packs match palette indices): texels
       rx, ry, rw x rh of a T8/T4 (psm 0x13/0x14) image `stride` texels wide; pix is the first of the rh rows. */
    void     (*texture_source)(uint32_t handle, const void *pix, int stride, int psm, int rx, int ry, int rw, int rh,
                               const void *clut, int cpsm);
} PortHalGpu;

/* Shared decoders (host_hal.c): GS ALPHA / TEST / CLAMP register values into PortHalState fields. */
void port_hal_decode_alpha(uint64_t gs_alpha, bool abe, PortHalState *st);
void port_hal_decode_test(uint64_t gs_test, PortHalState *st);
void port_hal_decode_clamp(uint64_t gs_clamp, PortHalState *st);
/* Merging submitter: queues batches, issues one gpu->draw per run of equal state and prim (count capped). */
void port_hal_submit_begin(const PortHalGpu *gpu);
void port_hal_submit(PortHalPrim prim, const PortHalState *st, const PortHalVertex *v, uint32_t count);
uint32_t port_hal_submit_end(void);   /* flushes; returns the number of gpu->draw calls since begin */

/* Backends compiled into this binary (NULL when not built). */
const PortHalGpu *port_hal_gpu_sdl3(void);
const PortHalGpu *port_hal_gpu_bgfx(void);
const PortHalGpu *port_hal_gpu_gl(void);

/* SDL3 GPU backend extras (P143, host_gpu_sdl3.c; NULL when not built or not available): the SDL_GPUDevice, and the
 * field weave of the frame just drawn at the integer render scale (fw x fh virtual field; parity 0/1; mode 0 weave,
 * 1 motion-adaptive, 2 the field alone). Returns the SDL_GPUTexture to present and its pixel size. */
void *port_hal_sdl3_device(void);
int port_hal_sdl3_store(int slot, int fw, int fh);   /* keep the field just drawn in slot 0..3 */
void *port_hal_sdl3_weave(int slot, int fw, int fh, int parity, int mode, int *ow, int *oh);
int port_hal_sdl3_download(void *texture, int w, int h, uint32_t *out);   /* RGBA8 readback; 1 on success */
void *port_hal_sdl3_last_frame(int *w, int *h);   /* P208: the render target holding the last frame drawn (for _download); NULL before the first */
/* P199 Options VIDEO: whole render scale 1-5 and the texture filters of 2D and 3D draws; between frames. 1 = applied */
enum { PORT_TF_NATIVE, PORT_TF_NEAREST, PORT_TF_BILINEAR, PORT_TF_SCALE2X, PORT_TF_SCALE4X };
int port_hal_sdl3_set_video(int scale, int filter_2d, int filter_3d);
int port_hal_sdl3_set_width(int w, int scale);   /* P145: virtual width (16:9 is wider than 640) at a whole scale; between frames; 1 = applied */
/* P198: a replacement of a texture's texels, `scale` times its size, for native draws above 1x. make (frame thread):
 * *rgba = malloc'd texels, returns 1; 0 = not yet (asked again at the next draw), -1 = never. passes: the Scale2x
 * passes the draw's filter asks for. ctx is the texture's until drop. */
typedef struct PortHalHires { int scale; int (*make)(void *ctx, int passes, uint32_t **rgba); void (*drop)(void *ctx); } PortHalHires;
void port_hal_sdl3_hires(uint32_t handle, void *ctx, const PortHalHires *ops);
int port_hal_sdl3_fit_scale(void);   /* the scale FIT stands for on this display */
int port_hal_sdl3_key(int key, int mod, int repeat);   /* P205: F11 / Cmd+Ctrl+F fullscreen toggle; 1 = taken */
int port_hal_sdl3_window_state(int *w, int *h, int *fullscreen);   /* P205: windowed size (points), fullscreen; 0 = no window */
/* P103: the same window without a GPU device (no Vulkan), for frames drawn on the CPU; SDL's 2D renderer shows them */
int port_hal_sdl3_cpu_window(const char *title);   /* 1 = open */
void port_hal_sdl3_cpu_present(const uint32_t *rgba, int w, int h);   /* bytes R, G, B, A; alpha is not shown */

/* Global HAL management */
const PortHalRenderer *port_hal_get_renderer(void);
bool port_hal_set_renderer(const PortHalRenderer *renderer);
bool port_hal_init(const PortGfxConfig *cfg);
void port_hal_shutdown(void);

#ifdef __cplusplus
}
#endif

#endif /* PORT_HAL_H */
