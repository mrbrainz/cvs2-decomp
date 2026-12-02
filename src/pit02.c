#include "common.h"
#include "plw.h"
#include "m2c.h"

extern s8 efct_req_flag;
extern s8 efct_req_type;
void pl_gp_calc(PLW *arg0, s32 arg1, s32 arg2);
void pl_gp_calc(PLW *arg0, s32 arg1, s32 arg2) {
    struct { s8 p[0x530]; s32 v; } *fa_arg0_530;
    fa_arg0_530 = (void *)arg0;
    if ((arg0->is_cpu == 0) && (Sys->unk_03B[0xD5] == 0) && (Sys->unk_03B[0xB] != 3)) {
        fa_arg0_530->v = (s32) (fa_arg0_530->v + arg1);
        if (fa_arg0_530->v < -0xF423F) {
            fa_arg0_530->v = -0xF423F;
        }
        if (fa_arg0_530->v >= 0x989680) {
            fa_arg0_530->v = 0x98967F;
        }
        if (arg2 >= 0) {
            efct_req_type = (s8) arg2;
            efct_req_flag = 1;
        }
    }
}

extern s8 efct_req_flag;
extern s8 efct_req_type;
void gp_judge(void *arg0, s8 arg1);
void gp_judge(void *arg0, s8 arg1) {
    if ((M2C_FIELD(arg0, s8 *, 0x549) == 0) && (Sys->unk_03B[0xD5] == 0) && (Sys->unk_03B[0xB] != 3)) {
        efct_req_type = arg1;
        efct_req_flag = 1;
    }
}

static void pit02_mv00(PLW *wk);
static void pit02_mv01(PLW *wk);
static void pit02_mv03();
static void pit02_mv04(PLW *wk);
static void pit02_mv04(PLW *wk);
static void pit02_mv05(PLW *wk);
static void pit02_mv06(void *arg0);
static void pit02_mv07(PLW *arg0);
static void pit02_mv08(void *arg0);
PLW *Pull_work(s32 parent, s32 kind, s32 mode);
static void pit02_mv02(PLW *wk);
void pit02_mv02_sub(PLW *wk);
void Pit02_set(void);
void Pit02_set(void) {
    typedef struct { f32 x, y, z; } V3;
    extern V3 pit02_pos_tbl[];
    extern V3 gp_score_pos[];
    extern V3 win_pos_tbl[];
    PLW *wk;
    PLW *par;
    PLW *pl;
    s32 i;
    s32 j;

    efct_req_type = 0;
    efct_req_flag = 0;
    if ((wk = Pull_work(0, 5, 1)) == 0) return;
    wk->move = pit02_mv01;
    wk->disp_flags |= 1;
    wk->unk_023 = 0;
    if (Sys->unk_033[6] == 3) {
        if ((wk = Pull_work(0, 5, 1)) == 0) return;
        wk->move = pit02_mv00;
        wk->unk_023 = 0;
    } else {
        for (i = 0; i < 3; i++) {
            if ((wk = Pull_work(0, 5, 1)) == 0) return;
            wk->move = pit02_mv00;
            wk->disp_flags |= 1;
            wk->unk_023 = i;
            *(V3 *)&wk->pos3d_x = pit02_pos_tbl[i];
        }
    }
    if (Sys->unk_03B[0xB] != 3 && Sys->unk_03B[0xD5] == 0) {
        if ((wk = Pull_work(0, 5, 1)) == 0) return;
        wk->move = pit02_mv02;
        if (Sys->unk_03B[0xC8] & 1) {
            wk->link = &player_work[0];
            pl = &player_work[0];
        } else {
            wk->link = &player_work[1];
            pl = &player_work[1];
        }
        par = wk;
        for (i = 0; i < 12; i++) {
            if ((wk = Pull_work((s32)wk, 5, 2)) == 0) return;
            wk->move = pit02_mv02_sub;
            wk->disp_flags |= 1;
            wk->unk_023 = i;
            *(V3 *)&wk->pos3d_x = gp_score_pos[i];
            wk->disp_on = 1;
            wk->owner = par;
            wk->link = pl;
        }
        if ((wk = Pull_work(0, 5, 1)) == 0) return;
        wk->move = (void *)pit02_mv06;
        wk->pl_slot = pl->slot;
        wk->link = pl;
        if ((wk = Pull_work(0, 5, 1)) == 0) return;
        wk->move = pit02_mv05;
        wk->pl_slot = pl->slot;
        wk->link = pl;
        if (Sys->unk_03B[0xB] == 1) goto win;
        goto after;
    } else {
        if ((wk = Pull_work(0, 5, 1)) == 0) return;
        wk->move = (void *)pit02_mv03;
    }
win:
    pl = player_work;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 4; j++) {
            if ((wk = Pull_work(0, 5, 1)) == 0) return;
            wk->move = pit02_mv04;
            wk->owner = pl;
            wk->unk_020 = j;
            *(V3 *)&wk->pos3d_x = win_pos_tbl[j * 2 + i];
            if (Sys->unk_031[0] != 0 && j * 2 + i >= 2) {
                wk->pos3d_y_bits = 0x42733333;
            }
        }
        pl++;
    }
