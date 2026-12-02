#include "common.h"
#include "plw.h"
#include "m2c.h"
void nwSetMax_ProgressBar();
extern f32 progress_bar_ptr;
void nwErase_ProgressBar();

static void tk_bar_mv(PLW *wk);
extern f32 progress_rate;
static void tk_bar_mv(PLW *wk);
void nwInit_ProgressBar(u32 max);
void nwInit_ProgressBar(u32 max) {
    u8 *p;

    p = (u8 *)tk_eff_set(1, 0x29, (s32 *)tk_bar_mv);
    *(f32 **)(p + 0x14) = &progress_bar_ptr;
    p[0x20] = 0;
    p = (u8 *)tk_eff_set(1, 0x28, (s32 *)tk_bar_mv);
    *(f32 **)(p + 0x14) = &progress_bar_ptr;
    p[0x20] = 1;
    *(s32 *)(p + 0x28) |= 0x10;
    *(f32 *)(p + 0x48) = 0.0f;
    *(f32 *)(p + 0x50) = 1.0f;
    *(f32 *)(p + 0x4C) = 1.0f;
    *(f32 *)(p + 0x30) = -120.0f;
    progress_rate = 100.0f / max;
    progress_bar_ptr = 0.0f;
}

extern f32 progress_rate;
void nwAdd_ProgressBar(void);
void nwAdd_ProgressBar(void) {
    if (progress_bar_ptr <= 200.0f) {
        progress_bar_ptr += progress_rate;
        if (!(progress_bar_ptr < 100.0f)) {
            progress_bar_ptr = 100.0f;
        }
    }
}

void nwSetMax_ProgressBar(void) {
    progress_bar_ptr = 100.0f;
}

void nwErase_ProgressBar(void) {
    progress_bar_ptr = 255.0f;
}

s32 fptoui(f32);
void han2zen(char *, char *);
void nfSetScale(f32, f32);
void nfDisp(f32, f32, f32, void *);
extern u8 anon_89_003DFCF8[];
extern u8 anon_90_003DFD00[];
extern f32 bar_str_pos[];
static void tk_bar_mv(PLW *wk) {
    char sp20[32];
    char sp40[32];
    f32 *temp_s0;
    f32 temp_f1;

    temp_s0 = M2C_FIELD(wk, f32 **, 0x14);
    temp_f1 = *temp_s0;
    if (!(temp_f1 < 200.0f)) {
        tk_eff_release();
        return;
    }
    if (wk->unk_020 != 0) {
        wk->scale_x = temp_f1 / 100.0f;
        nfSetColor(0);
        nfSetScale(1.0f, 1.0f);
        sprintf(sp40, anon_89_003DFCF8, fptoui(*temp_s0) & 0xFF);
        han2zen(sp40, sp20);
        nfDisp(bar_str_pos[4], bar_str_pos[5], 2.0f, sp20);
        nfDisp(bar_str_pos[6], bar_str_pos[7], 2.0f, anon_90_003DFD00);
    }
}

void tk_eff_dummy();
static void tk_eff_moji(PLW *wk);
void nwSetEff_CapcomInfomation(void);
void nwSetEff_CapcomInfomation(void) {
    u8 *p;
    s32 *q;

    tk_bg_set();
    p = (u8 *) tk_eff_set(1, 8, (s32 *) tk_eff_moji);
    p[0x20] = 2;
    q = (s32 *) tk_eff_set(1, 0x18, (s32 *) tk_eff_dummy);
    q[0x34 / 4] = 0x41700000;
    net_time_disp();
}

