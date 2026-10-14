#include "common.h"
#include "plw.h"
extern void (*pl07_sp0_tbl__339[])();
void pl07_sp0();
void pl07_win2();
void pl07_win0();
void pl07_spa0();
void pl07_sp90();
void pl07_sp80();
void pl07_win3();
s32 efct07_set();
void pl07_init();
void em07_special();

void pl07_init(PLW *wk) {
    efct07_set();
}

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_win);

void pl07_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->unk_1B6;
    pl_char_set(wk, 0, 0);
}

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_win1);

void pl07_win2(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 0, wk->unk_1D9 + 0x2C);
}

void pl07_win3(PLW *wk) {
    score_wait_wait(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_appear);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_appear0);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_appear1);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_atck);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_nml_p00);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_nml_k00);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_sit_p00);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_sit_p01);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_sit_k00);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_jatck_set);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_special_ck);

INCLUDE_ASM("asm/nonmatchings/pl07", cmd_gc07_ck);

INCLUDE_ASM("asm/nonmatchings/pl07", cmd_spr_fb_ck);

INCLUDE_ASM("asm/nonmatchings/pl07", cmd_sh_of_a_ck);

INCLUDE_ASM("asm/nonmatchings/pl07", cmd_grdshape_ck);

INCLUDE_ASM("asm/nonmatchings/pl07", cmd_rollsdr_ck);

INCLUDE_ASM("asm/nonmatchings/pl07", cmd_vroll_ck);

INCLUDE_ASM("asm/nonmatchings/pl07", cmd_roll_ck);

INCLUDE_ASM("asm/nonmatchings/pl07", cmd_bsroll_ck);

INCLUDE_ASM("asm/nonmatchings/pl07", cmd_elcsnd_ck);

INCLUDE_ASM("asm/nonmatchings/pl07", cmd_proboke_ck);

INCLUDE_ASM("asm/nonmatchings/pl07", em07_special_ck);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_special);

void em07_special(PLW *wk) {
    pl07_special(wk);
}

void pl07_sp0(PLW *wk) {
    pl07_sp0_tbl__339[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_sp00);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_sp01);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_sp02);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_sp03);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_sp04);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_sp1);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_sp10);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_sp11);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_sp12);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_sp13);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_sp14);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_sp15);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_sp16);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_sp2);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_sp20);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_sp21);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_sp3);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_sp30);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_sp31);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_sp32);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_sp33);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_sp4);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_sp40);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_sp41);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_sp42);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_sp43);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_sp44);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_sp45);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_sp46);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_sp47);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_sp48);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_sp5);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_sp50);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_sp51);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_sp52);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_sp53);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_sp6);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_sp60);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_sp601);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_sp602);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_sp61);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_sp62);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_sp63);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_sp7);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_sp70);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_sp71);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_sp72);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_sp73);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_sp8);

void pl07_sp80(PLW *wk) {
    wk->step += 1;
    wk->unk_1B7 = 0;
    wk->unk_1AF = 0;
    pl_char_set(wk, 2, 2);
}

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_sp81);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_sp82);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_sp83);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_sp84);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_sp9);

void pl07_sp90(PLW *wk) {
    wk->step += 1;
    wk->unk_1B7 = 0;
    wk->unk_1AF = 0;
    pl_char_set(wk, 2, 4);
}

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_sp91);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_sp92);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_sp93);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_bound_rate);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_bound2_rate);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_spa);

void pl07_spa0(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 2, 0x52);
}

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_nage);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_nage00);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_nage01);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_K_nage0);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_K_nage1);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_K_nage2);

INCLUDE_ASM("asm/nonmatchings/pl07", pl07_K_nage3);
