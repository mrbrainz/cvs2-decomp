#include "common.h"
#include "plw.h"
s32 is_jisknj();

INCLUDE_ASM("asm/nonmatchings/is_356080", jiritu_makedisp);

INCLUDE_ASM("asm/nonmatchings/is_356080", inc_gun);

INCLUDE_ASM("asm/nonmatchings/is_356080", next_gun);

INCLUDE_ASM("asm/nonmatchings/is_356080", back_gun);

INCLUDE_ASM("asm/nonmatchings/is_356080", is_jis);

INCLUDE_ASM("asm/nonmatchings/is_356080", is_kanji);

INCLUDE_ASM("asm/nonmatchings/is_356080", is_shift);

INCLUDE_ASM("asm/nonmatchings/is_356080", setmean);

INCLUDE_ASM("asm/nonmatchings/is_356080", change_kind);

s32 shiftlen();
s32 shiftlen(s32 arg0) {
    s32 temp_a0;
    s32 temp_v1;

    temp_a0 = arg0 & 0xFFFF;
    temp_v1 = temp_a0 & 0xFF00;
    switch (temp_v1) {                              /* irregular */
    case 0x8000:
        /* fallthrough */
    case 0x8500:
        return 1;
    case 0x8600:
        if ((temp_a0 & 0xFF) < 0x9E) {
            return 1;
        }
    default:
        return 2;
    }
}

INCLUDE_ASM("asm/nonmatchings/is_356080", sstrtom);

INCLUDE_ASM("asm/nonmatchings/is_356080", to_ucode);

INCLUDE_ASM("asm/nonmatchings/is_356080", is_kata);

s32 is_jisknj(s32 arg0) {
    return (arg0 & 0xFFFF) >= 0x3020;
}

INCLUDE_ASM("asm/nonmatchings/is_356080", is_jiskig);

INCLUDE_ASM("asm/nonmatchings/is_356080", meantosjis);

INCLUDE_ASM("asm/nonmatchings/is_356080", ask_sjis2jis);

INCLUDE_ASM("asm/nonmatchings/is_356080", ask_jis2sjis);

INCLUDE_ASM("asm/nonmatchings/is_356080", init_univmem);