extern char tmp_user_id[3][8];
extern s8 tmp_user_handle[];
extern f32 str_pos__99[8];
extern u8 select_handle;
extern char anon_116_003DFD08[];
extern char inp_user_handle[];
extern char news_text_buffer[];
void nwDispStr_Html(char *, f32, f32, f32);
static void tk_eff_moji(PLW *wk) {
    char buf[32];

    switch (wk->unk_020) {
    case 0:
        nfSetColor(0x11);
        han2zen(tmp_user_id[0], buf);
        nfDisp(str_pos__99[0], str_pos__99[2], 1245.0f, buf);
        nfSetColor(1);
        nfDisp(str_pos__99[1], str_pos__99[3], 1245.0f, &tmp_user_handle[0]);
        if (tmp_user_id[1][0] != 0) {
            nfSetColor(0x11);
            han2zen(tmp_user_id[1], buf);
            nfDisp(str_pos__99[0], str_pos__99[4], 1245.0f, buf);
            nfSetColor(1);
            nfDisp(str_pos__99[1], str_pos__99[5], 1245.0f, &tmp_user_handle[0x12]);
        } else {
            nfSetColor(1);
            nfDisp(str_pos__99[0], str_pos__99[4], 1245.0f, anon_116_003DFD08);
            nfDisp(str_pos__99[1], str_pos__99[5], 1245.0f, anon_116_003DFD08);
        }
        if (tmp_user_id[2][0] != 0) {
            nfSetColor(0x11);
            han2zen(tmp_user_id[2], buf);
            nfDisp(str_pos__99[0], str_pos__99[6], 1245.0f, buf);
            nfSetColor(1);
            nfDisp(str_pos__99[1], str_pos__99[7], 1245.0f, &tmp_user_handle[0x24]);
        } else {
            nfSetColor(1);
            nfDisp(str_pos__99[0], str_pos__99[6], 1245.0f, anon_116_003DFD08);
            nfDisp(str_pos__99[1], str_pos__99[7], 1245.0f, anon_116_003DFD08);
        }
        break;
    case 1:
        if (tmp_user_id[select_handle][0] != 0) {
            nfSetColor(0x11);
            han2zen(tmp_user_id[select_handle], buf);
            { f32 z = 1245.0f; nfDisp(90.0f, 134.0f, z, buf); }
        } else {
            nfSetColor(1);
            nfDisp(90.0f, 134.0f, 1245.0f, anon_116_003DFD08);
        }
        nfSetColor(1);
        nfDisp(90.0f, 273.0f, 1245.0f, inp_user_handle);
        break;
    case 2:
        nwDispStr_Html(news_text_buffer, 104.0f, 84.0f, 2.0f);
        break;
    }
}

static void tk_eff_mv4(void *arg0);
extern s8 tmp_user_handle[];
static void tk_eff_mv3(PLW *wk);
static void tk_eff_mv5(PLW *wk);
s32 nwSetMenu_SelectHandleName(u8 *p);
s32 nwSetMenu_SelectHandleName(u8 *p) {
    u8 t;
    t = p[2];
    switch (t) {
    case 0:
        p[2] += 1;
        tk_bg_set();
        ((u8 *) tk_eff_set(1, 0x90, (s32 *) tk_eff_moji))[0x20] = 0;
        ((u8 **) tk_eff_set(1, 0x8F, (s32 *) tk_eff_mv3))[0x14 / 4] = p;
        ((u8 **) tk_eff_set(1, 0x3E, (s32 *) tk_eff_mv4))[0x14 / 4] = p;
        ((u8 **) tk_eff_set(1, 0xAB, (s32 *) tk_eff_mv4))[0x14 / 4] = p;
        ((u8 **) tk_eff_set(1, 0x1A, (s32 *) tk_eff_mv5))[0x14 / 4] = p;
        net_time_disp();
        break;
    case 1:
        tk_lever_ck(p + 8, 2, 2);
        if (tk_sw_on_ck(0x20) != 0) {
            p[2] += 1;
            p[0xC] = 1;
            *(s16 *) p = 0x10;
            Sound_Heart_SYSTEM(0, 0x92);
        }
        break;
    case 2:
        *(s16 *) p -= 1;
        if (*(s16 *) p < 0) {
            if (tmp_user_handle[p[8] * 0x12] == 0) {
                p[2] = 5;
                p[9] = 1;
                p[0xC] = 0;
                *(s16 *) p = 0;
            } else {
                p[2] += 1;
                p[0xC] = 2;
            }
        }
        break;
    case 3:
        if (p[0xC] == 3) {
            p[2] = t + 1;
            p[9] = 0;
        }
        break;
    case 4:
        tk_lever_ck(p + 9, 1, 1);
        if (tk_sw_on_ck(0x20) != 0) {
            p[2] += 1;
            p[0xC] = 4;
            *(s16 *) p = 0x10;
            Sound_Heart_SYSTEM(0, 0x92);
        } else if (tk_sw_on_ck(0x10) != 0) {
            p[2] = 1;
            p[0xC] = 0;
            Sound_Heart_SYSTEM(0, 0x93);
        }
        break;
    case 5:
        *(s16 *) p -= 1;
        if (*(s16 *) p < 0) {
            return p[9];
        }
        break;
    }
    return -1;
}

