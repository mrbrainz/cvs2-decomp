#include "common.h"
#include "plw.h"
#include "m2c.h"
extern void (*pl00_sp0_tbl__488[])();
void pl00_sp0();
void vs10_appear0();
void vs09_appear0();
void vs01_appear0();
void pl00_win2();
void pl00_win0();
void pl00_sp80();
void pl00_win3();
void pl00_init();
void em00_special();

void pl00_init(PLW *wk) {

}

extern void (*pl00_win_tbl__42[])();
void pl00_win();
void pl00_win(PLW *wk) {
    pl00_win_tbl__42[wk->step]();
}

void pl00_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->unk_1B6;
    pl_char_set(wk, 0, 0);
}

void pl00_win1();
void pl00_win1(PLW *wk) {
    if (Sys->unk_125 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

void pl00_win2(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 0, wk->unk_1D9 + 0x2C);
}

void pl00_win3(PLW *wk) {
    score_wait_wait(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_appear);

void pl00_appear0();
void pl00_appear0(PLW *wk) {
    if (wk->unk_548 == Sys->unk_03B[0xD6]) {
        pl_to_normal();
        return;
    }
    wk->step += 1;
    pl_char_set(wk, 0, 0x24);
}

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_appear1);

void pl00_appear2();
void pl00_appear2(PLW *wk) {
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

void vs01_appear0(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 0, 0x51);
}

void vs01_appear1();
void vs01_appear1(PLW *wk) {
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

void vs09_appear0(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 0, 0x52);
}

void vs09_appear1();
void vs09_appear1(PLW *wk) {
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

void vs10_appear0(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, 0, 0x50);
}

void vs10_appear1();
void vs10_appear1(PLW *wk) {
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

INCLUDE_ASM("asm/nonmatchings/pl00", vs13_appear0);

void vs13_appear1();
void vs13_appear1(PLW *wk) {
    s16 temp_a0;

    pl_char_move(wk);
    if (Sys->unk_13F[3] == 0) {
        temp_a0 = M2C_FIELD(wk, s16 *, 0x1FC);
        M2C_FIELD(wk, s16 *, 0x1FC) = (s16) (temp_a0 - 1);
        if (temp_a0 < 0) {
            wk->step += 1;
            pl_char_set(wk, 0, 0x10);
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/pl00", vs13_appear2);

INCLUDE_ASM("asm/nonmatchings/pl00", vs13_appear3);

void vs13_appear4();
void vs13_appear4(PLW *wk) {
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

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_atck);

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_nml_p00);

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_nml_p02);

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_nml_p03);

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_nml_k00);

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_nml_k02);

void pl00_nml_k03();
void pl00_nml_k03(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_sit_p00);

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_sit_k00);

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_jatck_set);

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_special_ck);

INCLUDE_ASM("asm/nonmatchings/pl00", cmd_gc00_ck);

INCLUDE_ASM("asm/nonmatchings/pl00", cmd_sp_senpu_ck);

INCLUDE_ASM("asm/nonmatchings/pl00", cmd_sp_syoryu_ck);

INCLUDE_ASM("asm/nonmatchings/pl00", cmd_sp_hadou_ck);

INCLUDE_ASM("asm/nonmatchings/pl00", cmd_syoryu_ck);

INCLUDE_ASM("asm/nonmatchings/pl00", cmd_fire_hadou_ck);

INCLUDE_ASM("asm/nonmatchings/pl00", cmd_hadou_ck);

INCLUDE_ASM("asm/nonmatchings/pl00", cmd_senpu_ck);

INCLUDE_ASM("asm/nonmatchings/pl00", cmd_provoke_ck);

INCLUDE_ASM("asm/nonmatchings/pl00", em00_special_ck);

void em00_special(PLW *wk) {
    pl00_special(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_special);

void pl00_sp0(PLW *wk) {
    pl00_sp0_tbl__488[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_sp00);

M2C_UNK ef_jmp_set(PLW *);
M2C_UNK pl_jump_sd();
void pl00_sp01();
void pl00_sp01(PLW *wk) {
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->unk_157 = 1;
        pl_jump_sd();
        ef_jmp_set(wk);
    }
    pl_char_move(wk);
}

M2C_UNK pl_jump_sub();
void pl00_sp02();
void pl00_sp02(PLW *wk) {
    pl_jump_sub();
    if (wk->unk_090 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_sp03);

extern void (*pl00_sp1_tbl__519[])();
void pl00_sp1();
void pl00_sp1(PLW *wk) {
    pl00_sp1_tbl__519[wk->step]();
}

void pl00_sp10();
void pl00_sp10(PLW *wk) {
    s32 var_s0;

    wk->step += 1;
    if ((u16) wk->unk_200 == 1) {
        var_s0 = 6;
    } else {
        var_s0 = 9;
    }
    super_add(wk, 4);
    pl_char_set(wk, 2, var_s0 + wk->unk_142);
}

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_sp11);

extern void (*pl00_sp2_tbl__544[])();
void pl00_sp2();
void pl00_sp2(PLW *wk) {
    pl00_sp2_tbl__544[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_sp20);

void pl00_sp21();
void pl00_sp21(PLW *wk) {
    pl_rate_add();
    if (wk->unk_094 <= 0) {
        wk->step += 1;
        pl_char_set(wk, 2, wk->unk_142 + 0xD);
        return;
    }
    pl_char_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_sp22);

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_sp23);

extern void (*pl00_sp3_tbl__579[])();
void pl00_sp3();
void pl00_sp3(PLW *wk) {
    pl00_sp3_tbl__579[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_sp30);

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_sp31);

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_sp32);

