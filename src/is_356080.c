#include "common.h"
#include "plw.h"
#include "m2c.h"
s32 is_jisknj();

INCLUDE_ASM("asm/nonmatchings/is_356080", jiritu_makedisp);

INCLUDE_ASM("asm/nonmatchings/is_356080", inc_gun);

M2C_UNK disp_kouho();
s32 inc_gun(s32);
M2C_UNK init_kouho(M2C_UNK, M2C_UNK);
s32 take_kouho(s32, s32);
extern s32 gun_nkh;
extern s32 gun_num;
extern s32 top_kh;
s32 next_gun();
s32 next_gun(s32 arg0, s32 arg1) {
    s32 temp_s0;
    s32 temp_v0;

    temp_s0 = top_kh;
    top_kh = take_kouho(top_kh, gun_num);
    temp_v0 = inc_gun(top_kh);
    if (temp_v0 == 0) {
        if (arg1 == 0) {
            top_kh = temp_s0;
            return 0;
        }
        init_kouho(0, 0);
        goto block_6;
    }
    gun_num = temp_v0;
block_6:
    gun_nkh = 0;
    if (arg0 == 1) {
        disp_kouho();
    }
    return 1;
}

s32 back_gun(s32 arg0, s32 arg1);
s32 back_gun(s32 arg0, s32 arg1) {
    s32 var_s0;
    s32 temp_s1;

    var_s0 = top_kh;
    temp_s1 = gun_num;
    init_kouho(0, 0);
    if (var_s0 == top_kh) {
        if (arg1 == 0) {
            top_kh = var_s0;
            gun_num = temp_s1;
            gun_nkh = 0;
            return 0;
        }
        var_s0 = 0;
        goto loop_4;
    }
loop_4:
    {
        s32 ret = take_kouho(top_kh, gun_num);
        if (ret == var_s0) goto out;
    }
    next_gun(0, 1);
    goto loop_4;
out:
    if (arg0 == 1) {
        disp_kouho();
    }
    return 1;
}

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

s32 srch_ucode(s32);
s32 to_ucode(s32 arg0);
s32 to_ucode(s32 arg0) {
    s32 temp_a1;
    s32 temp_v1;

    temp_a1 = arg0 & 0xFFFF;
    if (temp_a1 > 0x20) {
        if (temp_a1 < 0x7F) {
            return 0;
        }
        goto block_4;
    }
block_4:
    temp_v1 = temp_a1 & 0xFF00;
    switch (temp_v1) {                              /* irregular */
    case 0x2300:
        return temp_a1 & 0x7F;
    case 0x2400:
        return ((temp_a1 & 0x7F) | 0x80) & 0xFF;
    case 0x2500:
        return 0;
    default:
        return srch_ucode(arg0);
    }
}

INCLUDE_ASM("asm/nonmatchings/is_356080", is_kata);

s32 is_jisknj(s32 arg0) {
    return (arg0 & 0xFFFF) >= 0x3020;
}

s32 is_kata(M2C_UNK, M2C_UNK);
s32 is_jiskig(s32 arg0);
s32 is_jiskig(s32 arg0) {
    s32 temp_v1;

    temp_v1 = arg0 & 0xFFFF;
    if (temp_v1 >= 0x2120) {
        if (temp_v1 < 0x3020) {
            return (is_kata(arg0, 0) != 0) ^ 1;
        }
    }
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/is_356080", meantosjis);

INCLUDE_ASM("asm/nonmatchings/is_356080", ask_sjis2jis);

INCLUDE_ASM("asm/nonmatchings/is_356080", ask_jis2sjis);

INCLUDE_ASM("asm/nonmatchings/is_356080", init_univmem);
