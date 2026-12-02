#include "common.h"
#include "plw.h"
#include "m2c.h"
extern u16 tk_dc_sw[];
s32 tk_sw_on_ck();
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
M2C_UNK sdStreamFadeInN();
void CpSnd_BGM_fade_in();

void *tk_eff_set(s32, s16, void *);
void tk_eff_dummy();
extern s8 bg_set_flag;
void tk_bg_set(void);
void tk_bg_set(void) {
    if (bg_set_flag == 0) {
        s32 *p;
        bg_set_flag = 1;
        net_item00_set();
        p = (s32 *) tk_eff_set(1, 0xA, (s32 *) tk_eff_dummy);
        M2C_FIELD(p, s32 *, 0x38) = 0xBF800000;
    }
}

extern u8 kbd[8];
s32 tk_sw_OK_ck(void);
s32 tk_sw_OK_ck(void) {
    if ((tk_dc_sw[2] & 0x20) || kbd[2] == 0x28) return 1;
    return 0;
}

s32 tk_sw_CANCEL_ck(void);
s32 tk_sw_CANCEL_ck(void) {
    if ((tk_dc_sw[2] & 0x10) || kbd[2] == 0x29) return 1;
    return 0;
}

s32 tk_sw_on_ck(s32 arg0) {
    return (tk_dc_sw[2] & arg0) != 0;
}

s32 tk_sw_new_ck();
s32 tk_sw_new_ck(s32 arg0) {
    return (*tk_dc_sw & arg0) != 0;
}

extern u8 kbd[8];
void *getPS2KbData();
void kbdExecServer(void);
void kbdExecServer(void) {
    void *temp_v0;

    kbd[1] = kbd[0];
    kbd[4] = kbd[3];
    kbd[3] = 0;
    kbd[0] = 0;
    kbd[2] = 0;
    temp_v0 = getPS2KbData();
    if (temp_v0 != 0) {
        kbd[3] = M2C_FIELD(temp_v0, u8 *, 0);
        kbd[0] = M2C_FIELD(temp_v0, u8 *, 2);
        if ((kbd[0] != 0)) {
            if ((kbd[0] != kbd[1])) {
                kbd[2] = kbd[0];
            }
        }
        kbd[5] = (s8) kbd[3] & ~(s8) kbd[4];
    }
}

M2C_UNK Work_chain_init(M2C_UNK);
s32 bg_set(M2C_UNK);
extern s8 bg_set_flag;
extern s8 dialog_act;
extern s8 kbd_act_flag;
s32 Dcon_Work_Init();
s32 Dcon_Work_Init(void) {
    dialog_act = 0;
    kbd_act_flag = 0;
    bg_set_flag = 0;
    Work_chain_init(3);
    Work_chain_init(5);
    return bg_set(0);
}

M2C_UNK sdStreamFadeOutN();
void CpSnd_BGM_fade_out();
void CpSnd_BGM_fade_out(void) {
    sdStreamFadeOutN();
}

void CpSnd_BGM_fade_out2();
void CpSnd_BGM_fade_out2(void) {
    sdStreamFadeOutN();
}

void CpSnd_BGM_fade_in(void) {
    sdStreamFadeInN();
}

void Sound_Heart_SYSTEM();
void Sound_Heart_SYSTEM(s32 arg0, s32 arg1) {
    CpSnd_na_vo_Req(arg1 & 0xFF, 8);
}

typedef struct {
    f32 x;
    f32 y;
} HcPos;
extern s8 HC_cursor;
extern s8 HC_input_signal;
extern u8 dcon_free_w[];
extern HcPos hc_pos_tbl[][3];
void tk_bright_sub(PLW *);
void netInit_Cursor(PLW *);
s32 tk_kettei_sub(PLW *);
void tk_ms_cursor(PLW *arg0);
void tk_ms_cursor(PLW *arg0) {
    if (((u8 *)dcon_free_w)[9] == 0) {
        arg0->disp_on = 0;
    } else {
        arg0->disp_on = 1;
    }
    switch (arg0->routine_0) {
    case 0:
        arg0->routine_0 = arg0->routine_0 + 1;
        arg0->disp_flags |= 0x10;
        *(s32 *)&arg0->scale_x = 0x3F8CCCCD;
        *(s32 *)&arg0->scale_y = 0x3F800000;
        *(s32 *)&arg0->scale_z = 0x3F800000;
        /* fallthrough */
    case 1:
        arg0->pos3d_x = hc_pos_tbl[arg0->unk_020][HC_cursor].x;
        arg0->pos3d_y = hc_pos_tbl[arg0->unk_020][HC_cursor].y;
        tk_bright_sub(arg0);
        if (HC_input_signal != 0) {
            arg0->routine_0 += 1;
            netInit_Cursor(arg0);
        }
        break;
    case 2:
        if (HC_input_signal == 0) {
            arg0->routine_0 = 1;
        } else {
            tk_kettei_sub(arg0);
        }
        break;
    }
}

extern char VS_USER_COMMENT[];
extern char VS_USER_HANDLE[];
extern f32 hc_pos[];
void nfDisp(f32, f32, f32, void *);
static void Disp_HerecomeString(void);
static void Disp_HerecomeString(void) {
    char buf[0x80];
    s32 i;
    s32 len;
    char *p;
    s32 n;

    n = strlen(VS_USER_HANDLE) & 0xFF;
    nfSetColor(0x11);
    nfDisp((f32)(0x140 - ((((n & 0xFF) * 0x18) / 2) / 2)), hc_pos[0], 1245.0f, VS_USER_HANDLE);
    nfSetColor(1);
    len = strlen(VS_USER_COMMENT);
    p = VS_USER_COMMENT;
    for (i = 0; i < 4; i++) {
        memset(buf, 0, 0x80);
        if (len <= 0) {
            break;
        }
        if (len < 0x18) {
            strncpy(buf, p, len);
        } else {
            strncpy(buf, p, 0x18);
        }
        len -= 0x18;
        nfDisp(hc_pos[1], hc_pos[2] + 26.0f * (f32)i, 1245.0f, buf);
        p += 0x18;
    }
}

f32 flCos(f32);
f32 flSin(f32);
extern s8 HC_input_ok;
extern s8 HC_ng_flag;
void tk_herecome_mv(PLW *arg0);
void tk_herecome_mv(PLW *arg0) {
    s8 st;
    f32 f;
    s16 t;
    u8 *dw = dcon_free_w;

    st = arg0->routine_0;
    switch (st) {
    case 0:
        arg0->routine_0 = st + 1;
        arg0->disp_flags |= 0x418;
        arg0->scale_x = arg0->scale_y = 0.02f;
        arg0->color_r = arg0->color_g = arg0->color_b = 0.0f;
        arg0->timer = 0x5C;
        CpSnd_cm_sd_Req(0x69, 8);
    case 1:
        arg0->timer--;
        arg0->scale_x = 1.0f - flSin(3.1415927f * (360.0f * (f32)(arg0->timer * 0x216) / 65536.0f) / 180.0f);
        arg0->scale_y = 1.0f - flSin(3.1415927f * (360.0f * (f32)(arg0->timer * 0x216) / 65536.0f) / 180.0f);
        f = 1.0f - flSin(3.1415927f * (360.0f * (f32)(arg0->timer * 0x216) / 65536.0f) / 180.0f);
        arg0->color_r = arg0->color_g = arg0->color_b = f;
        arg0->rot_z = (f32)(arg0->timer * 0x1800);
        if (arg0->timer != 0) {
            break;
        }
        arg0->routine_0++;
        arg0->disp_flags &= ~0x418;
        dw[9] = 1;
        ((PLW *)tk_eff_set(1, 0x1B, tk_ms_cursor))->unk_020 = 0;
        tk_eff_set(1, 0xA4, tk_eff_dummy);
        return;
    case 2:
        if (tk_sw_on_ck(0x20) != 0 && HC_input_ok != 0) {
            if (HC_cursor == 1) {
                arg0->routine_0++;
                arg0->step = 1;
            } else {
                arg0->routine_0++;
                arg0->step = 0;
                arg0->timer = 0x10;
            }
        } else if (HC_ng_flag != 0) {
            arg0->routine_0++;
            arg0->step = 0;
            arg0->timer = 0x10;
        }
        Disp_HerecomeString();
        break;
    case 3:
        Disp_HerecomeString();
        if (arg0->step != 0) {
            break;
        }
        t = arg0->timer - 1;
        arg0->timer = t;
        if (t != 0) {
            break;
        }
        arg0->routine_0++;
        arg0->disp_flags |= 0x10;
        arg0->scale_x = arg0->scale_y = arg0->scale_z = 1.0f;
        arg0->timer = 8;
    case 4:
        arg0->timer--;
        arg0->scale_x = 1.0f - flCos(3.1415927f * (360.0f * (f32)(arg0->timer << 11) / 65536.0f) / 180.0f);
        if (arg0->timer != 0) {
            break;
        }
        arg0->routine_0++;
    default:
        tk_eff_release(arg0);
        break;
    }
}

