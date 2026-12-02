#include "common.h"
#include "plw.h"
#include "m2c.h"

void tk_eff_dummy();
void tk_dialog_mv04_0032E5A0(PLW *);
void tk_disp_dialog5(s32 arg0);
void tk_disp_dialog5(s32 arg0) {
    tk_bg_set();
    tk_eff_set(1, 0x41, (s32 *) tk_eff_dummy);
    tk_eff_set(1, 0xAE, (s32 *) tk_eff_dummy);
    M2C_FIELD(tk_eff_set(1, 0x1B, (s32 *) (void (*)()) tk_dialog_mv04_0032E5A0), s32 *, 0x14) = arg0;
}

void nfDisp(f32, f32, f32, void *);
void netInit_Cursor(PLW *);
void tk_bright_sub(PLW *);
s32 tk_kettei_sub(PLW *);
void tk_eff_release();
void han2zen(u8 *src, u8 *dst);
extern f32 dialog_pos_tbl3[4];
extern s8 PS_shot_flag;
extern s8 dialog_flag;
extern s16 dcon_tk_w[];
extern char anon_76_003E00E0[];
void tk_dialog_mv04_0032E5A0(PLW *arg0) {
    s8 r;
    u8 *link;

    {
        r = arg0->routine_0;
        link = (u8 *) arg0->link;
    }
    switch (r) {
    case 0:
        arg0->routine_0 = r + 1;
        arg0->disp_flags |= 0x400;
        arg0->pos3d_x = dialog_pos_tbl3[*link];
        arg0->pos3d_y = -6.0f;
        netInit_Cursor(arg0);
    case 1:
        arg0->routine_0 += 1;
    case 2:
        arg0->pos3d_x = dialog_pos_tbl3[*link];
        tk_bright_sub(arg0);
        if (PS_shot_flag != 0) {
            arg0->routine_0 += 1;
            netInit_Cursor(arg0);
        }
        break;
    case 3:
        if (tk_kettei_sub(arg0) != 0) {
            arg0->routine_0 += 1;
        }
        if (dialog_flag == arg0->pl_slot) {
            tk_eff_release(arg0);
            return;
        }
        break;
    default:
        tk_kettei_sub(arg0);
        if (dialog_flag == arg0->pl_slot) {
            tk_eff_release(arg0);
            return;
        }
        break;
    }
    if (arg0->pl_slot == 0 && arg0->routine_0 < 3) {
        u8 buf2[8];
        u8 buf[8];
        s16 n;

        n = dcon_tk_w[4];
        if (n < 0) {
            n = 0;
        }
        nfSetColor(4);
        sprintf(buf, anon_76_003E00E0, (u16)(n / 60));
        han2zen(buf, buf2);
        nfDisp(288.0f, 164.0f, 2.0f, buf2);
    }
}

void nfDisp(f32, f32, f32, void *);
extern char anon_81_003E00F0[];
static void tk_disp_user03(void);
static void tk_disp_user03(void) {
    nfSetColor(0);
    nfDisp(30.0f, 402.0f, 2.0f, anon_81_003E00F0);
}

typedef struct {
    u8 pad0[4];
    s8 f4;
    u8 pad5[0x17];
    s16 f1C;
    u8 pad1E[0xA];
    u32 f28;
    u8 pad2C[4];
    f32 f30;
    u32 f34;
    u8 pad38[0x28];
    f32 f60;
} TkSideWork;
extern s8 USER_PL_ID;
f32 flSin(f32);
static void tk_side_vs(TkSideWork *w);
static void tk_side_vs(TkSideWork *w) {
    switch (w->f4) {
    case 0:
        w->f4 = w->f4 + 1;
        w->f28 |= 0x20;
        w->f34 = 0;
        /* fallthrough */
    case 1:
        if (USER_PL_ID == 0) {
            w->f30 = -160.0f;
        } else {
            w->f30 = 160.0f;
        }
        w->f1C += 1;
        w->f60 = 0.5f + 0.5f * flSin((3.1415927f * ((360.0f * (f32)(w->f1C << 11)) / 65536.0f)) / 180.0f);
        break;
    }
}

