#include "common.h"
#include "plw.h"
extern void (*pl0b_sp0_tbl__511[])();
void pl0b_sp0();
void pl0b_nage10();
void pl0b_appear20();
void pl0b_appear10();
void win_move();
void pl0b_win2();
s32 efct0b_set();
void pl0b_init();
void em0b_special();

void pl0b_init(PLW *wk) {
    efct0b_set();
}

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_win);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_win0);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_win1);

void pl0b_win2(PLW *wk) {
    wk->step += 1;
}

void win_move(PLW *wk) {
    score_wait_wait(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_win3);

INCLUDE_ASM("asm/nonmatchings/pl0b", win_0000);

INCLUDE_ASM("asm/nonmatchings/pl0b", win_1000);

INCLUDE_ASM("asm/nonmatchings/pl0b", win_2000);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_appear);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_appear0);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_appear1);

void pl0b_appear10(PLW *wk) {
    wk->step += 1;
    wk->unk_3C2[6] = 0x2A;
    pl_char_set(wk, 0, 0);
}

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_appear11);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_appear12);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_appear13);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_appear14);

void pl0b_appear20(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 0, 0);
}

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_appear21);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_appear22);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_appear23);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_atck);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_nml_p00);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_nml_k00);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_nml_k01);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_sit_p00);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_sit_k00);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_jatck_set);

INCLUDE_ASM("asm/nonmatchings/pl0b", em0b_special_ck);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_special_ck);

INCLUDE_ASM("asm/nonmatchings/pl0b", cmd_gc0b_ck);

INCLUDE_ASM("asm/nonmatchings/pl0b", com_sp_hadou_ck);

INCLUDE_ASM("asm/nonmatchings/pl0b", com_sp_midare_ck);

INCLUDE_ASM("asm/nonmatchings/pl0b", com_sp_senpu_ck);

INCLUDE_ASM("asm/nonmatchings/pl0b", com_syouryu_ck);

INCLUDE_ASM("asm/nonmatchings/pl0b", com_otosi_ck);

INCLUDE_ASM("asm/nonmatchings/pl0b", com_hadou_ck2);

INCLUDE_ASM("asm/nonmatchings/pl0b", com_senpu_ck);

INCLUDE_ASM("asm/nonmatchings/pl0b", com_senpu_ck2);

INCLUDE_ASM("asm/nonmatchings/pl0b", com_jsenpu_ck);

INCLUDE_ASM("asm/nonmatchings/pl0b", com_ouka_ck);

INCLUDE_ASM("asm/nonmatchings/pl0b", com_provoke_001E7480);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_special);

void em0b_special(PLW *wk) {
    pl0b_special(wk);
}

void pl0b_sp0(PLW *wk) {
    pl0b_sp0_tbl__511[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_sp00);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_sp01);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_sp02);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_sp1);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_sp10);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_sp11);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_sp12);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_sp13);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_sp2);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_sp20);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_sp21);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_sp22);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_sp23);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_sp3);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_sp30);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_sp4);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_sp40);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_sp41);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_sp5);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_sp50);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_sp51);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_sp52);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_sp53);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_sp6);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_sp60);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_sp61);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_sp62);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_sp63);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_sp64);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_sp65);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_sp7);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_sp70);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_sp71);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_sp72);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_sp73);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_sp74);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_sp8);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_sp80);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_sp81);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_sp82);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_sp9);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_sp90);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_sp91);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_sp92);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_spa);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_spa0);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_spa1);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_spa2);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_spa3);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_spb);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_spb0);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_spb1);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_spb2);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_spc);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_spc0);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_spc1);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_spc2);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_spc3);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_spd);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_spd0);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_spd1);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_spd2);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_spd3);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_spe);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_spe0);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_spe1);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_spe2);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_spe3);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_spe4);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_spe5);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_spe6);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_spe7);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_spe8);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_spe9);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_spea);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_spe_land_set);

INCLUDE_ASM("asm/nonmatchings/pl0b", pshl_vs_atck_ck);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_nage);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_nage00);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_nage01);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_nage02);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_nage03);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_nage04);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_nage05);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_nage06);

void pl0b_nage10(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 2, 6);
}

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_nage11);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_nage12);

INCLUDE_ASM("asm/nonmatchings/pl0b", pl0b_nage13);
