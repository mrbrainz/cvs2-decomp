#include "common.h"
#include "plw.h"
#include "m2c.h"
typedef struct { f32 x, y, z; } V3f;
void st02_00_move();

extern void (*st02_wk_jmp_tbl__38[])();
void st02_wk_move();
void st02_wk_move(void *arg0) {
    M2C_FIELD(arg0, s8 *, 2) = 1;
    st02_wk_jmp_tbl__38[M2C_FIELD(arg0, s8 *, 0x20)]();
}

void st02_00_move(void) {

}

void st02_01_move(void *arg0);
void st02_01_move(void *arg0) {
    struct { s8 p0[0x1c]; s16 v; s8 p1[0x34 - 0x1e]; f32 f34; f32 f38; s8 p2[0x58 - 0x3c]; f32 f58; f32 f5c; } *s;
    s16 temp_v1;

    s = (void *)arg0;
    temp_v1 = s->v + 1;
    s->v = temp_v1;
    if ((s16) temp_v1 >= 0x3A98) {
        s->v = 0;
    }
    s->f38 = s->f5c - ((1738.9f * (f32) s->v) / 15000.0f);
    s->f34 = s->f58 - ((60.73f * (f32) s->v) / 15000.0f);
}

void st02_02_move(PLW *wk);
void st02_02_move(PLW *wk) {
    s32 lim;
    s32 trig;
    s32 dur;
    s16 t;

    if (wk->unk_022 == 0) {
        lim = 0x7D0;
        trig = 0x46C;
        dur = 0x50;
    } else {
        lim = 0x708;
        trig = 0x456;
        dur = 0x64;
    }
    wk->disp_on = 0;
    wk->disp_flags = 0;
    t = wk->timer + 1;
    wk->timer = t;
    if (t >= lim) {
        wk->timer = 0;
    }
    if (wk->timer == trig) {
        wk->timer2 = dur;
    }
    if (wk->timer2 != 0) {
        wk->disp_on = 1;
        wk->disp_flags = 0x4000;
        M2C_FIELD(wk, s32 *, 0x100) = 0;
        M2C_FIELD(wk, f32 *, 0x104) = (-0.75f / (f32) dur) * (f32) (dur - wk->timer2);
        wk->timer2 = wk->timer2 - 1;
    }
}

extern s8 st02_car;
extern u8 model_work[];
void st02_03_move(PLW *wk);
void st02_03_move(PLW *wk) {
#pragma divbyzerocheck on
    s16 t;

    switch (wk->routine_0) {
    case 0:
        wk->routine_0 += 1;
        wk->disp_flags |= 0xA;
    case 1:
        if (st02_car != 0) {
            wk->routine_0 += 1;
            wk->unk_021 = 0;
        }
        break;
    case 2:
        t = wk->timer + 1;
        wk->timer = t;
        if (t >= wk->unk_022 * 3) {
            wk->timer = 0;
            M2C_FIELD(wk, u8 *, 0x21) += 1;
            if (M2C_FIELD(wk, u8 *, 0x21) >= 6) {
                wk->routine_0 = 1;
            }
        }
        wk->model_id = wk->unk_023 + wk->timer / wk->unk_022;
        wk->model = model_work;
        break;
    }
}
#pragma divbyzerocheck off

void stage_wk_move();
extern u8 st02_s007_pos[];
static void st02_04_pull_sub(s32 arg0, s32 arg1);
static void st02_04_pull_sub(s32 arg0, s32 arg1) {
    void *temp_v0;
    void *temp_v1;

    temp_v0 = (void *) (Pull_work(arg0, 7, 2));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(), 0x10) = stage_wk_move;
        M2C_FIELD(temp_v0, s8 *, 0x23) = 7;
        M2C_FIELD(temp_v0, s16 *, 0x88) = (s16) M2C_FIELD(temp_v0, s8 *, 0x23);
        M2C_FIELD(temp_v0, u8 **, 0x2C) = model_work;
        M2C_FIELD(temp_v0, s8 *, 0x20) = 5;
        temp_v1 = st02_s007_pos + (arg1 * 0xC);
        M2C_FIELD(temp_v0, s16 *, 0x1C) = 0;
        { struct vec3 { f32 x, y, z; }; *(struct vec3 *)((char *)temp_v0 + 0x54) = *(struct vec3 *)((char *)temp_v1 + 0); }
        { struct vec3 { f32 x, y, z; }; *(struct vec3 *)((char *)temp_v0 + 0x30) = *(struct vec3 *)((char *)temp_v0 + 0x54); }
        M2C_FIELD(temp_v0, s32 *, 0x28) = 0x1013;
        M2C_FIELD(temp_v0, s32 *, 0xBC) = (s32) (arg0 + 0xC0);
        M2C_FIELD(temp_v0, s32 *, 0x18) = arg0;
    }
}

