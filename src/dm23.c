#include "common.h"
#include "plw.h"
#include "m2c.h"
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

void dm23_exit();
void dm23_exit(PLW *wk) {
    if (screen_fade_ck() == 0) {
        if ((M2C_FIELD(Sys, s8 *, 0x177) != 0) && (M2C_FIELD(Sys, s16 *, 0xA) == 0)) {
            if (M2C_FIELD(Sys, s16 *, 0x10) < 3) {
                M2C_FIELD(Sys, s8 *, 0x181) = 1;
            } else {
                M2C_FIELD(Sys, s8 *, 0x181) = 0;
                sdStreamStopN();
            }
        } else {
            sdStreamStopN();
            M2C_FIELD(Sys, s8 *, 0x181) = 0;
        }
        Sys->unk_000[7] = 0;
        M2C_FIELD(Sys, s16 *, 0x10) = 0;
        M2C_FIELD(Sys, s16 *, 0xE) = 0;
        M2C_FIELD(Sys, s16 *, 0xC) = 0;
        M2C_FIELD(Sys, s16 *, 0x14) = 0;
        M2C_FIELD(Sys, s16 *, 0x12) = 0;
        M2C_FIELD(Sys, s16 *, 0xA) = 0;
        Work_chain_init(5);
        Work_chain_init(3);
    }
}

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
