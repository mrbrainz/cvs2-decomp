#include "common.h"
#include "plw.h"
extern void (*nage_pdrive_tbl__995[])();
void nage_pdrive();

INCLUDE_ASM("asm/nonmatchings/nage_1D1150", nage_jman);

void nage_pdrive(PLW *wk) {
    nage_pdrive_tbl__995[(u8) wk->unk_3C5[0]]();
}

INCLUDE_ASM("asm/nonmatchings/nage_1D1150", nage_pdrive00);

INCLUDE_ASM("asm/nonmatchings/nage_1D1150", nage_pdrive01);

INCLUDE_ASM("asm/nonmatchings/nage_1D1150", nage_pdrive02);

INCLUDE_ASM("asm/nonmatchings/nage_1D1150", nage_pdrive03);

extern void (*nage_kami_tbl__1024[2])();
void nage_kami();
void nage_kami(PLW *wk) {
    nage_kami_tbl__1024[(u8) wk->unk_3C5[0]]();
}

INCLUDE_ASM("asm/nonmatchings/nage_1D1150", nage_kami00);

void nage_kami01();
void nage_kami01(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        catch_out(wk, 0x75);
        CpSnd_cm_vo_Req(wk, 0x14);
        ef_phit_set(wk, -0x44, 0x59);
    }
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
        temp_s0->unk_140 = 1;
    }
}
