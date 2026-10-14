#include "common.h"
#include "plw.h"
extern void (*pl03_sp0_tbl__376[])();
void pl03_sp0();
void pl03_win2();
void pl03_win0();
void pl03_sp60();
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
M2C_UNK pl_rate_add_x();
void pl03_sp2_rate();
void pl03_appear190();
void pl03_win3();
void pl03_sp34();
s32 efct03_set();
void pl03_init();
void em03_special();

void pl03_init(PLW *wk) {
    efct03_set();
}

extern void (*pl03_win_tbl__42[])();
void pl03_win();
void pl03_win(PLW *wk) {
    pl03_win_tbl__42[wk->step]();
}

void pl03_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->unk_1B6;
    pl_char_set(wk, 0, 0);
}

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_win1);

void pl03_win2(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 0, wk->unk_1D9 + 0x2C);
}

void pl03_win3(PLW *wk) {
    score_wait_wait(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_appear);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_appear0);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_appear1);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_appear2);

void pl03_appear190(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 0, 0x50);
}

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_appear191);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_atck);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_nml_p00);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_nml_k00);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_nml_k02);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_nml_k03);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_nml_k05);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_nml_k06);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_sit_p00);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_sit_k00);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_jatck_set);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_special_ck);

INCLUDE_ASM("asm/nonmatchings/pl03", em03_special_ck);

INCLUDE_ASM("asm/nonmatchings/pl03", cmd_gc03_ck);

INCLUDE_ASM("asm/nonmatchings/pl03", com_sss_ck);

INCLUDE_ASM("asm/nonmatchings/pl03", com_cfb_ck);

INCLUDE_ASM("asm/nonmatchings/pl03", com_sp_sonic_ck);

INCLUDE_ASM("asm/nonmatchings/pl03", com_ssk_ck);

INCLUDE_ASM("asm/nonmatchings/pl03", com_snc_ck);

INCLUDE_ASM("asm/nonmatchings/pl03", com_prv_ck);

void em03_special(PLW *wk) {
    pl03_special(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_special);

void pl03_sp0(PLW *wk) {
    pl03_sp0_tbl__376[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_sp00);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_sp01);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_sp02);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_sp03);

extern void (*pl03_sp1_tbl__408[])();
void pl03_sp1();
void pl03_sp1(PLW *wk) {
    pl03_sp1_tbl__408[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_sp10);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_sp11);

extern void (*pl03_sp2_tbl__423[])();
void pl03_sp2();
void pl03_sp2(PLW *wk) {
    pl03_sp2_tbl__423[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_sp20);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_sp21);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_sp22);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_sp23);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_sp24);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_sp25);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_sp26);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_sp27);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_sp28);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_sp29);

void pl03_sp2_rate(PLW *wk) {
    if (wk->unk_094 > 0) {
        wk->unk_09C = -0x8000;
    }
    pl_rate_add_x();
}

extern void (*pl03_sp3_tbl__503[])();
void pl03_sp3();
void pl03_sp3(PLW *wk) {
    pl03_sp3_tbl__503[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_sp30);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_sp31);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_sp32);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_sp33);

void pl03_sp34(PLW *wk) {
    pl_char_move(wk);
}

extern void (*pl03_sp4_tbl__538[2])();
void pl03_sp4();
void pl03_sp4(PLW *wk) {
    pl03_sp4_tbl__538[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_sp40);

extern void (*pl03_sp5_tbl__550[])();
void pl03_sp5();
void pl03_sp5(PLW *wk) {
    pl03_sp5_tbl__550[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_sp50);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_sp51);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_sp52);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_sp53);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_sp54);

extern void (*pl03_sp6_tbl__583[2])();
void pl03_sp6();
void pl03_sp6(PLW *wk) {
    pl03_sp6_tbl__583[wk->step]();
}

void pl03_sp60(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 2, 0x21);
}

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_nage);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_nage0);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_nage1);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_nage2);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_nage3);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_nage4);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_nage5);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_jnage0);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_jnage1);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_jnage2);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_jnagek1);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_jnagek2);

INCLUDE_ASM("asm/nonmatchings/pl03", pl03_jnagek3);
