#include "common.h"
#include "plw.h"
#include "m2c.h"
extern void (*pl1b_sp0_tbl__478[])();
void pl1b_sp0();
void pl1b_win0();
void pl1b_sp90();
void pl1b_win3();
void em1b_special();

extern s8 stage_type;
void pl1b_init();
void pl1b_init(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    efct1b_set();
    if (temp_s0->unk_001 == 0x10) {
        if (stage_type != 1) {
            if (stage_type == 2) {
                goto block_4;
            }
        } else {
block_4:
            pls1b_set(wk, 7);
        }
    }
}

extern void (*pl1b_win_tbl__47[])();
void pl1b_win();
void pl1b_win(PLW *wk) {
    pl1b_win_tbl__47[wk->step]();
}

void pl1b_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->unk_1B6;
    pl_char_set(wk, 0, 0);
}

void pl1b_win1();
void pl1b_win1(PLW *wk) {
    if (Sys->unk_125 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_win2);

void pl1b_win3(PLW *wk) {
    score_wait_wait(wk);
}

extern void (*pl1b_appear_tbl__87[2])();
void pl1b_appear();
void pl1b_appear(PLW *wk) {
    pl1b_appear_tbl__87[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_appear0);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_appear1);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_atck);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_nml_p00);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_nml_k00);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_nml_k02);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_nml_k03);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_sit_p00);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_sit_k00);

void pl1b_jatck00();
void pl1b_jatck00(PLW *wk) {
    wk->step += 1;
    wk->unk_094 = -0x40000;
    wk->unk_09C = 0;
    wk->unk_098 = 0;
    if (wk->dir != 0) {
        wk->unk_090 = 0x40000;
    } else {
        wk->unk_090 = -0x40000;
    }
    pl1b_jatck01(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_jatck01);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_jatck02);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_jatck_set);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_special_ck);

INCLUDE_ASM("asm/nonmatchings/pl1b", cmd_gc1b_ck);

INCLUDE_ASM("asm/nonmatchings/pl1b", com_sp_denei_ck);

INCLUDE_ASM("asm/nonmatchings/pl1b", com_sp_raikou1_ck);

INCLUDE_ASM("asm/nonmatchings/pl1b", com_sp_raijin2_ck);

INCLUDE_ASM("asm/nonmatchings/pl1b", com_sp_raijin1_ck);

INCLUDE_ASM("asm/nonmatchings/pl1b", com_sp_koma_ck);

INCLUDE_ASM("asm/nonmatchings/pl1b", com_sp_iaigeri_ck);

INCLUDE_ASM("asm/nonmatchings/pl1b", com_3dan_ck);

INCLUDE_ASM("asm/nonmatchings/pl1b", com_sp_inazuma_ck);

INCLUDE_ASM("asm/nonmatchings/pl1b", com_sp_core_ck);

INCLUDE_ASM("asm/nonmatchings/pl1b", com_sp_elect_ck);

INCLUDE_ASM("asm/nonmatchings/pl1b", com_sp_provoke_ck_00221690);

INCLUDE_ASM("asm/nonmatchings/pl1b", em1b_special_ck);

void em1b_special(PLW *wk) {
    pl1b_special(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_special);

void pl1b_sp0(PLW *wk) {
    pl1b_sp0_tbl__478[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_sp00);

M2C_UNK pshl1b_set(PLW *, M2C_UNK);
void pl1b_sp01();
void pl1b_sp01(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 != 0) {
        wk->step += 1;
        pshl1b_set(wk, 0);
    }
}

void pl1b_sp02();
void pl1b_sp02(PLW *wk) {
    pl_char_move(wk);
    if (M2C_FIELD(wk, s32 *, 0x14) == 0) {
        wk->step += 1;
        pl_char_set(wk, 2, wk->unk_142 + 0x42);
    }
}

extern void (*pl1b_sp1_tbl__499[])();
void pl1b_sp1();
void pl1b_sp1(PLW *wk) {
    pl1b_sp1_tbl__499[wk->step]();
}

void pl1b_sp10();
void pl1b_sp10(PLW *wk) {
    wk->step += 1;
    wk->unk_195[3] = 1;
    super_add(wk, 4);
    pl_char_set(wk, 2, 5);
    pls1b_set(wk, 0xA);
}

void pl1b_sp11();
void pl1b_sp11(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 != 0) {
        wk->step += 1;
        pshl1b_set(wk, 1);
    }
}

