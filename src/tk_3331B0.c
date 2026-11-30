#include "common.h"
#include "plw.h"
#include "m2c.h"

s32 Calc_DownloadChecksum(u8 *arg0);
void draw_dm23();
extern u8 Hear_Come_Enable;
extern u8 *RAM_FREE_WORK_START;
extern u8 download_file_name[];
extern u8 net_char_change;
extern u8 net_draw_skip;
extern u8 net_move_skip;
extern u8 anon_149_003E04D8[];
extern s8 dialog_signal;
extern u8 download_suu;
static void Set_DownLoadChar(s32 arg0);
s32 Task_bar_ck();
void nwReq_DownLoadData(u8);
s32 strstr(void *, void *);
void tk_disp_dialog2(s32, void *, s32);
void tk_lever_ck(void *, u8, s32);
s32 nwSetMenu_DbDownLoad(u8 *wk);
s32 nwSetMenu_DbDownLoad(u8 *wk) {
    switch (wk[2]) {
    case 0:
        wk[2] += 1;
        Set_DownLoadChar((s32) wk);
        break;
    case 1:
        Hear_Come_Enable = 1;
        if (Task_bar_ck() == 0) {
            tk_lever_ck(wk + 8, download_suu, 2);
            if (tk_sw_on_ck(0x20) != 0) {
                wk[2] += 1;
                wk[0xC] = 1;
                *(s16 *)wk = 0x10;
                Sound_Heart_SYSTEM(0, 0x92);
            } else if (tk_sw_on_ck(0x10) != 0 && wk[8] != download_suu) {
                wk[8] = download_suu;
                Sound_Heart_SYSTEM(0, 0x93);
            }
        }
        break;
    case 2:
        *(s16 *)wk -= 1;
        if (*(s16 *)wk < 0) {
            if (wk[8] != download_suu) {
                wk[2] += 1;
                wk[3] = 0;
                wk[0xC] = 0;
            } else {
                return 1;
            }
        }
        break;
    case 3:
        switch (wk[3]) {
        case 0:
            wk[3] += 1;
            Hear_Come_Enable = 0;
            wk[0xB] = 1;
            *(s16 *)wk = 0x20;
            tk_disp_dialog2(4, wk + 0xB, 2);
            break;
        case 1:
            *(s16 *)wk -= 1;
            if (*(s16 *)wk < 0) {
                wk[3] += 1;
            }
            break;
        case 2:
            tk_lever_ck(wk + 0xB, 1, 2);
            if (tk_sw_on_ck(0x20) != 0) {
                dialog_signal = 1;
                wk[3] += 1;
                *(s16 *)wk = 0x10;
                Sound_Heart_SYSTEM(0, 0x92);
            } else if (tk_sw_on_ck(0x10) != 0) {
                wk[2] = 1;
                wk[3] = 0;
                Sound_Heart_SYSTEM(0, 0x93);
                tk_erase_dialog(4);
            }
            break;
        case 3:
            *(s16 *)wk -= 1;
            if (*(s16 *)wk < 0) {
                wk[3] += 1;
                *(s16 *)wk = 0xC;
                tk_erase_dialog(4);
            }
            break;
        case 4:
            *(s16 *)wk -= 1;
            if (*(s16 *)wk < 0) {
                if (wk[0xB] == 0) {
                    wk[2] += 1;
                    wk[3] = 0;
                } else {
                    wk[2] = 1;
                    wk[3] = 0;
                }
            }
            break;
        }
        break;
    case 4:
        switch (wk[3]) {
        case 0:
            wk[3] += 1;
            *(s16 *)wk = 0x20;
            tk_disp_dialog(6);
            break;
        case 1:
            *(s16 *)wk -= 1;
            if (*(s16 *)wk < 0) {
                wk[3] += 1;
                wk[0x11] = 0;
                nwReq_DownLoadData(wk[8]);
            }
            break;
        case 2:
            wk[3] += 1;
            *(s16 *)wk = 0x1E;
            break;
        case 3:
            *(s16 *)wk -= 1;
            if (*(s16 *)wk < 0) {
                wk[3] += 1;
                *(s16 *)wk = 0xC;
                tk_erase_dialog(6);
                nwErase_ProgressBar();
            }
            break;
        case 4:
            *(s16 *)wk -= 1;
            if (*(s16 *)wk < 0) {
                if (Calc_DownloadChecksum(RAM_FREE_WORK_START + 0x10000) == 0 || wk[0x11] != 0) {
                    wk[2] += 1;
                    wk[3] = 0;
                    Hear_Come_Enable = 1;
                } else {
                    wk[2] = 6;
                    wk[3] = 0;
                }
            }
            break;
        }
        break;
    case 5:
        switch (wk[3]) {
        case 0:
            wk[3] += 1;
            *(s16 *)wk = 0x98;
            tk_disp_dialog(9);
            break;
        case 1:
            *(s16 *)wk -= 1;
            if (*(s16 *)wk < 0) {
                wk[3] += 1;
                *(s16 *)wk = 0xC;
                tk_erase_dialog(9);
            }
            break;
        case 2:
            *(s16 *)wk -= 1;
            if (*(s16 *)wk < 0) {
                wk[2] = 1;
                wk[3] = 0;
            }
            break;
        }
        break;
    case 6:
        switch (wk[3]) {
        case 0:
            wk[3] += 1;
            *(s16 *)wk = 0x5C;
            tk_disp_dialog(0xD);
            break;
        case 1:
            *(s16 *)wk -= 1;
            if (*(s16 *)wk < 0) {
                wk[3] += 1;
                *(s16 *)wk = 0xC;
                tk_erase_dialog(0xD);
            }
            break;
        case 2:
            *(s16 *)wk -= 1;
            if (*(s16 *)wk < 0) {
                wk[2] = 7;
                wk[3] = 0;
            }
            break;
        }
        break;
    case 7:
        switch (wk[3]) {
        case 0:
            wk[3] += 1;
            Sys->unk_000[5] = 0;
            memory_card_move_init();
            if (strstr(download_file_name + (wk[8] << 7), anon_149_003E04D8) != 0) {
                wk[6] = 0;
            } else {
                wk[6] = 1;
            }
            *(s16 *)wk = 0x14;
            screen_fade_set(-1, 0x14, 1);
            download_data_set(wk[6], RAM_FREE_WORK_START + 0x10000);
            break;
        case 1:
            *(s16 *)wk -= 1;
            if (*(s16 *)wk < 0) {
                wk[3] += 1;
            }
            break;
        case 2:
            if (wk[6] == 0) {
                net_char_change = 1;
                if (memory_card_move(1) != 0) {
                    wk[3] += 1;
                    nwReload_LobbyChar(1);
                    Set_DownLoadChar((s32) wk);
                    *(s16 *)wk = 0x14;
                    screen_fade_set(-1, 0x14, 0);
                } else {
                    net_draw_skip = 1;
                    GameTransSet(draw_dm23);
                }
            } else {
                net_move_skip = 1;
                net_draw_skip = 1;
                net_char_change = 1;
                if (replay_save_move() != 0) {
                    wk[3] += 1;
                    nwReload_LobbyChar(1);
                    Set_DownLoadChar((s32) wk);
                    *(s16 *)wk = 0x14;
                    screen_fade_set(-1, 0x14, 0);
                }
            }
            break;
        case 3:
            *(s16 *)wk -= 1;
            if (*(s16 *)wk < 0) {
                wk[2] = 1;
                wk[3] = 0;
                Hear_Come_Enable = 1;
            }
            break;
        }
        break;
    }
    return -1;
}

