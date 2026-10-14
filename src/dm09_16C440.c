#include "common.h"
#include "plw.h"
extern void (*dm09_00_move_jp__38[])();
void dm09_00_move_0016C440();

void dm09_00_move_0016C440(PLW *wk) {
    dm09_00_move_jp__38[wk->unk_01C[4]]();
}

INCLUDE_ASM("asm/nonmatchings/dm09_16C440", dm09_00_0000);

extern void (*dm09_00_0001_jp__64[2])();
void dm09_00_0001();
void dm09_00_0001(PLW *wk) {
    dm09_00_0001_jp__64[(u8) wk->unk_01C[5]]();
}

INCLUDE_ASM("asm/nonmatchings/dm09_16C440", dm09_00_100);

INCLUDE_ASM("asm/nonmatchings/dm09_16C440", dm09_00_0002);

INCLUDE_ASM("asm/nonmatchings/dm09_16C440", dm09_00_0003);

INCLUDE_ASM("asm/nonmatchings/dm09_16C440", dm09_00_0004);

INCLUDE_ASM("asm/nonmatchings/dm09_16C440", dm09_00_0005);

INCLUDE_ASM("asm/nonmatchings/dm09_16C440", dm09_00_0008);

INCLUDE_ASM("asm/nonmatchings/dm09_16C440", dm09_00_0011);

INCLUDE_ASM("asm/nonmatchings/dm09_16C440", dm09_00_0012);

INCLUDE_ASM("asm/nonmatchings/dm09_16C440", dm09_00_0013);

INCLUDE_ASM("asm/nonmatchings/dm09_16C440", dm09_dist_calc);

INCLUDE_ASM("asm/nonmatchings/dm09_16C440", dm09_sp_calc_us);

INCLUDE_ASM("asm/nonmatchings/dm09_16C440", dm09_sp_calc_ss);

INCLUDE_ASM("asm/nonmatchings/dm09_16C440", dm09_sp_calc_as);

INCLUDE_ASM("asm/nonmatchings/dm09_16C440", dm09_pos_add);

INCLUDE_ASM("asm/nonmatchings/dm09_16C440", dm09_round_set);

INCLUDE_ASM("asm/nonmatchings/dm09_16C440", round_common_set);

void round_etc_set();
void round_etc_set(void *arg0, s32 arg1) {
    round_etc_set_sub(arg0, (arg1 & 0xFF) + 0xA);
    if (arg1 == 0) {
        round_etc_set_sub(arg0, Sys->unk_03B[0xC6] + 1);
    }
}

INCLUDE_ASM("asm/nonmatchings/dm09_16C440", round_etc_set_sub);

INCLUDE_ASM("asm/nonmatchings/dm09_16C440", dm09_fight_set);

INCLUDE_ASM("asm/nonmatchings/dm09_16C440", fight_common_set);

INCLUDE_ASM("asm/nonmatchings/dm09_16C440", dm09_result_set);

INCLUDE_ASM("asm/nonmatchings/dm09_16C440", judgement_etc_set_sub);

INCLUDE_ASM("asm/nonmatchings/dm09_16C440", dm09_ko_cube_set);

INCLUDE_ASM("asm/nonmatchings/dm09_16C440", dm09_ko_etc_set);

INCLUDE_ASM("asm/nonmatchings/dm09_16C440", dm09_dko_etc_set);

INCLUDE_ASM("asm/nonmatchings/dm09_16C440", dm09_dt_cube_set);

INCLUDE_ASM("asm/nonmatchings/dm09_16C440", dt_etc_set);

INCLUDE_ASM("asm/nonmatchings/dm09_16C440", dt_etc_set_sub);
