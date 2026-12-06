/* psp-gcc (EABI32): additional sceGu* wrappers for clang o32 callers (P18). */
#include <pspgu.h>
#include <pspdisplay.h>
#include "psp_gu_2d_eabi.h"

void psp_gu_offset(unsigned int x, unsigned int y)
{
    sceGuOffset(x, y);
}

void psp_gu_viewport(int cx, int cy, int width, int height)
{
    sceGuViewport(cx, cy, width, height);
}

void psp_gu_scissor(int x, int y, int width, int height)
{
    sceGuScissor(x, y, width, height);
}

void psp_gu_clear_color(unsigned int color)
{
    sceGuClearColor(color);
}

void psp_gu_clear_depth(unsigned int depth)
{
    sceGuClearDepth(depth);
}

void psp_gu_clear(int flags)
{
    sceGuClear(flags);
}

void psp_gu_color(unsigned int color)
{
    sceGuColor(color);
}

void psp_gu_shade_model(int mode)
{
    sceGuShadeModel(mode);
}

void psp_gu_depth_range(int near_val, int far_val)
{
    sceGuDepthRange(near_val, far_val);
}

void psp_gu_front_face(int order)
{
    sceGuFrontFace(order);
}

void psp_gu_ambient_color(unsigned int color)
{
    sceGuAmbientColor(color);
}

void psp_gu_set_dither_default(void)
{
    static const ScePspIMatrix4 dith = {
        { -4,  0, -3,  1 },
        {  2, -2,  3, -1 },
        { -3,  1, -4,  0 },
        {  3, -1,  2, -2 }
    };
    sceGuSetDither(&dith);
}

int psp_gu_check_list(void)
{
    return sceGuCheckList();
}

void psp_gu_wait_vblank(void)
{
    sceDisplayWaitVblankStart();
}
