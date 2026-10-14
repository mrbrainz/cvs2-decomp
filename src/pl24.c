#include "common.h"
#include "plw.h"
void vs28_appear0();
void vs17_appear0();
void pl24_win2();
void pl24_win0();
void pl24_sp20();
extern void (*pl24_sp0_tbl__544[])();
void pl24_sp0();
void pl24_nage00();
void kabe_jmp_set_R_0023DEA0();
extern s32 scroll_work[];
void kabe_jmp_set_L_0023DEC0();
void pl24_sit_p01();
void pl24_sit_k01();
void pl24_nml_p01();
s32 pl_atck_move();
void pl24_nml_k01();
s32 efct24_set();
void pl24_init();
void em24_special();

void pl24_init(PLW *wk) {
    efct24_set();
}

extern void (*pl24_win_tbl__42[])();
void pl24_win();
void pl24_win(PLW *wk) {
    pl24_win_tbl__42[wk->step]();
}

void pl24_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->unk_1B6;
    pl_char_set(wk, 0, 0);
}

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_win1);

void pl24_win2(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 0, wk->unk_1D9 + 0x2C);
}

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_win3);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_win4);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_appear);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_appear0);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_appear1);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_appear2);

void vs17_appear0(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 0, 0x52);
}

INCLUDE_ASM("asm/nonmatchings/pl24", vs17_appear1);

void vs28_appear0(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 0, 0x50);
}

INCLUDE_ASM("asm/nonmatchings/pl24", vs28_appear1);

INCLUDE_ASM("asm/nonmatchings/pl24", vs28_appear2);

INCLUDE_ASM("asm/nonmatchings/pl24", vs28_appear3);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_atck);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_nml_p00);

void pl24_nml_p01(PLW *wk) {
    pl_atck_move();
}

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_nml_p02);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_nml_p03);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_nml_p04);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_nml_p05);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_nml_p06);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_nml_k00);

void pl24_nml_k01(PLW *wk) {
    pl_atck_move();
}

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_nml_k02);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sit_p00);

void pl24_sit_p01(PLW *wk) {
    pl_atck_move();
}

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sit_k00);

void pl24_sit_k01(PLW *wk) {
    pl_atck_move();
}

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_jatck_set);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_special_ck);

INCLUDE_ASM("asm/nonmatchings/pl24", cmd_sp_ranbu_ck_0023C320);

INCLUDE_ASM("asm/nonmatchings/pl24", cmd_sp_kick_ck);

INCLUDE_ASM("asm/nonmatchings/pl24", cmd_sp_izuna_ck);

INCLUDE_ASM("asm/nonmatchings/pl24", cmd_hayagake_ck);

INCLUDE_ASM("asm/nonmatchings/pl24", cmd_tonfa_ck);

INCLUDE_ASM("asm/nonmatchings/pl24", cmd_izuna_ck);

INCLUDE_ASM("asm/nonmatchings/pl24", cmd_delta_ck);

INCLUDE_ASM("asm/nonmatchings/pl24", cmd_delta2_ck);

INCLUDE_ASM("asm/nonmatchings/pl24", cmd_reppu_ck_0023C990);

INCLUDE_ASM("asm/nonmatchings/pl24", cmd_provoke_ck_0023CA10);

INCLUDE_ASM("asm/nonmatchings/pl24", cmd_gc24_ck);

INCLUDE_ASM("asm/nonmatchings/pl24", em24_special_ck);

void em24_special(PLW *wk) {
    pl24_special(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_special);

void pl24_sp0(PLW *wk) {
    pl24_sp0_tbl__544[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp00);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp01);

extern void (*pl24_sp1_tbl__568[])();
void pl24_sp1();
void pl24_sp1(PLW *wk) {
    pl24_sp1_tbl__568[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp10);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp11);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp12);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp13);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp14);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp15);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp16);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp17);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp18);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp19);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp1a);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp1b);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp1c);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp1e);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp1_set0);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp1_set1);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp1_set2);

extern void (*pl24_sp2_tbl__744[])();
void pl24_sp2();
void pl24_sp2(PLW *wk) {
    pl24_sp2_tbl__744[wk->step]();
}

void pl24_sp20(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 2, 4);
}

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp21);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp22);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp23);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp24);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp25);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp26);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp27);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp28);

void kabe_jmp_set_R_0023DEA0(void *a0) {
    kabe_jmp_set_0023DEE0(a0, scroll_work[1] + 0x03400000);
}

void kabe_jmp_set_L_0023DEC0(void *a0) {
    kabe_jmp_set_0023DEE0(a0, scroll_work[1] + 0x01C00000);
}

INCLUDE_ASM("asm/nonmatchings/pl24", kabe_jmp_set_0023DEE0);

extern void (*pl24_sp3_tbl__838[])();
void pl24_sp3();
void pl24_sp3(PLW *wk) {
    pl24_sp3_tbl__838[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp30);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp31);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp32);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp33);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp34);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp35);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp36);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp37);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp38);

extern void (*pl24_sp4_tbl__933[])();
void pl24_sp4();
void pl24_sp4(PLW *wk) {
    pl24_sp4_tbl__933[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp40);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp41);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp42);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp43);

extern void (*pl24_sp5_tbl__970[])();
void pl24_sp5();
void pl24_sp5(PLW *wk) {
    pl24_sp5_tbl__970[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp50);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp51);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp52);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp53);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp54);

extern void (*pl24_sp6_tbl__1011[])();
void pl24_sp6();
void pl24_sp6(PLW *wk) {
    pl24_sp6_tbl__1011[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp60);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp61);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp62);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp63);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp64);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp65);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp66);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp67);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp68);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp69);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp6a);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp6b);

extern void (*pl24_sp7_tbl__1162[])();
void pl24_sp7();
void pl24_sp7(PLW *wk) {
    pl24_sp7_tbl__1162[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp70);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp71);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp72);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp73);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp74);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp75);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp76);

extern void (*pl24_sp8_tbl__1224[])();
void pl24_sp8();
void pl24_sp8(PLW *wk) {
    pl24_sp8_tbl__1224[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp80);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp81);

extern void (*pl24_sp9_tbl__1242[])();
void pl24_sp9();
void pl24_sp9(PLW *wk) {
    pl24_sp9_tbl__1242[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp90);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp91);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp92);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_sp93);

extern void (*pl24_spa_tbl__1275[])();
void pl24_spa();
void pl24_spa(PLW *wk) {
    pl24_spa_tbl__1275[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_spa0);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_spa1);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_spa2);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_spa3);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_spa4);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_spa6);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_spa_set0);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_spa_set1);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_spa_set2);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_nage);

void pl24_nage00(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 2, 2);
}

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_nage01);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_nage10);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_nage11);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_nage12);

INCLUDE_ASM("asm/nonmatchings/pl24", pl24_nage13);
