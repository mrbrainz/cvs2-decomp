#include "common.h"
#include "plw.h"
#include "m2c.h"
void vs23_appear0();
void vs15_appear0();
void pl27_win0();
void pl27_sp20();
extern void (*pl27_sp0_tbl__474[])();
void pl27_sp0();
void pl27_win3();
void pl27_sit_p01();
void pl27_sit_k01();
void pl27_nml_p01();
s32 pl_atck_move();
void pl27_nml_k01();
void em27_special();

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_init);

extern void (*pl27_win_tbl__42[])();
void pl27_win();
void pl27_win(PLW *wk) {
    pl27_win_tbl__42[wk->step]();
}

void pl27_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->unk_1B6;
    pl_char_set(wk, 0, 0);
}

void pl27_win1();
void pl27_win1(PLW *wk) {
    if (Sys->unk_125 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

extern u8 win_chr_tbl__57_00390D50[];
void pl27_win2();
void pl27_win2(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 0, *((u8 *)win_chr_tbl__57_00390D50 + wk->unk_1D9) + 0x2C);
}

void pl27_win3(PLW *wk) {
    score_wait_wait(wk);
}

extern void (*pl27_appear_tbl__66[])();
extern void (*vs15_appear_tbl__67[])();
extern void (*vs23_appear_tbl__68[])();
void pl27_appear();
void pl27_appear(PLW *wk) {
    s8 temp_v1;

    temp_v1 = wk->opp->unk_001;
    if (temp_v1 == 0x15) {
        vs15_appear_tbl__67[wk->step]();
        return;
    }
    if (temp_v1 == 0x23) {
        vs23_appear_tbl__68[wk->step]();
        return;
    }
    pl27_appear_tbl__66[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_appear0);

void pl27_appear1();
void pl27_appear1(PLW *wk) {
    s32 temp_v0;

    if (Sys->unk_13F[3] == 0) {
        wk->step += 1;
        temp_v0 = Rnd() & 1;
        switch (temp_v0) {                          /* irregular */
        case 0:
            pl_speech(wk, 0);
            break;
        case 1:
            pl_speech(wk, 1);
            break;
        }
        pl_char_move(wk);
    }
}

void pl27_appear2();
void pl27_appear2(PLW *wk) {
    s32 temp_a0;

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
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        M2C_FIELD(wk, s16 *, 0x1FC) = 0x5A;
        temp_a0 = Rnd() & 1;
        switch (temp_a0) {                          /* irregular */
        case 0:
            pl_speech(wk, 5);
            return;
        case 1:
            pl_speech(wk, 6);
            break;
        }
    }
}

void pl27_appear3();
void pl27_appear3(PLW *wk) {
    s16 temp_v1;

    pl_char_move(wk);
    temp_v1 = M2C_FIELD(wk, s16 *, 0x1C) - 1;
    M2C_FIELD(wk, s16 *, 0x1C) = temp_v1;
    if ((s16) temp_v1 <= 0) {
        wk->unk_004 = 1;
        wk->unk_005 = 0;
        wk->unk_006 = 0;
        wk->step = 0;
        wk->unk_1B4[0] = 0;
        pl_char_set(wk, 0, 0);
    }
}

void pl27_appear4();
void pl27_appear4(PLW *wk) {
    s16 temp_v1;

    pl_char_move(wk);
    temp_v1 = M2C_FIELD(wk, s16 *, 0x1C) - 1;
    M2C_FIELD(wk, s16 *, 0x1C) = temp_v1;
    if ((s16) temp_v1 == 0) {
        wk->step += 1;
        pl_char_set(wk, 0, 0x52);
    }
}

void pl27_appear5();
void pl27_appear5(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 = 1;
        wk->unk_005 = 0;
        wk->unk_006 = 0;
        wk->step = 0;
        wk->unk_1B4[0] = 0;
        pl_char_set(wk, 0, 0);
    }
}

void vs15_appear0(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 0, 0x50);
}

void vs15_appear1();
void vs15_appear1(PLW *wk) {
    if (Sys->unk_13F[3] == 0) {
        wk->step += 1;
        pl_char_move(wk);
    }
}

void vs15_appear2();
void vs15_appear2(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 = 1;
        wk->unk_005 = 0;
        wk->unk_006 = 0;
        wk->step = 0;
        wk->unk_1B4[0] = 0;
        pl_char_set(wk, 0, 0);
        return;
    }
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        pl_speech(wk, 4);
    }
    pl_char_move(wk);
}

void vs23_appear0(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 0, 0x53);
}

INCLUDE_ASM("asm/nonmatchings/pl27", vs23_appear1);

void vs23_appear2();
void vs23_appear2(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        M2C_FIELD(wk, s16 *, 0x1C) = 0;
        pl_char_set(wk, 0, 0);
        return;
    }
    pl_char_move(wk);
}

