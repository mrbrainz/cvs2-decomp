#include "common.h"
#include "plw.h"
extern void (*pl12_sp0_tbl__426[])();
void pl12_sp0();
void vs29_appear0();
void vs17_appear0_00202370();
void vs16_appear0_002022E0();
void pl12_win0();
void pl12_appear0();
s32 pl_atck_move();
void pl12_sit_p02();
s32 efct12_set();
void pl12_init();
void em12_special();

void pl12_init(PLW *wk) {
    efct12_set();
}

extern void (*pl12_win_tbl__42[])();
void pl12_win();
void pl12_win(PLW *wk) {
    pl12_win_tbl__42[wk->step]();
}

void pl12_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->unk_1B6;
    pl_char_set(wk, 0, 0);
}

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_win1);

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_win2);

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_win3);

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_appear);

void pl12_appear0(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 0, 0x24);
}

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_appear1);

INCLUDE_ASM("asm/nonmatchings/pl12", vs01_appear0_00202200);

INCLUDE_ASM("asm/nonmatchings/pl12", vs01_appear1_00202250);

void vs16_appear0_002022E0(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 0, 0x50);
}

INCLUDE_ASM("asm/nonmatchings/pl12", vs16_appear1_00202300);

void vs17_appear0_00202370(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 0, 0x52);
}

INCLUDE_ASM("asm/nonmatchings/pl12", vs17_appear1_00202390);

INCLUDE_ASM("asm/nonmatchings/pl12", vs17_appear2);

INCLUDE_ASM("asm/nonmatchings/pl12", vs17_appear3);

void vs29_appear0(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 0, 0x55);
}

INCLUDE_ASM("asm/nonmatchings/pl12", vs29_appear1);

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_atck);

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_nml_p00);

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_nml_p02);

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_nml_k00);

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_sit_p00);

void pl12_sit_p02(PLW *wk) {
    wk->unk_1B7 = 0;
    pl_atck_move();
}

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_sit_k00);

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_jatck_set);

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_special_ck);

INCLUDE_ASM("asm/nonmatchings/pl12", cmd_gc12_ck);

INCLUDE_ASM("asm/nonmatchings/pl12", cmd_rtackle_ck);

INCLUDE_ASM("asm/nonmatchings/pl12", cmd_powerg_ck);

INCLUDE_ASM("asm/nonmatchings/pl12", cmd_bwolf_ck);

INCLUDE_ASM("asm/nonmatchings/pl12", cmd_pdunk_ck);

INCLUDE_ASM("asm/nonmatchings/pl12", cmd_pwave_ck);

INCLUDE_ASM("asm/nonmatchings/pl12", cmd_barn_ck);

INCLUDE_ASM("asm/nonmatchings/pl12", cmd_cshoot_ck);

INCLUDE_ASM("asm/nonmatchings/pl12", cmd_provoke_ck_00203080);

INCLUDE_ASM("asm/nonmatchings/pl12", em12_special_ck);

void em12_special(PLW *wk) {
    pl12_special(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_special);

void pl12_sp0(PLW *wk) {
    pl12_sp0_tbl__426[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_sp00);

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_sp01);

extern void (*pl12_sp1_tbl__441[])();
void pl12_sp1();
void pl12_sp1(PLW *wk) {
    pl12_sp1_tbl__441[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_sp10);

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_sp11);

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_sp12);

extern void (*pl12_sp2_tbl__466[])();
void pl12_sp2();
void pl12_sp2(PLW *wk) {
    pl12_sp2_tbl__466[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_sp20);

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_sp21);

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_sp22);

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_sp23);

extern void (*pl12_sp3_tbl__509[])();
void pl12_sp3();
void pl12_sp3(PLW *wk) {
    pl12_sp3_tbl__509[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_sp30);

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_sp31);

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_sp32);

extern void (*pl12_sp4_tbl__534[2])();
void pl12_sp4();
void pl12_sp4(PLW *wk) {
    pl12_sp4_tbl__534[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_sp40);

extern void (*pl12_sp5_tbl__543[])();
void pl12_sp5();
void pl12_sp5(PLW *wk) {
    pl12_sp5_tbl__543[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_sp50);

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_sp51);

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_sp52);

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_sp53);

extern void (*pl12_sp6_tbl__575[])();
void pl12_sp6();
void pl12_sp6(PLW *wk) {
    pl12_sp6_tbl__575[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_sp60);

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_sp61);

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_sp62);

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_sp63);

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_sp64);

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_sp66);

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_sp67);

extern void (*pl12_sp7_tbl__631[])();
void pl12_sp7();
void pl12_sp7(PLW *wk) {
    pl12_sp7_tbl__631[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_sp70);

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_sp71);

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_sp72);

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_sp73);

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_sp74);

extern void (*pl12_sp8_tbl__670[])();
void pl12_sp8();
void pl12_sp8(PLW *wk) {
    pl12_sp8_tbl__670[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_sp80);

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_sp81);

extern void (*pl12_sp9_tbl__688[])();
void pl12_sp9();
void pl12_sp9(PLW *wk) {
    pl12_sp9_tbl__688[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_sp90);

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_sp91);

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_sp92);

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_sp93);

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_nage);

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_nage0);

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_nage1);

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_nage2);

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_jnage0);

INCLUDE_ASM("asm/nonmatchings/pl12", pl12_jnage1);
