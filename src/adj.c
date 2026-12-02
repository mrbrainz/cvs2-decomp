#include "common.h"
#include "plw.h"
extern void (*adj_mode_move_jp__118[])();
static void adj_mode_move();
#include "m2c.h"

static void restore_display_adjust();
static void display_set00(void);
extern CS_OPTION_WORK CS_Option_Work;
extern s8 display_adjust_buff[8];
extern s8 display_adjust_buff2[8];
extern f32 option_init_tbl[];
void display_adjust_move(void);
void display_adjust_move(void) {
    u16 sw;

    switch (M2C_FIELD(Sys, s8 *, 6)) {
    case 0:
        M2C_FIELD(Sys, s8 *, 6) += 1;
        cs_option_init_sub();
        load(0x26);
        load(7);
        display_adjust_buff[0] = CS_Option_Work.unk_10;
        display_adjust_buff[1] = CS_Option_Work.unk_14;
        display_adjust_buff2[0] = display_adjust_buff[0];
        display_adjust_buff2[1] = display_adjust_buff[1];
        break;
    case 1:
        if (LoadBusyCheck() != 0) {
            break;
        }
        M2C_FIELD(Sys, s8 *, 6) += 1;
        M2C_FIELD(Sys, s16 *, 0xE) = 0;
        option_set_common();
        display_set00();
        M2C_FIELD(Sys, s16 *, 8) = 0x14;
        screen_fade_set(-1, M2C_FIELD(Sys, s16 *, 8), 0);
        return;
    case 2:
        M2C_FIELD(Sys, s16 *, 8) -= 1;
        if (M2C_FIELD(Sys, s16 *, 8) > 0) {
            break;
        }
        M2C_FIELD(Sys, s8 *, 6) += 1;
        M2C_FIELD(Sys, s16 *, 0xC) = 0;
        M2C_FIELD(Sys, s16 *, 8) = 0;
        break;
    case 3:
        if (shot_ok_ck_no_snd() != 0) {
            switch (M2C_FIELD(Sys, s16 *, 0xC)) {
            case 1:
                cs_snd_ok(0);
                M2C_FIELD(Sys, s16 *, 0xC) = 0;
                break;
            case 0:
                cs_snd_ok(0);
                M2C_FIELD(Sys, s16 *, 0xC) = 1;
                break;
            case 3:
                cs_snd_ok(0);
                M2C_FIELD(Sys, s8 *, 6) = 4;
                restore_display_adjust();
                break;
            case 2:
                cs_snd_ok(0);
                display_adjust_buff[0] = option_init_tbl[4];
                display_adjust_buff[1] = option_init_tbl[5];
                restore_display_adjust();
                break;
            }
            break;
        }
        sw = op_swdata();
        if (M2C_FIELD(Sys, s16 *, 0xC) == 1) {
            if (shot_ng_ck_no_snd() != 0) {
                cs_snd_can(0);
                display_adjust_buff[0] = display_adjust_buff2[0];
                display_adjust_buff[1] = display_adjust_buff2[1];
                restore_display_adjust();
                break;
            }
            if (sw & 0xF) {
                if (sw & 8) {
                    if (display_adjust_buff[0] < 10) {
                        display_adjust_buff[0] += 1;
                    }
                }
                if (sw & 4) {
                    if (display_adjust_buff[0] > -10) {
                        display_adjust_buff[0] -= 1;
                    }
                }
                if (sw & 1) {
                    if (display_adjust_buff[1] > -10) {
                        display_adjust_buff[1] -= 1;
                    }
                }
                if (sw & 2) {
                    if (display_adjust_buff[1] < 10) {
                        display_adjust_buff[1] += 1;
                    }
                }
                restore_display_adjust();
            }
            break;
        }
        if (M2C_FIELD(Sys, s16 *, 8) == 0) {
            if (shot_ng_ck_no_snd() != 0) {
                switch (M2C_FIELD(Sys, s16 *, 0xC)) {
                case 0:
                case 2:
                    M2C_FIELD(Sys, s16 *, 8) = 8;
                    cs_snd_can(0);
                    M2C_FIELD(Sys, s16 *, 0xC) = 3;
                    break;
                }
                break;
            }
            if (sw & 3) {
                M2C_FIELD(Sys, s16 *, 8) = 8;
                cs_snd_cur(0);
                switch (M2C_FIELD(Sys, s16 *, 0xC)) {
                case 0:
                    if (sw & 1) {
                        M2C_FIELD(Sys, s16 *, 0xC) = 3;
                    } else {
                        M2C_FIELD(Sys, s16 *, 0xC) = 2;
                    }
                    break;
                case 2:
                    if (sw & 1) {
                        M2C_FIELD(Sys, s16 *, 0xC) = 0;
                    } else {
                        M2C_FIELD(Sys, s16 *, 0xC) = 3;
                    }
                    break;
                case 3:
                    if (sw & 1) {
                        M2C_FIELD(Sys, s16 *, 0xC) = 2;
                    } else {
                        M2C_FIELD(Sys, s16 *, 0xC) = 0;
                    }
                    break;
                }
            }
        } else {
            M2C_FIELD(Sys, s16 *, 8) -= 1;
        }
        break;
    case 4:
        M2C_FIELD(Sys, s8 *, 6) += 1;
        M2C_FIELD(Sys, s16 *, 8) = 0x15;
        restore_display_adjust();
        screen_fade_set(-1, 0x14, 1);
        break;
    case 5:
        M2C_FIELD(Sys, s16 *, 8) -= 1;
        if (M2C_FIELD(Sys, s16 *, 8) > 0) {
            break;
        }
        option_menu_return();
        AdjustScreen();
        break;
    }
}