struct stage_copy3 { f32 x,y,z; };
extern u8 st02_04_pos[];
static void st02_04_pull_sub2(s32 arg0);
static void st02_04_pull_sub2(s32 arg0) {
    struct { s8 p[0x100]; s32 v; } *fa_temp_v0_100;
    struct { s8 p[0x104]; s32 v; } *fa_temp_v0_104;
    struct { s8 p[0x18]; s32 v; } *fa_temp_v0_18;
    struct { s8 p[0x1c]; s16 v; } *fa_temp_v0_1C;
    struct { s8 p[0x1e]; s16 v; } *fa_temp_v0_1E;
    struct { s8 p[0x20]; s8 v; } *fa_temp_v0_20;
    struct { s8 p[0x22]; s8 v; } *fa_temp_v0_22;
    struct { s8 p[0x23]; s8 v; } *fa_temp_v0_23;
    struct { s8 p[0x28]; s32 v; } *fa_temp_v0_28;
    struct { s8 p[0x88]; s16 v; } *fa_temp_v0_88;
    struct { s8 p[0xbc]; s32 v; } *fa_temp_v0_BC;
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(arg0, 7, 2));

    fa_temp_v0_BC = (void *)temp_v0;

    fa_temp_v0_88 = (void *)temp_v0;

    fa_temp_v0_28 = (void *)temp_v0;

    fa_temp_v0_23 = (void *)temp_v0;

    fa_temp_v0_22 = (void *)temp_v0;

    fa_temp_v0_20 = (void *)temp_v0;

    fa_temp_v0_1E = (void *)temp_v0;

    fa_temp_v0_1C = (void *)temp_v0;

    fa_temp_v0_18 = (void *)temp_v0;

    fa_temp_v0_104 = (void *)temp_v0;

    fa_temp_v0_100 = (void *)temp_v0;
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(), 0x10) = stage_wk_move;
        fa_temp_v0_23->v = (s8) (M2C_FIELD(arg0, s8 *, 0x22) + 0x16);
        fa_temp_v0_88->v = (s16) fa_temp_v0_23->v;
        M2C_FIELD(temp_v0, u8 **, 0x2C) = model_work;
        fa_temp_v0_20->v = 7;
        fa_temp_v0_1C->v = 0;
        fa_temp_v0_1E->v = 0;
        fa_temp_v0_100->v = 0;
        fa_temp_v0_104->v = 0;
        *(struct stage_copy3 *)((u8 *)temp_v0 + 0x54) = *(struct stage_copy3 *)(st02_04_pos);
        *(struct stage_copy3 *)((u8 *)temp_v0 + 0x30) = *(struct stage_copy3 *)((u8 *)temp_v0 + 0x54);
        *(struct stage_copy3 *)((u8 *)temp_v0 + 0x48) = *(struct stage_copy3 *)((u8 *)arg0 + 0x48);
        *(struct stage_copy3 *)((u8 *)temp_v0 + 0x7C) = *(struct stage_copy3 *)((u8 *)arg0 + 0x7C);
        fa_temp_v0_22->v = 0;
        fa_temp_v0_28->v = 0x501F;
        fa_temp_v0_BC->v = (s32) (arg0 + 0xC0);
        fa_temp_v0_18->v = arg0;
    }
}

