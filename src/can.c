#include "common.h"
#include "plw.h"
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/can", can_daku);

INCLUDE_ASM("asm/nonmatchings/can", can_handaku);

INCLUDE_ASM("asm/nonmatchings/can", srch_ucode);

extern u8 bitpool[];
extern u8 power[8];
s32 getbit(s16 arg0);
s32 getbit(s16 arg0) {
    return bitpool[arg0 >> 3] & power[arg0 & 7];
}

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