extern CS_OPTION_WORK CS_Option_Work;
extern s8 display_adjust_buff[8];
static void restore_display_adjust(void) {
    CS_Option_Work.unk_10 = (f32) display_adjust_buff[0];
    CS_Option_Work.unk_14 = (f32) display_adjust_buff[1];
}

static void adj_mode_move(void *arg0) {
    adj_mode_move_jp__118[M2C_FIELD(arg0, s8 *, 0x23)]();
}

struct v4 { f32 a, b, c, d; };
s32 op_dead_check();
extern f32 adj_model_000_pos[];
extern f32 op_argb_tbl[];
void adj_model_000(void *arg0);
void adj_model_000(void *arg0) {
    u8 *w = (u8 *)arg0;
    s8 st = *(s8 *)(w + 4);
    struct v4 *src;
    switch (st) {
    case 0:
        *(s8 *)(w + 4) = st + 1;
        *(s8 *)(w + 2) = 1;
        src = (struct v4 *)(op_argb_tbl + 4);
        *(s32 *)(w + 0x28) |= 0x400;
        *(struct v4 *)(w + 0x60) = *src;
        *(f32 *)(w + 0x34) = adj_model_000_pos[*(s16 *)((u8 *)Sys + 0xC)];
        *(s32 *)(w + 0x38) = 0xC46A8000;
        *(s8 *)(w + 0x20) = *(s8 *)((u8 *)Sys + 0xC);
    case 1:
        if (op_dead_check(w) == 0 && *(s8 *)(w + 0x20) != *(s16 *)((u8 *)Sys + 0xC)) {
            *(s8 *)(w + 4) = *(s8 *)(w + 4) + 1;
            *(s16 *)(w + 0x1C) = 6;
            *(s8 *)(w + 0x20) = *(s8 *)((u8 *)Sys + 0xC);
        }
        break;
    case 2:
        if (op_dead_check(w) == 0) {
            *(s16 *)(w + 0x1C) = *(s16 *)(w + 0x1C) - 1;
            if (*(s16 *)(w + 0x1C) <= 0) {
                *(s8 *)(w + 4) = 1;
                *(f32 *)(w + 0x34) = adj_model_000_pos[*(s16 *)((u8 *)Sys + 0xC)];
            }
        }
        break;
    case 0x63:
        Push_work(arg0);
        break;
    }
}