static void st02_04_pull_sub3(s32 arg0, s8 arg1);
static void st02_04_pull_sub3(s32 arg0, s8 arg1) {
    struct { s8 p[0x100]; s32 v; } *fa_temp_v0_100;
    struct { s8 p[0x104]; s32 v; } *fa_temp_v0_104;
    struct { s8 p[0x18]; s32 v; } *fa_temp_v0_18;
    struct { s8 p[0x1c]; s16 v; } *fa_temp_v0_1C;
    struct { s8 p[0x20]; s8 v; } *fa_temp_v0_20;
    struct { s8 p[0x22]; s8 v; } *fa_temp_v0_22;
    struct { s8 p[0x23]; s8 v; } *fa_temp_v0_23;
    struct { s8 p[0x28]; s32 v; } *fa_temp_v0_28;
    struct { s8 p[0x60]; s32 v; } *fa_temp_v0_60;
    struct { s8 p[0x88]; s16 v; } *fa_temp_v0_88;
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(arg0, 7, 2));

    fa_temp_v0_88 = (void *)temp_v0;

    fa_temp_v0_60 = (void *)temp_v0;

    fa_temp_v0_28 = (void *)temp_v0;

    fa_temp_v0_23 = (void *)temp_v0;

    fa_temp_v0_22 = (void *)temp_v0;

    fa_temp_v0_20 = (void *)temp_v0;

    fa_temp_v0_1C = (void *)temp_v0;

    fa_temp_v0_18 = (void *)temp_v0;

    fa_temp_v0_104 = (void *)temp_v0;

    fa_temp_v0_100 = (void *)temp_v0;
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(), 0x10) = stage_wk_move;
        fa_temp_v0_23->v = 0x15;
        fa_temp_v0_88->v = (s16) fa_temp_v0_23->v;
        M2C_FIELD(temp_v0, u8 **, 0x2C) = model_work;
        fa_temp_v0_20->v = 8;
        fa_temp_v0_23->v = arg1;
        fa_temp_v0_1C->v = 0;
        fa_temp_v0_100->v = 0;
        fa_temp_v0_104->v = 0;
        *(struct stage_copy3 *)((u8 *)temp_v0 + 0x54) = *(struct stage_copy3 *)((u8 *)arg0 + 0x30);
        *(struct stage_copy3 *)((u8 *)temp_v0 + 0x30) = *(struct stage_copy3 *)((u8 *)temp_v0 + 0x54);
        *(struct stage_copy3 *)((u8 *)temp_v0 + 0x48) = *(struct stage_copy3 *)((u8 *)arg0 + 0x48);
        *(struct stage_copy3 *)((u8 *)temp_v0 + 0x7C) = *(struct stage_copy3 *)((u8 *)arg0 + 0x7C);
        fa_temp_v0_22->v = 0;
        fa_temp_v0_60->v = 0x3F800000;
        fa_temp_v0_28->v = 0x403F;
        fa_temp_v0_18->v = arg0;
    }
}

