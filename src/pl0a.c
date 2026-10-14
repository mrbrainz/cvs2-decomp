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

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_win);

void pl0a_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->unk_1B6;
    pl_char_set(wk, 0, 0);
}

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_win1);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_win2);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_win3);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_appear);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_app_int);

void pl0a_app_mov(PLW *wk) {
    app_move_tbl__84_0038D250[wk->unk_01C[4]]();
}

INCLUDE_ASM("asm/nonmatchings/pl0a", type00_app_001E1C20);

INCLUDE_ASM("asm/nonmatchings/pl0a", ty00_app00_001E1C40);

INCLUDE_ASM("asm/nonmatchings/pl0a", ty00_app01_001E1C60);

INCLUDE_ASM("asm/nonmatchings/pl0a", ty00_app02);

INCLUDE_ASM("asm/nonmatchings/pl0a", ty00_app03);

INCLUDE_ASM("asm/nonmatchings/pl0a", type01_app_001E1DD0);

INCLUDE_ASM("asm/nonmatchings/pl0a", ty01_app00_001E1DF0);

INCLUDE_ASM("asm/nonmatchings/pl0a", ty01_app01_001E1E10);

INCLUDE_ASM("asm/nonmatchings/pl0a", ty01_app02_001E1E50);

INCLUDE_ASM("asm/nonmatchings/pl0a", ty01_app03_001E1ED0);

INCLUDE_ASM("asm/nonmatchings/pl0a", type02_app_001E1F40);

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

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp00);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp000);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp001);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp002);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp02);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp020);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp03);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp030);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp031);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp032);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp033);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp034);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp035);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp05);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp050);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp051);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp052);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp053);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp06);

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

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp07);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp070);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp071);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp072);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp073);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp08);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp080);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp081);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp082);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp083);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp084);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp085);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp086);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp09);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp090);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp091);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp0a);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp0a0);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp0a1);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp0a2);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp0a3);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp0b);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp0b0);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp0b1);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp0b2);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp0b3);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp0b4);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp0b5);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp0b6);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp0b7);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp0b9);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp0c);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp0c0);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp0c1);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp0c2);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp0c3);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp0e);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp0e0);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp0e1);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp0e2);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp0e3);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp0e4);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_sp0e5);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_nage);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_nage_int);

INCLUDE_ASM("asm/nonmatchings/pl0a", pl0a_nage_mov);

INCLUDE_ASM("asm/nonmatchings/pl0a", nage_dead);

INCLUDE_ASM("asm/nonmatchings/pl0a", dead_mv00);

INCLUDE_ASM("asm/nonmatchings/pl0a", nage_death);

INCLUDE_ASM("asm/nonmatchings/pl0a", death_mv00);
