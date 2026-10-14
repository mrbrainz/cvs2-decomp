#include "common.h"
#include "plw.h"
extern void (*pl01_sp0_tbl__454[])();
void pl01_sp0();
void vs12_appear0();
void pl01_win0();
void pl01_spb2();
void pl01_win3();
s32 pl_to_normal();
void pl01_sp83();
s32 efct01_set();
void pl01_init();
void em01_special();

void pl01_init(PLW *wk) {
    efct01_set();
}

extern void (*pl01_win_tbl__42[])();
void pl01_win();
void pl01_win(PLW *wk) {
    pl01_win_tbl__42[wk->step]();
}

void pl01_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->unk_1B6;
    pl_char_set(wk, 0, 0);
}

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_win1);

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_win2);

void pl01_win3(PLW *wk) {
    score_wait_wait(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_appear);

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_appear0);

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_appear1);

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_appear2);

INCLUDE_ASM("asm/nonmatchings/pl01", vs00_appear0);

INCLUDE_ASM("asm/nonmatchings/pl01", vs00_appear1);

INCLUDE_ASM("asm/nonmatchings/pl01", vs00_appear2);

INCLUDE_ASM("asm/nonmatchings/pl01", vs00_appear3);

INCLUDE_ASM("asm/nonmatchings/pl01", vs00_appear4);

void vs12_appear0(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 0, 0x51);
}

INCLUDE_ASM("asm/nonmatchings/pl01", vs12_appear1);

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_atck);

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_nml_p00);

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_nml_k00);

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_sit_p00);

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_sit_k00);

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_jatck_set);

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_special_ck);

INCLUDE_ASM("asm/nonmatchings/pl01", em01_special_ck);

INCLUDE_ASM("asm/nonmatchings/pl01", cmd_gc01_ck);

INCLUDE_ASM("asm/nonmatchings/pl01", cmd_sippu_ck);

INCLUDE_ASM("asm/nonmatchings/pl01", cmd_sinryu_ck);

INCLUDE_ASM("asm/nonmatchings/pl01", cmd_reppa_ck);

INCLUDE_ASM("asm/nonmatchings/pl01", cmd_syoryu_ck_001C62E0);

INCLUDE_ASM("asm/nonmatchings/pl01", cmd_abise_ck);

INCLUDE_ASM("asm/nonmatchings/pl01", cmd_zenten_ck);

INCLUDE_ASM("asm/nonmatchings/pl01", cmd_hadou_ck_001C6490);

INCLUDE_ASM("asm/nonmatchings/pl01", cmd_senpu_ck_001C6530);

INCLUDE_ASM("asm/nonmatchings/pl01", cmd_soto_ck);

INCLUDE_ASM("asm/nonmatchings/pl01", cmd_provoke_ck_001C66A0);

void em01_special(PLW *wk) {
    pl01_special(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_special);

void pl01_sp0(PLW *wk) {
    pl01_sp0_tbl__454[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_sp00);

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_sp01);

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_sp02);

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_sp03);

extern void (*pl01_sp1_tbl__489[])();
void pl01_sp1();
void pl01_sp1(PLW *wk) {
    pl01_sp1_tbl__489[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_sp10);

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_sp11);

extern void (*pl01_sp2_tbl__504[])();
void pl01_sp2();
void pl01_sp2(PLW *wk) {
    pl01_sp2_tbl__504[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_sp20);

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_sp21);

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_sp22);

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_sp23);

extern void (*pl01_sp3_tbl__539[])();
void pl01_sp3();
void pl01_sp3(PLW *wk) {
    pl01_sp3_tbl__539[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_sp30);

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_sp31);

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_sp32);

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_sp33);

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_sp34);

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_sp3_e);

extern void (*pl01_sp4_tbl__605[])();
void pl01_sp4();
void pl01_sp4(PLW *wk) {
    pl01_sp4_tbl__605[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_sp40);

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_sp41);

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_sp42);

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_sp42_1);

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_sp43);

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_sp44);

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_sp45);

extern void (*pl01_sp5_tbl__676[])();
void pl01_sp5();
void pl01_sp5(PLW *wk) {
    pl01_sp5_tbl__676[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_sp50);

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_sp51);

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_sp52);

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_sp53);

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_sp54);

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_sp55);

extern void (*pl01_sp6_tbl__734[2])();
void pl01_sp6();
void pl01_sp6(PLW *wk) {
    pl01_sp6_tbl__734[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_sp60);

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_sp61);

extern void (*pl01_sp7_tbl__755[2])();
void pl01_sp7();
void pl01_sp7(PLW *wk) {
    pl01_sp7_tbl__755[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_sp70);

extern void (*pl01_sp8_tbl__767[])();
void pl01_sp8();
void pl01_sp8(PLW *wk) {
    pl01_sp8_tbl__767[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_sp80);

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_sp81);

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_sp82);

void pl01_sp83(PLW *wk) {
    pl_to_normal();
}

extern void (*pl01_sp9_tbl__794[])();
void pl01_sp9();
void pl01_sp9(PLW *wk) {
    pl01_sp9_tbl__794[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_sp90);

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_sp91);

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_sp92);

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_sp93);

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_sp94);

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_sp95);

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_sp96);

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_sp97);

INCLUDE_ASM("asm/nonmatchings/pl01", hosei_x);

extern void (*pl01_spa_tbl__856[])();
void pl01_spa();
void pl01_spa(PLW *wk) {
    pl01_spa_tbl__856[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_spa0);

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_spa1);

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_spa2);

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_spa3);

extern void (*pl01_spb_tbl__889[])();
void pl01_spb();
void pl01_spb(PLW *wk) {
    pl01_spb_tbl__889[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_spb0);

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_spb1);

void pl01_spb2(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

extern void (*pl01_spe_tbl__922[])();
void pl01_spe();
void pl01_spe(PLW *wk) {
    pl01_spe_tbl__922[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_spe0);

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_spe1);

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_spe2);

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_spe3);

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_nage);

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_nage00);

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_nage01);

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_nage02);

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_nage10);

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_nage11);

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_jnage0);

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_jnage1);

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_jnage2);

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_jnage3);

INCLUDE_ASM("asm/nonmatchings/pl01", pl01_jnage4);
