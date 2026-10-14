#include "common.h"
#include "plw.h"
void pl2d_win0();
extern void (*pl2d_sp00_tbl__534[])();
void pl2d_sp00();
void pl2d_sp0d();
void em2d_special();

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_init);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_win);

void pl2d_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->unk_1B6;
    pl_char_set(wk, 0, 0);
}

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_win1);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_win2);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_win3);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_win4);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_win5);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_appear);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_appear0);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_appear1);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_atck);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_nml_p00);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_nml_p02);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_nml_p03);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_nml_k00);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sit_p00);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sit_k00);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_jatck00);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_jatck01);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_jatck_set);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_special_ck);

INCLUDE_ASM("asm/nonmatchings/pl2d", cmd_gc2d_ck);

INCLUDE_ASM("asm/nonmatchings/pl2d", cmd_kaireki_ck);

INCLUDE_ASM("asm/nonmatchings/pl2d", cmd_syungoku_ck_00259BE0);

INCLUDE_ASM("asm/nonmatchings/pl2d", cmd_sp_zanku_ck_00259C80);

INCLUDE_ASM("asm/nonmatchings/pl2d", cmd_sp_hadou_ck_00259D30);

INCLUDE_ASM("asm/nonmatchings/pl2d", cmd_reppa_ck_00259DE0);

INCLUDE_ASM("asm/nonmatchings/pl2d", cmd_ashura_f_ck_00259E80);

INCLUDE_ASM("asm/nonmatchings/pl2d", cmd_ashura_ff_ck_00259F40);

INCLUDE_ASM("asm/nonmatchings/pl2d", cmd_ashura_b_ck_0025A000);

INCLUDE_ASM("asm/nonmatchings/pl2d", cmd_ashura_bf_ck_0025A0C0);

INCLUDE_ASM("asm/nonmatchings/pl2d", cmd_syoryu_ck_0025A180);

INCLUDE_ASM("asm/nonmatchings/pl2d", cmd_f_hadou_ck_0025A210);

INCLUDE_ASM("asm/nonmatchings/pl2d", cmd_hadou_ck_0025A2B0);

INCLUDE_ASM("asm/nonmatchings/pl2d", cmd_senpu_ck_0025A3A0);

INCLUDE_ASM("asm/nonmatchings/pl2d", cmd_utusemi_u_ck);

INCLUDE_ASM("asm/nonmatchings/pl2d", cmd_utusemi_d_ck);

INCLUDE_ASM("asm/nonmatchings/pl2d", cmd_provoke_ck_0025A5A0);

INCLUDE_ASM("asm/nonmatchings/pl2d", em2d_special_ck);

void em2d_special(PLW *wk) {
    pl2d_special(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_special);

void pl2d_sp00(PLW *wk) {
    pl2d_sp00_tbl__534[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp000);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp001);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp002);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp003);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp01);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp010);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp011);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp02);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp020);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp021);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp022);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp023);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp03);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp030);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp031);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp032);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp033);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp03_e);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp04);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp040);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp041);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp042);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp043);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp4_land_set);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp05);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp050);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp051);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp052);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp053);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp06);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp060);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp061);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp062);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp063);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp07);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp070);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp071);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp072);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp073);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp074);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp075);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp08);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp080);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp081);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp082);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp09);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp090);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp091);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp092);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp093);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp094);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp09_land_set);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp0a);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp0a0);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp0a1);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp0a2);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp0b);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp0b0);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp0b1);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp0b2);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp0b3);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp0b3_ok);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp0b3_ng);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp0b4);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp0b5);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp0b7);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp0c);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp0c0);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp0c1);

void pl2d_sp0d(PLW *wk) {
    pl2d_sp0e(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp0e);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp0e0);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp0e2);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp0e3);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp12);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp120);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp121);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp122);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp123);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp124);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp125);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp126);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_nage);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_nage0);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_nage1);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_nage2);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_suki_sit);