void tk_message_mv(PLW *arg0);
void tk_message_mv(PLW *arg0) {
    s8 st;
    PLW *w;
    f32 f;
    s16 t;
    u8 *dw = dcon_free_w;

    st = arg0->routine_0;
    switch (st) {
    case 0:
        arg0->routine_0 = st + 1;
        arg0->disp_flags |= 0x418;
        arg0->scale_x = arg0->scale_y = 0.02f;
        arg0->color_r = arg0->color_g = arg0->color_b = 0.0f;
        arg0->timer = 0x5C;
        CpSnd_cm_sd_Req(0x69, 8);
    case 1:
        arg0->timer--;
        arg0->scale_x = 1.0f - flSin(3.1415927f * (360.0f * (f32)(arg0->timer * 0x216) / 65536.0f) / 180.0f);
        arg0->scale_y = 1.0f - flSin(3.1415927f * (360.0f * (f32)(arg0->timer * 0x216) / 65536.0f) / 180.0f);
        f = 1.0f - flSin(3.1415927f * (360.0f * (f32)(arg0->timer * 0x216) / 65536.0f) / 180.0f);
        arg0->color_r = arg0->color_g = arg0->color_b = f;
        arg0->rot_z = (f32)(arg0->timer * 0x1800);
        if (arg0->timer != 0) {
            break;
        }
        arg0->routine_0++;
        arg0->disp_flags &= ~0x418;
        dw[9] = 1;
        w = tk_eff_set(1, 0x1B, tk_ms_cursor);
        w->unk_020 = 1;
        tk_eff_set(1, 0xAD, tk_eff_dummy);
        return;
    case 2:
        if (tk_sw_on_ck(0x20) != 0 && HC_input_ok != 0) {
            if (HC_cursor == 1) {
                arg0->routine_0++;
                arg0->step = 1;
            } else {
                arg0->routine_0++;
                arg0->step = 0;
                arg0->timer = 0x10;
            }
        } else if (HC_ng_flag != 0) {
            arg0->routine_0++;
            arg0->step = 0;
            arg0->timer = 0x10;
        }
        Disp_HerecomeString();
        break;
    case 3:
        Disp_HerecomeString();
        if (arg0->step != 0) {
            break;
        }
        t = arg0->timer - 1;
        arg0->timer = t;
        if (t != 0) {
            break;
        }
        arg0->routine_0++;
        arg0->disp_flags |= 0x10;
        arg0->scale_x = arg0->scale_y = arg0->scale_z = 1.0f;
        arg0->timer = 8;
    case 4:
        arg0->timer--;
        arg0->scale_x = 1.0f - flCos(3.1415927f * (360.0f * (f32)(arg0->timer << 11) / 65536.0f) / 180.0f);
        if (arg0->timer != 0) {
            break;
        }
        arg0->routine_0++;
    default:
        tk_eff_release(arg0);
        break;
    }
}

extern s8 HC_input_ok;
extern s8 HC_ng_flag;
extern s8 bgm_play_flag;
extern char manager_handle[];
extern char manager_message[];
static void tk_manager_mv(PLW *arg0);
static void tk_manager_mv(PLW *arg0) {
    char buf[0x80];
    s8 st;
    PLW *w;
    f32 f;
    s16 t;
    s32 i;
    s32 len;
    char *p;
    s32 n;
    char *p2;
    s32 len2;
    s32 i2;
    s32 n2;
    u8 *dw = dcon_free_w;

    st = arg0->routine_0;
    switch (st) {
    case 0:
        arg0->routine_0 = st + 1;
        arg0->disp_flags |= 0x418;
        arg0->scale_x = arg0->scale_y = 0.02f;
        arg0->color_r = arg0->color_g = arg0->color_b = 0.0f;
        arg0->timer = 0x5C;
        CpSnd_cm_sd_Req(0x69, 8);
    case 1:
        arg0->timer--;
        arg0->scale_x = 1.0f - flSin(3.1415927f * (360.0f * (f32)(arg0->timer * 0x216) / 65536.0f) / 180.0f);
        arg0->scale_y = 1.0f - flSin(3.1415927f * (360.0f * (f32)(arg0->timer * 0x216) / 65536.0f) / 180.0f);
        f = 1.0f - flSin(3.1415927f * (360.0f * (f32)(arg0->timer * 0x216) / 65536.0f) / 180.0f);
        arg0->color_r = arg0->color_g = arg0->color_b = f;
        arg0->rot_z = (f32)(arg0->timer * 0x1800);
        if (arg0->timer != 0) {
            break;
        }
        arg0->routine_0++;
        arg0->disp_flags &= ~0x418;
        dw[9] = 1;
        w = tk_eff_set(1, 0x1B, tk_ms_cursor);
        w->unk_020 = 2;
        tk_eff_set(1, 0x26, tk_eff_dummy);
        return;
    case 2:
        if (HC_input_signal != 0) {
            arg0->routine_0 = st + 1;
            arg0->step = 1;
            bgm_play_flag = 1;
        }
        n = strlen(manager_handle) & 0xFF;
        nfSetColor(0x10);
        nfDisp((f32)(0x140 - ((((n & 0xFF) * 0x18) / 2) / 2)), 97.0f, 1245.0f, manager_handle);
        nfSetColor(0x10);
        len = strlen(manager_message);
        p = manager_message;
        for (i = 0; i < 4; i++) {
            memset(buf, 0, 0x80);
            if (len <= 0) {
                break;
            }
            if (len < 0x18) {
                strncpy(buf, p, len);
            } else {
                strncpy(buf, p, 0x18);
            }
            len -= 0x18;
            nfDisp(hc_pos[1], 168.0f + 26.0f * (f32)i, 1245.0f, buf);
            p += 0x18;
        }
        break;
    case 3:
        n2 = strlen(manager_handle) & 0xFF;
        nfSetColor(0x10);
        { void nfDisp(f32, f32, f32, void *); f32 x = (f32)(0x140 - ((((n2 & 0xFF) * 0x18) / 2) / 2));
        nfDisp(x, 97.0f, 1245.0f, manager_handle); }
        nfSetColor(0x10);
        len2 = strlen(manager_message);
        p2 = manager_message;
        for (i2 = 0; i2 < 4; i2++) {
            memset(buf, 0, 0x80);
            if (len2 <= 0) {
                break;
            }
            if (len2 < 0x18) {
                strncpy(buf, p2, len2);
            } else {
                strncpy(buf, p2, 0x18);
            }
            len2 -= 0x18;
            nfDisp(hc_pos[1], 168.0f + 26.0f * (f32)i2, 1245.0f, buf);
            p2 += 0x18;
        }
        if (arg0->step != 0) {
            break;
        }
        t = arg0->timer - 1;
        arg0->timer = t;
        if (t != 0) {
            break;
        }
        arg0->routine_0++;
        arg0->disp_flags |= 0x10;
        arg0->scale_x = arg0->scale_y = arg0->scale_z = 1.0f;
        arg0->timer = 8;
    case 4:
        arg0->timer--;
        arg0->scale_x = 1.0f - flCos(3.1415927f * (360.0f * (f32)(arg0->timer << 11) / 65536.0f) / 180.0f);
        if (arg0->timer != 0) {
            break;
        }
        arg0->routine_0++;
    default:
        tk_eff_release(arg0);
        break;
    }
}

