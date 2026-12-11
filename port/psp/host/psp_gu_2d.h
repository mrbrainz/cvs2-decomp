/* PSP sceGu 2D backend (clang o32, P18).
 *
 * Uses psp_gu_shim (EABI32 bridge) + psp_gu_2d_eabi (additional sceGu* wrappers)
 * + psp_tex_ge (2 MB EDRAM partition, swizzle, CSM1 CLUT, epoch cache).
 * Writes to an uncached GU_DIRECT display list.
 */
#ifndef PSP_GU_2D_H
#define PSP_GU_2D_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define PSP_GU_2D_VIRT_W 640
#define PSP_GU_2D_VIRT_H 448
#define PSP_GU_2D_SCR_W  480
#define PSP_GU_2D_SCR_H  272

#define PSP_GU_2D_SCREEN_STRETCH 0  /* 480x272 (x*0.75, y*(272/448)) - default */
#define PSP_GU_2D_SCREEN_FIT     1  /* 4:3 362x272 pillarboxed at x_off=59 */
#define PSP_GU_2D_SCREEN_WIDE    2  /* 480x272 shows 854x448: PSP_GU_2D_MARGIN columns left and right of the game's 640 */
#define PSP_GU_2D_MARGIN 107

typedef struct {
    int   mode;    /* PSP_GU_2D_SCREEN_* */
    int   x_off;   /* 0 (stretch) or 59 (fit) */
    int   y_off;   /* 0 */
    int   out_w;   /* 480 (stretch, wide) or 362 (fit) */
    int   out_h;   /* 272 */
    float sx, sy;  /* screen = virtual * sx + xo; with the view (psp_gu_2d_set_view) */
    float xo, yo;
} PspGu2dMapping;

/* Where the draws go in the wide frame (port/shims/host_wide.c): virtual x -> ax * x + bx, y -> ay * y + by, shown
 * from column c0 to c1 (-107 .. 747). Ignored off SCREEN_WIDE. */
typedef struct {
    float ax, bx, ay, by;
    float c0, c1;
} PspGu2dView;

typedef struct {
    int      enable;
    int      op;
    int      src;
    int      dst;
    unsigned srcfix;
    unsigned dstfix;
} PspGu2dBlend;

typedef struct {
    int alpha_enable;
    int alpha_func;
    int alpha_ref;
    int depth_enable;
    int depth_func;
    int depth_write;
} PspGu2dTest;

/* Textured sprite in virtual 640x448 coords; z in GS 16-bit [0..65535] (0=far, 65535=near). */
typedef struct {
    float    x0, y0, x1, y1;
    float    z;
    float    u0, v0, u1, v1; /* texel coords [0..tex_w, 0..tex_h] */
    uint32_t argb;           /* 0xAARRGGBB */
} PspGu2dSprT;

/* Flat (untextured) sprite in virtual 640x448 coords. */
typedef struct {
    float    x0, y0, x1, y1;
    float    z;
    uint32_t argb;           /* 0xAARRGGBB */
} PspGu2dSprF;

/* Textured triangle in virtual 640x448 coords. */
typedef struct {
    float    x[3], y[3], z[3];
    float    u[3], v[3];     /* texel coords */
    uint32_t argb[3];        /* 0xAARRGGBB per vertex */
} PspGu2dTriT;

/* flTransSS sub-tile on a 128x128 T4 page (P167 REGION_CLAMP). */
typedef struct {
    int             tex_slot;     /* psp_tex_ge texture slot (or < 0 for raw_pix) */
    int             pal_slot;     /* psp_tex_ge palette slot (or < 0 for raw_clut) */
    const void     *src_pix;      /* 128x128 T4 pixels (linear or swizzled) */
    const uint32_t *src_clut;     /* 16-entry RGBA8888 CLUT */
    int             tex_w, tex_h; /* page dimensions (typically 128x128) */
    int             u0, v0;       /* sub-tile origin in texels */
    int             tile_w, tile_h; /* sub-tile size (16, 32, or 64) */
    float           x0, y0, x1, y1; /* virtual 640x448 destination quad */
    float           z;            /* GS 16-bit Z [0..65535] */
    uint32_t        argb;         /* 0xAARRGGBB */
    int             flip_h;       /* non-zero for H-flip */
    int             flip_v;       /* non-zero for V-flip */
    int             linear;       /* 1 = GU_LINEAR with 0.5-texel REGION_CLAMP inset, 0 = GU_NEAREST */
    int             dirty;        /* non-zero if src_pix/src_clut updated */
} PspGu2dSsTile;

