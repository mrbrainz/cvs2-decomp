#include "common.h"
#include "plw.h"
#include "m2c.h"
extern union { u8 v_u8[0x88 / 1]; u16 v_u16[0x88 / 2]; } Site_info;
void search_move_00();
extern s8 SearchErrorNo;
static s8 rival_answer_wait();
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
static void Input_UserId(s32 arg0);
void message_move_00();

extern s8 routine_2;
extern u8 signal2;
extern u8 Friend_data[];
extern s8 id_ok;
extern s8 routine_0;
extern s8 routine_1;
extern s8 routine_4;
extern s8 signal;
extern union { s32 w[0x190]; u8 b[0x640]; } tmp_friend_data_00555CC0;
extern s8 SEARCH_ID;
s32 search_init(void);
s32 search_init(void) {
    routine_0 = 0;
    routine_2 = 0;
    routine_1 = 0;
    routine_4 = 0;
    signal = 0;
    signal2 = 0;
    Dcon_Work_Init();
    if ((SEARCH_ID != 0) && (strlen(&SEARCH_ID) == 6)) {
        id_ok = 1;
    } else {
        id_ok = 0;
    }
    { void *dest = tmp_friend_data_00555CC0.w; void *src = Friend_data; return memcpy(dest, src, 0x640); }
}

M2C_UNK tk_bright_sub(void *);
s32 tk_kettei_sub(void *);
void han2zen(s8 *, u8 *);
void nfDisp(f32, f32, f32, u8 *);
extern f32 net04_pos[2];
extern u8 USER_COMMENT[];
extern f32 eff01_cursol_xy[][8][4];
extern char anon_129_003DFFF0[];
void tk_eff_mv8(PLW *arg0);
void tk_eff_mv8(PLW *arg0) {
    u8 buf[0x80];
    u8 *q;
    s32 k;
    s32 n;
    s32 j;
    u8 *p;
    s32 i;
    s8 temp_a0;
    f32 dy;
    f32 y;
    f32 yb = 185.0f;
    f32 dd = 26.0f;

    if (arg0->pl_slot == 0) {
        nfSetColor(1);
        han2zen(&SEARCH_ID, buf);
        nfDisp(net04_pos[0], 161.0f, 1245.0f, buf);
        nfSetColor(1);
        n = strlen(USER_COMMENT);
        p = USER_COMMENT;
        for (k = 0; k < 4; k++, p += 0x18) {
            memset(buf, 0, 0x80);
            if (n <= 0) {
                break;
            }
            if (n < 0x18) {
                strncpy(buf, p, n);
            } else {
                strncpy(buf, p, 0x18);
            }
            i = n - 0x18;
            n = i;
            nfDisp(net04_pos[1], 250.0f + dd * (f32)k, 1245.0f, buf);
        }
        nfSetColor(1);
        for (j = 0; j < 3; j++) {
            nfDisp(372.0f, y = 161.0f + (dy = 59.0f * (f32)j), 1245.0f, Friend_data + ((routine_4 + j) << 5));
            nfDisp(404.0f, yb + dy, 1245.0f, Friend_data + ((routine_4 + j) << 5) + 8);
            q = Friend_data + ((routine_4 + j) << 5);
            if (*q != 0) {
                sprintf(buf, anon_129_003DFFF0, *(s32 *)(q + 0x1C));
                nfDisp(500.0f, y, 1245.0f, buf);
            }
        }
    }
    arg0->disp_on = ((f32)arg0->pl_slot != eff01_cursol_xy[arg0->unk_020][routine_1][2]) ? 0 : 1;
    arg0->scale_x = eff01_cursol_xy[arg0->unk_020][routine_1][3];
    arg0->scale_y_bits = 0x3F800000;
    arg0->pos3d_x = eff01_cursol_xy[arg0->unk_020][routine_1][0];
    arg0->pos3d_y = eff01_cursol_xy[arg0->unk_020][routine_1][1];
    temp_a0 = arg0->routine_1;
    switch (temp_a0) {
    case 0:
        arg0->routine_1 = (s8)(temp_a0 + 1);
        arg0->pos3d_x_bits = 0xC31A0000;
        arg0->disp_flags = (s32)(arg0->disp_flags | 0x410);
        netInit_Cursor(arg0);
        /* fallthrough */
    case 1:
        if ((u8)signal != 0) {
            arg0->routine_1 = 2;
            netInit_Cursor(arg0);
        } else {
            tk_bright_sub(arg0);
        }
        break;
    case 2:
        if ((u8)signal == 0) {
            arg0->routine_1 = 1;
            netInit_Cursor(arg0);
        } else if (tk_kettei_sub(arg0) != 0) {
            arg0->routine_1 += 1;
        }
        break;
    case 3:
        if ((u8)signal == 0) {
            arg0->routine_1 = 1;
            netInit_Cursor(arg0);
        } else {
            tk_bright_sub(arg0);
        }
        break;
    }
}