extern f32 adj_model_011_pos[][2];
void adj_model_001(void *arg0);
void adj_model_001(void *arg0) {
    PLW *wk = (PLW *)arg0;
    s8 st = wk->routine_0;
    f32 f;
    switch (st) {
    case 0:
        wk->routine_0 = st + 1;
        wk->disp_on = 1;
        wk->disp_flags |= 0x406;
        *(struct v4 *)((u8 *)wk + 0x60) = *(struct v4 *)(op_argb_tbl + 8);
        wk->rot_x = 360.0f;
        wk->rot_y = 360.0f;
        wk->timer = 10;
        f = wk->rot_x;
        wk->unk_070 = f / (f32)wk->timer;
        f = wk->rot_y;
        wk->unk_074 = f / (f32)wk->timer;
        wk->pos3d_x = 50.0f;
        wk->pos3d_y = 30.0f;
        wk->pos3d_z = 150.0f;
        wk->unk_054 = adj_model_011_pos[*(s16 *)((u8 *)Sys + 0xC)][0];
        wk->unk_058 = adj_model_011_pos[*(s16 *)((u8 *)Sys + 0xC)][1];
        wk->unk_05C = -880.0f;
        wk->unk_054 = (wk->unk_054 - wk->pos3d_x) / (f32)wk->timer;
        wk->unk_058 = (wk->unk_058 - wk->pos3d_y) / (f32)wk->timer;
        wk->unk_05C = (wk->unk_05C - wk->pos3d_z) / (f32)wk->timer;
    case 1:
        if (op_dead_check(wk) == 0) {
            wk->timer--;
            if (wk->timer <= 0) {
                wk->routine_0++;
                wk->rot_y = 0.0f;
                wk->rot_x = 0.0f;
                wk->timer2 = 0;
                wk->pos3d_z = -880.0f;
            } else {
                wk->rot_x = wk->rot_x - wk->unk_070;
                wk->rot_y = wk->rot_y - wk->unk_074;
                wk->pos3d_x = wk->pos3d_x + wk->unk_054;
                wk->pos3d_y = wk->pos3d_y + wk->unk_058;
                wk->pos3d_z = wk->pos3d_z + wk->unk_05C;
            }
        }
        break;
    case 2:
        if (op_dead_check(wk) == 0) {
            wk->timer2 += 4;
            if (wk->timer2 > 0x168) {
                wk->timer2 = 0;
            }
            wk->rot_x = wk->timer2 * 2;
            wk->rot_y = wk->timer2;
            wk->pos3d_x = adj_model_011_pos[*(s16 *)((u8 *)Sys + 0xC)][0];
            wk->pos3d_y = adj_model_011_pos[*(s16 *)((u8 *)Sys + 0xC)][1];
        }
        break;
    case 0x63:
        Push_work(arg0);
        break;
    }
}