extern s8 TASK_ACT_FLAG;
extern u8 manager_message_flag;
extern s32 VS_SEARCH_FLAG;
extern s16 ROOM_EXIT_FLAG;
extern s8 dialog_flag;
void tk_herecome_mv(PLW *arg0);
static void tk_manager_mv(PLW *arg0);
void tk_message_mv(PLW *arg0);
s32 fight_appear(void);
s32 fight_appear(void) {
    s32 temp_v0;

    memset((s32) (void *)dcon_free_w, 0, 0x20);
    Dcon_Work_Init();
    tk_bg_set();
    net_time_disp();
    temp_v0 = screen_init();
    TASK_ACT_FLAG = 0;
    ROOM_EXIT_FLAG = 0;
    dialog_act = 0;
    kbd_act_flag = 0;
    dialog_flag = -1;
    if (manager_message_flag != 0) {
        return (s32)tk_eff_set(1, 0x25, (void *)tk_manager_mv);
    }
    switch (VS_SEARCH_FLAG) {
    case 1:
        return (s32)tk_eff_set(1, 0x14, (void *)tk_herecome_mv);
    case 2:
        return (s32)tk_eff_set(1, 0x40, (void *)tk_message_mv);
    default:
        return temp_v0;
    }
}

extern u8 dcon_free_w[];
u8 herecome_open(void);
u8 herecome_open(void) { return ((u8 *)dcon_free_w)[9]; }

extern s8 FONT_MOVE_END;
static void cm_1line_font(s32);
static void cm_1line_icon(PLW *w);
static void cm_1line_kabe(PLW *w);
void disp_1line_set();
void disp_1line_set(s32 arg0) {
    if (!(arg0 & 0xFF)) {
        FONT_MOVE_END = 0;
    }
    M2C_FIELD(tk_eff_set(1, 0, (void *)cm_1line_icon), s8 *, 2) = 0;
    M2C_FIELD(tk_eff_set(1, 0, (void *)cm_1line_kabe), s8 *, 2) = 0;
    M2C_FIELD(tk_eff_set(1, 0, (void *)cm_1line_font), s8 *, 2) = 0;
}

static void font_disp_type0(s32 a0, s32 a1, s32 a2);
static void font_disp_type1(s32 arg0, s32 arg1, s32 arg2);
extern s32 NET_PUB_PTR;
extern u8 PUB_CURRENT_NO;
extern u8 PUB_DATA_OK;

static void cm_1line_font(s32 a0) {
    u8 temp_a1;

    if (PUB_DATA_OK != 0) {
        temp_a1 = M2C_FIELD(((PUB_CURRENT_NO << 8) + NET_PUB_PTR), u8 *, 0x1601);
        switch (temp_a1) {                          /* irregular */
        case 0:
            font_disp_type0(a0, (s32) temp_a1, NET_PUB_PTR);
            return;
        case 1:
            font_disp_type1(a0, (s32) temp_a1, NET_PUB_PTR);
            break;
        }
    }
}

static void disp_font_1line(PLW *wk, s8 *s, u8 type);
static void disp_font_1line(PLW *wk, s8 *s, u8 type) {
    extern u8 cm_col_tbl[];
    s8 buf[4];
    f32 x;
    s32 n;
    s32 flag;
    u8 c;
    s32 t;
    s32 k;

    x = wk->pos3d_x;
    switch (type) {
    case 0:
        while (*s != 0) {
            nfSetColor(cm_col_tbl[(s8)*s - 1]);
            n = 0;
            buf[n++] = s[1];
            s += 2;
            flag = ((u8)buf[n - 1] >= 0x80 && (u8)buf[n - 1] < 0xA0) || ((u8)buf[n - 1] >= 0xE0 && (u8)buf[n - 1] < 0x100);
            if (flag) {
                buf[n++] = *s++;
            }
            t = wk->timer - n;
            if (t < 0) {
                return;
            }
            wk->timer = t;
            buf[n] = 0;
            nfDisp(x, wk->pos3d_y, 1244.0f, buf);
            x += (f32)(n * 12);
        }
        break;
    case 1:
        while (*s != 0 && *s != 1) {
            if ((k = *s++) >= 4) {
                nfSetColor(cm_col_tbl[k]);
                n = 0;
                buf[n++] = *s;
                s++;
                flag = ((u8)buf[n - 1] >= 0x80 && (u8)buf[n - 1] < 0xA0) || ((u8)buf[n - 1] >= 0xE0 && (u8)buf[n - 1] < 0x100);
                if (flag) {
                    buf[n++] = *s++;
                }
                buf[n] = 0;
                nfDisp(x, wk->pos3d_y, 1244.0f, buf);
                x += (f32)(n * 12);
            }
        }
        break;
    }
}

static void font_disp_type0(s32 a0, s32 a1, s32 a2) {
    s8 *s;
    PLW *wk;
    u8 c;
    s8 st;
    f32 f;
    s32 fptosi(f32);

    wk = (PLW *)a0;
    st = wk->routine_0;
    switch (st) {
    case 0:
        wk->routine_0 = st + 1;
        { u8 *p = (u8 *)NET_PUB_PTR; wk->unk_054 = -(f32)(u32)p[(PUB_CURRENT_NO << 8) + 0x1603]; }
        wk->unk_054 = -1.0f;
        wk->link = (PLW *)(NET_PUB_PTR + PUB_CURRENT_NO * 0x300 + 0x1000);
        wk->pos3d_x = 576.0f;
        wk->pos3d_y = 390.0f;
    case 1:
        s = (s8 *)wk->link;
        switch (*s) {
        case 0:
            wk->routine_0++;
            break;
        default:
        case 1:
        case 2:
        case 3:
            c = (u8)s[1];
            if ((c >= 0x80 && c <= 0x9F) || (c >= 0xE0 && c <= 0xFF)) {
                if (wk->pos3d_x <= 40.0f) {
                    s += 3;
                    wk->pos3d_x = 64.0f;
                }
                wk->link = (PLW *)s;
            } else {
                if (wk->pos3d_x <= 52.0f) {
                    s += 2;
                    wk->pos3d_x = 64.0f;
                }
                wk->link = (PLW *)s;
            }
            wk->pos3d_x += wk->unk_054;
            f = wk->pos3d_x;
            wk->timer = fptosi(2.0f + (576.0f - f) / 12.0f);
            disp_font_1line(wk, s, 0);
            break;
        }
        break;
    case 2:
        FONT_MOVE_END = 1;
        wk->routine_0++;
        break;
    case 3:
        if ((u8)FONT_MOVE_END == 0) {
            wk->routine_0 = 0;
        }
        if ((u8)FONT_MOVE_END == 0xFF) {
            tk_eff_release(wk);
        }
        break;
    }
}

static void font_disp_type1(s32 arg0, s32 arg1, s32 arg2) {
    PLW *w = (PLW *)arg0;
    s8 *p;
    u8 ch;
    s32 lead;
    s16 tm;
    s32 q;

    switch (w->routine_0) {
    case 0:
        M2C_FIELD(arg0, s32 *, 0x54) = 0;
        w->routine_0 = (s8) (w->routine_0 + 1);
        w->link = (PLW *) (NET_PUB_PTR + (PUB_CURRENT_NO * 0x300) + 0x1000);
        w->pos3d_x = 96.0f;
        w->pos3d_y = 390.0f;
        w->timer = (s16) ((u8 *)((PUB_CURRENT_NO << 8) + (q = NET_PUB_PTR)))[0x1603];
    case 1:
        p = (s8 *)w->link;
        tm = w->timer - 1;
        w->timer = tm;
        if (tm < 0) {
            while (*p != 0 && *p != 1) {
                p += 1;
                ch = *p;
                lead = (ch >= 0x80 && ch < 0xA0) || (ch >= 0xE0 && ch < 0x100);
                if (lead != 0) {
                    p += 1;
                }
                p += 1;
            }
            if (*p++ == 0) {
                w->routine_0 = (s8) (w->routine_0 + 1);
                break;
            }
            w->timer = (s16) ((u8 *)((PUB_CURRENT_NO << 8) + (q = NET_PUB_PTR)))[0x1603];
            w->link = (PLW *)p;
        }
        disp_font_1line((PLW *) arg0, p, 1);
        break;
    case 2:
        FONT_MOVE_END = 1;
        w->routine_0 = (s8) (w->routine_0 + 1);
        break;
    case 3:
        if ((u8) FONT_MOVE_END == 0) {
            w->routine_0 = 0;
        }
        if ((u8) FONT_MOVE_END == 0xFF) {
            tk_eff_release(arg0);
        }
        break;
    }
}