extern f32 cursor_pos__152[];
static void tk_eff_mv3(PLW *wk) {
    s8 temp_a2;
    PLW *temp_s0;

    temp_a2 = wk->routine_1;
    temp_s0 = wk->link;
    switch (temp_a2) {
    case 0:
        wk->routine_1 = temp_a2 + 1;
        wk->pos3d_x_bits = 0;
        netInit_Cursor(wk);
        /* fallthrough */
    case 1:
    case 2:
        wk->pos3d_y = cursor_pos__152[(u8) temp_s0->unk_008[0]];
        if ((u8) temp_s0->unk_008[4] == 1) {
            wk->routine_1 = 3;
            netInit_Cursor(wk);
        } else {
            tk_bright_sub(wk);
        }
        break;
    case 3:
        if ((u8) temp_s0->unk_008[4] == 1) {
            tk_kettei_sub(wk);
        } else {
            wk->routine_1 = temp_a2 + 1;
        }
        break;
    case 4:
        if ((u8) temp_s0->unk_008[4] != 0) {
            tk_bright_sub(wk);
        } else {
            wk->routine_1 = 0;
        }
        break;
    }
}

extern f32 ffcursor_pos__173[];
static void tk_eff_mv5(PLW *wk) {
    s8 temp_a1;
    PLW *temp_s0;

    temp_a1 = wk->routine_1;
    temp_s0 = wk->link;
    switch (temp_a1) {
    case 0:
        wk->routine_1 = temp_a1 + 1;
        wk->pos3d_x_bits = 0;
        wk->disp_on = 0;
        netInit_Cursor(wk);
        /* fallthrough */
    case 1:
        if ((u8) temp_s0->unk_008[4] == 3) {
            wk->routine_1 = 2;
            netInit_Cursor(wk);
            wk->disp_on = 1;
            wk->pos3d_x = ffcursor_pos__173[(u8) temp_s0->unk_008[1] * 2];
            wk->pos3d_y = ffcursor_pos__173[(u8) temp_s0->unk_008[1] * 2 + 1];
        }
        break;
    case 2:
        wk->pos3d_x = ffcursor_pos__173[(u8) temp_s0->unk_008[1] * 2];
        wk->pos3d_y = ffcursor_pos__173[(u8) temp_s0->unk_008[1] * 2 + 1];
        if ((u8) temp_s0->unk_008[4] == 4) {
            wk->routine_1 = 3;
            netInit_Cursor(wk);
        } else if ((u8) temp_s0->unk_008[4] == 0) {
            wk->routine_1 = 0;
        } else {
            tk_bright_sub(wk);
        }
        break;
    case 3:
        tk_kettei_sub(wk);
        break;
    }
}

