#include "common.h"
#include "plw.h"
#include "m2c.h"
void st07_0d_move();
void st07_00_move();

extern void (*st07_wk_jmp_tbl__38[])();
void st07_wk_move();
void st07_wk_move(void *arg0) {
    M2C_FIELD(arg0, s8 *, 2) = 1;
    st07_wk_jmp_tbl__38[M2C_FIELD(arg0, s8 *, 0x20)]();
}

void st07_00_move(void) {

}

void st07_01_check_sub();
void st07_01_check_sub(void *arg0, void *arg1) {
    if ((M2C_FIELD(arg1, u8 *, 0x192) != 0) && (M2C_FIELD(arg1, s8 *, 0x157) == 0) && (M2C_FIELD(arg1, u8 *, 0x1E0) != 0)) {
        M2C_FIELD(arg0, s16 *, 0x1E) = 0xA;
    }
}

INCLUDE_ASM("asm/nonmatchings/st07", st07_01_move);

INCLUDE_ASM("asm/nonmatchings/st07", st07_02_move);

extern s8 scroll_work[];
void st07_03_move(void *arg0, s8 arg1);
void st07_03_move(void *arg0, s8 arg1) {
    s8 var_a1;

    var_a1 = arg1;
    if (M2C_FIELD(arg0, s8 *, 0x22) != 0) {
        if ((Sys->unk_03B[0xC6] >= 2) || (var_a1 = scroll_work[0x3d], (var_a1 == 3))) {
            M2C_FIELD(arg0, s8 *, 2) = 0;
            Push_work();
            return;
        }
        goto block_7;
    }
    if ((Sys->unk_03B[0xC6] < 2) && (scroll_work[0x3d] != 3)) {
        M2C_FIELD(arg0, s8 *, 2) = 0;
    }
block_7:
    M2C_FIELD(arg0, s16 *, 0x1C) = (s16) (M2C_FIELD(arg0, s16 *, 0x1C) - 1);
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) ((f32) M2C_FIELD(arg0, s16 *, 0x1C) / 10.0f);
}

INCLUDE_ASM("asm/nonmatchings/st07", st07_04_move);

INCLUDE_ASM("asm/nonmatchings/st07", st07_05_move);

INCLUDE_ASM("asm/nonmatchings/st07", st07_06_move);

INCLUDE_ASM("asm/nonmatchings/st07", st07_07_move);

INCLUDE_ASM("asm/nonmatchings/st07", st07_08_move);

INCLUDE_ASM("asm/nonmatchings/st07", st07_09_move);

INCLUDE_ASM("asm/nonmatchings/st07", st07_0a_move);

INCLUDE_ASM("asm/nonmatchings/st07", st07_0b_move);

void stage_wk_move();
extern u8 model_work[];
extern s8 st07_0c_pull_type_tbl[8];
void st07_0c_pull_sub(s32 arg0, s32 arg1);
void st07_0c_pull_sub(s32 arg0, s32 arg1) {
    s32 temp_a1;
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(arg0, 7, 2));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(), 0x10) = stage_wk_move;
        temp_a1 = arg1 * 2;
        M2C_FIELD(temp_v0, s8 *, 0x23) = (s8) st07_0c_pull_type_tbl[temp_a1];
        M2C_FIELD(temp_v0, s16 *, 0x88) = (s16) M2C_FIELD(temp_v0, s8 *, 0x23);
        M2C_FIELD(temp_v0, u8 **, 0x2C) = model_work;
        M2C_FIELD(temp_v0, s8 *, 0x20) = (s8) st07_0c_pull_type_tbl[1 + temp_a1];
        M2C_FIELD(temp_v0, s16 *, 0x1C) = 0;
        M2C_FIELD(temp_v0, s32 *, 0x28) = 0x1000;
        M2C_FIELD(temp_v0, s32 *, 0xBC) = (s32) (arg0 + 0xC0);
        M2C_FIELD(temp_v0, s32 *, 0x18) = arg0;
    }
}

INCLUDE_ASM("asm/nonmatchings/st07", st07_0c_move);

void st07_0d_move(void) {

}

s16 stg_mdlmove_calc(void *, s32, s32, s32);
extern u8 st07_s044_chr[];
void st07_0e_move(void *arg0);
void st07_0e_move(void *arg0) {
    struct { s8 p[0x1c]; s16 v; } *fa_arg0_1C;
    struct { s8 p[0x88]; s16 v; } *fa_arg0_88;
    s32 temp_v0;
    s32 calc_res;

    fa_arg0_88 = (void *)arg0;
    fa_arg0_1C = (void *)arg0;
    temp_v0 = (s16)(fa_arg0_1C->v + 1);
    fa_arg0_1C->v = temp_v0;
    if (temp_v0 >= 0x80) {
        fa_arg0_1C->v = 0;
    }
    calc_res = (s16)stg_mdlmove_calc(st07_s044_chr, 0x80, fa_arg0_1C->v, 0x10);
    fa_arg0_88->v = calc_res + *(s8 *)((u8 *)arg0 + 0x23);
    *(u8 **)((u8 *)arg0 + 0x2C) = model_work;
}

INCLUDE_ASM("asm/nonmatchings/st07", st07_0f_move);
