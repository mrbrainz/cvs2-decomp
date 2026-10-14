#include "common.h"
#include "plw.h"
void pl1e_win0();
void pl1e_spc0();
void pl1e_sp24();
#include "m2c.h"
extern void (*nage_ruten_tbl__1018[])();
void nage_ruten();
void pl1e_win3();
void em1e_special();

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_win);

void pl1e_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->unk_1B6;
    pl_char_set(wk, 0, 0);
}

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_win1);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_win2);

void pl1e_win3(PLW *wk) {
    score_wait_wait(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_win4);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_init);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_appear);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_app_int);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_app_mov00);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_app_mov10);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_atck);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_nml_p00);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_nml_k00);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_nml_k02);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_sit_p00);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_sit_p02);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_sit_k00);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_jatck_set);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_special_ck);

INCLUDE_ASM("asm/nonmatchings/pl1e", com_heal);

INCLUDE_ASM("asm/nonmatchings/pl1e", com_iru);

INCLUDE_ASM("asm/nonmatchings/pl1e", com_ererusi);

INCLUDE_ASM("asm/nonmatchings/pl1e", com_amube);

INCLUDE_ASM("asm/nonmatchings/pl1e", com_annu);

INCLUDE_ASM("asm/nonmatchings/pl1e", com_rimuse);

INCLUDE_ASM("asm/nonmatchings/pl1e", com_rera);

INCLUDE_ASM("asm/nonmatchings/pl1e", com_tukamaru);

INCLUDE_ASM("asm/nonmatchings/pl1e", com_kamui);

INCLUDE_ASM("asm/nonmatchings/pl1e", com_eye);

INCLUDE_ASM("asm/nonmatchings/pl1e", cmd_gc1e_ck);

INCLUDE_ASM("asm/nonmatchings/pl1e", com_provoke_0022B620);

INCLUDE_ASM("asm/nonmatchings/pl1e", em1e_special_ck);

void em1e_special(PLW *wk) {
    pl1e_special(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_special);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_sp0);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_sp00);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_sp1);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_sp10);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_sp11);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_sp12);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_sp13);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_sp2);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_sp20);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_sp21);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_sp22);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_sp23);

void pl1e_sp24(PLW *wk) {
    wk->step += 1;
    M2C_FIELD(wk, s16 *, 0x3C2) = 0x28;
    wk->unk_3C2[2] = 1;
}

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_sp25);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_sp3);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_sp30);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_sp31);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_sp4);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_sp40);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_sp41);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_sp42);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_sp43);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_sp44);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_sp5);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_sp50);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_sp51);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_sp6);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_sp60);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_sp61);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_sp62);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_sp63);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_sp64);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_sp65);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_sp66);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_sp7);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_sp70);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_sp71);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_sp72);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_sp8);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_sp80);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_sp81);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_sp82);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_sp9);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_sp90);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_sp91);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_sp92);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_sp93);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_spa);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_spa0);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_spa1);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_spa2);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_rate_move);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_spb);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_spb0);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_spb1);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_spb2);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_spb3);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_spb4);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_spb5);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_spb6);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_spb7);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_spb8);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_spb9);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_spba);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_spc);

void pl1e_spc0(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 2, 0x3D);
}

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_spc1);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_spc2);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_nage);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_nage_int);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_nage_mov);

void nage_ruten(PLW *wk) {
    nage_ruten_tbl__1018[wk->unk_3C2[0xB]]();
}

INCLUDE_ASM("asm/nonmatchings/pl1e", ruten_mv00);

INCLUDE_ASM("asm/nonmatchings/pl1e", ruten_mv01);

INCLUDE_ASM("asm/nonmatchings/pl1e", ruten_mv02);

INCLUDE_ASM("asm/nonmatchings/pl1e", nage_chiten);

INCLUDE_ASM("asm/nonmatchings/pl1e", chiten_mv00);

INCLUDE_ASM("asm/nonmatchings/pl1e", chiten_mv01);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_rate_sub);

INCLUDE_ASM("asm/nonmatchings/pl1e", pl1e_get_dir);