static void tk_eff_mv_00333AF0(void);
static void tk_eff_mv3_00333B80(u8 *arg0);
void tk_eff_dummy();
extern f32 mask_pos__154[];
static void Set_DownLoadChar(s32 arg0) {
    s32 var_s0;
    f32 *var_s1;
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v0_3;

    tk_bg_set();
    tk_eff_set(1, 0x99, (s32 *) tk_eff_mv_00333AF0);
    tk_eff_set(1, 0xB7, (s32 *) tk_eff_dummy);
    temp_v0 = (void *) (tk_eff_set(1, 0x98, (s32 *) tk_eff_mv3_00333B80));
    M2C_FIELD(temp_v0, s8 *, 0x20) = 0;
    M2C_FIELD(temp_v0, s32 *, 0x14) = arg0;
    temp_v0_2 = (void *) (tk_eff_set(1, 0x1A, (s32 *) tk_eff_mv3_00333B80));
    M2C_FIELD(temp_v0_2, s8 *, 0x20) = 1;
    M2C_FIELD(temp_v0_2, s32 *, 0x14) = arg0;
    for (var_s0 = 0; var_s0 < 3; var_s0++) {
        if (download_suu > var_s0) {
            continue;
        }
        temp_v0_3 = (void *) (tk_eff_set(1, 0x1C, (s32 *) tk_eff_dummy));
        M2C_FIELD(temp_v0_3, s8 *, 2) = 1;
        M2C_FIELD(temp_v0_3, s32 *, 0x28) = (s32) (M2C_FIELD(temp_v0_3, s32 *, 0x28) | 0x10);
        M2C_FIELD(temp_v0_3, s32 *, 0x30) = 0;
        M2C_FIELD(temp_v0_3, f32 *, 0x34) = mask_pos__154[var_s0];
        M2C_FIELD(temp_v0_3, f32 *, 0x38) = 1.5f;
        M2C_FIELD(temp_v0_3, f32 *, 0x48) = 1.8f;
        M2C_FIELD(temp_v0_3, f32 *, 0x4C) = 1.0f;
    }
    net_time_disp();
}

