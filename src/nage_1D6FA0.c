#include "common.h"
#include "plw.h"

void nage_tawara();
void nage_tawara(PLW *wk) {
    if (wk->frm_03 == 1) {
        wk->frm_03 = 0;
        wk->unk_3C0[1] += 1;
        catch_out(wk, 0x4C);
    }
    if (wk->frm_03 == 2) {
        wk->frm_03 = 0;
        wk->dir ^= 1;
        wk->unk_1B6 ^= 1;
    }
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}

INCLUDE_ASM("asm/nonmatchings/nage_1D6FA0", nage_saba);

INCLUDE_ASM("asm/nonmatchings/nage_1D6FA0", nage_saba00);

void nage_saba01();
void nage_saba01(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        pl_tight_sd(temp_s0);
        catch_out(wk, 0x85);
        ef_phit_set(wk, -0x28, 0x58);
    }
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}
