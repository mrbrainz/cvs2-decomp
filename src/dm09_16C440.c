#include "common.h"
#include "plw.h"
PLW *Pull_work(s32 parent, s32 kind, s32 mode); /* D16: object work (handler at PLW.move 0x10); pull.c returns it as void * */
#include "m2c.h"
static void dm09_dko_etc_set(PLW *wk);
static void round_etc_set_sub(void *arg0, s32 arg1);
static void dm09_dt_cube_set(PLW *wk);
static void dm09_ko_etc_set(PLW *wk);
static void fight_common_set(PLW *wk);
static void dm09_ko_cube_set(PLW *wk);
extern void (*dm09_00_move_jp__38[])();
void dm09_00_move_0016C440();

void dm09_00_move_0016C440(PLW *wk) {
    dm09_00_move_jp__38[wk->unk_020]();
}

static void round_etc_set();
extern s8 stage_type;
static void round_common_set(s32 a0, s32 a1);
void dm09_00_0000(PLW *wk);
void dm09_00_0000(PLW *wk) {
    s8 temp_a1;
    s8 temp_v1;

    temp_a1 = wk->routine_0;
    switch (temp_a1) {
    case 0:
        wk->routine_0 = temp_a1 + 1;
        wk->timer = 0;
        round_common_set((s32) wk, (s32) temp_a1);
        temp_v1 = Sys->unk_03B[0xB];
        if ((temp_v1 == 1) || (temp_v1 == 3)) {
            CpSnd_na_vo_Req(0x89, 8);
            round_etc_set(wk, 2);
            break;
        }
        if (Sys->unk_03B[0xD9] != 0) {
            CpSnd_na_vo_Req(0x83, 8);
            round_etc_set(wk, 1);
            break;
        }
        CpSnd_na_vo_Req((u8) ((s8) ((s32) (Sys->unk_03B[0xC6] + (stage_type + (player_work->char_id + player_work[1].char_id))) % 3) + 0x80), 8);
        if (Sys->unk_03B[0xC6] >= 0xA) {
            round_etc_set(wk, 2);
            break;
        }
        round_etc_set(wk, 0);
        break;
    case 1:
        wk->timer += 1;
        if (wk->timer >= 0x384) {
            wk->routine_0 += 1;
            break;
        }
        break;
    case 2:
        Push_work(wk);
        break;
    }
}

extern void (*dm09_00_0001_jp__64[2])();
void dm09_00_0001();
void dm09_00_0001(PLW *wk) {
    dm09_00_0001_jp__64[(u8) wk->unk_021]();
}

extern M2C_UNK dm09_timer_tbl;
void dm09_00_100(PLW *wk);
void dm09_00_100(PLW *wk) {
    s8 temp_a2;

    temp_a2 = wk->routine_0;
    switch (temp_a2) {
    case 0:
        wk->routine_0 = temp_a2 + 1;
        wk->disp_on = 1;
        wk->timer = ((s16 *)&dm09_timer_tbl)[wk->unk_023];
        wk->disp_flags |= 1;
        break;
    case 1:
        wk->timer -= 1;
        if (wk->timer <= 0) {
            wk->routine_0 += 1;
            wk->disp_on = 0;
        }
        wk->pos3d_x = (f32) wk->unk_070;
        wk->pos3d_y = (f32) wk->unk_074;
        wk->pos3d_z = (f32) wk->unk_078;
        break;
    case 2:
        Push_work();
        break;
    }
}

void dm09_00_0002();
void dm09_00_0002(PLW *wk) {
    s8 temp_a1;

    temp_a1 = wk->routine_0;
    switch (temp_a1) {                              /* irregular */
    case 0:
        wk->routine_0 = temp_a1 + 1;
        wk->timer = 0;
        fight_common_set(wk);
        CpSnd_na_vo_Req(0x84, 8);
        /* fallthrough */
    case 1:
        wk->timer = (s16) (wk->timer + 1);
        if (wk->timer >= 0x12C) {
            wk->routine_0 += 1;
            break;
        }
        break;
    case 2:
        Push_work();
        break;
    }
}

static void judgement_etc_set_sub(s32 arg0, s32 arg1);
static void dt_etc_set_sub(void *arg0, s32 arg1);
void dm09_00_0003(PLW *wk);
void dm09_00_0003(PLW *wk) {
    s8 temp_v1;
    u8 temp_a1;

    temp_v1 = wk->routine_0;
    switch (temp_v1) {
    case 0:
        wk->routine_0 = temp_v1 + 1;
        wk->timer = 0;
        wk->timer2 = 0x384;
        temp_a1 = (u8) wk->unk_021;
        switch (temp_a1) {
        case 0:
            dt_etc_set_sub(wk, 0x16);
            dm09_dt_cube_set(wk);
            return;
        case 1:
            dt_etc_set_sub(wk, 0x17);
            dm09_dt_cube_set(wk);
            return;
        case 2:
            dt_etc_set_sub(wk, 0x18);
            dm09_dt_cube_set(wk);
            return;
        case 3:
            dm09_dt_cube_set(wk);
            dt_etc_set_sub(wk, 0x19);
            return;
        case 4:
            judgement_etc_set_sub((s32) wk, 0x15);
            return;
        }
        break;
    case 1:
        wk->timer += 1;
        if (wk->timer >= wk->timer2) {
            wk->routine_0 += 1;
            return;
        }
        break;
    case 2:
        Push_work();
        break;
    }
}