after:
    if (Sys->unk_03B[0xB] != 1 && Sys->unk_03B[0x13] == 1) {
        pl = player_work;
        for (i = 0; i < 2; i++) {
            for (j = 0; j < Sys->unk_126[4]; j++) {
                if ((wk = Pull_work(0, 5, 1)) == 0) return;
                wk->move = pit02_mv07;
                wk->owner = pl;
                wk->unk_020 = j & 1;
                wk->unk_021 = j;
            }
            pl++;
        }
    }
    if ((wk = Pull_work(0, 5, 1)) == 0) return;
    wk->move = (void *)pit02_mv08;
    wk->link = &player_work[0];
    wk->pl_slot = player_work[0].slot;
    if ((wk = Pull_work(0, 5, 1)) == 0) return;
    wk->move = (void *)pit02_mv08;
    wk->link = &player_work[1];
    wk->pl_slot = player_work[1].slot;
}

extern u8 model_work[];
s16 round_timer_calc(s64, SYS *);
static void pit02_mv00(PLW *wk) {
    s32 var_v1_2;
    s64 temp_a0;
    s8 temp_v1;
    s8 temp_v1_2;

    temp_v1 = wk->routine_0;
    if (temp_v1 == 0) {
        wk->routine_0 = temp_v1 + 1;
        wk->disp_flags |= 0x400;
        wk->color_r_bits = 0x3F800000;
        wk->color_g_bits = 0x3F800000;
        wk->color_b_bits = 0x3F800000;
        wk->disp_on = 1;
    }
    if ((wk->routine_0 == 1) && (M2C_FIELD(Sys, s16 *, 0x10C) < 0xA)) {
        wk->color_r_bits = 0x3F800000;
        wk->color_g_bits = 0x3E400000;
        wk->color_b_bits = 0;
        wk->routine_0 = wk->routine_0 + 1;
    }
    if (Sys->unk_033[6] == 3) {
        wk->model_id = 0xC4;
        wk->model = model_work + 0x40;
    } else {
        temp_v1_2 = wk->unk_023;
        if (temp_v1_2 == 0) {
            var_v1_2 = M2C_FIELD(Sys, s16 *, 0x10C) / 10;
        } else {
            temp_a0 = temp_v1_2;
            if (temp_a0 == 1) {
                var_v1_2 = (s16) M2C_FIELD(Sys, s16 *, 0x10C) % 10;
            } else {
                var_v1_2 = round_timer_calc(temp_a0, Sys);
            }
        }
        wk->model_id = (s16) (var_v1_2 + 0x28);
        wk->model = model_work + 0x40;
    }
}

