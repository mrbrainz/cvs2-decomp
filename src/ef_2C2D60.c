#include "common.h"
#include "plw.h"
#include "m2c.h"

static void ef_mark_comn(void *arg0, s16 arg1, s16 arg2, s8 arg3, s8 arg4);
void ef_guard_set(PLW *wk);
void ef_guard_set(PLW *wk) {
    s16 temp_s0;
    s16 temp_s1;

    temp_s0 = wk->hit_mark_x;
    temp_s1 = wk->hit_mark_y;
    if (wk->hit_atk->kind > 0) {
        ef_mark_comn((void *) wk, temp_s0, temp_s1, 3, 0);
        ef_mark_comn((void *) wk, temp_s0, temp_s1, 5, 0);
        return;
    }
    ef_mark_comn((void *) wk, temp_s0, temp_s1, 5, 0);
}

void ef_pguard_sp_set(PLW *wk, s16 x, s16 y);
void ef_pguard_sp_set(PLW *wk, s16 x, s16 y) {
    if (wk->dir != 0) {
        x = wk->pos_x - x;
    } else {
        x = wk->pos_x + x;
    }
    y = y + wk->pos_y;
    ef_mark_comn((void *) wk, x, y, 3, 0);
    ef_mark_comn((void *) wk, x, y, 5, 0);
}

void ef_gcrush_set(PLW *wk);
void ef_gcrush_set(PLW *wk) {
    ef_mark_comn(wk, wk->hit_mark_x, wk->hit_mark_y, 4, 0);
    pl_crash_sd(wk);
}

extern u8 model_work[];
static void ef_guard_move(void *arg0);
extern u8 set03_mdl_tbl[6];
static void ef_mark_comn(void *arg0, s16 arg1, s16 arg2, s8 arg3, s8 arg4) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 3, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(), 0x10) = ef_guard_move;
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s32 *, 0x28) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x20) = arg3;
        M2C_FIELD(temp_v0, s8 *, 0x21) = arg4;
        M2C_FIELD(temp_v0, s16 *, 0x88) = (s16) set03_mdl_tbl[M2C_FIELD(temp_v0, s8 *, 0x20)];
        M2C_FIELD(temp_v0, u8 **, 0x2C) = (u8 *) (model_work + 0x20);
        M2C_FIELD(temp_v0, s8 *, 0x24) = 0;
        M2C_FIELD(temp_v0, s16 *, 0x3E) = arg1;
        M2C_FIELD(temp_v0, s16 *, 0x42) = arg2;
        M2C_FIELD(temp_v0, s32 *, 0x48) = 0x3F800000;
        M2C_FIELD(temp_v0, s32 *, 0x4C) = 0x3F800000;
        M2C_FIELD(temp_v0, s32 *, 0x50) = 0x3F800000;
        M2C_FIELD(temp_v0, s8 *, 0xA4) = (s8) M2C_FIELD(arg0, s8 *, 0xA4);
        M2C_FIELD(temp_v0, s16 *, 0xAC) = 0;
        M2C_FIELD(temp_v0, s32 *, 0x28) = (s32) (M2C_FIELD(temp_v0, s32 *, 0x28) | 0x400);
        M2C_FIELD(temp_v0, s32 *, 0x6C) = 0x3F800000;
        M2C_FIELD(temp_v0, s32 *, 0x68) = 0x3F800000;
        M2C_FIELD(temp_v0, s32 *, 0x64) = 0x3F800000;
        M2C_FIELD(temp_v0, s8 *, 0x26) = 4;
        M2C_FIELD(temp_v0, s8 *, 0x27) = 1;
        M2C_FIELD(temp_v0, s32 *, 0x28) = (s32) (M2C_FIELD(temp_v0, s32 *, 0x28) | 0x40);
    }
}

f32 motion_float_liner(s32, s32, s32);
extern s32 mot_data_tbl[];
extern s8 set03_mot_cnt[];
static void motion_move(PLW *wk);
static void motion_move(PLW *wk) {
    f32 t;

    wk->scale_x = motion_float_liner(mot_data_tbl[wk->unk_020], wk->timer, set03_mot_cnt[wk->unk_020]) / 16.0f;
    wk->scale_y = motion_float_liner(mot_data_tbl[wk->unk_020], wk->timer, set03_mot_cnt[wk->unk_020]) / 16.0f;
    t = motion_float_liner(mot_data_tbl[6 + wk->unk_020], wk->timer, set03_mot_cnt[6 + wk->unk_020]) / 16.0f;
    wk->color_r = t;
    wk->color_b = t;
    wk->color_g = t;
}

