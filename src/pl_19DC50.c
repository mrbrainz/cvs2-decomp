#include "common.h"
#include "plw.h"
static void to_over_sub();
static void to_continue_sub();
extern void (*pl_move_jmp__149[])();
void pl_move();
static void ne_flash_reset();
#include "m2c.h"
void to_game_init(PLW *wk);
void pl_move00();

extern s8 USER_PL_ID;
extern u8 com_load_flag[2];
void com_load_set(s32 arg0);
void com_load_set(s32 arg0) {
    com_load_flag[USER_PL_ID] = (s8) arg0;
}

extern s8 dcon_tk_w[];
extern s8 kbd_act_flag;
M2C_UNK Set_DirectModemError(M2C_UNK);
M2C_UNK modem_connect_init();
extern u8 shutdown_flag;
void ret_lobby_init(PLW *wk);
void ret_lobby_init(PLW *wk) {
    sdStreamStopN();
    sdAllSoundOffN();
    Dcon_Work_Init();
    modem_connect_init();
    Sys->unk_030 = -0x80;
    Sys->unk_000[0] = 3;
    Sys->unk_000[1] = 7;
    Sys->unk_000[3] = 2;
    Sys->unk_000[4] = 2;
    Sys->unk_000[5] = 0;
    Sys->unk_000[6] = 0;
    Sys->unk_000[7] = 0;
    M2C_FIELD(Sys, s16 *, 8) = 0;
    M2C_FIELD(Sys, s16 *, 0xA) = 0;
    M2C_FIELD(Sys, s16 *, 0xC) = 0;
    M2C_FIELD(Sys, s16 *, 0xE) = 0;
    dcon_tk_w[0x0] = 0;
    dcon_tk_w[0x1] = 5;
    dcon_tk_w[0x2] = 3;
    dcon_tk_w[0x3] = 1;
    dcon_tk_w[0x4] = 0;
    dcon_tk_w[0x5] = 0;
    kbd_act_flag = 0;
    if (shutdown_flag != 0) {
        Replay_record_stop();
        net_char_load(0);
        dcon_tk_w[0x4] = 3;
        Set_DirectModemError(0x2B);
    }
}

static void pl_over_main();
void PlOverMove();
void PlOverMove(PLW *wk) {
    Sys->unk_03B[0xD0] = 0;
    if (Sys->unk_033[3] == 0) {
        pl_over_main(player_work);
        pl_over_main(&player_work[1]);
    }
}

extern void (*pl_over_jmp__102[])();
static void pl_over_main();
static void pl_over_main(PLW *wk) {
    pl_over_jmp__102[wk->unk_4B3[0x19]]();
}

extern void (*pl_entry_jmp__237[2])();
s32 GTrPrint(s64, s8, M2C_UNK, const char *, ...);
static void to_attend_sub();
extern CS_PAUSE_WORK CS_Pause_Work;
extern u16 Psw[];
extern char anon_139_003CC6F0[];
extern char anon_140_003CC700[];
extern char anon_141_003CC710[];
void pl_wait(PLW *wk);
void pl_wait(PLW *wk) {
    struct { s8 p[0x4d0]; s16 v; } *fa_wk_4D0;
    struct { s8 p[0x4d2]; s16 v; } *fa_wk_4D2;
    s64 var_v0;
    s8 temp_a0;
    s8 temp_v1;

    fa_wk_4D2 = (void *)wk;
    fa_wk_4D0 = (void *)wk;
    if (Sys->unk_03B[0xCD] != 0 || Sys->unk_000[0x2E] != 0 || Sys->unk_032 != 0 || CS_Pause_Work.unk_00 != 0 || Sys->unk_000[2] == 5) {
        return;
    }
    temp_a0 = Sys->unk_03B[0xB];
    if ((temp_a0 != 2) && (temp_a0 != 3)) {
    temp_v1 = Sys->unk_03B[4];
    if (temp_v1 != 0) {
        if ((s8)temp_v1 > 0) {
            if (wk->unk_548 == 1) {
                var_v0 = 0x198;
            } else {
                var_v0 = 0x32;
            }
            if (temp_a0 == 1) {
                GTrPrint((s16)var_v0, Sys->unk_03B[0xD8], 9, anon_139_003CC6F0);
            } else {
                GTrPrint((s16)var_v0, Sys->unk_03B[0xD8], 9, anon_140_003CC700);
            }
        }
        return;
    } else {
        if (fa_wk_4D0->v == 0) {
            fa_wk_4D0->v = 0x28;
            fa_wk_4D2->v = (s16) (fa_wk_4D2->v + 1);
            fa_wk_4D2->v = (s16) (fa_wk_4D2->v & 3);
        }
        fa_wk_4D0->v = (s16) (fa_wk_4D0->v - 1);
        if (wk->unk_548 == 1) {
            var_v0 = 0x175;
        } else {
            var_v0 = 0xF;
        }
        GTrPrint((s16)var_v0, Sys->unk_03B[0xD8], 9, anon_141_003CC710);
        if (*(u16 *)((u8 *)Psw + ((wk->unk_548 & 1) * 0x14)) & 0x8000) {
            to_game_init(wk);
            to_attend_sub(wk);
        }
    }
}
}