extern s8 routine_2;
extern s8 routine_3;
extern u8 signal2;
extern f32 sub04_tbl[];
static void tk_eff_mv9();
static void tk_eff_mv9(void *arg0) {
    struct { s8 p[0x30]; f32 v; } *fa_arg0_30;
    struct { s8 p[0x34]; f32 v; } *fa_arg0_34;
    struct { s8 p[0x5]; s8 v; } *fa_arg0_5;
    s8 temp_a0;

    fa_arg0_5 = (void *)arg0;
    fa_arg0_34 = (void *)arg0;
    fa_arg0_30 = (void *)arg0;
    fa_arg0_30->v = (f32) sub04_tbl[0];
    fa_arg0_34->v = (f32) (sub04_tbl[2] + ((f32) routine_3 * sub04_tbl[1]));
    if ((fa_arg0_5->v < 4) && (routine_2 == 0)) {
        fa_arg0_5->v = 4;
        netInit_Cursor();
    }
    temp_a0 = fa_arg0_5->v;
    switch (temp_a0) {                              /* irregular */
    case 0:
        fa_arg0_5->v = (s8) (temp_a0 + 1);
        netInit_Cursor(arg0);
        /* fallthrough */
    case 1:
        if (signal2 != 0) {
            fa_arg0_5->v = (s8) (fa_arg0_5->v + 1);
        } else {
            tk_bright_sub(arg0);
        }
        /* fallthrough */
    case 2:
        if (signal2 == 0) {
            fa_arg0_5->v = 1;
            break;
        }
        if (tk_kettei_sub(arg0) != 0) {
            fa_arg0_5->v = (s8) (fa_arg0_5->v + 1);
            break;
        }
        break;
    case 3:
        if (signal2 == 0) {
            fa_arg0_5->v = 1;
            break;
        }
        tk_bright_sub(arg0);
        break;
    default:
        tk_eff_release(arg0);
        break;
    }
}

extern f32 eff7_pos[];
extern f32 eff07_cursol_xy[];
void nwDispStr_Html(u8 *, f32, f32, f32);
static void tk_eff_mv7_0032BDA0(PLW *arg0);
static void tk_eff_mv7_0032BDA0(PLW *arg0) {
    u8 buf[0x80];
    s8 temp_a0;

    nfSetColor(1);
    han2zen(&SEARCH_ID, buf);
    nfDisp(eff7_pos[0], eff7_pos[1], 1245.0f, buf);
    nwDispStr_Html(Site_info.v_u8 + 7, eff7_pos[2], eff7_pos[3], 1245.0f);
    arg0->pos3d_x = eff07_cursol_xy[routine_1 * 4];
    arg0->pos3d_y = eff07_cursol_xy[routine_1 * 4 + 1];
    arg0->scale_x = eff07_cursol_xy[routine_1 * 4 + 3];
    arg0->scale_y_bits = 0x3F800000;
    temp_a0 = arg0->routine_1;
    switch (temp_a0) {
    case 0:
        arg0->routine_1 = (s8) (temp_a0 + 1);
        arg0->pos3d_x_bits = 0xC31A0000;
        arg0->disp_flags = (s32) (arg0->disp_flags | 0x410);
        netInit_Cursor(arg0);
        /* fallthrough */
    case 1:
        if ((u8) signal != 0) {
            arg0->routine_1 = 2;
            netInit_Cursor(arg0);
        } else {
            tk_bright_sub(arg0);
        }
        break;
    case 2:
        if ((u8) signal == 0) {
            arg0->routine_1 = 0;
        } else {
            tk_kettei_sub(arg0);
        }
        break;
    }
}

static u8 Check_InputLever_0032DF60(s32 arg0);
s32 Task_bar_ck();
s32 tk_sw_OK_ck();
extern s32 timer_0;
static void Input_UserId(s32 arg0)
{
  int new_var;
  switch (routine_2)
  {
    case 0:
      if (Task_bar_ck(routine_2) == 0)
    {
      if (tk_sw_OK_ck() != 0)
      {
        routine_2 += 1;
        signal = 1;
        timer_0 = 0x10;
        Sound_Heart_SYSTEM(0, 0x92);
        break;
      }
      if (tk_sw_CANCEL_ck() != 0)
      {
        routine_1 = 3;
        Sound_Heart_SYSTEM(0, 0x93);
        break;
      }
      routine_1 = Check_InputLever_0032DF60(arg0);
      break;
    }
      break;

    case 1:
      timer_0 -= 1;
      if (timer_0 < 0)
    {
      routine_2 += 1;
      signal = 0;
      kb_input_init(0, 0, &SEARCH_ID, 6, 6);
      break;
    }
      break;

    default:
      if (kb_input_sub(routine_2) != 0)
    {
      new_var = 0;
      routine_2 = 0;
      if ((SEARCH_ID != 0) && (strlen(&SEARCH_ID) == 6))
      {
        id_ok = 1;
      }
      else
      {
        id_ok = 0;
      }
      Sound_Heart_SYSTEM(new_var, 0x92);
    }
      break;

  }

}

extern void (*dm0d_04_tbl__564[])();
extern void (*message_move_tbl__720[])();
extern u8 USER_COMMENT[];
extern s32 timer_0;
static void Input_UserComment(s32 arg0);
static void Input_UserComment(s32 arg0)
{
  switch (routine_2)
  {
    case 0:
      if (Task_bar_ck(routine_2) == 0)
    {
      if (tk_sw_OK_ck() != 0)
      {
        routine_2 += 1;
        signal = 1;
        timer_0 = 0x10;
        Sound_Heart_SYSTEM(0, 0x92);
        break;
      }
      if (tk_sw_CANCEL_ck() != 0)
      {
        routine_1 = 3;
        Sound_Heart_SYSTEM(0, 0x93);
        break;
      }
      routine_1 = Check_InputLever_0032DF60(arg0);
      break;
    }
      break;

    case 1:
      timer_0 -= 1;
      if (timer_0 < 0)
    {
      routine_2 += 1;
      signal = 0;
      kb_input_init(0, 0, (s32) ((void *) USER_COMMENT), 0x60, 3);
      break;
    }
      break;

    default:
      if (kb_input_sub() != 0)
    {
      routine_2 = 0;
      Sound_Heart_SYSTEM(0, 0x92);
    }
      break;

  }

}