extern s8 USER_PL_ID;
extern s8 USER_RANK;
extern s8 VS_USER_RANK;
extern u8 rank_set_tbl[];
extern f32 vs_rank_pos_tbl[][2];
void vs_rank_set(s64 arg0);
void vs_rank_set(s64 arg0) {
    s32 var_v1;
    void *temp_v0;

    if (USER_PL_ID == 0) {
        if (arg0 == 0) {
            var_v1 = USER_RANK;
        } else {
            var_v1 = VS_USER_RANK;
        }
    } else if (arg0 == 0) {
        var_v1 = VS_USER_RANK;
    } else {
        var_v1 = USER_RANK;
    }
    if ((s8) var_v1 >= 0x14) {
        var_v1 = 0x13;
    }
    temp_v0 = (void *) (tk_eff_set(2, *(s16 *)((u8 *)rank_set_tbl + ((s8) var_v1 * 2)), (s32 *) tk_eff_dummy));
    M2C_FIELD(temp_v0, f32 *, 0x30) = vs_rank_pos_tbl[(s8) arg0][0];
    M2C_FIELD(temp_v0, f32 *, 0x34) = vs_rank_pos_tbl[(s8) arg0][1];
    M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) arg0;
    M2C_FIELD(temp_v0, s8 *, 0x20) = 0;
}

extern f32 re_rank_pos_tbl[][2];
void re_rank_set(s64 arg0);
void re_rank_set(s64 arg0) {
    s32 var_v1;
    void *temp_v0;

    if (USER_PL_ID == 0) {
        if (arg0 == 0) {
            var_v1 = USER_RANK;
        } else {
            var_v1 = VS_USER_RANK;
        }
    } else if (arg0 == 0) {
        var_v1 = VS_USER_RANK;
    } else {
        var_v1 = USER_RANK;
    }
    if ((s8) var_v1 >= 0x14) {
        var_v1 = 0x13;
    }
    temp_v0 = (void *) (tk_eff_set(2, *(s16 *)((u8 *)rank_set_tbl + ((s8) var_v1 * 2)), (s32 *) tk_eff_dummy));
    M2C_FIELD(temp_v0, f32 *, 0x30) = re_rank_pos_tbl[(s8) arg0][0];
    M2C_FIELD(temp_v0, f32 *, 0x34) = re_rank_pos_tbl[(s8) arg0][1];
    M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) arg0;
    M2C_FIELD(temp_v0, s8 *, 0x20) = 0;
}

extern s8 Play_Junle;
void tk_plate_re(PLW *wk);
void vs_char_set(void);
void vs_char_set(void) {
    void *temp_v0;
    void *temp_v0_2;

    net_char_load(2);
    tk_bg_set();
    tk_eff_set(2, (s16) (Play_Junle + 4), (s32 *) tk_eff_dummy);
    tk_eff_set(2, 0xC, (s32 *) tk_eff_dummy);
    temp_v0 = (void *) (tk_eff_set(2, 0, (s32 *) tk_plate_re));
    M2C_FIELD(temp_v0, s8 *, 0x8C) = 0;
    M2C_FIELD(temp_v0, s8 *, 0x20) = 0;
    M2C_FIELD(temp_v0, s8 *, 2) = 0;
    temp_v0_2 = (void *) (tk_eff_set(2, 0, (s32 *) tk_plate_re));
    M2C_FIELD(temp_v0_2, s8 *, 0x8C) = 1;
    M2C_FIELD(temp_v0_2, s8 *, 0x20) = 0;
    M2C_FIELD(temp_v0_2, s8 *, 2) = 0;
    vs_rank_set(0);
    vs_rank_set(1);
    tk_eff_set(2, 0xB, (s32 *) tk_side_vs);
}

