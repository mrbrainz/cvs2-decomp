#include "common.h"
#include "plw.h"
#include "m2c.h"
void nwSetEff_ChatExplain(s8 arg0);

static void net_vs_room05_mv();
void tk_eff_dummy();
static void net_vs_room01_mv(u8 *w);
static void net_vs_room02_mv(u8 *w);
static void net_vs_room03_mv(u8 *w);
static void tk_eff_mv_0032B0B0(void);
extern s8 boad_set_ok;
void net_vs_room_set(void);
void net_vs_room_set(void) {
    tk_bg_set();
    tk_eff_set(1, 0x11, (s32 *) tk_eff_mv_0032B0B0);
    tk_eff_set(1, 0xA1, (s32 *) tk_eff_dummy);
    tk_eff_set(1, 0x1A, (s32 *) net_vs_room01_mv);
    tk_eff_set(1, 0x36, (s32 *) net_vs_room02_mv);
    tk_eff_set(1, 0xA9, (s32 *) net_vs_room02_mv);
    tk_eff_set(1, 0xB8, (s32 *) net_vs_room03_mv);
    M2C_FIELD(tk_eff_set(1, 0x8E, (s32 *) net_vs_room05_mv), s8 *, 2) = 0;
    nwSetEff_ChatExplain(0);
    nwSetEff_AutoSelectMark(0);
    net_time_disp();
    disp_1line_set(0);
    boad_set_ok = 0;
}

void net_vs_room04_mv(PLW *arg0);
extern s16 CHAT_LOG_VIEW;
void nwSetEff_ChatExplain(s8 arg0) {
    PLW *wk;
    s32 type;

    wk = (PLW *) tk_eff_set(1, (s16)(0x44 - ((CHAT_LOG_VIEW != 0) ? 1 : 0)), (s32 *) net_vs_room04_mv);
    wk->pl_slot = (s8) CHAT_LOG_VIEW;
    type = arg0;
    wk->unk_020 = arg0;
    wk->unk_022 = 0;
    if (arg0) {
        wk->disp_on = 0;
        wk->pos3d_y_bits = 0xC2200000;
    }
    wk = (PLW *) tk_eff_set(1, (s16)(0xB0 - ((CHAT_LOG_VIEW != 0) ? 1 : 0)), (s32 *) net_vs_room04_mv);
    wk->pl_slot = (s8) CHAT_LOG_VIEW;
    wk->unk_020 = type;
    wk->unk_022 = 1;
    if (arg0) {
        wk->disp_on = 0;
        wk->pos3d_y_bits = 0xC2200000;
    }
}

typedef struct { f32 v[9]; } F9;
void nfSetSize(f32);
void nfDisp(f32, f32, f32, void *);
extern s8 RoomInNo;
extern u8 RoomInfo[];
extern F9 anon_72_003B9E20;
extern u8 anon_75_003DFE68[];
extern u8 anon_76_003DFE70[];
static void tk_eff_mv_0032B0B0(void) {
    char sp10[16];
    F9 p;

    p = anon_72_003B9E20;
    nfSetSize(0.75f);
    nfSetColor(0);
    nfDisp(p.v[0], p.v[1], p.v[2], RoomInfo + (RoomInNo * 0x48) + 8);
    nfSetColor(4);
    sprintf(sp10, anon_75_003DFE68, *(u16 *)((u8 *)&RoomInfo[2] + (RoomInNo * 0x48)));
    nfDisp(p.v[3], p.v[4], p.v[5], sp10);
    nfSetColor(0);
    nfDisp(p.v[6], p.v[7], p.v[8], anon_76_003DFE70);
    nfSetSize(1.0f);
}

extern s8 Cursor_ptr;
extern s8 Shot_ptr;
extern u8 floor_cursor_tbl__80[];
static void net_vs_room01_mv(u8 *w) {
    s8 st;

    st = w[4];
    switch (st) {
    case 0:
        w[4] = st + 1;
        *(s32 *) (w + 0x28) |= 0x10;
        *(s32 *) (w + 0x50) = 0x3F800000;
        *(s32 *) (w + 0x4C) = 0x3F800000;
        netInit_Cursor(w);
        /* fallthrough */
    case 1:
        *(f32 *) (w + 0x30) = *(f32 *) (floor_cursor_tbl__80 + (Cursor_ptr * 0xC));
        *(f32 *) (w + 0x34) = *(f32 *) ((u8 *) (floor_cursor_tbl__80 + 4) + (Cursor_ptr * 0xC));
        *(f32 *) (w + 0x48) = *(f32 *) ((u8 *) (floor_cursor_tbl__80 + 8) + (Cursor_ptr * 0xC));
        if (Shot_ptr != 0) {
            w[4] = w[4] + 1;
            netInit_Cursor(w);
        } else {
            tk_bright_sub(w);
        }
        break;
    case 2:
        tk_kettei_sub(w);
        if (Shot_ptr == 0) {
            w[4] = 0;
            w[2] = 1;
        }
        break;
    }
}

