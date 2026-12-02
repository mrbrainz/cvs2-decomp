#include "common.h"
#include "plw.h"
#include "m2c.h"

static void tk_eff_invitaion(void);
void *tk_eff_set(M2C_UNK, M2C_UNK, M2C_UNK *);
void *tk_eff_set(M2C_UNK, M2C_UNK, M2C_UNK *);
void net_time_disp();
void tk_eff_dummy();
void tk_eff_mv1(void);
static void tk_eff_mv2(PLW *arg0);
extern s8 lobby_cursor[8];
s32 Task_bar_ck();
M2C_UNK tk_lever_ck(s8 *, M2C_UNK, M2C_UNK);
extern u8 invitation_page_suu;
s32 nwSetMenu_LobbyTop(u8 *arg0);
s32 nwSetMenu_LobbyTop(u8 *arg0) {
    u8 temp_v1;
    void *temp_v0;

    temp_v1 = arg0[2];
    switch (temp_v1) {                              /* irregular */
    case 0:
        arg0[2] = temp_v1 + 1;
        tk_bg_set();
        tk_eff_set(1, 0x93, (void *) tk_eff_dummy);
        tk_eff_set(1, 0xB3, (void *) tk_eff_dummy);
        tk_eff_set(1, 0xF, (M2C_UNK *) (void *)tk_eff_mv1);
        if (invitation_page_suu != 0) {
            tk_eff_set(1, 0x92, (M2C_UNK *) (void *)tk_eff_invitaion);
        }
        temp_v0 = (void *) (tk_eff_set(1, 0x1A, (M2C_UNK *) (void *)tk_eff_mv2));
        M2C_FIELD(temp_v0, s8 *, 0x20) = 0;
        M2C_FIELD(temp_v0, u8 **, 0x14) = arg0;
        net_time_disp();
block_17:
        break;
    case 1:
        if (Task_bar_ck() == 0) {
            if (invitation_page_suu == 0) {
                tk_lever_ck(lobby_cursor, 3, 2);
            } else {
                tk_lever_ck(lobby_cursor, 4, 2);
            }
            M2C_FIELD(arg0, s8 *, 8) = (s8) *lobby_cursor;
            if (tk_sw_on_ck(0x20) != 0) {
                arg0[2] += 1;
                M2C_FIELD(arg0, s8 *, 0xC) = 1;
                M2C_FIELD(arg0, s16 *, 0) = 0x10;
                Sound_Heart_SYSTEM(0, 0x92);
            }
        }
        goto block_17;
    case 2:
        M2C_FIELD(arg0, s16 *, 0) = (s16) (M2C_FIELD(arg0, s16 *, 0) - 1);
        if (M2C_FIELD(arg0, s16 *, 0) < 0) {
            return (s32) *lobby_cursor;
        }
        goto block_17;
    }
    return -1;
}

void nfSetColor(s32);
void nfSetScale(f32, f32);
void nfDisp(f32, f32, f32, void *);
extern u8 invitation_tag_buffer[];
extern f32 invitation_title[];
static void tk_eff_invitaion(void) {
    s32 temp_v1;
    f32 temp_f1;

    nfSetColor(0);
    nfSetScale(1.0f, 1.0f);
    temp_v1 = (strlen((char *)invitation_tag_buffer) & 0xFF) * 0xC;
    temp_f1 = (f32)(temp_v1 / 2);
    nfDisp(invitation_title[0] - temp_f1, 327.0f, 1245.0f, invitation_tag_buffer);
    nfDisp(invitation_title[2], invitation_title[3], 1245.0f, invitation_tag_buffer + 0x40);
}

extern s8 lobby_cursor[8];
M2C_UNK Set_disp_tour_info();
M2C_UNK tk_rank_set(f32, f32, s8);
extern s8 USER_RANK;
static void tk_eff_mv3_0032A210(PLW *arg0);
void tk_eff_mv_00329FF0(PLW *);
void tk_dcon_junle_sel(void);
void tk_dcon_junle_sel(void) {
    u8 *temp_v0;
    f32 x;
    f32 y;

    tk_bg_set();
    tk_eff_set(1, 0xC, (void *)tk_eff_mv_00329FF0);
    tk_eff_set(1, 0xD, (void *)tk_eff_dummy);
    tk_eff_set(1, 0x9E, (void *)tk_eff_dummy);
    tk_eff_set(1, 0xF, (void *)tk_eff_mv1);
    temp_v0 = (u8 *)tk_eff_set(1, 0x1A, (void *)tk_eff_mv3_0032A210);
    *(s8 *)(temp_v0 + 0x20) = 1;
    *(s8 **)(temp_v0 + 0x14) = &lobby_cursor[1];
    x = 232.0f;
    y = 192.0f;
    tk_rank_set(x, y, USER_RANK);
    Set_disp_tour_info();
    net_time_disp();
}