static s32 icon_disp_type1(void *arg0);
typedef struct { f32 x, y, z, u, v; s32 col; } IconSpr;
void cpSprPut(s32, void *);
static void cm_1line_icon(PLW *w) {
    IconSpr spr[2];
    f32 scale;
    f32 x;
    f32 y;
    s32 i;
    s32 r;
    s32 q;
    double ds;

    if (((u8 *)((PUB_CURRENT_NO << 2) + (q = NET_PUB_PTR)))[0x1800] == 0 || PUB_DATA_OK == 0) {
        return;
    }
    switch (w->routine_0) {
    case 0:
        w->routine_0 = w->routine_0 + 1;
        w->routine_1 = 0;
        break;
    case 1:
        if ((u8)FONT_MOVE_END == 0xFF) {
            tk_eff_release(w);
            return;
        }
        break;
    }
    r = icon_disp_type1(w);
    scale = 1.0f;
    ds = scale;
    x = 320.0 - (640.0 * ds) / 2.0;
    y = 240.0 - (480.0 * scale) / 2.0;
    spr[0].y = 386.0f + y;
    x = 32.0f + x;
    spr[1].y = 32.0f + spr[0].y;
    spr[0].z = spr[1].z = 1242.0f;
    spr[0].col = spr[1].col = -1;
    spr[0].u = 0.0f;
    spr[0].v = 0.0f;
    spr[1].u = 1.0f;
    spr[1].v = 1.0f;
    for (i = 0; i < 2; i++) {
        spr[0].x = x + 32.0f * i;
        spr[1].x = 32.0f + spr[0].x;
        cpSprPut(i + (r + (PUB_CURRENT_NO * 5 + 0x10)), spr);
    }
}

static s32 icon_disp_type1(void *arg0) {
    s16 temp_v0;
    s8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, s8 *, 5);
    switch (temp_v1) {
    case 0:
        ((struct { s8 p[0x1e]; s16 v; } *)arg0)->v = 0x3C;
        ((struct { s8 p[5]; s8 v; } *)arg0)->v =
            (s8) (((struct { s8 p[5]; s8 v; } *)arg0)->v + 1);
        ((struct { s8 p[0x20]; s8 v; } *)arg0)->v = 0;
        /* fallthrough */
    case 1:
        temp_v0 = M2C_FIELD(arg0, s16 *, 0x1E) - 1;
        M2C_FIELD(arg0, s16 *, 0x1E) = temp_v0;
        if ((s16) temp_v0 <= 0) {
            M2C_FIELD(arg0, s8 *, 0x20) = (s8) (M2C_FIELD(arg0, s8 *, 0x20) ^ 1);
            ((struct { s8 p[0x1e]; s16 v; } *)arg0)->v = 0x3C;
        }
        break;
    }
    return M2C_FIELD(arg0, s8 *, 0x20) * 2;
}

static void cm_1line_kabe(PLW *w) {
    IconSpr spr[2];
    f32 scale;
    f32 x;
    f32 y;
    s32 i;
    s32 q;
    double ds;

    if (((u8 *)((PUB_CURRENT_NO << 2) + (q = NET_PUB_PTR)))[0x1801] == 0 || PUB_DATA_OK == 0) {
        return;
    }
    switch (w->routine_0) {
    case 0:
        w->routine_0 = w->routine_0 + 1;
        break;
    case 1:
        if ((u8)FONT_MOVE_END == 0xFF) {
            tk_eff_release(w);
            return;
        }
        break;
    }
    scale = 1.0f;
    ds = scale;
    x = 320.0 - (640.0 * ds) / 2.0;
    y = 240.0 - (480.0 * scale) / 2.0;
    spr[0].y = 386.0f + y;
    x = 32.0f + x;
    spr[1].y = 32.0f + spr[0].y;
    spr[0].col = spr[1].col = -1;
    spr[0].u = 0.0f;
    spr[0].v = 0.0f;
    spr[1].u = 1.0f;
    spr[1].v = 1.0f;
    for (i = 0; i < 18; i++) {
        spr[0].x = x + 32.0f * i;
        spr[1].x = 32.0f + spr[0].x;
        if (i == 17 || (u32)i < 2) {
            spr[0].z = spr[1].z = 1243.0f;
        } else {
            spr[0].z = spr[1].z = 1245.0f;
        }
        cpSprPut(PUB_CURRENT_NO * 5 + 0x14, spr);
    }
}

extern s8 task_init_tbl__752[];
extern u8 task_sel_tbl__751[];
void tk_lever_ck4(void *, s32, s32, void *);
static void tk_mmenu_mv00(PLW *arg0);
static void tk_mmenu_mv00(PLW *arg0) {
    f32 temp_f0;
    f32 temp_f0_2;
    s16 temp_a0;
    s8 temp_v1;
    s8 temp_v1_2;

    temp_v1 = arg0->routine_0;
    switch (temp_v1) {
    case 0:
        arg0->routine_0 = (s8) (temp_v1 + 1);
        arg0->pos3d_x = 0;
        arg0->pos3d_y = -60.0f;
        arg0->pos3d_z_bits = 0x40400000;
        arg0->unk_058 = 6.0f;
        arg0->pl_slot = task_init_tbl__752[((s8) arg0->unk_020 >> 1)];
        break;
    case 1:
        temp_v1_2 = arg0->routine_1;
        switch (temp_v1_2) {
        case 0:
            arg0->pos3d_y += arg0->unk_058;
            temp_f0 = arg0->pos3d_y;
            if (!(temp_f0 < 0.0f)) {
                arg0->routine_1 = (s8) (arg0->routine_1 + 1);
                arg0->pos3d_y = 0.0f;
                break;
            }
            if ((tk_sw_on_ck(0x110) != 0) || (VS_SEARCH_FLAG != 0)) {
                arg0->routine_1 = 3;
                Sound_Heart_SYSTEM(0, 0x93);
            }
            break;
        case 1:
            tk_lever_ck4(&arg0->pl_slot, 2, 3, (u8 *)task_sel_tbl__751 + (((s8) arg0->unk_020 >> 1) * 3));
            if (tk_sw_on_ck(0x20) != 0) {
                arg0->routine_1 = (s8) (arg0->routine_1 + 1);
                arg0->timer = 0x10;
                ROOM_EXIT_FLAG = arg0->pl_slot + 1;
                Sound_Heart_SYSTEM(0, 0x92);
                break;
            }
            if ((tk_sw_on_ck(0x110) != 0) || (VS_SEARCH_FLAG != 0)) {
                arg0->routine_1 = 3;
                Sound_Heart_SYSTEM(0, 0x93);
            }
            break;
        case 2:
            temp_a0 = arg0->timer;
            arg0->timer = (s16) (temp_a0 - 1);
            if (temp_a0 != 0) {
                break;
            }
            arg0->routine_1 = (s8) (arg0->routine_1 + 1);
            /* fallthrough */
        case 3:
            arg0->pos3d_y -= arg0->unk_058;
            temp_f0_2 = arg0->pos3d_y;
            if (temp_f0_2 <= -60.0f) {
                arg0->routine_0 = (s8) (arg0->routine_0 + 1);
                arg0->routine_1 = (s8) (arg0->routine_1 + 1);
                arg0->pos3d_y = -60.0f;
                if (ROOM_EXIT_FLAG == 0) {
                    TASK_ACT_FLAG = 0;
                } else {
                    TASK_ACT_FLAG = 2;
                }
            }
            break;
        }
        break;
    case 2:
        tk_eff_release(arg0);
        break;
    }
}

