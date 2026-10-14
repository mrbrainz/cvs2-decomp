#include "common.h"
#include "plw.h"
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
void pl23_se_init();
void vs27_appear0();
#include "m2c.h"
void pl23_win0();
extern void (*pl23_sp0_tbl__404[])();
void pl23_sp0();
void pl23_sit_p01();
void pl23_sit_k01();
void pl23_nml_p01();
s32 pl_atck_move();
void pl23_nml_k01();
s32 efct23_set();
void pl23_init();
void em23_special();

void pl23_init(PLW *wk) {
    efct23_set();
}

extern void (*pl23_win_tbl__42[])();
void pl23_win();
void pl23_win(PLW *wk) {
    pl23_win_tbl__42[wk->step]();
}

void pl23_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->unk_1B6;
    pl_char_set(wk, 0, 0);
}

INCLUDE_ASM("asm/nonmatchings/pl23", pl23_win1);

INCLUDE_ASM("asm/nonmatchings/pl23", pl23_win2);

INCLUDE_ASM("asm/nonmatchings/pl23", pl23_win3);

INCLUDE_ASM("asm/nonmatchings/pl23", pl23_win4);

INCLUDE_ASM("asm/nonmatchings/pl23", pl23_appear);

INCLUDE_ASM("asm/nonmatchings/pl23", pl23_appear0);

INCLUDE_ASM("asm/nonmatchings/pl23", pl23_appear1);

INCLUDE_ASM("asm/nonmatchings/pl23", pl23_appear2);

INCLUDE_ASM("asm/nonmatchings/pl23", vs04_appear0_00238EB0);

INCLUDE_ASM("asm/nonmatchings/pl23", vs04_appear1_00238F20);

INCLUDE_ASM("asm/nonmatchings/pl23", vs04_appear2_002390A0);

void vs27_appear0(PLW *wk) {
    wk->step += 1;
    M2C_FIELD(wk, s16 *, 0x1C) = 0x30;
    pl_char_set(wk, 0, 0);
}

INCLUDE_ASM("asm/nonmatchings/pl23", vs27_appear1);

INCLUDE_ASM("asm/nonmatchings/pl23", vs27_appear2);

INCLUDE_ASM("asm/nonmatchings/pl23", pl23_atck);

INCLUDE_ASM("asm/nonmatchings/pl23", pl23_nml_p00);

void pl23_nml_p01(PLW *wk) {
    pl_atck_move();
}

INCLUDE_ASM("asm/nonmatchings/pl23", pl23_nml_k00);

void pl23_nml_k01(PLW *wk) {
    pl_atck_move();
}

INCLUDE_ASM("asm/nonmatchings/pl23", pl23_sit_p00);

void pl23_sit_p01(PLW *wk) {
    pl_atck_move();
}

INCLUDE_ASM("asm/nonmatchings/pl23", pl23_sit_k00);

void pl23_sit_k01(PLW *wk) {
    pl_atck_move();
}

INCLUDE_ASM("asm/nonmatchings/pl23", pl23_jatck_set);

INCLUDE_ASM("asm/nonmatchings/pl23", pl23_special_ck);

INCLUDE_ASM("asm/nonmatchings/pl23", cmd_sp_ranbu_ck_002398C0);

INCLUDE_ASM("asm/nonmatchings/pl23", cmd_sp_kaiten_ck);

INCLUDE_ASM("asm/nonmatchings/pl23", cmd_kaiten_ck);

INCLUDE_ASM("asm/nonmatchings/pl23", cmd_golf_ck);

INCLUDE_ASM("asm/nonmatchings/pl23", cmd_guard_ck);

INCLUDE_ASM("asm/nonmatchings/pl23", cmd_kisyu_ck);

INCLUDE_ASM("asm/nonmatchings/pl23", cmd_tsuki_ck);

INCLUDE_ASM("asm/nonmatchings/pl23", cmd_provoke_ck_00239CE0);

INCLUDE_ASM("asm/nonmatchings/pl23", cmd_gc23_ck);

INCLUDE_ASM("asm/nonmatchings/pl23", em23_special_ck);

