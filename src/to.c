#include "common.h"
#include "plw.h"

extern u8 asc2jis[];
u16 to_zenkaku(s32 arg0);
u16 to_zenkaku(s32 arg0) {
    u16 var_v0;
    u32 temp;

    var_v0 = (((s16 *)asc2jis)[(arg0 & 0xFF)]);
    temp = (u16)arg0;
    if (((var_v0 & 0xFF00) == 0x2500) && !(temp & 0x100)) {
        var_v0 = ((var_v0 & 0xFF) | 0x2400) & 0xFFFF;
    }
    return var_v0;
}

INCLUDE_ASM("asm/nonmatchings/to", to_zenkaku_spec);

s32 ext_jis(s32 arg0, s16 arg1);
s32 ext_jis(s32 arg0, s16 arg1) {
    return ((arg0 & 0xFF) | ((arg1 & 0x100) + 0x2400)) & 0xFFFF;
}

INCLUDE_ASM("asm/nonmatchings/to", to_hankaku);
