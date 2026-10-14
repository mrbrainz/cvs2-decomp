#include "common.h"
#include "plw.h"
#include "m2c.h"
extern void (*pl09_sp0_tbl__377[])();
void pl09_sp0();
void pl09_win0();
void pl09_nage00();
s32 efct09_set();
void pl09_init();
void em09_special();

void pl09_init(PLW *wk) {
    efct09_set();
}

extern void (*pl09_win_tbl__42[])();
void pl09_win();
void pl09_win(PLW *wk) {
    pl09_win_tbl__42[wk->step]();
}

void pl09_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->unk_1B6;
    pl_char_set(wk, 0, 0);
}

void pl09_win1();
void pl09_win1(PLW *wk) {
    if (Sys->unk_125 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

extern u8 win_chr_tbl__57_0038D0B0[];
void pl09_win2();
void pl09_win2(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 0, *((u8 *)win_chr_tbl__57_0038D0B0 + wk->unk_1D9) + 0x2C);
}

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_win3);

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_win4);

extern void (*pl09_appear_tbl__78[2])();
void pl09_appear();
void pl09_appear(PLW *wk) {
    pl09_appear_tbl__78[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_appear0);

void pl09_appear1();
void pl09_appear1(PLW *wk) {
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

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_atck);

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_nml_p00);

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_nml_k00);

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_nml_k02);

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_sit_p00);

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_sit_k00);

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_jatck_set);

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_special_ck);

INCLUDE_ASM("asm/nonmatchings/pl09", cmd_gc09_ck);

INCLUDE_ASM("asm/nonmatchings/pl09", cmd_canon_ck);

INCLUDE_ASM("asm/nonmatchings/pl09", cmd_raid_ck);

INCLUDE_ASM("asm/nonmatchings/pl09", cmd_geno_ck);

INCLUDE_ASM("asm/nonmatchings/pl09", cmd_gcanon_ck);

INCLUDE_ASM("asm/nonmatchings/pl09", cmd_upper_ck);

INCLUDE_ASM("asm/nonmatchings/pl09", cmd_knee_ck);

INCLUDE_ASM("asm/nonmatchings/pl09", cmd_shot_ck);

INCLUDE_ASM("asm/nonmatchings/pl09", cmd_gshot_ck);

INCLUDE_ASM("asm/nonmatchings/pl09", cmd_provoke_ck_001E0190);

INCLUDE_ASM("asm/nonmatchings/pl09", em09_special_ck);

extern void (*pl09_sp_tbl__361[])();
void pl09_special();
void pl09_special(PLW *wk) {
    pl09_sp_tbl__361[(u16) wk->unk_200]();
}

void em09_special(PLW *wk) {
    pl09_special(wk);
}

s32 land_pos_ck(s32);
M2C_UNK pl_rate_add();
s32 pl09_jump_sub();
s32 pl09_jump_sub(s32 arg0) {
    pl_rate_add();
    return land_pos_ck(arg0) == 1;
}

void pl09_sp0(PLW *wk) {
    pl09_sp0_tbl__377[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_sp00);

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_sp01);

M2C_UNK ef_jmp_set(PLW *);
M2C_UNK pl_jump_sd();
void pl09_sp02();
void pl09_sp02(PLW *wk) {
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->unk_157 = 1;
        pl_jump_sd();
        ef_jmp_set(wk);
    }
    pl_char_move(wk);
}

void pl09_sp03();
void pl09_sp03(PLW *wk) {
    if (wk->unk_090 < 0) {
        wk->step += 1;
        wk->unk_098 = 0;
        wk->unk_090 = 0;
    } else {
        if (wk->unk_094 < 0) {
            wk->unk_09C = -0x6000;
        }
        pl_rate_dir(wk);
    }
    pl_char_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_sp04);

M2C_UNK pl_to_sit();
void pl09_sp05();
void pl09_sp05(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_sit();
        return;
    }
    pl_char_move(wk);
}

extern void (*pl09_sp1_tbl__430[])();
void pl09_sp1();
void pl09_sp1(PLW *wk) {
    if ((u16) wk->unk_200 == 1) {
        wk->unk_1B7 = 0;
    } else {
        wk->unk_1B7 = 1;
    }
    pl09_sp1_tbl__430[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_sp10);

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_sp11);

void pl09_sp12();
void pl09_sp12(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        if ((u16) wk->unk_200 == 1) {
            pl_to_normal();
            return;
        }
        pl_to_sit();
        return;
    }
    pl_char_move(wk);
}

extern void (*pl09_sp3_tbl__464[])();
void pl09_sp3();
void pl09_sp3(PLW *wk) {
    pl09_sp3_tbl__464[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_sp30);

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_sp31);

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_sp32);

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_sp33);

void pl09_sp34();
void pl09_sp34(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_sit();
        return;
    }
    pl_char_move(wk);
}

extern void (*pl09_sp4_tbl__513[2])();
void pl09_sp4();
void pl09_sp4(PLW *wk) {
    pl09_sp4_tbl__513[wk->step]();
}

M2C_UNK provoke_gauge_up();
void pl09_sp40();
void pl09_sp40(PLW *wk) {
    wk->step += 1;
    wk->unk_1AF = 0;
    wk->unk_1B7 = 0;
    provoke_gauge_up();
    pl_char_set(wk, 2, 0x12);
}

