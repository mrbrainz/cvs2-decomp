#include "common.h"
#include "plw.h"
extern void (*app_move_tbl__84_0038D250[])();
void pl0a_app_mov();
void pl0a_win0();
s32 efct0a_set();
void pl0a_init();
void em0a_special();

void pl0a_init(PLW *wk) {
    efct0a_set();
}

extern void (*pl0a_win_tbl__42[])();
void pl0a_win();
void pl0a_win(PLW *wk) {
    pl0a_win_tbl__42[wk->step]();
}

void pl0a_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->unk_1B6;
    pl_char_set(wk, 0, 0);
}

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_win1);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_win2);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_win3);

extern void (*pl0a_appear_tbl__66[2])();
void pl0a_appear();
void pl0a_appear(PLW *wk) {
    pl0a_appear_tbl__66[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_app_int);

void pl0a_app_mov(PLW *wk) {
    app_move_tbl__84_0038D250[wk->unk_01C[4]]();
}

extern void (*type00_app_tbl__89[])();
void type00_app_001E1C20();
void type00_app_001E1C20(PLW *wk) {
    type00_app_tbl__89[(u8) wk->unk_3C2[7]]();
}

INCLUDE_ASM("asm/nonmatchings/pl0a", ty00_app00_001E1C40);

INCLUDE_ASM("asm/nonmatchings/pl0a", ty00_app01_001E1C60);

INCLUDE_ASM("asm/nonmatchings/pl0a", ty00_app02);

INCLUDE_ASM("asm/nonmatchings/pl0a", ty00_app03);

extern void (*type01_app_tbl__125[])();
void type01_app_001E1DD0();
void type01_app_001E1DD0(PLW *wk) {
    type01_app_tbl__125[(u8) wk->unk_3C2[7]]();
}

INCLUDE_ASM("asm/nonmatchings/pl0a", ty01_app00_001E1DF0);

INCLUDE_ASM("asm/nonmatchings/pl0a", ty01_app01_001E1E10);

INCLUDE_ASM("asm/nonmatchings/pl0a", ty01_app02_001E1E50);

INCLUDE_ASM("asm/nonmatchings/pl0a", ty01_app03_001E1ED0);

extern void (*type02_app_tbl__153[])();
void type02_app_001E1F40();
void type02_app_001E1F40(PLW *wk) {
    type02_app_tbl__153[(u8) wk->unk_3C2[7]]();
}

INCLUDE_ASM("asm/nonmatchings/pl0a", ty02_app00_001E1F60);

INCLUDE_ASM("asm/nonmatchings/pl0a", ty02_app01_001E2020);

INCLUDE_ASM("asm/nonmatchings/pl0a", ty02_app02_001E2090);

INCLUDE_ASM("asm/nonmatchings/pl0a", ty02_app03_001E20E0);

INCLUDE_ASM("asm/nonmatchings/pl0a", ty02_app04_001E2130);

INCLUDE_ASM("asm/nonmatchings/pl0a", ty02_app05_001E21E0);

INCLUDE_ASM("asm/nonmatchings/pl0a", ty02_app06);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_atck);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_nml_p00);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_nml_k00);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sit_p00);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sit_k00);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sit_k02);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sit_k03);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_jatck00);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_jatck01);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_jatck_set);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_special_ck);

INCLUDE_ASM("asm/nonmatchings/pl0a", cmd_gc0a_ck);

INCLUDE_ASM("asm/nonmatchings/pl0a", cmd_warp_LL_ck);

INCLUDE_ASM("asm/nonmatchings/pl0a", cmd_warp_CL_ck);

INCLUDE_ASM("asm/nonmatchings/pl0a", cmd_warp_CR_ck);

INCLUDE_ASM("asm/nonmatchings/pl0a", cmd_warp_RR_ck);

INCLUDE_ASM("asm/nonmatchings/pl0a", cmd_night);

INCLUDE_ASM("asm/nonmatchings/pl0a", cmd_psyco);

INCLUDE_ASM("asm/nonmatchings/pl0a", cmd_psy_hand);

INCLUDE_ASM("asm/nonmatchings/pl0a", cmd_crush);