void pl_move(PLW *wk) {
    pl_move_jmp__149[wk->unk_4B3[0x1A]]();
}

void pl_move00(PLW *wk) {
    wk->unk_4B3[0x1A] += 1;
}

void pl_move01();
void pl_move01(PLW *wk) {
    if (!(wk->unk_4B3[0x25] & (Sys->unk_03B[0xC8] | Sys->unk_03B[0xC9])) || (Sys->unk_03B[0xCD] != 0)) {
        wk->unk_4B3[0x1A] += 1;
    }
}

void pl_move02(PLW *wk);
void pl_move02(PLW *wk) {
    s32 i;

    if (Sys->unk_033[3] != 0) {
        to_over_sub(wk);
        return;
    }
    for (i = 0; i < 4; i++) {
        wk->unk_558[i + 0x10] = 0x30;
    }
    for (i = 0; i < wk->unk_518[0x15]; i++) {
        wk->unk_558[i + 0x10] = wk->unk_518[i + 4];
    }
    M2C_FIELD(wk, s32 *, 0x574) = (s32) M2C_FIELD(wk, s32 *, 0x530);
    wk->unk_558[0x16] = M2C_FIELD(wk, s8 *, 0x4DB);
    wk->unk_558[0x15] = wk->unk_518[0x14];
    M2C_FIELD(wk, s32 *, 0x578) = (s32) M2C_FIELD(Sys, s32 *, 0x15C);
    M2C_FIELD(wk, s16 *, 0x580) = wk->unk_546;
    if ((M2C_FIELD(Sys, s8 *, 0x17F) == 0) && ((Sys->unk_03B[3] != 0) || (Sys->unk_03B[0xCD] != 0))) {
        if (Sys->unk_03B[0xD5] != 0) {
            to_over_sub(wk);
            return;
        }
        to_continue_sub(wk);
        return;
    }
    to_over_sub(wk);
}

extern void CpSnd_cm_sd_Req();
static void to_continue_init();
extern char anon_229_003CC728[];
void pl_continue(PLW *wk);
void pl_continue(PLW *wk) {
    s32 x;

    Sys->unk_03B[0xD0] += wk->unk_4B3[0x25];
    if (Sys->unk_03B[0xCD] != 0) {
        Sys->unk_03B[0xD0] -= wk->unk_4B3[0x25];
        to_over_sub(wk);
        return;
    }
    if (Sys->unk_000[0x2E] != 0 || Sys->unk_032 != 0 || CS_Pause_Work.unk_00 != 0) {
        return;
    }
    if (wk->unk_548 == 1) {
        x = 0x1AD;
    } else {
        x = 0x47;
    }
    *(s16 *)wk->unk_4D2 -= 1;
    if (*(s16 *)wk->unk_4D2 == 0) {
        *(s16 *)wk->unk_4D2 = 0x78;
        wk->unk_4D0 -= 1;
    }
    if (wk->unk_4D0 == 0) {
        Sys->unk_03B[0xD0] -= wk->unk_4B3[0x25];
        to_over_sub(wk);
        return;
    }
    GTrPrint((s16)x, Sys->unk_03B[0xD8], 9, anon_229_003CC728, wk->unk_4D0 - 1);
    if (*(u16 *)((u8 *)Psw + ((wk->unk_548 & 1) * 0x14)) & 0x8000) {
        to_continue_init(wk);
        to_attend_sub(wk);
        CpSnd_na_vo_Req(0x7C, 8);
        CpSnd_cm_sd_Req(0x92, 8);
        CpSnd_na_vo_Req((((s32)(Rnd() & 0xFFFF) % 3) + 0x7D) & 0xFF, 8);
        CpSnd_sl_vo_Req(7, 8, 0);
        sdStreamStopN();
    }
    if (wk->unk_4D0 < 9 && wk->unk_4D0 != 0 && wk->unk_4C8[4] == 2 && (*(u16 *)((u8 *)&Psw[2] + ((wk->unk_548 & 1) * 0x14)) & 0x770)) {
        wk->unk_4D0 -= 1;
    }
    if (wk->unk_4D0 == 0) {
        Sys->unk_03B[0xD0] -= wk->unk_4B3[0x25];
        to_over_sub(wk);
    }
}