static void dt_etc_set(s32 a0, u8 a1);
void dm09_00_0004(PLW *wk);
void dm09_00_0004(PLW *wk) {
    s8 temp_v1;
    s8 temp_v1_2;
    u8 temp_a1;
    u8 temp_v1_3;

    temp_v1 = wk->routine_0;
    switch (temp_v1) {                              /* switch 1; irregular */
    case 0:                                         /* switch 1 */
        wk->routine_0 = temp_v1 + 1;
        wk->timer = 0;
        temp_a1 = (u8) wk->unk_021;
        switch (temp_a1) {                          /* switch 2; irregular */
        case 0:                                     /* switch 2 */
            wk->timer2 = 0x384;
            temp_v1_2 = Sys->unk_03B[0xE0];
            switch (temp_v1_2) {                    /* switch 3; irregular */
            case 0:                                 /* switch 3 */
                CpSnd_cm_sd_Req(0x85, 8);
                CpSnd_cm_sd_Req(0x68, 8);
                wk->unk_08F = 0;
                break;
            case 2:                                 /* switch 3 */
                wk->unk_08F = 0xF;
                break;
            case 4:                                 /* switch 3 */
            case 5:                                 /* switch 3 */
                wk->unk_08F = 0;
                break;
            default:                                /* switch 3 */
                wk->unk_08F = 0;
                CpSnd_cm_sd_Req(0x85, 8);
                break;
            }
            dm09_ko_cube_set(wk);
            dm09_ko_etc_set(wk);
            return;
        case 1:                                     /* switch 2 */
            wk->timer2 = 0x384;
            CpSnd_na_vo_Req(0x87, 8);
            CpSnd_cm_sd_Req(0x68, 8);
            dm09_ko_cube_set(wk);
            dm09_dko_etc_set(wk);
            return;
        case 2:                                     /* switch 2 */
            wk->timer2 = 0x384;
            dm09_dt_cube_set(wk);
            dt_etc_set((s32) wk, 1U);
            return;
        case 3:                                     /* switch 2 */
            wk->timer2 = 0x384;
            CpSnd_na_vo_Req(0x88, 8);
            dm09_dt_cube_set(wk);
            dt_etc_set((s32) wk, 0U);
            return;
        }
        break;
    case 1:                                         /* switch 1 */
        if (Sys->unk_03B[0xE0] == 2) {
            temp_v1_3 = (u8) wk->unk_08F;
            if (temp_v1_3 != 0) {
                wk->unk_08F = temp_v1_3 - 1;
                if ((u8) wk->unk_08F == 0) {
                    CpSnd_cm_sd_Req(0x85, 8);
                }
            }
        }
        wk->timer += 1;
        if (wk->timer >= wk->timer2) {
            wk->routine_0 += 1;
            return;
        }
        break;
    case 2:                                         /* switch 1 */
        Push_work();
        break;
    }
}

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;
typedef struct { f32 x, y, z; } sp_v3;
void dm09_sp_calc_ss(Vec3f *arg0, Vec3f *arg1, Vec3f *arg2, s32 arg3);
void dm09_sp_calc_as(sp_v3 *arg0, sp_v3 *arg1, sp_v3 *arg2, s16 arg3);
void dm09_dist_calc(f32 *arg0, f32 *arg1, f32 *arg2);
void dm09_sp_calc_us(PLW *wk, f32 *out, s32 *iv, s32 n);
void dm09_pos_add();
void dm09_00_0005(PLW *wk);
void dm09_00_0005(PLW *wk) {
    f32 sp30[4];
    f32 sp40[4];
    f32 sp50[4];
    PLW *temp_s0;
    s8 temp_a2;
    f32 al;

    temp_a2 = wk->routine_0;
    temp_s0 = wk->owner;
    switch (temp_a2) {
    case 0:
        if (temp_s0->timer < wk->timer) break;
        wk->routine_0 = temp_a2 + 1;
        wk->disp_on = 1;
        wk->timer = temp_s0->timer;
        switch (wk->unk_020) {
        case 5:
            dm09_dist_calc(sp30, &wk->pos3d_x, &wk->unk_070);
            dm09_sp_calc_us((PLW *) sp30, (f32 *)&wk->unk_054, (s32 *)&wk->unk_070, (s16)(wk->timer2 - wk->timer));
            break;
        case 6:
            dm09_dist_calc(sp40, &wk->pos3d_x, &wk->unk_070);
            dm09_sp_calc_as((sp_v3 *)sp40, (sp_v3 *)&wk->unk_054, (sp_v3 *)&wk->unk_070, (s16)(wk->timer2 - wk->timer));
            break;
        case 7:
            dm09_dist_calc(sp50, &wk->pos3d_x, &wk->unk_070);
            dm09_sp_calc_ss((Vec3f *)sp50, (Vec3f *)&wk->unk_054, (Vec3f *)&wk->unk_070, (s16)(wk->timer2 - wk->timer));
            break;
        }
    case 1:
        if (temp_s0->timer >= wk->timer2) {
            wk->routine_0 += 1;
            break;
        }
        dm09_pos_add(&wk->pos3d_x, &wk->unk_054, &wk->unk_070);
        break;
    case 2:
        if (temp_s0->timer < (s16)(u8)wk->unk_08F) break;
        wk->timer = 5;
        wk->routine_0 += 1;
        if (wk->unk_022 != 0) {
            al = wk->color_r;
            wk->unk_054 = al / wk->timer;
            al = wk->color_g;
            wk->unk_058 = al / wk->timer;
            al = wk->color_b;
            wk->unk_05C = al / wk->timer;
        } else {
            wk->disp_flags |= 0x20;
            wk->alpha = 1.0f;
            al = wk->alpha;
            wk->unk_054 = al / wk->timer;
        }
    case 3:
        wk->timer -= 1;
        if (wk->timer <= 0) {
            wk->routine_0 += 1;
            wk->disp_on = 0;
            break;
        }
        if (wk->unk_022 != 0) {
            wk->color_r = wk->color_r - wk->unk_054;
            wk->color_g = wk->color_g - wk->unk_058;
            wk->color_b = wk->color_b - wk->unk_05C;
            break;
        }
        wk->alpha = wk->alpha - wk->unk_054;
        break;
    case 4:
        Push_work();
        break;
    }
}

