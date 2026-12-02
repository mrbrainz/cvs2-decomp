#include "common.h"
#include "plw.h"
#include "m2c.h"

extern u8 LOBBY_JOIN[];
extern u8 anon_66_003E00D0[];
extern u8 anon_67_003E00D8[];
extern s8 dialog_flag;
void nfDisp(f32, f32, f32, void *);
static void tk_dialog_mv02_0032E100(void *arg0);
static void tk_dialog_mv02_0032E100(void *arg0) {
    PLW *wk = arg0;
    s16 temp_v1;
    s8 temp_a0;

    temp_a0 = wk->routine_0;
    switch (temp_a0) {                              /* irregular */
    case 0:
        wk->routine_0 = (s8) (temp_a0 + 1);
        M2C_FIELD(arg0, s8 *, 2) = 0;
        M2C_FIELD(arg0, s32 *, 0x38) = 0x40E00000;
        M2C_FIELD(arg0, s16 *, 0x1C) = 0x20;
        /* fallthrough */
    case 1:
        temp_v1 = M2C_FIELD(arg0, s16 *, 0x1C) - 1;
        M2C_FIELD(arg0, s16 *, 0x1C) = temp_v1;
        if ((s16) temp_v1 == 0) {
            wk->routine_0 = (s8) (wk->routine_0 + 1);
            M2C_FIELD(arg0, s8 *, 2) = 1;
        case 2:
            if (M2C_FIELD(arg0, s8 *, 0x8C) == 0) {
                if ((s32) *(u16 *)(LOBBY_JOIN + (M2C_FIELD(arg0, s8 *, 0x20) * 2)) < 2) {
                    nfSetColor(3);
                    nfDisp(284.0f, 276.0f, 2.0f, (void *)anon_66_003E00D0);
                } else {
                    nfSetColor(0x18);
                    nfDisp(284.0f, 276.0f, 2.0f, (void *)anon_67_003E00D8);
                }
            }
            if (dialog_flag == 0xC) {
                tk_eff_release(arg0);
            }
        }
        return;
    }
}

extern s8 Wait_cancel_flag;
extern f32 dialog_pos_tbl2[1];
static void tk_dialog_mv03_0032E240(void *arg0);
static void tk_dialog_mv03_0032E240(void *arg0) {
    PLW *wk = arg0;
    s16 temp_a0;
    s8 var_a2;
    u8 *temp_v1;

    var_a2 = wk->routine_0;
    temp_v1 = M2C_FIELD(arg0, u8 **, 0x14);
    switch (var_a2) {                               /* irregular */
    case 0:
        wk->routine_0 = (s8) (var_a2 + 1);
        M2C_FIELD(arg0, s8 *, 2) = 0;
        M2C_FIELD(arg0, s32 *, 0x28) = (s32) (M2C_FIELD(arg0, s32 *, 0x28) | 0x10);
        M2C_FIELD(arg0, s32 *, 0x48) = 0x3FA66666;
        M2C_FIELD(arg0, s32 *, 0x4C) = 0x3F800000;
        M2C_FIELD(arg0, s32 *, 0x50) = 0x3F800000;
        M2C_FIELD(arg0, f32 *, 0x30) = dialog_pos_tbl2[*temp_v1];
        M2C_FIELD(arg0, s32 *, 0x34) = 0xC3020000;
        M2C_FIELD(arg0, s32 *, 0x38) = 0x40E00000;
        M2C_FIELD(arg0, s16 *, 0x1C) = 0x20;
        /* fallthrough */
    case 1:
        temp_a0 = M2C_FIELD(arg0, s16 *, 0x1C) - 1;
        M2C_FIELD(arg0, s16 *, 0x1C) = temp_a0;
        if ((s16) temp_a0 == 0) {
            wk->routine_0 = (s8) (wk->routine_0 + 1);
            M2C_FIELD(arg0, s8 *, 2) = 1;
        case 2:
            if (dialog_flag == 0xC) {
                tk_eff_release(arg0);
                return;
            }
            M2C_FIELD(arg0, f32 *, 0x30) = dialog_pos_tbl2[*temp_v1];
            tk_bright_sub(arg0);
            if (Wait_cancel_flag != 0) {
                wk->routine_0 = (s8) (wk->routine_0 + 1);
                netInit_Cursor(arg0);
                return;
            }
        } else {
            return;
        }
        break;
    case 3:
        tk_kettei_sub(arg0);
        if (Wait_cancel_flag == 0) {
            wk->routine_0 = (s8) (wk->routine_0 - 1);
            netInit_Cursor(arg0);
            return;
        }
        if ((s8) Wait_cancel_flag == 2) {
            wk->routine_0 = (s8) (wk->routine_0 + 1);
        default:
            tk_kettei_sub(arg0);
            if (dialog_flag == M2C_FIELD(arg0, s8 *, 0x8C)) {
                tk_eff_release(arg0);
            }
        }
        break;
    }
}

void tk_eff_dummy();
static void tk_machiai_set(s8 arg0);
static void tk_machiai_set(s8 arg0) {
    switch (arg0) {
    case 0:
        break;
    case 1:
        tk_eff_set(1, 0x1D, (s32 *) tk_eff_dummy);
        break;
    case 2:
        tk_eff_set(1, 0x1E, (s32 *) tk_eff_dummy);
        break;
    }
}

extern s8 dialog_act;
static void tk_machiai_set(s8 arg0);
static void tk_dialog_mv03_0032E240(void *arg0);
void nwSetEff_AutoFight(s8 arg0, s32 arg1);
void nwSetEff_AutoFight(s8 arg0, s32 arg1) {
    s64 temp_s0;
    void *temp_v0;
    void *temp_v0_2;

    dialog_flag = -1;
    dialog_act = 1;
    tk_bg_set();
    temp_s0 = arg0;
    tk_machiai_set(temp_s0);
    tk_disp_dialog(0xC);
    temp_v0 = (void *) (tk_eff_set(1, 0x37, (void *)tk_dialog_mv02_0032E100));
    M2C_FIELD(temp_v0, s32 *, 0x14) = arg1;
    M2C_FIELD(temp_v0, s8 *, 0x20) = (s8) temp_s0;
    M2C_FIELD(temp_v0, s8 *, 0x8C) = 0;
    temp_v0_2 = (void *) (tk_eff_set(1, 0xAA, (void *)tk_dialog_mv02_0032E100));
    M2C_FIELD(temp_v0_2, s32 *, 0x14) = arg1;
    M2C_FIELD(temp_v0_2, s8 *, 0x20) = (s8) temp_s0;
    M2C_FIELD(temp_v0_2, s8 *, 0x8C) = 1;
    M2C_FIELD(tk_eff_set(1, 0x1B, (void *)tk_dialog_mv03_0032E240), s32 *, 0x14) = arg1;
    net_time_disp();
}