extern CS_PAUSE_WORK CS_Pause_Work;
void pl_entry(PLW *wk);
void pl_entry(PLW *wk) {
    s8 mode = Sys->unk_000[2];
    if (mode == 5) goto call;
    if (Sys->unk_000[0x2e] == 0) {
        if (Sys->unk_032 == 0) {
            if (CS_Pause_Work.unk_00 == 0) goto call;
            return;
        }
    }
    return;
call:
    pl_entry_jmp__237[wk->unk_4B3[0x1A]](wk);
}

M2C_UNK rank_data_set();
M2C_UNK sort_score(PLW *);
M2C_UNK sort_survival(PLW *);
M2C_UNK sort_win(PLW *);
extern u8 rank_type_tbl__249[4];
void pl_entry_init(PLW *wk);
void pl_entry_init(PLW *wk) {
    s32 i;
    s8 temp_a0;
    s8 temp_a0_2;
    s8 var_a2;

    rank_data_set();
    if (Sys->unk_03B[0xB] == 1) {
        wk->unk_550[0] = 0xA;
        sort_survival(wk);
    } else {
        sort_score(wk);
        sort_win(wk);
        wk->unk_550[0] = wk->unk_550[1];
        temp_a0 = wk->unk_550[2];
        if (temp_a0 < wk->unk_550[1]) {
            wk->unk_550[0] = temp_a0;
        }
    }
    if (wk->unk_550[0] < 0xA) {
        for (i = 0; i < 3; i++) {
            *(wk->unk_558 + 0x18 + i) = 0x2B;
        }
        wk->unk_558[0x1B] = 0x2A;
        wk->unk_4D0 = 0xE10;
        M2C_FIELD(wk, s16 *, 0x4D2) = 0x960;
        M2C_FIELD(wk, s16 *, 0x4D4) = 0;
        M2C_FIELD(wk, s16 *, 0x4D6) = 0x28;
        wk->unk_4C8[6] = 0;
        wk->unk_4C8[7] = 1;
        wk->unk_550[3] = 0;
    }
    wk->unk_4C8[5] += 1;
    var_a2 = 0;
    if (Sys->unk_03B[0xB] != 1) {
        wk->unk_550[0] = wk->unk_550[1];
        temp_a0_2 = wk->unk_550[2];
        if (temp_a0_2 < wk->unk_550[1]) {
            wk->unk_550[0] = temp_a0_2;
            var_a2 = 1;
        }
    }
    if (wk->unk_550[0] < 0xA) {
        Sys->unk_000[0x26] = var_a2;
        M2C_FIELD(Sys, s8 *, 0x178) = (s8) (M2C_FIELD(Sys, s8 *, 0x178) | wk->unk_4C8[0x10]);
        if (Sys->unk_03B[0xB] == 0) {
            Sys->unk_03B[0x1D] = Sys->unk_03B[0x13];
        } else {
            Sys->unk_03B[0x1D] = 0;
        }
        Sys->unk_03B[0x1F] = (s8) rank_type_tbl__249[Sys->unk_03B[0x1D]];
        return;
    }
    wk->unk_4C8[4] = 4;
    wk->unk_4C8[5] = 0;
    wk->unk_4C8[6] = 0;
    wk->unk_4C8[7] = 0;
    wk->unk_4D0 = 0xC8;
    M2C_FIELD(wk, s16 *, 0x4D2) = 0;
    M2C_FIELD(wk, s16 *, 0x4D4) = 0;
}

