#include "common.h"
#include "plw.h"
s32 Push_work();
void dm22_work_mov01();

INCLUDE_ASM("asm/nonmatchings/dm22", Dm22_set);

INCLUDE_ASM("asm/nonmatchings/dm22", dm22_init);

INCLUDE_ASM("asm/nonmatchings/dm22", dm22_wait);

INCLUDE_ASM("asm/nonmatchings/dm22", dm22_move);

INCLUDE_ASM("asm/nonmatchings/dm22", dm22_exit);

INCLUDE_ASM("asm/nonmatchings/dm22", dm22_cam_init);

INCLUDE_ASM("asm/nonmatchings/dm22", dm22_cam_move);

INCLUDE_ASM("asm/nonmatchings/dm22", dm22_mes_init);

INCLUDE_ASM("asm/nonmatchings/dm22", dm22_mes_move);

INCLUDE_ASM("asm/nonmatchings/dm22", dm22_work_set);

INCLUDE_ASM("asm/nonmatchings/dm22", dm22_work_ini);

extern void (*dm22_work_move_jp__179[2])();
void dm22_work_move();
void dm22_work_move(PLW *wk) {
    dm22_work_move_jp__179[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/dm22", dm22_work_mov00);

void dm22_work_mov01(PLW *wk) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/dm22", dm22_work_mov);

INCLUDE_ASM("asm/nonmatchings/dm22", dm22_work_flash);

INCLUDE_ASM("asm/nonmatchings/dm22", dm22_calc_point3);

INCLUDE_ASM("asm/nonmatchings/dm22", dm22_calc_point);

INCLUDE_ASM("asm/nonmatchings/dm22", st08_01_set);

INCLUDE_ASM("asm/nonmatchings/dm22", st08_01_move);