void dm09_00_0008(PLW *wk);
void dm09_00_0008(PLW *wk) {
    f32 sp30[4];
    f32 sp40[4];
    f32 sp50[4];
    PLW *temp_s0;
    s8 temp_a2;
    f32 al;

    temp_a2 = wk->routine_0;
    temp_s0 = wk->owner;
    switch (temp_a2) {
    case 0:
        if (temp_s0->timer < wk->timer) break;
        wk->routine_0 = temp_a2 + 1;
        wk->disp_on = 1;
        wk->timer = temp_s0->timer;
        wk->disp_flags |= 0x10;
        switch (wk->unk_020) {
        case 8:
            dm09_dist_calc(sp30, &wk->scale_x, &wk->unk_070);
            dm09_sp_calc_us((PLW *) sp30, (f32 *)&wk->unk_054, (s32 *)&wk->unk_070, (s16)(wk->timer2 - wk->timer));
            break;
        case 9:
            dm09_dist_calc(sp40, &wk->scale_x, &wk->unk_070);
            dm09_sp_calc_as((sp_v3 *)sp40, (sp_v3 *)&wk->unk_054, (sp_v3 *)&wk->unk_070, (s16)(wk->timer2 - wk->timer));
            break;
        case 10:
            dm09_dist_calc(sp50, &wk->scale_x, &wk->unk_070);
            dm09_sp_calc_ss((Vec3f *)sp50, (Vec3f *)&wk->unk_054, (Vec3f *)&wk->unk_070, (s16)(wk->timer2 - wk->timer));
            break;
        }
    case 1:
        if (temp_s0->timer >= wk->timer2) {
            wk->routine_0 += 1;
            break;
        }
        dm09_pos_add(&wk->scale_x, &wk->unk_054, &wk->unk_070);
        break;
    case 2:
        if (temp_s0->timer < (s16)(u8)wk->unk_08F) break;
        wk->routine_0 = temp_a2 + 1;
        if (wk->vel_x == 0xE) {
            wk->timer = 0x14;
        } else {
            wk->timer = 5;
        }
        if (wk->unk_022 != 0) {
            al = wk->color_r;
            wk->unk_054 = al / wk->timer;
            al = wk->color_g;
            wk->unk_058 = al / wk->timer;
            al = wk->color_b;
            wk->unk_05C = al / wk->timer;
        } else {
            wk->disp_flags |= 0x20;
            wk->alpha = 1.0f;
            al = wk->alpha;
            wk->unk_054 = al / wk->timer;
        }
    case 3:
        wk->timer -= 1;
        if (wk->timer <= 0) {
            wk->routine_0 += 1;
            wk->disp_on = 0;
            break;
        }
        if (wk->unk_022 != 0) {
            wk->color_r = wk->color_r - wk->unk_054;
            wk->color_g = wk->color_g - wk->unk_058;
            wk->color_b = wk->color_b - wk->unk_05C;
            break;
        }
        wk->alpha = wk->alpha - wk->unk_054;
        break;
    case 4:
        Push_work();
        break;
    }
}

void dm09_00_0011(PLW *wk);
void dm09_00_0011(PLW *wk) {
    f32 sp30[3];
    PLW *temp_s0;
    s8 temp_a2;
    f32 al;

    temp_a2 = wk->routine_0;
    temp_s0 = wk->owner;
    switch (temp_a2) {
    case 0:
        if (temp_s0->timer < wk->timer) break;
        wk->routine_0 = temp_a2 + 1;
        wk->disp_on = 1;
        wk->timer = temp_s0->timer;
        wk->disp_flags |= 0x10;
        dm09_dist_calc(sp30, &wk->scale_x, &wk->unk_070);
        dm09_sp_calc_us((PLW *) sp30, (f32 *)&wk->unk_054, (s32 *)&wk->unk_070, (s16)(wk->timer2 - wk->timer));
        wk->alpha = 0.8f;
    case 1:
        if (temp_s0->timer >= wk->timer2) {
            wk->routine_0 += 1;
            M2C_FIELD(wk, f32 *, 0x54) = (2.5f - wk->scale_x) / 10.0f;
            if (Sys->unk_03B[0xD9] != 0) {
                wk->timer = 4;
            } else {
                wk->timer = 8;
            }
            al = wk->alpha;
            M2C_FIELD(wk, f32 *, 0x5C) = al / (f32) wk->timer;
            break;
        }
        wk->scale_x = wk->scale_x + M2C_FIELD(wk, f32 *, 0x54);
        wk->scale_y = wk->scale_y + M2C_FIELD(wk, f32 *, 0x58);
        break;
    case 2:
        if (temp_s0->timer > 0x41) {
            wk->routine_0 = temp_a2 + 1;
            wk->disp_on = 0;
            break;
        }
        wk->scale_x = wk->scale_x + M2C_FIELD(wk, f32 *, 0x54);
        wk->timer -= 1;
        if (wk->timer > 0) {
            wk->alpha = wk->alpha - M2C_FIELD(wk, f32 *, 0x5C);
            break;
        }
        wk->alpha = 0.0f;
        break;
    case 3:
        Push_work();
        break;
    }
}

void dm09_00_0012(PLW *wk);
void dm09_00_0012(PLW *wk) {
    f32 sp30[3];
    PLW *temp_s0;
    s8 temp_a2;
    f32 al;

    temp_a2 = wk->routine_0;
    temp_s0 = wk->owner;
    switch (temp_a2) {
    case 0:
        if (temp_s0->timer < wk->timer) break;
        wk->routine_0 = temp_a2 + 1;
        wk->disp_on = 1;
        wk->timer = temp_s0->timer;
        wk->disp_flags |= 0x10;
        dm09_dist_calc(sp30, &wk->scale_x, &wk->unk_070);
        dm09_sp_calc_us((PLW *) sp30, (f32 *)&wk->unk_054, (s32 *)&wk->unk_070, (s16)(wk->timer2 - wk->timer));
        wk->alpha = 0.8f;
    case 1:
        if (temp_s0->timer >= wk->timer2) {
            wk->routine_0 += 1;
            M2C_FIELD(wk, f32 *, 0x54) = (2.5f - wk->scale_x) / 10.0f;
            wk->timer = 4;
            al = wk->alpha;
            M2C_FIELD(wk, f32 *, 0x5C) = al / (f32) wk->timer;
            break;
        }
        wk->scale_x = wk->scale_x + M2C_FIELD(wk, f32 *, 0x54);
        wk->scale_y = wk->scale_y + M2C_FIELD(wk, f32 *, 0x58);
        break;
    case 2:
        if (temp_s0->timer > 0x2D) {
            wk->routine_0 = temp_a2 + 1;
            wk->disp_on = 0;
            break;
        }
        wk->scale_x = wk->scale_x + M2C_FIELD(wk, f32 *, 0x54);
        wk->timer -= 1;
        if (wk->timer <= 0) {
            wk->alpha = 0.0f;
            break;
        }
        wk->alpha = wk->alpha - M2C_FIELD(wk, f32 *, 0x5C);
        break;
    case 3:
        Push_work();
        break;
    }
}

