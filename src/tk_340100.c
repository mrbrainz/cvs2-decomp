#include "common.h"
#include "plw.h"
#include "m2c.h"

typedef struct {
    u8 pad0[0xD];
    u8 unk_0D;
} TkWakuSub;
typedef struct {
    u8 pad0[2];
    s8 unk_02;
    u8 pad3[1];
    s8 unk_04;
    u8 pad5[0xF];
    TkWakuSub *unk_14;
    u8 pad18[4];
    s16 unk_1C;
} TkWaku;
s64 Ave_PppFinish();
extern s32 AveSifRPCResult;
s64 PppFinish();
s64 PppFinish(void) {
    s64 var_v0;

    var_v0 = (s64) (Ave_PppFinish() << 0x30) >> 0x30;
    if (AveSifRPCResult == -2) {
        var_v0 = -2;
    }
    return var_v0;
}

s64 Ave_PppDisp();
extern s32 AveSifRPCResult;
s64 PppCleanup();
s64 PppCleanup(void) {
    s64 var_v0;

    var_v0 = (s64) (Ave_PppDisp() << 0x30) >> 0x30;
    if (AveSifRPCResult == -2) {
        var_v0 = -2;
    }
    return var_v0;
}

static void tk_eff_waku(TkWaku *arg0);
static void tk_eff0_mv_003410A0(PLW *arg0);
static void tk_eff1_mv(PLW *arg0);
static void tk_eff2_mv();
static void tk_eff3_mv(void *arg0);
extern s8 reguration_read_num;
static void tk_eff_cursor1_mv_003412B0(PLW *arg0);
static void tk_eff_mv_00340DD0(void *arg0);
void *tk_eff_set(s32, s16, void *);
void nwSetChar_RulesAndRegulation(void *arg0);
void nwSetChar_RulesAndRegulation(void *arg0) {
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v0_3;
    void *temp_v0_4;
    void *temp_v0_5;
    void *temp_v0_6;
    void *temp_v0_7;
    void *temp_v0_8;

    tk_bg_set();
    if (M2C_FIELD(arg0, u8 *, 6) == 0) {
        M2C_FIELD(arg0, s8 *, 0xD) = 0;
        M2C_FIELD(arg0, s8 *, 0xE) = 0;
        temp_v0 = (void *) (tk_eff_set(6, 2, tk_eff0_mv_003410A0));
        M2C_FIELD(temp_v0, void **, 0x14) = arg0;
        M2C_FIELD(temp_v0, s8 *, 0x20) = 0;
        M2C_FIELD(temp_v0, s8 *, 2) = 1;
        temp_v0_2 = (void *) (tk_eff_set(6, 2, tk_eff1_mv));
        M2C_FIELD(temp_v0_2, void **, 0x14) = arg0;
        M2C_FIELD(temp_v0_2, s8 *, 0x20) = 0;
        M2C_FIELD(temp_v0_2, s8 *, 2) = 0;
    } else {
        M2C_FIELD(arg0, s8 *, 3) = 2;
        M2C_FIELD(arg0, s8 *, 4) = 0;
        M2C_FIELD(arg0, s8 *, 0xD) = 0;
        M2C_FIELD(arg0, s8 *, 0xE) = 2;
        temp_v0_3 = (void *) (tk_eff_set(6, 5, (s32 *) tk_eff2_mv));
        M2C_FIELD(temp_v0_3, void **, 0x14) = arg0;
        M2C_FIELD(temp_v0_3, s8 *, 2) = 1;
        temp_v0_4 = (void *) (tk_eff_set(6, 0x22, (s32 *) tk_eff2_mv));
        M2C_FIELD(temp_v0_4, void **, 0x14) = arg0;
        M2C_FIELD(temp_v0_4, s8 *, 2) = 1;
    }
    temp_v0_5 = (void *) (tk_eff_set(6, 4, tk_eff_waku));
    M2C_FIELD(temp_v0_5, void **, 0x14) = arg0;
    M2C_FIELD(temp_v0_5, s8 *, 0x20) = 0;
    M2C_FIELD(temp_v0_5, s8 *, 2) = 1;
    temp_v0_6 = (void *) (tk_eff_set(6, 2, tk_eff_mv_00340DD0));
    M2C_FIELD(temp_v0_6, void **, 0x14) = arg0;
    M2C_FIELD(temp_v0_6, s8 *, 0x20) = 0;
    M2C_FIELD(temp_v0_6, s8 *, 2) = 0;
    temp_v0_7 = (void *) (tk_eff_set(6, 0x27, tk_eff3_mv));
    M2C_FIELD(temp_v0_7, void **, 0x14) = arg0;
    M2C_FIELD(temp_v0_7, s8 *, 0x20) = 0;
    M2C_FIELD(temp_v0_7, s8 *, 2) = 0;
    if ((u8) reguration_read_num != 0) {
        temp_v0_8 = (void *) (tk_eff_set(6, 0x21, tk_eff0_mv_003410A0));
        M2C_FIELD(temp_v0_8, void **, 0x14) = arg0;
        M2C_FIELD(temp_v0_8, s8 *, 2) = 0;
        M2C_FIELD(temp_v0_8, s8 *, 0x20) = 1;
    }
    M2C_FIELD(tk_eff_set(6, 1, tk_eff_cursor1_mv_003412B0), void **, 0x14) = arg0;
    net_time_disp();
}