extern char *score_name_conv_tbl[];
extern char *score_rank_conv_tbl[];
extern char anon_330_003CC738[];
extern void (*pl_entry_jp__292[])();
void pl_entry_mv(PLW *wk);
void pl_entry_mv(PLW *wk) {
    s32 x;
    s32 i;
    s32 y;
    s32 n;
    u8 hi;
    u8 lo;

    if (Sys->unk_03B[0xD7] != 0) {
        return;
    }
    pl_entry_jp__292[wk->unk_4C8[6]](wk);
    if (wk->unk_548 == 1) {
        x = 0x1AD;
    } else {
        x = 0x47;
    }
    n = wk->unk_550[0] + 1;
    hi = n / 10;
    lo = n - hi * 10;
    if (hi != 0) {
        GTrPrint((s16)x, Sys->unk_03B[0xD8], 9, anon_330_003CC738, score_name_conv_tbl[hi + 28]);
    } else {
        GTrPrint((s16)x, Sys->unk_03B[0xD8], 9, anon_330_003CC738, score_name_conv_tbl[42]);
    }
    GTrPrint((s16)(x + 0x10), Sys->unk_03B[0xD8], 9, anon_330_003CC738, score_name_conv_tbl[lo + 28]);
    if (wk->unk_550[0] < 3) {
        GTrPrint((s16)(x + 0x20), Sys->unk_03B[0xD8], 9, anon_330_003CC738, score_rank_conv_tbl[wk->unk_550[0]]);
    } else {
        GTrPrint((s16)(x + 0x20), Sys->unk_03B[0xD8], 9, anon_330_003CC738, score_rank_conv_tbl[3]);
    }
    y = x + 0x40;
    for (i = 0; i < 4; i++, y += 0x10) {
        if (wk->unk_4C8[6] == 5) {
            if (wk->unk_4C8[7] != 0) {
                GTrPrint((s16)y, Sys->unk_03B[0xD8], 9, anon_330_003CC738, score_name_conv_tbl[wk->unk_558[i + 0x18]]);
            } else {
                GTrPrint((s16)y, Sys->unk_03B[0xD8], 10, anon_330_003CC738, score_name_conv_tbl[wk->unk_558[i + 0x18]]);
            }
        } else if (i != wk->unk_4C8[6] || wk->unk_4C8[7] != 0) {
            GTrPrint((s16)y, Sys->unk_03B[0xD8], 9, anon_330_003CC738, score_name_conv_tbl[wk->unk_558[i + 0x18]]);
        } else if (wk->unk_558[i + 0x18] == 0x2B) {
            GTrPrint((s16)y, Sys->unk_03B[0xD8], 9, anon_330_003CC738, score_name_conv_tbl[42]);
        } else {
            GTrPrint((s16)y, Sys->unk_03B[0xD8], 9, anon_330_003CC738, score_name_conv_tbl[43]);
        }
    }
}

void pl_entry_mv02();
extern u16 Psw[];
static s32 name_time_limit(PLW *wk);
static s32 name_time_limit(PLW *wk) {
    s32 var_a0;
    u8 *base = (u8 *)wk;

    if (*(u16 *)((u8 *)&Psw[2] + ((((s8 *)wk)[0x548] & 1) * 0x14)) & 0x8000) {
        *(s16 *)(base + 0x4D2) = 1;
        *(s16 *)(base + 0x4D0) = 1;
        CpSnd_cm_sd_Req(0x92, 8);
    }
    *(s16 *)(base + 0x4D0) -= 1;
    *(s16 *)(base + 0x4D2) -= 1;
    if (*(s16 *)(base + 0x4D0) <= 0 || *(s16 *)(base + 0x4D2) <= 0) {
        var_a0 = ((s8 *)wk)[0x4CE];
        while (var_a0 < 3) {
            *(u8 *)(base + var_a0 + 0x570) = 0x2A;
            var_a0 += 1;
        }
        pl_entry_mv02(wk);
        return 1;
    }
    return 0;
}