INCLUDE_ASM("asm/nonmatchings/pl0a", cmd_devil);

INCLUDE_ASM("asm/nonmatchings/pl0a", cmd_press);

INCLUDE_ASM("asm/nonmatchings/pl0a", cmd_wnee);

INCLUDE_ASM("asm/nonmatchings/pl0a", cmd_provoke);

INCLUDE_ASM("asm/nonmatchings/pl0a", em0a_special_ck);

void em0a_special(PLW *wk) {
    pl0a_special(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_special);

extern void (*pl0a_sp00_tbl__542[])();
void pl0a_sp00();
void pl0a_sp00(PLW *wk) {
    pl0a_sp00_tbl__542[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp000);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp001);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp002);

extern void (*pl0a_sp02_tbl__581[2])();
void pl0a_sp02();
void pl0a_sp02(PLW *wk) {
    pl0a_sp02_tbl__581[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp020);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp03);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp030);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp031);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp032);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp033);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp034);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp035);

extern void (*pl0a_sp05_tbl__657[])();
void pl0a_sp05();
void pl0a_sp05(PLW *wk) {
    pl0a_sp05_tbl__657[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp050);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp051);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp052);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp053);

extern void (*pl0a_sp06_tbl__695[])();
void pl0a_sp06();
void pl0a_sp06(PLW *wk) {
    pl0a_sp06_tbl__695[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp060);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp061);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp062);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp063);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp064);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp065);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp066);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp067);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp068);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp069);

extern void (*pl0a_sp07_tbl__776[])();
void pl0a_sp07();
void pl0a_sp07(PLW *wk) {
    pl0a_sp07_tbl__776[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp070);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp071);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp072);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp073);

extern void (*pl0a_sp08_tbl__849[])();
void pl0a_sp08();
void pl0a_sp08(PLW *wk) {
    pl0a_sp08_tbl__849[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp080);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp081);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp082);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp083);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp084);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp085);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp086);

extern void (*pl0a_sp09_tbl__946[])();
void pl0a_sp09();
void pl0a_sp09(PLW *wk) {
    pl0a_sp09_tbl__946[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp090);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp091);

extern void (*pl0a_sp0a_tbl__961[])();
void pl0a_sp0a();
void pl0a_sp0a(PLW *wk) {
    pl0a_sp0a_tbl__961[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp0a0);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp0a1);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp0a2);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp0a3);

extern void (*pl0a_sp0b_tbl__1008[])();
void pl0a_sp0b();
void pl0a_sp0b(PLW *wk) {
    pl0a_sp0b_tbl__1008[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp0b0);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp0b1);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp0b2);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp0b3);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp0b4);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp0b5);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp0b6);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp0b7);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp0b9);

extern void (*pl0a_sp0c_tbl__1090[])();
void pl0a_sp0c();
void pl0a_sp0c(PLW *wk) {
    pl0a_sp0c_tbl__1090[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp0c0);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp0c1);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp0c2);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp0c3);

extern void (*pl0a_sp0e_tbl__1137[])();
void pl0a_sp0e();
void pl0a_sp0e(PLW *wk) {
    pl0a_sp0e_tbl__1137[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp0e0);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp0e1);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp0e2);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp0e3);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp0e4);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp0e5);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_nage);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_nage_int);

extern void (*pl0a_nage_mov_tbl__1201[2])();
void pl0a_nage_mov();
void pl0a_nage_mov(PLW *wk) {
    pl0a_nage_mov_tbl__1201[wk->unk_01C[4]]();
}

extern void (*nage_dead_tbl__1206[2])();
void nage_dead();
void nage_dead(PLW *wk) {
    nage_dead_tbl__1206[(u8) wk->unk_3C2[7]]();
}

INCLUDE_ASM("asm/nonmatchings/pl0a", dead_mv00);

extern void (*nage_death_tbl__1219[2])();
void nage_death();
void nage_death(PLW *wk) {
    nage_death_tbl__1219[(u8) wk->unk_3C2[7]]();
}

INCLUDE_ASM("asm/nonmatchings/pl0a", death_mv00);
