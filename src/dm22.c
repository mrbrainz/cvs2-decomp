#include "common.h"
#include "plw.h"
#include "m2c.h"
s32 Push_work();
void dm22_work_mov01();

INCLUDE_ASM("asm/nonmatchings/dm22", Dm22_set);

INCLUDE_ASM("asm/nonmatchings/dm22", dm22_init);

M2C_UNK CpSnd_sl_vo_Req(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK dm22_work_set(s16);
M2C_UNK st08_01_set();
void dm22_wait();
void dm22_wait(void) {
    if (LoadBusyCheck() == 0) {
        Sys->unk_000[7] += 1;
        dm22_work_set(M2C_FIELD(Sys, s16 *, 0x12));
        st08_01_set();
        screen_fade_set(-1, 0x14, 0);
        sdStreamStopN();
        CpSnd_stream_play(0x1F);
        M2C_FIELD(Sys, s16 *, 0xA) = 1;
        CpSnd_sl_vo_Req(2, 8, 0);
        CpSnd_sl_vo_Req(8, 8, 0);
    }
}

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
