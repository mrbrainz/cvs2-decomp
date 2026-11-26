#include "common.h"
#include "plw.h"
#include "m2c.h"

extern void **free_univ;
extern s32 mem_count;
void *alloc_mem(void);
void *alloc_mem(void) {
    void **temp_v0;

    temp_v0 = free_univ;
    if (temp_v0 == 0) {
        return 0;
    }
    free_univ = (void **) *temp_v0;
    mem_count -= 1;
    return temp_v0;
}

INCLUDE_ASM("asm/nonmatchings/free_356B90", free_mem);

void free_pwmemlist(void *arg0);
void free_pwmemlist(void *arg0) {
    void *temp_s0;
    void *var_a0;

    var_a0 = arg0;
    if (var_a0 != 0) {
        do {
            temp_s0 = M2C_FIELD(var_a0, void **, 8);
            free_mem((s32) var_a0);
            var_a0 = temp_s0;
        } while (temp_s0 != 0);
    }
}

INCLUDE_ASM("asm/nonmatchings/free_356B90", free_chmemlist);

void free_bsmemlist(void *arg0);
void free_bsmemlist(void *arg0) {
    void *temp_s0;
    void *var_a0;

    var_a0 = arg0;
    if (var_a0 != 0) {
        do {
            temp_s0 = M2C_FIELD(var_a0, void **, 0xC);
            free_mem((s32) var_a0);
            var_a0 = temp_s0;
        } while (temp_s0 != 0);
    }
}

void free_khmemlist(s32 arg0);
void free_khmemlist(s32 arg0) {
    s32 temp_s0;
    s32 var_a0;

    var_a0 = arg0;
    if (var_a0 != 0) {
        do {
            temp_s0 = M2C_FIELD(var_a0, s32 *, 0x10);
            free_mem(var_a0);
            var_a0 = temp_s0;
        } while (temp_s0 != 0);
    }
}

void free_klmemlist(void *arg0);
void free_klmemlist(void *arg0) {
    void *temp_s0;
    void *var_a0;

    var_a0 = arg0;
    if (var_a0 != 0) {
        do {
            temp_s0 = M2C_FIELD(var_a0, void **, 0xC);
            free_mem((s32) var_a0);
            var_a0 = temp_s0;
        } while (temp_s0 != 0);
    }
}

INCLUDE_ASM("asm/nonmatchings/free_356B90", bs_prefer);

INCLUDE_ASM("asm/nonmatchings/free_356B90", calc_point);

INCLUDE_ASM("asm/nonmatchings/free_356B90", bs_point);

INCLUDE_ASM("asm/nonmatchings/free_356B90", bs_prefix);

INCLUDE_ASM("asm/nonmatchings/free_356B90", bs_ctd);

s32 ignore_syn(void *arg0);
s32 ignore_syn(void *arg0) {
    u8 temp_v1;
    void *temp_v0;

    temp_v0 = M2C_FIELD(arg0, void **, 4);
    if (temp_v0 != 0) {
        temp_v1 = M2C_FIELD(temp_v0, u8 *, 2);
        if (temp_v1 != 0x28) {
            if (temp_v1 == 0x29) {
                goto block_4;
            }
            goto block_5;
        }
block_4:
        return 1;
    }
block_5:
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/free_356B90", setu_point);

INCLUDE_ASM("asm/nonmatchings/free_356B90", ktu_match);

INCLUDE_ASM("asm/nonmatchings/free_356B90", syn_match);

INCLUDE_ASM("asm/nonmatchings/free_356B90", josi_match);

INCLUDE_ASM("asm/nonmatchings/free_356B90", setu_match);