static void tk_eff_mv4(void *arg0) {
    f32 temp_f0;
    s8 temp_a2;
    void *temp_a3;

    temp_a2 = M2C_FIELD(arg0, s8 *, 5);
    temp_a3 = M2C_FIELD(arg0, void **, 0x14);
    switch (temp_a2) {                              /* irregular */
    case 0:
        ((struct { s8 p[0x5]; s8 v; } *)arg0)->v = (s8) (temp_a2 + 1);
        ((struct { s8 p[0x2]; s8 v; } *)arg0)->v = 0;
        ((struct { s8 p[0x30]; s32 v; } *)arg0)->v = 0;
        M2C_FIELD(arg0, f32 *, 0x34) = -80.0f;
        /* fallthrough */
    case 1:
        if (M2C_FIELD(temp_a3, u8 *, 0xC) == 2) {
            ((struct { s8 p[0x5]; s8 v; } *)arg0)->v = (s8) (((struct { s8 p[0x5]; s8 v; } *)arg0)->v + 1);
            ((struct { s8 p[0x2]; s8 v; } *)arg0)->v = 1;
            break;
        }
        break;
    case 2:
        { f32 a = 6.0f;
        temp_f0 = M2C_FIELD(arg0, f32 *, 0x34) + a; }
        M2C_FIELD(arg0, f32 *, 0x34) = temp_f0;
        if (!(temp_f0 < 0.0f)) {
            ((struct { s8 p[0x5]; s8 v; } *)arg0)->v = (s8) (((struct { s8 p[0x5]; s8 v; } *)arg0)->v + 1);
            ((struct { s8 p[0x34]; f32 v; } *)arg0)->v = 0.0f;
            M2C_FIELD(temp_a3, u8 *, 0xC) = 3U;
            break;
        }
        break;
    case 3:
        if (M2C_FIELD(temp_a3, u8 *, 0xC) == 0) {
            ((struct { s8 p[0x5]; s8 v; } *)arg0)->v = 0;
        }
        break;
    }
}

