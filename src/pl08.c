#include "common.h"
#include "plw.h"
#include "m2c.h"
extern void (*app_move_tbl__142[])();
void pl08_app_mov();
void s_barcelona_set();
void pl08_win0();
void pl08_spe0();
void pl08_sp60();
void kabe_jmp_set_R();
extern s32 scroll_work[];
void kabe_jmp_set_L();
void barcelona_set();
void type3_win03();
s32 pl_suki_move();
void pl08_sp25();
void em08_special();

extern void (*pl08_win_tbl__38[])();
void pl08_win();
void pl08_win(PLW *wk) {
    pl08_win_tbl__38[wk->step]();
}

void pl08_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->unk_1B6;
    pl_char_set(wk, 0, 0);
}

INCLUDE_ASM("asm/nonmatchings/pl08", pl08_win1);

extern void (*win_move_tbl__60[])();
void pl08_win2();
void pl08_win2(PLW *wk) {
    win_move_tbl__60[wk->unk_01C[4]]();
}

INCLUDE_ASM("asm/nonmatchings/pl08", type0_win_001DA560);

extern void (*type3_win_tbl__73[])();
void type3_win();
void type3_win(PLW *wk) {
    type3_win_tbl__73[(u8) wk->unk_3C7]();
}

void type3_win00();
void type3_win00(PLW *wk) {
    wk->unk_3C7 += 1;
    pl_char_set(wk, 0, 0x2F);
}

INCLUDE_ASM("asm/nonmatchings/pl08", type3_win01);

INCLUDE_ASM("asm/nonmatchings/pl08", type3_win02);