typedef struct { s16 f0; u8 f2; u8 f3; } EntryWk;
extern u8 COM_R_No_0;
void nwSetChar_RulesAndRegulation(void *arg0);
static M2C_UNK entry_init_00340310();
static M2C_UNK entry_init_00340310();
static M2C_UNK entry_init_00340310(arg0)
    void *arg0;
{
    EntryWk *wk = (EntryWk *)arg0;
    u8 temp_a1;

    temp_a1 = wk->f3;
    switch (temp_a1) {
    case 0:
        wk->f3 = temp_a1 + 1;
        wk->f0 = 0x14;
        if (COM_R_No_0 == 3) {
            screen_fade_set(-0x01000000, 0x14, 1);
            break;
        }
        break;
    case 1:
        wk->f0 = wk->f0 - 1;
        if (wk->f0 < 0) {
            *(u8 *)&wk->f3 += 1;
            Dcon_Work_Init();
            net_char_load(4);
            break;
        }
        break;
    case 2:
        *(u8 *)&wk->f2 += 1;
        wk->f3 = 0;
        nwSetChar_RulesAndRegulation(arg0);
        if (COM_R_No_0 != 3) {
            screen_fade_set(-1, 0x3C, 0);
            break;
        }
        screen_fade_set(-0x01000000, 0x14, 0);
        break;
    }
}