static void tk_eff_mv6(PLW *wk);
extern u8 Net_mode_state;
extern u8 user_handle_suu;extern s8 dialog_signal;
extern char USER_HANDLE[18];
extern u8 lever_ck_tbl__211[4];
s32 nwSetMenu_InputHandleName(u8 *p);
s32 nwSetMenu_InputHandleName(u8 *p) {
    u8 t;
    u8 *q;
    PLW *wk;

    t = p[2];
    switch (t) {
    case 0:
        p[2] += 1;
        memset(inp_user_handle, 0, 0x12);
        strcpy(inp_user_handle, &tmp_user_handle[select_handle * 0x12]);
        tk_bg_set();
        wk = (PLW *) tk_eff_set(1, 0x91, (s32 *) tk_eff_moji);
        wk->unk_020 = 1;
        tk_eff_set(1, 0xB2, (s32 *) tk_eff_dummy);
        wk = (PLW *) tk_eff_set(1, 0x23, (s32 *) tk_eff_mv6);
        wk->unk_020 = 0;
        wk->link = (PLW *) p;
        wk = (PLW *) tk_eff_set(1, 0x1A, (s32 *) tk_eff_mv6);
        wk->unk_020 = 1;
        wk->link = (PLW *) p;
        if (Net_mode_state == 1 || user_handle_suu == 0) {
            wk = (PLW *) tk_eff_set(1, 0x1C, (s32 *) tk_eff_dummy);
            wk->disp_flags |= 0x10;
            wk->pos3d_x = -141.0f;
            wk->pos3d_y = -189.0f;
            wk->pos3d_z = 1.0f;
            wk->scale_x = 1.64f;
            wk->scale_y = 1.0f;
        }
        net_time_disp();
        break;
    case 1:
        tk_lever_ck_tou(p + 8, p + 9, 2, 2, lever_ck_tbl__211);
        if (Net_mode_state == 1 || user_handle_suu == 0) {
            p[8] = 1;
        }
        if (tk_sw_OK_ck() != 0) {
            Sound_Heart_SYSTEM(0, 0x92);
            t = p[9];
            if (t == 0) {
                p[2] += 1;
                p[0xC] = 1;
                *(s16 *) p = 0x10;
            } else if (p[8] == 0 && t != 0) {
                p[2] = 4;
                p[3] = 0;
            } else if (inp_user_handle[0] == 0) {
                p[2] = 5;
                p[3] = 0;
            } else {
                p[2] = 6;
                p[3] = 0;
            }
        } else if (tk_sw_CANCEL_ck() != 0 && Net_mode_state != 1 && user_handle_suu != 0) {
            Sound_Heart_SYSTEM(0, 0x93);
            return 0;
        }
        break;
    case 2:
        *(s16 *) p -= 1;
        if (*(s16 *) p < 0) {
            p[0xC] = 0;
            p[2] += 1;
            kb_input_init(0, 0, inp_user_handle, 0x10, 3);
            kb_input_sub();
        }
        break;
    case 3:
        if (kb_input_sub() != 0) {
            p[2] = 1;
            Sound_Heart_SYSTEM(0, 0x92);
            check_kinsoku((u16 *) inp_user_handle, 0x12);
        }
        break;
    case 4:
        t = p[3];
        switch (t) {
        case 0:
            p[3] = t + 1;
            p[0xC] = 1;
            *(s16 *) p = 0x10;
            break;
        case 1:
            *(s16 *) p -= 1;
            if (*(s16 *) p < 0) {
                return 0;
            }
            break;
        }
        break;
    case 5:
        t = p[3];
        switch (t) {
        case 0:
            p[3] = t + 1;
            p[0xC] = 1;
            *(s16 *) p = 0x10;
            break;
        case 1:
            *(s16 *) p -= 1;
            if (*(s16 *) p < 0) {
                p[3] += 1;
                p[0xC] = 2;
                *(s16 *) p = 0x98;
                tk_disp_dialog(0x12);
            }
            break;
        case 2:
            *(s16 *) p -= 1;
            if (*(s16 *) p < 0) {
                p[3] += 1;
                *(s16 *) p = 0xC;
                tk_erase_dialog(0x12);
            }
            break;
        case 3:
            *(s16 *) p -= 1;
            if (*(s16 *) p < 0) {
                p[2] = 1;
                p[3] = 0;
            }
            break;
        }
        break;
    case 6:
        switch (p[3]) {
        case 0:
            p[3] += 1;
            p[0xC] = 1;
            *(s16 *) p = 0x10;
            break;
        case 1:
            *(s16 *) p -= 1;
            if (*(s16 *) p < 0) {
                p[3] += 1;
                p[0xC] = 2;
                p[0xB] = 1;
                *(s16 *) p = 0x20;
                tk_disp_dialog2(0x13, p + 0xB);
            }
            break;
        case 2:
            *(s16 *) p -= 1;
            if (*(s16 *) p < 0) {
                p[3] += 1;
            }
            break;
        case 3:
            tk_lever_ck3(p + 0xB, 1, 2);
            if (tk_sw_OK_ck() != 0) {
                dialog_signal = 1;
                Sound_Heart_SYSTEM(0, 0x92);
                if (p[0xB] == 0) {
                    p[3] += 1;
                    *(s16 *) p = 0x10;
                } else {
                    p[3] = 6;
                    *(s16 *) p = 0x10;
                }
            } else if (tk_sw_CANCEL_ck() != 0) {
                p[3] = 6;
                *(s16 *) p = 0;
                Sound_Heart_SYSTEM(0, 0x93);
            }
            break;
        case 4:
            *(s16 *) p -= 1;
            if (*(s16 *) p < 0) {
                p[3] += 1;
                *(s16 *) p = 0xC;
                tk_erase_dialog(0x13);
            }
            break;
        case 5:
            *(s16 *) p -= 1;
            if (*(s16 *) p < 0) {
                strcpy(USER_HANDLE, inp_user_handle);
                return 1;
            }
            break;
        case 6:
            *(s16 *) p -= 1;
            if (*(s16 *) p < 0) {
                p[2] = 1;
                p[3] = 0;
                tk_erase_dialog(0x13);
            }
            break;
        }
        break;
    }
    return -1;
}