void pl1b_sp12();
void pl1b_sp12(PLW *wk) {
    pl_char_move(wk);
    if (M2C_FIELD(wk, s32 *, 0x14) == 0) {
        wk->step += 1;
        pl_char_set(wk, 2, wk->unk_142 + 0x45);
    }
}

extern void (*pl1b_sp2_tbl__520[])();
void pl1b_sp2();
void pl1b_sp2(PLW *wk) {
    pl1b_sp2_tbl__520[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_sp20);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_sp21);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_sp22);

void pl1b_sp23();
void pl1b_sp23(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->unk_157 = 1;
        CpSnd_pl_vo_Req(wk, 0x28);
        pl_rate_add_y(wk);
    }
}

void pl1b_sp24();
void pl1b_sp24(PLW *wk) {
    pl_char_move(wk);
    pl_rate_add_y(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->unk_157 = 0;
        land_pos_set(wk);
        wk->unk_09C = 0;
        wk->unk_094 = 0;
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, 2, wk->unk_142 + 0x4B);
    }
}

extern void (*pl1b_sp3_tbl__564[])();
void pl1b_sp3();
void pl1b_sp3(PLW *wk) {
    pl1b_sp3_tbl__564[wk->step]();
}

void pl1b_sp30();
void pl1b_sp30(PLW *wk) {
    wk->step += 1;
    wk->unk_195[3] = 1;
    combo_calc();
    pl_char_set(wk, 2, wk->unk_142 + 0xB);
    pls1b_set(wk, 0xB);
}

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_sp31);

void pl1b_sp32();
void pl1b_sp32(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 == 0) {
        wk->step += 1;
        wk->unk_1A3[1] = 0;
        super_time_set(wk);
        M2C_FIELD(wk, s16 *, 0x1FC) = (s16) ((wk->unk_142 + 1) * 4);
    }
}

void pl1b_sp33();
void pl1b_sp33(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 != 0) {
        wk->step += 1;
        wk->frm_02 = 0;
        pshl1b_set(wk, 2);
    }
}

void pl1b_sp34();
void pl1b_sp34(PLW *wk) {
    pl_char_move(wk);
    if (M2C_FIELD(wk, s32 *, 0x14) == 0) {
        wk->step += 1;
        pl_char_set(wk, 2, 0xE);
    }
}

extern void (*pl1b_sp4_tbl__597[])();
void pl1b_sp4();
void pl1b_sp4(PLW *wk) {
    pl1b_sp4_tbl__597[wk->step]();
}

void pl1b_sp40();
void pl1b_sp40(PLW *wk) {
    wk->step += 1;
    wk->unk_195[3] = 1;
    combo_calc();
    pl_char_set(wk, 2, wk->unk_142 + 0xF);
    pls1b_set(wk, 0xC);
}

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_sp41);

void pl1b_sp42();
void pl1b_sp42(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 == 0) {
        wk->step += 1;
        wk->unk_1A3[1] = 0;
        super_time_set(wk);
        M2C_FIELD(wk, s16 *, 0x1FC) = (s16) ((wk->unk_142 + 1) * 4);
    }
}

void pl1b_sp43();
void pl1b_sp43(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 != 0) {
        wk->step += 1;
        wk->frm_02 = 0;
        pshl1b_set(wk, 3);
    }
}

void pl1b_sp44();
void pl1b_sp44(PLW *wk) {
    pl_char_move(wk);
    if (M2C_FIELD(wk, s32 *, 0x14) == 0) {
        wk->step += 1;
        pl_char_set(wk, 2, 0x12);
    }
}

extern void (*pl1b_sp5_tbl__630[2])();
void pl1b_sp5();
void pl1b_sp5(PLW *wk) {
    pl1b_sp5_tbl__630[wk->step]();
}

void pl1b_sp50();
void pl1b_sp50(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    wk->step += 1;
    wk->unk_1AF = 0;
    wk->unk_1B7 = 0;
    provoke_gauge_up();
    if ((u8) temp_s0->unk_1DE[3] == 0) {
        pl_char_set(wk, 2, 0x13);
        return;
    }
    pl_char_set(wk, 2, 0x14);
}

