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

INCLUDE_ASM("asm/nonmatchings/tk_341E10", nwSetMenu_Invitation);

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
void nwDispStr_Html(void *, f32, f32, f32);
void nfSetColor(s32);
void nfSetScale(f32, f32);
void nfDisp(f32, f32, f32, void *);
static void tk_eff_mv_003423B0(PLW *wk);
static void tk_eff_mv_003423B0(PLW *wk) {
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
