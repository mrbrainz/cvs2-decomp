#include "common.h"
#include "plw.h"

INCLUDE_ASM("asm/nonmatchings/kh", free_kouholists);

INCLUDE_ASM("asm/nonmatchings/kh", null_kouho);

INCLUDE_ASM("asm/nonmatchings/kh", create_kouho);

INCLUDE_ASM("asm/nonmatchings/kh", kstrncpy);

INCLUDE_ASM("asm/nonmatchings/kh", raw_kouho);

INCLUDE_ASM("asm/nonmatchings/kh", khmem_raw);

INCLUDE_ASM("asm/nonmatchings/kh", kh_mergesort);

INCLUDE_ASM("asm/nonmatchings/kh", kh_merge_getone);

INCLUDE_ASM("asm/nonmatchings/kh", kh_append_init);

INCLUDE_ASM("asm/nonmatchings/kh", kh_append);

INCLUDE_ASM("asm/nonmatchings/kh", exist_kouho);

INCLUDE_ASM("asm/nonmatchings/kh", kh_skip);

INCLUDE_ASM("asm/nonmatchings/kh", kh_followed);

INCLUDE_ASM("asm/nonmatchings/kh", kh_endof);

s32 kh_followed(s32);
s32 kh_count();
s32 kh_count(s32 arg0) {
    s32 var_a0;
    s32 var_s0;

    var_a0 = arg0;
    var_s0 = 0;
    if (var_a0 != 0) {
        do {
            var_a0 = kh_followed(var_a0);
            var_s0 += 1;
        } while (var_a0 != 0);
    }
    return var_s0;
}

INCLUDE_ASM("asm/nonmatchings/kh", kh_length);

INCLUDE_ASM("asm/nonmatchings/kh", take_kouho);

INCLUDE_ASM("asm/nonmatchings/kh", disp_kouho);

INCLUDE_ASM("asm/nonmatchings/kh", kouho_set_num);

INCLUDE_ASM("asm/nonmatchings/kh", kouho_makedisp);
