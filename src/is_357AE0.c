#include "common.h"
#include "plw.h"
#include "m2c.h"

u16 kh_priority(void *arg0, s32 arg1);
u16 kh_priority(void *arg0, s32 arg1) {
    u16 temp_v0;

    temp_v0 = (u16)arg1;
    if (temp_v0 != 0) {
        return (temp_v0 + 0x3E8) & 0xFFFF;
    }
    return M2C_FIELD(arg0, u16 *, 8);
}

extern u8 rmtype[];
s32 is_alphanum();
s32 is_alphanum(s32 arg0) {
    return *(rmtype + (arg0 & 0xFF)) & 0xC0;
}

s32 is_num();
s32 is_num(s32 arg0) {
    return *(rmtype + (arg0 & 0xFF)) & 0x80;
}

extern u8 rmtype[];
s32 is_alpha();
s32 is_alpha(s32 arg0) {
    return *(rmtype + (arg0 & 0xFF)) & 0x40;
}

s32 is_paren();
s32 is_paren(s32 arg0) {
    return *(rmtype + (arg0 & 0xFF)) & 0x20;
}

INCLUDE_ASM("asm/nonmatchings/is_357AE0", to_roman);

s32 ToUpper();
s32 ToUpper(s32 arg0) {
    s32 temp_v1;

    temp_v1 = arg0 & 0xFF;
    if (temp_v1 >= 0x61) {
        if (temp_v1 < 0x7B) {
            return (temp_v1 - 0x20) & 0xFF;
        }
    }
    return arg0;
}

INCLUDE_ASM("asm/nonmatchings/is_357AE0", getrda2);

INCLUDE_ASM("asm/nonmatchings/is_357AE0", getrda1);

INCLUDE_ASM("asm/nonmatchings/is_357AE0", add_kana_buf);

static u32 bytesin_kana_buf(u32 arg0, u32 arg1);
static u32 bytesin_kana_buf(u32 arg0, u32 arg1) {
    u32 var_a0;
    u32 var_v0;

    var_v0 = 0;
    var_a0 = arg0;
    if (var_a0 < arg1) {
        do {
            if (*(u16*)var_a0 & 0xFF00) {
                var_v0 += 2;
            } else {
                var_v0 += 1;
            }
            var_a0 += 8;
        } while (var_a0 < arg1);
    }
    return var_v0;
}