static void pit02_mv01(PLW *wk) {
    s8 f;
    s16 t;
    struct { s8 p[0x100]; f32 v; } *fa = (void *)wk;

    if (efct_req_flag != 0) {
        f = 1;
        wk->routine_1 = 1;
        fa->v = 0.0f;
        if (efct_req_type == 2) {
            f = 0;
        }
        wk->unk_022 = f;
    }
    switch (wk->routine_0) {
    case 0:
        wk->disp_on = 1;
        wk->routine_0++;
        wk->disp_flags |= 0x4000;
        wk->model_id = 0x14;
        wk->model = model_work + 0x40;
    case 1:
        switch (wk->routine_1) {
        case 0:
            break;
        case 1:
            wk->routine_1++;
            if (wk->unk_022 == 0) {
                wk->model_id = 0x14;
                wk->model = model_work + 0x40;
            } else {
                wk->model_id = 8;
                wk->model = model_work + 0x40;
            }
            wk->unk_054 = 0.046875f;
            wk->timer = 0x10;
            wk->unk_022 ^= 1;
            break;
        case 2:
            fa->v += wk->unk_054;
            t = wk->timer - 1;
            wk->timer = t;
            if (t < 0) {
                fa->v = 0.0f;
                wk->routine_1 = 0;
            }
            break;
        }
        break;
    }
}

static void pit02_mv02(PLW *wk) {
#pragma divbyzerocheck on
    PLW *link = wk->link;
    struct { s8 pad[0x90]; s8 d[7]; } *w = (void *)wk;
    s32 n;
    s32 i;
    s32 div;
    s32 flag;
    s8 *p;
    s16 t;

    if (wk->routine_0 == 0) {
        wk->routine_0++;
        wk->timer = M2C_FIELD(Sys, s16 *, 0x10C);
    }
    n = M2C_FIELD(link, s32 *, 0x530);
    n = n < 0 ? -n : n;
    for (i = 0; i < 7; i++) {
        ((s8 *)&w->d)[i] = -1;
    }
    p = w->d;
    if (n == 0) {
        w->d[3] = w->d[4] = w->d[5] = w->d[6] = 0;
    } else {
        if (n < 1000) {
            w->d[3] = 0;
            w->d[4] = w->d[5] = w->d[6] = 0;
        }
        div = 1;
        for (i = 0; i < 6; i++) {
            div *= 10;
        }
        flag = 0;
        for (i = 0; i < 7; i++) {
            if (n >= div) {
                p[i] = n / div;
                flag = 1;
            } else if (flag) {
                p[i] = 0;
            }
            n %= div;
            div /= 10;
        }
    }
    if (Sys->unk_033[6] != 3 && M2C_FIELD(Sys, s16 *, 0x11C) == 0 &&
        ((u8)player_work[0].super_freeze | (u8)player_work[1].super_freeze) == 0 &&
        Sys->unk_03B[0xD5] == 0) {
        t = M2C_FIELD(Sys, s16 *, 0x10C);
        if (t < 0x5A && wk->timer - t > 0) {
            wk->timer = t;
            pl_gp_calc(link, -500, 2);
        }
    }
}
#pragma divbyzerocheck off

typedef struct { f32 x, y, z; } KIGOU_POS;
extern KIGOU_POS kigou_pos__306[5];
void pit02_mv02_sub(PLW *wk) {
    PLW *owner = wk->owner;
    PLW *parent = owner->link;
    s32 i;
    s32 v;
    s8 *tbl;

    switch (wk->unk_023) {
    case 0:
    case 1:
    case 2:
    case 3:
        tbl = (s8 *)owner + 0x90;
        if (tbl[wk->unk_023] < 0) {
            wk->disp_on = 0;
        } else {
            wk->disp_on = 1;
            v = tbl[wk->unk_023] + 0x15;
        }
        break;
    case 4:
    case 5:
    case 6:
        tbl = (s8 *)owner + 0x90;
        if (tbl[wk->unk_023] < 0) {
            wk->disp_on = 0;
        } else {
            wk->disp_on = 1;
            v = tbl[wk->unk_023] + 0x3E;
        }
        break;
    case 7:
        v = 0x20;
        break;
    case 8:
        v = 0x21;
        break;
    case 9:
        v = 0x23;
        break;
    case 10:
        v = 0x25;
        break;
    case 11:
        if (M2C_FIELD(parent, s32 *, 0x530) < 0) {
            wk->disp_on = 1;
            v = 0x1F;
            for (i = 2; i >= 0; i--) {
                if (((s8 *)&owner->vel_x)[i] < 0) {
                    break;
                }
            }
            if (i < 0) {
                *(KIGOU_POS *)&wk->pos3d_x = kigou_pos__306[3];
            } else {
                *(KIGOU_POS *)&wk->pos3d_x = kigou_pos__306[i];
            }
        } else {
            wk->disp_on = 0;
        }
        break;
    }
    wk->model_id = v;
    wk->model = model_work + 0x40;
}