void dm09_00_0013(PLW *wk);
void dm09_00_0013(PLW *wk) {
    f32 sp30[3];
    PLW *temp_s0;
    s8 temp_a2;
    f32 al;

    temp_a2 = wk->routine_0;
    temp_s0 = wk->owner;
    switch (temp_a2) {
    case 0:
        if (temp_s0->timer < wk->timer) break;
        wk->routine_0 = temp_a2 + 1;
        wk->disp_on = 1;
        wk->timer = temp_s0->timer;
        wk->disp_flags |= 0x10;
        dm09_dist_calc(sp30, &wk->scale_x, &wk->unk_070);
        dm09_sp_calc_us((PLW *) sp30, (f32 *)&wk->unk_054, (s32 *)&wk->unk_070, (s16)(wk->timer2 - wk->timer));
        wk->alpha = 0.8f;
    case 1:
        if (temp_s0->timer >= wk->timer2) {
            wk->routine_0 += 1;
            M2C_FIELD(wk, f32 *, 0x58) = (3.0f - wk->scale_y) / 20.0f;
            wk->timer = 0x14;
            al = wk->alpha;
            M2C_FIELD(wk, f32 *, 0x5C) = al / (f32) wk->timer;
            break;
        }
        wk->scale_x = wk->scale_x + M2C_FIELD(wk, f32 *, 0x54);
        wk->scale_y = wk->scale_y + M2C_FIELD(wk, f32 *, 0x58);
        break;
    case 2:
        if (temp_s0->timer > 0x28) {
            wk->routine_0 = temp_a2 + 1;
            wk->disp_on = 0;
            break;
        }
        wk->scale_y = wk->scale_y + M2C_FIELD(wk, f32 *, 0x58);
        wk->timer -= 1;
        if (wk->timer > 0) {
            wk->alpha = wk->alpha - M2C_FIELD(wk, f32 *, 0x5C);
            break;
        }
        wk->alpha = 0.0f;
        break;
    case 3:
        Push_work();
        break;
    }
}

void dm09_dist_calc(f32 *arg0, f32 *arg1, f32 *arg2) {
    Vec3f a;
    Vec3f b;
    Vec3f d;

    a = *(Vec3f *)arg1;
    b = *(Vec3f *)arg2;

    d.x = b.x - a.x;
    d.y = b.y - a.y;
    d.z = b.z - a.z;

    *(Vec3f *)arg0 = d;
}

typedef struct {
    f32 v[3];
} dm09_Vec3;
void dm09_sp_calc_us(PLW *wk, f32 *out, s32 *iv, s32 n) {
    dm09_Vec3 sp;
    f32 temp_f1;

    sp = *(dm09_Vec3 *) wk;
    out[0] = sp.v[0] / (f32) n;
    out[1] = sp.v[1] / (f32) n;
    out[2] = sp.v[2] / (f32) n;
    iv[2] = 0;
    iv[1] = 0;
    iv[0] = 0;
}

void dm09_sp_calc_ss(Vec3f *arg0, Vec3f *arg1, Vec3f *arg2, s32 arg3) {
    Vec3f sp = *arg0;
    f32 t;
    s16 k = arg3;
    s32 sum = k + ((k * (k - 1)) / 2);
    t = sp.x / (f32) ((s16) sum);
    arg2->x = t;
    arg1->x = t * (f32) arg3;
    arg2->x = -arg2->x;
    t = sp.y / (f32) ((s16) sum);
    arg2->y = t;
    arg1->y = t * (f32) arg3;
    arg2->y = -arg2->y;
    t = sp.z / (f32) ((s16) sum);
    arg2->z = t;
    arg1->z = t * (f32) arg3;
    arg2->z = -arg2->z;
}


void dm09_sp_calc_as(sp_v3 *arg0, sp_v3 *arg1, sp_v3 *arg2, s16 arg3) {
  sp_v3 sp = *arg0;
  s32 sum = arg3 + ((arg3 * (arg3 - 1)) / 2);
  arg1->x = (arg2->x = ((float) sp.x) / ((f32) ((s16) sum)));
  arg1->y = (arg2->y = sp.y / ((f32) ((s16) sum)));
  arg1->z = (arg2->z = sp.z / ((f32) ((s16) sum)));
}

void dm09_pos_add(void *arg0, void *arg1, void *arg2) {
    struct { s8 p[0x4]; f32 v; } *fa_arg0_4;
    struct { s8 p[0x8]; f32 v; } *fa_arg0_8;
    struct { s8 p[0x4]; f32 v; } *fa_arg1_4;
    struct { s8 p[0x8]; f32 v; } *fa_arg1_8;
    fa_arg1_8 = (void *)arg1;
    fa_arg1_4 = (void *)arg1;
    fa_arg0_8 = (void *)arg0;
    fa_arg0_4 = (void *)arg0;
    M2C_FIELD(arg0, f32 *, 0) = (f32) (M2C_FIELD(arg0, f32 *, 0) + M2C_FIELD(arg1, f32 *, 0));
    M2C_FIELD(arg1, f32 *, 0) = (f32) (M2C_FIELD(arg1, f32 *, 0) + M2C_FIELD(arg2, f32 *, 0));
    fa_arg0_4->v = (f32) (fa_arg0_4->v + fa_arg1_4->v);
    fa_arg1_4->v = (f32) (fa_arg1_4->v + M2C_FIELD(arg2, f32 *, 4));
    fa_arg0_8->v = (f32) (fa_arg0_8->v + fa_arg1_8->v);
    fa_arg1_8->v = (f32) (fa_arg1_8->v + M2C_FIELD(arg2, f32 *, 8));
}

void dm09_round_set();
void dm09_round_set(PLW *wk) {
    PLW *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 6, 0));
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))dm09_00_move_0016C440;
        temp_v0->disp_on = 0;
        temp_v0->timer = 0;
        temp_v0->timer2 = 0;
        temp_v0->unk_020 = 0;
        temp_v0->unk_023 = 0;
        temp_v0->unk_022 = 0;
        temp_v0->disp_flags = 0;
    }
}

typedef struct { f32 x, y, z; } V3x;
typedef struct { s32 a; s8 b; s8 pad; s16 c; s16 d; s16 pad2; f32 f[3]; f32 g[3]; } RCT;
extern u8 model_work[];
extern RCT dm09_round_common_tbl00[];
static void round_common_set(s32 a0, s32 a1) {
    s32 i = 0;
    RCT *t = dm09_round_common_tbl00;
    PLW *wk = (PLW *)a0;
    PLW *w;
    for (; (u32)(s8)i < 7U; ) {
        w = (PLW *)Pull_work(0, 6, 0);
        if (w == 0) return;
        w->move = (void (*)(PLW *))dm09_00_move_0016C440;
        w->disp_on = 0;
        w->unk_020 = t->b;
        w->vel_x = t->a;
        w->timer = t->c;
        w->timer2 = t->d;
        *(V3x *)&w->pos3d_x = *(V3x *)t->f;
        *(V3x *)&w->unk_070 = *(V3x *)t->g;
        w->unk_023 = i;
        w->unk_022 = 0;
        w->disp_flags = 1;
        t++;
        w->model_id = w->vel_x;
        w->model = model_work + 0x60;
        w->owner = wk;
        w->unk_08F = 0x78;
        i = (s8)(i + 1);
    }
}

