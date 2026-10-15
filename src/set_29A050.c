#include "common.h"
#include "plw.h"
#include "m2c.h"

void score_wait_set();
void score_wait_wait();
void score_wait_wait(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        score_wait_set();
    }
    pl_char_move(wk);
}

void score_wait_set(void *arg0) {

    if (M2C_FIELD(Sys, s16 *, 0x11C) == 0) {
        if (M2C_FIELD(arg0, s8 *, 0x548) == 0) {
            Sys->unk_13F[1] = Sys->unk_13F[1] | 1;
        } else {
            Sys->unk_13F[1] = Sys->unk_13F[1] | 2;
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/set_29A050", plt_move);

M2C_UNK plt_sub_reset(PLW *);
extern s32 palette_timer;
extern s8 plt_ctr_work[8];
void plt_init();
void plt_init(void) {
    plt_ctr_work[0] = 0;
    plt_ctr_work[1] = 0;
    plt_ctr_work[2] = 0;
    plt_ctr_work[3] = 0;
    plt_ctr_work[4] = 0;
    plt_ctr_work[5] = 0;
    plt_ctr_work[6] = 0;
    palette_timer = 0;
    plt_ctr_work[7] = 0;
    plt_sub_reset(player_work);
    plt_sub_reset(&player_work[1]);
}

INCLUDE_ASM("asm/nonmatchings/set_29A050", plt_chg_check);

INCLUDE_ASM("asm/nonmatchings/set_29A050", plt_chg);

INCLUDE_ASM("asm/nonmatchings/set_29A050", plt_reset);

INCLUDE_ASM("asm/nonmatchings/set_29A050", plt_sub_reset);

INCLUDE_ASM("asm/nonmatchings/set_29A050", calc_col_00);

INCLUDE_ASM("asm/nonmatchings/set_29A050", calc_col_01);

INCLUDE_ASM("asm/nonmatchings/set_29A050", calc_col_02);

INCLUDE_ASM("asm/nonmatchings/set_29A050", calc_col_03);

INCLUDE_ASM("asm/nonmatchings/set_29A050", nml_col_set);

INCLUDE_ASM("asm/nonmatchings/set_29A050", fade_col_set);

INCLUDE_ASM("asm/nonmatchings/set_29A050", set_col_00);

INCLUDE_ASM("asm/nonmatchings/set_29A050", set_col_01);

INCLUDE_ASM("asm/nonmatchings/set_29A050", set_col_02);

INCLUDE_ASM("asm/nonmatchings/set_29A050", set_col_03);

INCLUDE_ASM("asm/nonmatchings/set_29A050", set_col_04);

INCLUDE_ASM("asm/nonmatchings/set_29A050", set_col_05);

INCLUDE_ASM("asm/nonmatchings/set_29A050", set_col_06);
