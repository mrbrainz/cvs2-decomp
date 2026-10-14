#include "common.h"
#include "plw.h"
extern void (*dm23_work_move_jp__230[])();
void dm23_work_move();
void dm23_work_mov04();
void dm23_work_mov01();
void dm23_work_mov00();
s32 Push_work();
void dm23_work_die();

INCLUDE_ASM("asm/nonmatchings/dm23", Dm23_set);

INCLUDE_ASM("asm/nonmatchings/dm23", dm23_init);

INCLUDE_ASM("asm/nonmatchings/dm23", dm23_wait);

INCLUDE_ASM("asm/nonmatchings/dm23", dm23_move);

INCLUDE_ASM("asm/nonmatchings/dm23", dm23_exit);

INCLUDE_ASM("asm/nonmatchings/dm23", dm23_cam_init);

INCLUDE_ASM("asm/nonmatchings/dm23", dm23_cam_move);

INCLUDE_ASM("asm/nonmatchings/dm23", dm23_cam_shake_mov);

INCLUDE_ASM("asm/nonmatchings/dm23", dm23_mes_init);

INCLUDE_ASM("asm/nonmatchings/dm23", dm23_mes_move);

INCLUDE_ASM("asm/nonmatchings/dm23", dm23_work_set);

INCLUDE_ASM("asm/nonmatchings/dm23", dm23_work_ini);

void dm23_work_move(PLW *wk) {
    dm23_work_move_jp__230[wk->unk_01C[4]]();
}

void dm23_work_mov00(PLW *wk) {
    dm23_work_mov(wk);
}

void dm23_work_mov01(PLW *wk) {
    dm23_work_mov(wk);
}

INCLUDE_ASM("asm/nonmatchings/dm23", dm23_work_mov02);

INCLUDE_ASM("asm/nonmatchings/dm23", dm23_work_mov03);

void dm23_work_mov04(PLW *wk) {
    dm23_work_mov(wk);
}

INCLUDE_ASM("asm/nonmatchings/dm23", dm23_work_mov);

void dm23_work_die(PLW *wk) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/dm23", dm23_work_calc);

INCLUDE_ASM("asm/nonmatchings/dm23", dm23_calc_point3);

INCLUDE_ASM("asm/nonmatchings/dm23", dm23_calc_fade);

INCLUDE_ASM("asm/nonmatchings/dm23", dm23_calc_point);