static void display_set01(void *arg0);
extern u8 op_p3_tbl[];
extern f32 adj_model_012_sp[][2];static void display_set01(void *arg0);
void adj_model_002(void *arg0);
void adj_model_002(void *arg0);
void adj_model_002(void *arg0) {
    typedef struct { f32 x, y, z; } V3L;
    PLW *wk = (PLW *)arg0;
    s8 st = wk->routine_0;
    u16 sw;

    switch (st) {
    case 0:
        wk->routine_0 = st + 1;
        wk->disp_on = 1;
        wk->disp_flags |= 0x420;
        *(struct v4 *)((u8 *)wk + 0x60) = *(struct v4 *)(op_argb_tbl + 0);
        *(V3L *)((u8 *)wk + 0x30) = *(V3L *)(op_p3_tbl + 0x24);
        wk->timer = 0;
        wk->unk_070 = adj_model_012_sp[wk->unk_020][0] / 30.0f;
        wk->unk_074 = adj_model_012_sp[wk->unk_020][1] / 30.0f;
        wk->unk_078 = 0.033333335f;
        wk->unk_054 = adj_model_012_sp[wk->unk_020][0] / 30.0f;
        wk->unk_058 = adj_model_012_sp[wk->unk_020][1] / 30.0f;
        wk->unk_05C = 0.033333335f;
    case 1:
        if (op_dead_check(wk) == 0) {
            if (*(s16 *)((u8 *)Sys + 0xC) == 1) {
                *(struct v4 *)((u8 *)wk + 0x60) = *(struct v4 *)(op_argb_tbl + 4);
                sw = op_swdata();
                if (sw & 1) {
                    if (wk->unk_020 == 0) {
                        wk->routine_0 = 2;
                    }
                }
                if (sw & 2) {
                    if (wk->unk_020 == 1) {
                        wk->routine_0 = 2;
                    }
                }
                if (sw & 4) {
                    if (wk->unk_020 == 2) {
                        wk->routine_0 = 2;
                    }
                }
                if (sw & 8) {
                    if (wk->unk_020 == 3) {
                        wk->routine_0 = 2;
                    }
                }
            } else {
                wk->routine_1 = 0;
                *(struct v4 *)((u8 *)wk + 0x60) = *(struct v4 *)(op_argb_tbl + 0);
            }
        }
        break;
    case 2:
        wk->routine_0 = 1;
        switch (wk->unk_020) {
        case 0:
            if (display_adjust_buff[1] > -10) {
                break;
            }
            return;
        case 1:
            if (display_adjust_buff[1] < 10) {
                break;
            }
            return;
        case 2:
            if (display_adjust_buff[0] > -10) {
                break;
            }
            return;
        case 3:
            if (display_adjust_buff[0] <= 9) {
                break;
            }
            return;
        }
        wk->routine_0 = 3;
        display_set01(wk);
    case 3:
        wk->timer++;
        if (wk->timer > 0x1E) {
            wk->routine_0 = 1;
            wk->timer = 0;
            *(V3L *)((u8 *)wk + 0x30) = *(V3L *)(op_p3_tbl + 0x24);
        } else {
            wk->pos3d_x = wk->pos3d_x + wk->unk_054;
            wk->pos3d_y = wk->pos3d_y + wk->unk_058;
        }
        break;
    case 0x63:
        Push_work(arg0);
        break;
    }
}

extern u8 model_work[];
extern f32 adj_model_013_pos[2];
void adj_model_003(void *arg0);
void adj_model_003(void *arg0) {
    u8 *w = (u8 *)arg0;
    s8 st = *(s8 *)(w + 4);
    switch (st) {
    case 0:
        *(s8 *)(w + 4) = st + 1;
        *(s8 *)(w + 2) = 1;
        *(s32 *)(w + 0x28) |= 0x400;
        *(f32 *)(w + 0x34) = adj_model_013_pos[*(s8 *)(w + 0x20)];
    case 1:
        if (op_dead_check(w) == 0) {
            if (*(s16 *)((u8 *)Sys + 0xC) == 1) {
                *(struct v4 *)(w + 0x60) = *(struct v4 *)(op_argb_tbl + 0);
            } else {
                *(struct v4 *)(w + 0x60) = *(struct v4 *)(op_argb_tbl + 20);
            }
            if (display_adjust_buff[*(s8 *)(w + 0x20)] < 0) {
                if (*(s32 *)(w + 0x90) != 0xB) {
                    *(s32 *)(w + 0x90) = 0xB;
                    *(s16 *)(w + 0x88) = *(s16 *)(w + 0x90);
                    *(u8 **)(w + 0x2C) = model_work + 0x40;
                }
            } else if (*(s32 *)(w + 0x90) != 0xA) {
                *(s32 *)(w + 0x90) = 0xA;
                *(s16 *)(w + 0x88) = *(s16 *)(w + 0x90);
                *(u8 **)(w + 0x2C) = model_work + 0x40;
            }
        }
        break;
    case 0x63:
        Push_work(arg0);
        break;
    }
}