typedef struct {
    uint32_t frames;
    uint32_t draws;
    uint32_t vertices;
    uint32_t flushes;
    uint32_t clears_z;
    uint32_t clears_cz;
    uint32_t list_restarts;
    uint32_t ss_tiles;
} PspGu2dStats;

/* Lifecycle */
int  psp_gu_2d_init(int color16);
void psp_gu_2d_shutdown(void);

/* Presentation & scaling */
void psp_gu_2d_set_screen_mode(int mode);
int  psp_gu_2d_get_screen_mode(void);
void psp_gu_2d_get_mapping(PspGu2dMapping *out);
void psp_gu_2d_map_xy(float vx, float vy, float *ox, float *oy);
void psp_gu_2d_set_view(const PspGu2dView *v);
extern unsigned psp_gu_2d_map_gen;   /* changes with the mapping */
/* Copies columns s0..s1 of the picture drawn so far to d0..d1 (screen pixels, full height), stretched or mirrored.
 * gaps: only where the depth buffer is still clear. The caller's state is lost: bind and set it again. */
void psp_gu_2d_copy_columns(float d0, float d1, float s0, float s1, int gaps);
/* 1: what is drawn widens psp_gu_2d_span (virtual columns before the view); 2: the same and nothing is drawn. */
extern int   psp_gu_2d_measure;
extern float psp_gu_2d_span[2];
static inline void psp_gu_2d_spans(float a, float b)
{
    if (a > b) { float t = a; a = b; b = t; }
    if (a < psp_gu_2d_span[0]) psp_gu_2d_span[0] = a;
    if (b > psp_gu_2d_span[1]) psp_gu_2d_span[1] = b;
}

/* Frame boundaries */
void psp_gu_2d_begin_frame(void);
void psp_gu_2d_end_frame(void);
void psp_gu_2d_close_list(void);          /* runs and closes the open list; the next draw opens a new one */
extern int (*psp_gu_2d_overlay)(void);    /* set while a system dialog is up: end_frame leaves a black frame and calls it */

/* flClear P165 semantics: mode 0 = Z only, mode 1 = color + Z */
void psp_gu_2d_clear(int mode, uint32_t argb);

/* Render state & texture binding */
void psp_gu_2d_decode_gs_alpha(uint64_t gs_alpha, int abe, PspGu2dBlend *out);
void psp_gu_2d_decode_gs_test(uint32_t gs_test, PspGu2dTest *out);
void psp_gu_2d_set_gs_alpha(uint64_t gs_alpha, int abe);
void psp_gu_2d_set_gs_test(uint32_t gs_test, int depth_write);
void psp_gu_2d_set_scissor(int vx, int vy, int vw, int vh);
void psp_gu_2d_set_filter(int linear);
void psp_gu_2d_set_wrap(int clamp_u, int clamp_v);
void psp_gu_2d_bind_tex(int tex_slot, const void *src_pix, int w, int h, int psm, int dirty,
                        int pal_slot, const uint32_t *src_clut, int ncolors, int pal_dirty);
void psp_gu_2d_unbind_tex(void);
void psp_gu_2d_bind_raw(const void *t4_pix, int w, int h, const uint32_t *ge_clut16); /* linear T4 in memory, read in place */

