#include "common.h"
#include "plw.h"
void pl2e_win0();
extern void (*pl2e_appear_tbl__84[])();
void pl2e_appear();
void em2e_special();

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_init);

extern void (*pl2e_win_tbl__42[])();
void pl2e_win();
void pl2e_win(PLW *wk) {
    pl2e_win_tbl__42[wk->step]();
}

void pl2e_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->unk_1B6;
}

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_win1);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_win2);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_win3);

void pl2e_appear(PLW *wk) {
    pl2e_appear_tbl__84[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_appear0);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_appear1);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_appear2);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_cpu_appear3);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_cpu_appear4);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_cpu_appear5);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_atck);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_nml_p00);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_nml_k00);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_sit_p00);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_sit_k00);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_jatck_set);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_special_ck);

INCLUDE_ASM("asm/nonmatchings/pl2e", cmd_ashura_f_ck_0025D860);

INCLUDE_ASM("asm/nonmatchings/pl2e", cmd_ashura_ff_ck_0025D920);

INCLUDE_ASM("asm/nonmatchings/pl2e", cmd_ashura_b_ck_0025D9E0);

INCLUDE_ASM("asm/nonmatchings/pl2e", cmd_ashura_bf_ck_0025DAA0);

INCLUDE_ASM("asm/nonmatchings/pl2e", cmd_gc2e_ck);

INCLUDE_ASM("asm/nonmatchings/pl2e", cmd_syungoku_ck_0025DBE0);

INCLUDE_ASM("asm/nonmatchings/pl2e", cmd_gouki_ck);

INCLUDE_ASM("asm/nonmatchings/pl2e", cmd_kwave_ck_0025DD10);

INCLUDE_ASM("asm/nonmatchings/pl2e", cmd_jheaven_ck_0025DDC0);

INCLUDE_ASM("asm/nonmatchings/pl2e", cmd_gigpress_ck_0025DE60);

INCLUDE_ASM("asm/nonmatchings/pl2e", cmd_jcut_ck_0025DF00);

INCLUDE_ASM("asm/nonmatchings/pl2e", cmd_darkb_ck_0025DF90);

INCLUDE_ASM("asm/nonmatchings/pl2e", cmd_excut_ck);

INCLUDE_ASM("asm/nonmatchings/pl2e", cmd_jdsmash_ck_0025E0C0);

INCLUDE_ASM("asm/nonmatchings/pl2e", cmd_gpress_ck_0025E180);

INCLUDE_ASM("asm/nonmatchings/pl2e", cmd_reppu_ck_0025E210);

INCLUDE_ASM("asm/nonmatchings/pl2e", cmd_provoke_ck_0025E2B0);

INCLUDE_ASM("asm/nonmatchings/pl2e", em2e_special_ck);

void em2e_special(PLW *wk) {
    pl2e_special(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_special);

extern void (*pl2e_sp0_tbl__479[2])();
void pl2e_sp0();
void pl2e_sp0(PLW *wk) {
    pl2e_sp0_tbl__479[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_sp00);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_sp01);

extern void (*pl2e_sp0_tbl__497[])();
void pl2e_sp1();
void pl2e_sp1(PLW *wk) {
    pl2e_sp0_tbl__497[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_sp10);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_sp11);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_sp12);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_sp13);

extern void (*pl2e_sp2_tbl__545[])();
void pl2e_sp2();
void pl2e_sp2(PLW *wk) {
    pl2e_sp2_tbl__545[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_sp20);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_sp21);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_sp22);

extern void (*pl2e_sp3_tbl__566[])();
void pl2e_sp3();
void pl2e_sp3(PLW *wk) {
    pl2e_sp3_tbl__566[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_sp30);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_sp31);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_sp32);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_sp34);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_sp4);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_sp40);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_sp41);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_sp42);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_sp45);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_sp46);

extern void (*pl2e_sp5_tbl__666[])();
void pl2e_sp5();
void pl2e_sp5(PLW *wk) {
    pl2e_sp5_tbl__666[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_sp50);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_sp51);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_sp52);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_sp53);

extern void (*pl2e_sp6_tbl__706[])();
void pl2e_sp6();
void pl2e_sp6(PLW *wk) {
    pl2e_sp6_tbl__706[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_sp60);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_sp61);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_sp62);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_sp7);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_sp70);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_sp71);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_sp72);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_sp73);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_sp74);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_sp77);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_sp78);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_sp79);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_sp7a);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_sp7b);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_sp8);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_sp80);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_sp81);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_sp82);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_sp84);

extern void (*pl2e_sp9_tbl__914[])();
void pl2e_sp9();
void pl2e_sp9(PLW *wk) {
    pl2e_sp9_tbl__914[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_sp90);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_sp91);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_sp92);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_sp93);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_sp94);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_sp95);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_sp97);

extern void (*pl2e_spa_tbl__969[2])();
void pl2e_spa();
void pl2e_spa(PLW *wk) {
    pl2e_spa_tbl__969[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_spa0);

extern void (*pl2e_spb_tbl__978[])();
void pl2e_spb();
void pl2e_spb(PLW *wk) {
    pl2e_spb_tbl__978[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_spb0);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_spb1);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_spb2);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_spc);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_spc0);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_spc1);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_spc2);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_spc3);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_spc3_ok);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_spc3_ng);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_spc4);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_spc5);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_spc7);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_spd);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_spd0);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_spd1);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_spd2);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_spd3);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_spd5);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_spd6);

extern void (*pl2e_spe_tbl__1124[])();
void pl2e_spe();
void pl2e_spe(PLW *wk) {
    pl2e_spe_tbl__1124[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_spe0);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_spe1);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_spe2);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_nage);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_nage0);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_nage1);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_nage2);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_jnage0);

INCLUDE_ASM("asm/nonmatchings/pl2e", pl2e_jnage1);