s32 tk_sw_on_ck(s32);
s32 tk_lever_ck(u8 *, s32, s32);
void Sound_Heart_SYSTEM(s32, s32);
void tk_disp_dialog2();
void tk_erase_dialog(u8);
extern s8 dialog_signal;
extern s16 *sub_kiyaku_tbl[];
static void To_Regulation_Exit();
M2C_UNK entry_move_00340410(arg0)
    void *arg0;
{
    u8 *w = (u8 *)arg0;
    s32 n;

    switch (w[3]) {
    case 0:
        switch (w[4]) {
        case 0:
            w[4]++;
            w[0xC] = 0;
            w[0xD] = 0;
            w[0xE] = 0;
            break;
        case 1:
            if (tk_sw_on_ck(0x20)) {
                w[4]++;
                *(s16 *)w = 0x10;
                Sound_Heart_SYSTEM(0, 0x92);
                break;
            }
            if (tk_sw_on_ck(0x10)) {
                w[2] = 2;
                w[3] = 0;
                w[4] = 0;
                Sound_Heart_SYSTEM(0, 0x93);
                break;
            }
            if (tk_lever_ck(w + 7, (u8)reguration_read_num != 0 ? 0x10 : 0xF, 2)) {
                w[0xC] = 1;
            }
            break;
        case 2:
            *(s16 *)w = *(s16 *)w - 1;
            if (*(s16 *)w < 0) {
                if (w[7] != 0x10) {
                    w[3]++;
                    w[4] = 0;
                    w[0xD] = 1;
                    w[0xE] = 1;
                    w[8] = sub_kiyaku_tbl[w[7]][0];
                    w[9] = 0;
                } else {
                    w[3] = 2;
                    w[4] = 0;
                    w[0xD] = 0;
                    w[0xE] = 2;
                }
            }
            break;
        }
        break;
    case 1:
        switch (w[4]) {
        case 0:
            w[4]++;
            w[8] = sub_kiyaku_tbl[w[7]][0];
            w[0xC] = 1;
            w[9] = 0;
            break;
        case 1:
            if (tk_sw_on_ck(0x10)) {
                w[2] = 1;
                w[3] = 0;
                w[4] = 0;
                Sound_Heart_SYSTEM(0, 0x93);
                break;
            }
            if (tk_lever_ck(w + 9, (u8)(w[8] - 1), 2)) {
                w[0xC] = 1;
            }
            break;
        }
        break;
    case 2:
        switch (w[4]) {
        case 0:
            w[4]++;
            w[8] = 0;
            w[9] = 0;
            w[0xD] = 0;
            break;
        case 1:
            if (tk_sw_on_ck(0x20)) {
                w[4]++;
                w[0xD] = 1;
                Sound_Heart_SYSTEM(0, 0x92);
                break;
            }
            if (tk_sw_on_ck(0x10)) {
                if (w[6] == 0) {
                    w[2] = 1;
                    w[3] = 0;
                    w[4] = 0;
                    Sound_Heart_SYSTEM(0, 0x93);
                }
                break;
            }
            if (w[6] == 0) {
                n = (u8)(reguration_read_num - 1);
            } else {
                n = (u8)reguration_read_num;
            }
            if (tk_lever_ck(w + 8, n, 2)) {
                if ((u8)reguration_read_num == w[8]) {
                    w[4] = 3;
                    w[0xE] = 3;
                    w[9] = 1;
                }
            }
            break;
        case 2:
            if (tk_sw_on_ck(0x10)) {
                w[4] = 1;
                w[0xD] = 0;
                Sound_Heart_SYSTEM(0, 0x93);
            }
            break;
        case 3:
            if (tk_lever_ck(w + 8, (u8)reguration_read_num, 2)) {
                if (tk_sw_on_ck(1)) {
                    w[4] = 1;
                    w[0xE] = 2;
                    w[8] = reguration_read_num - 1;
                }
                break;
            }
            if (tk_sw_on_ck(0x20)) {
                w[0xC] = 1;
                Sound_Heart_SYSTEM(0, 0x92);
                if (w[9] == 0) {
                    w[4] = 4;
                    w[5] = 0;
                } else {
                    w[4] = 5;
                    w[5] = 0;
                }
                break;
            }
            if (tk_sw_on_ck(0x10)) {
                if (w[9] == 0) {
                    w[9] = 1;
                    Sound_Heart_SYSTEM(0, 0x93);
                }
                break;
            }
            tk_lever_ck(w + 9, 1, 3);
            break;
        case 4:
            switch (w[5]) {
            case 0:
                w[5]++;
                *(s16 *)w = 0x10;
                break;
            case 1:
                *(s16 *)w = *(s16 *)w - 1;
                if (*(s16 *)w < 0) {
                    w[5]++;
                    w[0xC] = 0;
                    w[0xB] = 1;
                    *(s16 *)w = 0x20;
                    tk_disp_dialog2(0x19, w + 0xB);
                }
                break;
            case 2:
                *(s16 *)w = *(s16 *)w - 1;
                if (*(s16 *)w < 0) {
                    w[5]++;
                }
                break;
            case 3:
                tk_lever_ck(w + 0xB, 1, 2);
                if (tk_sw_on_ck(0x20)) {
                    dialog_signal = 1;
                    Sound_Heart_SYSTEM(0, 0x92);
                    if (w[0xB] == 0) {
                        w[5]++;
                        *(s16 *)w = 0x10;
                    } else {
                        w[5] = 6;
                        *(s16 *)w = 0x10;
                    }
                    break;
                }
                if (tk_sw_on_ck(0x10)) {
                    w[5] = 6;
                    *(s16 *)w = 0;
                    Sound_Heart_SYSTEM(0, 0x93);
                }
                break;
            case 4:
                *(s16 *)w = *(s16 *)w - 1;
                if (*(s16 *)w < 0) {
                    To_Regulation_Exit(arg0, 0);
                }
                break;
            case 5:
                *(s16 *)w = *(s16 *)w - 1;
                if (*(s16 *)w < 0) {
                    To_Regulation_Exit(arg0, 0);
                }
                break;
            case 6:
                *(s16 *)w = *(s16 *)w - 1;
                if (*(s16 *)w < 0) {
                    w[4] = 3;
                    tk_erase_dialog(0x19);
                }
                break;
            }
            break;
        case 5:
            switch (w[5]) {
            case 0:
                w[5]++;
                *(s16 *)w = 0x10;
                break;
            case 1:
                *(s16 *)w = *(s16 *)w - 1;
                if (*(s16 *)w < 0) {
                    w[5]++;
                    w[0xC] = 0;
                    w[0xB] = 1;
                    *(s16 *)w = 0x20;
                    tk_disp_dialog2(0x26, w + 0xB);
                }
                break;
            case 2:
                *(s16 *)w = *(s16 *)w - 1;
                if (*(s16 *)w < 0) {
                    w[5]++;
                }
                break;
            case 3:
                tk_lever_ck(w + 0xB, 1, 2);
                if (tk_sw_on_ck(0x20)) {
                    w[5]++;
                    *(s16 *)w = 0x10;
                    dialog_signal = 1;
                    Sound_Heart_SYSTEM(0, 0x92);
                    break;
                }
                if (tk_sw_on_ck(0x10)) {
                    w[4] = 3;
                    tk_erase_dialog(0x26);
                    Sound_Heart_SYSTEM(0, 0x93);
                }
                break;
            case 4:
                *(s16 *)w = *(s16 *)w - 1;
                if (*(s16 *)w < 0) {
                    if (w[0xB] == 0) {
                        w[5]++;
                        *(s16 *)w = 0x10;
                    } else {
                        w[4] = 3;
                        tk_erase_dialog(0x26);
                    }
                }
                break;
            case 5:
                *(s16 *)w = *(s16 *)w - 1;
                if (*(s16 *)w < 0) {
                    To_Regulation_Exit(arg0, 1);
                }
                break;
            }
            break;
        }
        break;
    }
}


