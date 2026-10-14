#include "common.h"
#include "plw.h"
void vs22_appear0();
void vs1c_appear0();
#include "m2c.h"
void vs09_appear0_002333E0();
void pl21_win0();
extern void (*pl21_sp0_tbl__474[])();
void pl21_sp0();
void pl21_sit_p01();
void pl21_sit_k01();
void pl21_nml_p01();
s32 pl_atck_move();
void pl21_nml_k01();
void pl21_init();
void em21_special();

void pl21_init(PLW *wk) {

}

extern void (*pl21_win_tbl__42[])();
void pl21_win();
void pl21_win(PLW *wk) {
    pl21_win_tbl__42[wk->step]();
}

void pl21_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->unk_1B6;
    pl_char_set(wk, 0, 0);
}

INCLUDE_ASM("asm/nonmatchings/pl21", pl21_win1);

INCLUDE_ASM("asm/nonmatchings/pl21", pl21_win2);

INCLUDE_ASM("asm/nonmatchings/pl21", pl21_win3);

INCLUDE_ASM("asm/nonmatchings/pl21", pl21_appear);

INCLUDE_ASM("asm/nonmatchings/pl21", pl21_appear0);

INCLUDE_ASM("asm/nonmatchings/pl21", pl21_appear1);

INCLUDE_ASM("asm/nonmatchings/pl21", pl21_appear2);

void vs09_appear0_002333E0(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 0, 0x50);
}

INCLUDE_ASM("asm/nonmatchings/pl21", vs09_appear1_00233400);

INCLUDE_ASM("asm/nonmatchings/pl21", vs09_appear2);

void vs1c_appear0(PLW *wk) {
    wk->step += 1;
    M2C_FIELD(wk, s16 *, 0x1C) = 0x8C;
    pl_char_set(wk, 0, 0);
}

INCLUDE_ASM("asm/nonmatchings/pl21", vs1c_appear1);

INCLUDE_ASM("asm/nonmatchings/pl21", vs1c_appear2);

void vs22_appear0(PLW *wk) {
    wk->step += 1;
    M2C_FIELD(wk, s16 *, 0x1C) = 0xE0;
    pl_char_set(wk, 0, 0);
}

INCLUDE_ASM("asm/nonmatchings/pl21", vs22_appear1);

INCLUDE_ASM("asm/nonmatchings/pl21", pl21_atck);

INCLUDE_ASM("asm/nonmatchings/pl21", pl21_nml_p00);

void pl21_nml_p01(PLW *wk) {
    pl_atck_move();
}

INCLUDE_ASM("asm/nonmatchings/pl21", pl21_nml_k00);

void pl21_nml_k01(PLW *wk) {
    pl_atck_move();
}

INCLUDE_ASM("asm/nonmatchings/pl21", pl21_sit_p00);

void pl21_sit_p01(PLW *wk) {
    pl_atck_move();
}

INCLUDE_ASM("asm/nonmatchings/pl21", pl21_sit_k00);

void pl21_sit_k01(PLW *wk) {
    pl_atck_move();
}

INCLUDE_ASM("asm/nonmatchings/pl21", pl21_jatck_set);

INCLUDE_ASM("asm/nonmatchings/pl21", pl21_special_ck);

INCLUDE_ASM("asm/nonmatchings/pl21", cmd_sp_hadou_ck_00233BF0);

INCLUDE_ASM("asm/nonmatchings/pl21", cmd_sp_syoryu_ck_00233CA0);

INCLUDE_ASM("asm/nonmatchings/pl21", cmd_gc21_ck);

INCLUDE_ASM("asm/nonmatchings/pl21", cmd_burai_ck);

INCLUDE_ASM("asm/nonmatchings/pl21", cmd_syoryu_ck_00233E60);

INCLUDE_ASM("asm/nonmatchings/pl21", cmd_hadou_ck_00233EF0);

INCLUDE_ASM("asm/nonmatchings/pl21", cmd_senpu_ck_00233F90);

INCLUDE_ASM("asm/nonmatchings/pl21", cmd_fgoro_ck);

INCLUDE_ASM("asm/nonmatchings/pl21", cmd_bgoro_ck);

INCLUDE_ASM("asm/nonmatchings/pl21", cmd_provoke_ck_00234150);

INCLUDE_ASM("asm/nonmatchings/pl21", cmd_densetu_ck);

INCLUDE_ASM("asm/nonmatchings/pl21", em21_special_ck);