void CpSnd_sw_vo_Req(PLW *wk, u8 arg1);
void CpSnd_st_pan_Req(PLW *wk, u8 arg1, s32 arg2);
void CpSnd_st_vol_Req(PLW *wk, u8 arg1, s32 arg2);
extern f32 cam_w[];
f32 stg_mtnmove_calc_l(void *tbl, s32 x, s32 n);
extern s16 *smoke_tbl_adrs[2];
extern s16 smoke_num_tbl[2];
extern s8 st02_pan_tbl[2][17];
extern s8 st02_s005_cnt[5];
extern void *st02_s005_mot[5];
extern s8 st02_s006_cnt[5];
extern void *st02_s006_mot[5];
void st02_04_move(PLW *wk);
void st02_04_move(PLW *wk) {
    void **mot;
    s8 *cnt;
    s32 i;
    s32 hit;
    s16 *tbl;
    s32 end;
    s32 len;
    u8 ch;
    s32 half;
    s32 ch2;
    s8 st;
    s16 t;
    f32 f;

    st = wk->routine_0;
    if (st == 0) {
        wk->routine_0 = st + 1;
        st02_car = 0;
        wk->disp_flags = 0x1F;
        st02_04_pull_sub2((s32)wk);
        st02_04_pull_sub((s32)wk, 0);
        st02_04_pull_sub((s32)wk, 1);
        wk->unk_08F = 0;
        wk->step = 0;
    }
    if (wk->unk_022 == 0) {
        mot = st02_s005_mot;
        cnt = st02_s005_cnt;
        end = 0x640;
        len = 0x7D0;
    } else {
        mot = st02_s006_mot;
        cnt = st02_s006_cnt;
        end = 0x640;
        len = 0x708;
    }
    t = wk->timer + 1;
    wk->timer = t;
    if (t >= len) {
        wk->timer = 0;
    }
    if (wk->timer >= end) {
        wk->disp_on = 0;
        return;
    }
    hit = 0;
    tbl = smoke_tbl_adrs[wk->unk_022];
    for (i = 0; (s8)i < smoke_num_tbl[wk->unk_022]; i = (s8)(i + 1), tbl++) {
        if (wk->timer == *tbl) {
            st02_04_pull_sub3((s32)wk, (s8)i);
            if ((u32)((s8)i - 7) < 2U) {
                hit = 1;
                st02_car |= 1 << wk->unk_022;
            }
        }
    }
    if (hit == 0) {
        st02_car &= ~(1 << wk->unk_022);
    }
    f = 0.28f + (f32)wk->timer / (f32)len;
    wk->scale_x = wk->scale_y = wk->scale_z = f;
    wk->rot_x = 360.0f * (4.0f * stg_mtnmove_calc_l(mot[0], wk->timer, cnt[0])) / 65536.0f;
    wk->rot_y = 360.0f * (4.0f * stg_mtnmove_calc_l(mot[1], wk->timer, cnt[1])) / 65536.0f;
    wk->rot_z = 360.0f * (4.0f * stg_mtnmove_calc_l(mot[2], wk->timer, cnt[2])) / 65536.0f;
    wk->pos3d_y = stg_mtnmove_calc_l(mot[3], wk->timer, cnt[3]) / 16.0f;
    wk->pos3d_z = stg_mtnmove_calc_l(mot[4], wk->timer, cnt[4]) / 16.0f;
    ch = (u8)((wk->unk_022 != 0) ? 9 : 8);
    if (wk->timer == (half = end / 2)) {
        CpSnd_sw_vo_Req(wk, ch);
        CpSnd_st_vol_Req(wk, ch, 0);
        wk->unk_08F = 0;
        wk->step = (320.0f + cam_w[0]) / 40.0f;
        if (wk->step > 15) {
            wk->step = 15;
        }
        CpSnd_st_pan_Req(wk, ch, st02_pan_tbl[wk->unk_022][wk->step] & 0xF);
    }
    if (wk->timer == 0x44C) {
        ch2 = ch + 2;
        CpSnd_sw_vo_Req(wk, ch2);
        wk->step = (320.0f + cam_w[0]) / 40.0f;
        if (wk->step > 15) {
            wk->step = 15;
        }
        CpSnd_st_pan_Req(wk, ch2, st02_pan_tbl[wk->unk_022][wk->step] & 0xF);
    }
    if (wk->timer > half) {
        if (!(wk->timer & 0xF)) {
            wk->step = (320.0f + cam_w[0]) / 40.0f;
            if (wk->step > 15) {
                wk->step = 15;
            }
            CpSnd_st_pan_Req(wk, ch, st02_pan_tbl[wk->unk_022][wk->step] & 0xF);
        }
        if (!(wk->timer & 7)) {
            if (wk->timer < 0x44C) {
                *(u8 *)&wk->unk_08F += 4;
                if (*(u8 *)&wk->unk_08F >= 0x7F) {
                    *(u8 *)&wk->unk_08F = 0x7F;
                }
            } else if (*(u8 *)&wk->unk_08F <= 8) {
                *(u8 *)&wk->unk_08F = 0;
            } else {
                *(u8 *)&wk->unk_08F -= 8;
            }
            if (st02_pan_tbl[wk->unk_022][wk->step] < 0) {
                CpSnd_st_vol_Req(wk, ch, (u8)(*(u8 *)&wk->unk_08F / 4 * 3));
            } else {
                CpSnd_st_vol_Req(wk, ch, *(u8 *)&wk->unk_08F);
            }
        }
    }
}

