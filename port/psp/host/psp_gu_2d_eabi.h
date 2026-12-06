/* EABI32 <-> o32 bridge additions for the PSP sceGu 2D backend (P18).
 *
 * Complements port/psp/host/psp_gu_shim.h without modifying it.
 * Compiled as EABI32 (psp-gcc) in psp_gu_2d_eabi.c; called from clang o32.
 */
#ifndef PSP_GU_2D_EABI_H
#define PSP_GU_2D_EABI_H

#ifdef __cplusplus
extern "C" {
#endif

/* PSPSDK <pspgu.h> constants for o32 callers that do not include PSPSDK headers. */
#ifndef GU_FALSE
#define GU_FALSE 0
#define GU_TRUE  1
#endif

#ifndef GU_TRIANGLES
#define GU_TRIANGLES 3
#define GU_SPRITES   6
#endif

#ifndef GU_DIRECT
#define GU_DIRECT 0
#endif

#ifndef GU_TEXTURE_32BITF
#define GU_TEXTURE_32BITF (3 << 0)
#define GU_COLOR_8888     (7 << 2)
#define GU_VERTEX_32BITF  (3 << 7)
#define GU_TRANSFORM_2D   (1 << 23)
#endif

#ifndef GU_ALPHA_TEST
#define GU_ALPHA_TEST   0
#define GU_DEPTH_TEST   1
#define GU_SCISSOR_TEST 2
#define GU_STENCIL_TEST 3
#define GU_BLEND        4
#define GU_CULL_FACE    5
#define GU_DITHER       6
#define GU_FOG          7
#define GU_CLIP_PLANES  8
#define GU_TEXTURE_2D   9
#endif

#ifndef GU_FLAT
#define GU_FLAT   0
#define GU_SMOOTH 1
#endif

#ifndef GU_NEAREST
#define GU_NEAREST 0
#define GU_LINEAR  1
#endif

#ifndef GU_REPEAT
#define GU_REPEAT 0
#define GU_CLAMP  1
#endif

#ifndef GU_CW
#define GU_CW  0
#define GU_CCW 1
#endif

#ifndef GU_NEVER
#define GU_NEVER    0
#define GU_ALWAYS   1
#define GU_EQUAL    2
#define GU_NOTEQUAL 3
#define GU_LESS     4
#define GU_LEQUAL   5
#define GU_GREATER  6
#define GU_GEQUAL   7
#endif

#ifndef GU_COLOR_BUFFER_BIT
#define GU_COLOR_BUFFER_BIT   1
#define GU_STENCIL_BUFFER_BIT 2
#define GU_DEPTH_BUFFER_BIT   4
#define GU_FAST_CLEAR_BIT     16
#endif

#ifndef GU_TFX_MODULATE
#define GU_TFX_MODULATE 0
#define GU_TFX_DECAL    1
#define GU_TFX_BLEND    2
#define GU_TFX_REPLACE  3
#define GU_TFX_ADD      4
#endif

#ifndef GU_TCC_RGB
#define GU_TCC_RGB  0
#define GU_TCC_RGBA 1
#endif

#ifndef GU_ADD
#define GU_ADD              0
#define GU_SUBTRACT         1
#define GU_REVERSE_SUBTRACT 2
#define GU_MIN              3
#define GU_MAX              4
#define GU_ABS              5
#endif

#ifndef GU_SRC_ALPHA
#define GU_OTHER_COLOR           0
#define GU_ONE_MINUS_OTHER_COLOR 1
#define GU_SRC_ALPHA             2
#define GU_ONE_MINUS_SRC_ALPHA   3
#define GU_DST_ALPHA             4
#define GU_ONE_MINUS_DST_ALPHA   5
#define GU_FIX                   10
#endif

/* <=4 integer/pointer arg wrappers */
void psp_gu_offset(unsigned int x, unsigned int y);
void psp_gu_viewport(int cx, int cy, int width, int height);
void psp_gu_scissor(int x, int y, int width, int height);
void psp_gu_clear_color(unsigned int color);
void psp_gu_clear_depth(unsigned int depth);
void psp_gu_clear(int flags);
void psp_gu_color(unsigned int color);
void psp_gu_shade_model(int mode);
void psp_gu_depth_range(int near_val, int far_val);
void psp_gu_front_face(int order);
void psp_gu_ambient_color(unsigned int color);
void psp_gu_set_dither_default(void);
int  psp_gu_check_list(void);
void psp_gu_wait_vblank(void);

#ifdef __cplusplus
}
#endif

#endif /* PSP_GU_2D_EABI_H */