M2C_UNK tk_erase_dialog(u8);
extern u8 kbd[8];
extern s16 dcon_tk_w[];
extern u8 Hear_Come_Enable;
extern u8 dialog_no;
extern s8 dialog_signal;
extern u8 CS_net_Tomodachi[];
extern s8 memory_card_port;
extern s8 memory_card_socket;
extern u8 memory_card_use_flag;
M2C_UNK Move_SaveDataEdit(M2C_UNK arg0);
M2C_UNK Move_SaveDataEdit(M2C_UNK arg0) {
    s16 t;
    s32 r;
    s32 i;
    s32 n;
    u8 *p;

    switch (routine_2) {
    case 0:
        if (Task_bar_ck() != 0) {
            break;
        }
        if (tk_sw_OK_ck() != 0) {
            routine_2 += 1;
            timer_0 = 0x10;
            signal = 1;
            Sound_Heart_SYSTEM(0, 0x92);
            return;
        }
        if (tk_sw_CANCEL_ck() != 0) {
            routine_1 = 3;
            Sound_Heart_SYSTEM(0, 0x93);
            break;
        }
        routine_1 = Check_InputLever_0032DF60(arg0);
        break;
    case 1:
        timer_0 -= 1;
        if (timer_0 < 0) {
            routine_2 += 1;
            signal = 0;
            routine_3 = 0;
            tk_eff_set(1, 0x3B, (void *)tk_eff_mv9);
        }
        break;
    case 2:
        if (tk_sw_OK_ck() != 0 && *((u8 *)tmp_friend_data_00555CC0.w + ((routine_4 + routine_3) << 5)) != 0) {
            routine_2 += 1;
            signal2 = 1;
            timer_0 = 0x10;
            Sound_Heart_SYSTEM(0, 0x92);
            Hear_Come_Enable = 0;
            break;
        }
        if (tk_sw_CANCEL_ck() != 0) {
            routine_2 = 0;
            Sound_Heart_SYSTEM(0, 0x93);
            break;
        }
        if (tk_sw_on_ck(1) != 0 || kbd[2] == 0x52 || (kbd[2] == 0x2B && (kbd[3] & 0x22))) {
            routine_3 -= 1;
            Sound_Heart_SYSTEM(0, 0x90);
            if (routine_3 < 0) {
                if (routine_4 == 0) {
                    p = (u8 *)tmp_friend_data_00555CC0.w;
                    for (i = 0; i < 0x32; i++, p += 0x20) {
                        if (*p == 0) {
                            break;
                        }
                    }
                    if (i < 3) {
                        routine_3 = (i == 0) ? 0 : i - 1;
                    } else {
                        routine_4 = i - 3;
                        routine_3 = 2;
                    }
                } else {
                    routine_4 -= 1;
                    routine_3 = 0;
                }
            }
        }
        if (tk_sw_on_ck(2) != 0 || kbd[2] == 0x51 || kbd[2] == 0x2B) {
            routine_3 += 1;
            Sound_Heart_SYSTEM(0, 0x90);
            if (routine_3 > 2) {
                n = routine_4 + routine_3;
                if (n >= 0x32 || *(u8 *)&tmp_friend_data_00555CC0.w[n * 8] == 0) {
                    routine_3 = 0;
                    routine_4 = 0;
                } else {
                    routine_4 += 1;
                    routine_3 = 2;
                }
            } else if (*((u8 *)tmp_friend_data_00555CC0.w + ((routine_4 + routine_3) << 5)) == 0) {
                routine_3 -= 1;
            }
        }
        break;
    case 3:
        timer_0 -= 1;
        if (timer_0 < 0) {
            routine_2 += 1;
            dialog_no = 1;
            dcon_tk_w[4] = 0x20;
            signal2 = 0;
            tk_erase_ID_dialog(0x3C, (s32)&dialog_no, (s32)((u8 *)tmp_friend_data_00555CC0.w + ((routine_4 + routine_3) << 5)));
        }
        break;
    case 4:
        t = dcon_tk_w[4] - 1;
        dcon_tk_w[4] = t;
        if (t <= 0) {
            routine_2 += 1;
        }
        break;
    case 5:
        if (tk_sw_CANCEL_ck() != 0) {
            Sound_Heart_SYSTEM(0, 0x93);
            Hear_Come_Enable = 1;
            routine_2 = 7;
            dcon_tk_w[4] = 0xC;
            tk_erase_dialog(0x3C);
            break;
        }
        if (tk_sw_OK_ck() != 0) {
            routine_2 += 1;
            dialog_signal = 1;
            dcon_tk_w[4] = 0x10;
            Sound_Heart_SYSTEM(0, 0x92);
            break;
        }
        tk_lever_ck3(&dialog_no, 1, 0);
        break;
    case 6:
        dcon_tk_w[4] -= 1;
        if (dcon_tk_w[4] < 0) {
            if ((s8)dialog_no == 0) {
                routine_2 = 8;
                dcon_tk_w[4] = 0xC;
                tk_erase_dialog(0x3C);
            } else {
                routine_2 += 1;
                Hear_Come_Enable = 1;
                dcon_tk_w[4] = 0xC;
                tk_erase_dialog(0x3C);
            }
        }
        break;
    case 7:
        t = dcon_tk_w[4] - 1;
        dcon_tk_w[4] = t;
        if (t <= 0) {
            routine_2 = 0;
        }
        break;
    case 8:
        t = dcon_tk_w[4] - 1;
        dcon_tk_w[4] = t;
        if (t <= 0) {
            memcpy(&tmp_friend_data_00555CC0.w[(routine_4 + routine_3) * 8], &tmp_friend_data_00555CC0.w[(routine_4 + routine_3 + 1) * 8], (0x32 - (routine_4 + routine_3 + 1)) * 0x20);
            tmp_friend_data_00555CC0.b[0x620] = 0;
            tmp_friend_data_00555CC0.b[0x628] = 0;
            tmp_friend_data_00555CC0.w[0x63C / 4] = 0;
            if (memory_card_use_flag == 0) {
                Hear_Come_Enable = 1;
                routine_2 = 0;
                memcpy(Friend_data, tmp_friend_data_00555CC0.w, 0x640);
            } else {
                Hear_Come_Enable = 0;
                routine_2 += 1;
                netfile_save_sub_init();
                memcpy(CS_net_Tomodachi, tmp_friend_data_00555CC0.w, 0x640);
            }
        }
        break;
    case 9:
        r = netfile_save_sub(memory_card_socket, memory_card_port);
        if (r != 0) {
            routine_2 = 0;
            Hear_Come_Enable = 1;
            if (r < 0) {
                memcpy(tmp_friend_data_00555CC0.w, Friend_data, 0x640);
                memcpy(CS_net_Tomodachi, Friend_data, 0x640);
            } else {
                memcpy(Friend_data, CS_net_Tomodachi, 0x640);
            }
        }
        break;
    }
}

