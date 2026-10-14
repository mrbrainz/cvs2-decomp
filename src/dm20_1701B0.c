#include "common.h"
#include "plw.h"
s32 Push_work();
void dm20_work_mov01();

INCLUDE_ASM("asm/nonmatchings/dm20_1701B0", Dm20_set);

INCLUDE_ASM("asm/nonmatchings/dm20_1701B0", dm20_init);

INCLUDE_ASM("asm/nonmatchings/dm20_1701B0", dm20_wait);

INCLUDE_ASM("asm/nonmatchings/dm20_1701B0", dm20_move);

INCLUDE_ASM("asm/nonmatchings/dm20_1701B0", dm20_fwait);

INCLUDE_ASM("asm/nonmatchings/dm20_1701B0", dm20_exit);

INCLUDE_ASM("asm/nonmatchings/dm20_1701B0", dm20_cam_init);

INCLUDE_ASM("asm/nonmatchings/dm20_1701B0", dm20_cam_move);

INCLUDE_ASM("asm/nonmatchings/dm20_1701B0", dm20_mes_init);

INCLUDE_ASM("asm/nonmatchings/dm20_1701B0", dm20_mes_move);

INCLUDE_ASM("asm/nonmatchings/dm20_1701B0", dm20_work_set);

INCLUDE_ASM("asm/nonmatchings/dm20_1701B0", dm20_work_ini);

extern void (*dm20_work_move_jp__176[2])();
void dm20_work_move();
void dm20_work_move(PLW *wk) {
    dm20_work_move_jp__176[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/dm20_1701B0", dm20_work_mov00);

void dm20_work_mov01(PLW *wk) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/dm20_1701B0", dm20_work_mov);

INCLUDE_ASM("asm/nonmatchings/dm20_1701B0", dm20_calc_point3);