void nwSetEff_AutoSelectMark(s8 arg0);
extern u16 USER_LOSE;
extern u16 USER_WIN;
void tk_dcon_in_junle(void);
void tk_dcon_in_junle(void) {
    void *temp_v0;

    tk_bg_set();
    tk_eff_set(1, 0xC, (void *)tk_eff_mv_00329FF0);
    tk_eff_set(1, 0xE, (void *)tk_eff_dummy);
    tk_eff_set(1, 0x9F, (void *)tk_eff_dummy);
    tk_eff_set(1, 0xF, (void *)tk_eff_mv1);
    temp_v0 = tk_eff_set(1, 0x1A, (void *)tk_eff_mv3_0032A210);
    M2C_FIELD(temp_v0, s8 *, 0x20) = 2;
    M2C_FIELD(temp_v0, s8 **, 0x14) = &lobby_cursor[2];
    if ((USER_WIN + USER_LOSE) >= 0x32) {
        tk_eff_set(1, 0x15, (void *)tk_eff_dummy);
    } else {
        nwSetEff_AutoSelectMark(2);
    }
    nwSetEff_AutoSelectMark(1);
    tk_rank_set(232.0f, 192.0f, USER_RANK);
    net_time_disp();
}

extern s32 USER_HANDLE[];
extern u8 COM_R_No_1;
extern u16 PLAZA_JOIN[];
extern s32 sprintf(char *, const char *, ...);
extern s32 USER_RANKING;
extern s32 USER_RANKING_TOTAL;
extern char anon_96_003DFDA0[];
extern char anon_97_003DFDB0[];
extern f32 rank_pos;

void tk_eff_mv_00329FF0(PLW *wk) {
    char buf[0x20 + 0x10];

    nfSetColor(0);
    nfDisp(322.0f, 50.0f, 1245.0f, (char *)USER_HANDLE);
    {
        nfSetColor(0);
        sprintf((char *)buf, (const char *)anon_96_003DFDA0, USER_RANKING, USER_RANKING_TOTAL);
    }
    {
        nfDisp(rank_pos, 78.0f, 1245.0f, (void *)buf);
        if (COM_R_No_1 == 1) {
            {
                nfSetColor(0);
                sprintf(buf, anon_97_003DFDB0, PLAZA_JOIN[0]);
            }
            nfDisp(479.0f, 370.0f, 1245.0f, buf);
        }
    }
}

extern s8 anon_108_003DFDB8[];
extern u32 USER_MONEY;
void tk_eff_mv1(void) {
    char buf[32];
    u32 n;
    u8 o;

    nfSetColor(0);
    n = USER_MONEY;
    o = n > 0x05F5E0FF;
    if (o) {
        n = 0x05F5E0FF;
    }
    sprintf((char *)buf, (const char *) anon_108_003DFDB8, n);
    nfDisp(430.0f, 405.0f, 1245.0f, buf);
}

extern f32 cursor_pos__116[];
void netInit_Cursor(PLW *);
void tk_bright_sub(PLW *);
void tk_kettei_sub(PLW *);
static void tk_eff_mv2(PLW *arg0) {
    u8 *temp_s0;

    temp_s0 = (u8 *)arg0->link;
    switch (arg0->routine_1) {
    case 0:
        arg0->routine_1 += 1;
        *(s32 *)&arg0->pos3d_x = 0xC31A0000;
        netInit_Cursor(arg0);
        /* fallthrough */
    case 1:
    case 2:
        arg0->pos3d_y = cursor_pos__116[temp_s0[8]];
        if (temp_s0[0xC] != 0) {
            arg0->routine_1 = 3;
            netInit_Cursor(arg0);
            return;
        }
        tk_bright_sub(arg0);
        break;
    case 3:
        tk_kettei_sub(arg0);
        break;
    }
}

extern s8 TASK_ACT_FLAG;
extern s8 dialog_act;
extern s8 Shot_ptr;
extern f32 eff01_cursol_y[][5];
static void tk_eff_mv3_0032A210(PLW *arg0) {
    arg0->pos3d_y = eff01_cursol_y[arg0->unk_020][*(u8 *)arg0->link];
    if ((TASK_ACT_FLAG == 0) && (dialog_act == 0) && (arg0->routine_1 < 3) && (Shot_ptr != 0)) {
        arg0->routine_1 = 3;
        netInit_Cursor(arg0);
    }
    switch (arg0->routine_1) {
    case 0:
        arg0->routine_1 += 1;
        *(s32 *)&arg0->pos3d_x = 0xC31A0000;
        netInit_Cursor(arg0);
        /* fallthrough */
    case 1:
    case 2:
        tk_bright_sub(arg0);
        break;
    case 3:
        tk_kettei_sub(arg0);
        break;
    }
}