void search_move_00(void) {
    Input_UserId(0);
}

static void Input_UserComment(s32 arg0);
void search_move_10();
void search_move_10(void) {
    Input_UserComment(0);
}

M2C_UNK nwSetEff_FreeDialog(M2C_UNK, u8 *);
extern u8 anser_string[];
extern u8 dialog_no;
void search_move_20(void);
void search_move_20(void) {
    switch (routine_2) {
    case 0:
        if (Task_bar_ck(routine_2) != 0) {
            break;
        }
        if (tk_sw_OK_ck() != 0) {
            if (id_ok != 0) {
                routine_2 += 1;
                Sound_Heart_SYSTEM(0, 0x92);
                timer_0 = 0x14;
                tk_disp_dialog(dialog_no = 0x35);
                signal = 1;
                Hall_search_request();
                return;
            }
        } else {
            if (tk_sw_CANCEL_ck() != 0) {
                routine_1 = 3;
                Sound_Heart_SYSTEM(0, 0x93);
                return;
            }
            routine_1 = Check_InputLever_0032DF60(0);
            return;
        }
        break;
    case 1:
        timer_0 -= 1;
        if (timer_0 <= 0) {
            routine_2 += 1;
            signal = 0;
            return;
        }
        break;
    case 2:
        if (rival_answer_wait(0) != 0) {
            routine_2 = 3;
            timer_0 = 0x10;
            tk_erase_dialog(dialog_no);
            return;
        }
        break;
    case 3:
        timer_0 -= 1;
        if (timer_0 <= 0) {
            routine_2 += 1;
            nwSetEff_FreeDialog(0x14, anser_string);
        }
        break;
    case 4:
        return;
    }
}

extern s16 dcon_tk_w[];
extern u8 Hear_Come_Enable;
void search_move_30(void);
void search_move_30(void) {
    s16 temp_v1;

    switch (routine_2) {                            /* irregular */
    case 0:
        if (Task_bar_ck(routine_2) == 0) {
            if (tk_sw_OK_ck() != 0) {
                routine_2 += 1;
                dcon_tk_w[0x4] = 0x10;
                Sound_Heart_SYSTEM(0, 0x92);
                Hear_Come_Enable = 0;
                memcpy((s32 *) Friend_data, tmp_friend_data_00555CC0.w, 0x640);
                signal = 1;
                break;
            }
            routine_1 = Check_InputLever_0032DF60(0);
            break;
        }
        break;
    case 1:
        temp_v1 = dcon_tk_w[0x4] - 1;
        dcon_tk_w[0x4] = temp_v1;
        if ((s16) temp_v1 <= 0) {
            routine_2 += 1;
            break;
        }
        break;
    default:
        routine_0 = 0xA;
        break;
    }
}

