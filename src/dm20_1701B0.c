#include "common.h"
#include "plw.h"
#include "m2c.h"
s32 Push_work();
void dm20_work_mov01();

void draw_dm20();
s32 CheckDemoCut(M2C_UNK);
extern void (*dm20_main_jmp__38[])();
s32 Dm20_set();
s32 Dm20_set(void) {
    if ((Sys->unk_032 == 0) || (Sys->unk_000[7] == 0)) {
        dm20_main_jmp__38[Sys->unk_000[7]]();
        if (Sys->unk_000[7] == -1) {
            Sys->unk_000[7] = 0;
            return 1;
        }
        if (CheckDemoCut(0) != 0) {
            screen_fade_set(-1, 0x28, 6);
            Sys->unk_000[7] = 3;
        }
        if (M2C_FIELD(Sys, s8 *, 0x177) == 0) {
            Work_move(5);
            Work_move(7);
            Work_move(6);
        }
        goto block_8;
    }
block_8:
    GameTransSet((s32 *) draw_dm20);
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/dm20_1701B0", dm20_init);

M2C_UNK CpSnd_stream_play(M2C_UNK);
M2C_UNK dm20_mes_init();
M2C_UNK dm20_work_set();
M2C_UNK screen_init();
M2C_UNK stage_set_init();
void dm20_wait();
void dm20_wait(void) {
    Sys->unk_000[7] += 1;
    screen_init();
    stage_set_init();
    dm20_mes_init();
    dm20_work_set();
    screen_fade_set(-1, 0x28, 5);
    sdStreamStopN();
    CpSnd_stream_play(0x1E);
}

INCLUDE_ASM("asm/nonmatchings/dm20_1701B0", dm20_move);

void dm20_fwait();
void dm20_fwait(PLW *wk) {
    if (screen_fade_ck() == 0) {
        Sys->unk_000[7] += 1;
    }
}

M2C_UNK sdStreamStopN();
void dm20_exit();
void dm20_exit(PLW *wk) {
    Sys->unk_000[7] = -1;
    M2C_FIELD(Sys, s16 *, 0x14) = 0;
    M2C_FIELD(Sys, s16 *, 0x12) = 0;
    M2C_FIELD(Sys, s16 *, 0x10) = 0;
    M2C_FIELD(Sys, s16 *, 0xC) = 0;
    M2C_FIELD(Sys, s16 *, 0xE) = 0;
    M2C_FIELD(Sys, s8 *, 0x177) = 0;
    sdStreamStopN();
}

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
