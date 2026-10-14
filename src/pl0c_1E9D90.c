#include "common.h"
#include "plw.h"
#include "m2c.h"
extern void (*pl16_csp_tbl__672[])();
void pl0c_csp();
void sp53_miss();
void pl0c_win0();
void pl0c_spa0();
void pl0c_nage10();
void pl0c_appear10();
void pl0c_win3();
void pl0c_init();
void em0c_special();

void pl0c_init(PLW *wk) {

}

extern void (*pl0c_win_tbl__42[])();
void pl0c_win();
void pl0c_win(PLW *wk) {
    pl0c_win_tbl__42[wk->step]();
}

void pl0c_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->unk_1B6;
    pl_char_set(wk, 0, 0);
}

void pl0c_win1();
void pl0c_win1(PLW *wk) {
    if (Sys->unk_125 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

extern u8 win_chr_tbl__57_0038D7B0[];
void pl0c_win2();
void pl0c_win2(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 0, *((u8 *)win_chr_tbl__57_0038D7B0 + wk->unk_1D9) + 0x2C);
}

void pl0c_win3(PLW *wk) {
    score_wait_wait(wk);
}

extern void (*pl0c_appear_tbl__66[2])();
extern void (*pl0c_appear_vic_tbl__67[])();
void pl0c_appear();
void pl0c_appear(PLW *wk) {
    if (wk->opp->unk_001 == 0x1A) {
        pl0c_appear_vic_tbl__67[wk->step]();
        return;
    }
    pl0c_appear_tbl__66[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_appear0);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_appear1);

void pl0c_appear10(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 0, 0x50);
}

void pl0c_appear11();
void pl0c_appear11(PLW *wk) {
    if (Sys->unk_13F[3] == 0) {
        if ((s8) wk->frm_flags < 0) {
            wk->step += 1;
            M2C_FIELD(wk, s16 *, 0x3CA) = 0xB4;
        }
        pl_char_move(wk);
    }
}

void pl0c_appear12();
void pl0c_appear12(PLW *wk) {
    M2C_FIELD(wk, s16 *, 0x3CA) = (s16) (M2C_FIELD(wk, s16 *, 0x3CA) - 1);
    if (M2C_FIELD(wk, s16 *, 0x3CA) <= 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

void pl0c_appear13();
void pl0c_appear13(PLW *wk) {
    wk->unk_004 = 1;
    wk->unk_005 = 0;
    wk->unk_006 = 0;
    wk->step = 0;
    wk->unk_1B4[0] = 0;
    pl_char_set(wk, 0, 0);
}

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_atck);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_nml_p00);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_nml_k00);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sit_p00);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sit_k00);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_jatck_set);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_special_ck);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", cmd_gc0c_ck);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", cmd_rsb_ck);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", cmd_cns_ck);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", cmd_cns2_ck);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", cmd_sds_ck);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", cmd_csp_ck);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", cmd_fgc_ck);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", cmd_asn_ck);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", cmd_alw_ck);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", cmd_prv_ck);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", em0c_special_ck);

extern void (*pl0c_sp_tbl__371[])();
void pl0c_special();
void pl0c_special(PLW *wk) {
    pl0c_sp_tbl__371[(u16) wk->unk_200]();
}

void em0c_special(PLW *wk) {
    pl0c_special(wk);
}

extern void (*pl0c_sp0_tbl__380[])();
void pl0c_sp0();
void pl0c_sp0(PLW *wk) {
    pl0c_sp0_tbl__380[wk->step]();
}

M2C_UNK super_add(PLW *, M2C_UNK);
void pl0c_sp00();
void pl0c_sp00(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 2, wk->unk_142 + 3);
    super_add(wk, 4);
}

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp01);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", spike_bound_set);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp02);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp03);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp04);

void pl0c_sp05();
void pl0c_sp05(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}

extern void (*pl0c_sp1_tbl__444[])();
void pl0c_sp1();
void pl0c_sp1(PLW *wk) {
    pl0c_sp1_tbl__444[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp10);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp11);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp12);

extern void (*pl0c_sp2_tbl__476[])();
void pl0c_sp2();
void pl0c_sp2(PLW *wk) {
    pl0c_sp2_tbl__476[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp20);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp21);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp22);

M2C_UNK pl_rate_dir_x();
void pl0c_sp23();
void pl0c_sp23(PLW *wk) {
    pl_rate_dir_x();
    if (wk->unk_090 < 0) {
        wk->step += 1;
        wk->unk_098 = 0;
        wk->unk_090 = 0;
    }
}

