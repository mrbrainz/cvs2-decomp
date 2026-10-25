#include "common.h"
#include "plw.h"

INCLUDE_ASM("asm/nonmatchings/to", to_zenkaku);

INCLUDE_ASM("asm/nonmatchings/to", to_zenkaku_spec);

s32 ext_jis(s32 arg0, s16 arg1);
s32 ext_jis(s32 arg0, s16 arg1) {
    return ((arg0 & 0xFF) | ((arg1 & 0x100) + 0x2400)) & 0xFFFF;
}

INCLUDE_ASM("asm/nonmatchings/to", to_hankaku);
