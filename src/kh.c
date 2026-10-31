#include "common.h"
#include "plw.h"
#include "m2c.h"

M2C_UNK free_mem(s32);
void free_kouholists(PLW *arg0);
void free_kouholists(PLW *arg0) {
    void *var_s0;

    var_s0 = arg0;
    if (var_s0 != 0) {
        do {
            free_mem(M2C_FIELD(var_s0, s32 *, 8));
            var_s0 = M2C_FIELD(var_s0, void **, 0xC);
        } while (var_s0 != 0);
    }
}

void *alloc_mem();
void null_kouho(s8 arg0);
void null_kouho(s8 arg0) {
    void *temp_v0;

    temp_v0 = alloc_mem();
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, u8 *, 0) = 0x80;
        M2C_FIELD(temp_v0, s8 *, 1) = 0;
        M2C_FIELD(temp_v0, s8 *, 6) = arg0;
        M2C_FIELD(temp_v0, s8 *, 7) = 0;
        M2C_FIELD(temp_v0, s32 *, 8) = 0;
        M2C_FIELD(temp_v0, u16 *, 0xC) = 0xFFFF;
        M2C_FIELD(temp_v0, s32 *, 0x10) = 0;
    }
}

INCLUDE_ASM("asm/nonmatchings/kh", create_kouho);

INCLUDE_ASM("asm/nonmatchings/kh", kstrncpy);

INCLUDE_ASM("asm/nonmatchings/kh", raw_kouho);

M2C_UNK free_khmemlist(s32);
s32 raw_kouho(s32, s32, s32);
extern s32 cur_len;
extern s32 cur_pos;
extern u8 hchar[];
void khmem_raw();
void khmem_raw(s32 arg0) {
    struct { s8 p[0xc]; s32 v; } *fa_temp_s0_C;
    void *temp_s0;

    temp_s0 = hchar + (cur_pos * 0x1C);

    fa_temp_s0_C = (void *)temp_s0;
    free_khmemlist(fa_temp_s0_C->v);
    fa_temp_s0_C->v = raw_kouho(cur_pos, cur_len, arg0);
}

INCLUDE_ASM("asm/nonmatchings/kh", kh_mergesort);

INCLUDE_ASM("asm/nonmatchings/kh", kh_merge_getone);

INCLUDE_ASM("asm/nonmatchings/kh", kh_append_init);

INCLUDE_ASM("asm/nonmatchings/kh", kh_append);

INCLUDE_ASM("asm/nonmatchings/kh", exist_kouho);

INCLUDE_ASM("asm/nonmatchings/kh", kh_skip);

INCLUDE_ASM("asm/nonmatchings/kh", kh_followed);

void *kh_endof();
void *kh_endof(void *arg0) {
    void *temp_v0;
    void *var_a0;

    var_a0 = arg0;
    if (var_a0 == 0) {
        return 0;
    }
loop_2:
    temp_v0 = M2C_FIELD(var_a0, void **, 0x10);
    if (temp_v0 != 0) {
        var_a0 = temp_v0;
        goto loop_2;
    }
    return var_a0;
}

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

s32 take_kouho(s32 arg0, s32 arg1);
s32 take_kouho(s32 arg0, s32 arg1) {
    s32 var_a0;
    s32 var_s0;

    var_a0 = arg0;
    var_s0 = arg1;
    while (var_s0-- != 0) {
        var_a0 = kh_followed(var_a0);
    }
    return var_a0;
}

INCLUDE_ASM("asm/nonmatchings/kh", disp_kouho);

INCLUDE_ASM("asm/nonmatchings/kh", kouho_set_num);

s32 jiritu_makedisp(void *, s32);
s32 roman_makedisp(s32, s32, s32, M2C_UNK);
s32 kouho_makedisp(s32 arg0, s32 arg1, void *arg2, s32 arg3);
s32 kouho_makedisp(s32 arg0, s32 arg1, void *arg2, s32 arg3) {
    s32 temp_v0;
    u8 temp_v1;

    if ((arg2 == 0) || (M2C_FIELD(arg2, u8 *, 0) & 0x80)) {
        return roman_makedisp(arg0, arg1, arg3, 0);
    }
    temp_v0 = jiritu_makedisp(arg2, arg3);
    temp_v1 = M2C_FIELD(arg2, u8 *, 6);
    arg3 += temp_v0 * 2;
    temp_v0 += roman_makedisp(arg0 + temp_v1, arg1 - temp_v1, arg3, 0);
    return temp_v0;
}