typedef struct { s16 f0; s8 f2; u8 f3; } EntryExitWk;
extern u8 COM_R_No_0;
static void entry_exit_00340C30();
static void entry_exit_00340C30();
static void entry_exit_00340C30(arg0)
EntryExitWk *arg0;
{
    s16 temp_v1_2;
    u8 temp_v1;

    temp_v1 = arg0->f3;
    switch (temp_v1) {
    case 0:
        if (COM_R_No_0 != 3) {
            arg0->f3 = 1U;
            arg0->f0 = 0x28;
            screen_fade_set(-1, 0x28, 1);
            return;
        }
        arg0->f3 = 2U;
        return;
    case 1:
        temp_v1_2 = arg0->f0 - 1;
        arg0->f0 = temp_v1_2;
        if ((s16) temp_v1_2 == 0) {
            arg0->f3 = 2U;
            Dcon_Work_Init();
        case 2:
            arg0->f2 = 3;
        }
        return;
    }
}

static void To_Regulation_Exit();
static void To_Regulation_Exit(void *arg0, s32 arg1) {

    switch (arg1 & 0xFF) {
    case 0:
        M2C_FIELD(arg0, s8 *, 2) = 3;
        break;
    case 1:
        M2C_FIELD(arg0, s8 *, 2) = 4;
        break;
    }
}

static void entry_exit_00340C30();
static M2C_UNK entry_init_00340310();
M2C_UNK entry_move_00340410();
s32 nwSetMenu_RulesAndRegulation();
s32 nwSetMenu_RulesAndRegulation(s32 *arg0) {
    u8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, u8 *, 2);
    switch (temp_v1) {                              /* irregular */
    case 0:
        entry_init_00340310();
block_13:
        break;
    case 1:
        entry_move_00340410();
        goto block_13;
    case 2:
        entry_exit_00340C30();
        goto block_13;
    case 3:
        return 0;
    case 4:
        return 1;
    }
    return -1;
}

