#include "common.h"
#include "plw.h"
#include "m2c.h"
extern void (*pl13_sp0_tbl__405[])();
void pl13_sp0();
void pl13_win0();
void pl13_win3();
void pl13_spa2();
void pl13_spa1();
s32 pl_to_normal();
void pl13_spa0();
s32 efct13_set();
void pl13_init();
void em13_special();

void pl13_init(PLW *wk) {
    efct13_set();
}

extern void (*pl13_win_tbl__42[])();
void pl13_win();
void pl13_win(PLW *wk) {
    pl13_win_tbl__42[wk->step]();
}

void pl13_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->unk_1B6;
    pl_char_set(wk, 0, 0);
}

void pl13_win1();
void pl13_win1(PLW *wk) {
    if (Sys->unk_125 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_win2);

void pl13_win3(PLW *wk) {
    score_wait_wait(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_appear);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_appear0);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_appear1);

INCLUDE_ASM("asm/nonmatchings/pl13", vs00_appear0_002048B0);

void vs00_appear1_002048F0();
void vs00_appear1_002048F0(PLW *wk) {
    s16 temp_v1;

    if (Sys->unk_13F[3] == 0) {
        temp_v1 = M2C_FIELD(wk, s16 *, 0x1FC);
        M2C_FIELD(wk, s16 *, 0x1FC) = (s16) (temp_v1 - 1);
        if (temp_v1 < 0) {
            wk->step += 1;
            pl_char_set(wk, 0, 0x10);
            return;
        }
        pl_char_move(wk);
    }
}

INCLUDE_ASM("asm/nonmatchings/pl13", vs00_appear2_00204950);

INCLUDE_ASM("asm/nonmatchings/pl13", vs00_appear3_002049E0);

void vs00_appear4_00204AA0();
void vs00_appear4_00204AA0(PLW *wk) {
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

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_atck);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_nml_p00);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_nml_k00);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sit_p00);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sit_k00);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_jatck_set);

INCLUDE_ASM("asm/nonmatchings/pl13", em13_special_ck);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_special_ck);

INCLUDE_ASM("asm/nonmatchings/pl13", cmd_gc13_ck);

INCLUDE_ASM("asm/nonmatchings/pl13", com_sp_haou_ck);

INCLUDE_ASM("asm/nonmatchings/pl13", com_sp_ryuko_ck);

INCLUDE_ASM("asm/nonmatchings/pl13", com_sp_tenchi_ck);

INCLUDE_ASM("asm/nonmatchings/pl13", com_kyoku_ck);

INCLUDE_ASM("asm/nonmatchings/pl13", com_raijin_ck);

INCLUDE_ASM("asm/nonmatchings/pl13", com_kohou_ck);

INCLUDE_ASM("asm/nonmatchings/pl13", com_zanretu_ck);

INCLUDE_ASM("asm/nonmatchings/pl13", com_hien_ck);

INCLUDE_ASM("asm/nonmatchings/pl13", com_koou_ck2);

INCLUDE_ASM("asm/nonmatchings/pl13", com_provoke_ck);

extern void (*pl13_sp_tbl__396[])();
void pl13_special();
void pl13_special(PLW *wk) {
    pl13_sp_tbl__396[(u16) wk->unk_200]();
}

void em13_special(PLW *wk) {
    pl13_special(wk);
}

void pl13_sp0(PLW *wk) {
    pl13_sp0_tbl__405[wk->step]();
}

M2C_UNK combo_calc();
void pl13_sp00();
void pl13_sp00(PLW *wk) {
    wk->step += 1;
    M2C_FIELD(wk, s16 *, 0x3C0) = 0;
    M2C_FIELD(wk, s16 *, 0x3C2) = 0;
    combo_calc();
    pl_char_set(wk, 2, 0);
}

void pl13_sp01();
void pl13_sp01(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->unk_1A3[1] = 1;
        pl_spcom_ef(wk, 0, 0x44);
        M2C_FIELD(wk, s16 *, 0x1C) = 0x32;
    }
}

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp02);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp03);

extern void (*pl13_sp1_tbl__433[])();
void pl13_sp1();
void pl13_sp1(PLW *wk) {
    pl13_sp1_tbl__433[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp10);

M2C_UNK pshl13_00_set(PLW *, M2C_UNK);
void pl13_sp11();
void pl13_sp11(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        pshl13_00_set(wk, 0);
    }
}

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp13);

void pl13_sp14();
void pl13_sp14(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        M2C_FIELD(wk, s16 *, 0x1C) = 8;
        pshl13_00_set(wk, 1);
        wk->unk_098 = 0;
    }
}

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp15);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp2);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp20);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp21);

M2C_UNK catch_out(PLW *, M2C_UNK);
void pl13_sp23();
void pl13_sp23(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        wk->step += 1;
        catch_out(wk, 0x15);
    }
}

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp24);

extern void (*pl13_sp3_tbl__505[])();
void pl13_sp3();
void pl13_sp3(PLW *wk) {
    pl13_sp3_tbl__505[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp30);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp31);

void pl13_sp32();
void pl13_sp32(PLW *wk) {
    pl_rate_dir();
    if (wk->unk_094 <= 0) {
        wk->step += 1;
        wk->unk_098 = 0;
        pl_char_set(wk, 2, wk->unk_142 + 0x1A);
    }
    pl_char_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp33);