static void tk_mmenu_mv02();
static void tk_mmenu_mv02(void *arg0) {
    void *temp_a1;

    temp_a1 = M2C_FIELD(arg0, void **, 0x14);
    M2C_FIELD(arg0, f32 *, 0x30) = (f32) M2C_FIELD(temp_a1, f32 *, 0x30);
    M2C_FIELD(arg0, f32 *, 0x34) = (f32) M2C_FIELD(temp_a1, f32 *, 0x34);
    M2C_FIELD(arg0, f32 *, 0x38) = (f32) (0.1f + M2C_FIELD(temp_a1, f32 *, 0x38));
    if (M2C_FIELD(temp_a1, s8 *, 4) >= 2) {
        tk_eff_release();
    }
}

extern f32 mmenu_cur_pos[];
static void tk_mmenu_mv01(PLW *arg0);
static void tk_mmenu_mv01(PLW *arg0) {
    f32 temp_f0;
    f32 temp_f0_2;
    PLW *temp_s0;
    s8 temp_a1;
    s8 temp_a0;

    temp_a1 = arg0->routine_0;
    temp_s0 = arg0->link;
    switch (temp_a1) {
    case 0:
        arg0->routine_0 = (s8) (temp_a1 + 1);
        if (arg0->unk_020 == 0) {
            arg0->pos3d_x = mmenu_cur_pos[temp_s0->pl_slot];
            arg0->pos3d_z_bits = 0x40433333;
        } else {
            arg0->pos3d_x = mmenu_cur_pos[arg0->pl_slot];
            arg0->pos3d_z_bits = 0x4049999A;
        }
        arg0->pos3d_x = mmenu_cur_pos[temp_s0->pl_slot];
        arg0->pos3d_y = -258.0f;
        arg0->unk_058 = 6.0f;
        netInit_Cursor(arg0);
        break;
    case 1:
        if (arg0->unk_020 == 0) {
            arg0->pos3d_x = mmenu_cur_pos[temp_s0->pl_slot];
        } else {
            arg0->pos3d_x = mmenu_cur_pos[arg0->pl_slot];
        }
        temp_a0 = arg0->routine_1;
        switch (temp_a0) {
        case 0:
            tk_bright_sub(arg0);
            arg0->pos3d_y += arg0->unk_058;
            temp_f0 = arg0->pos3d_y;
            if (!(temp_f0 < -198.0f)) {
                arg0->routine_1 = (s8) (arg0->routine_1 + 1);
                arg0->pos3d_y = -198.0f;
                break;
            }
            if (temp_s0->routine_1 >= 3) {
                arg0->routine_1 = 3;
            }
            break;
        case 1:
            tk_bright_sub(arg0);
            if (ROOM_EXIT_FLAG != 0) {
                arg0->routine_1 = (s8) (arg0->routine_1 + 1);
                netInit_Cursor(arg0);
                break;
            }
            if (temp_s0->routine_1 >= 3) {
                arg0->routine_1 = 3;
            }
            break;
        case 2:
            if (tk_kettei_sub(arg0) != 0) {
                if (arg0->unk_020 == 0) {
                    arg0->routine_0 = (s8) (arg0->routine_0 + 1);
                    break;
                }
                arg0->routine_1 = (s8) (arg0->routine_1 + 1);
        case 3:
                tk_bright_sub(arg0);
                arg0->pos3d_y -= arg0->unk_058;
                temp_f0_2 = arg0->pos3d_y;
                if (temp_f0_2 <= -258.0f) {
                    arg0->routine_0 = (s8) (arg0->routine_0 + 1);
                    arg0->pos3d_y = -258.0f;
                }
            }
            break;
        }
        break;
    case 2:
        tk_eff_release(arg0);
        break;
    }
}

extern u8 COM_R_No_1;
extern u8 mask_type_tbl[];
static void tk_mmenu_mv00(PLW *arg0);
static void tk_mmenu_mv01(PLW *arg0);
void tk_taskbar_disp(void);
void tk_taskbar_disp(void) {
    void *temp_v0;
    u8 temp_s1;
    s32 var_s1;
    void *temp_v0_2;
    void *temp_v0_3;

    TASK_ACT_FLAG = -1;
    ROOM_EXIT_FLAG = 0;
    Sound_Heart_SYSTEM(0, 0x92);
    temp_s1 = mask_type_tbl[COM_R_No_1];
    temp_v0 = (void *) (tk_eff_set(1, 0xB, tk_mmenu_mv00));
    M2C_FIELD(temp_v0, u8 *, 0x20) = temp_s1;
    M2C_FIELD(tk_eff_set(1, 0x9D, (s32 *) tk_mmenu_mv02), void **, 0x14) = temp_v0;
    temp_v0_2 = (void *) (tk_eff_set(1, 0x1B, tk_mmenu_mv01));
    M2C_FIELD(temp_v0_2, void **, 0x14) = temp_v0;
    M2C_FIELD(temp_v0_2, s8 *, 0x20) = 0;
    var_s1 = 0;
    do {
        if (temp_s1 & 0xFF & (4 >> var_s1)) {
            temp_v0_3 = (void *) (tk_eff_set(1, 0x1C, tk_mmenu_mv01));
            M2C_FIELD(temp_v0_3, void **, 0x14) = temp_v0;
            M2C_FIELD(temp_v0_3, s8 *, 0x20) = 1;
            M2C_FIELD(temp_v0_3, s8 *, 0x8C) = var_s1;
        }
        var_s1 += 1;
    } while (var_s1 < 3);
}

extern s8 dialog_flag;
static void tk_dialog_mv00(PLW *arg0);
void tk_disp_dialog(s8 arg0);
void tk_disp_dialog(s8 arg0) {
    dialog_flag = -1;
    dialog_act = 1;
    M2C_FIELD(tk_eff_set(1, 8, (void *)tk_dialog_mv00), s8 *, 0x8C) = arg0;
}

extern s8 dialog_signal;
static void tk_dialog_mv01(PLW *arg0);

void tk_disp_dialog2(u8 arg0, s32 arg1);
void tk_disp_dialog2(u8 arg0, s32 arg1) {
    void *temp_v0;
    void *temp_v0_2;
    s8 x;

    dialog_flag = -1;
    dialog_act = 1;
    dialog_signal = 0;
    temp_v0 = (void *) (tk_eff_set(1, 8, (void *)tk_dialog_mv00));
    M2C_FIELD(temp_v0, s8 *, 0x8C) = arg0;
    x = (s8)arg0;
    temp_v0_2 = (void *) (tk_eff_set(1, 0x24, (void *)tk_dialog_mv01));
    M2C_FIELD(temp_v0_2, s8 *, 0x8C) = x;
    M2C_FIELD(temp_v0_2, s8 *, 0x20) = 0;
    M2C_FIELD(temp_v0_2, s32 *, 0x14) = arg1;
}

static void tk_dialog_mv03(PLW *arg0);
void tk_disp_dialog_matching(void);
void tk_disp_dialog_matching(void) {
    void *wk;
    void *fn;
    dialog_flag = -1;
    dialog_act = 1;
    fn = tk_dialog_mv03;
    wk = tk_eff_set(1, 8, fn);
    M2C_FIELD(wk, s8 *, 0x8C) = 0x10;
}

void tk_erase_ID_dialog(u8 arg0, s32 arg1, s32 arg2);
void tk_erase_ID_dialog(u8 arg0, s32 arg1, s32 arg2) {
    void *temp_v0;
    void *temp_v0_2;
    s8 x;

    dialog_flag = -1;
    dialog_act = 1;
    dialog_signal = 0;
    temp_v0 = (void *) (tk_eff_set(1, 8, (void *)tk_dialog_mv00));
    M2C_FIELD(temp_v0, s8 *, 0x8C) = arg0;
    M2C_FIELD(temp_v0, s32 *, 0x14) = arg2;
    x = (s8)arg0;
    temp_v0_2 = (void *) (tk_eff_set(1, 0x24, (void *)tk_dialog_mv01));
    M2C_FIELD(temp_v0_2, s8 *, 0x8C) = x;
    M2C_FIELD(temp_v0_2, s8 *, 0x20) = 0;
    M2C_FIELD(temp_v0_2, s32 *, 0x14) = arg1;
}