extern u8 reguration_tag_buffer[];
extern u8 reguration_text_buffer[];
void nwDispStr_Html(f32, f32, f32, char *);
void nfSetColor(s32);
void nfSetScale(f32, f32);
void nfDisp(f32, f32, f32, char *);
extern u8 anon_277_003E2028[];
extern u8 anon_278_003E2030[];
extern f32 yajirusi_pos[];
extern f32 kiyaku_pos[];
static void tk_eff_mv_00340DD0(void *arg0) {
    u8 *w;
    s32 i;
    u8 *p;
    u8 t;

    w = M2C_FIELD(arg0, u8 **, 0x14);
    t = w[0xE];
    if ((t == 2) || (t == 3)) {
        if (w[0xD] == 0) {
            p = reguration_tag_buffer;
            for (i = 0; i < (s32)(u8)reguration_read_num; i++) {
                nwDispStr_Html(kiyaku_pos[0], kiyaku_pos[1] + (f32)(i * 0x18), 1245.0f, (char *)p);
                p += 0x80;
            }
        } else {
            nwDispStr_Html(kiyaku_pos[0], kiyaku_pos[1], 1245.0f, (char *)(reguration_text_buffer + (w[8] * 0x300)));
        }
    }
    nfSetColor(4);
    nfSetScale(1.0f, 1.0f);
    if (w[0xD] == 0) {
        if (w[0xE] == 0) {
            if ((s32)w[7] < 8) {
                nfDisp(yajirusi_pos[0], yajirusi_pos[1], 1245.0f, (char *)anon_277_003E2028);
                return;
            }
            nfDisp(yajirusi_pos[2], yajirusi_pos[3], 1245.0f, (char *)anon_278_003E2030);
        }
    } else if (w[0xE] == 1) {
        if (w[9] != 0) {
            nfDisp(yajirusi_pos[4], yajirusi_pos[5], 1245.0f, (char *)anon_278_003E2030);
        }
        if ((w[9] + 1) < (s32)w[8]) {
            nfDisp(yajirusi_pos[6], yajirusi_pos[7], 1245.0f, (char *)anon_277_003E2028);
        }
    }
}

static void tk_eff_waku(TkWaku *arg0) {
    TkWakuSub *temp_a2 = arg0->unk_14;
    switch (arg0->unk_04) {
    case 0:
        arg0->unk_04 += 1;
        arg0->unk_02 = 1;
        arg0->unk_1C = temp_a2->unk_0D;
    case 1:
        if (arg0->unk_1C != temp_a2->unk_0D) {
            arg0->unk_1C = temp_a2->unk_0D;
            switch (temp_a2->unk_0D) {
            case 0:
                tk_eff_change(arg0, 4);
                return;
            case 1:
                tk_eff_change(arg0, 6);
                break;
            }
        }
        break;
    }
}

extern s8 reguration_read_num;
extern s16 kiyaku_tbl[];
static void tk_eff0_mv_003410A0(PLW *arg0) {
    s8 temp_a1;
    u8 *temp_a2;

    temp_a1 = arg0->routine_0;
    temp_a2 = (u8 *)arg0->link;
    switch (temp_a1) {
    case 0:
        arg0->routine_0 = temp_a1 + 1;
        /* fallthrough */
    case 1:
        arg0->disp_on = 0;
        if (temp_a2[0xE] == 0) {
            arg0->disp_on = 1;
            if (arg0->unk_020 == 0) {
                if (temp_a2[0xC] != 0) {
                    temp_a2[0xC] = 0;
                    tk_eff_change(arg0, kiyaku_tbl[temp_a2[7]]);
                }
            } else if (((u8)reguration_read_num != 0) && (temp_a2[7] >= 8)) {
                arg0->disp_on = 1;
            } else {
                arg0->disp_on = 0;
            }
        }
        break;
    }
}

extern s16 *sub_kiyaku_tbl[];
static void tk_eff1_mv(PLW *arg0) {
    s8 temp_a1;
    u8 *temp_a2;

    temp_a1 = arg0->routine_0;
    temp_a2 = (u8 *)arg0->link;
    switch (temp_a1) {
    case 0:
        arg0->routine_0 = temp_a1 + 1;
        /* fallthrough */
    case 1:
        arg0->disp_on = 0;
        if (temp_a2[0xE] == 1) {
            if (temp_a2[0xC] != 0) {
                arg0->routine_0 += 1;
                temp_a2[0xC] = 0;
                tk_eff_change(arg0, sub_kiyaku_tbl[temp_a2[7]][temp_a2[9] + 1]);
            }
        }
        break;
    case 2:
        if (temp_a2[0xE] == 1) {
            arg0->disp_on = 1;
            if (temp_a2[0xC] != 0) {
                temp_a2[0xC] = 0;
                tk_eff_change(arg0, sub_kiyaku_tbl[temp_a2[7]][temp_a2[9] + 1]);
            }
        } else {
            arg0->routine_0 = 1;
            arg0->disp_on = 0;
        }
        break;
    }
}

static void tk_eff2_mv(void *arg0) {
    u8 temp_a1;

    temp_a1 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), u8 *, 0xD);
    switch (temp_a1) {                              /* irregular */
    case 0:
        M2C_FIELD(arg0, s8 *, 2) = 1;
        return;
    case 1:
        M2C_FIELD(arg0, s8 *, 2) = 0;
        return;
    }
}

