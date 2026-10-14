#include "common.h"
#include "plw.h"
#include "m2c.h"
void pl2b_win0();
void pl2b_sp30();
extern void (*pl2b_sp0_tbl__425[])();
void pl2b_sp0();
void pl2b_appear10();
s32 efct2b_set();
void pl2b_init();
void em2b_special();

void pl2b_init(PLW *wk) {
    wk->unk_195[1] = 1;
    efct2b_set();
}

extern void (*pl2b_win_tbl__42[])();
void pl2b_win();
void pl2b_win(PLW *wk) {
    pl2b_win_tbl__42[wk->step]();
}

void pl2b_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->unk_1B6;
    pl_char_set(wk, 0, 0);
}

void pl2b_win1();
void pl2b_win1(PLW *wk) {
    if (Sys->unk_125 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_win2);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_win3);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_win4);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_appear);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_appear0);

void pl2b_appear1();
void pl2b_appear1(PLW *wk) {
    if (Sys->unk_13F[3] == 0) {
        wk->step += 1;
        pl_char_move(wk);
    }
}

M2C_UNK pl_speech(PLW *, M2C_UNK);
void pl2b_appear2();
void pl2b_appear2(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        M2C_FIELD(wk, s16 *, 0x1FC) = 0x78;
        pl_speech(wk, 1);
    }
}

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_appear3);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_appear4);

void pl2b_appear10(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 0, 0x50);
}

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_appear11);

void pl2b_appear12();
void pl2b_appear12(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        if (M2C_FIELD(wk, s16 *, 0x1FC) == 0) {
            wk->unk_004 = 1;
            wk->unk_005 = 0;
            wk->unk_006 = 0;
            wk->step = 0;
            wk->unk_1B4[0] = 0;
            pl_char_set(wk, 0, 0);
        }
    } else {
        pl_char_move(wk);
    }
}

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_atck);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_nml_p00);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_nml_p02);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_nml_k00);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_nml_k02);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_nml_k03);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_sit_p00);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_sit_k00);

M2C_UNK pl_rate_dir_x(PLW *);
void pl2b_sit_k02();
void pl2b_sit_k02(PLW *wk) {
    pl_atck_move();
    if ((wk->frm_03 != 0) && (wk->unk_090 > 0)) {
        pl_rate_dir_x(wk);
    }
}

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_jatck_set);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_special_ck);

INCLUDE_ASM("asm/nonmatchings/pl2b", cmd_sp_senpu_ck_00253ED0);

INCLUDE_ASM("asm/nonmatchings/pl2b", cmd_sp_hadou_ck_00253F60);

INCLUDE_ASM("asm/nonmatchings/pl2b", cmd_syoryu_ck_00254000);

INCLUDE_ASM("asm/nonmatchings/pl2b", cmd_hadou_ck_00254090);

INCLUDE_ASM("asm/nonmatchings/pl2b", cmd_retu_ck);

INCLUDE_ASM("asm/nonmatchings/pl2b", cmd_nise_ck);

INCLUDE_ASM("asm/nonmatchings/pl2b", cmd_provoke_ck_00254260);

INCLUDE_ASM("asm/nonmatchings/pl2b", cmd_gc2b_ck);

INCLUDE_ASM("asm/nonmatchings/pl2b", em2b_special_ck);

void em2b_special(PLW *wk) {
    pl2b_special(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_special);

void pl2b_sp0(PLW *wk) {
    pl2b_sp0_tbl__425[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_sp00);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_sp01);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_sp02);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_sp03);

extern void (*pl2b_sp1_tbl__463[2])();
void pl2b_sp1();
void pl2b_sp1(PLW *wk) {
    pl2b_sp1_tbl__463[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_sp10);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_sp11);

extern void (*pl2b_sp2_tbl__484[])();
void pl2b_sp2();
void pl2b_sp2(PLW *wk) {
    pl2b_sp2_tbl__484[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_sp20);

M2C_UNK pl_jump_sd();
void pl2b_sp21();
void pl2b_sp21(PLW *wk) {
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->unk_157 = 1;
        pl_jump_sd();
    }
    pl_char_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_sp22);

extern void (*pl2b_sp3_tbl__512[2])();
void pl2b_sp3();
void pl2b_sp3(PLW *wk) {
    pl2b_sp3_tbl__512[wk->step]();
}

void pl2b_sp30(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 2, wk->unk_142 + 0x12);
}

extern void (*pl2b_sp4_tbl__521[])();
void pl2b_sp4();
void pl2b_sp4(PLW *wk) {
    pl2b_sp4_tbl__521[wk->step]();
}

M2C_UNK combo_calc();
void pl2b_sp40();
void pl2b_sp40(PLW *wk) {
    wk->step += 1;
    combo_calc();
    pl_char_set(wk, 2, wk->unk_142 + 0x15);
}

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_sp41);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_sp42);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_sp43);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_sp44);

M2C_UNK pl_jump_sub();
void pl2b_sp45();
void pl2b_sp45(PLW *wk) {
    pl_jump_sub();
    if (wk->unk_090 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_sp46);

extern void (*pl2b_sp5_tbl__580[])();
void pl2b_sp5();
void pl2b_sp5(PLW *wk) {
    pl2b_sp5_tbl__580[wk->step]();
}

void pl2b_sp50();
void pl2b_sp50(PLW *wk) {
    wk->step += 1;
    wk->unk_153 = 0;
    wk->unk_142 = 2;
    combo_calc();
    pl_char_set(wk, 2, 0x1E);
}

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_sp51);

void pl2b_sp52();
void pl2b_sp52(PLW *wk) {
    pl_char_move(wk);
    wk->step += 1;
}

M2C_UNK super_time_set(PLW *);
void pl2b_sp53();
void pl2b_sp53(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->unk_1A3[1] = 0;
        super_time_set(wk);
    }
}

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_sp54);

extern void (*pl2b_sp6_tbl__617[2])();
void pl2b_sp6();
void pl2b_sp6(PLW *wk) {
    pl2b_sp6_tbl__617[wk->step]();
}

M2C_UNK provoke_gauge_up();
void pl2b_sp60();
void pl2b_sp60(PLW *wk) {
    wk->step += 1;
    wk->unk_1AF = 0;
    wk->unk_1B7 = 0;
    provoke_gauge_up();
    pl_char_set(wk, 2, 0);
}

extern void (*pl2b_sp7_tbl__626[])();
void pl2b_sp7();
void pl2b_sp7(PLW *wk) {
    pl2b_sp7_tbl__626[wk->step]();
}

void pl2b_sp70();
void pl2b_sp70(PLW *wk) {
    wk->step += 1;
    wk->unk_090 = 0x8000;
    wk->unk_098 = 0;
    pl_char_set(wk, 2, 0x1F);
}

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_sp71);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_sp72);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_sp73);

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_nage);

void pl2b_nage0();
void pl2b_nage0(PLW *wk) {
    wk->step += 1;
    if (wk->unk_1DA[2] == 0) {
        wk->dir ^= 1;
        pl_char_set(wk, 2, 1);
        return;
    }
    pl_char_set(wk, 2, 2);
}

INCLUDE_ASM("asm/nonmatchings/pl2b", pl2b_nage1);

void pl2b_nage2();
void pl2b_nage2(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        if (wk->unk_1DA[2] == 0) {
            wk->dir ^= 1;
        }
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}