extern u8 model_work[];
static void pit02_mv03(void *arg0) {
    M2C_FIELD(arg0, s8 *, 2) = 1;
    M2C_FIELD(arg0, s16 *, 0x88) = 0x13;
    M2C_FIELD(arg0, void **, 0x2C) = (void *) (model_work + 0x40);
}

static void pit02_mv04(PLW *wk) {
    s8 g;
    s16 v;
    PLW *pl;

    g = Sys->unk_03B[0xB];
    pl = wk->owner;
    if (g == 7) {
        Push_work(wk);
        return;
    }
    if (g == 1) {
        v = pl->surv_wins;
    } else {
        v = pl->unk_4D2[9];
    }
    if (v == 0) {
        wk->disp_on = 0;
        wk->routine_0 = 0;
        return;
    }
    if (wk->routine_0 == 0) {
        wk->routine_0++;
        wk->disp_on = 1;
        wk->disp_flags |= 1;
        wk->timer = v;
        switch (wk->unk_020) {
        case 0:
            if ((s16)v < 2) {
                wk->model_id = pl->slot + 0xED;
                wk->model = model_work + 0x40;
            } else {
                wk->model_id = pl->slot + 0x68;
                wk->model = model_work + 0x40;
            }
            break;
        case 1:
            wk->disp_on = ((s16)v < 100) ? 0 : 1;
            wk->model_id = (s16)v / 100 + 0xF0;
            wk->model = model_work + 0x40;
            break;
        case 2:
            wk->disp_on = ((s16)v < 10) ? 0 : 1;
            wk->model_id = ((s16)v % 100) / 10 + 0xF0;
            wk->model = model_work + 0x40;
            break;
        case 3:
            wk->model_id = (s16)v % 10 + 0xF0;
            wk->model = model_work + 0x40;
            break;
        }
        if (wk->unk_020 != 0) {
            wk->disp_flags |= 0x400;
            wk->color_r = 1.0f;
            wk->color_g = 0.78125f;
            wk->color_b = 0.0f;
        }
    }
    if (wk->timer != (s16)v) {
        wk->timer = v;
        wk->routine_0 = 0;
    }
}

typedef struct { f32 x, y, z; } MV05_POS;
extern MV05_POS mv05_pos_tbl__397[3];
static void pit02_mv05(PLW *wk) {
    switch (wk->routine_0) {
    case 0:
        if (efct_req_flag != 0) {
            wk->unk_020 = efct_req_type;
            wk->routine_0++;
            wk->disp_on = 1;
            if (wk->unk_020 == 2) {
                wk->model_id = 0x95;
                wk->model = model_work + 0x40;
            } else {
                wk->model_id = 0xEA;
                wk->model = model_work + 0x40;
            }
            if (wk->unk_020 == 0) {
                wk->scale_x = 1.4f;
            } else {
                wk->scale_x = 1.0f;
            }
            wk->scale_z = 1.0f;
            wk->scale_y = 1.0f;
            *(MV05_POS *)&wk->pos3d_x = mv05_pos_tbl__397[wk->unk_020];
            if (Sys->unk_031[0] != 0) {
                wk->pos3d_y = 64.428001f;
            }
            wk->timer = 8;
            wk->unk_054 = 0.05f;
            wk->color_r = 0.8f;
            wk->color_g = 0.8f;
            wk->color_b = 0.8f;
            wk->disp_flags |= 0x411;
        }
        break;
    case 1:
        if (efct_req_type != wk->unk_020) {
            wk->routine_0 = 0;
            wk->disp_on = 0;
        }
        wk->timer--;
        if (wk->timer == 4) {
            wk->unk_054 = -wk->unk_054;
        }
        wk->scale_x += wk->unk_054;
        if (wk->timer < 0) {
            wk->routine_0 = 0;
            wk->disp_on = 0;
        }
        break;
    }
}

