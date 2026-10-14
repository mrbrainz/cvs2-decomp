#include "common.h"
#include "plw.h"
extern void (*pl00_sp0_tbl__488[])();
void pl00_sp0();
void vs10_appear0();
void vs09_appear0();
void vs01_appear0();
void pl00_win2();
void pl00_win0();
void pl00_sp80();
void pl00_win3();
void pl00_init();
void em00_special();

void pl00_init(PLW *wk) {

}

extern void (*pl00_win_tbl__42[])();
void pl00_win();
void pl00_win(PLW *wk) {
    pl00_win_tbl__42[wk->step]();
}

void pl00_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->unk_1B6;
    pl_char_set(wk, 0, 0);
}

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_win1);

void pl00_win2(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 0, wk->unk_1D9 + 0x2C);
}

void pl00_win3(PLW *wk) {
    score_wait_wait(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_appear);

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_appear0);

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_appear1);

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_appear2);

void vs01_appear0(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 0, 0x51);
}

INCLUDE_ASM("asm/nonmatchings/pl00", vs01_appear1);

void vs09_appear0(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 0, 0x52);
}

INCLUDE_ASM("asm/nonmatchings/pl00", vs09_appear1);

void vs10_appear0(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 0, 0x50);
}

INCLUDE_ASM("asm/nonmatchings/pl00", vs10_appear1);

INCLUDE_ASM("asm/nonmatchings/pl00", vs13_appear0);

INCLUDE_ASM("asm/nonmatchings/pl00", vs13_appear1);

INCLUDE_ASM("asm/nonmatchings/pl00", vs13_appear2);

INCLUDE_ASM("asm/nonmatchings/pl00", vs13_appear3);

INCLUDE_ASM("asm/nonmatchings/pl00", vs13_appear4);

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_atck);

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_nml_p00);

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_nml_p02);

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_nml_p03);

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_nml_k00);

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_nml_k02);

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_nml_k03);

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_sit_p00);

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_sit_k00);

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_jatck_set);

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_special_ck);

INCLUDE_ASM("asm/nonmatchings/pl00", cmd_gc00_ck);

INCLUDE_ASM("asm/nonmatchings/pl00", cmd_sp_senpu_ck);

INCLUDE_ASM("asm/nonmatchings/pl00", cmd_sp_syoryu_ck);

INCLUDE_ASM("asm/nonmatchings/pl00", cmd_sp_hadou_ck);

INCLUDE_ASM("asm/nonmatchings/pl00", cmd_syoryu_ck);

INCLUDE_ASM("asm/nonmatchings/pl00", cmd_fire_hadou_ck);

INCLUDE_ASM("asm/nonmatchings/pl00", cmd_hadou_ck);

INCLUDE_ASM("asm/nonmatchings/pl00", cmd_senpu_ck);

INCLUDE_ASM("asm/nonmatchings/pl00", cmd_provoke_ck);

INCLUDE_ASM("asm/nonmatchings/pl00", em00_special_ck);

void em00_special(PLW *wk) {
    pl00_special(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_special);

void pl00_sp0(PLW *wk) {
    pl00_sp0_tbl__488[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_sp00);

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_sp01);

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_sp02);

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_sp03);

extern void (*pl00_sp1_tbl__519[])();
void pl00_sp1();
void pl00_sp1(PLW *wk) {
    pl00_sp1_tbl__519[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_sp10);

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_sp11);

extern void (*pl00_sp2_tbl__544[])();
void pl00_sp2();
void pl00_sp2(PLW *wk) {
    pl00_sp2_tbl__544[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_sp20);

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_sp21);

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_sp22);

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_sp23);

extern void (*pl00_sp3_tbl__579[])();
void pl00_sp3();
void pl00_sp3(PLW *wk) {
    pl00_sp3_tbl__579[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_sp30);

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_sp31);

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_sp32);

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_sp33);

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_sp3_e);

extern void (*pl00_sp4_tbl__638[])();
void pl00_sp4();
void pl00_sp4(PLW *wk) {
    pl00_sp4_tbl__638[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_sp40);

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_sp41);

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_sp42);

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_sp43);

extern void (*pl00_sp5_tbl__671[])();
void pl00_sp5();
void pl00_sp5(PLW *wk) {
    pl00_sp5_tbl__671[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_sp50);

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_sp51);

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_sp52);

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_sp53);

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_sp54);

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_sp55);

extern void (*pl00_sp6_tbl__717[2])();
void pl00_sp6();
void pl00_sp6(PLW *wk) {
    pl00_sp6_tbl__717[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_sp60);

extern void (*pl00_sp7_tbl__729[])();
void pl00_sp7();
void pl00_sp7(PLW *wk) {
    pl00_sp7_tbl__729[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_sp70);

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_sp71);

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_sp72);

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_sp73);

extern void (*pl00_sp8_tbl__756[2])();
void pl00_sp8();
void pl00_sp8(PLW *wk) {
    pl00_sp8_tbl__756[wk->step]();
}

void pl00_sp80(PLW *wk) {
    wk->step += 1;
    wk->unk_1AF = 0;
    wk->unk_1B7 = 0;
    pl_char_set(wk, 2, 0x1F);
}

extern void (*pl00_spa_tbl__765[])();
void pl00_spa();
void pl00_spa(PLW *wk) {
    pl00_spa_tbl__765[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_spa0);

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_spa1);

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_spa2);

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_spa3);

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_spa4);

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_spa6);

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_spa7);

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_nage);

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_nage0);

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_nage1);

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_nage2);
