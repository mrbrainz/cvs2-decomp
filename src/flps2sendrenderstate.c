#include "common.h"
#include "plw.h"
#include "m2c.h"

extern s32 flPs2State[];
s32 flBeginRender(void);
s32 flBeginRender(void) {
    flPs2State[245] = 1;
    return 1;
}

extern s32 flPs2State[];
s32 flEndRender(void);
s32 flEndRender(void) {
    flPs2State[245] = 2;
    return 1;
}

void flInitPhaseFinished(void);
void flInitPhaseStarted(void);
void flPS2SendRenderState_ALPHA(s32, s32);
void flPS2SendRenderState_SCISSOR(s32, s32, s32, s32, s32);
extern s32 flHeight;
extern s32 flSystemRenderOperation;
extern s32 flSystemRenderState;
extern s32 flWidth;
s32 flPS2InitRenderState(void);
s32 flPS2InitRenderState(void) {
    flSystemRenderState = 0x102;
    flSystemRenderOperation = 0x32;
    flInitPhaseStarted();
    flPS2SendRenderState_ALPHA(flSystemRenderOperation, 0);
    flSetRenderState(0x67, 1);
    flSetRenderState(0x61, 0);
    flPS2SendRenderState_SCISSOR(0, 0, flWidth, flHeight, 2);
    flInitPhaseFinished();
    return 1;
}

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