extern void (*pl1b_sp6_tbl__642[])();
void pl1b_sp6();
void pl1b_sp6(PLW *wk) {
    pl1b_sp6_tbl__642[wk->step]();
}

void pl1b_sp60();
void pl1b_sp60(PLW *wk) {
    wk->step += 1;
    wk->unk_1B7 = 0;
    M2C_FIELD(wk, s16 *, 0x1FC) = (s16) ((wk->unk_142 + 1) * 2);
    super_add(wk, 4);
    pl_char_set(wk, 2, wk->unk_142 + 0x15);
}

s32 cmd_KKK_check();
void pl1b_sp61();
void pl1b_sp61(PLW *wk) {
    s16 temp_v0;

    if (cmd_KKK_check() == 1) {
        M2C_FIELD(wk, s16 *, 0x1FC) = 1;
    }
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        temp_v0 = M2C_FIELD(wk, s16 *, 0x1FC) - 1;
        M2C_FIELD(wk, s16 *, 0x1FC) = temp_v0;
        if ((s16) temp_v0 == 0) {
            wk->step += 1;
            pl_char_set(wk, 2, wk->unk_142 + 0x18);
        }
    }
    pl_char_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_sp62);

extern void (*pl1b_sp7_tbl__674[])();
void pl1b_sp7();
void pl1b_sp7(PLW *wk) {
    wk->unk_19B[1] = 1;
    pl1b_sp7_tbl__674[wk->step]();
}

M2C_UNK combo_calc();
void pl1b_sp70();
void pl1b_sp70(PLW *wk) {
    wk->step += 1;
    wk->unk_01C[6] = wk->dir;
    combo_calc();
    pl_char_set(wk, 2, 0x1B);
}

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_sp71);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_sp72);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_sp73);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_sp74);

void pl1b_sp75();
void pl1b_sp75(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        if (wk->unk_153 == 1) {
            pl_char_set(wk, 2, 0x1E);
            catch_out(wk, wk->unk_142 + 0x4E);
            return;
        }
        pl_char_set(wk, 2, 0x1F);
    }
}

void pl1b_sp76();
void pl1b_sp76(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl_char_set(wk, 2, 0x20);
    }
}

extern void (*pl1b_sp8_tbl__742[])();
void pl1b_sp8();
void pl1b_sp8(PLW *wk) {
    pl1b_sp8_tbl__742[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_sp80);

void pl1b_sp81();
void pl1b_sp81(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->unk_157 = 1;
        ef_jmp_set(wk);
        pl_rate_add_y(wk);
    }
}

void pl1b_sp82();
void pl1b_sp82(PLW *wk) {
    pl_char_move(wk);
    pl_rate_add_y(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->unk_157 = 0;
        land_pos_set(wk);
        wk->unk_09C = 0;
        wk->unk_094 = 0;
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, 2, wk->unk_142 + 0x48);
    }
}

extern void (*pl1b_sp9_tbl__767[])();
void pl1b_sp9();
void pl1b_sp9(PLW *wk) {
    pl1b_sp9_tbl__767[wk->step]();
}

void pl1b_sp90(PLW *wk) {
    wk->step = 1;
    wk->unk_1AF = 0;
    pl_char_set(wk, 2, wk->unk_142 + 0x24);
}

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_sp91);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_sp92);

extern void (*pl1b_spa_tbl__798[])();
void pl1b_spa();
void pl1b_spa(PLW *wk) {
    pl1b_spa_tbl__798[wk->step]();
}

void pl1b_spa0();
void pl1b_spa0(PLW *wk) {
    wk->step += 1;
    wk->unk_1AF = 0;
    combo_calc();
    pl_char_set(wk, 2, wk->unk_142 + 0x2D);
}

void pl1b_spa1();
void pl1b_spa1(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        wk->step += 1;
        wk->unk_1A3[1] = 1;
        if (wk->unk_142 == 2) {
            pl_spcom_ef(wk, 0, 0x41);
            return;
        }
        pl_spcom_ef(wk, 0x17, 0x4C);
    }
}

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_spa2);

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_spa3);

