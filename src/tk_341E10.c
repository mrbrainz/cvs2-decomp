#include "common.h"
#include "plw.h"
#include "m2c.h"

M2C_UNK net_time_disp();
M2C_UNK tk_bg_set();
void *tk_eff_set(M2C_UNK, M2C_UNK, M2C_UNK *);
void tk_eff_mv3_00342560(PLW *wk);
extern u8 tk_eff_mv_003423B0[];
void nwSetChar_Invitation();
void nwSetChar_Invitation(s32 arg0) {
    void *temp_v0;

    tk_bg_set();
    M2C_FIELD(tk_eff_set(1, 0x9C, (void *)tk_eff_mv_003423B0), s32 *, 0x14) = arg0;
    temp_v0 = tk_eff_set(1, 0x38, (void *)tk_eff_mv3_00342560);
    M2C_FIELD(temp_v0, s8 *, 0x20) = 0;
    M2C_FIELD(temp_v0, s32 *, 0x14) = arg0;
    net_time_disp();
}

INCLUDE_ASM("asm/nonmatchings/tk_341E10", nwSetMenu_Invitation);

INCLUDE_ASM("asm/nonmatchings/tk_341E10", tk_eff_mv_003423B0);

extern u8 invitation_button_suu;
extern f32 gcursor_pos[];
void netInit_Cursor();
void tk_bright_sub();
void tk_kettei_sub();
void tk_eff_mv3_00342560(PLW *wk);
void tk_eff_mv3_00342560(PLW *wk) {
    u8 *p = (u8 *)wk->link;
    s8 st;

    if (invitation_button_suu != 0 && p[2] != 2) {
        M2C_FIELD(wk, u8 *, 2) = 1;
    } else {
        M2C_FIELD(wk, u8 *, 2) = 0;
    }
    st = wk->unk_005;
    switch (st) {
    case 0:
        wk->unk_005 = st + 1;
        wk->disp_flags |= 0x10;
        netInit_Cursor(wk);
    case 1:
        wk->unk_030 = 224.0f;
        wk->unk_034 = gcursor_pos[invitation_button_suu - 1 - p[8]];
        wk->unk_038 = 1.0f;
        wk->unk_048 = gcursor_pos[5];
        wk->unk_04C = gcursor_pos[6];
        if (p[0xC] != 0) {
            wk->unk_005 = 2;
            netInit_Cursor(wk);
        } else {
            tk_bright_sub(wk);
        }
        break;
    case 2:
        if (p[0xC] == 0) {
            wk->unk_005 = 0;
        } else {
            tk_kettei_sub(wk);
        }
        break;
    }
}
