#include "common.h"

INCLUDE_ASM("asm/nonmatchings/topthread", topThread);

INCLUDE_ASM("asm/nonmatchings/topthread", InitThread);

INCLUDE_ASM("asm/nonmatchings/topthread", iWakeupThread);

INCLUDE_ASM("asm/nonmatchings/topthread", iRotateThreadReadyQueue);

INCLUDE_ASM("asm/nonmatchings/topthread", iSuspendThread);