static void ne_flash_sub();
static void ne_flash_sub(PLW *wk) {

    M2C_FIELD(wk, s16 *, 0x4D6) = (s16) (M2C_FIELD(wk, s16 *, 0x4D6) - 1);
    if (M2C_FIELD(wk, s16 *, 0x4D6) <= 0) {
        wk->unk_4B3[0x1C] ^= 1;
        if (wk->unk_4B3[0x1B] == 5) {
            ((struct { s8 p[0x4d6]; s16 v; } *)wk)->v = 1;
        } else {
            if (wk->unk_4B3[0x1C] != 0) {
                ((struct { s8 p[0x4d6]; s16 v; } *)wk)->v = 0x28;
            } else {
                ((struct { s8 p[0x4d6]; s16 v; } *)wk)->v = 0x14;
            }
        }
    }
}

static void ne_flash_reset(PLW *wk) {
    M2C_FIELD(wk, s16 *, 0x4D6) = 0x28;
    wk->unk_4B3[0x1C] = 1;
}

static void ne_to_end(PLW *wk);
static void ne_to_end(PLW *wk) {
    s8 i;

    M2C_FIELD(wk, s8 *, 0x4CE) = 5;
    wk->unk_4D0 = 0x78;
    M2C_FIELD(wk, s16 *, 0x4D2) = 0x28;
    M2C_FIELD(wk, s16 *, 0x4D6) = 1;
    Sys->unk_03B[0x13D] &= ~M2C_FIELD(wk, s8 *, 0x4D8);
    for (i = 0; i < 3; i++) {
        if (wk->unk_558[0x18 + i] != 0x31 && (wk->unk_550[3] & (1 << i))) {
            continue;
        }
        wk->unk_558[0x18 + i] = 0x2A;
    }
    wk->unk_558[0x1B] = 0x2A;
}

static void rename_sub();
static void rename_sub(PLW *wk) {
    s8 var_v1;

    if (Rnd() & 1) {
        wk->unk_558[0x18] = 2;
        var_v1 = 0xF;
        wk->unk_558[0x19] = 0;
        wk->unk_558[0x1A] = var_v1;
    } else {
        wk->unk_558[0x18] = 2;
        wk->unk_558[0x19] = 0xE;
        var_v1 = 0xC;
        wk->unk_558[0x1A] = var_v1;
    }
    wk->unk_558[0x1B] = 0x2A;
    wk->unk_550[3] = 7;
}

extern u8 slang_rename_tbl[];
static void rename_sub2(void *arg0, s8 arg1);
static void rename_sub2(void *arg0, s8 arg1) {
    s8 i = 0;
    s32 pos;
    s8 *p = (s8 *)slang_rename_tbl + arg1 * 3;
    while ((pos = (s8)i) < 3) {
        M2C_FIELD((s8 *)arg0 + pos, s8 *, 0x570) = M2C_FIELD(p, s8 *, -0x33);
        p++;
        i++;
    }
    M2C_FIELD(arg0, s8 *, 0x573) = 0x2A;
    M2C_FIELD(arg0, s8 *, 0x553) = 7;
}

extern s8 slang_tbl[];
static void slang_check(PLW *wk);
static void slang_check(PLW *wk) {
    s8 i;
    s8 j;
    s8 n;

    for (i = 0; i < 21; i++) {
        n = 0;
        if (i >= 17) {
            for (j = 0; j < 3; j++) {
                if (wk->unk_558[0x18 + j] != slang_tbl[i * 3 + j]) {
                    break;
                }
                n++;
            }
            if (n == 3) {
                rename_sub2(wk, i);
                return;
            }
        } else {
            for (j = 0; j < 3; j++) {
                if (wk->unk_558[0x18 + j] != slang_tbl[i * 3 + j]) {
                    break;
                }
                n++;
            }
            if (n == 3) {
                rename_sub(wk);
                return;
            }
        }
    }
}