extern u8 kbd[8];
void search_move_40(void);
void search_move_40(void) {
    s32 i;
    s32 t;
    u8 *p;

    switch (routine_2) {
    case 0:
        if (Task_bar_ck() == 0) {
            if (tk_sw_OK_ck() != 0) {
                routine_2 += 1;
                timer_0 = 0x10;
                signal = 1;
                Sound_Heart_SYSTEM(0, 0x92);
                break;
            }
            if (tk_sw_CANCEL_ck() != 0) {
                routine_1 = 3;
                Sound_Heart_SYSTEM(0, 0x93);
                break;
            }
            routine_1 = Check_InputLever_0032DF60(0);
        }
        break;
    case 1:
        timer_0 -= 1;
        if (timer_0 < 0) {
            routine_2 += 1;
            signal = 0;
            routine_3 = 0;
            tk_eff_set(1, 0x3B, (void *)tk_eff_mv9);
        }
        break;
    case 2:
        if (tk_sw_OK_ck() != 0 && *((u8 *)tmp_friend_data_00555CC0.w + ((routine_4 + routine_3) << 5)) != 0) {
            routine_2 += 1;
            signal2 = 1;
            timer_0 = 0x10;
            Sound_Heart_SYSTEM(0, 0x92);
            break;
        }
        if (tk_sw_CANCEL_ck() != 0) {
            routine_2 = 0;
            Sound_Heart_SYSTEM(0, 0x93);
            break;
        }
        if (tk_sw_on_ck(1) != 0 || kbd[2] == 0x52 || (kbd[2] == 0x2B && (kbd[3] & 0x22))) {
            routine_3 -= 1;
            Sound_Heart_SYSTEM(0, 0x90);
            if (routine_3 < 0) {
                if (routine_4 == 0) {
                    p = (u8 *)tmp_friend_data_00555CC0.w;
                    for (i = 0; i < 50; i++, p += 0x20) {
                        if (*p == 0) break;
                    }
                    if (i < 3) {
                        routine_3 = (i == 0) ? 0 : i - 1;
                    } else {
                        routine_4 = i - 3;
                        routine_3 = 2;
                    }
                } else {
                    routine_4 -= 1;
                    routine_3 = 0;
                }
            }
        }
        if (tk_sw_on_ck(2) != 0 || kbd[2] == 0x51 || kbd[2] == 0x2B) {
            routine_3 += 1;
            Sound_Heart_SYSTEM(0, 0x90);
            if (routine_3 > 2) {
                t = routine_4 + routine_3;
                if (t >= 50 || *(u8 *)&tmp_friend_data_00555CC0.w[t * 8] == 0) {
                    routine_3 = 0;
                    routine_4 = 0;
                } else {
                    routine_4 += 1;
                    routine_3 = 2;
                }
            } else if (*((u8 *)tmp_friend_data_00555CC0.w + ((routine_4 + routine_3) << 5)) == 0) {
                routine_3 -= 1;
            }
        }
        break;
    case 3:
        timer_0 -= 1;
        if (timer_0 < 0) {
            routine_2 = 0;
            signal2 = 0;
            strcpy(&SEARCH_ID, (u8 *)tmp_friend_data_00555CC0.w + ((routine_4 + routine_3) << 5));
            if (SEARCH_ID != 0 && strlen(&SEARCH_ID) == 6) {
                id_ok = 1;
            } else {
                id_ok = 0;
            }
        }
        break;
    }
}

M2C_UNK Move_SaveDataEdit(M2C_UNK arg0);
void search_move_50();
void search_move_50(void) {
    Move_SaveDataEdit(0);
}

void search_move_60(void);
void search_move_60(void) {
    switch (routine_2) {
    case 0:
        if (Task_bar_ck(routine_2) != 0) {
            break;
        }
        if (tk_sw_OK_ck() != 0) {
            if (id_ok != 0) {
                routine_2 += 1;
                Sound_Heart_SYSTEM(0, 0x92);
                tk_disp_dialog(dialog_no = 0x5C);
                timer_0 = 0x14;
                signal = 1;
                Koso_message_request();
                return;
            }
        } else {
            if (tk_sw_CANCEL_ck() != 0) {
                routine_1 = 3;
                Sound_Heart_SYSTEM(0, 0x93);
                return;
            }
            routine_1 = Check_InputLever_0032DF60(0);
            return;
        }
        break;
    case 1:
        timer_0 -= 1;
        if (timer_0 <= 0) {
            routine_2 += 1;
            signal = 0;
            return;
        }
        break;
    case 2:
        if (rival_answer_wait(0) != 0) {
            routine_2 = 3;
            timer_0 = 0x10;
            tk_erase_dialog(dialog_no);
            return;
        }
        break;
    case 3:
        timer_0 -= 1;
        if (timer_0 <= 0) {
            routine_2 += 1;
            nwSetEff_FreeDialog(0x14, anser_string);
        }
        break;
    case 4:
        return;
    }
}

void search_move_70(void);
void search_move_70(void) {
    switch (routine_2) {
    case 0:
        if (Task_bar_ck() != 0) {
            break;
        }
        if (tk_sw_OK_ck() != 0) {
            if (id_ok != 0) {
                routine_2 += 1;
                Sound_Heart_SYSTEM(0, 0x92);
                timer_0 = 0x3E;
                tk_disp_dialog(dialog_no = 0x72);
                signal = 1;
                Request_UserSite();
                return;
            }
        } else {
            if (tk_sw_CANCEL_ck() != 0) {
                routine_1 = 3;
                Sound_Heart_SYSTEM(0, 0x93);
                return;
            }
            routine_1 = Check_InputLever_0032DF60(0);
            return;
        }
        break;
    case 1:
        timer_0 -= 1;
        if (timer_0 <= 0) {
            routine_2 += 1;
            signal = 0;
            return;
        }
        break;
    case 2:
        switch (rival_answer_wait(0)) {
        case 0:
            break;
        case 1:
            routine_2 = 3;
            timer_0 = 0x10;
            tk_erase_dialog(dialog_no);
            return;
        case 2:
            routine_2 = 5;
            timer_0 = 0x10;
            tk_erase_dialog(dialog_no);
            return;
        }
        break;
    case 3:
        timer_0 -= 1;
        if (timer_0 <= 0) {
            routine_2 += 1;
            nwSetEff_FreeDialog(0x14, anser_string);
        }
        break;
    case 4:
        return;
    case 5:
        routine_0 += 1;
        routine_2 = 0;
        break;
    }
}