void em21_special(PLW *wk) {
    pl21_special(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl21", pl21_special);

void pl21_sp0(PLW *wk) {
    pl21_sp0_tbl__474[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl21", pl21_sp00);

INCLUDE_ASM("asm/nonmatchings/pl21", pl21_sp01);

INCLUDE_ASM("asm/nonmatchings/pl21", pl21_sp02);

INCLUDE_ASM("asm/nonmatchings/pl21", pl21_sp03);

extern void (*pl21_sp1_tbl__520[])();
void pl21_sp1();
void pl21_sp1(PLW *wk) {
    pl21_sp1_tbl__520[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl21", pl21_sp10);

INCLUDE_ASM("asm/nonmatchings/pl21", pl21_sp11);

extern void (*pl21_sp2_tbl__535[])();
void pl21_sp2();
void pl21_sp2(PLW *wk) {
    pl21_sp2_tbl__535[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl21", pl21_sp20);

INCLUDE_ASM("asm/nonmatchings/pl21", pl21_sp21);

INCLUDE_ASM("asm/nonmatchings/pl21", pl21_sp22);

extern void (*pl21_sp3_tbl__564[])();
void pl21_sp3();
void pl21_sp3(PLW *wk) {
    pl21_sp3_tbl__564[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl21", pl21_sp30);

INCLUDE_ASM("asm/nonmatchings/pl21", pl21_sp31);

extern void (*pl21_sp4_tbl__579[])();
void pl21_sp4();
void pl21_sp4(PLW *wk) {
    pl21_sp4_tbl__579[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl21", pl21_sp40);

INCLUDE_ASM("asm/nonmatchings/pl21", pl21_sp41);

INCLUDE_ASM("asm/nonmatchings/pl21", pl21_sp42);

INCLUDE_ASM("asm/nonmatchings/pl21", pl21_sp43);

extern void (*pl21_sp5_tbl__612[])();
void pl21_sp5();
void pl21_sp5(PLW *wk) {
    pl21_sp5_tbl__612[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl21", pl21_sp50);

INCLUDE_ASM("asm/nonmatchings/pl21", pl21_sp51);

INCLUDE_ASM("asm/nonmatchings/pl21", pl21_sp52);

INCLUDE_ASM("asm/nonmatchings/pl21", pl21_sp53);

INCLUDE_ASM("asm/nonmatchings/pl21", pl21_sp54);

INCLUDE_ASM("asm/nonmatchings/pl21", pl21_sp55);

extern void (*pl21_sp6_tbl__665[2])();
void pl21_sp6();
void pl21_sp6(PLW *wk) {
    pl21_sp6_tbl__665[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl21", pl21_sp60);

INCLUDE_ASM("asm/nonmatchings/pl21", pl21_sp61);

extern void (*pl21_sp7_tbl__692[])();
void pl21_sp7();
void pl21_sp7(PLW *wk) {
    pl21_sp7_tbl__692[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl21", pl21_sp70);

INCLUDE_ASM("asm/nonmatchings/pl21", pl21_sp71);

INCLUDE_ASM("asm/nonmatchings/pl21", pl21_sp72);

INCLUDE_ASM("asm/nonmatchings/pl21", pl21_sp73);

INCLUDE_ASM("asm/nonmatchings/pl21", pl21_sp74);

INCLUDE_ASM("asm/nonmatchings/pl21", pl21_sp75);

INCLUDE_ASM("asm/nonmatchings/pl21", pl21_sp76);

extern void (*pl21_sp8_tbl__746[])();
void pl21_sp8();
void pl21_sp8(PLW *wk) {
    pl21_sp8_tbl__746[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl21", pl21_sp80);

INCLUDE_ASM("asm/nonmatchings/pl21", pl21_sp81);

INCLUDE_ASM("asm/nonmatchings/pl21", pl21_sp82);

extern void (*pl21_spa_tbl__776[])();
void pl21_spa();
void pl21_spa(PLW *wk) {
    pl21_spa_tbl__776[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl21", pl21_spa0);

INCLUDE_ASM("asm/nonmatchings/pl21", pl21_spa1);

extern void (*pl21_spb_tbl__798[])();
void pl21_spb();
void pl21_spb(PLW *wk) {
    pl21_spb_tbl__798[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl21", pl21_spb0);

INCLUDE_ASM("asm/nonmatchings/pl21", pl21_spb1);

INCLUDE_ASM("asm/nonmatchings/pl21", pl21_spb2);

INCLUDE_ASM("asm/nonmatchings/pl21", pl21_spb3);

INCLUDE_ASM("asm/nonmatchings/pl21", pl21_spb4);

INCLUDE_ASM("asm/nonmatchings/pl21", pl21_spb_f0);

INCLUDE_ASM("asm/nonmatchings/pl21", pl21_spb_f1);

INCLUDE_ASM("asm/nonmatchings/pl21", pl21_spb_f2);

INCLUDE_ASM("asm/nonmatchings/pl21", pl21_spb_f3);

extern void (*pl21_spc_tbl__895[])();
void pl21_spc();
void pl21_spc(PLW *wk) {
    pl21_spc_tbl__895[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl21", pl21_spc0);

INCLUDE_ASM("asm/nonmatchings/pl21", pl21_spc1);

INCLUDE_ASM("asm/nonmatchings/pl21", pl21_spc2);

INCLUDE_ASM("asm/nonmatchings/pl21", pl21_spc3);

INCLUDE_ASM("asm/nonmatchings/pl21", pl21_nage);

INCLUDE_ASM("asm/nonmatchings/pl21", pl21_nage0);

INCLUDE_ASM("asm/nonmatchings/pl21", pl21_nage1);

INCLUDE_ASM("asm/nonmatchings/pl21", pl21_nage2);

INCLUDE_ASM("asm/nonmatchings/pl21", pl21_nage3);
