/* psp-gcc (EABI32): sceGu* and dcache wrappers for clang o32 callers.
 * >4-arg and float-arg functions take a single pointer in $a0, which is
 * identical between o32 and EABI32.
 */
#include <pspgu.h>
#include <psputils.h>
#include "psp_gu_shim.h"

void gu_blend(const GuBlendArgs *a)
{
    sceGuBlendFunc(a->op, a->src, a->dst, a->srcfix, a->dstfix);
}

void gu_draw(const GuDrawArgs *a)
{
    sceGuDrawArray(a->prim, a->vtype, a->count, a->indices, a->vertices);
}

void gu_teximage(const GuTexImageArgs *a)
{
    sceGuTexImage(a->mipmap, a->width, a->height, a->tbw, a->tbp);
}

void gu_texscale(const GuTexScaleArgs *a)
{
    sceGuTexScale(a->su, a->sv);
    sceGuTexOffset(a->ou, a->ov);
}

void psp_gu_copy_image(const GuCopyImageArgs *a)
{
    sceGuCopyImage(a->psm, a->sx, a->sy, a->width, a->height,
                   a->srcw, a->src, a->dx, a->dy, a->destw, a->dest);
}

int psp_gu_init(void) { return sceGuInit(); }
void psp_gu_term(void) { sceGuTerm(); }
int psp_gu_start(int ctype, void *list) { return sceGuStart(ctype, list); }
int psp_gu_finish(void) { return sceGuFinish(); }
int psp_gu_sync(int mode, int what) { return sceGuSync(mode, what); }
void *psp_gu_swap_buffers(void) { return sceGuSwapBuffers(); }
int psp_gu_display(int state) { return sceGuDisplay(state); }

void psp_gu_draw_buffer(int psm, void *fbp, int fbw) { sceGuDrawBuffer(psm, fbp, fbw); }
void psp_gu_disp_buffer(int width, int height, void *dispbp, int dispbw) { sceGuDispBuffer(width, height, dispbp, dispbw); }
void psp_gu_depth_buffer(void *zbp, int zbw) { sceGuDepthBuffer(zbp, zbw); }

void psp_gu_tex_mode(int tpsm, int maxmips, int mc, int swizzle) { sceGuTexMode(tpsm, maxmips, mc, swizzle); }
void psp_gu_tex_func(int tfx, int tcc) { sceGuTexFunc(tfx, tcc); }
void psp_gu_tex_filter(int min, int mag) { sceGuTexFilter(min, mag); }
void psp_gu_tex_wrap(int u, int v) { sceGuTexWrap(u, v); }
void psp_gu_tex_flush(void) { sceGuTexFlush(); }

void psp_gu_clut_mode(unsigned int cpsm, unsigned int shift, unsigned int mask, unsigned int csa)
{
    sceGuClutMode(cpsm, shift, mask, csa);
}

void psp_gu_clut_load(int num_blocks, const void *cbp) { sceGuClutLoad(num_blocks, cbp); }

void psp_gu_alpha_func(int func, int value, int mask) { sceGuAlphaFunc(func, value, mask); }
void psp_gu_depth_func(int func) { sceGuDepthFunc(func); }
void psp_gu_depth_mask(int mask) { sceGuDepthMask(mask); }
void psp_gu_enable(int state) { sceGuEnable(state); }
void psp_gu_disable(int state) { sceGuDisable(state); }
void *psp_gu_get_memory(int size) { return sceGuGetMemory(size); }

void psp_dcache_writeback_range(const void *p, unsigned int size)
{
    sceKernelDcacheWritebackRange(p, size);
}

void psp_dcache_writeback_invalidate_range(const void *p, unsigned int size)
{
    sceKernelDcacheWritebackInvalidateRange(p, size);
}
