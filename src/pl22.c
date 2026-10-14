#include "common.h"
#include "plw.h"
void vs14_appear0();
s32 efct22_set();
void pl22_init();
void em22_special();

void pl22_init(PLW *wk) {
    efct22_set();
}

void pl22_win0(PLW *wk);
void pl22_win1(PLW *wk);
void pl22_win2(PLW *wk);
void pl22_win3(PLW *wk);
void score_wait_wait(PLW *wk); /* UNVERIFIED signature */

void pl22_win(PLW *wk) {
    static void (*pl22_win_tbl[])(PLW *) = { pl22_win0, pl22_win1, pl22_win2, pl22_win3 };
    pl22_win_tbl[wk->step](wk);
}

void pl22_win0(PLW *wk) {
    wk->step++;
    wk->dir = wk->unk_1B6;
    pl_char_set(wk, 0, 0);
}

void pl22_win1(PLW *wk) {
    if (Sys->unk_125 == 0) {
        wk->step++;
    }
    pl_char_move(wk);
}

void pl22_win2(PLW *wk) {
    static u8 win_chr_tbl[16] = { 0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3 };
    wk->step++;
    pl_char_set(wk, 0, win_chr_tbl[wk->unk_1D9] + 0x2C);
}

void pl22_win3(PLW *wk) {
    score_wait_wait(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl22", pl22_appear);

INCLUDE_ASM("asm/nonmatchings/pl22", pl22_appear0);

INCLUDE_ASM("asm/nonmatchings/pl22", pl22_appear1);

INCLUDE_ASM("asm/nonmatchings/pl22", pl22_appear2);

INCLUDE_ASM("asm/nonmatchings/pl22", pl22_appear3);

void vs14_appear0(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 0, 0x50);
}

INCLUDE_ASM("asm/nonmatchings/pl22", vs14_appear1);

INCLUDE_ASM("asm/nonmatchings/pl22", pl22_atck);

INCLUDE_ASM("asm/nonmatchings/pl22", pl22_nml_p00);

INCLUDE_ASM("asm/nonmatchings/pl22", pl22_nml_k00);

INCLUDE_ASM("asm/nonmatchings/pl22", pl22_nml_k02);

INCLUDE_ASM("asm/nonmatchings/pl22", pl22_nml_k03);

INCLUDE_ASM("asm/nonmatchings/pl22", pl22_sit_p00);

INCLUDE_ASM("asm/nonmatchings/pl22", pl22_sit_k00);

INCLUDE_ASM("asm/nonmatchings/pl22", pl22_sit_k02);

INCLUDE_ASM("asm/nonmatchings/pl22", pl22_jatck_set);

INCLUDE_ASM("asm/nonmatchings/pl22", pl22_special_ck);

s32 cmd_sp_upper_ck(PLW *wk) {
    s8 *cmd = wk->unk_2D8;
    if (cmd_236236p_check(wk, cmd) == 1 && super_ck(wk) == 1 && wk->unk_1D6 == 0 && super_ok_ck(wk) == 1) {
        pl_super_set(wk);
        wk->unk_200 = 3;
        wk->dir = wk->unk_1B6;
        wk->unk_1AF = 1;
        combo_punch(wk, cmd);
        return 1;
    }
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/pl22", cmd_sp_ranbu_ck);

INCLUDE_ASM("asm/nonmatchings/pl22", cmd_sp_cyclone_ck);

INCLUDE_ASM("asm/nonmatchings/pl22", cmd_tiger_ck);

INCLUDE_ASM("asm/nonmatchings/pl22", cmd_upper_ck_00236E20);

INCLUDE_ASM("asm/nonmatchings/pl22", cmd_slash_ck);

INCLUDE_ASM("asm/nonmatchings/pl22", cmd_kakato_ck);

INCLUDE_ASM("asm/nonmatchings/pl22", cmd_baku_ck);

INCLUDE_ASM("asm/nonmatchings/pl22", cmd_provoke_ck_00237070);

INCLUDE_ASM("asm/nonmatchings/pl22", cmd_gc22_ck);

INCLUDE_ASM("asm/nonmatchings/pl22", em22_special_ck);

void em22_special(PLW *wk) {
    pl22_special(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl22", pl22_special);

extern void (*pl22_sp0_tbl__416[])();
void pl22_sp0();
void pl22_sp0(PLW *wk) {
    pl22_sp0_tbl__416[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl22", pl22_sp00);

INCLUDE_ASM("asm/nonmatchings/pl22", pl22_sp01);

INCLUDE_ASM("asm/nonmatchings/pl22", pl22_sp02);

INCLUDE_ASM("asm/nonmatchings/pl22", pl22_sp03);

extern void (*pl22_sp1_tbl__456[2])();
void pl22_sp1();
void pl22_sp1(PLW *wk) {
    pl22_sp1_tbl__456[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl22", pl22_sp10);

INCLUDE_ASM("asm/nonmatchings/pl22", pl22_sp11);

extern void (*pl22_sp2_tbl__477[])();
void pl22_sp2();
void pl22_sp2(PLW *wk) {
    pl22_sp2_tbl__477[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl22", pl22_sp20);

INCLUDE_ASM("asm/nonmatchings/pl22", pl22_sp21);

INCLUDE_ASM("asm/nonmatchings/pl22", pl22_sp22);

INCLUDE_ASM("asm/nonmatchings/pl22", pl22_sp23);

extern void (*pl22_sp3_tbl__524[])();
void pl22_sp3();
void pl22_sp3(PLW *wk) {
    pl22_sp3_tbl__524[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl22", pl22_sp30);

INCLUDE_ASM("asm/nonmatchings/pl22", pl22_sp31);

INCLUDE_ASM("asm/nonmatchings/pl22", pl22_sp32);

INCLUDE_ASM("asm/nonmatchings/pl22", pl22_sp33);

extern void (*pl22_sp4_tbl__561[])();
void pl22_sp4();
void pl22_sp4(PLW *wk) {
    pl22_sp4_tbl__561[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl22", pl22_sp40);

INCLUDE_ASM("asm/nonmatchings/pl22", pl22_sp41);

INCLUDE_ASM("asm/nonmatchings/pl22", pl22_sp42);

INCLUDE_ASM("asm/nonmatchings/pl22", pl22_sp43);

INCLUDE_ASM("asm/nonmatchings/pl22", pl22_sp44);

INCLUDE_ASM("asm/nonmatchings/pl22", pl22_sp45);

INCLUDE_ASM("asm/nonmatchings/pl22", pl22_sp46);

INCLUDE_ASM("asm/nonmatchings/pl22", pl22_sp47);

extern void (*pl22_sp5_tbl__643[2])();
void pl22_sp5();
void pl22_sp5(PLW *wk) {
    pl22_sp5_tbl__643[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl22", pl22_sp50);

extern void (*pl22_sp6_tbl__652[])();
void pl22_sp6();
void pl22_sp6(PLW *wk) {
    pl22_sp6_tbl__652[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl22", pl22_sp60);

INCLUDE_ASM("asm/nonmatchings/pl22", pl22_sp61);

INCLUDE_ASM("asm/nonmatchings/pl22", pl22_sp62);

INCLUDE_ASM("asm/nonmatchings/pl22", pl22_sp63);

extern void (*pl22_sp7_tbl__722[])();
void pl22_sp7();
void pl22_sp7(PLW *wk) {
    pl22_sp7_tbl__722[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl22", pl22_sp70);

INCLUDE_ASM("asm/nonmatchings/pl22", pl22_sp71);

INCLUDE_ASM("asm/nonmatchings/pl22", pl22_sp72);

extern void (*pl22_sp8_tbl__752[])();
void pl22_sp8();
void pl22_sp8(PLW *wk) {
    pl22_sp8_tbl__752[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl22", pl22_sp80);

INCLUDE_ASM("asm/nonmatchings/pl22", pl22_sp81);

INCLUDE_ASM("asm/nonmatchings/pl22", pl22_sp82);

INCLUDE_ASM("asm/nonmatchings/pl22", pl22_sp83);

INCLUDE_ASM("asm/nonmatchings/pl22", pl22_sp84);

extern void (*pl22_sp9_tbl__794[])();
void pl22_sp9();
void pl22_sp9(PLW *wk) {
    pl22_sp9_tbl__794[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl22", pl22_sp90);

INCLUDE_ASM("asm/nonmatchings/pl22", pl22_sp91);

INCLUDE_ASM("asm/nonmatchings/pl22", pl22_sp92);

INCLUDE_ASM("asm/nonmatchings/pl22", pl22_sp93);

INCLUDE_ASM("asm/nonmatchings/pl22", pl22_nage);

INCLUDE_ASM("asm/nonmatchings/pl22", pl22_nage0);

INCLUDE_ASM("asm/nonmatchings/pl22", pl22_nage1);

INCLUDE_ASM("asm/nonmatchings/pl22", pl22_nage2);

INCLUDE_ASM("asm/nonmatchings/pl22", pl22_K_nage0);

INCLUDE_ASM("asm/nonmatchings/pl22", pl22_K_nage1);

INCLUDE_ASM("asm/nonmatchings/pl22", pl22_K_nage2);
