#include "common.h"
#include "plw.h"
#include "m2c.h"

M2C_UNK net_time_disp();
M2C_UNK tk_bg_set();
void *tk_eff_set(M2C_UNK, M2C_UNK, M2C_UNK *);
static void tk_eff_mv3_00342560(PLW *wk);
static void tk_eff_mv_003423B0(PLW *);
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

extern u8 invitation_button_suu;
extern u8 invitation_page_suu;
s32 Task_bar_ck(void);
s32 tk_sw_on_ck(s32);
void Sound_Heart_SYSTEM(s32, s32);
void nwReq_InvitationText(u8);
void nwReq_InvitationRequest(u8);
void nwSetEff_FreeDialog2(s32, u8 *, u8 *);
void nwSetEff_FreeDialog(s32, u8 *);
void tk_erase_dialog(s32);
s32 tk_lever_ck(u8 *, s32, s32);
extern u8 dialog_signal;
extern u8 invitation_button[5];
extern u8 invitation_certify_string[][0x300];
extern u8 anser_string[];
s32 nwSetMenu_Invitation(u8 *p);
s32 nwSetMenu_Invitation(u8 *p) {
    switch (p[2]) {
    case 0:
        p[2]++;
        nwSetChar_Invitation((s32)p);
block_1:
        break;
    case 1:
        if (Task_bar_ck() == 0) {
        if (tk_sw_on_ck(1) != 0) {
            if (p[8] == 0) {
                if (p[7] != 0) {
                    Sound_Heart_SYSTEM(0, 0x90);
                    p[2]++;
                    p[7]--;
                    p[9] = 0;
                    nwReq_InvitationText(p[7]);
                }
            } else {
                p[8]--;
                Sound_Heart_SYSTEM(0, 0x90);
            }
        } else if (tk_sw_on_ck(2) != 0) {
            if (p[8] >= invitation_button_suu - 1) {
                if (p[7] < invitation_page_suu - 1) {
                    Sound_Heart_SYSTEM(0, 0x90);
                    p[2]++;
                    p[7]++;
                    p[9] = 1;
                    nwReq_InvitationText(p[7]);
                }
            } else {
                p[8]++;
                Sound_Heart_SYSTEM(0, 0x90);
            }
        } else if (invitation_button_suu != 0 && tk_sw_on_ck(0x20) != 0) {
            p[2] = 3;
            p[3] = 0;
            p[0xC] = 1;
            *(s16 *)p = 0x10;
            Sound_Heart_SYSTEM(0, 0x92);
        } else if (tk_sw_on_ck(0x10) != 0) {
            Sound_Heart_SYSTEM(0, 0x93);
            return -2;
        }
        }
        goto block_1;
    case 2:
        p[2] = 1;
        p[8] = 0;
        if (p[9] == 0 && invitation_button_suu != 0) {
            p[8] = (s8)invitation_button_suu - 1;
        }
        break;
    case 3:
        (*(s16 *)p)--;
        if (*(s16 *)p < 0) {
            p[2]++;
            p[3] = 0;
            p[0xC] = 0;
        }
        break;
    case 4:
        switch (p[3]) {
        case 0:
            p[3]++;
            p[0xB] = 1;
            *(s16 *)p = 0x20;
            nwSetEff_FreeDialog2(0x14, invitation_certify_string[p[8]], p + 0xB);
            break;
        case 1:
            (*(s16 *)p)--;
            if (*(s16 *)p < 0) {
                p[3]++;
            }
            break;
        case 2:
            if (tk_sw_on_ck(0x20) != 0) {
                dialog_signal = 1;
                p[3]++;
                *(s16 *)p = 0x10;
                Sound_Heart_SYSTEM(0, 0x92);
            } else if (tk_sw_on_ck(0x10) != 0) {
                p[2] = 1;
                p[3] = 0;
                Sound_Heart_SYSTEM(0, 0x93);
                tk_erase_dialog(0x14);
            } else {
                tk_lever_ck(p + 0xB, 1, 2);
            }
            break;
        case 3:
            (*(s16 *)p)--;
            if (*(s16 *)p < 0) {
                p[3]++;
                *(s16 *)p = 0xC;
                tk_erase_dialog(0x14);
            }
            break;
        case 4:
            (*(s16 *)p)--;
            if (*(s16 *)p < 0) {
                if (p[0xB] == 0) {
                    p[2] = 5;
                    p[3] = 0;
                    nwReq_InvitationRequest(invitation_button[p[8]]);
                } else {
                    p[2] = 1;
                    p[3] = 0;
                }
            }
            break;
        }
        break;
    case 5:
        switch (p[3]) {
        case 0:
            p[3]++;
            *(s16 *)p = 0x20;
            nwSetEff_FreeDialog(0x14, anser_string);
            break;
        case 1:
            (*(s16 *)p)--;
            if (*(s16 *)p < 0) {
                p[3]++;
                *(s16 *)p = 0x78;
            }
            break;
        case 2:
            (*(s16 *)p)--;
            if (*(s16 *)p < 0) {
                p[3]++;
                *(s16 *)p = 0xC;
                tk_erase_dialog(0x14);
            }
            break;
        case 3:
            (*(s16 *)p)--;
            if (*(s16 *)p < 0) {
                p[2] = 1;
                p[3] = 0;
            }
            break;
        }
        break;
    }
    return -1;
}

