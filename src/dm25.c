#include "common.h"
#include "plw.h"
#include "m2c.h"
extern void (*dm25_work_move_jp__141[])();
void dm25_work_move();
void dm25_work_mov00();
s32 Push_work();
void dm25_work_die();

void draw_dm23();
s32 CheckDemoCut(M2C_UNK);
extern void (*dm25_main_jmp__38[])();
s32 Dm25_set();
s32 Dm25_set(void) {
    dm25_main_jmp__38[Sys->unk_000[7]]();
    if (Sys->unk_000[7] == 0) {
        return 1;
    }
    if (CheckDemoCut(1) != 0) {
        Sys->unk_000[7] = 3;
    }
    if (M2C_FIELD(Sys, s8 *, 0x177) == 0) {
        Work_move(5);
        Work_move(6);
    }
    GameTransSet((s32 *) draw_dm23);
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/dm25", dm25_init);

INCLUDE_ASM("asm/nonmatchings/dm25", dm25_wait);

INCLUDE_ASM("asm/nonmatchings/dm25", dm25_move);

M2C_UNK CpSnd_sl_vo_Req(M2C_UNK, M2C_UNK, M2C_UNK);
void dm25_exit();
void dm25_exit(PLW *wk) {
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
        CpSnd_sl_vo_Req(6, 8, 0);
        if (M2C_FIELD(Sys, s8 *, 0x181) == 0) {
            sdStreamStopN();
        }
        M2C_FIELD(Sys, s8 *, 0x177) = 0;
        Work_chain_init(5);
    }
}

INCLUDE_ASM("asm/nonmatchings/dm25", dm25_mes_init);

INCLUDE_ASM("asm/nonmatchings/dm25", dm25_mes_move);

INCLUDE_ASM("asm/nonmatchings/dm25", dm25_work_set);

INCLUDE_ASM("asm/nonmatchings/dm25", dm25_work_ini);

void dm25_work_move(PLW *wk) {
    dm25_work_move_jp__141[wk->unk_020[0]]();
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