void pl1b_spa4();
void pl1b_spa4(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    pl_char_move(wk);
    catch_hosei0(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        wk->step += 1;
        catch_out(wk, wk->unk_142 + 0x3C);
        temp_s0->unk_189[1] = 0;
    }
}

extern void (*pl1b_spb_tbl__850[])();
void pl1b_spb();
void pl1b_spb(PLW *wk) {
    pl1b_spb_tbl__850[wk->step]();
}

void pl1b_spb0();
void pl1b_spb0(PLW *wk) {
    wk->step += 1;
    wk->unk_01C[6] = wk->dir;
    pl_char_set(wk, 2, 0x3B);
    wk->unk_094 = 0x58000;
    wk->unk_09C = -0x4800;
    pls1b_set(wk, 6);
    ef_jmp_set(wk);
}

M2C_UNK pl_rate_add_y(PLW *);
void pl1b_spb1();
void pl1b_spb1(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->unk_157 = 1;
        pl_rate_add_y(wk);
    }
}

void pl1b_spb2();
void pl1b_spb2(PLW *wk) {
    pl_char_move(wk);
    pl_rate_add_y(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->unk_157 = 0;
        land_pos_set(wk);
        wk->unk_09C = 0;
        wk->unk_094 = 0;
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, 2, 0x4E);
    }
}

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_nage);

void pl1b_nage0();
void pl1b_nage0(PLW *wk) {
    if (wk->unk_1DA[2] == 0) {
        wk->step = 2;
        wk->dir ^= 1;
        pl_char_set(wk, 2, 0x37);
        return;
    }
    wk->step = 6;
    pl_char_set(wk, 2, 0x36);
}

M2C_UNK pls1b_set(PLW *, M2C_UNK);
void pl1b_nage2();
void pl1b_nage2(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->frm_03 = 0;
        pls1b_set(wk, 8);
    }
}

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_nage3);

void pl1b_nage4();
void pl1b_nage4(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 != 0) {
        wk->frm_02 = 0;
        CpSnd_cm_vo_Req(wk, 0x34);
        ef_gr_set(wk, 0, 0);
        ef_sp_gr_hit_set(wk, 0x20, 0);
    }
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        wk->step += 1;
        catch_out(wk, 0x38);
    }
}

void pl1b_nage5();
void pl1b_nage5(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        wk->step = 7;
        wk->dir ^= 1;
    }
}

void pl1b_nage6();
void pl1b_nage6(PLW *wk) {
    if (wk->frm_02 != 0) {
        wk->frm_02 = 0;
        ef_phit_set(wk, -0x3E, 0x4C);
    }
    if (wk->frm_03 != 0) {
        wk->step += 1;
        catch_out(wk, 0x37);
    }
    pl_char_move(wk);
}

M2C_UNK ok_catch();
void pl1b_jnage0();
void pl1b_jnage0(PLW *wk) {
    ok_catch();
    wk->step = 2;
    pl_char_set(wk, 2, 0x38);
}

void pl1b_jnage1();
void pl1b_jnage1(PLW *wk) {
    pl_jump_sub();
    if (land_pos_ck((s32) wk) == 1) {
        land_pos_set(wk);
        wk->unk_157 = 0;
        ef_gr_set(wk, 0, 0);
        pl_to_normal(wk);
        return;
    }
    pl_char_move(wk);
}

void pl1b_jnage2();
void pl1b_jnage2(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        if (wk->unk_094 > 0) {
            wk->unk_094 = 0;
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_jnage3);

void pl1b_jnage4();
void pl1b_jnage4(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        wk->step += 1;
        catch_out(wk, 0x3A);
        temp_s0->unk_140 = 1;
    }
}

INCLUDE_ASM("asm/nonmatchings/pl1b", pl1b_jnage5);

void pl1b_jnage6();
void pl1b_jnage6(PLW *wk) {
    pl_char_move(wk);
    pl_rate_add(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        land_pos_set(wk);
        wk->unk_157 = 0;
        ef_gr_set(wk, 0x10, 0);
        CpSnd_cm_vo_Req(wk, 0x40);
        pl_char_set(wk, 2, 0x3A);
    }
}