extern f32 ffcursor_pos[];
static void tk_eff_mv6(PLW *wk) {
    s8 temp_a1;
    PLW *temp_s0;

    temp_a1 = wk->routine_1;
    temp_s0 = wk->link;
    switch (temp_a1) {
    case 0:
        wk->routine_1 = temp_a1 + 1;
        netInit_Cursor(wk);
        /* fallthrough */
    case 1:
        wk->disp_on = 0;
        if (wk->unk_020 == 0) {
            if ((u8) temp_s0->unk_008[1] == 0) {
                wk->disp_on = 1;
            }
        } else {
            if ((u8) temp_s0->unk_008[1] != 0) {
                wk->disp_on = 1;
            }
            wk->pos3d_x = ffcursor_pos[(u8) temp_s0->unk_008[0] * 2];
            wk->pos3d_y = ffcursor_pos[(u8) temp_s0->unk_008[0] * 2 + 1];
        }
        if ((u8) temp_s0->unk_008[4] == 1) {
            wk->routine_1 = 2;
            netInit_Cursor(wk);
        } else {
            tk_bright_sub(wk);
        }
        break;
    case 2:
        if ((u8) temp_s0->unk_008[4] == 1) {
            tk_kettei_sub(wk);
        } else {
            wk->routine_1 = 0;
        }
        break;
    case 3:
        if ((u8) temp_s0->unk_008[4] != 0) {
            tk_bright_sub(wk);
        } else {
            wk->routine_1 = 0;
        }
        break;
    }
}

f32 flSin(f32);
static void tk_rank_mark(PLW *arg0);
static void tk_rank_mark(PLW *arg0) {
    switch (arg0->routine_0) {
    case 0:
        arg0->disp_on = 1;
        arg0->routine_0 = arg0->routine_0 + 1;
        arg0->disp_flags = arg0->disp_flags | 0x20;
        arg0->timer = 0;
        M2C_FIELD(arg0, s32 *, 0x60) = 0;
        arg0->pos3d_z = 5.0f;
        break;
    case 1:
        arg0->timer = arg0->timer + 1;
        arg0->alpha = flSin(3.1415927f * (360.0f * (f32)((arg0->timer << 14) / 10) / 65536.0f) / 180.0f);
        if (arg0->timer >= 10) {
            arg0->routine_0 = arg0->routine_0 + 1;
            arg0->timer = 0;
        }
        break;
    case 2:
        if (arg0->timer++ >= 30) {
            arg0->routine_0 = arg0->routine_0 + 1;
            arg0->timer = 20;
        }
        break;
    case 3:
        arg0->timer = arg0->timer - 1;
        if (arg0->timer < 0) {
            arg0->disp_on = 0;
            arg0->routine_0 = arg0->routine_0 + 1;
        }
        break;
    case 4:
        tk_eff_release(arg0);
        break;
    }
}

extern f32 rrank_pos[2];
extern f32 test_rank[];
static void tk_rank_mark2(PLW *wk);
static void tk_rank_mark2(PLW *wk) {
    s16 temp_v1;

    switch (wk->routine_0) {
    case 0:
        temp_v1 = wk->disp_prio - 1;
        wk->disp_prio = temp_v1;
        if (temp_v1 == 0) {
            wk->disp_on = 1;
            wk->routine_0 += 1;
            wk->disp_flags |= 0x30;
            wk->timer = 0;
            wk->pos3d_z = rrank_pos[1];
            wk->alpha = 1.0f;
            wk->scale_x = 50.0f;
            wk->scale_y = 50.0f;
            return;
        }
        break;
    case 1:
        wk->scale_x -= test_rank[2];
        wk->scale_y -= test_rank[2];
        if (wk->scale_x <= 1.0f) {
            wk->routine_0 += 1;
            wk->scale_x = 1.0f;
            wk->scale_y = 1.0f;
        }
        break;
    case 2:
        break;
    }
}

static void scale_z_move00_00329330(void *arg0);
static void scale_z_move00_00329330(void *arg0) {
    struct { s8 p[0x28]; s32 v; } *fa_arg0_28;
    struct { s8 p[0x78]; f32 v; } *fa_arg0_78;
    struct { s8 p[0x84]; f32 v; } *fa_arg0_84;
    struct { s8 p[0x5]; s8 v; } *fa_arg0_5;
    s8 temp_a1;

    fa_arg0_5 = (void *)arg0;
    fa_arg0_84 = (void *)arg0;
    fa_arg0_78 = (void *)arg0;
    fa_arg0_28 = (void *)arg0;
    temp_a1 = fa_arg0_5->v;
    switch (temp_a1) {                              /* irregular */
    case 0:
        fa_arg0_5->v = (s8) (temp_a1 + 1);
        fa_arg0_28->v = (s32) (fa_arg0_28->v | 8);
        fa_arg0_78->v = 3.0f;
        /* fallthrough */
    case 1:
        if (M2C_FIELD(arg0, s16 *, 0x1E) > 0x78) {
            fa_arg0_5->v = (s8) (fa_arg0_5->v + 1);
            return;
        }
        fa_arg0_84->v = (f32) (fa_arg0_84->v + fa_arg0_78->v);
    case 2:
        break;
    }
}