static void round_etc_set(void *arg0, s32 arg1) {
    round_etc_set_sub(arg0, (arg1 & 0xFF) + 0xA);
    if (arg1 == 0) {
        round_etc_set_sub(arg0, Sys->unk_03B[0xC6] + 1);
    }
}

extern u8 dm09_round_etc_tbl00[];
static void round_etc_set_sub(void *arg0, s32 arg1) {
    PLW *w;

    w = (PLW *)Pull_work(0, 6, 0);
    if (w == 0) return;
    w->move = (void (*)(PLW *))dm09_00_move_0016C440;
    w->disp_on = 0;
    w->unk_020 = 0xA;
    w->vel_x = arg1;
    w->timer = 0x23;
    w->timer2 = 0x3C;
    *(V3x *)&w->pos3d_x = *(V3x *)(dm09_round_etc_tbl00 + 0);
    *(V3x *)((u8 *)w + 0x48) = *(V3x *)(dm09_round_etc_tbl00 + 0xC);
    *(V3x *)&w->unk_070 = *(V3x *)(dm09_round_etc_tbl00 + 0x18);
    w->unk_023 = 0;
    w->unk_022 = 0;
    w->disp_flags = 1;
    w->model_id = w->vel_x;
    w->model = model_work + 0x60;
    w->owner = (PLW *)arg0;
    w->unk_08F = 0x5F;

    w = (PLW *)Pull_work(0, 6, 0);
    if (w == 0) return;
    w->move = (void (*)(PLW *))dm09_00_move_0016C440;
    w->disp_on = 0;
    w->unk_020 = 5;
    w->vel_x = arg1;
    w->timer = 0x3C;
    w->timer2 = 0x3D;
    *(V3x *)&w->pos3d_x = *(V3x *)(dm09_round_etc_tbl00 + 0x24);
    *(V3x *)&w->unk_070 = *(V3x *)&w->pos3d_x;
    w->unk_023 = 0;
    w->unk_022 = 0;
    w->color_b_bits = 0;
    w->color_g_bits = 0;
    w->color_r_bits = 0;
    w->disp_flags = 0x401;
    w->model_id = w->vel_x;
    w->model = model_work + 0x60;
    w->owner = (PLW *)arg0;
    w->unk_08F = 0x5F;

    w = (PLW *)Pull_work(0, 6, 0);
    if (w == 0) return;
    w->move = (void (*)(PLW *))dm09_00_move_0016C440;
    w->disp_on = 0;
    w->unk_020 = 0xB;
    w->vel_x = arg1;
    w->timer = 0x23;
    w->timer2 = 0x37;
    *(V3x *)&w->pos3d_x = *(V3x *)(dm09_round_etc_tbl00 + 0x30);
    *(V3x *)((u8 *)w + 0x48) = *(V3x *)(dm09_round_etc_tbl00 + 0x3C);
    *(V3x *)&w->unk_070 = *(V3x *)(dm09_round_etc_tbl00 + 0x48);
    w->unk_023 = 0;
    w->unk_022 = 0;
    w->disp_flags = 0x31;
    w->model_id = w->vel_x;
    w->model = model_work + 0x60;
    w->alpha_bits = 0x3F800000;
    w->owner = (PLW *)arg0;
    w->unk_08F = 0x5A;
}

void dm09_fight_set();
void dm09_fight_set(PLW *wk) {
    PLW *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 6, 0));
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))dm09_00_move_0016C440;
        temp_v0->disp_on = 0;
        temp_v0->timer = 0;
        temp_v0->timer2 = 0;
        temp_v0->unk_020 = 2;
        temp_v0->unk_023 = 0;
        temp_v0->unk_022 = 0;
        temp_v0->disp_flags = 0;
    }
}

extern u8 model_work[];
extern u8 dm09_round_common_tbl01[];
static void fight_common_set(PLW *wk) {
    struct { s8 p[0x1c]; s16 v; } *fa_temp_v0_1C;
    struct { s8 p[0x1e]; s16 v; } *fa_temp_v0_1E;
    struct { s8 p[0x20]; s8 v; } *fa_temp_v0_20;
    struct { s8 p[0x22]; s8 v; } *fa_temp_v0_22;
    struct { s8 p[0x23]; s8 v; } *fa_temp_v0_23;
    struct { s8 p[0x28]; s32 v; } *fa_temp_v0_28;
    struct { s8 p[0x48]; s32 v; } *fa_temp_v0_48;
    struct { s8 p[0x4c]; s32 v; } *fa_temp_v0_4C;
    struct { s8 p[0x50]; s32 v; } *fa_temp_v0_50;
    struct { s8 p[0x64]; s32 v; } *fa_temp_v0_64;
    struct { s8 p[0x68]; s32 v; } *fa_temp_v0_68;
    struct { s8 p[0x6c]; s32 v; } *fa_temp_v0_6C;
    struct { s8 p[0x88]; s16 v; } *fa_temp_v0_88;
    struct { s8 p[0x8f]; s8 v; } *fa_temp_v0_8F;
    struct { s8 p[0x90]; s32 v; } *fa_temp_v0_90;
    struct { s8 p[0x2]; s8 v; } *fa_temp_v0_2;
    s32 i;
    u8 *var_s1;
    s32 t;
    void *temp_v0;

    var_s1 = dm09_round_common_tbl01;
    for (i = 0; t = (s8)i, (u32)t < 3U; i = (s8)(i + 1)) {
        temp_v0 = (void *) (Pull_work(0, 6, 0));
        fa_temp_v0_2 = (void *)temp_v0;
        fa_temp_v0_90 = (void *)temp_v0;
        fa_temp_v0_8F = (void *)temp_v0;
        fa_temp_v0_88 = (void *)temp_v0;
        fa_temp_v0_6C = (void *)temp_v0;
        fa_temp_v0_68 = (void *)temp_v0;
        fa_temp_v0_64 = (void *)temp_v0;
        fa_temp_v0_50 = (void *)temp_v0;
        fa_temp_v0_4C = (void *)temp_v0;
        fa_temp_v0_48 = (void *)temp_v0;
        fa_temp_v0_28 = (void *)temp_v0;
        fa_temp_v0_23 = (void *)temp_v0;
        fa_temp_v0_22 = (void *)temp_v0;
        fa_temp_v0_20 = (void *)temp_v0;
        fa_temp_v0_1E = (void *)temp_v0;
        fa_temp_v0_1C = (void *)temp_v0;
        if (temp_v0 == 0) {
            return;
        }
        M2C_FIELD(temp_v0, void (**)(), 0x10) = dm09_00_move_0016C440;
        fa_temp_v0_2->v = 0;
        fa_temp_v0_20->v = *(s8 *)(var_s1 + 4);
        fa_temp_v0_90->v = *(s32 *)var_s1;
        fa_temp_v0_1C->v = *(s16 *)(var_s1 + 6);
        fa_temp_v0_1E->v = *(s16 *)(var_s1 + 8);
        *(V3x *)((u8 *)temp_v0 + 0x30) = *(V3x *)(var_s1 + 0xC);
        *(V3x *)((u8 *)temp_v0 + 0x70) = *(V3x *)(var_s1 + 0x18);
        fa_temp_v0_23->v = 0;
        fa_temp_v0_22->v = 0;
        fa_temp_v0_88->v = (s16) fa_temp_v0_90->v;
        M2C_FIELD(temp_v0, u8 **, 0x2C) = (u8 *) (model_work + 0x60);
        M2C_FIELD(temp_v0, PLW **, 0x18) = wk;
        switch (t) {
        case 0:
            fa_temp_v0_8F->v = 0x14;
            fa_temp_v0_28->v = 1;
            break;
        case 1:
            fa_temp_v0_28->v = 0x401;
            fa_temp_v0_6C->v = 0;
            fa_temp_v0_68->v = 0;
            fa_temp_v0_64->v = 0;
            fa_temp_v0_8F->v = 0xF;
            break;
        case 2:
            fa_temp_v0_8F->v = 0x19;
            fa_temp_v0_28->v = 0x411;
            fa_temp_v0_48->v = 0x3F800000;
            fa_temp_v0_4C->v = 0x3F800000;
            fa_temp_v0_50->v = 0;
            fa_temp_v0_64->v = 0x3F800000;
            fa_temp_v0_68->v = 0x3F800000;
            fa_temp_v0_6C->v = 0x3F800000;
            fa_temp_v0_22->v = 1;
            break;
        }
        var_s1 += 0x24;
    }
}