static void tk_dialog_mv02(PLW *arg0);
void nwSetEff_FreeDialog(s8 arg0, s32 arg1);
void nwSetEff_FreeDialog(s8 arg0, s32 arg1) {
    void *temp_v0;

    dialog_flag = -1;
    dialog_act = 1;
    temp_v0 = (void *) (tk_eff_set(1, 8, (void *)tk_dialog_mv02));
    M2C_FIELD(temp_v0, s8 *, 0x8C) = arg0;
    M2C_FIELD(temp_v0, s32 *, 0x14) = arg1;
}

void nwSetEff_FreeDialog2(u8 arg0, s32 arg1, s32 arg2);
void nwSetEff_FreeDialog2(u8 arg0, s32 arg1, s32 arg2) {
    void *temp_v0;
    void *temp_v0_2;
    s8 x;

    dialog_flag = -1;
    dialog_act = 1;
    dialog_signal = 0;
    temp_v0 = (void *) (tk_eff_set(1, 8, (void *)tk_dialog_mv02));
    M2C_FIELD(temp_v0, s8 *, 0x8C) = arg0;
    M2C_FIELD(temp_v0, s32 *, 0x14) = arg1;
    x = (s8)arg0;
    temp_v0_2 = (void *) (tk_eff_set(1, 0x24, (void *)tk_dialog_mv01));
    M2C_FIELD(temp_v0_2, s8 *, 0x8C) = x;
    M2C_FIELD(temp_v0_2, s8 *, 0x20) = 1;
    M2C_FIELD(temp_v0_2, s32 *, 0x14) = arg2;
}

void *tk_eff_set2(M2C_UNK, M2C_UNK *);
static void tk_dialog_mv04(void *arg0);
static void nwSetEff_ConnectChar(u8 arg0);
static void nwSetEff_ConnectChar(u8 arg0) {
    void *var_v0;

    if (arg0 == 0x18) {
        var_v0 = tk_eff_set2(2, (void *)tk_dialog_mv04);
        M2C_FIELD(var_v0, s8 *, 0x20) = 0;
    } else {
        var_v0 = tk_eff_set2(4, (void *)tk_dialog_mv04);
        M2C_FIELD(var_v0, s8 *, 0x20) = 1;
    }
    M2C_FIELD(var_v0, s8 *, 0x8C) = arg0;
    M2C_FIELD(var_v0, s8 *, 2) = 0;
}

extern s8 dialog_flag;
void tk_erase_dialog(s8 arg0);
void tk_erase_dialog(s8 arg0) {
    dialog_flag = arg0;
}

