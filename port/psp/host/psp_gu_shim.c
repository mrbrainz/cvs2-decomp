/* psp-gcc (EABI32): sceGu* and dcache wrappers for clang o32 callers.
 * >4-arg and float-arg functions take a single pointer in $a0, which is
 * identical between o32 and EABI32.
 */
#include <pspgu.h>
#include <pspge.h>
#include <pspthreadman.h>
#include <pspdisplay.h>
#include <psputils.h>
#include "psp_gu_shim.h"
#include "psp_ge_emit.h"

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
/* libgu moves the direct list's stall address after every draw: a system call
 * whose kernel code evicts the renderer from the 16 KB I-cache. Pass on one in
 * GE_STALL_EVERY, and always the one sceGuFinish makes. */
extern struct { unsigned int *start, *current; } *gu_list;   /* libgu's open list */
extern int ge_list_executed[];
uint32_t **psp_gu_curp;
int        psp_gu_draws;
static int stall_skip = 1;
int __real_sceGeListUpdateStallAddr(int qid, void *stall);
int __wrap_sceGeListUpdateStallAddr(int qid, void *stall)
{
    if (stall_skip && ++psp_gu_draws < GE_STALL_EVERY) return 0;
    psp_gu_draws = 0;
    return __real_sceGeListUpdateStallAddr(qid, stall);
}

void psp_gu_kick(void)
{
    psp_gu_draws = 0;
    __real_sceGeListUpdateStallAddr(ge_list_executed[0], gu_list->current);
}

int psp_gu_start(int ctype, void *list)
{
    int r = sceGuStart(ctype, list);
    psp_gu_curp = (uint32_t **)&gu_list->current;
    return r;
}

int psp_gu_finish(void)
{
    int r;
    stall_skip = 0;
    r = sceGuFinish();
    stall_skip = 1;
    return r;
}
int psp_gu_sync(int mode, int what) { return sceGuSync(mode, what); }

/* Present without waiting for the GE: the frame's last list shows its buffer
 * from the GE's finish interrupt, so the CPU can start the next frame while
 * the GE ends this one. Done before the vblank, the flip happens at it; done
 * after it, at once (a GE a little late then costs the top lines, not a frame). */
extern struct { int pixel_size, frame_width; void *frame_buffer, *disp_buffer; } gu_draw_buffer;   /* libgu's */
static volatile int present_pending;
static void        *present_fb;
static unsigned     present_vc;

static void present_set(int sync)
{
    sceDisplaySetFrameBuf(present_fb, gu_draw_buffer.frame_width, gu_draw_buffer.pixel_size, sync);
}

static void present_done(int id)
{
    (void)id;
    if (!present_pending) return;
    present_set(sceDisplayGetVcount() == present_vc ? PSP_DISPLAY_SETBUF_NEXTFRAME : PSP_DISPLAY_SETBUF_IMMEDIATE);
    present_pending = 0;
}

int psp_gu_presenting(void) { return present_pending; }

/* Until the GE is done with the presented frame. Not sceGuSync: that waits
 * for the next list too, which may be open and stalled. */
void psp_gu_present_wait(void)
{
    while (present_pending) sceKernelDelayThread(50);
}

/* End the open list and show what it drew; the next list draws to the other
 * buffer. hold: leave the last picture up and draw over this one. */
void psp_gu_present(int hold)
{
    void *drawn = gu_draw_buffer.frame_buffer;
    psp_gu_present_wait();
    sceGuSetCallback(GU_CALLBACK_FINISH, present_done);
    present_fb = (char *)sceGeEdramGetAddr() + (unsigned)(hold ? gu_draw_buffer.disp_buffer : drawn);
    present_vc = sceDisplayGetVcount();
    present_pending = 1;
    psp_gu_finish();
    if (hold) return;
    gu_draw_buffer.frame_buffer = gu_draw_buffer.disp_buffer;
    gu_draw_buffer.disp_buffer  = drawn;
}

/* EDRAM offset of the picture last presented */
unsigned psp_gu_drawn(void) { return (unsigned)gu_draw_buffer.frame_buffer; }   /* of the one being drawn */
unsigned psp_gu_shown(void) { return (unsigned)gu_draw_buffer.disp_buffer; }

void psp_gu_present_drawn(void)
{
    void *drawn = gu_draw_buffer.frame_buffer;
    present_fb = (char *)sceGeEdramGetAddr() + (unsigned)drawn;
    present_set(PSP_DISPLAY_SETBUF_NEXTFRAME);
    gu_draw_buffer.frame_buffer = gu_draw_buffer.disp_buffer;
    gu_draw_buffer.disp_buffer  = drawn;
}

/* After the vblank wait: a vblank between present_done's count and its call
 * would leave the flip for the next one. */
void psp_gu_present_vblank(void)
{
    if (!present_pending && present_fb) present_set(PSP_DISPLAY_SETBUF_IMMEDIATE);
}

/* 1 = the vblank after `last` went by less than PRESENT_LATE lines ago: the
 * frame is shown at once (the top lines may tear) and the caller starts the
 * next one without a wait, so one slow frame is caught up instead of costing
 * a whole vblank. */
#define PRESENT_LATE 100   /* of 286, about 6 ms */
int psp_gu_present_late(unsigned last)
{
    if (sceDisplayGetVcount() != last + 1u || sceDisplayGetCurrentHcount() >= PRESENT_LATE) return 0;
    present_vc = last;
    psp_gu_present_vblank();
    return 1;
}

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
