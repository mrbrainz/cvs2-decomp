#include "common.h"
#include "plw.h"
void nwSetMax_ProgressBar();
extern s32 progress_bar_ptr;
void nwErase_ProgressBar();

INCLUDE_ASM("asm/nonmatchings/tk_327CD0", nwInit_ProgressBar);

INCLUDE_ASM("asm/nonmatchings/tk_327CD0", nwAdd_ProgressBar);

void nwSetMax_ProgressBar(void) {
    progress_bar_ptr = 0x42C80000;
}

void nwErase_ProgressBar(void) {
    progress_bar_ptr = 0x437F0000;
}

INCLUDE_ASM("asm/nonmatchings/tk_327CD0", tk_bar_mv);

INCLUDE_ASM("asm/nonmatchings/tk_327CD0", nwSetEff_CapcomInfomation);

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