void nwDispStr_Html(f32, f32, f32, void *);
void nfSetScale(f32, f32);
typedef struct {
    u16 col;
    u8 pad2[2];
    f32 x;
    f32 y;
    void *str;
    u16 end;
    u8 pad12[2];
} DlgLine;
extern DlgLine *dialog_table[];
extern s16 nfc_blink;
void han2zen(u8 *src, u8 *dst);
extern u8 USER_ID[8];
extern u8 SEARCH_ID[8];
extern u8 VS_USER_ID[8];
extern u8 Site_info[];
extern u8 TOURNAMENT_TITLE[];
extern u8 WinnersInfo[];
extern u8 BlockInfo[][8][0x20];
extern char *memory_card_str__896[2];
extern u8 memory_card_port;
s32 sprintf(char *, const char *, ...);
extern char anon_1068[];
extern char anon_1069[];
extern char anon_1070[];
extern char anon_1071[];
extern char anon_1072[];
extern char anon_1073[];
extern char anon_82_003DB6F8[];
extern char anon_83_003DB700[];
static void tk_dialog_mv00(PLW *arg0) {
    u8 buf[0x50];
    u8 buf2[0x30];
    s8 st;
    s8 st2;
    DlgLine *p;
    u8 *b;
    s32 n;
    s32 m;
    f32 z;
    f32 fy;

    st = arg0->routine_0;
    switch (st) {
    case 0:
        arg0->routine_0 = st + 1;
        arg0->pos3d_z = 2.5f;
        arg0->disp_flags |= 0x10;
        arg0->scale_y = 0.02f;
        arg0->scale_x = 0.02f;
        arg0->scale_z = 1.0f;
        arg0->timer = 0x10;
    case 1:
        arg0->timer--;
        arg0->scale_x = flCos(3.1415927f * (360.0f * (f32)(arg0->timer << 10) / 65536.0f) / 180.0f);
        if (arg0->timer != 0) {
            break;
        }
        arg0->routine_0++;
        arg0->timer = 0x10;
    case 2:
        arg0->timer--;
        arg0->scale_y = flCos(3.1415927f * (360.0f * (f32)(arg0->timer << 10) / 65536.0f) / 180.0f);
        if (arg0->timer != 0) {
            break;
        }
        arg0->routine_0++;
        arg0->disp_flags &= ~0x10;
        nfc_blink = 0x3F;
        dialog_act = 2;
        if (arg0->pl_slot == 0x18 || arg0->pl_slot == 0x51) {
            nwSetEff_ConnectChar(arg0->pl_slot);
        }
    case 3:
        if (dialog_flag == arg0->pl_slot) {
            arg0->routine_0 = 4;
            arg0->routine_1 = 0;
        }
        nfSetScale(1.0f, 1.0f);
        p = dialog_table[(u8)arg0->pl_slot];
        if (arg0->pl_slot != 0x18 && arg0->pl_slot != 0x51) {
            while (p->end == 0) {
                nfSetColor(p->col);
                nfDisp(p->x, p->y, 2.0f, p->str);
                p++;
            }
            nfSetColor(p->col);
            nfDisp(p->x, p->y, 2.0f, p->str);
        }
        z = 2.0f;
        fy = 156.0f;
        switch ((u8)arg0->pl_slot) {
        case 0x17:
            han2zen((u8 *)USER_ID, buf);
            nfSetColor(p[1].col);
            nfDisp(p[1].x, p[1].y, 2.0f, buf);
            break;
        case 0x1A:
        case 0x59:
        case 0x43:
        case 0x5B:
            han2zen(SEARCH_ID, buf);
            nfSetColor(4);
            { f32 bx = 248.0f; f32 by = fy; nfDisp(bx, by, 2.0f, buf); }
            break;
        case 0x3C: {
            u8 *q = (u8 *)arg0->link;
            han2zen(q, buf);
            nfSetColor(p[1].col);
            nfDisp(72.0f + p[1].x, p[1].y, z, buf);
            n = strlen(q + 8) & 0xFF;
            nfSetColor(4);
            m = n & 0xFF;
            n = m;
            m = ((m * 0x18) / 2) / 2;
            nfDisp((f32)(0x128 - m), 180.0f, z, q + 8);
            nfSetColor(0);
            nfDisp((f32)(0x140 - m + (n / 2 - 1) * 0x18), 180.0f, z, anon_1068);
            break;
        }
        case 0x20:
        case 0x16:
            han2zen(VS_USER_ID, buf);
            nfSetColor(p[1].col);
            nfDisp(72.0f + p[1].x, p[1].y, 2.0f, buf);
            n = strlen(VS_USER_HANDLE) & 0xFF;
            nfSetColor(4);
            m = (((n & 0xFF) * 0x18) / 2) / 2;
            nfDisp((f32)(0x128 - m), 180.0f, z, VS_USER_HANDLE);
            nfSetColor(0);
            nfDisp((f32)(0x140 - m + ((n & 0xFF) / 2 - 1) * 0x18), 180.0f, z, anon_1068);
            break;
        case 0x15:
            han2zen(VS_USER_ID, buf);
            nfSetColor(p[1].col);
            nfDisp(72.0f + p[1].x, p[1].y, z, buf);
            n = strlen(VS_USER_HANDLE) & 0xFF;
            nfSetColor(4);
            m = (((n & 0xFF) * 0x18) / 2) / 2;
            nfDisp((f32)(0x128 - m), 72.0f + p[1].y, z, VS_USER_HANDLE);
            nfSetColor(0);
            nfDisp((f32)(0x140 - m + ((n & 0xFF) / 2 - 1) * 0x18), 72.0f + p[1].y, z, anon_1068);
            break;
        case 0x5D:
        case 0x60:
            han2zen((u8 *)VS_USER_ID, buf);
            nfSetColor(p[1].col);
            { f32 bx = 72.0f + p[1].x; nfDisp(bx, p[1].y, 2.0f, buf); }
            n = strlen(VS_USER_HANDLE) & 0xFF;
            nfSetColor(4);
            m = (((n & 0xFF) * 0x18) / 2) / 2;
            nfDisp((f32)(0x128 - m), 48.0f + p[1].y, 2.0f, VS_USER_HANDLE);
            nfSetColor(0);
            nfDisp((f32)(0x140 - m + ((n & 0xFF) / 2 - 1) * 0x18), 48.0f + p[1].y, 2.0f, anon_1068);
            break;
        case 0x5E:
        case 0x61:
            han2zen(VS_USER_ID, buf);
            nfSetColor(p[1].col);
            nfDisp(72.0f + p[1].x, p[1].y, z, buf);
            n = strlen(VS_USER_HANDLE) & 0xFF;
            nfSetColor(4);
            m = (((n & 0xFF) * 0x18) / 2) / 2;
            nfDisp((f32)(0x128 - m), 72.0f + p[1].y, z, VS_USER_HANDLE);
            nfSetColor(0);
            nfDisp((f32)(0x140 - m + ((n & 0xFF) / 2 - 1) * 0x18), 72.0f + p[1].y, z, anon_1068);
            break;
        case 0x46:
            nfSetColor(4);
            switch (((u8 *)arg0->unk_0A8)[0]) {
            case 0:
                nfDisp(416.0f, 204.0f, 2.0f, anon_1069);
                break;
            default:
                { f32 bx = 416.0f; nfDisp(bx, 204.0f, 2.0f, anon_82_003DB6F8); }
                break;
            }
            switch (((u8 *)arg0->unk_0A8)[1]) {
            case 0:
                nfDisp(416.0f, 228.0f, 2.0f, anon_82_003DB6F8);
                break;
            default:
                nfDisp(416.0f, 228.0f, z, anon_83_003DB700);
                break;
            }
            break;
        case 0x2C:
        case 0x80:
            p++;
            nfSetColor(p->col);
            nfDisp(240.0f + p->x, p->y, 2.0f, memory_card_str__896[memory_card_port]);
        case 0x31:
        case 0x32:
        case 0x2D:
        case 0x23:
        case 0x74:
        case 0x75:
        case 0x78:
        case 0x79:
            nfSetColor(p[1].col);
            nfDisp(240.0f + p[1].x, p[1].y, z, memory_card_str__896[memory_card_port]);
            break;
        case 0x1C:
            nfc_blink--;
            if (nfc_blink & 2) {
                nfSetColor(2);
            } else {
                nfSetColor(4);
            }
            { f32 bx = 140.0f; f32 by = 94.0f; nfDisp(bx, by, 2.0f, anon_1070); }
            nwDispStr_Html(152.0f, 138.0f, z, TOURNAMENT_TITLE);
            nfSetScale(1.0f, 1.0f);
            nfSetColor(0x19);
            nfDisp(300.8f, 178.0f, z, anon_1071);
            nfSetScale(0.8f, 0.8f);
            nfSetColor(3);
            nfDisp(291.2f, 310.0f, z, anon_1072);
            nfSetColor(0);
            if (WinnersInfo[1] != 0 && WinnersInfo[2] != 0) {
                b = BlockInfo[WinnersInfo[1] - 1][WinnersInfo[2] - 1];
                nfSetScale(2.0f, 2.0f);
                strcpy(buf, b + 0xE);
                nfDisp(320.0f - 48.0f * (f32)(u32)strlen(buf) / 2.0f / 2.0f, 208.0f, 2.0f, buf);
                nfSetScale(1.5f, 1.5f);
                memcpy(buf, b + 6, 6);
                buf[6] = 0;
                han2zen(buf, buf2);
                sprintf((char *)buf, anon_1073, (char *)buf2);
                nfDisp(176.0f, 258.0f, 2.0f, buf);
            }
            if (WinnersInfo[0x21] != 0 && WinnersInfo[0x22] != 0) {
                b = BlockInfo[WinnersInfo[0x21] - 1][WinnersInfo[0x22] - 1];
                nfSetScale(1.2f, 1.2f);
                strcpy(buf, b + 0xE);
                nfDisp(320.0f - 28.800001f * (f32)(u32)strlen(buf) / 2.0f / 2.0f, 335.0f, z, buf);
                nfSetScale(0.8f, 0.8f);
                memcpy(buf, b + 6, 6);
                buf[6] = 0;
                han2zen(buf, buf2);
                sprintf((char *)buf, anon_1073, (char *)buf2);
                { f32 by = 365.0f; nfDisp(243.2f, by, 2.0f, buf); }
            }
            nfSetScale(1.0f, 1.0f);
            break;
        case 0x73:
            han2zen(SEARCH_ID, buf);
            nfSetColor(4);
            nfDisp(236.0f, fy, 2.0f, buf);
            n = strlen(Site_info + 7) & 0xFF;
            nfSetColor(4);
            nfDisp((f32)(0x140 - ((((n & 0xFF) * 0x18) / 2) / 2)), 252.0f, z, Site_info + 7);
            break;
        case 0x51:
            if (nfc_blink-- == 0) {
                nfc_blink = 0x3F;
            }
            if (nfc_blink & 0x20) {
                while (p->end == 0) {
                    nfSetColor(p->col);
                    nfDisp(p->x, p->y, 2.0f, p->str);
                    p++;
                }
                nfSetColor(p->col);
                nfDisp(p->x, p->y, z, p->str);
            }
            break;
        case 0x18:
            if (nfc_blink-- == 0) {
                nfc_blink = 0x3F;
            }
            if (nfc_blink & 0x20) {
                while (p->end == 0) {
                    nfSetColor(p->col);
                    nfDisp(p->x, p->y, z, p->str);
                    p++;
                }
                nfSetColor(p->col);
                nfDisp(p->x, p->y, z, p->str);
                p++;
            } else {
                p += 2;
            }
            while (p->end == 0) {
                nfSetColor(p->col);
                nfDisp(p->x, p->y, 2.0f, p->str);
                p++;
            }
            nfSetColor(p->col);
            nfDisp(p->x, p->y, z, p->str);
            break;
        }
        break;
    case 4:
        st2 = arg0->routine_1;
        switch (st2) {
        case 0:
            arg0->routine_1 = st2 + 1;
            arg0->disp_flags |= 0x10;
            arg0->scale_y = 1.0f;
            arg0->scale_x = 1.0f;
            arg0->timer = 0xC;
        case 1:
            arg0->timer--;
            arg0->scale_x = 1.0f + 0.7f * flCos(3.1415927f * (360.0f * (f32)(arg0->timer * 0x555) / 65536.0f) / 180.0f);
            arg0->scale_y = 1.0f - flCos(3.1415927f * (360.0f * (f32)(arg0->timer * 0x555) / 65536.0f) / 180.0f);
            if (arg0->timer == 0) {
                arg0->disp_on = 0;
                arg0->routine_1++;
                if (dialog_flag != -1) {
                    dialog_act = 0;
                }
                tk_eff_release(arg0);
            }
            break;
        }
        break;
    }
}

