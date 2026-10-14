#include "common.h"
#include "plw.h"
s32 Push_work();
void dm21_work_mov01();

INCLUDE_ASM("asm/nonmatchings/dm21", Dm21_set);

INCLUDE_ASM("asm/nonmatchings/dm21", dm21_init);

INCLUDE_ASM("asm/nonmatchings/dm21", dm21_wait);

INCLUDE_ASM("asm/nonmatchings/dm21", dm21_move);

INCLUDE_ASM("asm/nonmatchings/dm21", dm21_exit);

INCLUDE_ASM("asm/nonmatchings/dm21", dm21_cam_init);

INCLUDE_ASM("asm/nonmatchings/dm21", dm21_cam_move);

INCLUDE_ASM("asm/nonmatchings/dm21", dm21_mes_init);

INCLUDE_ASM("asm/nonmatchings/dm21", dm21_mes_move);

INCLUDE_ASM("asm/nonmatchings/dm21", dm21_work_set);

INCLUDE_ASM("asm/nonmatchings/dm21", dm21_work_ini);

extern void (*dm21_work_move_jp__156[2])();
void dm21_work_move();
void dm21_work_move(PLW *wk) {
    dm21_work_move_jp__156[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/dm21", dm21_work_mov00);

void dm21_work_mov01(PLW *wk) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/dm21", dm21_calc_point3);