void vs23_appear3();
void vs23_appear3(PLW *wk) {
    s16 temp_v1;

    pl_char_move(wk);
    temp_v1 = M2C_FIELD(wk, s16 *, 0x1C) - 1;
    M2C_FIELD(wk, s16 *, 0x1C) = temp_v1;
    if ((s16) temp_v1 <= 0) {
        wk->step += 1;
        pl_char_set(wk, 2, 0);
    }
}

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_atck);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_nml_p00);

void pl27_nml_p01(PLW *wk) {
    pl_atck_move();
}

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_nml_p02);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_nml_k00);

void pl27_nml_k01(PLW *wk) {
    pl_atck_move();
}

void pl27_nml_k02();
void pl27_nml_k02(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 != 0) {
        pl_rate_add_x(wk);
    }
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sit_p00);

void pl27_sit_p01(PLW *wk) {
    pl_atck_move();
}

M2C_UNK pl_rate_dir_x(PLW *);
M2C_UNK pl_to_sit(PLW *);
void pl27_sit_p02();
void pl27_sit_p02(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        pl_rate_dir_x(wk);
    }
    if ((s8) wk->frm_flags < 0) {
        pl_to_sit(wk);
    }
}

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sit_k00);

void pl27_sit_k01(PLW *wk) {
    pl_atck_move();
}

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_jatck_set);

s32 cmd_funsai_ck(s32);
M2C_UNK cmd_gc27_ck(s32);
s32 cmd_hakai_ck(s32);
s32 cmd_hisyo_ck_00247F40(s32);
s32 cmd_kaiten_ck_00247CE0(s32);
s32 cmd_kuretu_ck(s32);
s32 cmd_provoke_ck_00248090(s32);
s32 cmd_sippu_ck_00247E90(s32);
s32 cmd_sp_bousou_ck(s32);
s32 cmd_sp_sinku_ck();
void pl27_special_ck();
void pl27_special_ck(s32 arg0) {
    if ((cmd_sp_sinku_ck() == 0) && (cmd_sp_bousou_ck(arg0) == 0) && (cmd_hakai_ck(arg0) == 0) && (cmd_funsai_ck(arg0) == 0) && (cmd_sippu_ck_00247E90(arg0) == 0) && (cmd_hisyo_ck_00247F40(arg0) == 0) && (cmd_kuretu_ck(arg0) == 0) && (cmd_kaiten_ck_00247CE0(arg0) == 0) && (cmd_provoke_ck_00248090(arg0) == 0)) {
        cmd_gc27_ck(arg0);
    }
}

INCLUDE_ASM("asm/nonmatchings/pl27", cmd_sp_sinku_ck);

INCLUDE_ASM("asm/nonmatchings/pl27", cmd_sp_bousou_ck);

INCLUDE_ASM("asm/nonmatchings/pl27", cmd_kaiten_ck_00247CE0);

INCLUDE_ASM("asm/nonmatchings/pl27", cmd_funsai_ck);

INCLUDE_ASM("asm/nonmatchings/pl27", cmd_hakai_ck);

INCLUDE_ASM("asm/nonmatchings/pl27", cmd_sippu_ck_00247E90);

INCLUDE_ASM("asm/nonmatchings/pl27", cmd_hisyo_ck_00247F40);

INCLUDE_ASM("asm/nonmatchings/pl27", cmd_kuretu_ck);

INCLUDE_ASM("asm/nonmatchings/pl27", cmd_provoke_ck_00248090);

INCLUDE_ASM("asm/nonmatchings/pl27", cmd_gc27_ck);

INCLUDE_ASM("asm/nonmatchings/pl27", em27_special_ck);

void em27_special(PLW *wk) {
    pl27_special(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_special);

void pl27_sp0(PLW *wk) {
    pl27_sp0_tbl__474[wk->step]();
}

void pl27_sp00();
void pl27_sp00(PLW *wk) {
    wk->step += 1;
    M2C_FIELD(wk, s16 *, 0x1C) = (s16) ((wk->unk_142 * 2) + 4);
    M2C_FIELD(wk, s16 *, 0x1E) = 0x1F;
    super_add(wk, 4);
    pl_char_set(wk, 2, wk->unk_142 + 3);
}

M2C_UNK pshl27_set(PLW *, M2C_UNK);
void pl27_sp01();
void pl27_sp01(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->unk_090 = 0x8000;
        pshl27_set(wk, 1);
    }
}

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp02);

extern void (*pl27_sp1_tbl__507[2])();
void pl27_sp1();
void pl27_sp1(PLW *wk) {
    pl27_sp1_tbl__507[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp10);

void pl27_sp11();
void pl27_sp11(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
        return;
    }
    if (wk->frm_03 != 0) {
        pl_rate_add_x(wk);
    }
}

extern void (*pl27_sp2_tbl__530[])();
void pl27_sp2();
void pl27_sp2(PLW *wk) {
    pl27_sp2_tbl__530[wk->step]();
}