extern u8 *download_ptr;
extern s32 download_data_length;
extern s32 download_checksum;
s32 Calc_DownloadChecksum(u8 *arg0) {
    u32 i;
    s32 sum;

    download_ptr = arg0;
    sum = 0;
    for (i = 0; i < (u32)download_data_length; i++) {
        sum += *download_ptr++;
    }
    return download_checksum == sum;
}

void nwDispStr_Html(f32, f32, f32, void *);
extern u8 download_tag_buffer[];
extern f32 download_pos[];
static void tk_eff_mv_00333AF0(void) {
    nwDispStr_Html(download_pos[0], download_pos[1], 1245.0f, download_tag_buffer);
    nwDispStr_Html(download_pos[2], download_pos[3], 1245.0f, download_tag_buffer + 0x300);
    nwDispStr_Html(download_pos[4], download_pos[5], 1245.0f, download_tag_buffer + 0x600);
}

extern f32 dcursor_pos[];
extern u8 download_suu;
static void tk_eff_mv3_00333B80(u8 *arg0) {
    s8 temp_a1;
    u8 *temp_s0;

    temp_a1 = *(s8 *)(arg0 + 0x20);
    temp_s0 = *(u8 **)(arg0 + 0x14);
    if ((temp_a1 != 0) && (temp_s0[8] == download_suu)) {
        arg0[2] = 1;
        *(s32 *)(arg0 + 0x30) = 0x430C0000;
        *(f32 *)(arg0 + 0x34) = dcursor_pos[3];
        *(s32 *)(arg0 + 0x48) = 0x3F800000;
        *(f32 *)(arg0 + 0x4C) = dcursor_pos[4];
    } else if ((temp_a1 == 0) && ((s32) temp_s0[8] < (s32) download_suu)) {
        arg0[2] = 1;
        *(s32 *)(arg0 + 0x30) = 0;
        *(f32 *)(arg0 + 0x34) = dcursor_pos[temp_s0[8]];
    } else {
        arg0[2] = 0;
    }
    switch (*(s8 *)(arg0 + 5)) {
    case 0:
        *(s8 *)(arg0 + 5) = *(s8 *)(arg0 + 5) + 1;
        *(s32 *)(arg0 + 0x28) = *(s32 *)(arg0 + 0x28) | 0x10;
        *(s32 *)(arg0 + 0x48) = 0x3F800000;
        *(s32 *)(arg0 + 0x4C) = 0x3F800000;
        *(s32 *)(arg0 + 0x50) = 0x3F800000;
        netInit_Cursor(arg0);
    case 1:
    case 2:
        if (temp_s0[0xC] != 0) {
            *(s8 *)(arg0 + 5) = 3;
            netInit_Cursor(arg0);
            return;
        }
        tk_bright_sub(arg0);
        break;
    case 3:
        if (temp_s0[0xC] == 0) {
            *(s8 *)(arg0 + 5) = 0;
            break;
        }
        tk_kettei_sub(arg0);
        break;
    }
}
