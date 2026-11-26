#include "common.h"
#include "plw.h"

INCLUDE_ASM("asm/nonmatchings/flreleaseclayhandle", flReleaseClayHandle);

s32 flCompactClay(void);
s32 flCompactClay(void) {
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/flreleaseclayhandle", flPS2SetShaderParam);