void tk_eff_dummy();
void SearchResult(void);
void SearchResult(void) {
    s8 temp_a1;
    void *temp_v0;

    temp_a1 = routine_2;
    switch (temp_a1) {
    case 0:
        routine_1 = 0;
        signal = 0;
        routine_2 += 1;
        Dcon_Work_Init();
        tk_bg_set();
        tk_eff_set(1, 0x1B, (s32 *) tk_eff_mv7_0032BDA0);
        tk_eff_set(1, 0x27, (s32 *) tk_eff_dummy);
        tk_eff_set(1, 0xA8, (s32 *) tk_eff_dummy);
        net_time_disp();
        if ((Site_info.v_u16[0x0] != 1) || (Site_info.v_u16[0x1] != 1) || (Site_info.v_u16[0x2] == 0)) {
            temp_v0 = (void *) (tk_eff_set(1, 0x1C, (s32 *) tk_eff_dummy));
            M2C_FIELD(temp_v0, s32 *, 0x28) = (s32) (M2C_FIELD(temp_v0, s32 *, 0x28) | 0x10);
            M2C_FIELD(temp_v0, s32 *, 0x48) = 0x3F19999A;
            M2C_FIELD(temp_v0, s32 *, 0x4C) = 0x3F99999A;
            M2C_FIELD(temp_v0, s32 *, 0x50) = 0x3F800000;
            M2C_FIELD(temp_v0, s32 *, 0x30) = 0xC3170000;
            M2C_FIELD(temp_v0, s32 *, 0x34) = 0xC3200000;
            M2C_FIELD(temp_v0, s32 *, 0x38) = 0x4049999A;
            routine_1 = 1;
        }
        return;
    case 1:
        if (routine_1 == 0) {
            if (tk_sw_on_ck(8) == 0) {
                if (kbd[2] == 0x4F) {
                    goto block_10;
                }
            } else {
block_10:
                routine_1 = 1;
                Sound_Heart_SYSTEM(0, 0x90);
            }
        } else if ((Site_info.v_u16[0x0] == 1) && (Site_info.v_u16[0x1] == 1) && (Site_info.v_u16[0x2] != 0) && ((tk_sw_on_ck(4) != 0) || (kbd[2] == 0x50))) {
            routine_1 = 0;
            Sound_Heart_SYSTEM(0, 0x90);
        }
        if (tk_sw_OK_ck() != 0) {
            Sound_Heart_SYSTEM(0, 0x92);
            if (routine_1 == 0) {
                timer_0 = 0x3E;
                routine_2 += 1;
                tk_disp_dialog(dialog_no = 0x34);
                signal = 1;
                Reqest_SiteMovement();
                return;
            }
            signal = 1;
            routine_2 = 6;
            timer_0 = 0x10;
            return;
        }
        if (tk_sw_CANCEL_ck() != 0) {
            routine_1 = 1;
            Sound_Heart_SYSTEM(0, 0x93);
            return;
        }
        break;
    case 2:
        timer_0 -= 1;
        if (timer_0 <= 0) {
            routine_2 = temp_a1 + 1;
            return;
        }
        break;
    case 3:
        if (rival_answer_wait(0) != 0) {
            routine_2 = 4;
            timer_0 = 0x10;
            tk_erase_dialog((s32) dialog_no);
            return;
        }
        break;
    case 4:
        timer_0 -= 1;
        if (timer_0 <= 0) {
            routine_2 = temp_a1 + 1;
            nwSetEff_FreeDialog(0x14, anser_string);
            return;
        }
        break;
    case 6:
        timer_0 -= 1;
        if (timer_0 <= 0) {
            Return_BattleApplyMode();
        }
        break;
    }
}

void tk_eff_mv8(PLW *arg0);
extern u8 Hear_Come_Enable;
M2C_UNK Hall_search_return();
void SearchResult(void);
extern s8 routine_0;
extern s8 routine_1;
void search_move(void);
void search_move(void) {
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v0_3;

    switch (routine_0) {                            /* irregular */
    case 0:
        routine_0 += 1;
        tk_bg_set();
        tk_eff_set(1, 0x12, (s32 *) tk_eff_dummy);
        tk_eff_set(1, 0xA2, (s32 *) tk_eff_dummy);
        temp_v0 = (void *) (tk_eff_set(1, 0x1A, (s32 *) tk_eff_mv8));
        if (temp_v0 != 0) {
            M2C_FIELD(temp_v0, s8 *, 0x20) = 0;
            M2C_FIELD(temp_v0, s8 *, 0x8C) = 0;
        }
        temp_v0_2 = (void *) (tk_eff_set(1, 0x1B, (s32 *) tk_eff_mv8));
        if (temp_v0_2 != 0) {
            M2C_FIELD(temp_v0_2, s8 *, 0x20) = 0;
            M2C_FIELD(temp_v0_2, s8 *, 0x8C) = 1;
        }
        temp_v0_3 = (void *) (tk_eff_set(1, 0x1A, (s32 *) tk_eff_mv8));
        if (temp_v0_3 != 0) {
            M2C_FIELD(temp_v0_3, s8 *, 0x20) = 0;
            M2C_FIELD(temp_v0_3, s8 *, 0x8C) = 2;
        }
        net_time_disp();
        return;
    case 1:
        dm0d_04_tbl__564[routine_1]();
        return;
    case 2:
        SearchResult();
        return;
    default:
        Hear_Come_Enable = 1;
        Hall_search_return();
        return;
    }
}