extern f32 adj_model_014_pos[2][2][2];
void adj_model_004(void *arg0);
void adj_model_004(void *arg0) {
    u8 *w = (u8 *)arg0;
    s8 st = *(s8 *)(w + 4);
    s8 v;
    s8 t;
    s32 n;
    switch (st) {
    case 0:
        *(s8 *)(w + 4) = st + 1;
        *(s8 *)(w + 2) = 1;
        *(s32 *)(w + 0x28) |= 0x400;
        *(f32 *)(w + 0x30) = adj_model_014_pos[*(s8 *)(w + 0x20)][*(u8 *)(w + 0x21)][0];
        *(f32 *)(w + 0x34) = adj_model_014_pos[*(s8 *)(w + 0x20)][*(u8 *)(w + 0x21)][1];
    case 1:
        if (op_dead_check(w) == 0) {
            if (*(s16 *)((u8 *)Sys + 0xC) == 1) {
                *(struct v4 *)(w + 0x60) = *(struct v4 *)(op_argb_tbl + 0);
            } else {
                *(struct v4 *)(w + 0x60) = *(struct v4 *)(op_argb_tbl + 20);
            }
            v = display_adjust_buff[*(s8 *)(w + 0x20)];
            v = (v < 0) ? (s8)-v : v;
            switch (*(u8 *)(w + 0x21)) {
            case 0:
                if (*(s32 *)(w + 0x90) != (n = (s8)((s8)(v % 10) + 12))) {
                    cs_snd_cur2(0);
                    *(s32 *)(w + 0x90) = n;
                    *(s16 *)(w + 0x88) = *(s16 *)(w + 0x90);
                    *(u8 **)(w + 0x2C) = model_work + 0x40;
                }
                break;
            case 1:
                t = v / 10;
                if (t != 0) {
                    *(s8 *)(w + 2) = 1;
                    if (*(s32 *)(w + 0x90) != (n = (s8)(t + 12))) {
                        cs_snd_cur2(0);
                        *(s32 *)(w + 0x90) = n;
                        *(s16 *)(w + 0x88) = *(s16 *)(w + 0x90);
                        *(u8 **)(w + 0x2C) = model_work + 0x40;
                    }
                } else {
                    *(s8 *)(w + 2) = 0;
                }
                break;
            }
        }
        break;
    case 0x63:
        Push_work(arg0);
        break;
    }
}

void adj_model_005(void *arg0);
void adj_model_005(void *arg0) {
    u8 *w = (u8 *)arg0;
    s8 st = *(s8 *)(w + 4);
    switch (st) {
    case 0:
        *(s8 *)(w + 4) = st + 1;
        *(s8 *)(w + 2) = 1;
        *(s32 *)(w + 0x28) |= 0x400;
        *(s8 *)(w + 0x22) = *(s8 *)((u8 *)Sys + 0xC);
        *(struct v4 *)(w + 0x60) = *(struct v4 *)(op_argb_tbl + 20);
        break;
    case 1:
        if (op_dead_check(w) == 0 && *(s8 *)(w + 0x22) != *(s8 *)((u8 *)Sys + 0xC)) {
            *(s8 *)(w + 4) = *(s8 *)(w + 4) + 1;
            *(s16 *)(w + 0x1C) = 6;
            *(s8 *)(w + 0x22) = *(s8 *)((u8 *)Sys + 0xC);
        }
        break;
    case 2:
        if (op_dead_check(w) == 0) {
            *(s16 *)(w + 0x1C) = *(s16 *)(w + 0x1C) - 1;
            if (*(s16 *)(w + 0x1C) <= 0) {
                *(s8 *)(w + 4) = 1;
                if (*(u8 *)(w + 0x21) != 0) {
                    if (*(s8 *)((u8 *)Sys + 0xC) == *(s8 *)(w + 0x20)) {
                        *(struct v4 *)(w + 0x60) = *(struct v4 *)(op_argb_tbl + 0);
                    } else {
                        *(struct v4 *)(w + 0x60) = *(struct v4 *)(op_argb_tbl + 20);
                    }
                } else if (*(s8 *)((u8 *)Sys + 0xC) == *(s8 *)(w + 0x20)) {
                    *(struct v4 *)(w + 0x60) = *(struct v4 *)(op_argb_tbl + 28);
                } else {
                    *(struct v4 *)(w + 0x60) = *(struct v4 *)(op_argb_tbl + 20);
                }
            }
        }
        break;
    case 0x63:
        Push_work(arg0);
        break;
    }
}

