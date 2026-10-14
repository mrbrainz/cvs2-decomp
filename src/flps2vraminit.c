#include "common.h"

INCLUDE_ASM("asm/nonmatchings/flps2vraminit", flPS2VramInit);

INCLUDE_ASM("asm/nonmatchings/flps2vraminit", flPS2PullVramWork);

INCLUDE_ASM("asm/nonmatchings/flps2vraminit", flPS2PushVramWork);

INCLUDE_ASM("asm/nonmatchings/flps2vraminit", flPS2ChainVramWork);

INCLUDE_ASM("asm/nonmatchings/flps2vraminit", flPS2SearchVramList);

INCLUDE_ASM("asm/nonmatchings/flps2vraminit", flPS2AddVramList);

INCLUDE_ASM("asm/nonmatchings/flps2vraminit", flPS2RewriteVramList);

INCLUDE_ASM("asm/nonmatchings/flps2vraminit", flPS2DeleteVramList);

INCLUDE_ASM("asm/nonmatchings/flps2vraminit", flPS2GetVramFreeArea);

INCLUDE_ASM("asm/nonmatchings/flps2vraminit", flPS2SearchVramSpace);

INCLUDE_ASM("asm/nonmatchings/flps2vraminit", flPS2SearchVramChange);

INCLUDE_ASM("asm/nonmatchings/flps2vraminit", flInitialize);

INCLUDE_ASM("asm/nonmatchings/flps2vraminit", interrupt);

INCLUDE_ASM("asm/nonmatchings/flps2vraminit", flFlip);

INCLUDE_ASM("asm/nonmatchings/flps2vraminit", flPS2VramFullClear);

INCLUDE_ASM("asm/nonmatchings/flps2vraminit", flLogOut);

INCLUDE_ASM("asm/nonmatchings/flps2vraminit", flClear);