void dm09_result_set();
void dm09_result_set(PLW *wk) {
    s8 temp_a0;
    PLW *temp_v0;

    temp_a0 = Sys->unk_03B[0xE0];
    if ((temp_a0 != 1) && (temp_a0 != 4) && (temp_a0 != 5)) {
        temp_v0 = (void *) (Pull_work(0, 6, 0));
        if (temp_v0 != 0) {
            temp_v0->move = (void (*)(PLW *))dm09_00_move_0016C440;
            temp_v0->disp_on = 0;
            temp_v0->timer = 0;
            temp_v0->timer2 = 0;
            temp_v0->unk_020 = 4;
            temp_v0->unk_021 = (s8) wk;
            temp_v0->unk_023 = 0;
            temp_v0->unk_022 = 0;
            temp_v0->disp_flags = 0;
        }
    }
}

extern u8 dm09_judgement_etc_tbl00[];
static void judgement_etc_set_sub(s32 arg0, s32 arg1) {
    PLW *w;

    w = (PLW *)Pull_work(0, 6, 0);
    if (w == 0) return;
    w->move = (void (*)(PLW *))dm09_00_move_0016C440;
    w->disp_on = 0;
    w->unk_020 = 0xA;
    w->vel_x = arg1;
    w->timer = 1;
    w->timer2 = 0x19;
    *(V3x *)&w->pos3d_x = *(V3x *)(dm09_judgement_etc_tbl00 + 0);
    *(V3x *)((u8 *)w + 0x48) = *(V3x *)(dm09_judgement_etc_tbl00 + 0xC);
    *(V3x *)&w->unk_070 = *(V3x *)(dm09_judgement_etc_tbl00 + 0x18);
    w->unk_023 = 0;
    w->unk_022 = 0;
    w->disp_flags = 1;
    w->model_id = w->vel_x;
    w->model = model_work + 0x60;
    w->owner = (PLW *)arg0;
    w->unk_08F = 0x28;

    w = (PLW *)Pull_work(0, 6, 0);
    if (w == 0) return;
    w->move = (void (*)(PLW *))dm09_00_move_0016C440;
    w->disp_on = 0;
    w->unk_020 = 5;
    w->vel_x = arg1;
    w->timer = 1;
    w->timer2 = 0x19;
    *(V3x *)&w->pos3d_x = *(V3x *)(dm09_judgement_etc_tbl00 + 0x24);
    *(V3x *)&w->unk_070 = *(V3x *)&w->pos3d_x;
    w->unk_023 = 0;
    w->unk_022 = 0;
    w->color_b_bits = 0;
    w->color_g_bits = 0;
    w->color_r_bits = 0;
    w->disp_flags = 0x401;
    w->model_id = w->vel_x;
    w->model = model_work + 0x60;
    w->owner = (PLW *)arg0;
    w->unk_08F = 0x28;

    w = (PLW *)Pull_work(0, 6, 0);
    if (w == 0) return;
    w->move = (void (*)(PLW *))dm09_00_move_0016C440;
    w->disp_on = 0;
    w->unk_020 = 0xD;
    w->vel_x = arg1;
    w->timer = 1;
    w->timer2 = 0x14;
    *(V3x *)&w->pos3d_x = *(V3x *)(dm09_judgement_etc_tbl00 + 0x30);
    *(V3x *)((u8 *)w + 0x48) = *(V3x *)(dm09_judgement_etc_tbl00 + 0x3C);
    *(V3x *)&w->unk_070 = *(V3x *)(dm09_judgement_etc_tbl00 + 0x48);
    w->unk_023 = 0;
    w->unk_022 = 0;
    w->disp_flags = 0x31;
    w->model_id = w->vel_x;
    w->model = model_work + 0x60;
    w->alpha_bits = 0x3F800000;
    w->owner = (PLW *)arg0;
    w->unk_08F = 0x14;
}

