#include "common.h"
#include "plw.h"
extern void (*app_move_tbl__87[])();
void pl16_app_mov();
void pl16_win0();
void pl16_sp90();
void pl16_sp80();
void pl16_win3();
s32 efct16_set();
void pl16_init();
void em16_special();

void pl16_init(PLW *wk) {
    efct16_set();
}

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_win);

void pl16_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->unk_1B6;
    pl_char_set(wk, 0, 0);
}

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_win1);

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_win2);

void pl16_win3(PLW *wk) {
    score_wait_wait(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_appear);

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_app_int);

void pl16_app_mov(PLW *wk) {
    app_move_tbl__87[wk->unk_01C[4]]();
}

INCLUDE_ASM("asm/nonmatchings/pl16", type00_app_0020DE30);

INCLUDE_ASM("asm/nonmatchings/pl16", ty00_app00_0020DE50);

INCLUDE_ASM("asm/nonmatchings/pl16", ty00_app01_0020DE70);

INCLUDE_ASM("asm/nonmatchings/pl16", ty00_app02_0020DEF0);

INCLUDE_ASM("asm/nonmatchings/pl16", type01_app_0020DF70);

INCLUDE_ASM("asm/nonmatchings/pl16", ty01_app00_0020DF90);

INCLUDE_ASM("asm/nonmatchings/pl16", ty01_app01_0020DFB0);

INCLUDE_ASM("asm/nonmatchings/pl16", ty01_app02_0020E000);

INCLUDE_ASM("asm/nonmatchings/pl16", ty01_app03_0020E110);

INCLUDE_ASM("asm/nonmatchings/pl16", type02_app_0020E170);

INCLUDE_ASM("asm/nonmatchings/pl16", ty02_app00_0020E190);

INCLUDE_ASM("asm/nonmatchings/pl16", type03_app_0020E1E0);

INCLUDE_ASM("asm/nonmatchings/pl16", ty03_app00);

INCLUDE_ASM("asm/nonmatchings/pl16", ty03_app01);

INCLUDE_ASM("asm/nonmatchings/pl16", type04_app_0020E250);

INCLUDE_ASM("asm/nonmatchings/pl16", ty04_app00);

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_atck);

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_nml_p00);

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_nml_p02);

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_nml_p03);

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_nml_k00);

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_nml_k02);

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_sit_p00);

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_sit_k00);

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_jatck_set);

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_special_ck);

INCLUDE_ASM("asm/nonmatchings/pl16", cmd_gc16_ck);

INCLUDE_ASM("asm/nonmatchings/pl16", com_raising);

INCLUDE_ASM("asm/nonmatchings/pl16", com_dead);

INCLUDE_ASM("asm/nonmatchings/pl16", com_dead_sw);

INCLUDE_ASM("asm/nonmatchings/pl16", lk_sp_ck);

INCLUDE_ASM("asm/nonmatchings/pl16", hp_sp_ck);

INCLUDE_ASM("asm/nonmatchings/pl16", com_atemi);

INCLUDE_ASM("asm/nonmatchings/pl16", com_reppuu);

INCLUDE_ASM("asm/nonmatchings/pl16", com_sippuu);

INCLUDE_ASM("asm/nonmatchings/pl16", com_jyaei);

INCLUDE_ASM("asm/nonmatchings/pl16", com_provoke_0020EFE0);

INCLUDE_ASM("asm/nonmatchings/pl16", em16_special_ck);

void em16_special(PLW *wk) {
    pl16_special(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_special);

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_sp0);

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_sp00);

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_sp01);

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_sp1);

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_sp10);

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_sp11);

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_sp13);

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_sp14);

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_sp15);

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_sp16);

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_atemi_set);

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_sp2);

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_sp20);

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_sp21);

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_sp22);

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_sp3);

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_sp30);

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_sp31);

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_sp32);

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_sp33);

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_sp34);

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_sp4);

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_sp40);

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_sp41);

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_sp42);

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_sp43);

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_sp5);

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_sp50);

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_sp51);

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_sp6);

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_sp60);

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_sp61);

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_sp7);

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_sp70);

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_sp71);

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_sp72);

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_sp73);

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_sp74);

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_sp75);

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_sp8);

void pl16_sp80(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 2, 0x28);
}

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_sp81);

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_sp9);

void pl16_sp90(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 2, 0x2B);
}

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_nage);

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_nage_int);

INCLUDE_ASM("asm/nonmatchings/pl16", pl16_nage_mov);

INCLUDE_ASM("asm/nonmatchings/pl16", nage_sinku);

INCLUDE_ASM("asm/nonmatchings/pl16", nage_tataki);
