#include "common.h"
#include "plw.h"
extern void (*pl1b_sp0_tbl__478[])();
void pl1b_sp0();
void pl1b_win0();
void pl1b_sp90();
void pl1b_win3();
void em1b_special();

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_init);

extern void (*pl1b_win_tbl__47[])();
void pl1b_win();
void pl1b_win(PLW *wk) {
    pl1b_win_tbl__47[wk->step]();
}

void pl1b_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->unk_1B6;
    pl_char_set(wk, 0, 0);
}

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_win1);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_win2);

void pl1b_win3(PLW *wk) {
    score_wait_wait(wk);
}

extern void (*pl1b_appear_tbl__87[2])();
void pl1b_appear();
void pl1b_appear(PLW *wk) {
    pl1b_appear_tbl__87[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_appear0);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_appear1);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_atck);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_nml_p00);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_nml_k00);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_nml_k02);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_nml_k03);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_sit_p00);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_sit_k00);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_jatck00);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_jatck01);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_jatck02);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_jatck_set);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_special_ck);

INCLUDE_ASM("asm/nonmatchings/pl1b", cmd_gc1b_ck);

INCLUDE_ASM("asm/nonmatchings/pl1b", com_sp_denei_ck);

INCLUDE_ASM("asm/nonmatchings/pl1b", com_sp_raikou1_ck);

INCLUDE_ASM("asm/nonmatchings/pl1b", com_sp_raijin2_ck);

INCLUDE_ASM("asm/nonmatchings/pl1b", com_sp_raijin1_ck);

INCLUDE_ASM("asm/nonmatchings/pl1b", com_sp_koma_ck);

INCLUDE_ASM("asm/nonmatchings/pl1b", com_sp_iaigeri_ck);

INCLUDE_ASM("asm/nonmatchings/pl1b", com_3dan_ck);

INCLUDE_ASM("asm/nonmatchings/pl1b", com_sp_inazuma_ck);

INCLUDE_ASM("asm/nonmatchings/pl1b", com_sp_core_ck);

INCLUDE_ASM("asm/nonmatchings/pl1b", com_sp_elect_ck);

INCLUDE_ASM("asm/nonmatchings/pl1b", com_sp_provoke_ck_00221690);

INCLUDE_ASM("asm/nonmatchings/pl1b", em1b_special_ck);

void em1b_special(PLW *wk) {
    pl1b_special(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_special);

void pl1b_sp0(PLW *wk) {
    pl1b_sp0_tbl__478[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_sp00);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_sp01);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_sp02);

extern void (*pl1b_sp1_tbl__499[])();
void pl1b_sp1();
void pl1b_sp1(PLW *wk) {
    pl1b_sp1_tbl__499[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_sp10);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_sp11);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_sp12);

extern void (*pl1b_sp2_tbl__520[])();
void pl1b_sp2();
void pl1b_sp2(PLW *wk) {
    pl1b_sp2_tbl__520[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_sp20);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_sp21);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_sp22);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_sp23);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_sp24);

extern void (*pl1b_sp3_tbl__564[])();
void pl1b_sp3();
void pl1b_sp3(PLW *wk) {
    pl1b_sp3_tbl__564[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_sp30);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_sp31);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_sp32);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_sp33);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_sp34);

extern void (*pl1b_sp4_tbl__597[])();
void pl1b_sp4();
void pl1b_sp4(PLW *wk) {
    pl1b_sp4_tbl__597[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_sp40);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_sp41);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_sp42);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_sp43);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_sp44);

extern void (*pl1b_sp5_tbl__630[2])();
void pl1b_sp5();
void pl1b_sp5(PLW *wk) {
    pl1b_sp5_tbl__630[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_sp50);

extern void (*pl1b_sp6_tbl__642[])();
void pl1b_sp6();
void pl1b_sp6(PLW *wk) {
    pl1b_sp6_tbl__642[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_sp60);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_sp61);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_sp62);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_sp7);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_sp70);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_sp71);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_sp72);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_sp73);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_sp74);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_sp75);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_sp76);

extern void (*pl1b_sp8_tbl__742[])();
void pl1b_sp8();
void pl1b_sp8(PLW *wk) {
    pl1b_sp8_tbl__742[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_sp80);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_sp81);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_sp82);

extern void (*pl1b_sp9_tbl__767[])();
void pl1b_sp9();
void pl1b_sp9(PLW *wk) {
    pl1b_sp9_tbl__767[wk->step]();
}

void pl1b_sp90(PLW *wk) {
    wk->step = 1;
    wk->unk_1AF = 0;
    pl_char_set(wk, 2, wk->unk_142 + 0x24);
}

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_sp91);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_sp92);

extern void (*pl1b_spa_tbl__798[])();
void pl1b_spa();
void pl1b_spa(PLW *wk) {
    pl1b_spa_tbl__798[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_spa0);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_spa1);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_spa2);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_spa3);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_spa4);

extern void (*pl1b_spb_tbl__850[])();
void pl1b_spb();
void pl1b_spb(PLW *wk) {
    pl1b_spb_tbl__850[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_spb0);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_spb1);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_spb2);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_nage);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_nage0);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_nage2);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_nage3);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_nage4);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_nage5);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_nage6);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_jnage0);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_jnage1);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_jnage2);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_jnage3);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_jnage4);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_jnage5);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_jnage6);