extern void (*pl09_sp5_tbl__522[])();
void pl09_sp5();
void pl09_sp5(PLW *wk) {
    pl09_sp5_tbl__522[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_sp50);

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_sp51);

M2C_UNK super_time_set(PLW *);
void pl09_sp52();
void pl09_sp52(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 == 0) {
        wk->step += 1;
        wk->unk_1A3[1] = 0;
        super_time_set(wk);
    }
}

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_sp53);

void pl09_sp54();
void pl09_sp54(PLW *wk) {
    pl_rate_add();
    if (wk->unk_094 < 0) {
        wk->step += 1;
        wk->unk_090 = 0;
        wk->unk_09C = -0x8000;
        pl_char_set(wk, 2, wk->unk_142 + 0x16);
        return;
    }
    pl_char_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_sp55);

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_sp56);

M2C_UNK pl_rate_dir();
void pl09_sp57();
void pl09_sp57(PLW *wk) {
    if (wk->unk_090 < 0) {
        wk->step += 1;
        wk->unk_090 = 0;
        wk->unk_098 = 0;
    } else {
        pl_rate_dir();
    }
    pl_char_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_sp58);

void pl09_sp59();
void pl09_sp59(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_sit();
        return;
    }
    pl_char_move(wk);
}

extern void (*pl09_sp6_tbl__601[])();
void pl09_sp6();
void pl09_sp6(PLW *wk) {
    pl09_sp6_tbl__601[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_sp60);

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_sp61);

void pl09_sp62();
void pl09_sp62(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 == 0) {
        wk->step += 1;
        wk->unk_1A3[1] = 0;
        super_time_set(wk);
    }
}

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_sp63);

void pl09_sp64();
void pl09_sp64(PLW *wk) {
    pl_rate_add_x();
    if (wk->frm_03 == 0x16) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

void pl09_sp65();
void pl09_sp65(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        wk->unk_157 = 0;
        pl_land_sd();
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, 2, wk->unk_142 + 0x23);
        return;
    }
    pl_char_move(wk);
}

void pl09_sp66();
void pl09_sp66(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_sit();
        return;
    }
    pl_char_move(wk);
}

extern void (*pl09_sp7_tbl__652[])();
void pl09_sp7();
void pl09_sp7(PLW *wk) {
    pl09_sp7_tbl__652[wk->step]();
}

void pl09_sp70();
void pl09_sp70(PLW *wk) {
    wk->step += 1;
    wk->unk_195[3] = 1;
    combo_calc();
    if ((u16) wk->unk_200 == 8) {
        pl_char_set(wk, 2, 0x27);
        return;
    }
    pl_char_set(wk, 2, 0x26);
}

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_sp71);

M2C_UNK shl_super_time_set(PLW *);
void pl09_sp72();
void pl09_sp72(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 == 0) {
        wk->step += 1;
        wk->unk_1A3[1] = 0;
        shl_super_time_set(wk);
    }
}

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_sp73);

extern void (*pl09_sp9_tbl__691[])();
void pl09_sp9();
void pl09_sp9(PLW *wk) {
    pl09_sp9_tbl__691[wk->step]();
}

void pl09_sp90();
void pl09_sp90(PLW *wk) {
    wk->step += 1;
    wk->unk_090 = 0x60000;
    wk->unk_094 = 0x78000;
    wk->unk_098 = -0x8000;
    wk->unk_09C = -0x6000;
    pl_char_set(wk, 2, 0x2B);
}

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_sp91);

void pl09_sp92();
void pl09_sp92(PLW *wk) {
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->unk_157 = 1;
        pl_jump_sd();
        ef_jmp_set(wk);
    }
    pl_char_move(wk);
}

void pl09_sp93();
void pl09_sp93(PLW *wk) {
    if (wk->unk_090 < 0) {
        wk->step += 1;
        wk->unk_098 = 0;
        wk->unk_090 = 0;
    } else {
        if (wk->unk_094 < 0) {
            wk->unk_09C = -0x6000;
        }
        pl_rate_dir(wk);
    }
    pl_char_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_sp94);

void pl09_sp95();
void pl09_sp95(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_sit();
        return;
    }
    pl_char_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_nage);

void pl09_nage00(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 2, 0x28);
}

M2C_UNK catch_out(PLW *, M2C_UNK);
void pl09_nage01();
void pl09_nage01(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->frm_03 = 0;
        catch_out(wk, 0x87);
    }
}

void pl09_nage10();
void pl09_nage10(PLW *wk) {
    wk->step += 1;
    M2C_FIELD(wk, s16 *, 0x1FC) = 0x64;
    wk->unk_3C0[0] = 0;
    pl_char_set(wk, 2, 0x29);
}

void pl09_nage11();
void pl09_nage11(PLW *wk) {
    if (wk->frm_03 == 2) {
        wk->step += 1;
        wk->unk_3C2[0] = 0;
        pl09_nage12(wk);
        return;
    }
    pl_char_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl09", pl09_nage12);

M2C_UNK ef_phit_set(PLW *, M2C_UNK, M2C_UNK);
void pl09_nage13();
void pl09_nage13(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 1) {
        wk->step += 1;
        catch_out(wk, 0x83);
        ef_phit_set(wk, -0x50, 0x50);
    }
}
