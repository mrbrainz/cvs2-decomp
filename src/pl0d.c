#include "common.h"
#include "plw.h"
extern void (*pl0d_sp00_tbl__499[])();
void pl0d_sp00();
void pl0d_win0();
void pl0d_sp120();
void pl0d_sp060();
void em0d_special();

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_init);

extern void (*pl0d_win_tbl__42[])();
void pl0d_win();
void pl0d_win(PLW *wk) {
    pl0d_win_tbl__42[wk->step]();
}

void pl0d_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->unk_1B6;
    pl_char_set(wk, 0, 0);
}

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_win1);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_win2);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_win3);

extern void (*pl0d_appear_tbl__68[2])();
void pl0d_appear();
void pl0d_appear(PLW *wk) {
    pl0d_appear_tbl__68[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_appear0);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_appear1);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_atck);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_nml_p00);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_nml_p02);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_nml_k00);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sit_p00);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sit_k00);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_jatck00);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_jatck01);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_jatck_set);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_special_ck);

INCLUDE_ASM("asm/nonmatchings/pl0d", cmd_gc0d_ck);

INCLUDE_ASM("asm/nonmatchings/pl0d", cmd_syungoku_ck);

INCLUDE_ASM("asm/nonmatchings/pl0d", cmd_sp_zanku_ck);

INCLUDE_ASM("asm/nonmatchings/pl0d", cmd_sp_hadou_ck_001EECB0);

INCLUDE_ASM("asm/nonmatchings/pl0d", cmd_reppa_ck_001EED60);

INCLUDE_ASM("asm/nonmatchings/pl0d", cmd_ashura_f_ck);

INCLUDE_ASM("asm/nonmatchings/pl0d", cmd_ashura_ff_ck);

INCLUDE_ASM("asm/nonmatchings/pl0d", cmd_ashura_b_ck);

INCLUDE_ASM("asm/nonmatchings/pl0d", cmd_ashura_bf_ck);

INCLUDE_ASM("asm/nonmatchings/pl0d", cmd_syoryu_ck_001EF100);

INCLUDE_ASM("asm/nonmatchings/pl0d", cmd_hyakki_ck);

INCLUDE_ASM("asm/nonmatchings/pl0d", cmd_f_hadou_ck);

INCLUDE_ASM("asm/nonmatchings/pl0d", cmd_hadou_ck_001EF2C0);

INCLUDE_ASM("asm/nonmatchings/pl0d", cmd_senpu_ck_001EF3B0);

INCLUDE_ASM("asm/nonmatchings/pl0d", cmd_tensin_ck);

INCLUDE_ASM("asm/nonmatchings/pl0d", cmd_provoke_ck_001EF520);

INCLUDE_ASM("asm/nonmatchings/pl0d", em0d_special_ck);

void em0d_special(PLW *wk) {
    pl0d_special(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_special);

void pl0d_sp00(PLW *wk) {
    pl0d_sp00_tbl__499[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp000);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp001);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp002);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp003);

extern void (*pl0d_sp01_tbl__530[])();
void pl0d_sp01();
void pl0d_sp01(PLW *wk) {
    pl0d_sp01_tbl__530[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp010);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp011);

extern void (*pl0d_sp02_tbl__545[])();
void pl0d_sp02();
void pl0d_sp02(PLW *wk) {
    pl0d_sp02_tbl__545[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp020);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp021);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp022);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp023);

extern void (*pl0d_sp03_tbl__580[])();
void pl0d_sp03();
void pl0d_sp03(PLW *wk) {
    pl0d_sp03_tbl__580[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp030);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp031);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp032);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp033);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp03_e);

extern void (*pl0d_sp04_tbl__636[])();
void pl0d_sp04();
void pl0d_sp04(PLW *wk) {
    pl0d_sp04_tbl__636[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp040);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp041);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp042);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp043);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp4_land_set);

extern void (*pl0d_sp05_tbl__675[])();
void pl0d_sp05();
void pl0d_sp05(PLW *wk) {
    pl0d_sp05_tbl__675[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp050);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp051);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp052);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp053);

extern void (*pl0d_sp06_tbl__706[2])();
void pl0d_sp06();
void pl0d_sp06(PLW *wk) {
    pl0d_sp06_tbl__706[wk->step]();
}

void pl0d_sp060(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 2, 0x44);
}

extern void (*pl0d_sp07_tbl__715[])();
void pl0d_sp07();
void pl0d_sp07(PLW *wk) {
    pl0d_sp07_tbl__715[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp070);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp071);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp072);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp073);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp074);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp075);

extern void (*pl0d_sp08_tbl__773[])();
void pl0d_sp08();
void pl0d_sp08(PLW *wk) {
    pl0d_sp08_tbl__773[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp080);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp081);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp082);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp083);

extern void (*pl0d_sp09_tbl__819[])();
void pl0d_sp09();
void pl0d_sp09(PLW *wk) {
    pl0d_sp09_tbl__819[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp090);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp091);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp092);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp093);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp094);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp09_land_set);

extern void (*pl0d_sp0a_tbl__874[])();
void pl0d_sp0a();
void pl0d_sp0a(PLW *wk) {
    pl0d_sp0a_tbl__874[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp0a0);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp0a1);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp0a2);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp0b);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp0b0);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp0b1);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp0b2);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp0b3);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp0b3_ok);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp0b3_ng);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp0b4);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp0b5);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp0b7);

extern void (*pl0d_sp0c_tbl__971[2])();
void pl0d_sp0c();
void pl0d_sp0c(PLW *wk) {
    pl0d_sp0c_tbl__971[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp0c0);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp0c1);

extern void (*pl0d_sp0d_tbl__989[2])();
void pl0d_sp0d();
void pl0d_sp0d(PLW *wk) {
    pl0d_sp0d_tbl__989[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp0d0);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp0d1);

extern void (*pl0d_sp0e_tbl__1010[])();
void pl0d_sp0e();
void pl0d_sp0e(PLW *wk) {
    pl0d_sp0e_tbl__1010[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp0e0);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp0e1);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp0e2);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp0e3);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp0e_p_check);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp0e_k_check);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp0e4);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp0e6);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp0e7);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp0e9);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp0ec);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp0ed);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp0ee);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp0ef);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_sp0e11);

extern void (*pl0d_sp12_tbl__1149[2])();
void pl0d_sp12();
void pl0d_sp12(PLW *wk) {
    pl0d_sp12_tbl__1149[wk->step]();
}

void pl0d_sp120(PLW *wk) {
    wk->step += 1;
    wk->unk_1AF = 0;
    wk->unk_1B7 = 0;
    pl_char_set(wk, 2, 0x45);
}

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_nage);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_nage0);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_nage1);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_nage2);

INCLUDE_ASM("asm/nonmatchings/pl0d", pl0d_suki_sit);