extern u8 invitation_button_suu;
extern u8 invitation_page_suu;
extern u8 invitation_text_buffer[];
extern u8 invitation_button_string[];
extern f32 invitation_pos[];
extern f32 inv_button_pos[];
extern char anon_152_003E2078[];
extern u8 anon_153_003E2088[];
extern u8 anon_154_003E2090[];
extern s32 sprintf(char *, const char *, ...);
void nfSetColor(s32);
void nfSetScale(f32, f32);
void nfDisp(f32, f32, f32, void *);
static void tk_eff_mv_003423B0(PLW *wk);
static void tk_eff_mv_003423B0(PLW *wk) {
    void nwDispStr_Html(void *, f32, f32, f32);
    u8 *p = (u8 *)wk->link;
    char buf[32];
    s32 i;
    u8 *s;

    nwDispStr_Html(invitation_text_buffer, invitation_pos[0], invitation_pos[1], 1245.0f);
    s = invitation_button_string;
    for (i = 0; i < invitation_button_suu; i++) {
        nwDispStr_Html(s, inv_button_pos[0], 24.0f * i + inv_button_pos[invitation_button_suu], 1245.0f);
        s += 0x80;
    }
    nfSetColor(0);
    nfSetScale(1.0f, 1.0f);
    sprintf(buf, anon_152_003E2078, p[7] + 1, invitation_page_suu);
    nfDisp(invitation_pos[2], invitation_pos[3], 1245.0f, buf);
    nfSetColor(4);
    if (p[7] != 0) {
        nfDisp(invitation_pos[4], invitation_pos[5], 1245.0f, anon_153_003E2088);
    }
    if (p[7] + 1 < invitation_page_suu) {
        nfDisp(invitation_pos[6], invitation_pos[7], 1245.0f, anon_154_003E2090);
    }
}

extern u8 invitation_button_suu;
extern f32 gcursor_pos[];
void netInit_Cursor();
void tk_bright_sub();
void tk_kettei_sub();
static void tk_eff_mv3_00342560(PLW *wk);
static void tk_eff_mv3_00342560(PLW *wk) {
    u8 *p = (u8 *)wk->link;
    s8 st;

    if (invitation_button_suu != 0 && p[2] != 2) {
        M2C_FIELD(wk, u8 *, 2) = 1;
    } else {
        M2C_FIELD(wk, u8 *, 2) = 0;
    }
    st = wk->routine_1;
    switch (st) {
    case 0:
        wk->routine_1 = st + 1;
        wk->disp_flags |= 0x10;
        netInit_Cursor(wk);
    case 1:
        wk->pos3d_x = 224.0f;
        wk->pos3d_y = gcursor_pos[invitation_button_suu - 1 - p[8]];
        wk->pos3d_z = 1.0f;
        wk->scale_x = gcursor_pos[5];
        wk->scale_y = gcursor_pos[6];
        if (p[0xC] != 0) {
            wk->routine_1 = 2;
            netInit_Cursor(wk);
        } else {
            tk_bright_sub(wk);
        }
        break;
    case 2:
        if (p[0xC] == 0) {
            wk->routine_1 = 0;
        } else {
            tk_kettei_sub(wk);
        }
        break;
    }
}