extern u8 model_work[];
extern u8 dm09_ko_cube_tbl00[];
static void dm09_ko_cube_set(PLW *wk) {
    struct { s8 p[0x1c]; s16 v; } *fa_temp_v0_1C;
    struct { s8 p[0x1e]; s16 v; } *fa_temp_v0_1E;
    struct { s8 p[0x20]; s8 v; } *fa_temp_v0_20;
    struct { s8 p[0x21]; u8 v; } *fa_temp_v0_21;
    struct { s8 p[0x22]; s8 v; } *fa_temp_v0_22;
    struct { s8 p[0x23]; s8 v; } *fa_temp_v0_23;
    struct { s8 p[0x28]; s32 v; } *fa_temp_v0_28;
    struct { s8 p[0x88]; s16 v; } *fa_temp_v0_88;
    struct { s8 p[0x8f]; s8 v; } *fa_temp_v0_8F;
    struct { s8 p[0x90]; s32 v; } *fa_temp_v0_90;
    struct { s8 p[0x2]; s8 v; } *fa_temp_v0_2;
    s8 i;
    u8 *var_s1;
    void *temp_v0;

    var_s1 = dm09_ko_cube_tbl00;
    for (i = 0; (u32)i < 7U; i++) {
        temp_v0 = (void *) (Pull_work(0, 6, 0));
        fa_temp_v0_2 = (void *)temp_v0;
        fa_temp_v0_90 = (void *)temp_v0;
        fa_temp_v0_8F = (void *)temp_v0;
        fa_temp_v0_88 = (void *)temp_v0;
        fa_temp_v0_28 = (void *)temp_v0;
        fa_temp_v0_23 = (void *)temp_v0;
        fa_temp_v0_22 = (void *)temp_v0;
        fa_temp_v0_21 = (void *)temp_v0;
        fa_temp_v0_20 = (void *)temp_v0;
        fa_temp_v0_1E = (void *)temp_v0;
        fa_temp_v0_1C = (void *)temp_v0;
        if (temp_v0 == 0) {
            return;
        }
        M2C_FIELD(temp_v0, void (**)(), 0x10) = dm09_00_move_0016C440;
        fa_temp_v0_2->v = 0;
        fa_temp_v0_23->v = 0;
        fa_temp_v0_22->v = 0;
        fa_temp_v0_20->v = 7;
        fa_temp_v0_90->v = 0x14;
        fa_temp_v0_21->v = *((u8 *)wk + 0x21);
        fa_temp_v0_1C->v = *(s16 *)var_s1;
        fa_temp_v0_1E->v = *(s16 *)(var_s1 + 0x10);
        *(V3x *)((u8 *)temp_v0 + 0x30) = *(V3x *)(var_s1 + 4);
        *(V3x *)((u8 *)temp_v0 + 0x70) = *(V3x *)(var_s1 + 0x14);
        fa_temp_v0_28->v = 1;
        fa_temp_v0_88->v = (s16) fa_temp_v0_90->v;
        M2C_FIELD(temp_v0, u8 **, 0x2C) = (u8 *) (model_work + 0x60);
        M2C_FIELD(temp_v0, PLW **, 0x18) = wk;
        if (fa_temp_v0_21->v != 0) {
            fa_temp_v0_8F->v = 0x46;
        } else {
            fa_temp_v0_8F->v = 0x6E;
        }
        var_s1 += 0x20;
    }
}

typedef struct { f32 x, y, z; } KoV3;
extern u8 dm09_ko_etc_tbl00[];
static void dm09_ko_etc_set(PLW *wk) {
    s8 i;
    u8 *tbl;
    PLW *w;
    s32 k;

    tbl = dm09_ko_etc_tbl00;
    for (i = 0; k = i, (u32)k < 3U; i++) {
        w = (void *)(Pull_work(0, 6, 0));
        if (w == 0) {
            return;
        }
        w->move = (void (*)(PLW *))dm09_00_move_0016C440;
        w->disp_on = 0;
        w->unk_023 = 0;
        w->unk_022 = 0;
        w->unk_020 = M2C_FIELD(tbl, s8 *, 4);
        w->vel_x = M2C_FIELD(tbl, s32 *, 0);
        *(u8 *)&w->unk_021 = *(u8 *)&wk->unk_021;
        w->timer = M2C_FIELD(tbl, s16 *, 6);
        w->timer2 = M2C_FIELD(tbl, s16 *, 0x14);
        *(KoV3 *)&w->pos3d_x = *(KoV3 *)(tbl + 8);
        *(KoV3 *)&w->unk_070 = *(KoV3 *)(tbl + 0x18);
        w->scale_z_bits = 0x3F800000;
        w->scale_y_bits = 0x3F800000;
        w->scale_x_bits = 0x3F800000;
        switch (k) {
        case 0:
            w->disp_flags = 1;
            break;
        case 1:
            w->color_b_bits = 0;
            w->color_g_bits = 0;
            w->color_r_bits = 0;
            w->disp_flags = 0x401;
            break;
        case 2:
            w->disp_flags = 0x11;
            break;
        }
        w->model_id = w->vel_x;
        w->model = model_work + 0x60;
        w->owner = wk;
        w->unk_08F = 0x6E;
        tbl += 0x24;
    }
}

extern u8 dm09_ko_etc_tbl01[];
static void dm09_dko_etc_set(PLW *wk) {
    s32 i = 0;
    u8 *t = dm09_ko_etc_tbl01;
    s32 j;
    PLW *w;
    for (; (j = (s8)i) < 2; ) {
        w = (PLW *)Pull_work(0, 6, 0);
        if (w == 0) return;
        w->move = (void (*)(PLW *))dm09_00_move_0016C440;
        w->disp_on = 0;
        w->unk_023 = 0;
        w->unk_022 = 0;
        w->unk_020 = *(s8 *)(t + 4);
        w->vel_x = *(s32 *)t;
        w->unk_021 = *((u8 *)wk + 0x21);
        w->timer = *(s16 *)(t + 6);
        w->timer2 = *(s16 *)(t + 0x14);
        *(V3x *)&w->pos3d_x = *(V3x *)(t + 8);
        *(V3x *)&w->unk_070 = *(V3x *)(t + 0x18);
        *(f32 *)((u8 *)w + 0x48) = 0.0f;
        *(f32 *)((u8 *)w + 0x4C) = 1.0f;
        *(f32 *)((u8 *)w + 0x50) = 1.0f;
        switch (j) {
        case 0:
            w->disp_flags = 0x11;
            break;
        case 1:
            w->color_b_bits = 0;
            w->color_g_bits = 0;
            w->color_r_bits = 0;
            w->disp_flags = 0x411;
            break;
        }
        w->model_id = w->vel_x;
        w->model = model_work + 0x60;
        w->owner = wk;
        w->unk_08F = 0x46;
        t += 0x24;
        i = (s8)(i + 1);
    }
    {
    u8 *t2 = dm09_ko_etc_tbl00;
    s32 j2;
    s32 i2 = 0;
    for (; (j2 = (s8)i2) < 2; ) {
        w = (PLW *)Pull_work(0, 6, 0);
        if (w == 0) return;
        w->move = (void (*)(PLW *))dm09_00_move_0016C440;
        w->disp_on = 0;
        w->unk_023 = 0;
        w->unk_022 = 0;
        w->unk_020 = *(s8 *)(t2 + 4);
        w->vel_x = *(s32 *)t2;
        w->unk_021 = *((u8 *)wk + 0x21);
        w->timer = *(s16 *)(t2 + 6);
        w->timer2 = *(s16 *)(t2 + 0x14);
        *(V3x *)&w->pos3d_x = *(V3x *)(t2 + 8);
        *(V3x *)&w->unk_070 = *(V3x *)(t2 + 0x18);
        *(f32 *)((u8 *)w + 0x48) = 0.75f;
        *(f32 *)((u8 *)w + 0x4C) = 0.75f;
        *(f32 *)((u8 *)w + 0x50) = 1.0f;
        switch (j2) {
        case 0:
            w->disp_flags = 0x11;
            break;
        case 1:
            w->color_b_bits = 0;
            w->color_g_bits = 0;
            w->color_r_bits = 0;
            w->disp_flags = 0x411;
            break;
        }
        w->model_id = w->vel_x;
        w->model = model_work + 0x60;
        w->owner = wk;
        w->unk_08F = 0x46;
        t2 += 0x24;
        i2 = (s8)(i2 + 1);
    }
    }
}