extern f32 agree_cursor_pos[];
extern u8 kiyaku_cursor_pos[];
extern u8 kiyaku_cursor_pos2[];
static void tk_eff_cursor1_mv_003412B0(PLW *arg0) {
    s8 temp_a2;
    u8 *temp_s0;

    temp_a2 = arg0->routine_0;
    temp_s0 = M2C_FIELD(arg0, u8 **, 0x14);
    switch (temp_a2) {
    case 0:
        arg0->routine_0 = (s8) (temp_a2 + 1);
        arg0->disp_on = 1;
        M2C_FIELD(arg0, s32 *, 0x30) = 0;
        M2C_FIELD(arg0, s32 *, 0x28) = (s32) (M2C_FIELD(arg0, s32 *, 0x28) | 0x10);
        M2C_FIELD(arg0, s32 *, 0x48) = 0x3F800000;
        M2C_FIELD(arg0, s32 *, 0x4C) = 0x3F800000;
        M2C_FIELD(arg0, s32 *, 0x4C) = 0x3F800000;
        netInit_Cursor(arg0);
        /* fallthrough */
    case 1:
        if (temp_s0[0xE] == 3) {
            arg0->routine_0 = (s8) (arg0->routine_0 + 1);
            arg0->disp_on = 0;
            M2C_FIELD(arg0, s32 *, 0x38) = 0x3D4CCCCD;
            netInit_Cursor(arg0);
            tk_eff_change(arg0, 0x1A);
            break;
        }
        if (temp_s0[0xD] == 0) {
            arg0->disp_on = 1;
        } else {
            arg0->disp_on = 0;
        }
        tk_bright_sub(arg0);
        if (temp_s0[0xE] == 0) {
            M2C_FIELD(arg0, f32 *, 0x34) = *(f32 *)(kiyaku_cursor_pos + (temp_s0[7] * 4));
            break;
        }
        M2C_FIELD(arg0, f32 *, 0x34) = *(f32 *)(kiyaku_cursor_pos2 + (temp_s0[8] * 4));
        break;
    case 2:
        if (temp_s0[0xE] != 3) {
            arg0->routine_0 = 0;
            arg0->disp_on = 0;
            M2C_FIELD(arg0, s32 *, 0x38) = 0xBDCCCCCD;
            tk_eff_change(arg0, 1);
            break;
        }
        if (temp_s0[0xC] == 0) {
            arg0->disp_on = 1;
            tk_bright_sub(arg0);
            M2C_FIELD(arg0, f32 *, 0x30) = agree_cursor_pos[temp_s0[9]];
            M2C_FIELD(arg0, f32 *, 0x34) = agree_cursor_pos[2];
            M2C_FIELD(arg0, f32 *, 0x48) = agree_cursor_pos[3];
            break;
        }
        arg0->routine_0 = (s8) (temp_a2 + 1);
        netInit_Cursor(arg0);
        break;
    case 3:
        if (temp_s0[0xC] == 0) {
            arg0->routine_0 = 2;
            netInit_Cursor(arg0);
            break;
        }
        tk_kettei_sub(arg0);
        break;
    }
}

static void tk_eff3_mv(void *arg0) {
    u8 temp_v1;
    void *temp_a2;

    temp_a2 = M2C_FIELD(arg0, void **, 0x14);
    temp_v1 = M2C_FIELD(temp_a2, u8 *, 0xD);
    switch (temp_v1) {                              /* irregular */
    case 0:
        if (M2C_FIELD(temp_a2, u8 *, 6) == 0) {
            M2C_FIELD(arg0, s8 *, 2) = 1;
        } else {
            M2C_FIELD(arg0, s8 *, 2) = 0;
        }
        M2C_FIELD(arg0, s32 *, 0x30) = 0x432A0000;
        M2C_FIELD(arg0, s32 *, 0x34) = 0xC30B0000;
        M2C_FIELD(arg0, s32 *, 0x38) = 0x3E19999A;
block_8:;
        break;
    case 1:
        M2C_FIELD(arg0, s8 *, 2) = 1;
        M2C_FIELD(arg0, s32 *, 0x30) = 0x43340000;
        M2C_FIELD(arg0, s32 *, 0x34) = 0xC33D0000;
        M2C_FIELD(arg0, s32 *, 0x38) = 0x3E19999A;
        goto block_8;
    }
}
