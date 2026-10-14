#include "common.h"

INCLUDE_ASM("asm/nonmatchings/flps2sendrenderstate", flBeginRender);

INCLUDE_ASM("asm/nonmatchings/flps2sendrenderstate", flEndRender);

INCLUDE_ASM("asm/nonmatchings/flps2sendrenderstate", flPS2InitRenderState);

INCLUDE_ASM("asm/nonmatchings/flps2sendrenderstate", flSetRenderState);

INCLUDE_ASM("asm/nonmatchings/flps2sendrenderstate", flGetRenderState);

INCLUDE_ASM("asm/nonmatchings/flps2sendrenderstate", flPS2SetClearColor);

INCLUDE_ASM("asm/nonmatchings/flps2sendrenderstate", flPS2GetClearColor);

INCLUDE_ASM("asm/nonmatchings/flps2sendrenderstate", flPS2SendRenderState_SCISSOR);

INCLUDE_ASM("asm/nonmatchings/flps2sendrenderstate", flPS2SendRenderState_TEST);

INCLUDE_ASM("asm/nonmatchings/flps2sendrenderstate", flPS2SendRenderState_ALPHA);

INCLUDE_ASM("asm/nonmatchings/flps2sendrenderstate", flPS2SendRenderState_FOGCOL);

INCLUDE_ASM("asm/nonmatchings/flps2sendrenderstate", flPS2SendRenderState_TEX1);
