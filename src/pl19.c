#include "common.h"
#include "plw.h"
#include "m2c.h"
extern void (*pl19_sp0_tbl__438[])();
void pl19_sp1();
void vs1a_appear0();
void pl19_win0();
void pl19_win3();
s32 efct19_set();
void pl19_init();
void em19_special();

void pl19_init(PLW *wk) {
    wk->unk_195[1] = 1;
    efct19_set();
}

extern void (*pl19_win_tbl__42[])();
void pl19_win();
void pl19_win(PLW *wk) {
    pl19_win_tbl__42[wk->step]();
}

void pl19_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->unk_1B6;
    pl_char_set(wk, 0, 0);
}

void pl19_win1();
void pl19_win1(PLW *wk) {
    if (Sys->unk_125 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_win2);

void pl19_win3(PLW *wk) {
    score_wait_wait(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_appear);

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_appear0);

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_appear1);

INCLUDE_ASM("asm/nonmatchings/pl19", vs03_appear0);

INCLUDE_ASM("asm/nonmatchings/pl19", vs03_appear1);

INCLUDE_ASM("asm/nonmatchings/pl19", vs0a_appear0_00218CE0);

INCLUDE_ASM("asm/nonmatchings/pl19", vs0a_appear1_00218D30);

void vs1a_appear0(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 0, 0x50);
}

INCLUDE_ASM("asm/nonmatchings/pl19", vs1a_appear1);

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_atck);

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_nml_p00);

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_nml_k00);

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_sit_p00);

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_sit_k00);

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_jatck_set);

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_special_ck);

INCLUDE_ASM("asm/nonmatchings/pl19", cmd_gc19_ck);

INCLUDE_ASM("asm/nonmatchings/pl19", cmd_kwave_ck);

INCLUDE_ASM("asm/nonmatchings/pl19", cmd_jheaven_ck);

INCLUDE_ASM("asm/nonmatchings/pl19", cmd_gigpress_ck);

INCLUDE_ASM("asm/nonmatchings/pl19", cmd_jcut_ck);

INCLUDE_ASM("asm/nonmatchings/pl19", cmd_darkb_ck);

INCLUDE_ASM("asm/nonmatchings/pl19", cmd_jdsmash_ck);

INCLUDE_ASM("asm/nonmatchings/pl19", cmd_gpress_ck);

INCLUDE_ASM("asm/nonmatchings/pl19", cmd_reppu_ck);

INCLUDE_ASM("asm/nonmatchings/pl19", cmd_provoke_ck_00219970);

INCLUDE_ASM("asm/nonmatchings/pl19", em19_special_ck);

void em19_special(PLW *wk) {
    pl19_special(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_special);

extern void (*pl19_sp0_tbl__420[2])();
void pl19_sp0();
void pl19_sp0(PLW *wk) {
    pl19_sp0_tbl__420[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_sp00);

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_sp01);

void pl19_sp1(PLW *wk) {
    pl19_sp0_tbl__438[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_sp10);

void pl19_sp11();
void pl19_sp11(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl_char_set(wk, 2, 4);
        return;
    }
    pl_char_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_sp12);

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_sp13);

extern void (*pl19_sp2_tbl__486[])();
void pl19_sp2();
void pl19_sp2(PLW *wk) {
    pl19_sp2_tbl__486[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_sp20);

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_sp21);

void pl19_sp22();
void pl19_sp22(PLW *wk) {
    pl_char_move(wk);
    if (M2C_FIELD(wk, s32 *, 0x14) == 0) {
        wk->step += 1;
        pl_char_set(wk, 2, wk->unk_142 + 0xB);
    }
}

extern void (*pl19_sp3_tbl__507[])();
void pl19_sp3();
void pl19_sp3(PLW *wk) {
    pl19_sp3_tbl__507[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_sp30);

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_sp31);

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_sp32);

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_sp4);

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_sp40);

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_sp41);

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_sp42);

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_sp45);

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_sp46);

extern void (*pl19_sp5_tbl__598[])();
void pl19_sp5();
void pl19_sp5(PLW *wk) {
    pl19_sp5_tbl__598[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_sp50);

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_sp51);

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_sp52);

M2C_UNK pl_rate_dir_x();
void pl19_sp53();
void pl19_sp53(PLW *wk) {
    pl_rate_dir_x();
    if (wk->unk_090 <= 0) {
        wk->unk_090 = 0;
        wk->unk_098 = 0;
    }
    pl_suki_move(wk);
}

extern void (*pl19_sp6_tbl__638[])();
void pl19_sp6();
void pl19_sp6(PLW *wk) {
    pl19_sp6_tbl__638[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_sp60);

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_sp61);

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_sp62);

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_sp7);

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_sp70);

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_sp71);

M2C_UNK super_time_set(PLW *);
void pl19_sp72();
void pl19_sp72(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->unk_1A3[1] = 0;
        super_time_set(wk);
    }
}

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_sp73);

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_sp74);

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_sp77);

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_sp78);

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_sp79);

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_sp7a);

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_sp7b);

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_sp8);

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_sp80);

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_sp81);

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_sp82);

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_sp84);

extern void (*pl19_sp9_tbl__847[])();
void pl19_sp9();
void pl19_sp9(PLW *wk) {
    pl19_sp9_tbl__847[wk->step]();
}

M2C_UNK combo_calc();
void pl19_sp90();
void pl19_sp90(PLW *wk) {
    wk->step += 1;
    combo_calc();
    pl_char_set(wk, 2, wk->unk_142 + 0x2D);
}

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_sp91);

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_sp92);

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_sp93);

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_sp94);

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_sp95);

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_sp97);

extern void (*pl19_spa_tbl__902[2])();
void pl19_spa();
void pl19_spa(PLW *wk) {
    pl19_spa_tbl__902[wk->step]();
}

M2C_UNK provoke_gauge_up();
void pl19_spa0();
void pl19_spa0(PLW *wk) {
    wk->step += 1;
    wk->unk_1AF = 0;
    wk->unk_1B7 = 0;
    provoke_gauge_up();
    pl_char_set(wk, 2, 0x36);
}

extern void (*pl19_spb_tbl__911[])();
void pl19_spb();
void pl19_spb(PLW *wk) {
    pl19_spb_tbl__911[wk->step]();
}

void pl19_spb0();
void pl19_spb0(PLW *wk) {
    wk->step += 1;
    wk->unk_090 = 0xC000;
    wk->unk_094 = 0x70000;
    wk->unk_098 = 0;
    wk->unk_09C = -0x6000;
    pl_char_set(wk, 2, 0x39);
}

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_spb1);

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_spb2);

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_nage);

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_nage0);

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_nage1);

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_nage2);

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_jnage0);

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_jnage1);