void type3_win03(PLW *wk) {
    score_wait_wait(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl08", type4_win);

M2C_UNK efct08_mask_set();
M2C_UNK efct08_nail_set(PLW *);
void pl08_init();
void pl08_init(PLW *wk) {
    wk->unk_3C0[0] = 1;
    wk->unk_3C0[1] = 1;
    wk->unk_195[1] = 1;
    efct08_mask_set();
    efct08_nail_set(wk);
}

extern void (*pl08_appear_tbl__114[2])();
void pl08_appear();
void pl08_appear(PLW *wk) {
    pl08_appear_tbl__114[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl08", pl08_app_int);

void pl08_app_mov(PLW *wk) {
    app_move_tbl__142[wk->unk_01C[4]]();
}

extern void (*type00_app_tbl__147[])();
void type00_app_001DA930();
void type00_app_001DA930(PLW *wk) {
    type00_app_tbl__147[(u8) wk->unk_3C7]();
}

void ty00_app00();
void ty00_app00(PLW *wk) {
    wk->unk_3C7 += 1;
    pl_char_set(wk, 0, 0x24);
}

INCLUDE_ASM("asm/nonmatchings/pl08", ty00_app01);

INCLUDE_ASM("asm/nonmatchings/pl08", type01_app_001DA9B0);

INCLUDE_ASM("asm/nonmatchings/pl08", type02_app_001DAA30);

INCLUDE_ASM("asm/nonmatchings/pl08", type03_app_001DAAE0);

INCLUDE_ASM("asm/nonmatchings/pl08", pl08_atck);

INCLUDE_ASM("asm/nonmatchings/pl08", pl08_nml_p00);

INCLUDE_ASM("asm/nonmatchings/pl08", pl08_nml_k00);

INCLUDE_ASM("asm/nonmatchings/pl08", pl08_nml_k02);

INCLUDE_ASM("asm/nonmatchings/pl08", pl08_nml_k03);

INCLUDE_ASM("asm/nonmatchings/pl08", pl08_nml_k05);

INCLUDE_ASM("asm/nonmatchings/pl08", pl08_nml_k06);

INCLUDE_ASM("asm/nonmatchings/pl08", pl08_sit_p00);

INCLUDE_ASM("asm/nonmatchings/pl08", pl08_sit_k00);

M2C_UNK pl_rate_dir_x(PLW *);
void pl08_sit_k02();
void pl08_sit_k02(PLW *wk) {
    pl_atck_move();
    if ((wk->frm_03 != 0) && (wk->unk_090 > 0)) {
        pl_rate_dir_x(wk);
    }
}

INCLUDE_ASM("asm/nonmatchings/pl08", pl08_jatck_set);

INCLUDE_ASM("asm/nonmatchings/pl08", pl08_special_ck);

INCLUDE_ASM("asm/nonmatchings/pl08", cmd_gc08_ck);

INCLUDE_ASM("asm/nonmatchings/pl08", com_lv3red);

INCLUDE_ASM("asm/nonmatchings/pl08", com_r_izuna);

INCLUDE_ASM("asm/nonmatchings/pl08", com_s_scarlet);

INCLUDE_ASM("asm/nonmatchings/pl08", com_barcelona);

INCLUDE_ASM("asm/nonmatchings/pl08", com_skyhi);

INCLUDE_ASM("asm/nonmatchings/pl08", com_rolling);

INCLUDE_ASM("asm/nonmatchings/pl08", com_scarlet);

INCLUDE_ASM("asm/nonmatchings/pl08", com_provoke_001DB8D0);

INCLUDE_ASM("asm/nonmatchings/pl08", com_bakuten);

INCLUDE_ASM("asm/nonmatchings/pl08", com_bakuchu);

INCLUDE_ASM("asm/nonmatchings/pl08", em08_special_ck);

void em08_special(PLW *wk) {
    pl08_special(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl08", pl08_special);

extern void (*pl08_sp0_tbl__523[2])();
void pl08_sp0();
void pl08_sp0(PLW *wk) {
    pl08_sp0_tbl__523[wk->step]();
}

M2C_UNK provoke_gauge_up();
void pl08_sp00();
void pl08_sp00(PLW *wk) {
    wk->step += 1;
    wk->unk_1AF = 0;
    wk->unk_1B7 = 0;
    provoke_gauge_up();
    pl_char_set(wk, 2, 0);
}

extern void (*pl08_sp1_tbl__532[])();
void pl08_sp1();
void pl08_sp1(PLW *wk) {
    pl08_sp1_tbl__532[wk->step]();
}

void pl08_sp10();
void pl08_sp10(PLW *wk) {
    wk->step += 1;
    wk->unk_1B7 = 0;
    M2C_FIELD(wk, s16 *, 0x1E) = (s16) wk->unk_142;
    super_add(wk, 4);
    pl_char_set(wk, 2, wk->unk_142 + 1);
}

INCLUDE_ASM("asm/nonmatchings/pl08", pl08_sp11);

INCLUDE_ASM("asm/nonmatchings/pl08", pl08_sp12);

extern void (*pl08_sp2_tbl__557[])();
void pl08_sp2();
void pl08_sp2(PLW *wk) {
    pl08_sp2_tbl__557[wk->step]();
}

void kabe_jmp0();
void kabe_jmp0(PLW *wk) {
    wk->step += 1;
    wk->unk_1AF = 0;
    wk->unk_1B4[1] = 1;
    if ((u16) wk->unk_200 == 2) {
        pl_char_set(wk, 2, 4);
        return;
    }
    pl_char_set(wk, 2, 6);
}

INCLUDE_ASM("asm/nonmatchings/pl08", kabe_jmp1);

void kabe_jmp_set_R(void *a0) {
    kabe_jmp_set(a0, scroll_work[1] + 0x03400000);
}

void kabe_jmp_set_L(void *a0) {
    kabe_jmp_set(a0, scroll_work[1] + 0x01C00000);
}

INCLUDE_ASM("asm/nonmatchings/pl08", kabe_jmp_set);

INCLUDE_ASM("asm/nonmatchings/pl08", kabe_jmp2);

INCLUDE_ASM("asm/nonmatchings/pl08", kabe_jmp3);

INCLUDE_ASM("asm/nonmatchings/pl08", pl08_sp20);

INCLUDE_ASM("asm/nonmatchings/pl08", pl08_sp21);

s32 land_pos_ck2(PLW *, M2C_UNK);
void pl08_sp22();
void pl08_sp22(PLW *wk) {
    balrog_lever(wk);
    pl_jump_sub(wk);
    if (land_pos_ck2(wk, 0x20) == 1) {
        pl08_sp2_to_land(wk);
        return;
    }
    pl_char_move(wk);
}

void pl08_sp23();
void pl08_sp23(PLW *wk) {
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->unk_157 = 1;
    }
    pl_char_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl08", pl08_sp24);

void pl08_sp25(PLW *wk) {
    pl_suki_move();
}

INCLUDE_ASM("asm/nonmatchings/pl08", pl08_sp2_to_land);

INCLUDE_ASM("asm/nonmatchings/pl08", izuna_set);

void barcelona_set(PLW *wk) {
    wk->step = 6;
    pl_char_set(wk, 2, wk->unk_142 + 8);
}

INCLUDE_ASM("asm/nonmatchings/pl08", balrog_lever);

INCLUDE_ASM("asm/nonmatchings/pl08", pl08_sp3);

INCLUDE_ASM("asm/nonmatchings/pl08", pl08_sp30);

void pl08_sp31();
void pl08_sp31(PLW *wk) {
    s16 temp_v1;

    temp_v1 = M2C_FIELD(wk, s16 *, 0x1E) - 1;
    M2C_FIELD(wk, s16 *, 0x1E) = temp_v1;
    if ((s16) temp_v1 == 0) {
        wk->step += 1;
    }
}

M2C_UNK pl_jump_sub();
void pl08_sp32();
void pl08_sp32(PLW *wk) {
    pl_jump_sub();
    if (wk->unk_094 < 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

void pl08_sp33();
void pl08_sp33(PLW *wk) {
    pl_char_move(wk);
    wk->unk_090 = 0;
    wk->unk_098 = 0;
    wk->unk_094 = 0;
    wk->unk_09C = -0x8000;
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->pos_y += 0x48;
    }
}

INCLUDE_ASM("asm/nonmatchings/pl08", pl08_sp34);

INCLUDE_ASM("asm/nonmatchings/pl08", pl08_sp35);

extern void (*pl08_sp4_tbl__773[])();
void pl08_sp4();
void pl08_sp4(PLW *wk) {
    pl08_sp4_tbl__773[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl08", pl08_sp40);

INCLUDE_ASM("asm/nonmatchings/pl08", pl08_sp41);

INCLUDE_ASM("asm/nonmatchings/pl08", pl08_sp42);

extern void (*pl08_sp5_tbl__823[])();
void pl08_sp5();
void pl08_sp5(PLW *wk) {
    pl08_sp5_tbl__823[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl08", pl08_sp50);

INCLUDE_ASM("asm/nonmatchings/pl08", pl08_sp51);

INCLUDE_ASM("asm/nonmatchings/pl08", pl08_sp52);

extern void (*pl08_sp6_tbl__848[])();
void pl08_sp6();
void pl08_sp6(PLW *wk) {
    pl08_sp6_tbl__848[wk->step]();
}

void pl08_sp60(PLW *wk) {
    wk->step += 1;
    wk->unk_1B4[1] = 1;
    pl_char_set(wk, 2, 4);
}

INCLUDE_ASM("asm/nonmatchings/pl08", pl08_sp61);

INCLUDE_ASM("asm/nonmatchings/pl08", pl08_sp62);

INCLUDE_ASM("asm/nonmatchings/pl08", pl08_sp63);

INCLUDE_ASM("asm/nonmatchings/pl08", pl08_sp64);

INCLUDE_ASM("asm/nonmatchings/pl08", pl08_sp65);

void pl08_sp66();
void pl08_sp66(PLW *wk) {
    balrog_lever(wk);
    pl_jump_sub();
    if (land_pos_ck2(wk, 0x20) == 1) {
        pl08_sp6_to_land(wk);
        return;
    }
    pl_char_move(wk);
}

void pl08_sp67();
void pl08_sp67(PLW *wk) {
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->unk_157 = 1;
    }
    pl_char_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl08", pl08_sp68);

INCLUDE_ASM("asm/nonmatchings/pl08", pl08_sp6_to_land);

M2C_UNK CpSnd_pl_vo_Req(PLW *, M2C_UNK);
M2C_UNK ok_catch(PLW *);
M2C_UNK pl_catch_sd(PLW *);
void r_izuna_set();
void r_izuna_set(PLW *wk) {
    pl_super_set(wk);
    wk->unk_200 = 7;
    ok_catch(wk);
    pl_catch_sd(wk);
    CpSnd_pl_vo_Req(wk, 0x13);
}

void s_barcelona_set(PLW *wk) {
    wk->step = 6;
    wk->unk_1AF = 1;
    pl_char_set(wk, 2, wk->unk_142 + 0x1D);
}

INCLUDE_ASM("asm/nonmatchings/pl08", pl08_sp7);

INCLUDE_ASM("asm/nonmatchings/pl08", pl08_sp70);

void pl08_sp71();
void pl08_sp71(PLW *wk) {
    s16 temp_v1;

    temp_v1 = M2C_FIELD(wk, s16 *, 0x1E) - 1;
    M2C_FIELD(wk, s16 *, 0x1E) = temp_v1;
    if ((s16) temp_v1 == 0) {
        wk->step += 1;
    }
}

void pl08_sp72();
void pl08_sp72(PLW *wk) {
    pl_char_move(wk);
    pl_jump_sub(wk);
    if (wk->unk_094 < 0) {
        wk->step += 1;
    }
}

void pl08_sp73();
void pl08_sp73(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->pos_y += 0x48;
        wk->unk_090 = 0;
        wk->unk_098 = 0;
        wk->unk_094 = 0;
        wk->unk_09C = -0x8000;
    }
}

INCLUDE_ASM("asm/nonmatchings/pl08", pl08_sp74);

void pl08_sp75();
void pl08_sp75(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        if (wk->unk_142 == 0) {
            wk->step = 8;
            return;
        }
        pl_char_set(wk, 2, 0x1B);
    }
}

INCLUDE_ASM("asm/nonmatchings/pl08", pl08_sp76);

INCLUDE_ASM("asm/nonmatchings/pl08", pl08_sp77);

INCLUDE_ASM("asm/nonmatchings/pl08", pl08_sp78);

void pl08_sp79();
void pl08_sp79(PLW *wk) {
    if (wk->frm_03 == 0) {
        pl_char_move(wk);
    }
    pl_jump_sub(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        land_pos_set(wk);
    }
}

INCLUDE_ASM("asm/nonmatchings/pl08", pl08_sp7a);

void pl08_sp7b();
void pl08_sp7b(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        temp_s0->unk_1D2 = 1;
        catch_out(wk, 0x3F);
    }
}

INCLUDE_ASM("asm/nonmatchings/pl08", pl08_sp7d);

void pl08_sp7e();
void pl08_sp7e(PLW *wk) {
    s16 temp_v1;

    temp_v1 = M2C_FIELD(wk, s16 *, 0x1C) - 1;
    M2C_FIELD(wk, s16 *, 0x1C) = temp_v1;
    if ((s16) temp_v1 < 0) {
        wk->step = wk->unk_01C[4];
        wk->unk_1A3[1] = 0;
        CpSnd_cm_vo_Req(wk, 0x3D);
    }
}

extern void (*pl08_sp8_tbl__1090[])();
void pl08_sp8();
void pl08_sp8(PLW *wk) {
    pl08_sp8_tbl__1090[wk->step]();
}

M2C_UNK combo_calc();
void pl08_sp80();
void pl08_sp80(PLW *wk) {
    wk->step += 1;
    wk->unk_1B7 = 0;
    combo_calc();
    pl_char_set(wk, 2, wk->unk_142 + 0x20);
}

void pl08_sp81();
void pl08_sp81(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->unk_1A3[1] = 1;
        pl_spcom_ef(wk, 0xC, 0x37);
    }
}

INCLUDE_ASM("asm/nonmatchings/pl08", pl08_sp82);

INCLUDE_ASM("asm/nonmatchings/pl08", pl08_sp83);

INCLUDE_ASM("asm/nonmatchings/pl08", pl08_sp84);

extern void (*pl08_sp9_tbl__1127[])();
void pl08_sp9();
void pl08_sp9(PLW *wk) {
    pl08_sp9_tbl__1127[wk->step]();
}

void pl08_sp90();
void pl08_sp90(PLW *wk) {
    wk->step += 1;
    wk->unk_1B7 = 0;
    wk->unk_142 = 2;
    combo_calc();
    pl_char_set(wk, 2, 0x26);
}

void pl08_sp91();
void pl08_sp91(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->unk_1A3[1] = 1;
        pl_spcom_ef(wk, 0xD, 0x42);
    }
}

M2C_UNK super_time_set(PLW *);
void pl08_sp92();
void pl08_sp92(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->unk_1A3[1] = 0;
        super_time_set(wk);
    }
}

INCLUDE_ASM("asm/nonmatchings/pl08", pl08_sp93);

void pl08_sp94();
void pl08_sp94(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        wk->step += 1;
        catch_out(wk, 0x61);
        temp_s0->unk_240[9] = 0;
        return;
    }
    catch_hosei0(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl08", pl08_sp95);

M2C_UNK pl_rate_clr(PLW *);
void pl08_sp96();
void pl08_sp96(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_rate_clr(wk);
        pl_to_normal(wk);
    }
}

extern void (*pl08_spa_tbl__1178[])();
void pl08_spa();
void pl08_spa(PLW *wk) {
    pl08_spa_tbl__1178[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl08", pl08_spa0);

INCLUDE_ASM("asm/nonmatchings/pl08", pl08_spa1);

void pl08_spa2();
void pl08_spa2(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->unk_1A3[1] = 0;
        super_time_set(wk);
    }
}

void pl08_spa3();
void pl08_spa3(PLW *wk) {
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->unk_157 = 1;
        wk->unk_090 = 0x50000;
        wk->unk_094 = 0x80000;
        wk->unk_098 = 0;
        wk->unk_09C = -0x10000;
        if (wk->dir == 0) {
            wk->unk_090 = -wk->unk_090;
            wk->unk_098 = -wk->unk_098;
        }
    }
    pl_char_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl08", pl08_spa4);

INCLUDE_ASM("asm/nonmatchings/pl08", pl08_spa5);

INCLUDE_ASM("asm/nonmatchings/pl08", pl08_spa6);

INCLUDE_ASM("asm/nonmatchings/pl08", pl08_spa7);

extern void (*pl08_spb_tbl__1250[])();
void pl08_spb();
void pl08_spb(PLW *wk) {
    pl08_spb_tbl__1250[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl08", pl08_spb0);

void pl08_spb1();
void pl08_spb1(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->unk_157 = 1;
        pl_jump_sd(wk);
        ef_jmp_set(wk);
    }
}

INCLUDE_ASM("asm/nonmatchings/pl08", pl08_spb2);

void pl08_spb3();
void pl08_spb3(PLW *wk) {
    pl_rate_add();
    if (land_pos_ck((s32) wk) == 1) {
        land_pos_set(wk);
        wk->step += 1;
        wk->unk_157 = 0;
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
    }
}

INCLUDE_ASM("asm/nonmatchings/pl08", pl08_spb4);

INCLUDE_ASM("asm/nonmatchings/pl08", pl08_spb5);

extern void (*pl08_spc_tbl__1296[])();
void pl08_spc();
void pl08_spc(PLW *wk) {
    pl08_spc_tbl__1296[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl08", pl08_spc0);

M2C_UNK ef_jmp_set(PLW *);
M2C_UNK pl_jump_sd();
void pl08_spc1();
void pl08_spc1(PLW *wk) {
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->unk_157 = 1;
        pl_jump_sd();
        ef_jmp_set(wk);
    }
    pl_char_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl08", pl08_spc2);

extern void (*pl08_spe_tbl__1321[])();
void pl08_spe();
void pl08_spe(PLW *wk) {
    pl08_spe_tbl__1321[wk->step]();
}

void pl08_spe0(PLW *wk) {
    wk->step += 1;
    wk->unk_1B7 = 0;
    pl_char_set(wk, 2, 0x34);
}

INCLUDE_ASM("asm/nonmatchings/pl08", pl08_spe1);

INCLUDE_ASM("asm/nonmatchings/pl08", pl08_spe2);

INCLUDE_ASM("asm/nonmatchings/pl08", pl08_nage);

INCLUDE_ASM("asm/nonmatchings/pl08", pl08_nage_int);

extern void (*pl08_nage_mov_tbl__1374[])();
void pl08_nage_mov();
void pl08_nage_mov(PLW *wk) {
    pl08_nage_mov_tbl__1374[wk->unk_01C[4]]();
}

extern void (*nage_bdrop_tbl__1379[2])();
void nage_bdrop();
void nage_bdrop(PLW *wk) {
    nage_bdrop_tbl__1379[(u8) wk->unk_3C7]();
}

INCLUDE_ASM("asm/nonmatchings/pl08", bdrop_mv00);

INCLUDE_ASM("asm/nonmatchings/pl08", bdrop_mv01);

extern void (*nage_star_tbl__1401[2])();
void nage_star();
void nage_star(PLW *wk) {
    nage_star_tbl__1401[(u8) wk->unk_3C7]();
}

INCLUDE_ASM("asm/nonmatchings/pl08", star_mv00);

INCLUDE_ASM("asm/nonmatchings/pl08", star_mv01);

extern void (*nage_kure_tbl__1419[2])();
void nage_kure();
void nage_kure(PLW *wk) {
    nage_kure_tbl__1419[(u8) wk->unk_3C7]();
}

INCLUDE_ASM("asm/nonmatchings/pl08", kure_mv00);

INCLUDE_ASM("asm/nonmatchings/pl08", kure_mv01);

extern void (*nage_kure2_tbl__1437[2])();
void nage_kure2();
void nage_kure2(PLW *wk) {
    nage_kure2_tbl__1437[(u8) wk->unk_3C7]();
}

INCLUDE_ASM("asm/nonmatchings/pl08", kure2_mv00);

M2C_UNK pl_to_sit();
void pl08_suki_sit();
void pl08_suki_sit(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_sit();
        return;
    }
    pl_char_move(wk);
}