extern s8 COM_R_No_1;
extern f32 boad_x_pos;
static void net_vs_room02_mv(u8 *w) {
    f32 t;

    switch ((s8) w[4]) {
    case 0:
        w[2] = 0;
        w[4] = w[4] + 1;
        *(f32 *) (w + 0x30) = -280.0f;
        *(s32 *) (w + 0x34) = 0;
        /* fallthrough */
    case 1:
        if ((u8) COM_R_No_1 == 3) {
            w[4] = w[4] + 1;
            w[2] = 1;
        }
        break;
    case 2:
        *(f32 *) (w + 0x30) += 9.333333f;
        if (!(*(f32 *) (w + 0x30) < 0.0f)) {
            *(f32 *) (w + 0x30) = 0.0f;
            boad_set_ok = 1;
            w[4] = w[4] + 1;
        }
        /* fallthrough */
    case 3:
        if ((u8) COM_R_No_1 == 0xB) {
            w[4] = 4;
            boad_set_ok = 0;
        }
        break;
    case 4:
        t = *(f32 *) (w + 0x30) - 9.333333f;
        *(f32 *) (w + 0x30) = t;
        if (t <= -280.0f) {
            *(f32 *) (w + 0x30) = -280.0f;
            boad_set_ok = 0;
            w[4] = 0;
        }
        if ((u8) COM_R_No_1 == 3) {
            w[2] = 1;
            w[4] = 2;
        }
        break;
    }
    boad_x_pos = *(f32 *) (w + 0x30);
}

extern s8 Cursor_ptr1;
extern s8 PS_shot_flag;extern u8 seaech_cursor_tbl__118[];
static void net_vs_room03_mv(u8 *w) {
    s8 st;
    f32 f;

    st = w[4];
    switch (st) {
    case 0:
        w[4] = st + 1;
        *(s32 *)(w + 0x28) |= 0x10;
        w[2] = 0;
        *(f32 *)(w + 0x30) = *(f32 *)(seaech_cursor_tbl__118 + (Cursor_ptr1 * 0xC));
        *(f32 *)(w + 0x34) = *(f32 *)((u8 *)(seaech_cursor_tbl__118 + 4) + (Cursor_ptr1 * 0xC));
        *(f32 *)(w + 0x38) = 1.7f;
        *(f32 *)(w + 0x48) = 0.8f;
        *(f32 *)(w + 0x4C) = 1.0f;
        *(f32 *)(w + 0x50) = 1.0f;
        netInit_Cursor(w);
        /* fallthrough */
    case 1:
        if ((u8)boad_set_ok == 1) {
            w[2] = 1;
            w[4] = w[4] + 1;
            *(f32 *)(w + 0x30) = *(f32 *)(seaech_cursor_tbl__118 + (Cursor_ptr1 * 0xC));
        }
        f = *(f32 *)(seaech_cursor_tbl__118 + (Cursor_ptr1 * 0xC));
        *(f32 *)(w + 0x30) = f;
        *(f32 *)(w + 0x30) = f + boad_x_pos;
        break;
    case 2:
        if (PS_shot_flag != 0) {
            w[4] = st + 1;
            netInit_Cursor(w);
        } else {
            tk_bright_sub(w);
            *(f32 *)(w + 0x30) = *(f32 *)(seaech_cursor_tbl__118 + (Cursor_ptr1 * 0xC));
        }
        f = *(f32 *)(seaech_cursor_tbl__118 + (Cursor_ptr1 * 0xC));
        *(f32 *)(w + 0x30) = f;
        *(f32 *)(w + 0x30) = f + boad_x_pos;
        break;
    case 3:
        tk_kettei_sub(w);
        if ((u8)boad_set_ok == 0) {
            w[4] = 0;
        } else {
            w[2] = 1;
            *(f32 *)(w + 0x30) = *(f32 *)(seaech_cursor_tbl__118 + (Cursor_ptr1 * 0xC));
        }
        f = *(f32 *)(seaech_cursor_tbl__118 + (Cursor_ptr1 * 0xC));
        *(f32 *)(w + 0x30) = f;
        *(f32 *)(w + 0x30) = f + boad_x_pos;
        break;
    }
}

extern s16 CHAT_LOG_VIEW;
extern s8 Tr_matching_chat;
void tk_eff_change(PLW *, s16);
void net_vs_room04_mv(PLW *arg0) {
    s16 temp_a3;
    s32 temp_a2;

    temp_a3 = (arg0->unk_022 != 0) ? 0xB0 : 0x44;
    switch (arg0->unk_020) {
    case 0:
        if (CHAT_LOG_VIEW != arg0->pl_slot) {
            arg0->pl_slot = CHAT_LOG_VIEW;
            temp_a2 = (CHAT_LOG_VIEW != 0) ? 1 : 0;
            tk_eff_change(arg0, (s16)(temp_a3 - temp_a2));
        }
        break;
    case 1:
        if ((u8)Tr_matching_chat == 0) {
            arg0->disp_on = 0;
            break;
        }
        arg0->disp_on = 1;
        if (CHAT_LOG_VIEW != arg0->pl_slot) {
            arg0->pl_slot = CHAT_LOG_VIEW;
            temp_a2 = (CHAT_LOG_VIEW != 0) ? 1 : 0;
            tk_eff_change(arg0, (s16)(temp_a3 - temp_a2));
        }
        break;
    }
}

extern u8 Tournament_status;
static void net_vs_room05_mv();
static void net_vs_room05_mv(void *arg0) {
    if (Tournament_status != 1) {
        M2C_FIELD(arg0, s8 *, 2) = 0;
        M2C_FIELD(arg0, s8 *, 4) = 0;
        return;
    }
    M2C_FIELD(arg0, s8 *, 2) = 1;
}