static M2C_UNK ef_guard_move0(PLW *wk);
static void ef_guard_move3(PLW *wk);
static void ef_guard_move(void *arg0) {
    s8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, s8 *, 0x20);
    switch (temp_v1) {
    case 0:
    case 1:
    case 2:
        ef_guard_move0(arg0);
        return;
    case 3:
    case 4:
    case 5:
        ef_guard_move3(arg0);
        /* fallthrough */
    default:
        return;
    }
}

f32 flCos(f32);
f32 flSin(f32);
extern u8 set03_time_tbl[6];
static M2C_UNK ef_guard_move0(PLW *wk) {
    f32 f;

    switch (wk->routine_0) {
    case 0:
        wk->routine_0++;
        wk->disp_on = 0;
        wk->timer2 = 0;
        if (wk->unk_020 == 1) {
            wk->timer2 = (u8)wk->unk_021 * 8;
        } else if (wk->unk_020 == 2) {
            wk->unk_08F = 12;
            f = (u8)wk->unk_021 * 45;
            wk->unk_054 = f;
            wk->unk_058 = f;
        }
        /* fallthrough */
    case 1:
        wk->timer = 0;
        if (wk->unk_020 != 2) {
            if (--wk->timer2 >= 0) {
                break;
            }
            wk->timer2 = 0;
        }
        wk->disp_on = 1;
        wk->routine_0++;
        /* fallthrough */
    case 2:
        motion_move(wk);
        wk->timer++;
        if (wk->unk_020 == 2) {
            wk->pos_x = wk->pos_x + (s32)((f32)(u8)wk->unk_08F * flCos(3.1415927f * wk->unk_054 / 180.0f));
            f = wk->unk_058;
 wk->pos_y = wk->pos_y + (s32)((f32)(u8)wk->unk_08F * flSin(3.1415927f * f / 180.0f));
            wk->unk_058 -= 0.25f;
            (*(u8 *)&wk->unk_08F)--;
        }
        if (wk->timer > set03_time_tbl[wk->unk_020]) {
            wk->routine_0 = 3;
        }
        break;
    case 3:
        Push_work(wk);
        break;
    }
}

static void set03_char_set();
static s32 set03_char_move(void *arg0);
extern void *type05_char_tbl[11];
extern u8 set03_time_tbl[6];
static void ef_guard_move3(PLW *wk) {
    switch (wk->routine_0) {
    case 0:
        wk->disp_on = 1;
        wk->routine_0++;
        wk->timer = 0;
        set03_char_set(wk, type05_char_tbl[wk->unk_020 + 9]);
        /* fallthrough */
    case 1:
        motion_move(wk);
        wk->timer++;
        if (wk->timer >= set03_time_tbl[wk->unk_020]) {
            wk->timer = set03_time_tbl[wk->unk_020];
        }
        if ((s8)set03_char_move(wk) < 0) {
            Push_work(wk);
        }
        break;
    }
}

extern u8 model_work[];
static void set03_char_set(void *arg0, void *arg1) {
    M2C_FIELD(arg0, void **, 0xB8) = arg1;
    M2C_FIELD(arg0, s8 *, 0x90) = (s8) M2C_FIELD(arg1, s8 *, 0);
    M2C_FIELD(arg0, s8 *, 0x91) = (s8) M2C_FIELD(arg1, s8 *, 1);
    M2C_FIELD(arg0, s16 *, 0x92) = (s16) M2C_FIELD(arg1, s16 *, 2);
    M2C_FIELD(arg0, s16 *, 0x88) = (s16) M2C_FIELD(arg1, s16 *, 2);
    M2C_FIELD(arg0, void **, 0x2C) = (void *) (model_work + 0x20);
}

static s32 set03_char_move(void *arg0) {
    s8 *p = M2C_FIELD(arg0, s8 **, 0xB8);
    s32 r = 0;

    if ((s8)--M2C_FIELD(arg0, s8 *, 0x90) == 0 && (r = (s8)(M2C_FIELD(arg0, s8 *, 0x91) & 0x80)) == 0) {
        set03_char_set(arg0, p + 4);
    }
    return r;
}