void pl00_sp33();
void pl00_sp33(PLW *wk) {
    pl_rate_add();
    if (land_pos_ck((s32) wk) == 1) {
        pl00_sp3_e(wk);
        return;
    }
    pl_char_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_sp3_e);

extern void (*pl00_sp4_tbl__638[])();
void pl00_sp4();
void pl00_sp4(PLW *wk) {
    pl00_sp4_tbl__638[wk->step]();
}

M2C_UNK combo_calc();
void pl00_sp40();
void pl00_sp40(PLW *wk) {
    wk->step += 1;
    combo_calc();
    pl_char_set(wk, 2, 0x1D);
}

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_sp41);

M2C_UNK shl_super_time_set(PLW *);
void pl00_sp42();
void pl00_sp42(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 == 0) {
        wk->step += 1;
        wk->unk_1A3[1] = 0;
        shl_super_time_set(wk);
    }
}

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_sp43);

extern void (*pl00_sp5_tbl__671[])();
void pl00_sp5();
void pl00_sp5(PLW *wk) {
    pl00_sp5_tbl__671[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_sp50);

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_sp51);

M2C_UNK super_time_set(PLW *);
void pl00_sp52();
void pl00_sp52(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->unk_1A3[1] = 0;
        super_time_set(wk);
    }
}

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_sp53);

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_sp54);

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_sp55);

extern void (*pl00_sp6_tbl__717[2])();
void pl00_sp6();
void pl00_sp6(PLW *wk) {
    pl00_sp6_tbl__717[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_sp60);

extern void (*pl00_sp7_tbl__729[])();
void pl00_sp7();
void pl00_sp7(PLW *wk) {
    pl00_sp7_tbl__729[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_sp70);

void pl00_sp71();
void pl00_sp71(PLW *wk) {
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->unk_157 = 1;
        pl_jump_sd();
        ef_jmp_set(wk);
    }
    pl_char_move(wk);
}

void pl00_sp72();
void pl00_sp72(PLW *wk) {
    pl_jump_sub();
    if (wk->unk_090 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_sp73);

extern void (*pl00_sp8_tbl__756[2])();
void pl00_sp8();
void pl00_sp8(PLW *wk) {
    pl00_sp8_tbl__756[wk->step]();
}

void pl00_sp80(PLW *wk) {
    wk->step += 1;
    wk->unk_1AF = 0;
    wk->unk_1B7 = 0;
    pl_char_set(wk, 2, 0x1F);
}

extern void (*pl00_spa_tbl__765[])();
void pl00_spa();
void pl00_spa(PLW *wk) {
    pl00_spa_tbl__765[wk->step]();
}

void pl00_spa0();
void pl00_spa0(PLW *wk) {
    wk->step += 1;
    wk->unk_142 = 2;
    combo_calc();
    pl_char_set(wk, 2, 0x20);
}

void pl00_spa1();
void pl00_spa1(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->unk_1A3[1] = 1;
        pl_spcom_ef(wk, 0x1C, 0x38);
    }
}

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_spa2);

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_spa3);

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_spa4);

void pl00_spa6();
void pl00_spa6(PLW *wk) {
    pl_jump_sub();
    if (wk->unk_090 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

void pl00_spa7();
void pl00_spa7(PLW *wk) {
    pl_rate_add_y();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->unk_157 = 0;
        land_pos_set(wk);
        wk->unk_1AF = 0;
        pl_char_set(wk, 2, 0x23);
    }
    pl_char_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl00", pl00_nage);

void pl00_nage0();
void pl00_nage0(PLW *wk) {
    wk->step += 1;
    wk->dir ^= 1;
    if (wk->unk_1DA[2] == 0) {
        pl_char_set(wk, 2, 0x24);
        return;
    }
    pl_char_set(wk, 2, 0x25);
}

void pl00_nage1();
void pl00_nage1(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        if (wk->unk_1DA[2] == 0) {
            catch_out(wk, 0x3E);
            return;
        }
        catch_out(wk, 0x3F);
        return;
    }
    pl_char_move(wk);
}

void pl00_nage2();
void pl00_nage2(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->dir ^= 1;
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}