void pl_entry_mv00(PLW *wk);
void pl_entry_mv00(PLW *wk) {
    u32 temp_a0;

    if (name_time_limit(wk) != 0) {
        return;
    }
    temp_a0 = *(u16 *)((u8 *)&Psw[2] + ((wk->unk_548 & 1) * 0x14));
    if (temp_a0 & 0x770) {
        *(s16 *)wk->unk_4D2 += 0x12C;
        ne_flash_reset(wk);
        if (*(s16 *)&wk->unk_4D2[2] == 0x30) {
            wk->unk_558[wk->unk_4C8[6] + 0x18] = 0x2B;
            wk->unk_4C8[6] -= 1;
            if (wk->unk_4C8[6] < 0) {
                wk->unk_4C8[6] = 0;
                wk->unk_558[wk->unk_4C8[6] + 0x18] = 0;
            }
            wk->unk_550[3] ^= 1 << wk->unk_4C8[6];
            *(s16 *)&wk->unk_4D2[2] = wk->unk_558[wk->unk_4C8[6] + 0x18];
            CpSnd_cm_sd_Req(0x9C, 8);
        } else if (*(s16 *)&wk->unk_4D2[2] == 0x31) {
            CpSnd_cm_sd_Req(0x92, 8);
            pl_entry_mv02(wk);
        } else {
            CpSnd_cm_sd_Req(0x9B, 8);
            wk->unk_550[3] |= 1 << wk->unk_4C8[6];
            wk->unk_4C8[6] += 1;
            if (wk->unk_4C8[6] == 3) {
                wk->unk_558[0x1B] = 0x31;
                *(s16 *)&wk->unk_4D2[2] = 0;
            }
        }
    } else {
        if ((temp_a0 & 3) || (*(u16 *)((u8 *)&Psw[8] + ((wk->unk_548 & 1) * 0x14)) & 3)) {
            ne_flash_reset(wk);
        } else {
            ne_flash_sub(wk);
        }
        if (*(u16 *)((u8 *)&Psw[2] + ((wk->unk_548 & 1) * 0x14)) == 2 || *(u16 *)((u8 *)&Psw[8] + ((wk->unk_548 & 1) * 0x14)) == 2) {
            CpSnd_cm_sd_Req(0x9A, 8);
            *(s16 *)&wk->unk_4D2[2] += 1;
            *(s16 *)&wk->unk_4D2[2] = (*(s16 *)&wk->unk_4D2[2] + 50) % 50;
        }
        if (*(u16 *)((u8 *)&Psw[2] + ((wk->unk_548 & 1) * 0x14)) == 1 || *(u16 *)((u8 *)&Psw[8] + ((wk->unk_548 & 1) * 0x14)) == 1) {
            CpSnd_cm_sd_Req(0x9A, 8);
            *(s16 *)&wk->unk_4D2[2] -= 1;
            *(s16 *)&wk->unk_4D2[2] = (*(s16 *)&wk->unk_4D2[2] + 50) % 50;
        }
        wk->unk_558[wk->unk_4C8[6] + 0x18] = wk->unk_4D2[2];
    }
}

void pl_entry_mv01(PLW *wk);
void pl_entry_mv01(PLW *wk) {
    u32 temp_a0;

    if (name_time_limit(wk) != 0) {
        return;
    }
    temp_a0 = *(u16 *)((u8 *)&Psw[2] + ((wk->unk_548 & 1) * 0x14));
    if (temp_a0 & 0x770) {
        ne_flash_reset(wk);
        if (M2C_FIELD(wk, s16 *, 0x4D4) != 0) {
            M2C_FIELD(wk, s16 *, 0x4D2) += 0x12C;
            wk->unk_558[wk->unk_4C8[6] + 0x18] = 0x2A;
            wk->unk_4C8[6] -= 1;
            *(s16 *)&wk->unk_4C8[0xC] = wk->unk_558[wk->unk_4C8[6] + 0x18];
            wk->unk_550[3] ^= 1 << wk->unk_4C8[6];
            CpSnd_cm_sd_Req(0x9C, 8);
            return;
        }
        slang_check(wk);
        ne_to_end(wk);
        CpSnd_cm_sd_Req(0x92, 8);
        return;
    }
    if ((temp_a0 & 3) || (*(u16 *)((u8 *)&Psw[8] + ((wk->unk_548 & 1) * 0x14)) & 3)) {
        ne_flash_reset(wk);
    } else {
        ne_flash_sub(wk);
    }
    if (*(u16 *)((u8 *)&Psw[2] + ((wk->unk_548 & 1) * 0x14)) == 2 || *(u16 *)((u8 *)&Psw[8] + ((wk->unk_548 & 1) * 0x14)) == 2) {
        CpSnd_cm_sd_Req(0x9A, 8);
        M2C_FIELD(wk, s16 *, 0x4D4) += 1;
    }
    if (*(u16 *)((u8 *)&Psw[2] + ((wk->unk_548 & 1) * 0x14)) == 1 || *(u16 *)((u8 *)&Psw[8] + ((wk->unk_548 & 1) * 0x14)) == 1) {
        CpSnd_cm_sd_Req(0x9A, 8);
        M2C_FIELD(wk, s16 *, 0x4D4) -= 1;
    }
    M2C_FIELD(wk, s16 *, 0x4D4) &= 1;
    wk->unk_558[0x1B] = 0x31 - wk->unk_4C8[0xC];
}