extern s16 nfc_blink;
static void tk_dialog_mv02(PLW *arg0) {
    s8 st;
    s8 st2;

    st = arg0->routine_0;
    switch (st) {
    case 0:
        arg0->routine_0 = st + 1;
        arg0->pos3d_z = 2.5f;
        arg0->disp_flags |= 0x10;
        arg0->scale_y = 0.02f;
        arg0->scale_x = 0.02f;
        arg0->scale_z = 1.0f;
        arg0->timer = 0x10;
    case 1:
        arg0->timer--;
        arg0->scale_x = flCos(3.1415927f * (360.0f * (f32)(arg0->timer << 10) / 65536.0f) / 180.0f);
        if (arg0->timer != 0) {
            break;
        }
        arg0->routine_0++;
        arg0->timer = 0x10;
    case 2:
        arg0->timer--;
        arg0->scale_y = flCos(3.1415927f * (360.0f * (f32)(arg0->timer << 10) / 65536.0f) / 180.0f);
        if (arg0->timer != 0) {
            break;
        }
        arg0->routine_0++;
        arg0->disp_flags &= ~0x10;
        nfc_blink = 0x3F;
        dialog_act = 2;
    case 3:
        if (dialog_flag == arg0->pl_slot) {
            arg0->routine_0 = 4;
            arg0->routine_1 = 0;
        }
        if (arg0->link != 0) {
            nwDispStr_Html(104.0f, 84.0f, 2.0f, arg0->link);
        }
        break;
    case 4:
        st2 = arg0->routine_1;
        switch (st2) {
        case 0:
            arg0->routine_1 = st2 + 1;
            arg0->disp_flags |= 0x10;
            arg0->scale_y = 1.0f;
            arg0->scale_x = 1.0f;
            arg0->timer = 0xC;
        case 1:
            arg0->timer--;
            arg0->scale_x = 1.0f + 0.7f * flCos(3.1415927f * (360.0f * (f32)(arg0->timer * 0x555) / 65536.0f) / 180.0f);
            arg0->scale_y = 1.0f - flCos(3.1415927f * (360.0f * (f32)(arg0->timer * 0x555) / 65536.0f) / 180.0f);
            if (arg0->timer == 0) {
                arg0->disp_on = 0;
                arg0->routine_1++;
                if (dialog_flag != -1) {
                    dialog_act = 0;
                }
                tk_eff_release(arg0);
            }
            break;
        }
        break;
    }
}

extern f32 dialog_pos_tbl[1];
extern f32 new_dialog_pos_tbl[];
static void tk_dialog_mv01(PLW *arg0) {
    s16 temp_v1;
    s8 temp_a1;
    u8 *temp_a2;

    temp_a1 = arg0->routine_0;
    temp_a2 = (u8 *) arg0->link;
    switch (temp_a1) {                              /* irregular */
    case 0:
        arg0->routine_0 = temp_a1 + 1;
        arg0->disp_on = 0;
        arg0->disp_flags |= 0x410;
        arg0->color_b = 0.2f;
        arg0->color_g = 0.2f;
        arg0->color_r = 0.2f;
        arg0->pos3d_x = 0.0f;
        if (arg0->unk_020 == 0) {
            arg0->pos3d_y = dialog_pos_tbl[*temp_a2];
            arg0->scale_x = 1.0f;
            arg0->scale_y = 0.7f;
            arg0->scale_z = 1.0f;
        } else {
            arg0->pos3d_y = new_dialog_pos_tbl[*temp_a2];
            arg0->scale_x = 1.0f;
            arg0->scale_y = 0.55f;
            arg0->scale_z = 1.0f;
        }
        arg0->pos3d_z = 2.6f;
        arg0->timer = 0x20;
        netInit_Cursor(arg0);
        return;
    case 1:
        temp_v1 = arg0->timer - 1;
        arg0->timer = temp_v1;
        if ((s16) temp_v1 == 0) {
            arg0->routine_0 += 1;
            arg0->disp_on = 1;
            return;
        }
        return;
    case 2:
        if (arg0->unk_020 == 0) {
            arg0->pos3d_y = dialog_pos_tbl[*temp_a2];
        } else {
            arg0->pos3d_y = new_dialog_pos_tbl[*temp_a2];
        }
        tk_bright_sub(arg0);
        if ((u8) dialog_signal != 0) {
            arg0->routine_0 += 1;
            netInit_Cursor(arg0);
        }
        if (dialog_flag == arg0->pl_slot) {
            tk_eff_release(arg0);
            return;
        }
        break;
    default:
    case 3:
        tk_kettei_sub(arg0);
        if (dialog_flag == arg0->pl_slot) {
            tk_eff_release(arg0);
        }
        break;
    }
}

extern DlgLine *dialog_table[];
extern f32 test_size[3];
static void tk_dialog_mv03(PLW *arg0) {
    s8 st;
    s8 st2;
    DlgLine *p;

    st = arg0->routine_0;
    switch (st) {
    case 0:
        arg0->routine_0 = st + 1;
        arg0->disp_flags |= 0x10;
        arg0->pos3d_x = 0.0f;
        arg0->pos3d_y = (360.0f - test_size[0]) / 2.0f;
        arg0->pos3d_y += -test_size[1] - test_size[2];
        arg0->pos3d_z = 2.0f;
        arg0->scale_x = 0.02f;
        arg0->scale_y = 0.02f;
        arg0->scale_z = 1.0f;
        arg0->timer = 0x10;
    case 1:
        arg0->timer--;
        arg0->scale_x = flCos(3.1415927f * (360.0f * (f32)(arg0->timer << 10) / 65536.0f) / 180.0f);
        if (arg0->timer != 0) {
            break;
        }
        arg0->routine_0++;
        arg0->timer = 0x10;
    case 2:
        arg0->scale_y += 0.04083333f;
        if (arg0->scale_y <= 0.40833333f) {
            break;
        }
        arg0->routine_0++;
        arg0->scale_y = 0.40833333f;
        nfc_blink = 0x3F;
    case 3:
        if (dialog_flag == arg0->pl_slot) {
            arg0->routine_0 = 4;
            arg0->routine_1 = 0;
        }
        nfSetScale(1.0f, 1.0f);
        p = dialog_table[(u8)arg0->pl_slot];
        if (nfc_blink-- == 0) {
            nfc_blink = 0x3F;
        }
        if (nfc_blink & 0x20) {
            while (p->end == 0) {
                nfSetColor(p->col);
                nfDisp(p->x, p->y - 6.0f, 2.0f, p->str);
                p++;
            }
            nfSetColor(p->col);
            nfDisp(p->x, p->y - 6.0f, 2.0f, p->str);
        }
        break;
    case 4:
        st2 = arg0->routine_1;
        switch (st2) {
        case 0:
            arg0->routine_1 = st2 + 1;
            arg0->disp_flags &= ~0x20;
            arg0->disp_flags |= 0x10;
            arg0->scale_y = 1.0f;
            arg0->scale_x = 1.0f;
            arg0->timer = 0xC;
        case 1:
            arg0->timer--;
            arg0->scale_x = 1.0f + 0.7f * flCos(3.1415927f * (360.0f * (f32)(arg0->timer * 0x555) / 65536.0f) / 180.0f);
            arg0->scale_y = 1.0f - flCos(3.1415927f * (360.0f * (f32)(arg0->timer * 0x555) / 65536.0f) / 180.0f);
            if (arg0->timer == 0) {
                arg0->disp_on = 0;
                arg0->routine_1++;
                if (dialog_flag != -1) {
                    dialog_act = 0;
                }
                tk_eff_release(arg0);
            }
            break;
        }
        break;
    }
}

typedef struct {
    u8 pad0[2];
    s8 unk_02;
    u8 pad3[1];
    s8 unk_04;
    u8 pad5[0x17];
    s16 unk_1C;
    s16 unk_1E;
    s8 unk_20;
    u8 pad21[0xF];
    s32 unk_30;
    s32 unk_34;
    s32 unk_38;
    u8 pad3C[0x50];
    s8 unk_8C;
} DialogWk;
void tk_eff_change2(s32, s32);
extern s16 char_tbl__1215[][2];
static void tk_dialog_mv04(void *arg0) {
    DialogWk *wk = (DialogWk *)arg0;

    switch (wk->unk_04) {
    case 0:
        wk->unk_04 += 1;
        wk->unk_02 = 1;
        wk->unk_30 = 0;
        wk->unk_34 = 0;
        wk->unk_38 = 0x40400000;
        wk->unk_1C = 0x3C;
        wk->unk_1E = 0;
        break;
    case 1:
        wk->unk_1C -= 1;
        if (wk->unk_1C < 0) {
            wk->unk_1C = 0x3C;
            wk->unk_1E += 1;
            wk->unk_1E &= 1;
            tk_eff_change2((s32) wk, char_tbl__1215[wk->unk_20][wk->unk_1E]);
        }
        if (dialog_flag == wk->unk_8C) {
            tk_eff_release(arg0);
        }
        break;
    }
}