typedef struct { s16 a; s16 pad; V3x sc; V3x pos; s16 b; s16 pad2; V3x g; } DCT;
extern DCT dm09_dt_cube_tbl00[];
static void dm09_dt_cube_set(PLW *wk) {
    s32 i = 0;
    DCT *t = dm09_dt_cube_tbl00;
    PLW *w;
    for (; (u32)(s8)i < 7U; ) {
        w = (PLW *)Pull_work(0, 6, 0);
        if (w == 0) return;
        w->move = (void (*)(PLW *))dm09_00_move_0016C440;
        w->disp_on = 0;
        w->unk_023 = 0;
        w->unk_022 = 0;
        w->unk_020 = 0xA;
        w->vel_x = 0x14;
        *(u8 *)&w->unk_021 = *(u8 *)&wk->unk_021;
        w->timer = t->a;
        w->timer2 = t->b;
        *(V3x *)&w->pos3d_x = t->pos;
        *(V3x *)&w->scale_x = t->sc;
        *(V3x *)&w->unk_070 = t->g;
        w->disp_flags = 0x11;
        t++;
        w->model_id = w->vel_x;
        w->model = model_work + 0x60;
        w->owner = wk;
        w->unk_08F = 0x5A;
        i = (s8)(i + 1);
    }
}

static void dt_etc_set(s32 a0, u8 a1) {
    dt_etc_set_sub((void *) a0, a1 + 0x12);
}

typedef struct { f32 x, y, z; } V3f;
extern u8 model_work[];
extern V3f dm09_dt_etc_tbl00[];
static void dt_etc_set_sub(void *arg0, s32 arg1) {
    PLW *temp_v0;
    PLW *temp_v0_2;
    PLW *temp_v0_3;

    temp_v0 = (PLW *)Pull_work(0, 6, 0);
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))dm09_00_move_0016C440;
        temp_v0->disp_on = 0;
        temp_v0->unk_020 = 0xA;
        temp_v0->vel_x = arg1;
        temp_v0->timer = 0x14;
        temp_v0->timer2 = 0x23;
        *(V3f *)&temp_v0->pos3d_x = dm09_dt_etc_tbl00[0];
        *(V3f *)&temp_v0->scale_x = dm09_dt_etc_tbl00[1];
        *(V3f *)&temp_v0->unk_070 = dm09_dt_etc_tbl00[2];
        temp_v0->unk_023 = 0;
        temp_v0->unk_022 = 0;
        temp_v0->disp_flags = 1;
        temp_v0->model_id = (s16)temp_v0->vel_x;
        temp_v0->model = model_work + 0x60;
        temp_v0->owner = arg0;
        temp_v0->unk_08F = 0x5A;
        temp_v0_2 = (PLW *)Pull_work(0, 6, 0);
        if (temp_v0_2 != 0) {
            temp_v0_2->move = (void (*)(PLW *))dm09_00_move_0016C440;
            temp_v0_2->disp_on = 0;
            temp_v0_2->unk_020 = 7;
            temp_v0_2->vel_x = arg1;
            temp_v0_2->timer = 0x1E;
            temp_v0_2->timer2 = 0x23;
            *(V3f *)&temp_v0_2->pos3d_x = dm09_dt_etc_tbl00[3];
            *(V3f *)&temp_v0_2->unk_070 = dm09_dt_etc_tbl00[4];
            temp_v0_2->unk_023 = 0;
            temp_v0_2->unk_022 = 0;
            temp_v0_2->color_b_bits = 0;
            temp_v0_2->color_g_bits = 0;
            temp_v0_2->color_r_bits = 0;
            temp_v0_2->disp_flags = 0x401;
            temp_v0_2->model_id = (s16)temp_v0_2->vel_x;
            temp_v0_2->model = model_work + 0x60;
            temp_v0_2->owner = arg0;
            temp_v0_2->unk_08F = 0x5A;
            temp_v0_3 = (PLW *)Pull_work(0, 6, 0);
            if (temp_v0_3 != 0) {
                temp_v0_3->move = (void (*)(PLW *))dm09_00_move_0016C440;
                temp_v0_3->disp_on = 0;
                temp_v0_3->unk_020 = 0xC;
                temp_v0_3->vel_x = arg1;
                temp_v0_3->timer = 0xF;
                temp_v0_3->timer2 = 0x23;
                *(V3f *)&temp_v0_3->pos3d_x = dm09_dt_etc_tbl00[5];
                *(V3f *)&temp_v0_3->scale_x = dm09_dt_etc_tbl00[6];
                *(V3f *)&temp_v0_3->unk_070 = dm09_dt_etc_tbl00[7];
                temp_v0_3->unk_023 = 0;
                temp_v0_3->unk_022 = 0;
                temp_v0_3->disp_flags = 0x31;
                temp_v0_3->model_id = (s16)temp_v0_3->vel_x;
                temp_v0_3->model = model_work + 0x60;
                temp_v0_3->alpha = 1.0f;
                temp_v0_3->owner = arg0;
                temp_v0_3->unk_08F = 0x5A;
            }
        }
    }
}
