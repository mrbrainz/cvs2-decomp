#include "common.h"
#include "plw.h"
extern void (*pl10_sp0_tbl__462[])();
void pl10_sp0();
void pl10_win0();
void pl10_win3();
void pl10_sp63();
s32 efct10_set();
void pl10_init();
void em10_special();

void pl10_init(PLW *wk) {
    efct10_set();
}

extern void (*pl10_win_tbl__42[])();
void pl10_win();
void pl10_win(PLW *wk) {
    pl10_win_tbl__42[wk->step]();
}

void pl10_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->unk_1B6;
    pl_char_set(wk, 0, 0);
}

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_win1);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_win2);

void pl10_win3(PLW *wk) {
    score_wait_wait(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_appear);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_appear0);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_appear1);

INCLUDE_ASM("asm/nonmatchings/pl10", vs00_appear0_001FA960);

INCLUDE_ASM("asm/nonmatchings/pl10", vs00_appear1_001FA9B0);

INCLUDE_ASM("asm/nonmatchings/pl10", vs00_appear2_001FAA20);

INCLUDE_ASM("asm/nonmatchings/pl10", vs00_appear3_001FAA80);

INCLUDE_ASM("asm/nonmatchings/pl10", vs11_appear0);

INCLUDE_ASM("asm/nonmatchings/pl10", vs11_appear1);

INCLUDE_ASM("asm/nonmatchings/pl10", vs11_appear2);

INCLUDE_ASM("asm/nonmatchings/pl10", vs11_appear3);

INCLUDE_ASM("asm/nonmatchings/pl10", vs11_appear4);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_atck);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_nml_p00);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_nml_k00);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_sit_p00);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_sit_k00);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_jatck00);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_jatck_set);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_special_ck);

INCLUDE_ASM("asm/nonmatchings/pl10", cmd_gc10_ck);

INCLUDE_ASM("asm/nonmatchings/pl10", em10_special_ck);

INCLUDE_ASM("asm/nonmatchings/pl10", cmd_orochi_ck);

INCLUDE_ASM("asm/nonmatchings/pl10", cmd_musiki_ck);

INCLUDE_ASM("asm/nonmatchings/pl10", cmd_kototuki_ck);

INCLUDE_ASM("asm/nonmatchings/pl10", cmd_oni_ck);

INCLUDE_ASM("asm/nonmatchings/pl10", cmd_red_ck);

INCLUDE_ASM("asm/nonmatchings/pl10", cmd_oboro_ck);

INCLUDE_ASM("asm/nonmatchings/pl10", cmd_kai_ck);

INCLUDE_ASM("asm/nonmatchings/pl10", cmd_aratuika_ck);

INCLUDE_ASM("asm/nonmatchings/pl10", cmd_dokutuika_ck);

INCLUDE_ASM("asm/nonmatchings/pl10", cmd_aragemi_ck);

INCLUDE_ASM("asm/nonmatchings/pl10", cmd_provoke_ck_001FBAF0);

void em10_special(PLW *wk) {
    pl10_special(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_special);

void pl10_sp0(PLW *wk) {
    pl10_sp0_tbl__462[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_sp00);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_sp01);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_sp02);

extern void (*pl10_sp1_tbl__487[])();
void pl10_sp1();
void pl10_sp1(PLW *wk) {
    pl10_sp1_tbl__487[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_sp10);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_sp11);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_sp12);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_sp13);

extern void (*pl10_sp2_tbl__528[])();
void pl10_sp2();
void pl10_sp2(PLW *wk) {
    pl10_sp2_tbl__528[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_sp20);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_sp21);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_sp22);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_sp23);

extern void (*pl10_sp3_tbl__561[])();
void pl10_sp3();
void pl10_sp3(PLW *wk) {
    pl10_sp3_tbl__561[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_sp30);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_sp31);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_sp32);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_sp33);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_sp34);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_sp35);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_sp36);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_sp4);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_sp40);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_sp41);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_sp42);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_sp44);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_sp45);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_sp46);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_sp47);

extern void (*pl10_sp5_tbl__735[])();
void pl10_sp5();
void pl10_sp5(PLW *wk) {
    pl10_sp5_tbl__735[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_sp50);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_sp51);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_sp52);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_sp53);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_sp54);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_sp55);

extern void (*pl10_sp6_tbl__793[])();
void pl10_sp6();
void pl10_sp6(PLW *wk) {
    pl10_sp6_tbl__793[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_sp60);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_sp61);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_sp62);

void pl10_sp63(PLW *wk) {
    wk->step += 1;
    pl10_sp64(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_sp64);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_sp65);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_sp66);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_sp67);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_sp68);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_sp69);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_sp6a);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_sp6c);

extern void (*pl10_sp7_tbl__906[])();
void pl10_sp7();
void pl10_sp7(PLW *wk) {
    pl10_sp7_tbl__906[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_sp70);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_sp71);

extern void (*pl10_sp8_tbl__921[])();
void pl10_sp8();
void pl10_sp8(PLW *wk) {
    pl10_sp8_tbl__921[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_sp80);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_sp81);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_sp82);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_sp83);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_sp84);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_sp85);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_sp86);

extern void (*pl10_sp9_tbl__997[])();
void pl10_sp9();
void pl10_sp9(PLW *wk) {
    pl10_sp9_tbl__997[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl10", sp90_tuika_ck);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_sp90);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_sp91);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_sp92);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_sp93);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_sp94);

extern void (*pl10_spa_tbl__1062[])();
void pl10_spa();
void pl10_spa(PLW *wk) {
    pl10_spa_tbl__1062[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_spa0);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_spa1);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_spa2);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_spa3);

extern void (*pl10_spb_tbl__1099[])();
void pl10_spb();
void pl10_spb(PLW *wk) {
    pl10_spb_tbl__1099[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_spb0);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_spb1);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_spb2);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_spb3);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_spb4);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_spb5);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_nage);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_nage0);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_nage1);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_nage2);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_jnage0);

INCLUDE_ASM("asm/nonmatchings/pl10", pl10_jnage1);
