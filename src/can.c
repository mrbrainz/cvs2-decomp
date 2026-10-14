#include "common.h"
#include "plw.h"

INCLUDE_ASM("asm/nonmatchings/can", can_daku);

INCLUDE_ASM("asm/nonmatchings/can", can_handaku);

INCLUDE_ASM("asm/nonmatchings/can", srch_ucode);

INCLUDE_ASM("asm/nonmatchings/can", getbit);

s32 g2jodo();
s32 g2jodo(s32 arg0) {
    s32 temp_v0;

    temp_v0 = arg0 & 0xFF;
    if ((temp_v0 > 0) && (temp_v0 < 0xE)) {
        return (temp_v0 + 0x7F) & 0xFF;
    }
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/can", goku_connect);

INCLUDE_ASM("asm/nonmatchings/can", setu_end);