extern struct { f32 x; f32 y; } dm09_02_0000_scl_003B9B20[5];
extern s16 dm09_02_0000_tm_003B9B48[5];
static void tk_rankup_eff(PLW *wk);
static void tk_rankup_eff(PLW *wk) {
    s32 t;
    f32 n;

    wk->timer2 = wk->timer2 + 1;
    switch (wk->routine_0) {
    case 0:
        t = wk->disp_prio - 1;
        wk->disp_prio = t;
        if ((s16)t != 0) {
            break;
        }
        wk->routine_0 = wk->routine_0 + 1;
        wk->disp_on = 1;
        wk->step = 0;
        wk->routine_2 = 0;
        wk->routine_1 = 0;
        wk->unk_022 = 0;
        wk->disp_flags = 0x11;
        wk->scale_x = 2.5f;
        wk->scale_y = 2.5f;
        wk->pos3d_z = -9.0f;
        wk->timer = 0;
        wk->timer2 = 0;
        CpSnd_cm_sd_Req(0x69, 8);
    case 1:
        scale_z_move00_00329330(wk);
        if (wk->timer2 >= dm09_02_0000_tm_003B9B48[wk->unk_022]) {
            wk->unk_022 = wk->unk_022 + 1;
            if (wk->unk_022 >= 5) {
                wk->routine_0 = wk->routine_0 + 1;
                wk->timer = 0x78;
                break;
            }
            n = dm09_02_0000_scl_003B9B20[wk->unk_022].x - wk->scale_x;
            wk->unk_070 = n / (f32)(dm09_02_0000_tm_003B9B48[wk->unk_022] - wk->timer2);
            n = dm09_02_0000_scl_003B9B20[wk->unk_022].y - wk->scale_y;
            wk->unk_074 = n / (f32)(dm09_02_0000_tm_003B9B48[wk->unk_022] - wk->timer2);
        }
        wk->scale_x = wk->scale_x + wk->unk_070;
        wk->scale_y = wk->scale_y + wk->unk_074;
        break;
    case 2:
        wk->timer = wk->timer - 1;
        if (wk->timer < 0) {
            wk->routine_0 = wk->routine_0 + 1;
            wk->timer = 0x14;
            wk->disp_flags = wk->disp_flags | 0x20;
            wk->alpha = 1.0f;
        }
        wk->rot_z = wk->rot_z + wk->unk_078;
        wk->scale_x = wk->scale_x + wk->unk_070;
        wk->scale_y = wk->scale_y + wk->unk_074;
        break;
    case 3:
        wk->rot_z = wk->rot_z + wk->unk_078;
        wk->scale_x = wk->scale_x + wk->unk_070;
        wk->scale_y = wk->scale_y + wk->unk_074;
        wk->timer = wk->timer - 1;
        wk->alpha = flSin(3.1415927f * (360.0f * (f32)((wk->timer << 14) / 20) / 65536.0f) / 180.0f);
        if (wk->timer < 0) {
            tk_eff_release(wk);
        }
        break;
    }
}

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 sx;
    f32 sy;
    f32 sz;
} TkCube;
extern TkCube cube_tbl[];
static void dm09_00_move(PLW *wk);
static void dm09_00_move(PLW *wk) {
    PLW *o = wk->owner;

    switch (wk->routine_0) {
    case 0:
        wk->disp_prio = wk->disp_prio - 1;
        if (wk->disp_prio < 0) {
            wk->timer = wk->timer - 1;
            if (wk->timer < 0) {
                wk->routine_0 = wk->routine_0 + 1;
                wk->disp_on = 1;
                wk->alpha = 1.0f;
            }
        }
        break;
    case 1:
        wk->timer2 = wk->timer2 - 1;
        if (wk->timer2 < 0) {
            wk->routine_0 = wk->routine_0 + 1;
            break;
        }
        wk->pos3d_x = wk->pos3d_x - cube_tbl[wk->unk_020].x;
        wk->pos3d_y = wk->pos3d_y - cube_tbl[wk->unk_020].y;
        wk->pos3d_z = wk->pos3d_z - cube_tbl[wk->unk_020].z;
        wk->scale_x = wk->scale_x - cube_tbl[wk->unk_020].sx;
        wk->scale_y = wk->scale_y - cube_tbl[wk->unk_020].sy;
        wk->scale_z = wk->scale_z - cube_tbl[wk->unk_020].sz;
        break;
    case 2:
        if (o->routine_0 >= 3) {
            wk->timer = 0x14;
            wk->routine_0 = wk->routine_0 + 1;
        }
        break;
    case 3:
        wk->timer = wk->timer - 1;
        wk->alpha = flSin(3.1415927f * (360.0f * (f32)((wk->timer << 14) / 20) / 65536.0f) / 180.0f);
        if (wk->timer < 0) {
            tk_eff_release(wk);
        }
        break;
    }
}