extern void (*pl13_sp4_tbl__536[])();
void pl13_sp4();
void pl13_sp4(PLW *wk) {
    pl13_sp4_tbl__536[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp40);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp41);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp42);

void pl13_sp43();
void pl13_sp43(PLW *wk) {
    pl_rate_add_x();
    pl_suki_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp44);

void pl13_sp45();
void pl13_sp45(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->unk_157 = 0;
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}

extern void (*pl13_sp5_tbl__587[])();
void pl13_sp5();
void pl13_sp5(PLW *wk) {
    pl13_sp5_tbl__587[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp50);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp51);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp52);

M2C_UNK pl_to_sit();
void pl13_sp53();
void pl13_sp53(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_sit();
        return;
    }
    pl_char_move(wk);
}

extern void (*pl13_sp6_tbl__625[2])();
void pl13_sp6();
void pl13_sp6(PLW *wk) {
    pl13_sp6_tbl__625[wk->step]();
}

M2C_UNK provoke_gauge_up();
void pl13_sp60();
void pl13_sp60(PLW *wk) {
    wk->step += 1;
    wk->unk_1AF = 0;
    wk->unk_1B7 = 0;
    provoke_gauge_up();
    pl_char_set(wk, 2, 0x34);
}

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp61);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp7);

M2C_UNK combo_calc();
void pl13_sp70();
void pl13_sp70(PLW *wk) {
    wk->step += 1;
    combo_calc();
    pl_char_set(wk, 2, 0x35);
}

void pl13_sp71();
void pl13_sp71(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->unk_1A3[1] = 1;
        pl_spcom_ef(wk, -8, 0x4C);
    }
}

M2C_UNK super_time_set(PLW *);
void pl13_sp72();
void pl13_sp72(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->unk_1A3[1] = 0;
        super_time_set(wk);
    }
}

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp73);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp74);

void pl13_sp75();
void pl13_sp75(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        if (wk->unk_153 != -2) {
            catch_out(wk, 0x32);
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp76);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp77);

void pl13_sp78();
void pl13_sp78(PLW *wk) {
    pl_rate_add();
    if (wk->unk_094 <= 0) {
        wk->step += 1;
        wk->unk_098 = 0;
        pl_char_set(wk, 2, 0x1A);
    }
    pl_char_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp79);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp7a);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp7b);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp7c);

extern void (*pl13_sp8_jp__753[])();
void pl13_sp8();
void pl13_sp8(PLW *wk) {
    pl13_sp8_jp__753[wk->step]();
}

void pl13_sp80();
void pl13_sp80(PLW *wk) {
    wk->step += 1;
    wk->unk_142 = 2;
    combo_calc();
    pl_char_set(wk, 2, wk->unk_142 + 0x47);
}

void pl13_sp81();
void pl13_sp81(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->unk_1A3[1] = 1;
        pl_spcom_ef(wk, 0x10, 0x40);
    }
}

void pl13_sp82();
void pl13_sp82(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->unk_1A3[1] = 0;
        super_time_set(wk);
    }
}

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp83);

void pl13_sp84();
void pl13_sp84(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}

extern void (*pl13_sp9_jp__798[])();
void pl13_sp9();
void pl13_sp9(PLW *wk) {
    pl13_sp9_jp__798[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp90);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp91);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp92);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp93);

void pl13_sp94();
void pl13_sp94(PLW *wk) {
    pl_rate_dir();
    if (wk->unk_094 <= 0) {
        wk->step += 1;
        wk->unk_098 = 0;
        pl_char_set(wk, 2, wk->unk_142 + 0x1A);
    }
    pl_char_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp95);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_sp96);

extern void (*pl13_spa_tbl__863[])();
void pl13_spa();
void pl13_spa(PLW *wk) {
    pl13_spa_tbl__863[wk->step]();
}

void pl13_spa0(PLW *wk) {
    pl_to_normal();
}

void pl13_spa1(PLW *wk) {
    pl_to_normal();
}

void pl13_spa2(PLW *wk) {
    pl_to_normal();
}

extern void (*pl13_spb_tbl__880[])();
void pl13_spb();
void pl13_spb(PLW *wk) {
    pl13_spb_tbl__880[wk->step]();
}

void pl13_spb0();
void pl13_spb0(PLW *wk) {
    wk->step += 1;
    wk->unk_090 = 0x20000;
    wk->unk_094 = 0x68000;
    wk->unk_098 = -0x1000;
    wk->unk_09C = -0x6000;
    pl_char_set(wk, 2, 0x5D);
}

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_spb1);

void pl13_spb2();
void pl13_spb2(PLW *wk) {
    pl_rate_dir();
    if (wk->unk_094 <= 0) {
        wk->step += 1;
        wk->unk_098 = 0;
        pl_char_set(wk, 2, 0x5F);
    }
    pl_char_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_spb3);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_nage);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_nage0);

INCLUDE_ASM("asm/nonmatchings/pl13", pl13_nage1);

void pl13_nage2();
void pl13_nage2(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        if (wk->unk_1DA[2] != 0) {
            wk->dir ^= 1;
        }
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}