struct adj_v3 { f32 x, y, z; };
extern s8 display_adjust_buff2[8];
void adj_model_006(void *arg0);
void adj_model_006(void *arg0) {
    u8 *w = (u8 *)arg0;
    s8 st = *(s8 *)(w + 4);
    switch (st) {
    case 0:
        *(s8 *)(w + 4) = st + 1;
        *(s8 *)(w + 2) = 1;
        *(s32 *)(w + 0x28) |= 0x400;
        *(struct v4 *)(w + 0x60) = *(struct v4 *)(op_argb_tbl + 0);
        *(s32 *)(w + 0x38) = 0xC469C000;
        *(struct adj_v3 *)(w + 0x54) = *(struct adj_v3 *)(w + 0x30);
    case 1:
        if (op_dead_check(w) == 0) {
            f32 d;
            *(f32 *)(w + 0x30) = *(f32 *)(w + 0x54) + 2.0f * (f32)(display_adjust_buff[0] - display_adjust_buff2[0]);
            d = 2.0f * (f32)(display_adjust_buff[1] - display_adjust_buff2[1]);
            *(f32 *)(w + 0x34) = *(f32 *)(w + 0x58) - d;
        }
        break;
    case 0x63:
        Push_work(arg0);
        break;
    }
}

void adj_model_007(void *arg0);
void adj_model_007(void *arg0) {
    u8 *w = (u8 *)arg0;
    s8 st = *(s8 *)(w + 4);
    switch (st) {
    case 0:
        *(s8 *)(w + 4) = st + 1;
        *(s8 *)(w + 2) = 1;
        *(struct v4 *)(w + 0x60) = *(struct v4 *)(op_argb_tbl + 4);
        *(s16 *)(w + 0x1C) = 0;
        *(s16 *)(w + 0x1E) = *(u8 *)(w + 0x21) * 15;
    case 1:
        if (op_dead_check(w) == 0) {
            *(s16 *)(w + 0x1E) = *(s16 *)(w + 0x1E) - 1;
            if (*(s16 *)(w + 0x1E) < 0) {
                *(s8 *)(w + 4) = *(s8 *)(w + 4) + 1;
            }
        }
        break;
    case 2:
        if (op_dead_check(w) == 0) {
            *(s16 *)(w + 0x1C) = *(s16 *)(w + 0x1C) + 1;
            if (*(s16 *)(w + 0x1C) > 0x1E) {
                *(s8 *)(w + 4) = *(s8 *)(w + 4) + 1;
                *(s16 *)(w + 0x1C) = 10;
                *(f32 *)(w + 0x5C) = 1.0f / (f32)*(s16 *)(w + 0x1C);
            } else {
                *(f32 *)(w + 0x30) = *(f32 *)(w + 0x30) + *(f32 *)(w + 0x54);
                *(f32 *)(w + 0x34) = *(f32 *)(w + 0x34) + *(f32 *)(w + 0x58);
                *(f32 *)(w + 0x60) = *(f32 *)(w + 0x60) - *(f32 *)(w + 0x5C);
            }
        }
        break;
    case 3:
        *(s16 *)(w + 0x1C) = *(s16 *)(w + 0x1C) - 1;
        if (*(s16 *)(w + 0x1C) < 0) {
            *(s8 *)(w + 4) = 0x63;
            *(s8 *)(w + 2) = 1;
        } else {
            *(f32 *)(w + 0x30) = *(f32 *)(w + 0x30) - *(f32 *)(w + 0x54);
            *(f32 *)(w + 0x34) = *(f32 *)(w + 0x34) - *(f32 *)(w + 0x58);
        }
        break;
    case 0x63:
        Push_work(arg0);
        break;
    }
}