extern u8 USER_RANK;
extern u8 Rank_Old;
static void dm09_00_move(PLW *wk);
static void tk_rankup_eff(PLW *wk);
extern s16 rank_set_tbl[20];
extern s16 rank_start_tbl[5];
void nwSetEff_RankUpDown(s32 arg0);
void nwSetEff_RankUpDown(s32 arg0) {
    typedef struct {
        f32 v[3];
    } F3;
    typedef struct {
        s16 x;
        s16 y;
        F3 a;
        F3 b;
    } RankCube;
    extern RankCube rank_cube_tbl[8];
    PLW *wk;
    PLW *up;
    s32 i;
    RankCube *c;

    wk = (PLW *)tk_eff_set(1, rank_set_tbl[Rank_Old], (s32 *)tk_rank_mark);
    wk->disp_prio = rank_start_tbl[0];
    wk->disp_on = 0;
    wk->unk_021 = 0;
    wk = (PLW *)tk_eff_set(1, rank_set_tbl[USER_RANK], (s32 *)tk_rank_mark2);
    wk->disp_prio = rank_start_tbl[1];
    wk->disp_on = 0;
    wk->unk_021 = 0;
    up = (PLW *)tk_eff_set(1, (s16)((u8)arg0 + 0x6A), (s32 *)tk_rankup_eff);
    up->disp_prio = rank_start_tbl[2];
    up->disp_on = 0;
    c = rank_cube_tbl;
    for (i = 0; i < 7; i++) {
        wk = (PLW *)tk_eff_set(1, 9, (s32 *)dm09_00_move);
        wk->disp_on = 0;
        wk->unk_023 = 0;
        wk->unk_022 = 0;
        wk->unk_020 = i;
        wk->disp_flags = 0x31;
        wk->owner = up;
        wk->timer = c->x;
        wk->timer2 = c->y;
        wk->disp_prio = rank_start_tbl[3];
        *(F3 *)&wk->pos3d_x = c->a;
        *(F3 *)&wk->scale_x = c->b;
        c++;
    }
    if (arg0 == 0) {
        wk = (PLW *)tk_eff_set(1, 0xBA, (s32 *)dm09_00_move);
    } else {
        wk = (PLW *)tk_eff_set(1, 0x2A, (s32 *)dm09_00_move);
    }
    wk->disp_on = 0;
    wk->unk_023 = 0;
    wk->unk_022 = 0;
    wk->unk_020 = i;
    wk->disp_flags = 0x31;
    wk->owner = up;
    wk->timer = rank_cube_tbl[7].x;
    wk->timer2 = rank_cube_tbl[7].y;
    wk->disp_prio = rank_start_tbl[3];
    *(F3 *)&wk->pos3d_x = rank_cube_tbl[7].a;
    *(F3 *)&wk->scale_x = rank_cube_tbl[7].b;
    net_time_disp();
}