void em23_special(PLW *wk) {
    pl23_special(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl23", pl23_special);

void pl23_sp0(PLW *wk) {
    pl23_sp0_tbl__404[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl23", pl23_sp00);

INCLUDE_ASM("asm/nonmatchings/pl23", pl23_sp01);

extern void (*pl23_sp1_tbl__429[])();
void pl23_sp1();
void pl23_sp1(PLW *wk) {
    pl23_sp1_tbl__429[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl23", pl23_sp10);

INCLUDE_ASM("asm/nonmatchings/pl23", pl23_sp11);

INCLUDE_ASM("asm/nonmatchings/pl23", pl23_sp12);

extern void (*pl23_sp2_tbl__457[])();
void pl23_sp2();
void pl23_sp2(PLW *wk) {
    pl23_sp2_tbl__457[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl23", pl23_sp20);

INCLUDE_ASM("asm/nonmatchings/pl23", pl23_sp21);

INCLUDE_ASM("asm/nonmatchings/pl23", pl23_sp22);

INCLUDE_ASM("asm/nonmatchings/pl23", pl23_sp23);

extern void (*pl23_sp3_tbl__490[])();
void pl23_sp3();
void pl23_sp3(PLW *wk) {
    pl23_sp3_tbl__490[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl23", pl23_sp30);

INCLUDE_ASM("asm/nonmatchings/pl23", pl23_sp31);

INCLUDE_ASM("asm/nonmatchings/pl23", pl23_golf_set);

extern void (*pl23_sp4_tbl__516[])();
void pl23_sp4();
void pl23_sp4(PLW *wk) {
    pl23_sp4_tbl__516[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl23", pl23_sp40);

INCLUDE_ASM("asm/nonmatchings/pl23", pl23_sp41);

INCLUDE_ASM("asm/nonmatchings/pl23", pl23_sp42);

INCLUDE_ASM("asm/nonmatchings/pl23", pl23_gatck_set);

INCLUDE_ASM("asm/nonmatchings/pl23", pl23_sp5);

INCLUDE_ASM("asm/nonmatchings/pl23", pl23_sp50);

INCLUDE_ASM("asm/nonmatchings/pl23", pl23_sp51);

INCLUDE_ASM("asm/nonmatchings/pl23", pl23_sp52);

INCLUDE_ASM("asm/nonmatchings/pl23", pl23_sp53);

INCLUDE_ASM("asm/nonmatchings/pl23", pl23_sp54);

INCLUDE_ASM("asm/nonmatchings/pl23", pl23_sp55);

INCLUDE_ASM("asm/nonmatchings/pl23", pl23_sp57);

extern void (*pl23_sp6_tbl__616[])();
void pl23_sp6();
void pl23_sp6(PLW *wk) {
    pl23_sp6_tbl__616[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl23", pl23_sp60);

INCLUDE_ASM("asm/nonmatchings/pl23", pl23_sp61);

INCLUDE_ASM("asm/nonmatchings/pl23", pl23_sp62);

INCLUDE_ASM("asm/nonmatchings/pl23", pl23_sp63);

INCLUDE_ASM("asm/nonmatchings/pl23", pl23_sp64);

INCLUDE_ASM("asm/nonmatchings/pl23", pl23_sp65);

INCLUDE_ASM("asm/nonmatchings/pl23", pl23_sp66);

extern void (*pl23_sp7_tbl__672[])();
void pl23_sp7();
void pl23_sp7(PLW *wk) {
    pl23_sp7_tbl__672[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl23", pl23_sp70);

INCLUDE_ASM("asm/nonmatchings/pl23", pl23_sp71);

extern void (*pl23_sp7_tbl__688[2])();
void pl23_sp8();
void pl23_sp8(PLW *wk) {
    pl23_sp7_tbl__688[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl23", pl23_sp80);

INCLUDE_ASM("asm/nonmatchings/pl23", pl23_sp81);

INCLUDE_ASM("asm/nonmatchings/pl23", pl23_nage);

INCLUDE_ASM("asm/nonmatchings/pl23", pl23_nage0);

INCLUDE_ASM("asm/nonmatchings/pl23", pl23_nage1);

INCLUDE_ASM("asm/nonmatchings/pl23", pl23_nage2);

INCLUDE_ASM("asm/nonmatchings/pl23", pl23_nage3);

INCLUDE_ASM("asm/nonmatchings/pl23", pl23_nage4);

void pl23_se_init(PLW *wk) {
    M2C_FIELD(wk, s32 *, 0x3C0) = 0;
}

INCLUDE_ASM("asm/nonmatchings/pl23", pl23_se_set);