void pl_entry_mv02(PLW *wk) {
    if (wk->unk_550[3] != 0) {
        slang_check(wk);
    } else {
        rename_sub(wk);
    }
    ne_to_end(wk);
}

typedef struct {
    s8 pad0[4];
    s8 flag;
    s8 pad5[3];
    s8 name[3];
    s8 padB[0x15];
} RANK_REC;
extern RANK_REC RankingWork[8][11];
void pl_entry_mv03(PLW *wk);
void pl_entry_mv03(PLW *wk) {
    s32 r;
    s8 i;
    s8 c;

    wk->unk_4D0 = wk->unk_4D0 - 1;
    if (wk->unk_4D0 == 0) {
        wk->unk_4C8[4] = 4;
        wk->unk_4C8[5] = 0;
        wk->unk_4C8[6] = 0;
        wk->unk_4C8[7] = 0;
        wk->unk_4D0 = 0x3C;
        M2C_FIELD(wk, s16 *, 0x4D2) = 0;
        M2C_FIELD(wk, s16 *, 0x4D4) = 0;
        for (i = 0; i < 4; i++) {
            c = wk->unk_558[i + 0x18];
            if (c == 0x31 || c == 0x30) {
                wk->unk_558[i + 0x18] = 0x2A;
            }
            r = Sys->unk_03B[0x13];
            if (Sys->unk_03B[0xB] != 1) {
                if (wk->unk_550[1] < 0xA) {
                    RankingWork[r][wk->unk_550[1]].name[0] = wk->unk_558[0x18];
                    RankingWork[r][wk->unk_550[1]].name[1] = wk->unk_558[0x19];
                    RankingWork[r][wk->unk_550[1]].name[2] = wk->unk_558[0x1A];
                    RankingWork[r][wk->unk_550[1]].flag = 1;
                }
                if (wk->unk_550[2] < 0xA) {
                    RankingWork[r + 3][wk->unk_550[2]].name[0] = wk->unk_558[0x18];
                    RankingWork[r + 3][wk->unk_550[2]].name[1] = wk->unk_558[0x19];
                    RankingWork[r + 3][wk->unk_550[2]].name[2] = wk->unk_558[0x1A];
                    RankingWork[r + 3][wk->unk_550[2]].flag = 1;
                }
            } else {
                RankingWork[r + 6][wk->unk_550[0]].name[0] = wk->unk_558[0x18];
                RankingWork[r + 6][wk->unk_550[0]].name[1] = wk->unk_558[0x19];
                RankingWork[r + 6][wk->unk_550[0]].name[2] = wk->unk_558[0x1A];
                RankingWork[r + 6][wk->unk_550[0]].flag = 1;
            }
        }
        return;
    }
    if (*(s16 *)wk->unk_4D2 != 0) {
        *(s16 *)wk->unk_4D2 -= 1;
    }
    if (*(s16 *)wk->unk_4D2 > 0) {
        ne_flash_sub(wk);
        return;
    }
    ne_flash_reset(wk);
}

