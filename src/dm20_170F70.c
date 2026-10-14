#include "common.h"
#include "plw.h"
s32 Push_work();
void dm20_01_work_die();

INCLUDE_ASM("asm/nonmatchings/dm20_170F70", CheckDemoCut);

INCLUDE_ASM("asm/nonmatchings/dm20_170F70", Dm20_01_set);

INCLUDE_ASM("asm/nonmatchings/dm20_170F70", dm20_01_init);

INCLUDE_ASM("asm/nonmatchings/dm20_170F70", dm20_01_wait);

INCLUDE_ASM("asm/nonmatchings/dm20_170F70", dm20_01_move);

INCLUDE_ASM("asm/nonmatchings/dm20_170F70", dm20_01_exit);

INCLUDE_ASM("asm/nonmatchings/dm20_170F70", dm20_01_cam_init);

INCLUDE_ASM("asm/nonmatchings/dm20_170F70", dm20_01_cam_move);

INCLUDE_ASM("asm/nonmatchings/dm20_170F70", dm20_01_mes_init);

INCLUDE_ASM("asm/nonmatchings/dm20_170F70", dm20_01_mes_move);

INCLUDE_ASM("asm/nonmatchings/dm20_170F70", dm20_01_work_set);

INCLUDE_ASM("asm/nonmatchings/dm20_170F70", dm20_01_work_move);

extern void (*dm20_01_work_move00_jp__228[2])();
void dm20_01_work_move_00();
void dm20_01_work_move_00(PLW *wk) {
    dm20_01_work_move00_jp__228[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/dm20_170F70", dm20_01_work_move_00_00);

INCLUDE_ASM("asm/nonmatchings/dm20_170F70", dm20_01_work_move_00_01);

extern void (*dm20_01_work_move01_jp__256[2])();
void dm20_01_work_move_01();
void dm20_01_work_move_01(PLW *wk) {
    dm20_01_work_move01_jp__256[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/dm20_170F70", dm20_01_work_move_01_00);

INCLUDE_ASM("asm/nonmatchings/dm20_170F70", dm20_01_work_move_01_01);

extern void (*dm20_01_work_move02_jp__285[2])();
void dm20_01_work_move_02();
void dm20_01_work_move_02(PLW *wk) {
    dm20_01_work_move02_jp__285[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/dm20_170F70", dm20_01_work_move_02_00);

INCLUDE_ASM("asm/nonmatchings/dm20_170F70", dm20_01_work_move_02_01);

INCLUDE_ASM("asm/nonmatchings/dm20_170F70", dm20_01_work_move_03);

INCLUDE_ASM("asm/nonmatchings/dm20_170F70", dm20_01_work_move_04);

INCLUDE_ASM("asm/nonmatchings/dm20_170F70", dm20_01_work_move_05);

INCLUDE_ASM("asm/nonmatchings/dm20_170F70", dm20_01_work_move_06);

void dm20_01_work_die(PLW *wk) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/dm20_170F70", dm20_01_calc_point3);

INCLUDE_ASM("asm/nonmatchings/dm20_170F70", dm20_01_calc_point);