extern f32 re_WinLose_pos_tbl[][2];
static void tk_WinLose_re(PLW *wk);
static void tk_WinLose_re(PLW *wk) {
    switch (wk->routine_0) {
    case 0:
        wk->routine_0 += 1;
        wk->routine_1 = 0;
        wk->pos3d_x = re_WinLose_pos_tbl[wk->pl_slot][0];
        wk->pos3d_y = re_WinLose_pos_tbl[wk->pl_slot][1];
        break;
    case 1:
        break;
    }
}

extern s8 net_cursor[2];
extern s8 net_push_on[2];
extern s16 rebattle_timer;
extern f32 re_cursor_pos_x_tbl[];
static void tk_cursor_re(PLW *wk);
static void tk_cursor_re(PLW *wk) {
    u8 buf2[8];
    u8 buf[8];
    s16 n;
    s8 r;

    r = wk->routine_0;
    switch (r) {
    case 0:
        wk->routine_0 = r + 1;
        wk->routine_1 = 0;
        wk->pos3d_y = -121.0f;
        wk->pos3d_z = 0.0f;
    case 1:
        if (wk->routine_1 == 0) {
            if (wk->unk_020 == USER_PL_ID) {
                n = rebattle_timer;
                if (n < 0) {
                    n = 0;
                }
                nfSetColor(4);
                sprintf(buf, anon_76_003E00E0, (u16)(n / 60));
                han2zen(buf, buf2);
                nfDisp(554.0f, 402.0f, 1245.0f, buf2);
            }
            if (net_push_on[wk->unk_020] == 0) {
                wk->pos3d_x = (&re_cursor_pos_x_tbl[wk->pl_slot * 2])[net_cursor[wk->unk_020]];
                tk_bright_sub(wk);
                break;
            }
            wk->routine_1++;
            wk->pos3d_x = (&re_cursor_pos_x_tbl[wk->pl_slot * 2])[net_cursor[wk->unk_020]];
            netInit_Cursor(wk);
            break;
        }
        wk->pos3d_x = (&re_cursor_pos_x_tbl[wk->pl_slot * 2])[net_cursor[wk->unk_020]];
        if (tk_kettei_sub(wk) != 0) {
            wk->routine_0++;
        }
        break;
    case 2:
        wk->pos3d_x = (&re_cursor_pos_x_tbl[wk->pl_slot * 2])[net_cursor[wk->unk_020]];
        tk_kettei_sub(wk);
        break;
    }
}