extern u16 Psw[];
extern char anon_552_003CC740[];
void pl_over(PLW *wk);
void pl_over(PLW *wk) {
    struct { s8 p[0x4d0]; s16 v; } *fa_wk_4D0;
    struct { s8 p[0x4d2]; s16 v; } *fa_wk_4D2;
    s64 var_v0;

    fa_wk_4D2 = (void *)wk;
    fa_wk_4D0 = (void *)wk;
    if (wk->unk_548 == 1) {
        var_v0 = 0x1B4;
    } else {
        var_v0 = 0x4E;
    }
    GTrPrint((s16)var_v0, Sys->unk_03B[0xD8], 9, anon_552_003CC740);
    fa_wk_4D0->v = (s16) (fa_wk_4D0->v - 1);
    if ((fa_wk_4D0->v == 0) || (*(u16 *)((u8 *)Psw + ((wk->unk_548 & 1) * 0x14)) & 0x8000)) {
        wk->unk_4B3[0x19] = 0;
        wk->unk_4B3[0x1A] = 0;
        fa_wk_4D0->v = 0;
        fa_wk_4D2->v = 0;
        to_game_init(wk);
        Sys->unk_000[0x2C] -= wk->unk_4B3[0x25];
    }
}

void BossModeCk(PLW *);
void to_game_init(PLW *wk) {
    wk->unk_518[2] = 0;
    wk->unk_4B3[0x26] = 0;
    wk->unk_4B3[0x27] = 1;
    wk->unk_550[1] = 0xA;
    wk->unk_550[2] = 0xA;
    M2C_FIELD(wk, s32 *, 0x558) = 0;
    M2C_FIELD(wk, s32 *, 0x55C) = 0;
    M2C_FIELD(wk, s32 *, 0x560) = 0;
    M2C_FIELD(wk, s32 *, 0x4E4) = 0;
    M2C_FIELD(wk, s32 *, 0x530) = 0x186A0;
    wk->unk_4B3[0x28] = 0;
    wk->unk_54B[0] = 0;
    wk->unk_518[0x17] = 0;
    wk->unk_518[0x2B] = 0;
    wk->unk_518[0x2C] = 0;
    wk->unk_518[0x2D] = 0;
    wk->unk_546 = 0;
    Sys->unk_13F[0xB + wk->unk_548] = 0;
    Sys->unk_13F[0xD + wk->unk_548] = 0;
    Sys->unk_13F[0x3D + wk->unk_548] = 0;
    Sys->unk_13F[0x3B + wk->unk_548] = 0;
    BossModeCk(wk);
}

static void to_continue_init(PLW *wk) {
    s8 temp_v0;

    temp_v0 = wk->unk_4B3[0x26] + 1;
    wk->unk_4B3[0x26] = temp_v0;
    if ((s8) temp_v0 > 0x9) {
        wk->unk_4B3[0x26] = 9;
    }
    wk->unk_558[0x16] = 0;
    M2C_FIELD(wk, s32 *, 0x530) = (s32) M2C_FIELD(wk, s32 *, 0x4E8);
    wk->unk_4B3[0x28] = 0;
    wk->unk_546 = 0;
    cont_nando();
}

static void to_attend_sub(PLW *wk) {
    Sys->unk_000[0x2C] |= wk->unk_4B3[0x25];
    Sys->unk_03B[0xC9] |= wk->unk_4B3[0x25];
    Sys->unk_03B[0xCF] = 1;
    Sys->unk_033[0] = 0;
    Sys->unk_032 = 1;
    wk->unk_4B3[0x19] = 1;
    wk->unk_4B3[0x1A] = 0;
}

static void to_continue_sub(PLW *wk) {
    wk->unk_4B3[0x19] = 2;
    wk->unk_4B3[0x1A] = 0;
    wk->unk_4D0 = 0xA;
    M2C_FIELD(wk, s16 *, 0x4D2) = 0x50;
}

static void to_over_sub(PLW *wk) {
    wk->unk_4B3[0x19] = 3;
    wk->unk_4B3[0x1A] = 0;
    wk->unk_4B3[0x26] = 0;
    wk->unk_550[1] = 0xA;
    wk->unk_550[2] = 0xA;
}