M2C_UNK pl_to_sit();
void pl0c_sp24();
void pl0c_sp24(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_sit();
        return;
    }
    pl_char_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp25);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp26);

extern void (*pl0c_sp3_tbl__545[])();
void pl0c_sp3();
void pl0c_sp3(PLW *wk) {
    pl0c_sp3_tbl__545[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp30);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp31);

void pl0c_sp32();
void pl0c_sp32(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->pos_y += 0x28;
        CpSnd_cm_vo_Req(wk, 0x3D);
    }
}

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", sp5_pos_ck);

void sp53_miss(PLW *wk) {
    wk->step = 7;
    wk->unk_1AF = 0;
    pl_char_set(wk, 2, 0x1B);
}

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", sp5_catch_pos_ck);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp33);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_flt);

void pl0c_flt0();
void pl0c_flt0(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 >= 0) {
        wk->unk_3C7 = (s8) wk->unk_3C7 + 1;
    }
}

void pl0c_flt1();
void pl0c_flt1(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->unk_3C7 = (s8) wk->unk_3C7 + 1;
        wk->unk_090 = 0x10000;
        wk->unk_098 = 0;
        wk->unk_094 = 0x40000;
        wk->unk_09C = -0x7000;
    }
}

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_flt2);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_flt3);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_flt4);

void pl0c_csp(PLW *wk) {
    pl16_csp_tbl__672[(s8) wk->unk_3C7]();
}

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_csp0);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_csp1);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_csp2);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_csp3);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_csp4);

extern void (*pl16_les_tbl__719[])();
void pl0c_les();
void pl0c_les(PLW *wk) {
    pl16_les_tbl__719[(s8) wk->unk_3C7]();
}

void pl0c_les0();
void pl0c_les0(PLW *wk) {
    wk->unk_3C7 = (s8) wk->unk_3C7 + 1;
    wk->unk_1B7 = 1;
    wk->unk_1AF = 1;
    wk->unk_098 = -0x3800;
    wk->unk_094 = 0;
    wk->unk_09C = 0;
}

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_les1);

void pl0c_les2();
void pl0c_les2(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}

extern void (*pl16_miss_tbl__746[2])();
void pl0c_miss();
void pl0c_miss(PLW *wk) {
    pl16_miss_tbl__746[(s8) wk->unk_3C7]();
}

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_mis0);

void pl0c_mis1();
void pl0c_mis1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}

extern void (*pl16_str_tbl__765[])();
void pl0c_strike();
void pl0c_strike(PLW *wk) {
    pl16_str_tbl__765[(s8) wk->unk_3C7]();
}

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_str00);

void pl0c_str01();
void pl0c_str01(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->unk_3C7 = (s8) wk->unk_3C7 + 1;
        if (wk->dir == 0) {
            wk->unk_090 = -wk->unk_090;
            wk->unk_098 = -wk->unk_098;
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_str02);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_str03);

extern void (*pl0c_sp4_tbl__800[2])();
void pl0c_sp4();
void pl0c_sp4(PLW *wk) {
    pl0c_sp4_tbl__800[wk->step]();
}

M2C_UNK provoke_gauge_up();
void pl0c_sp40();
void pl0c_sp40(PLW *wk) {
    wk->step += 1;
    wk->unk_1B7 = 0;
    wk->unk_1AF = 0;
    provoke_gauge_up();
    pl_char_set(wk, 2, 0);
}

void pl0c_sp41();
void pl0c_sp41(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}

extern void (*pl0c_sp5_tbl__816[])();
void pl0c_sp5();
void pl0c_sp5(PLW *wk) {
    pl0c_sp5_tbl__816[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp50);

void pl0c_sp51();
void pl0c_sp51(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        if (wk->dir == 0) {
            wk->unk_090 = -wk->unk_090;
            wk->unk_098 = -wk->unk_098;
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp52);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp53);

extern void (*pl0c_sp6_tbl__851[])();
void pl0c_sp6();
void pl0c_sp6(PLW *wk) {
    pl0c_sp6_tbl__851[wk->step]();
}

M2C_UNK combo_calc();
void pl0c_sp60();
void pl0c_sp60(PLW *wk) {
    wk->step += 1;
    wk->unk_1B7 = 0;
    combo_calc();
    pl_char_set(wk, 2, wk->unk_142 + 0x21);
}

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp61);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp62);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp63);