typedef struct { f32 x, y, z; } Vec3;
extern u8 model_work[];
extern u8 op_p3_tbl[];

extern u8 adjust_set00_tbl[];
static void display_set00(void) {
    s32 i;
    u8 *tbl;
    void *w;

    tbl = adjust_set00_tbl;
    for (i = 0; (u32)i < 0x14; i++) {
        w = (void *)Pull_work(0, 3, 0);
        if (w == 0) {
            return;
        }
        *(void (**)())((u8 *)w + 0x10) = adj_mode_move;
        *(s32 *)((u8 *)w + 0x28) = 0x401;
        *(s8 *)((u8 *)w + 2) = 0;
        *(s32 *)((u8 *)w + 0x90) = tbl[0];
        *(s8 *)((u8 *)w + 0x23) = *(s8 *)(tbl + 1);
        *(s16 *)((u8 *)w + 0x88) = *(s16 *)((u8 *)w + 0x90);
        *(u8 **)((u8 *)w + 0x2C) = model_work + 0x40;
        *(s8 *)((u8 *)w + 0x20) = *(s8 *)(tbl + 2);
        *(s8 *)((u8 *)w + 0x21) = *(s8 *)(tbl + 3);
        *(Vec3 *)((u8 *)w + 0x30) = *(Vec3 *)(op_p3_tbl + 0);
        *(Vec3 *)((u8 *)w + 0x7C) = *(Vec3 *)(op_p3_tbl + 0xC);
        if (*(s32 *)((u8 *)w + 0x90) == 0x16) {
            *(struct v4 *)((u8 *)w + 0x60) = *(struct v4 *)(op_argb_tbl + 28);
        } else {
            *(struct v4 *)((u8 *)w + 0x60) = *(struct v4 *)(op_argb_tbl + 20);
        }
        *(s16 *)((u8 *)w + 0x1C) = 0;
        tbl += 4;
        *(s16 *)((u8 *)w + 0x1E) = 0;
    }
    option_bg_set(0x1B);
}
static void display_set01(void *arg0) {
    s32 var_s0;
    s8 temp_a1;
    void *temp_v0;
    u8 *src;

    src = (u8 *)arg0;
    var_s0 = 0;
    do {
        temp_v0 = (void *) (Pull_work(0, 3, 0));
        if (temp_v0 == 0) {
            break;
        }
        *(void (**)())((u8 *)temp_v0 + 0x10) = adj_mode_move;
        *(s32 *)((u8 *)temp_v0 + 0x28) = 0x421;
        *(s8 *)((u8 *)temp_v0 + 2) = 0;
        *(s32 *)((u8 *)temp_v0 + 0x90) = (s32)(*(s8 *)(src + 0x20) + 5);
        *(s8 *)((u8 *)temp_v0 + 0x23) = 7;
        *(s16 *)((u8 *)temp_v0 + 0x88) = *(s16 *)((u8 *)temp_v0 + 0x90);
        *(u8 **)((u8 *)temp_v0 + 0x2C) = model_work + 0x40;
        *(Vec3 *)((u8 *)temp_v0 + 0x54) = *(Vec3 *)(src + 0x70);
        *(s8 *)((u8 *)temp_v0 + 0x20) = *(s8 *)(src + 0x20);
        temp_a1 = (s8)((u8)var_s0) + 1;
        var_s0 += 1;
        *(s8 *)((u8 *)temp_v0 + 0x21) = temp_a1;
        *(Vec3 *)((u8 *)temp_v0 + 0x30) = *(Vec3 *)(op_p3_tbl + 0x24);
        *(s16 *)((u8 *)temp_v0 + 0x1C) = 0;
        *(s16 *)((u8 *)temp_v0 + 0x1E) = 0;
    } while (var_s0 < 2);
}
