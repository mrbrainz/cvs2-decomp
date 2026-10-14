#include "common.h"
#include "plw.h"
extern void (*pl0f_appear_tbl__68[])();
void pl0f_appear();
void pl0f_win0();
void pl0f_sp0d0();
void pl0f_sp080();
void pl0f_win3();
s32 efct0f_set();
void pl0f_init();
void em0f_special();

void pl0f_init(PLW *wk) {
    efct0f_set();
}

extern void (*pl0f_win_tbl__42[])();
void pl0f_win();
void pl0f_win(PLW *wk) {
    pl0f_win_tbl__42[wk->step]();
}

void pl0f_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->unk_1B6;
    pl_char_set(wk, 0, 0);
}

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_win1);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_win2);

void pl0f_win3(PLW *wk) {
    score_wait_wait(wk);
}

void pl0f_appear(PLW *wk) {
    pl0f_appear_tbl__68[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_appear0);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_appear1);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_appear2);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_appear3);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_atck);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_nml_p00);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_nml_p02);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_nml_p03);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_nml_k00);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_nml_k02);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_sit_p00);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_sit_k00);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_jatck00);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_jatck01);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_jatck_set);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_special_ck);

INCLUDE_ASM("asm/nonmatchings/pl0f", cmd_gc0f_ck);

INCLUDE_ASM("asm/nonmatchings/pl0f", com_pleasure);

INCLUDE_ASM("asm/nonmatchings/pl0f", com_sp_syoryu);

INCLUDE_ASM("asm/nonmatchings/pl0f", com_sp_hadou);

INCLUDE_ASM("asm/nonmatchings/pl0f", com_ex_hadou);

INCLUDE_ASM("asm/nonmatchings/pl0f", com_syoryu);

INCLUDE_ASM("asm/nonmatchings/pl0f", com_ashura0);

INCLUDE_ASM("asm/nonmatchings/pl0f", com_ashura0_n);

INCLUDE_ASM("asm/nonmatchings/pl0f", com_ashura1);

INCLUDE_ASM("asm/nonmatchings/pl0f", com_ashura1_n);

INCLUDE_ASM("asm/nonmatchings/pl0f", com_fire_hadou);

INCLUDE_ASM("asm/nonmatchings/pl0f", com_hadou);

INCLUDE_ASM("asm/nonmatchings/pl0f", com_jp_senpu);

INCLUDE_ASM("asm/nonmatchings/pl0f", com_senpu);

INCLUDE_ASM("asm/nonmatchings/pl0f", com_provoke_001F82A0);

INCLUDE_ASM("asm/nonmatchings/pl0f", em0f_special_ck);

void em0f_special(PLW *wk) {
    pl0f_special(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_special);

extern void (*pl0f_sp00_tbl__507[])();
void pl0f_sp00();
void pl0f_sp00(PLW *wk) {
    pl0f_sp00_tbl__507[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_sp000);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_sp001);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_sp002);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_sp003);

extern void (*pl0f_sp01_tbl__538[])();
void pl0f_sp01();
void pl0f_sp01(PLW *wk) {
    pl0f_sp01_tbl__538[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_sp010);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_sp011);

extern void (*pl0f_sp02_tbl__563[])();
void pl0f_sp02();
void pl0f_sp02(PLW *wk) {
    pl0f_sp02_tbl__563[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_sp020);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_sp021);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_sp022);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_sp023);

extern void (*pl0f_sp03_tbl__598[])();
void pl0f_sp03();
void pl0f_sp03(PLW *wk) {
    pl0f_sp03_tbl__598[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_sp030);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_sp031);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_sp032);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_sp033);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_sp03_e);

extern void (*pl0f_sp04_tbl__655[])();
void pl0f_sp04();
void pl0f_sp04(PLW *wk) {
    pl0f_sp04_tbl__655[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_sp040);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_sp041);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_sp042);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_sp043);

extern void (*pl0f_sp05_tbl__688[])();
void pl0f_sp05();
void pl0f_sp05(PLW *wk) {
    pl0f_sp05_tbl__688[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_sp050);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_sp051);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_sp052);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_sp053);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_sp054);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_sp055);

extern void (*pl0f_sp06_tbl__734[2])();
void pl0f_sp06();
void pl0f_sp06(PLW *wk) {
    pl0f_sp06_tbl__734[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_sp060);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_sp061);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_sp07);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_sp070);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_sp071);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_sp072);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_sp073);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_sp073_ok);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_sp073_ng);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_sp074);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_sp075);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_sp077);

extern void (*pl0f_sp08_tbl__828[2])();
void pl0f_sp08();
void pl0f_sp08(PLW *wk) {
    pl0f_sp08_tbl__828[wk->step]();
}

void pl0f_sp080(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 2, 0x30);
}

extern void (*pl0f_sp0a_tbl__837[])();
void pl0f_sp0a();
void pl0f_sp0a(PLW *wk) {
    pl0f_sp0a_tbl__837[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_sp0a0);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_sp0a1);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_sp0a2);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_sp0a3);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_sp0a4);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_sp0a6);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_sp0a7);

extern void (*pl0f_sp0b_tbl__889[])();
void pl0f_sp0b();
void pl0f_sp0b(PLW *wk) {
    pl0f_sp0b_tbl__889[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_sp0b0);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_sp0b1);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_sp0b2);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_sp0b3);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_sp0b4);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_sp0b5);

extern void (*pl0f_sp0c_tbl__947[])();
void pl0f_sp0c();
void pl0f_sp0c(PLW *wk) {
    pl0f_sp0c_tbl__947[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_sp0c0);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_sp0c1);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_sp0c2);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_sp0c3);

extern void (*pl0f_sp0d_tbl__993[2])();
void pl0f_sp0d();
void pl0f_sp0d(PLW *wk) {
    pl0f_sp0d_tbl__993[wk->step]();
}

void pl0f_sp0d0(PLW *wk) {
    wk->step += 1;
    wk->unk_1B7 = 0;
    wk->unk_1AF = 0;
    pl_char_set(wk, 2, 0x1F);
}

extern void (*pl0f_sp0e_tbl__1002[])();
void pl0f_sp0e();
void pl0f_sp0e(PLW *wk) {
    pl0f_sp0e_tbl__1002[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_sp0e0);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_sp0e1);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_sp0e2);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_sp0e3);

extern void (*pl0f_sp0f_tbl__1035[])();
void pl0f_sp0f();
void pl0f_sp0f(PLW *wk) {
    pl0f_sp0f_tbl__1035[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_sp0f0);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_sp0f1);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_sp0f2);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_sp0f3);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_sp0f4);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_sp0f_e);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_nage);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_nage0);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_nage1);

INCLUDE_ASM("asm/nonmatchings/pl0f", pl0f_nage2);