void pl27_sp20(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 2, 0xB);
}

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp21);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp22);

M2C_UNK pl_to_sit();
void pl27_sp23();
void pl27_sp23(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_sit();
        return;
    }
    pl_char_move(wk);
}

extern void (*pl27_sp3_tbl__568[2])();
void pl27_sp3();
void pl27_sp3(PLW *wk) {
    pl27_sp3_tbl__568[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp30);

extern void (*pl27_sp4_tbl__577[2])();
void pl27_sp4();
void pl27_sp4(PLW *wk) {
    pl27_sp4_tbl__577[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp40);

extern void (*pl27_sp5_tbl__586[2])();
void pl27_sp5();
void pl27_sp5(PLW *wk) {
    pl27_sp5_tbl__586[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp50);

extern void (*pl27_sp6_tbl__595[])();
void pl27_sp6();
void pl27_sp6(PLW *wk) {
    pl27_sp6_tbl__595[wk->step]();
}

M2C_UNK combo_calc();
void pl27_sp60();
void pl27_sp60(PLW *wk) {
    wk->step += 1;
    combo_calc();
    pl_char_set(wk, 2, 0x14);
}

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp61);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp62);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp63);

void pl27_sp64();
void pl27_sp64(PLW *wk) {
    pl_char_move(wk);
    pl_jump_sub(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        land_pos_set(wk);
        wk->unk_157 = 0;
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, 2, 0x16);
    }
}

void pl27_sp65();
void pl27_sp65(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp66);

void pl27_sp67();
void pl27_sp67(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        pl_rate_dir_x(wk);
    }
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}

void pl27_sp68();
void pl27_sp68(PLW *wk) {
    pl_char_move(wk);
    pl_jump_sub(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step = 5;
        land_pos_set(wk);
        wk->unk_157 = 0;
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, 2, 0x17);
    }
}

void pl27_sp69();
void pl27_sp69(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}

void pl27_sp6a();
void pl27_sp6a(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        pl_rate_dir_x(wk);
    }
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp6b);

void pl27_sp6c();
void pl27_sp6c(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}

extern void (*pl27_sp7_tbl__719[])();
void pl27_sp7();
void pl27_sp7(PLW *wk) {
    pl27_sp7_tbl__719[wk->step]();
}

void pl27_sp70();
void pl27_sp70(PLW *wk) {
    wk->step += 1;
    combo_calc();
    pl_char_set(wk, 2, 0xF);
}

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp71);

M2C_UNK super_time_set(PLW *);
void pl27_sp72();
void pl27_sp72(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->unk_1A3[1] = 0;
        super_time_set(wk);
        M2C_FIELD(wk, s16 *, 0x1C) = 0x78;
    }
}

void pl27_sp73();
void pl27_sp73(PLW *wk) {
    s16 temp_v1;

    pl_char_move(wk);
    temp_v1 = M2C_FIELD(wk, s16 *, 0x1C) - 1;
    M2C_FIELD(wk, s16 *, 0x1C) = temp_v1;
    if ((s16) temp_v1 == 0) {
        wk->step += 1;
        pl_char_set(wk, 2, 0x10);
    }
}

extern void (*pl27_sp8_tbl__746[2])();
void pl27_sp8();
void pl27_sp8(PLW *wk) {
    pl27_sp8_tbl__746[wk->step]();
}

M2C_UNK provoke_gauge_up();
void pl27_sp80();
void pl27_sp80(PLW *wk) {
    wk->step += 1;
    wk->unk_1AF = 0;
    wk->unk_1B7 = 0;
    provoke_gauge_up();
    pl_char_set(wk, 2, 0);
}

extern void (*pl27_sp9_tbl__755[2])();
void pl27_sp9();
void pl27_sp9(PLW *wk) {
    pl27_sp9_tbl__755[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp90);

void pl27_sp91();
void pl27_sp91(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        pl_rate_dir_x(wk);
    }
    if ((s8) wk->frm_flags < 0) {
        pl_to_sit(wk);
    }
}

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_nage);

void pl27_nage0();
void pl27_nage0(PLW *wk) {
    wk->step += 1;
    if (wk->unk_1DA[2] == 0) {
        pl_char_set(wk, 2, 1);
        return;
    }
    wk->dir = (s8) wk->unk_1B6;
    pl_char_set(wk, 2, 2);
}

void pl27_nage1();
void pl27_nage1(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    if (wk->frm_03 != 0) {
        wk->step += 1;
        if (wk->unk_1DA[2] == 0) {
            catch_out(wk, 0x20);
            ef_phit_set(wk, -0x50, 0x4C);
            return;
        }
        wk->unk_1EE[7] = -1;
        catch_out(wk, 0x21);
        temp_s0->unk_240[9] = 0;
        return;
    }
    pl_char_move(wk);
}

void pl27_nage2();
void pl27_nage2(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}
