#include "common.h"
#include "plw.h"
void pl2d_win0();
extern void (*pl2d_sp00_tbl__534[])();
void pl2d_sp00();
void pl2d_sp0d();
void em2d_special();

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_init);

extern void (*pl2d_win_tbl__44[])();
void pl2d_win();
void pl2d_win(PLW *wk) {
    pl2d_win_tbl__44[wk->step]();
}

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

extern void (*pl2d_appear_tbl__82[2])();
void pl2d_appear();
void pl2d_appear(PLW *wk) {
    pl2d_appear_tbl__82[wk->step]();
}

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

extern void (*pl2d_sp01_tbl__565[])();
void pl2d_sp01();
void pl2d_sp01(PLW *wk) {
    pl2d_sp01_tbl__565[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp010);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp011);

extern void (*pl2d_sp02_tbl__580[])();
void pl2d_sp02();
void pl2d_sp02(PLW *wk) {
    pl2d_sp02_tbl__580[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp020);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp021);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp022);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp023);

extern void (*pl2d_sp03_tbl__615[])();
void pl2d_sp03();
void pl2d_sp03(PLW *wk) {
    pl2d_sp03_tbl__615[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp030);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp031);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp032);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp033);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp03_e);

extern void (*pl2d_sp04_tbl__671[])();
void pl2d_sp04();
void pl2d_sp04(PLW *wk) {
    pl2d_sp04_tbl__671[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp040);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp041);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp042);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp043);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp4_land_set);

extern void (*pl2d_sp05_tbl__712[])();
void pl2d_sp05();
void pl2d_sp05(PLW *wk) {
    pl2d_sp05_tbl__712[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp050);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp051);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp052);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp053);

extern void (*pl2d_sp06_tbl__743[])();
void pl2d_sp06();
void pl2d_sp06(PLW *wk) {
    pl2d_sp06_tbl__743[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp060);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp061);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp062);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp063);

extern void (*pl2d_sp07_tbl__770[])();
void pl2d_sp07();
void pl2d_sp07(PLW *wk) {
    pl2d_sp07_tbl__770[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp070);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp071);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp072);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp073);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp074);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp075);

extern void (*pl2d_sp08_tbl__828[])();
void pl2d_sp08();
void pl2d_sp08(PLW *wk) {
    pl2d_sp08_tbl__828[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp080);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp081);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp082);

extern void (*pl2d_sp09_tbl__867[])();
void pl2d_sp09();
void pl2d_sp09(PLW *wk) {
    pl2d_sp09_tbl__867[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp090);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp091);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp092);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp093);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp094);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp09_land_set);

extern void (*pl2d_sp0a_tbl__922[])();
void pl2d_sp0a();
void pl2d_sp0a(PLW *wk) {
    pl2d_sp0a_tbl__922[wk->step]();
}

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

extern void (*pl2d_sp0c_tbl__1023[2])();
void pl2d_sp0c();
void pl2d_sp0c(PLW *wk) {
    pl2d_sp0c_tbl__1023[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp0c0);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp0c1);

void pl2d_sp0d(PLW *wk) {
    pl2d_sp0e(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp0e);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp0e0);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp0e2);

INCLUDE_ASM("asm/nonmatchings/pl2d", pl2d_sp0e3);

extern void (*pl2d_sp12_tbl__1075[])();
void pl2d_sp12();
void pl2d_sp12(PLW *wk) {
    pl2d_sp12_tbl__1075[wk->step]();
}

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