extern u8 COM_R_No_1;
extern u16 LOBBY_JOIN[];
extern f32 pppos_tbl[][2];
extern u16 wait_join;
static void tk_eff_mv7(PLW *arg0);
static void tk_eff_mv7(PLW *arg0)
{
  switch (arg0->routine_0)
  {
    case 0:
      arg0->routine_0 = arg0->routine_0 + 1;

    case 1:
      switch (arg0->pl_slot)
    {
      case 0:
        if (COM_R_No_1 == 3)
      {
        if (wait_join > 1)
        {
          arg0->disp_on = 1;
        }
        else
        {
          arg0->disp_on = 0;
        }
      }
      else
        if (wait_join != 0)
      {
        arg0->disp_on = 1;
      }
      else
      {
        arg0->disp_on = 0;
      }
        break;

      case 1:

      case 2:
        if (LOBBY_JOIN[arg0->pl_slot] != 0)
      {
        arg0->disp_on = 1;
      }
      else
      {
        arg0->disp_on = 0;
      }
        break;
        return;

    }

      *((f32 *) (((s8 *) arg0) + 0x30)) = pppos_tbl[arg0->pl_slot][0];
      *((f32 *) (((s8 *) arg0) + 0x34)) = pppos_tbl[arg0->pl_slot][1];
      *((s32 *) (((s8 *) arg0) + 0x38)) = 0x40000000;

  }

}

static void tk_eff_mv7(PLW *arg0);
void nwSetEff_AutoSelectMark(s8 arg0) {
    void *temp_v0;

    temp_v0 = tk_eff_set(1, 0xB1, (void *)tk_eff_mv7);
    M2C_FIELD(temp_v0, s8 *, 0x8C) = arg0;
    M2C_FIELD(temp_v0, s8 *, 2) = 0;
}

extern u8 COM_R_No_0;
extern s32 net_time_flag;
static void net_time_move(void *arg0);
void net_time_disp(void) {
    void *temp_v0;

    if (COM_R_No_0 == 3) {
        temp_v0 = tk_eff_set(1, 0x2B, (void *)net_time_move);
        M2C_FIELD(temp_v0, s8 *, 4) = 0;
        M2C_FIELD(temp_v0, s8 *, 5) = 0;
        M2C_FIELD(temp_v0, s8 *, 2) = 0;
        M2C_FIELD(temp_v0, s32 *, 0x28) = (s32) (M2C_FIELD(temp_v0, s32 *, 0x28) | 0x20);
        net_time_flag = 1;
    }
}

extern s32 isp_connect_timer;
extern char anon_202_003DFE38[];void nfSetTrnsl(f32);
static void net_time_str(f32 x);
static void net_time_str(f32 x) {
#pragma divbyzerocheck on
    char buf[0x20];
    s32 h;
    s32 rem;
    s32 n;
    s32 m;

    h = isp_connect_timer / 216000;
    if (h > 9999) {
        h = 9999;
    }
    rem = isp_connect_timer % 216000;
    m = rem / 3600;
    rem %= 3600;
    sprintf(buf, anon_202_003DFE38, h, m, rem / 60);
    for (n = 1; n < 4; n++) {
        h /= 10;
        if (h <= 0) {
            break;
        }
    }
    nfSetScale(1.0f, 1.0f);
    nfSetColor(0);
    nfSetTrnsl(x);
    nfDisp(46.0f - (12.0f * (f32)(10 - (n + 6))) / 2.0f, 434.0f, 1139.0f, buf);
    nfSetTrnsl(1.0f);
}
#pragma divbyzerocheck off

extern u16 tk_dc_sw[];
static void net_time_str(f32 x);
extern void tk_eff_release();
static void net_time_move(void *arg0)
{
    s8 *work = (s8 *)arg0;

    switch (work[4]) {
    case 0:
        switch (work[5]) {
        case 0:
            work[5]++;
            *(s16 *)(work + 0x1C) = 120;
            break;
        case 1:
            if (TASK_ACT_FLAG != 0) {
                work[5] = 0;
            } else if (--*(s16 *)(work + 0x1C) == 0) {
                work[4] = 1;
                work[5] = 0;
            } else if (tk_dc_sw[0] != 0) {
                work[5] = 0;
            }
            break;
        }
        break;

    case 1:
        switch (work[5]) {
        case 0:
            work[5]++;
            *(s16 *)(work + 0x1C) = 16;
            work[2] = 1;
        case 1:
            if (--*(s16 *)(work + 0x1C) == 0) {
                work[5]++;
            }
            *(f32 *)(work + 0x60) = 1.0f - 0.0625f * *(s16 *)(work + 0x1C);
            net_time_str(*(f32 *)(work + 0x60));
            break;
        case 2:
            if (TASK_ACT_FLAG != 0) {
                work[4] = 0;
                work[5] = 0;
                work[2] = 0;
                *(f32 *)(work + 0x60) = 0.0f;
                net_time_str(0.0f);
            } else {
                if (tk_dc_sw[0] != 0) {
                    work[4] = 2;
                    work[5] = 0;
                }
                net_time_str(1.0f);
            }
            break;
        }
        break;

    case 2:
        switch (work[5]) {
        case 0:
            work[5]++;
            *(s16 *)(work + 0x1C) = 16;
        case 1:
            if (--*(s16 *)(work + 0x1C) == 0) {
                work[5]++;
            }
            *(f32 *)(work + 0x60) = *(s16 *)(work + 0x1C) * 0.0625;
            net_time_str(*(f32 *)(work + 0x60));
            break;
        case 2:
            work[4] = 0;
            work[5] = 0;
            work[2] = 0;
            break;
        }
        break;
    }

    if (net_time_flag == 0) {
        tk_eff_release(arg0);
    }
}
