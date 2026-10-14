#include "common.h"
#include "plw.h"
extern void (*dm25_work_move_jp__141[])();
void dm25_work_move();
void dm25_work_mov00();
s32 Push_work();
void dm25_work_die();

INCLUDE_ASM("asm/nonmatchings/dm25", Dm25_set);

INCLUDE_ASM("asm/nonmatchings/dm25", dm25_init);

INCLUDE_ASM("asm/nonmatchings/dm25", dm25_wait);

INCLUDE_ASM("asm/nonmatchings/dm25", dm25_move);

INCLUDE_ASM("asm/nonmatchings/dm25", dm25_exit);

INCLUDE_ASM("asm/nonmatchings/dm25", dm25_mes_init);

INCLUDE_ASM("asm/nonmatchings/dm25", dm25_mes_move);

INCLUDE_ASM("asm/nonmatchings/dm25", dm25_work_set);

INCLUDE_ASM("asm/nonmatchings/dm25", dm25_work_ini);

void dm25_work_move(PLW *wk) {
    dm25_work_move_jp__141[wk->unk_01C[4]]();
}

void dm25_work_mov00(PLW *wk) {
    dm25_work_mov(wk);
}

INCLUDE_ASM("asm/nonmatchings/dm25", dm25_work_mov01);

INCLUDE_ASM("asm/nonmatchings/dm25", dm25_work_mov02);

INCLUDE_ASM("asm/nonmatchings/dm25", dm25_work_mov03);

INCLUDE_ASM("asm/nonmatchings/dm25", dm25_work_mov);

void dm25_work_die(PLW *wk) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/dm25", dm25_work_calc);

INCLUDE_ASM("asm/nonmatchings/dm25", dm25_calc_point3);

INCLUDE_ASM("asm/nonmatchings/dm25", dm25_calc_point);
