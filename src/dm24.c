#include "common.h"
#include "plw.h"
void dm24_work_mov00();
s32 Push_work();
void dm24_work_die();

INCLUDE_ASM("asm/nonmatchings/dm24", Dm24_set);

INCLUDE_ASM("asm/nonmatchings/dm24", dm24_init);

INCLUDE_ASM("asm/nonmatchings/dm24", dm24_wait);

INCLUDE_ASM("asm/nonmatchings/dm24", dm24_move);

INCLUDE_ASM("asm/nonmatchings/dm24", dm24_exit);

INCLUDE_ASM("asm/nonmatchings/dm24", dm24_mes_init);

INCLUDE_ASM("asm/nonmatchings/dm24", dm24_mes_move);

INCLUDE_ASM("asm/nonmatchings/dm24", dm24_work_set);

INCLUDE_ASM("asm/nonmatchings/dm24", dm24_work_ini);

extern void (*dm24_work_move_jp__140[])();
void dm24_work_move();
void dm24_work_move(PLW *wk) {
    dm24_work_mov(wk);
    dm24_work_move_jp__140[wk->unk_01C[4]](wk);
}

void dm24_work_mov00(PLW *wk) {
    dm24_work_calc(wk);
}

INCLUDE_ASM("asm/nonmatchings/dm24", dm24_work_mov01);

INCLUDE_ASM("asm/nonmatchings/dm24", dm24_work_mov02);

INCLUDE_ASM("asm/nonmatchings/dm24", dm24_work_mov03);

INCLUDE_ASM("asm/nonmatchings/dm24", dm24_work_mov04);

INCLUDE_ASM("asm/nonmatchings/dm24", dm24_work_mov05);

INCLUDE_ASM("asm/nonmatchings/dm24", dm24_work_mov06);

INCLUDE_ASM("asm/nonmatchings/dm24", dm24_work_mov);

void dm24_work_die(PLW *wk) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/dm24", dm24_work_calc);

INCLUDE_ASM("asm/nonmatchings/dm24", dm24_calc_point3);

INCLUDE_ASM("asm/nonmatchings/dm24", dm24_calc_argb);

INCLUDE_ASM("asm/nonmatchings/dm24", dm24_calc_point);
