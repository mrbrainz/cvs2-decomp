/* EABI32 <-> o32 bridge for PSP GE/GU and dcache calls.
 *
 * psp_gu_shim.c is compiled with psp-gcc (EABI32) against PSPSDK's <pspgu.h>
 * and <psputils.h>. Callers compiled with clang (o32) must route >4-arg and
 * float-arg calls through single-pointer arg structs (passed in $a0).
 * <=4 integer/pointer arg wrappers are also provided so o32 code does not
 * need to include PSPSDK headers directly.
 */
#ifndef PSP_GU_SHIM_H
#define PSP_GU_SHIM_H

#ifdef __cplusplus
extern "C" {
#endif

typedef struct { int op, src, dst; unsigned srcfix, dstfix; } GuBlendArgs;
typedef struct { int prim, vtype, count; const void *indices, *vertices; } GuDrawArgs;
typedef struct { int mipmap, width, height, tbw; const void *tbp; } GuTexImageArgs;
typedef struct { float su, sv, ou, ov; } GuTexScaleArgs;
typedef struct {
    int psm, sx, sy, width, height, srcw;
    void *src;
    int dx, dy, destw;
    void *dest;
} GuCopyImageArgs;

/* >4-arg and float-arg single-pointer shims */
void gu_blend(const GuBlendArgs *a);
void gu_draw(const GuDrawArgs *a);
void gu_teximage(const GuTexImageArgs *a);
void gu_texscale(const GuTexScaleArgs *a);
void psp_gu_copy_image(const GuCopyImageArgs *a);

/* <=4 integer/pointer arg wrappers (prefixed psp_gu_ to avoid libpspgu.a internal symbols) */
int  psp_gu_init(void);
void psp_gu_term(void);
int  psp_gu_start(int ctype, void *list);
int  psp_gu_finish(void);
int  psp_gu_sync(int mode, int what);
void psp_gu_present(int hold);      /* psp_gu_finish + flip when the GE is done; hold = no flip */
unsigned psp_gu_shown(void);
unsigned psp_gu_drawn(void);
void psp_gu_present_vblank(void);   /* call after each vblank wait */
int  psp_gu_present_late(unsigned last);   /* 1 = just missed the vblank after `last`: go on */
void psp_gu_present_wait(void);
void psp_gu_present_drawn(void);    /* flip at the next vblank; every list is done */
int  psp_gu_presenting(void);       /* 1 = the GE still draws the presented frame */
void *psp_gu_swap_buffers(void);
int  psp_gu_display(int state);

void psp_gu_draw_buffer(int psm, void *fbp, int fbw);
void psp_gu_disp_buffer(int width, int height, void *dispbp, int dispbw);
void psp_gu_depth_buffer(void *zbp, int zbw);

void psp_gu_tex_mode(int tpsm, int maxmips, int mc, int swizzle);
void psp_gu_tex_func(int tfx, int tcc);
void psp_gu_tex_filter(int min, int mag);
void psp_gu_tex_wrap(int u, int v);
void psp_gu_tex_flush(void);

void psp_gu_clut_mode(unsigned int cpsm, unsigned int shift, unsigned int mask, unsigned int csa);
void psp_gu_clut_load(int num_blocks, const void *cbp);

void psp_gu_alpha_func(int func, int value, int mask);
void psp_gu_depth_func(int func);
void psp_gu_depth_mask(int mask);
void psp_gu_enable(int state);
void psp_gu_disable(int state);
void *psp_gu_get_memory(int size);

void psp_dcache_writeback_range(const void *p, unsigned int size);
void psp_dcache_writeback_invalidate_range(const void *p, unsigned int size);

#ifdef __cplusplus
}
#endif

#endif /* PSP_GU_SHIM_H */