void pl0c_sp64();
void pl0c_sp64(PLW *wk) {
    pl_rate_dir_x(wk);
    if (wk->unk_090 < 0) {
        wk->step += 1;
        pl_char_set(wk, 2, wk->unk_142 + 0x25);
        return;
    }
    pl_char_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp65);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp66);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp67);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp68);

extern void (*pl0c_sp7_tbl__938[])();
void pl0c_sp7();
void pl0c_sp7(PLW *wk) {
    pl0c_sp7_tbl__938[wk->step]();
}

void pl0c_sp70();
void pl0c_sp70(PLW *wk) {
    wk->step += 1;
    wk->unk_1B7 = 1;
    combo_calc();
    pl_char_set(wk, 2, (wk->unk_142 * 2) + 0x36);
}

void pl0c_sp71();
void pl0c_sp71(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 < 0) {
        wk->step += 1;
        M2C_FIELD(wk, s16 *, 0x1C) = 9;
        wk->unk_1A3[1] = 1;
        pl_spcom_ef(wk, 9, 0x4C);
    }
}

M2C_UNK super_time_set(PLW *);
void pl0c_sp72();
void pl0c_sp72(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 >= 0) {
        wk->step += 1;
        wk->unk_1A3[1] = 0;
        super_time_set(wk);
    }
}

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp73);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp74);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp75);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_sp76);

extern void (*pl0c_spa_tbl__1011[])();
void pl0c_spa();
void pl0c_spa(PLW *wk) {
    pl0c_spa_tbl__1011[wk->step]();
}

void pl0c_spa0(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 2, 0x66);
}

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_spa1);

void gc_bound_set();
void gc_bound_set(PLW *wk) {
    wk->unk_19E[2] = 1;
    wk->step = 4;
    wk->unk_090 = -0x18000;
    wk->unk_098 = 0;
    wk->unk_094 = 0xA0000;
    wk->unk_09C = -0x8000;
    pl_char_set(wk, 2, 0x68);
}

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_spa2);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_spa3);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_spa4);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_nage);

void pl0c_nage00();
void pl0c_nage00(PLW *wk) {
    wk->step += 1;
    wk->dir = (wk->dir + 1) & 1;
    wk->unk_1B6 = ((s8) wk->unk_1B6 + 1) & 1;
    pl_char_set(wk, 2, 0x1D);
    catch_hosei1(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_nage01);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_nage02);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_nage03);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_nage04);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_nage05);

void pl0c_nage10(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 2, 0x1E);
}

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_nage11);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_nage12);

void pl0c_nage13();
void pl0c_nage13(PLW *wk) {
    if (wk->frm_03 < 0) {
        wk->step += 1;
        pl_char_move(wk);
        catch_hosei0(wk);
        catch_out(wk, 0x55);
        return;
    }
    pl_char_move(wk);
    catch_hosei0(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_jnage00);

M2C_UNK catch_hosei0();
void pl0c_jnage01();
void pl0c_jnage01(PLW *wk) {
    M2C_FIELD(wk, s16 *, 0x1C) = (s16) (M2C_FIELD(wk, s16 *, 0x1C) - 1);
    if (M2C_FIELD(wk, s16 *, 0x1C) <= 0) {
        wk->step += 1;
    }
    catch_hosei0();
}

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_jnage02);

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_jnage03);

void pl0c_jnage10();
void pl0c_jnage10(PLW *wk) {
    wk->step += 1;
    wk->dir ^= 1;
    wk->unk_098 = 0;
    wk->unk_094 = 0;
    wk->unk_090 = 0;
    wk->unk_09C = -0x4000;
    M2C_FIELD(wk, s16 *, 0x1C) = 0xC;
    pl_char_set(wk, 2, 0x1F);
    catch_hosei1(wk);
}

M2C_UNK catch_hosei1();
void pl0c_jnage11();
void pl0c_jnage11(PLW *wk) {
    M2C_FIELD(wk, s16 *, 0x1C) = (s16) (M2C_FIELD(wk, s16 *, 0x1C) - 1);
    if (M2C_FIELD(wk, s16 *, 0x1C) <= 0) {
        wk->step += 1;
    }
    catch_hosei1();
}

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_jnage12);

void pl0c_jnage13();
void pl0c_jnage13(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 >= 0) {
        catch_hosei0(wk);
        return;
    }
    wk->step += 1;
    wk->frm_03 = 0;
    wk->unk_157 = 1;
    catch_out(wk, 0x58);
}

INCLUDE_ASM("asm/nonmatchings/pl0c_1E9D90", pl0c_jnage14);

void pl0c_suki_sit();
void pl0c_suki_sit(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}