extern char USER_ID[8];
extern char VS_USER_ID[8];
extern char USER_HANDLE[];
extern char VS_USER_HANDLE[];
extern u16 USER_WIN;
extern u16 USER_LOSE;
extern u16 USER_DRAW;
extern u16 VS_USER_WIN;
extern u16 VS_USER_LOSE;
extern u16 VS_USER_DRAW;
extern u16 WIN_CNT;
extern u16 LOSE_CNT;
extern u16 DRAW_CNT;
extern f32 vs_plate_pos_tbl[][2];
extern f32 re_xy_tbl[][10];
extern char anon_240_003E0130[];
extern char anon_241_003E0140[];
s32 win_player_ck();
void nfSetScale(f32, f32);
void tk_plate_re(PLW *wk) {
    char buf[40];
    char *id[2];
    char *name[2];
    u16 win[4];
    u16 lose[4];
    u16 total[4];
    s8 i;
    s16 n;
    u16 len;
    PLW *e;

    if (USER_PL_ID == 0) {
        id[0] = USER_ID;
        id[1] = VS_USER_ID;
        name[0] = USER_HANDLE;
        win[0] = USER_WIN;
        win[1] = VS_USER_WIN;
        name[1] = VS_USER_HANDLE;
        win[2] = WIN_CNT;
        win[3] = LOSE_CNT;
        if ((u32)(USER_LOSE + USER_DRAW) < 10000U) {
            lose[0] = (s16)USER_LOSE + USER_DRAW;
        } else {
            lose[0] = 9999;
        }
        if ((u32)(VS_USER_LOSE + VS_USER_DRAW) < 10000U) {
            lose[1] = (s16)VS_USER_LOSE + VS_USER_DRAW;
        } else {
            lose[1] = 9999;
        }
        lose[2] = (u16)LOSE_CNT + DRAW_CNT;
        lose[3] = (s16)WIN_CNT + DRAW_CNT;
    } else {
        id[1] = USER_ID;
        id[0] = VS_USER_ID;
        name[1] = USER_HANDLE;
        win[1] = USER_WIN;
        win[0] = VS_USER_WIN;
        name[0] = VS_USER_HANDLE;
        win[3] = WIN_CNT;
        win[2] = LOSE_CNT;
        if ((u32)(USER_LOSE + USER_DRAW) < 10000U) {
            lose[1] = (s16)USER_LOSE + USER_DRAW;
        } else {
            lose[1] = 9999;
        }
        if ((u32)(VS_USER_LOSE + VS_USER_DRAW) < 10000U) {
            lose[0] = (s16)VS_USER_LOSE + VS_USER_DRAW;
        } else {
            lose[0] = 9999;
        }
        lose[3] = (u16)LOSE_CNT + DRAW_CNT;
        lose[2] = (s16)WIN_CNT + DRAW_CNT;
    }
    for (i = 0; i < 4; i++) {
        if ((u32)(win[i] + lose[i]) < 10000U) {
            total[i] = win[i] + lose[i];
        } else {
            total[i] = 9999;
        }
        if (win[i] > 9999) {
            win[i] = 9999;
        }
        if (lose[i] > 9999) {
            lose[i] = 9999;
        }
    }
    switch (wk->routine_0) {
    case 0:
        wk->routine_0 += 1;
        wk->pos3d_x = vs_plate_pos_tbl[wk->pl_slot][0];
        wk->pos3d_y = vs_plate_pos_tbl[wk->pl_slot][1];
        if (wk->unk_020 != 0) {
            { s32 w = win_player_ck(); n = (wk->pl_slot == w) ? 0xD : 0xE; }
            e = (PLW *)tk_eff_set(2, n, (s32 *)tk_WinLose_re);
            e->pl_slot = wk->pl_slot;
            e->unk_020 = n;
        }
    case 1:
        switch (wk->pl_slot) {
        case 0:
        case 1:
            nfSetScale(1.0f, 1.0f);
            nfSetColor(3);
            nfDisp(re_xy_tbl[wk->pl_slot][8], re_xy_tbl[wk->pl_slot][9], 1245.0f, id[wk->pl_slot]);
            nfSetColor(4);
            len = (u32)strlen(name[wk->pl_slot]) >> 1;
            nfDisp(re_xy_tbl[wk->pl_slot][0] + (f32)(((8 - len) * 24) / 2), re_xy_tbl[wk->pl_slot][1], 1245.0f, name[wk->pl_slot]);
            if (Play_Junle == 0 && wk->unk_020 != 0) {
                nfSetColor(0);
                sprintf(buf, anon_240_003E0130, total[wk->pl_slot + 2], win[wk->pl_slot + 2], lose[wk->pl_slot + 2]);
                nfDisp(re_xy_tbl[wk->pl_slot][2], re_xy_tbl[wk->pl_slot][3], 1245.0f, buf);
            }
            nfSetColor(0);
            nfDisp(re_xy_tbl[wk->pl_slot][4], re_xy_tbl[wk->pl_slot][5], 1245.0f, anon_241_003E0140);
            if (Play_Junle != 0) {
                sprintf(buf, anon_240_003E0130, total[wk->pl_slot] - total[wk->pl_slot + 2], win[wk->pl_slot] - win[wk->pl_slot + 2], lose[wk->pl_slot] - lose[wk->pl_slot + 2]);
                nfDisp(re_xy_tbl[wk->pl_slot][6], re_xy_tbl[wk->pl_slot][7], 1245.0f, buf);
            } else {
                sprintf(buf, anon_240_003E0130, total[wk->pl_slot], win[wk->pl_slot], lose[wk->pl_slot]);
                nfDisp(re_xy_tbl[wk->pl_slot][6], re_xy_tbl[wk->pl_slot][7], 1245.0f, buf);
            }
            break;
        }
        break;
    }
}

