#include "common.h"
#include "plw.h"
#include "m2c.h"
void nwSetMax_ProgressBar();
extern f32 progress_bar_ptr;
void nwErase_ProgressBar();

INCLUDE_ASM("asm/nonmatchings/tk_327CD0", nwInit_ProgressBar);

extern f32 progress_rate;
void nwAdd_ProgressBar(void);
void nwAdd_ProgressBar(void) {
    if (progress_bar_ptr <= 200.0f) {
        progress_bar_ptr += progress_rate;
        if (!(progress_bar_ptr < 100.0f)) {
            progress_bar_ptr = 100.0f;
        }
    }
}

void nwSetMax_ProgressBar(void) {
    progress_bar_ptr = 100.0f;
}

void nwErase_ProgressBar(void) {
    progress_bar_ptr = 255.0f;
}

INCLUDE_ASM("asm/nonmatchings/tk_327CD0", tk_bar_mv);

void tk_eff_dummy();
void tk_eff_moji();
void nwSetEff_CapcomInfomation(void);
void nwSetEff_CapcomInfomation(void) {
    u8 *p;
    s32 *q;

    tk_bg_set();
    p = (u8 *) tk_eff_set(1, 8, (s32 *) tk_eff_moji);
    p[0x20] = 2;
    q = (s32 *) tk_eff_set(1, 0x18, (s32 *) tk_eff_dummy);
    q[0x34 / 4] = 0x41700000;
    net_time_disp();
}

INCLUDE_ASM("asm/nonmatchings/tk_327CD0", tk_eff_moji);

INCLUDE_ASM("asm/nonmatchings/tk_327CD0", nwSetMenu_SelectHandleName);

INCLUDE_ASM("asm/nonmatchings/tk_327CD0", tk_eff_mv3);

INCLUDE_ASM("asm/nonmatchings/tk_327CD0", tk_eff_mv5);

INCLUDE_ASM("asm/nonmatchings/tk_327CD0", tk_eff_mv4);

INCLUDE_ASM("asm/nonmatchings/tk_327CD0", nwSetMenu_InputHandleName);

INCLUDE_ASM("asm/nonmatchings/tk_327CD0", tk_eff_mv6);

INCLUDE_ASM("asm/nonmatchings/tk_327CD0", tk_rank_mark);

INCLUDE_ASM("asm/nonmatchings/tk_327CD0", tk_rank_mark2);

INCLUDE_ASM("asm/nonmatchings/tk_327CD0", scale_z_move00_00329330);

INCLUDE_ASM("asm/nonmatchings/tk_327CD0", tk_rankup_eff);

INCLUDE_ASM("asm/nonmatchings/tk_327CD0", dm09_00_move);

INCLUDE_ASM("asm/nonmatchings/tk_327CD0", nwSetEff_RankUpDown);