void st02_05_move(PLW *wk);
void st02_05_move(PLW *wk) {
    s16 temp_v1_2;
    PLW *temp_v1;

    temp_v1 = wk->owner;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_v1 + 0x48);
    wk->pos3d_x = (f32) (wk->unk_054 * temp_v1->scale_x);
    wk->pos3d_y = (f32) (wk->unk_058 * temp_v1->scale_y);
    wk->pos3d_z = (f32) (wk->unk_05C * temp_v1->scale_z);
    temp_v1_2 = wk->timer + 1;
    wk->timer = temp_v1_2;
    if ((s16) temp_v1_2 >= 0x168) {
        wk->timer = 0;
    }
    wk->rot_x = (f32) (20.0f * (f32) wk->timer);
}

f32 stg_tblmove_calc(void *, s32, s32, s32);
f32 stg_tblrevs_calc(void *, s32, s32, s32);
extern s32 st02_car_ang[];
extern s32 st02_car_ang2[];
void st02_06_move(PLW *wk);
void st02_06_move(PLW *wk) {
    switch (wk->routine_0) {
    case 0:
        wk->routine_0++;
        wk->disp_flags |= 0xA;
    case 1:
        if (st02_car != 0) {
            wk->routine_0++;
            wk->unk_021 = 0;
        }
        break;
    case 2:
        if ((s16)++wk->timer >= wk->unk_022 * 3) {
            wk->timer = 0;
            M2C_FIELD(wk, u8 *, 0x21)++;
            if (M2C_FIELD(wk, u8 *, 0x21) >= 6) {
                wk->routine_0++;
            }
        } else {
            wk->rot_x = stg_tblmove_calc(st02_car_ang, wk->unk_022 * 3, wk->timer, 3);
            wk->rot_z = stg_tblrevs_calc(st02_car_ang, wk->unk_022 * 3, wk->timer, 3);
        }
        break;
    case 3:
        if (st02_car == 0) {
            if ((s16)++wk->timer >= 0x30) {
                wk->timer = 0;
                M2C_FIELD(wk, u8 *, 0x21)++;
                if (M2C_FIELD(wk, u8 *, 0x21) >= 4) {
                    wk->routine_0 = 1;
                }
            } else {
                wk->rot_x = stg_tblmove_calc(st02_car_ang2, 0x30, wk->timer, 5);
                wk->rot_z = stg_tblrevs_calc(st02_car_ang2, 0x30, wk->timer, 5);
            }
        } else {
            wk->routine_0 = 2;
            wk->unk_021 = 0;
            wk->timer = 0;
        }
        break;
    }
}

struct sample_vec3 { f32 x,y,z; };
void st02_07_move(void *arg0);
void st02_07_move(void *arg0) {
    s16 temp_v1;
    void *temp_a1;

    temp_a1 = M2C_FIELD(arg0, void **, 0x18);
    *(struct sample_vec3 *)((u8 *)arg0 + 0x48) = *(struct sample_vec3 *)((u8 *)temp_a1 + 0x48);
    M2C_FIELD(arg0, f32 *, 0x104) = (f32) (0.02f * (f32) M2C_FIELD(arg0, s16 *, 0x1E));
    temp_v1 = M2C_FIELD(arg0, s16 *, 0x1E) + 1;
    M2C_FIELD(arg0, s16 *, 0x1E) = temp_v1;
    if ((s16) temp_v1 >= 0x32) {
        ((struct { s8 p[0x1e]; s16 v; } *)arg0)->v = 0;
    }
}

