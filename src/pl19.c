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

extern u8 win_chr_tbl__57_0038F380[];
void pl19_win2();
void pl19_win2(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 0, *((u8 *)win_chr_tbl__57_0038F380 + wk->unk_1D9) + 0x2C);
}

void pl19_win3(PLW *wk) {
    score_wait_wait(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_appear);

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_appear0);

void pl19_appear1();
void pl19_appear1(PLW *wk) {
    if (Sys->unk_13F[3] == 0) {
        if ((s8) wk->frm_flags < 0) {
            wk->unk_004 = 1;
            wk->unk_005 = 0;
            wk->unk_006 = 0;
            wk->step = 0;
            wk->unk_1B4[0] = 0;
            pl_char_set(wk, 0, 0);
            return;
        }
        pl_char_move(wk);
    }
}

INCLUDE_ASM("asm/nonmatchings/pl19", vs03_appear0);

INCLUDE_ASM("asm/nonmatchings/pl19", vs03_appear1);

INCLUDE_ASM("asm/nonmatchings/pl19", vs0a_appear0_00218CE0);

INCLUDE_ASM("asm/nonmatchings/pl19", vs0a_appear1_00218D30);

void vs1a_appear0(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 0, 0x50);
}

void vs1a_appear1();
void vs1a_appear1(PLW *wk) {
    if (Sys->unk_13F[3] == 0) {
        if ((s8) wk->frm_flags < 0) {
            wk->unk_004 = 1;
            wk->unk_005 = 0;
            wk->unk_006 = 0;
            wk->step = 0;
            wk->unk_1B4[0] = 0;
            pl_char_set(wk, 0, 0);
            return;
        }
        pl_char_move(wk);
    }
}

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

void pl19_sp10();
void pl19_sp10(PLW *wk) {
    wk->step += 1;
    wk->unk_1B4[1] = 1;
    wk->unk_3C0[0] = 0;
    wk->unk_3C0[1] = 0;
    super_add(wk, 4);
    pl_char_set(wk, 2, 3);
}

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

M2C_UNK pshl19_set(PLW *, M2C_UNK);
void pl19_sp13();
void pl19_sp13(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        return;
    }
    pl_char_move(wk);
    if (wk->frm_03 == 1) {
        wk->frm_03 = 0;
        pshl19_set(wk, 1);
    }
}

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

void pl19_sp41();
void pl19_sp41(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl_char_set(wk, 2, 0x18);
        pl_rate_add_x(wk);
        return;
    }
    pl_char_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_sp42);

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_sp45);

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_sp46);

extern void (*pl19_sp5_tbl__598[])();
void pl19_sp5();
void pl19_sp5(PLW *wk) {
    pl19_sp5_tbl__598[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_sp50);

void pl19_sp51();
void pl19_sp51(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl_char_set(wk, 2, wk->unk_142 + 0x2F);
        return;
    }
    pl_char_move(wk);
    if (wk->frm_03 == 2) {
        wk->frm_03 = 0;
    }
}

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

void pl19_sp71();
void pl19_sp71(PLW *wk) {
    if (wk->frm_03 == 2) {
        wk->step += 1;
        wk->unk_1A3[1] = 1;
        pl_spcom_ef(wk, 0x30, 0x58);
    }
    pl_char_move(wk);
}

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

void pl19_sp73();
void pl19_sp73(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl_char_set(wk, 2, 0x23);
        pl_rate_add_x(wk);
        wk->unk_1DE[2] = 0;
        return;
    }
    pl_char_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_sp74);

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_sp77);

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_sp78);

void pl19_sp79();
void pl19_sp79(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        wk->unk_1B6 = ((s8) wk->unk_1B6 + 1) & 1;
        wk->dir = (s8) wk->unk_1B6;
        pl_char_set(wk, 2, 0x2B);
        return;
    }
    pl_char_move(wk);
}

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

void pl19_sp91();
void pl19_sp91(PLW *wk) {
    if (wk->frm_03 == 2) {
        wk->step += 1;
        wk->unk_1A3[1] = 1;
        pl_spcom_ef(wk, -0x2A, 0x76);
    }
    pl_char_move(wk);
}

void pl19_sp92();
void pl19_sp92(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->unk_1A3[1] = 0;
        super_time_set(wk);
    }
    if (wk->frm_03 == 3) {
        wk->frm_03 = 2;
    }
}

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_sp93);

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_sp94);

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_sp95);

void pl19_sp97();
void pl19_sp97(PLW *wk) {
    pl_rate_add();
    if (wk->unk_094 <= 0) {
        wk->step = 5;
        wk->unk_090 = 0x10000;
        wk->unk_098 = 0;
        rate_x_dir(wk);
    }
    pl_char_move(wk);
}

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

void pl19_spb1();
void pl19_spb1(PLW *wk) {
    if (wk->frm_03 == 0) {
        wk->unk_157 = 1;
        pl_rate_dir();
        if (wk->unk_094 <= 0) {
            wk->step += 1;
            wk->unk_090 = 0x8000;
            pl_char_set(wk, 2, 0x3A);
        }
    }
    pl_char_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_spb2);

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_nage);

void pl19_nage0();
void pl19_nage0(PLW *wk) {
    wk->step += 1;
    if (wk->unk_1DA[2] == 0) {
        pl_char_set(wk, 2, 0x37);
        return;
    }
    wk->dir = (wk->dir + 1) & 1;
    wk->unk_1B6 = ((s8) wk->unk_1B6 + 1) & 1;
    pl_char_set(wk, 2, 0x38);
}

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_nage1);

void pl19_nage2();
void pl19_nage2(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        if (wk->unk_1DA[2] != 0) {
            wk->dir = (wk->dir + 1) & 1;
        }
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl19", pl19_jnage0);

void pl19_jnage1();
void pl19_jnage1(PLW *wk) {
    pl_jump_sub();
    if (land_pos_ck((s32) wk) == 1) {
        land_pos_set(wk);
        wk->unk_157 = 0;
        pl_to_normal(wk);
        return;
    }
    pl_char_move(wk);
}
