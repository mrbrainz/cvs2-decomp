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

M2C_UNK efct2c_set();
M2C_UNK pls2c_set(PLW *, M2C_UNK, M2C_UNK);
void pl2c_init();
void pl2c_init(PLW *wk) {
    efct2c_set();
    pls2c_set(wk, 4, 0);
}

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

void pl2c_win1();
void pl2c_win1(PLW *wk) {
    if (Sys->unk_125 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_win2);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_win3);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_win4);

extern void (*pl2c_appear_tbl__98[])();
extern void (*vs02_appear_tbl__99[])();
void pl2c_appear();
void pl2c_appear(PLW *wk) {
    if (wk->opp->unk_001 == 2) {
        vs02_appear_tbl__99[wk->step]();
        return;
    }
    pl2c_appear_tbl__98[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_appear0);

extern void (*pl2c_appear_mov_tbl__121[])();
void pl2c_appear1();
void pl2c_appear1(PLW *wk) {
    if (Sys->unk_13F[3] == 0) {
        pl2c_appear_mov_tbl__121[wk->unk_01C[4]]();
    }
}

void pl2c_appear2();
void pl2c_appear2(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 = 1;
        wk->unk_005 = 0;
        wk->unk_006 = 0;
        wk->step = 0;
        wk->unk_1B4[0] = 0;
        wk->unk_01C[4] = 0;
        M2C_FIELD(wk, s16 *, 0x1C) = 0;
        M2C_FIELD(wk, s16 *, 0x1E) = 0;
        pl_char_set(wk, 0, 0);
        return;
    }
    pl_char_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_appear00);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_appear10);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_appear20);

void vs02_appear0_00255BF0();
void vs02_appear0_00255BF0(PLW *wk) {
    wk->step += 1;
    M2C_FIELD(wk, s16 *, 0x1C) = 0;
    wk->unk_098 = 0;
    wk->unk_090 = 0;
    wk->unk_094 = 0x40000;
    wk->unk_09C = -0x4000;
    pl_char_set(wk, 0, 0x54);
}

INCLUDE_ASM("asm/nonmatchings/pl2c", vs02_appear1_00255C30);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_atck);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_nml_p00);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_nml_p02);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_nml_p03);

void pl2c_nml_p04();
void pl2c_nml_p04(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_nml_p05);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_nml_p06);

void pl2c_nml_p07();
void pl2c_nml_p07(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
        return;
    }
    if (wk->unk_153 != 0) {
        wk->unk_153 = 0;
        wk->unk_1DA[0] = 6;
    }
}

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_nml_k00);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_nml_k02);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_nml_k03);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_nml_k04);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_nml_k05);

void pl2c_nml_k06();
void pl2c_nml_k06(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    pl_atck_move();
    if ((wk->unk_153 != 0) && (wk->unk_159 == 1)) {
        temp_s0->unk_183 = 0;
        wk->unk_157 = 1;
        pl_jump_set(wk);
    }
}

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

void pl2c_sp22();
void pl2c_sp22(PLW *wk) {
    pl_jump_sub();
    if (wk->unk_094 < 0) {
        wk->step += 1;
        pl_char_set(wk, 2, wk->unk_142 + 9);
        return;
    }
    pl_char_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_sp23);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_sp24);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_sp25);

M2C_UNK pl_to_sit(PLW *);
void pl2c_sp26();
void pl2c_sp26(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_sit(wk);
    }
}

extern void (*pl2c_sp3_tbl__798[2])();
void pl2c_sp3();
void pl2c_sp3(PLW *wk) {
    pl2c_sp3_tbl__798[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_sp30);

void pl2c_sp31();
void pl2c_sp31(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags == 1) {
        wk->frm_flags = 0;
        cam_shake_set(0U);
    }
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}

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

M2C_UNK combo_calc();
void pl2c_sp50();
void pl2c_sp50(PLW *wk) {
    wk->step += 1;
    combo_calc();
    pl_char_set(wk, 2, wk->unk_142 + 0x16);
}

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_sp51);

void pl2c_sp52();
void pl2c_sp52(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->unk_1A3[1] = 0;
        super_time_set(wk);
        wk->unk_090 = 0x140000;
        wk->unk_098 = 0;
    }
}

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_sp53);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_sp54);

extern void (*pl2c_sp6_tbl__892[])();
void pl2c_sp6();
void pl2c_sp6(PLW *wk) {
    pl2c_sp6_tbl__892[wk->step]();
}

void pl2c_sp60();
void pl2c_sp60(PLW *wk) {
    wk->step += 1;
    wk->unk_142 = 2;
    combo_calc();
    pl_char_set(wk, 2, 0x1C);
}

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_sp61);

void pl2c_sp62();
void pl2c_sp62(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->unk_1A3[1] = 0;
        super_time_set(wk);
        wk->unk_090 = 0x140000;
        wk->unk_098 = 0;
    }
}

void pl2c_sp63();
void pl2c_sp63(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        temp_s0->unk_183 = 0;
        pl_to_normal(wk);
        return;
    }
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        pl_rate_dir_x(wk);
    }
}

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

M2C_UNK combo_calc();
void pl2c_sp80();
void pl2c_sp80(PLW *wk) {
    wk->step += 1;
    combo_calc();
    pl_char_set(wk, 2, 0x1F);
}

void pl2c_sp81();
void pl2c_sp81(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->unk_1A3[1] = 1;
        pl_spcom_ef(wk, 0x20, 0x60);
        CpSnd_pl_vo_Req(wk, 0x20);
    }
    pl_char_move(wk);
}

M2C_UNK pshl2c_set(PLW *, M2C_UNK);
void pl2c_sp82();
void pl2c_sp82(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->unk_1A3[1] = 0;
        super_time_set(wk);
        pshl2c_set(wk, 0);
    }
}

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

void pl2c_sp90();
void pl2c_sp90(PLW *wk) {
    wk->step += 1;
    wk->unk_142 = 2;
    combo_calc();
    pl_char_set(wk, 2, 0x20);
}

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_sp91);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_sp92);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_sp93);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_sp94);

void pl2c_sp95();
void pl2c_sp95(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}

void pl2c_sp96();
void pl2c_sp96(PLW *wk) {
    if (M2C_FIELD(M2C_FIELD(wk, void **, 0x3AC), s16 *, 0x42) == M2C_FIELD(wk, s16 *, 0x20E)) {
        wk->step += 1;
    }
}

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_sp97);

void pl2c_sp98();
void pl2c_sp98(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 1) {
        pl_rate_add_x(wk);
        return;
    }
    wk->step += 1;
}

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

void pl2c_spa2();
void pl2c_spa2(PLW *wk) {
    pl_jump_sub();
    if (wk->unk_094 < 0) {
        wk->step += 1;
        pl_char_set(wk, 2, 0x25);
        return;
    }
    pl_char_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_spa3);

INCLUDE_ASM("asm/nonmatchings/pl2c", pl2c_nage);

void pl2c_nage0();
void pl2c_nage0(PLW *wk) {
    wk->step += 1;
    if (wk->unk_1DA[2] == 0) {
        pl_char_set(wk, 2, 2);
        return;
    }
    wk->dir ^= 1;
    pl_char_set(wk, 2, 1);
}

void pl2c_nage1();
void pl2c_nage1(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    if (wk->frm_03 != 0) {
        wk->step += 1;
        if (wk->unk_1DA[2] == 0) {
            catch_out(wk, 0x31);
            temp_s0->unk_240[9] = 0;
            return;
        }
        catch_out(wk, 0x30);
        return;
    }
    pl_char_move(wk);
}

void pl2c_nage2();
void pl2c_nage2(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}
