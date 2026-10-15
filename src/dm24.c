#include "common.h"
#include "plw.h"
#include "m2c.h"
void dm24_work_mov00();
s32 Push_work();
void dm24_work_die();

void draw_dm23();
s32 CheckDemoCut(M2C_UNK);
extern void (*dm24_main_jmp__38[])();
s32 Dm24_set();
s32 Dm24_set(void) {
    dm24_main_jmp__38[Sys->unk_000[7]]();
    if (Sys->unk_000[7] == 0) {
        return 1;
    }
    if (CheckDemoCut(1) != 0) {
        Sys->unk_000[7] = 3;
    }
    if (M2C_FIELD(Sys, s8 *, 0x177) == 0) {
        Work_move(5);
    }
    GameTransSet((s32 *) draw_dm23);
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/dm24", dm24_init);

INCLUDE_ASM("asm/nonmatchings/dm24", dm24_wait);

INCLUDE_ASM("asm/nonmatchings/dm24", dm24_move);

M2C_UNK CpSnd_sl_vo_Req(M2C_UNK, M2C_UNK, M2C_UNK);
void dm24_exit();
void dm24_exit(PLW *wk) {
    if (screen_fade_ck() == 0) {
        Sys->unk_000[7] = 0;
        M2C_FIELD(Sys, s16 *, 0xE) = 0;
        M2C_FIELD(Sys, s16 *, 0x10) = 0;
        M2C_FIELD(Sys, s16 *, 0x12) = 0;
        M2C_FIELD(Sys, s16 *, 0x14) = 0;
        M2C_FIELD(Sys, s8 *, 0x181) = 0;
        if (M2C_FIELD(Sys, s16 *, 0xC) != 0) {
            M2C_FIELD(Sys, s8 *, 0x181) = 1;
        }
        CpSnd_sl_vo_Req(3, 8, 0);
        if (M2C_FIELD(Sys, s8 *, 0x181) == 0) {
            sdStreamStopN();
        }
        M2C_FIELD(Sys, s8 *, 0x177) = 0;
        Work_chain_init(5);
    }
}

INCLUDE_ASM("asm/nonmatchings/dm24", dm24_mes_init);

INCLUDE_ASM("asm/nonmatchings/dm24", dm24_mes_move);

INCLUDE_ASM("asm/nonmatchings/dm24", dm24_work_set);

INCLUDE_ASM("asm/nonmatchings/dm24", dm24_work_ini);

extern void (*dm24_work_move_jp__140[])();
void dm24_work_move();
void dm24_work_move(PLW *wk) {
    dm24_work_mov(wk);
    dm24_work_move_jp__140[wk->unk_020[0]](wk);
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