/* REGION_CLAMP UV helper (P167): computes 0-bleed UVs for a sub-tile */
void psp_gu_2d_region_clamp_uv(int u0, int v0, int tile_w, int tile_h, int linear,
                               float *out_u0, float *out_v0, float *out_u1, float *out_v1);

/* 2D draw primitives */
void psp_gu_2d_draw_spr_t(const PspGu2dSprT *spr);
void psp_gu_2d_draw_spr_f(const PspGu2dSprF *spr);
void psp_gu_2d_draw_tri_t(const PspGu2dTriT *tri);
/* Corners 0 1 / 2 3 in 12.4 virtual pixels, depth buffer z, GE colour */
void psp_gu_2d_quad(const int x[4], const int y[4], float z, float u0, float v0, float u1, float v1, uint32_t abgr);
void psp_gu_2d_draw_ss_tile(const PspGu2dSsTile *tile);

/* Flush any batched vertices immediately */
void psp_gu_2d_flush(void);

/* Depth buffer value (0..1, larger = nearer) of a GS depth z / zscale. The
 * game keeps nearly all depths at the far end of the GS range (about 1 / w),
 * too fine for the GE's 16-bit buffer. The scene's far part, 0..psp_gu_2d_zfar,
 * gets 0.62 of it; zfar follows the largest depth under 1/32 that the last
 * frames drew (psp_gu_2d_begin_frame). 1/32..1 (HUD, sprites) always gets the
 * top 3/8. The map is fixed within a frame and monotonic, so the GREATER /
 * GEQUAL tests order draws as on the GS. */
#define PSP_GU_2D_DEPTH_SPLIT (1.0f / 32.0f)
#define PSP_GU_2D_DEPTH_FAR   0.62f
/* The fight HUD's models stand 100 to 100.4 from their camera, layers (frame,
 * portrait, TV noise) 0.01 apart: 1e-6 in z, about one step. This slice gets 8
 * steps per 1e-6 around its middle. It then overlaps the depths next to it
 * (+- 0.0002 at most), where nothing else of a fight is. */
#define PSP_GU_2D_HUD_Z     0.00965f
#define PSP_GU_2D_HUD_HALF  0.00002f
#define PSP_GU_2D_HUD_SLOPE 122.0f
extern float psp_gu_2d_zfar, psp_gu_2d_zmax;
static inline float psp_gu_2d_depth(float z)
{
    const float split = PSP_GU_2D_DEPTH_SPLIT;
    if (!(z > 0.0f)) return 0.0f;
    if (z >= 1.0f) return 1.0f;
    if (z >= split) return 0.625f + (z - split) * (0.375f / (1.0f - split));
    if (z > psp_gu_2d_zmax) psp_gu_2d_zmax = z;
    if (z <= psp_gu_2d_zfar) {
        const float d = z - PSP_GU_2D_HUD_Z;
        if (d >= -PSP_GU_2D_HUD_HALF && d <= PSP_GU_2D_HUD_HALF)
            return PSP_GU_2D_HUD_Z * (PSP_GU_2D_DEPTH_FAR / psp_gu_2d_zfar) + d * PSP_GU_2D_HUD_SLOPE;
        return z * (PSP_GU_2D_DEPTH_FAR / psp_gu_2d_zfar);
    }
    return PSP_GU_2D_DEPTH_FAR + (z - psp_gu_2d_zfar) * ((0.625f - PSP_GU_2D_DEPTH_FAR) / (split - psp_gu_2d_zfar));
}

void psp_gu_2d_sync_midframe(void);
void psp_gu_2d_reserve(unsigned bytes);
void psp_gu_2d_emit_state(void);
uint32_t psp_gu_2d_draw_gen(void); /* changes with every 2D flush, clear and frame */
void psp_gu_2d_invalidate_hw_state(void);

/* Telemetry */
void psp_gu_2d_stats(PspGu2dStats *out);
void psp_gu_2d_reset_stats(void);

#ifdef __cplusplus
}
#endif

#endif /* PSP_GU_2D_H */
