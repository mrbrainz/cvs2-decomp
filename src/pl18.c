#include "common.h"
#include "plw.h"
extern void (*pl18_emsp_tbl__434[])();
void em18_special();
void pl18_win0();
void pl18_spe0();
void pl18_sp60();
void pl18_nage0();
void pl18_win3();
s32 efct18_set();
void pl18_init();

void pl18_init(PLW *wk) {
    efct18_set();
}

extern void (*pl18_win_tbl__42[])();
void pl18_win();
void pl18_win(PLW *wk) {
    pl18_win_tbl__42[wk->step]();
}

void pl18_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->unk_1B6;
    pl_char_set(wk, 0, 0);
}

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_win1);

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_win2);

void pl18_win3(PLW *wk) {
    score_wait_wait(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_appear);

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_appear0);

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_appear1);

INCLUDE_ASM("asm/nonmatchings/pl18", vs04_appear0);

INCLUDE_ASM("asm/nonmatchings/pl18", vs04_appear1);

INCLUDE_ASM("asm/nonmatchings/pl18", vs04_appear2);

INCLUDE_ASM("asm/nonmatchings/pl18", vs04_appear3);

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_atck);

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_nml_p00);

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_nml_k00);

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_nml_k02);

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_sit_p00);

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_sit_k00);

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_jatck_set);

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_special_ck);

INCLUDE_ASM("asm/nonmatchings/pl18", cmd_gc18_ck);

INCLUDE_ASM("asm/nonmatchings/pl18", em18_special_ck);

INCLUDE_ASM("asm/nonmatchings/pl18", cmd_crazy_ck);

INCLUDE_ASM("asm/nonmatchings/pl18", cmd_f_breath_ck);

INCLUDE_ASM("asm/nonmatchings/pl18", cmd_death_dp_ck);

INCLUDE_ASM("asm/nonmatchings/pl18", cmd_dr_bomb_ck);

INCLUDE_ASM("asm/nonmatchings/pl18", cmd_g_bomb_ck);

INCLUDE_ASM("asm/nonmatchings/pl18", cmd_sdrop_k_ck);

INCLUDE_ASM("asm/nonmatchings/pl18", sdropK_lv_ck);

INCLUDE_ASM("asm/nonmatchings/pl18", cmd_poison_ck);

INCLUDE_ASM("asm/nonmatchings/pl18", cmd_rally_ck);

INCLUDE_ASM("asm/nonmatchings/pl18", cmd_combi_ck);

INCLUDE_ASM("asm/nonmatchings/pl18", cmd_combi_ck1);

INCLUDE_ASM("asm/nonmatchings/pl18", cmd_combi_ck2);

INCLUDE_ASM("asm/nonmatchings/pl18", cmd_provoke_ck_002160C0);

void em18_special(PLW *wk) {
    pl18_emsp_tbl__434[(u16) wk->unk_200]();
}

extern void (*pl18_sp_tbl__439[])();
void pl18_special();
void pl18_special(PLW *wk) {
    pl18_sp_tbl__439[(u16) wk->unk_200]();
}

extern void (*pl18_sp0_tbl__444[])();
void pl18_sp0();
void pl18_sp0(PLW *wk) {
    pl18_sp0_tbl__444[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_sp00);

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_sp01);

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_sp02);

extern void (*pl18_sp1_tbl__465[])();
void pl18_sp1();
void pl18_sp1(PLW *wk) {
    pl18_sp1_tbl__465[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_sp10);

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_sp11);

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_sp12);

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_sp13);

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_sp14);

extern void (*pl18_sp2_tbl__498[2])();
void pl18_sp2();
void pl18_sp2(PLW *wk) {
    pl18_sp2_tbl__498[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_sp20);

extern void (*pl18_sp3_tbl__507[])();
void pl18_sp3();
void pl18_sp3(PLW *wk) {
    pl18_sp3_tbl__507[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_sp30);

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_sp31);

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_sp32);

extern void (*pl18_sp4_tbl__532[])();
void pl18_sp4();
void pl18_sp4(PLW *wk) {
    pl18_sp4_tbl__532[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_sp40);

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_sp41);

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_sp42);

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_sp43);

extern void (*pl18_sp4_em_tbl__573[])();
void pl18_sp4_em();
void pl18_sp4_em(PLW *wk) {
    pl18_sp4_em_tbl__573[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_sp40_em);

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_sp5);

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_sp50);

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_sp51);

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_sp52);

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_sp53);

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_sp54);

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_sp55);

extern void (*pl18_sp6_tbl__634[])();
void pl18_sp6();
void pl18_sp6(PLW *wk) {
    pl18_sp6_tbl__634[wk->step]();
}

void pl18_sp60(PLW *wk) {
    wk->step += 1;
    wk->unk_1AF = 0;
    pl_char_set(wk, 2, 0x1A);
}

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_sp61);

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_sp63);

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_sp64);

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_sp65);

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_sp66_em);

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_sp66);

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_sp67);

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_sp68);

extern void (*pl18_sp7_tbl__717[])();
void pl18_sp7();
void pl18_sp7(PLW *wk) {
    pl18_sp7_tbl__717[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_sp70);

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_sp71);

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_sp72);

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_sp73);

extern void (*pl18_sp8_tbl__757[])();
void pl18_sp8();
void pl18_sp8(PLW *wk) {
    pl18_sp8_tbl__757[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_sp80);

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_sp81);

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_sp82);

extern void (*pl18_sp8_em_tbl__782[])();
void pl18_sp8_em();
void pl18_sp8_em(PLW *wk) {
    pl18_sp8_em_tbl__782[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_sp73_em);

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_sp9);

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_sp90);

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_sp91);

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_sp92);

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_sp93);

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_sp95);

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_sp96);

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_sp9_em);

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_spa);

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_spa0);

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_spa1);

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_spa2);

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_spa3);

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_spa5);

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_spa6);

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_spa7);

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_spa8);

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_spa9);

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_spaa);

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_spc);

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_spc0);

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_spc1);

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_spc2);

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_spc3);

extern void (*pl18_spc_each_tbl__957[])();
void pl18_spc4();
void pl18_spc4(PLW *wk) {
    pl18_spc_each_tbl__957[wk->unk_142]();
}

INCLUDE_ASM("asm/nonmatchings/pl18", spc_level0);

INCLUDE_ASM("asm/nonmatchings/pl18", spc_level1);

INCLUDE_ASM("asm/nonmatchings/pl18", spc_level2);

extern void (*pl18_spe_tbl__1004[2])();
void pl18_spe();
void pl18_spe(PLW *wk) {
    pl18_spe_tbl__1004[wk->step]();
}

void pl18_spe0(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 2, 0x36);
}

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_nage);

void pl18_nage0(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 2, 0x32);
}

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_nage1);

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_K_nage0);

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_K_nage1);

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_K_nage2);

INCLUDE_ASM("asm/nonmatchings/pl18", pl18_command_clr);