static void pit02_mv06(void *arg0) {
    s16 temp_v1_2;
    s8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, s8 *, 4);
    switch (temp_v1) {
    case 0:
        if (efct_req_flag != 0) {
            M2C_FIELD(arg0, s8 *, 0x20) = (s8) efct_req_type;
            ((struct { s8 p[0x4]; s8 v; } *)arg0)->v =
                (s8) (((struct { s8 p[0x4]; s8 v; } *)arg0)->v + 1);
            ((struct { s8 p[0x2]; s8 v; } *)arg0)->v = 1;
            M2C_FIELD(arg0, s16 *, 0x88) = (s16) ((M2C_FIELD(arg0, s8 *, 0x20) * 2) + 0x22);
            M2C_FIELD(arg0, u8 **, 0x2C) = (u8 *) (model_work + 0x40);
            ((struct { s8 p[0x1c]; s16 v; } *)arg0)->v = 8;
            ((struct { s8 p[0x54]; s32 v; } *)arg0)->v = 0x3D4CCCCD;
            return;
        }
        return;
    case 1:
        if (efct_req_type != M2C_FIELD(arg0, s8 *, 0x20)) {
            ((struct { s8 p[0x4]; s8 v; } *)arg0)->v = 0;
            ((struct { s8 p[0x2]; s8 v; } *)arg0)->v = 0;
        }
        temp_v1_2 = M2C_FIELD(arg0, s16 *, 0x1C) - 1;
        M2C_FIELD(arg0, s16 *, 0x1C) = temp_v1_2;
        if ((s16) temp_v1_2 < 0) {
            ((struct { s8 p[0x4]; s8 v; } *)arg0)->v = 0;
            ((struct { s8 p[0x2]; s8 v; } *)arg0)->v = 0;
        }
        break;
    }
}

extern f32 mark_pos_tbl__436[];
static void pit02_mv07(PLW *arg0) {
    PLW *temp_t1;
    s32 index;
    s8 side;

    temp_t1 = arg0->owner;
    if (arg0->routine_0 == 0) {
        arg0->disp_on = 1;
        if ((Sys->unk_03B[0xB] != 1) && (Sys->unk_03B[0x13] == 1)) {
            arg0->routine_0 = (s8) (arg0->routine_0 + 1);
            arg0->disp_flags = (s32) (arg0->disp_flags | 1);
            index = (u8)arg0->unk_021 * 2;
            side = temp_t1->slot;
            arg0->pos3d_x = mark_pos_tbl__436[index + side];
            arg0->model_id = 0x49;
            M2C_FIELD(arg0, u8 **, 0x2C) = (u8 *) (model_work + 0x40);
            goto block_5;
        }
        Push_work();
        return;
    }
block_5:
    if (M2C_FIELD(temp_t1, s8 *, 0x53C) >= ((u8)arg0->unk_021 + 1)) {
        arg0->model_id = 0x48;
        M2C_FIELD(arg0, u8 **, 0x2C) = (u8 *) (model_work + 0x40);
    }
}

static void pit02_mv08(void *arg0) {
    PLW *wk = arg0;
    void *parent = M2C_FIELD(arg0, void **, 0x14);
    f32 var_f1;
    u32 temp_v1;

    if ((Sys->unk_03B[0x13] == 0) && (Sys->unk_03B[0xB] != 1)) {
        if (wk->routine_0 == 0) {
            M2C_FIELD(arg0, s8 *, 2) = 1;
            wk->routine_0 = (s8) (wk->routine_0 + 1);
            M2C_FIELD(arg0, s32 *, 0x28) = (s32) (M2C_FIELD(arg0, s32 *, 0x28) | 0x4001);
            M2C_FIELD(arg0, s16 *, 0x88) = 0xEC;
            M2C_FIELD(arg0, u8 **, 0x2C) = (u8 *) (model_work + 0x40);
            if (M2C_FIELD(arg0, s8 *, 0x8C) == 0) {
                M2C_FIELD(arg0, s32 *, 0x30) = 0xC2BFB4BC;
            } else {
                M2C_FIELD(arg0, s32 *, 0x30) = 0x42BFB4BC;
            }
            temp_v1 = M2C_FIELD(parent, u8 *, 0x15C);
            var_f1 = (f32)temp_v1;
            M2C_FIELD(arg0, f32 *, 0x100) = (f32) (0.125f * var_f1);
        }
    } else {
        M2C_FIELD(arg0, s8 *, 2) = 0;
    }
    efct_req_flag = 0;
}