static s8 rival_answer_wait() {
    return SearchErrorNo;
}

void message_move_00(void) {
    Input_UserId(1);
}

static void Input_UserComment(s32 arg0);
void message_move_10();
void message_move_10(void) {
    Input_UserComment(1);
}

extern u8 anser_string[];
extern u8 dialog_no;
void message_move_20(void);
void message_move_20(void) {
    switch (routine_2) {
    case 0:
        if (tk_sw_OK_ck() != 0) {
            if (id_ok != 0) {
                routine_2 += 1;
                Sound_Heart_SYSTEM(0, 0x92);
                tk_disp_dialog(dialog_no = 0x5C);
                timer_0 = 0x14;
                signal = 1;
                Koso_message_request();
                return;
            }
        } else {
            if (tk_sw_CANCEL_ck() != 0) {
                routine_1 = 3;
                Sound_Heart_SYSTEM(0, 0x93);
                return;
            }
            routine_1 = Check_InputLever_0032DF60(1);
            return;
        }
        break;
    case 1:
        timer_0 -= 1;
        if (timer_0 <= 0) {
            routine_2 += 1;
            signal = 0;
            return;
        }
        break;
    case 2:
        if (rival_answer_wait(0) != 0) {
            routine_2 = 3;
            timer_0 = 0x10;
            tk_erase_dialog(dialog_no);
            return;
        }
        break;
    case 3:
        timer_0 -= 1;
        if (timer_0 <= 0) {
            routine_2 += 1;
            nwSetEff_FreeDialog(0x14, anser_string);
        }
        break;
    case 4:
        return;
    }
}

void message_move_30(void);
void message_move_30(void)
{
  s16 temp_v1;
  switch (routine_2)
  {
    case 0:
      if (tk_sw_OK_ck() != 0)
    {
      routine_2 += 1;
      signal = 1;
      dcon_tk_w[0x4] = 0x10;
      Sound_Heart_SYSTEM(0, 0x92);
      Hear_Come_Enable = 0;
      memcpy((s32 *) Friend_data, tmp_friend_data_00555CC0.w, 0x640);
      break;
    }
      routine_1 = Check_InputLever_0032DF60(1);
      break;

    case 1:
      temp_v1 = dcon_tk_w[0x4] - 1;
      dcon_tk_w[0x4] = temp_v1;
      if (((s16) temp_v1) <= 0)
    {
      routine_2 += 1;
      break;
    }
      break;

    default:
      routine_0 += 1;
      break;

  }

}

M2C_UNK Move_SaveDataEdit(M2C_UNK arg0);
void message_move_50();
void message_move_50(void) {
    Move_SaveDataEdit(1);
}

extern u8 VS_USER_ID[8];
extern u8 VS_USER_HANDLE[];
extern s8 dialog_signal;
extern u8 CS_net_Tomodachi[];
extern u8 dialog_no_buff;
extern s8 memory_card_port;
extern s8 memory_card_socket;
extern u8 memory_card_use_flag;
void message_move_40(void);
void message_move_40(void) {
    s16 t;
    s32 r;
    s32 i;
    s32 found;
    u8 *p;
    u8 *q;

    switch (routine_2) {
    case 0:
        if (tk_sw_OK_ck() != 0) {
            p = (u8 *)tmp_friend_data_00555CC0.w;
            found = 0;
            for (i = 0; i < 0x32; i++, p += 0x20) {
                if (strcmp(p, VS_USER_ID) == 0 && strcmp(p + 8, VS_USER_HANDLE) == 0) {
                    found = 1;
                }
            }
            if (found == 0) {
                routine_2 += 1;
                timer_0 = 0x10;
                signal = 1;
                Sound_Heart_SYSTEM(0, 0x92);
                return;
            }
            break;
        }
        if (tk_sw_CANCEL_ck() != 0) {
            routine_1 = 3;
            Sound_Heart_SYSTEM(0, 0x93);
            break;
        }
        routine_1 = Check_InputLever_0032DF60(1);
        break;
    case 1:
        timer_0 -= 1;
        if (timer_0 < 0) {
            routine_2 += 1;
            dialog_no = 1;
            dcon_tk_w[4] = 0x20;
            signal = 0;
            tk_disp_dialog2(0x20, &dialog_no);
        }
        break;
    case 2:
        dcon_tk_w[4] -= 1;
        if (dcon_tk_w[4] == 0) {
            routine_2 += 1;
        }
        break;
    case 3:
        tk_lever_ck3(&dialog_no, 1, 2);
        if (tk_sw_OK_ck() != 0) {
            routine_2 += 1;
            dialog_signal = 1;
            dcon_tk_w[4] = 0x10;
            Sound_Heart_SYSTEM(0, 0x92);
        } else if (tk_sw_CANCEL_ck() != 0) {
            routine_2 = 0;
            Sound_Heart_SYSTEM(0, 0x93);
            tk_erase_dialog(0x20);
        }
        break;
    case 4:
        dcon_tk_w[4] -= 1;
        if (dcon_tk_w[4] < 0) {
            if ((s8)dialog_no == 0) {
                routine_2 += 1;
                dcon_tk_w[4] = 0x20;
                tk_erase_dialog(0x20);
            } else {
                routine_2 = 0;
                tk_erase_dialog(0x20);
            }
        }
        break;
    case 5:
        t = dcon_tk_w[4] - 1;
        dcon_tk_w[4] = t;
        if (t <= 0) {
            routine_2 += 1;
            p = (u8 *)tmp_friend_data_00555CC0.w;
            found = 0;
            for (i = 0; i < 0x32; i++, p += 0x20) {
                if (strcmp(p, VS_USER_ID) == 0) {
                    strcpy((u8 *)&tmp_friend_data_00555CC0.w[i * 8] + 8, VS_USER_HANDLE);
                    found = 1;
                    Hear_Come_Enable = 0;
                    break;
                }
                if (*p == 0) {
                    q = (u8 *)&tmp_friend_data_00555CC0.w[i * 8];
                    strcpy(q, VS_USER_ID);
                    strcpy(q + 8, VS_USER_HANDLE);
                    tmp_friend_data_00555CC0.w[i * 8 + 7] = 0;
                    found = 1;
                    Hear_Come_Enable = 0;
                    break;
                }
            }
            if (found == 0) {
                routine_2 = 9;
                dcon_tk_w[4] = 0x14C;
                tk_disp_dialog(dialog_no_buff = 0x16);
            }
        }
        break;
    case 6:
        memcpy(CS_net_Tomodachi, tmp_friend_data_00555CC0.w, 0x640);
        if (memory_card_use_flag == 0) {
            Hear_Come_Enable = 1;
            routine_2 = 0;
            memcpy(Friend_data, tmp_friend_data_00555CC0.w, 0x640);
        } else {
            Hear_Come_Enable = 0;
            routine_2 += 1;
            netfile_save_sub_init();
        }
        break;
    case 7:
        r = netfile_save_sub(memory_card_socket, memory_card_port);
        if (r != 0) {
            routine_2 = 0;
            Hear_Come_Enable = 1;
            if (r < 0) {
                memcpy(tmp_friend_data_00555CC0.w, Friend_data, 0x640);
                memcpy(CS_net_Tomodachi, Friend_data, 0x640);
            } else {
                memcpy(Friend_data, CS_net_Tomodachi, 0x640);
            }
        }
        break;
    case 8:
        break;
    case 9:
        t = dcon_tk_w[4] - 1;
        dcon_tk_w[4] = t;
        if (t <= 0) {
            routine_2 += 1;
            dcon_tk_w[4] = 0x20;
            tk_erase_dialog(dialog_no_buff);
        }
        break;
    case 10:
        t = dcon_tk_w[4] - 1;
        dcon_tk_w[4] = t;
        if (t <= 0) {
            routine_2 = 0;
            Hear_Come_Enable = 1;
        }
        break;
    }
}