static void tk_cursor_re(PLW *wk);
extern s16 BATTLE_CNT;
extern u8 MAX_REBATTLE;
extern f32 re_cursor_pos_x_tbl[];
void result_char_set(void);
void result_char_set(void) {
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v0_3;
    void *temp_v0_4;
    void *temp_v0_5;
    void *temp_v0_6;

    tk_bg_set();
    tk_eff_set(2, 0xF, (s32 *)(void (*)())tk_disp_user03);
    tk_eff_set(2, 0x10, (s32 *) tk_eff_dummy);
    if (((s32) (u16) BATTLE_CNT >= (s32) MAX_REBATTLE) || (Play_Junle != 0)) {
        temp_v0 = (void *) (tk_eff_set(2, 0x1C, (s32 *) tk_eff_dummy));
        M2C_FIELD(temp_v0, s32 *, 0x28) = (s32) (M2C_FIELD(temp_v0, s32 *, 0x28) | 0x10);
        M2C_FIELD(temp_v0, f32 *, 0x48) = 1.0f;
        M2C_FIELD(temp_v0, f32 *, 0x4C) = 1.05f;
        M2C_FIELD(temp_v0, f32 *, 0x50) = 1.0f;
        M2C_FIELD(temp_v0, f32 *, 0x30) = (f32) re_cursor_pos_x_tbl[0];
        M2C_FIELD(temp_v0, s32 *, 0x34) = 0xC2F00000;
        temp_v0_2 = (void *) (tk_eff_set(2, 0x1C, (s32 *) tk_eff_dummy));
        M2C_FIELD(temp_v0_2, s32 *, 0x28) = (s32) (M2C_FIELD(temp_v0_2, s32 *, 0x28) | 0x10);
        M2C_FIELD(temp_v0_2, f32 *, 0x48) = 1.0f;
        M2C_FIELD(temp_v0_2, f32 *, 0x4C) = 1.05f;
        M2C_FIELD(temp_v0_2, f32 *, 0x50) = 1.0f;
        M2C_FIELD(temp_v0_2, f32 *, 0x30) = (f32) re_cursor_pos_x_tbl[2];
        M2C_FIELD(temp_v0_2, s32 *, 0x34) = 0xC2F00000;
    }
    tk_eff_set(2, 0xB, (s32 *)(void (*)())tk_side_vs);
    temp_v0_3 = (void *) (tk_eff_set(2, 0, (s32 *)tk_plate_re));
    M2C_FIELD(temp_v0_3, s8 *, 0x8C) = 0;
    M2C_FIELD(temp_v0_3, s8 *, 0x20) = 1;
    M2C_FIELD(temp_v0_3, s8 *, 2) = 0;
    temp_v0_4 = (void *) (tk_eff_set(2, 0, (s32 *)tk_plate_re));
    M2C_FIELD(temp_v0_4, s8 *, 0x8C) = 1;
    M2C_FIELD(temp_v0_4, s8 *, 0x20) = 1;
    M2C_FIELD(temp_v0_4, s8 *, 2) = 0;
    re_rank_set(0);
    re_rank_set(1);
    temp_v0_5 = (void *) (tk_eff_set(2, 0x1B, (s32 *)tk_cursor_re));
    M2C_FIELD(temp_v0_5, s8 *, 0x8C) = 0;
    M2C_FIELD(temp_v0_5, s8 *, 0x20) = 0;
    temp_v0_6 = (void *) (tk_eff_set(2, 0x1B, (s32 *)tk_cursor_re));
    M2C_FIELD(temp_v0_6, s8 *, 0x8C) = 1;
    M2C_FIELD(temp_v0_6, s8 *, 0x20) = 1;
}
