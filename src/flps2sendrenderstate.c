#include "common.h"
#include "plw.h"

INCLUDE_ASM("asm/nonmatchings/flps2sendrenderstate", flBeginRender);

extern s32 flPs2State[];
s32 flEndRender(void);
s32 flEndRender(void) {
    flPs2State[245] = 2;
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/flps2sendrenderstate", flPS2InitRenderState);

INCLUDE_ASM("asm/nonmatchings/flps2sendrenderstate", flSetRenderState);

INCLUDE_ASM("asm/nonmatchings/flps2sendrenderstate", flGetRenderState);

extern s32 flPs2State[];
void flPS2SetClearColor(s32 arg0);
void flPS2SetClearColor(s32 arg0) {
    flPs2State[224] = arg0;
}

extern s32 flPs2State[];
s32 flPS2GetClearColor(void);
s32 flPS2GetClearColor(void) {
    return flPs2State[224];
}

INCLUDE_ASM("asm/nonmatchings/flps2sendrenderstate", flPS2SendRenderState_SCISSOR);

INCLUDE_ASM("asm/nonmatchings/flps2sendrenderstate", flPS2SendRenderState_TEST);

INCLUDE_ASM("asm/nonmatchings/flps2sendrenderstate", flPS2SendRenderState_ALPHA);

INCLUDE_ASM("asm/nonmatchings/flps2sendrenderstate", flPS2SendRenderState_FOGCOL);

INCLUDE_ASM("asm/nonmatchings/flps2sendrenderstate", flPS2SendRenderState_TEX1);