s32 message_move(void);
s32 message_move(void) {
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v0_3;

    switch (routine_0) {                            /* irregular */
    case 0:
        routine_0 += 1;
        tk_bg_set();
        tk_eff_set(1, 0x3F, (s32 *) tk_eff_dummy);
        tk_eff_set(1, 0xAC, (s32 *) tk_eff_dummy);
        temp_v0 = (void *) (tk_eff_set(1, 0x1A, (void *)tk_eff_mv8));
        if (temp_v0 != 0) {
            M2C_FIELD(temp_v0, s8 *, 0x20) = 1;
            M2C_FIELD(temp_v0, s8 *, 0x8C) = 0;
        }
        temp_v0_2 = (void *) (tk_eff_set(1, 0x1B, (void *)tk_eff_mv8));
        if (temp_v0_2 != 0) {
            M2C_FIELD(temp_v0_2, s8 *, 0x20) = 1;
            M2C_FIELD(temp_v0_2, s8 *, 0x8C) = 1;
        }
        temp_v0_3 = (void *) (tk_eff_set(1, 0x1A, (void *)tk_eff_mv8));
        if (temp_v0_3 != 0) {
            M2C_FIELD(temp_v0_3, s8 *, 0x20) = 1;
            M2C_FIELD(temp_v0_3, s8 *, 0x8C) = 2;
        }
        net_time_disp();
        break;
    case 1:
        message_move_tbl__720[routine_1]();
        break;
    default:
        Hear_Come_Enable = 1;
        Hall_search_return();
        return 1;
    }
    return 0;
}

extern u8 kbd[8];
extern u8 cursor_number_tbl_003DFE80[];
static u8 Check_InputLever_0032DF60(s32 arg0) {
    u8 var_s0;

    var_s0 = 0;
    if (tk_sw_on_ck(1) != 0 || kbd[2] == 0x52) {
        var_s0 = 1;
        Sound_Heart_SYSTEM(0, 0x90);
    } else if (tk_sw_on_ck(2) != 0 || kbd[2] == 0x51) {
        var_s0 = 2;
        Sound_Heart_SYSTEM(0, 0x90);
    } else if (tk_sw_on_ck(4) != 0 || kbd[2] == 0x50) {
        var_s0 = 3;
        Sound_Heart_SYSTEM(0, 0x90);
    } else if (tk_sw_on_ck(8) != 0 || kbd[2] == 0x4F) {
        var_s0 = 4;
        Sound_Heart_SYSTEM(0, 0x90);
    } else if (kbd[2] == 0x2B && (kbd[3] & 0x22)) {
        var_s0 = 6;
        Sound_Heart_SYSTEM(0, 0x90);
    } else if (kbd[2] == 0x2B) {
        var_s0 = 5;
        Sound_Heart_SYSTEM(0, 0x90);
    }
    return *((routine_1 * 7) + ((var_s0 & 0xFF) + (cursor_number_tbl_003DFE80 + ((arg0 & 0xFF) * 0x38))));
}