extern u8 st02_08_timer[];
void st02_08_move(PLW *wk);
void st02_08_move(PLW *wk) {
    s16 temp_a1;
    s16 temp_v1;
    s8 temp_a2_2;
    PLW *temp_a2;

    temp_a1 = wk->timer;
    temp_a2 = wk->owner;
    M2C_FIELD(wk, f32 *, 0x104) = (f32) (0.01f * (f32) temp_a1);
    temp_v1 = wk->timer + 1;
    wk->timer = temp_v1;
    if ((s16) temp_v1 >= 0x64) {
        wk->timer = 0;
    }
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_a2 + 0x48);
    *(V3f *)((u8 *)wk + 0x7C) = *(V3f *)((u8 *)temp_a2 + 0x7C);
    temp_a2_2 = wk->routine_0;
    switch (temp_a2_2) {                            /* irregular */
    case 0:
        wk->routine_0 = temp_a2_2 + 1;
        wk->disp_on = 1;
        wk->timer2 = (s16) ((s16 *)st02_08_timer)[wk->unk_023];
        wk->unk_070 = 0.024f;
        wk->unk_074 = (f32) (1.0f / (f32) wk->timer2);
        wk->alpha = 1.0f;
        wk->unk_078 = 0.0f;
        /* fallthrough */
    case 1:
        wk->timer2 -= 1;
        if (wk->timer2 <= 0) {
            wk->routine_0 += 1;
            wk->disp_on = 0;
            break;
        }
        wk->unk_078 = (f32) (wk->unk_078 + wk->unk_070);
        wk->scale_x = (f32) (wk->scale_x + wk->unk_078);
        wk->scale_y = wk->scale_y + wk->unk_078;
        wk->alpha = (f32) (wk->alpha - wk->unk_074);
        break;
    case 2:
        Push_work(wk);
        break;
    }
}

void st02_09_move(PLW *wk);
void st02_09_move(PLW *wk) {
#pragma divbyzerocheck on
    s16 t;

    switch (wk->routine_0) {
    case 0:
        wk->routine_0 += 1;
        wk->disp_flags |= 0xA;
        wk->timer = 0;
    case 1:
        if (st02_car != 0) {
            wk->routine_0 += 1;
            wk->unk_021 = 0;
        } else {
            t = wk->timer + 1;
            wk->timer = t;
            if (t >= wk->unk_022 * 3) {
                wk->timer = 0;
            }
            wk->model_id = 0x18 + wk->timer / wk->unk_022;
            wk->model = model_work;
        }
        break;
    case 2:
        t = wk->timer + 1;
        wk->timer = t;
        if (t >= wk->unk_022 * 3) {
            wk->timer = 0;
            M2C_FIELD(wk, u8 *, 0x21) += 1;
            if (M2C_FIELD(wk, u8 *, 0x21) >= 6) {
                wk->routine_0 = 1;
            }
        } else {
            wk->model_id = 0xA + wk->timer / wk->unk_022;
            wk->model = model_work;
        }
        break;
    }
}
#pragma divbyzerocheck off

extern u8 st02_10_scl[];
void st02_10_move(PLW *wk);
void st02_10_move(PLW *wk) {
    switch (wk->routine_0) {
    case 0:
        wk->routine_0++;
        wk->disp_flags |= 0x10;
        wk->scale_x = 1.0f;
        wk->scale_y = 1.0f;
        wk->scale_z = 1.0f;
    case 1:
        if ((s16)++wk->timer >= 0x100) {
            wk->timer = 0;
        }
        if (wk->unk_022 != 0) {
            wk->scale_z = stg_tblmove_calc(st02_10_scl, 0x100, wk->timer, 0x10);
        } else {
            wk->scale_z = stg_tblrevs_calc(st02_10_scl, 0x100, wk->timer, 0x10);
        }
        break;
    }
}

extern u8 st02_s016_chr[];
s64 stg_mdlmove_calc(void *, s32, s16, s32);
void st02_11_move(PLW *wk);
void st02_11_move(PLW *wk) {
    s8 step = wk->routine_0;
    switch (step) {
    case 0:
        if (st02_car != 0) {
            wk->routine_0 = step + 1;
        }
        break;
    case 1:
        if ((s16)++wk->timer >= 0x50) {
            wk->timer = 0;
            wk->routine_0 = 0;
        } else {
            s16 value = (s16)stg_mdlmove_calc(st02_s016_chr, 0x50, wk->timer, 8);
            wk->model_id = value + wk->unk_023;
            wk->model = model_work;
        }
        break;
    }
}
