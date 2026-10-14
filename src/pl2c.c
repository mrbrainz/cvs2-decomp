#include "common.h"
#include "plw.h"
void pl2c_win0();
void pl2c_spa0();
void pl2c_sp83();
#include "m2c.h"
void pl2c_sp40();
extern void (*pl2c_sp0_tbl__673[])();
void pl2c_sp0();
void em2c_special();

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_init);

extern void (*pl2c_win_tbl__42[])();
void pl2c_win();
void pl2c_win(PLW *wk) {
    pl2c_win_tbl__42[wk->step]();
}

void pl2c_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->unk_1B6;
    pl_char_set(wk, 0, 0);
}

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_win1);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_win2);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_win3);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_win4);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_appear);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_appear0);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_appear1);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_appear2);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_appear00);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_appear10);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_appear20);

INCLUDE_ASM("asm/nonmatchings/pl2c", vs02_appear0_00255BF0);

INCLUDE_ASM("asm/nonmatchings/pl2c", vs02_appear1_00255C30);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_atck);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_nml_p00);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_nml_p02);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_nml_p03);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_nml_p04);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_nml_p05);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_nml_p06);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_nml_p07);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_nml_k00);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_nml_k02);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_nml_k03);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_nml_k04);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_nml_k05);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_nml_k06);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_sit_p00);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_sit_k00);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_sit_k02);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_jatck00);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_jatck_set);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_special_ck);

INCLUDE_ASM("asm/nonmatchings/pl2c", cmd_sp_ren_ck);

INCLUDE_ASM("asm/nonmatchings/pl2c", cmd_sp_maha_ck);

INCLUDE_ASM("asm/nonmatchings/pl2c", cmd_sp_you_ck);

INCLUDE_ASM("asm/nonmatchings/pl2c", cmd_sp_ranbu_ck_00256FB0);

INCLUDE_ASM("asm/nonmatchings/pl2c", cmd_tensin_ck_00257090);

INCLUDE_ASM("asm/nonmatchings/pl2c", cmd_tetu_ck);

INCLUDE_ASM("asm/nonmatchings/pl2c", cmd_zetu_ck);

INCLUDE_ASM("asm/nonmatchings/pl2c", cmd_kyuu_ck);

INCLUDE_ASM("asm/nonmatchings/pl2c", cmd_tora_ck);

INCLUDE_ASM("asm/nonmatchings/pl2c", cmd_provoke_ck_00257380);

INCLUDE_ASM("asm/nonmatchings/pl2c", cmd_gc2c_ck);

INCLUDE_ASM("asm/nonmatchings/pl2c", em2c_special_ck);

void em2c_special(PLW *wk) {
    pl2c_special(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_special);

void pl2c_sp0(PLW *wk) {
    pl2c_sp0_tbl__673[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_sp00);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_sp01);

extern void (*pl2c_sp1_tbl__700[])();
void pl2c_sp1();
void pl2c_sp1(PLW *wk) {
    pl2c_sp1_tbl__700[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_sp10);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_sp11);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_sp12);

extern void (*pl2c_sp2_tbl__736[])();
void pl2c_sp2();
void pl2c_sp2(PLW *wk) {
    pl2c_sp2_tbl__736[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_sp20);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_sp21);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_sp22);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_sp23);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_sp24);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_sp25);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_sp26);

extern void (*pl2c_sp3_tbl__798[2])();
void pl2c_sp3();
void pl2c_sp3(PLW *wk) {
    pl2c_sp3_tbl__798[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_sp30);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_sp31);

extern void (*pl2c_sp4_tbl__818[])();
void pl2c_sp4();
void pl2c_sp4(PLW *wk) {
    pl2c_sp4_tbl__818[wk->step]();
}

void pl2c_sp40(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 2, 0x1D);
}

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_sp41);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_sp42);

extern void (*pl2c_sp5_tbl__843[])();
void pl2c_sp5();
void pl2c_sp5(PLW *wk) {
    pl2c_sp5_tbl__843[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_sp50);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_sp51);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_sp52);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_sp53);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_sp54);

extern void (*pl2c_sp6_tbl__892[])();
void pl2c_sp6();
void pl2c_sp6(PLW *wk) {
    pl2c_sp6_tbl__892[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_sp60);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_sp61);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_sp62);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_sp63);

extern void (*pl2c_sp7_tbl__922[2])();
void pl2c_sp7();
void pl2c_sp7(PLW *wk) {
    pl2c_sp7_tbl__922[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_sp70);

extern void (*pl2c_sp8_tbl__934[])();
void pl2c_sp8();
void pl2c_sp8(PLW *wk) {
    pl2c_sp8_tbl__934[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_sp80);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_sp81);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_sp82);

void pl2c_sp83(PLW *wk) {
    if (M2C_FIELD(wk, s32 *, 0x3AC) == 0) {
        wk->step += 1;
    }
}

extern void (*pl2c_sp9_tbl__961[])();
void pl2c_sp9();
void pl2c_sp9(PLW *wk) {
    pl2c_sp9_tbl__961[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_sp90);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_sp91);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_sp92);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_sp93);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_sp94);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_sp95);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_sp96);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_sp97);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_sp98);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_sp99);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_sp9a);

extern void (*pl2c_spa_tbl__1048[])();
void pl2c_spa();
void pl2c_spa(PLW *wk) {
    pl2c_spa_tbl__1048[wk->step]();
}

void pl2c_spa0(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 2, 0x24);
}

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_spa1);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_spa2);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_spa3);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_nage);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_nage0);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_nage1);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_nage2);
