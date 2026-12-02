#include "common.h"
#include "plw.h"
#include "m2c.h"
void action_set();
#include "m2c.h"
static s32 basho_ck3(PLW *arg0, void *arg1);
void mv04_01(PLW *wk, PLW *other);
void mv02_01(PLW *arg0, PLW *arg1);
void mv0c_01();
extern union { u8 v_u8[0xE / 1]; s8 v_s8[0xE / 1]; } foot_yure_t;
static void pet1e_char_set(PLW *arg0, s32 arg1);
static void efct_set_001AEBA0(PLW *wk);
void mv0a_01(void *arg0, M2C_UNK arg1);
static s32 pet1e_hit_stop_ck(void *arg0);
typedef struct { f32 x, y, z; } V3f;
typedef struct { f32 a, b, c, d; } V4f;
extern void (*pet1e_mv03_jmp__168[])();
void pet1e_mv03();
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
void pet1e_die();
void pet1e_set();
s32 Push_work();
void pet1e_ers();
void mv0c_03();
void mv08_03();
s32 ef_char_move();
void mv07_03();

void pet1e_set(PLW *wk) {
    efct_set_001AEBA0(wk);
}

static void pet1e_move(PLW *wk);
struct effect_vec3 { f32 x,y,z; };
struct effect_vec4 { f32 x,y,z,w; };
static void efct_set_001AEBA0(PLW *wk) {
    extern void pet1e_move(PLW *);
    PLW *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        temp_v0->move = pet1e_move;
        temp_v0->owner = wk;
        wk->link = temp_v0;
        temp_v0->char_id = wk->char_id;
        temp_v0->work_status = -1;
        temp_v0->pl_slot = wk->slot;
        temp_v0->is_square = 0;
        temp_v0->obj_prio = wk->obj_prio;
        temp_v0->sort_prio = wk->sort_prio + 1;
        temp_v0->disp_flags = wk->disp_flags;
        *(struct effect_vec4 *)((u8 *)temp_v0 + 0x60) = *(struct effect_vec4 *)((u8 *)wk + 0x60);
        *(struct effect_vec3 *)((u8 *)temp_v0 + 0x48) = *(struct effect_vec3 *)((u8 *)wk + 0x48);
    }
}

extern void (*pet1e_jmp_tbl__48[])();
static void pet1e_move(PLW *wk) {
    PLW *temp_a1;
    PLW *temp_a2;

    temp_a1 = wk->owner;
    temp_a2 = temp_a1->opp;
    wk->disp_flags = temp_a1->disp_flags;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_a1 + 0x60);
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_a1 + 0x48);
    if ((u8) temp_a2->unk_1A3[1] == 0) {
        pet1e_jmp_tbl__48[wk->routine_0](wk);
    }
}

s32 fptosi(f32);
static void pet1e_char_set2(PLW *arg0, s32 arg1);
void pet1e_mov(s32 arg0, s32 arg1, s32 arg2);
void pet1e_int(PLW *wk, PLW *arg1);
void pet1e_int(PLW *wk, PLW *arg1) {
    s32 tmp;
    s16 py;

    wk->routine_0 += 1;
    wk->cd = arg1->cd;
    wk->unk_022 = 0;
    pet1e_char_set2(wk, 3);
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = arg1->disp_prio;
    wk->dir = arg1->dir;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&arg1->pos_fx_x;
    tmp = fptosi(128.0f * wk->scale_y);
    py = wk->pos_y;
    wk->pos_y = py + tmp;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = 4;
    wk->blend_dst = 5;
    M2C_FIELD(arg1, s16 *, 0x3CE) = 0;
    pet1e_mov((s32) wk, (s32) arg1, (s32) py);
}

extern void (*pet1e_mv_jmp__59[])();
s32 special_req_ck();
void pet1e_mov(s32 arg0, s32 arg1, s32 arg2) {
    PLW *other;
    PLW *wk;

    wk = (PLW *)arg0;
    other = (PLW *)arg1;
    if (wk->char_id != other->char_id) {
        wk->disp_on = 0;
        pet1e_ers();
        return;
    }
    if (wk->routine_1 != 6) {
        if (special_req_ck() == 1) {
            return;
        }
    }
    wk->disp_on = other->disp_on;
    if (M2C_FIELD(other, u8 *, 0x18A) == 5) {
        wk->disp_on = 0;
    }
    wk->disp_flags = other->disp_flags;
    *(V4f *)&wk->alpha = *(V4f *)&other->alpha;
    wk->obj_prio = other->obj_prio;
    pet1e_mv_jmp__59[wk->routine_1](wk, other);
}

extern void (*pet1e_mv00_jmp__72[2])();
void pet1e_mv00();
void pet1e_mv00(PLW *wk) {
    pet1e_mv00_jmp__72[wk->routine_2]();
}

static void prio_sub(PLW *wk, s32 unused, s32 arg2);
void mv00_01(PLW *arg0, PLW *arg1);
void mv00_00(void *arg0, void *arg1);
void mv00_00(void *arg0, void *arg1) {
    M2C_FIELD(arg0, s8 *, 6) = (s8) (M2C_FIELD(arg0, s8 *, 6) + 1);
    M2C_FIELD(arg1, s8 *, 0x3C9) = 1;
    M2C_FIELD(arg1, s8 *, 0x3C0) = 0;
    M2C_FIELD(arg0, s8 *, 0xA4) = (s8) M2C_FIELD(arg1, s8 *, 0xA4);
    pet1e_char_set(arg0, 3);
    prio_sub(arg0, (s32) arg1, 1);
    mv00_01(arg0, arg1);
}

void action_set();
static s32 pet1e_ere_ck();
void pet1e_pos_set();
static s32 basho_ck(void *a0, s32 a1, s32 a2);
s8 pl1e_get_dir(void *, M2C_UNK *);
M2C_UNK pl1e_rate_sub(void *, M2C_UNK);
static s32 pet1e_amube_ck();
static s32 pet1e_etwo_ck();
static s32 pet1e_tukamaru_ck();
static s32 pet1e_iru_ck();
static s32 pet1e_siri_ck();
static s32 pet1e_win_ck();
static s32 pet1e_win2_ck();
static s32 pet1e_lose_ck();
static s32 pet1e_app_ck();
static s32 pet1e_foot_ck(PLW *wk, PLW *opp);
void mv00_01(PLW *arg0, PLW *arg1) {
    s32 sp50[4];
    f32 temp_f20;
    s32 temp_s2;

    arg0->dir = (s8) arg1->dir;
    if (arg1->routine_1 == 4) {
        if (arg1->win_pose == 3) {
            arg0->dir = (s8) (arg1->dir ^ 1);
        }
    }
    ef_char_move(arg0);
    if (pet1e_app_ck(arg0, arg1) != 0) return;
    if (pet1e_win_ck(arg0, arg1) != 0) return;
    if (pet1e_win2_ck(arg0, arg1) != 0) return;
    if (pet1e_lose_ck(arg0, arg1) != 0) return;
    if (pet1e_ere_ck(arg0, arg1) != 0) return;
    if (pet1e_amube_ck(arg0, arg1) != 0) return;
    if (pet1e_etwo_ck(arg0, arg1) != 0) return;
    if (pet1e_tukamaru_ck(arg0, arg1) != 0) return;
    if (pet1e_iru_ck(arg0, arg1) != 0) return;
    if (pet1e_siri_ck(arg0, arg1) != 0) return;
    if (pet1e_foot_ck(arg0, arg1) != 0) return;
    if (basho_ck(arg0, (s32) arg1, 4) == 0) {
        pet1e_pos_set(arg0, arg1, sp50, 4);
        arg0->unk_022 = pl1e_get_dir((u8 *)arg0 + 0x3C, sp50);
        pl1e_rate_sub(arg0, 0x78);
    }
    temp_s2 = arg0->pos_x - arg1->pos_x;
    temp_f20 = arg0->scale_x;
    if ((temp_s2 <= (s16) (s32)(96.0f * temp_f20)) && (temp_s2 >= (s16) (s32)(-96.0f * temp_f20))) {
    } else {
        action_set(arg0, 2);
        arg1->unk_3C9 = 0;
    }
}

extern void (*pet1e_mv01_jmp__117[2])();
void pet1e_mv01();
void pet1e_mv01(PLW *wk) {
    pet1e_mv01_jmp__117[wk->routine_2]();
}

void mv01_01(PLW *wk, void *arg1);
PLW *pshl1e_set(PLW *, M2C_UNK, M2C_UNK);
extern struct { s32 f0; s32 f1; } mv01_00_rate_t[];
void mv01_00(PLW *arg0, PLW *arg1);
void mv01_00(PLW *arg0, PLW *arg1) {
    s32 rate_idx;

    arg0->routine_2 += 1;
    arg0->dir = arg1->dir;
    pet1e_char_set(arg0, 0xB);
    arg0->link = pshl1e_set(arg0, 0, 0);
    CpSnd_pl_vo_Req(arg1, 0x29);
    pl_rate_clr(arg0);

    rate_idx = arg0->pal_id;
    arg0->vel_x = mv01_00_rate_t[rate_idx].f0;
    arg0->vel_y = mv01_00_rate_t[arg0->pal_id].f1;

    if (arg0->dir != 0) {
        arg0->vel_x = -arg0->vel_x;
    }
    mv01_01(arg0, arg1);
}

void mv01_01(PLW *wk, void *arg1) {
    s16 temp_a0;

    if (pet1e_hit_stop_ck(wk) == 0) {
        ef_char_move(wk);
        pl_rate_add(wk);
        temp_a0 = M2C_FIELD(arg1, s16 *, 0x20E);
        if (temp_a0 >= wk->pos_y) {
            wk->pos_y = temp_a0;
            action_set(wk, 2);
        }
    }
}

extern void (*pet1e_mv02_jmp__137[2])();
void pet1e_mv02();
void pet1e_mv02(void *arg0, M2C_UNK arg1) {
    if (pet1e_ere_ck() == 0) {
        pet1e_mv02_jmp__137[M2C_FIELD(arg0, s8 *, 6)](arg0, arg1);
    }
}

void mv02_00();
void mv02_00(void *arg0, void *arg1) {
    M2C_FIELD(arg0, s8 *, 6) = (s8) (M2C_FIELD(arg0, s8 *, 6) + 1);
    pet1e_char_set(arg0, 3);
    M2C_FIELD(arg1, s8 *, 0x3C6) = 0;
    mv02_01(arg0, arg1);
}

void mv02_01(PLW *arg0, PLW *arg1) {
    s32 sp60[4];
    f32 temp_f20;
    s32 temp_s3;
    s8 *flag;

    ef_char_move(arg0);
    pet1e_pos_set(arg0, arg1, sp60, 4);
    arg0->unk_022 = pl1e_get_dir((u8 *)arg0 + 0x3C, sp60);
    flag = (s8 *)&arg1->unk_3C0 + 6;
    if (*flag == 0) {
        pl1e_rate_sub(arg0, 0x78);
    } else {
        pl1e_rate_sub(arg0, 0x12C);
    }
    if (*flag == 0) {
        temp_f20 = arg0->scale_x;
        temp_s3 = arg0->pos_x - arg1->pos_x;
        if ((temp_s3 > (s16) (s32)(80.0f * temp_f20)) || (temp_s3 < (s16) (s32)(-80.0f * temp_f20))) {
            *flag = 1;
            pet1e_char_set(arg0, 6);
            if ((arg0->unk_022 - 0x10) > 0) {
                arg0->dir = 0;
            } else {
                arg0->dir = 1;
            }
        }
    }
    if (basho_ck(arg0, (s32) arg1, 4) != 0) {
        action_set(arg0, 0);
    }
}

void pet1e_mv03(PLW *wk) {
    pet1e_mv03_jmp__168[wk->routine_2]();
}

void mv03_01(void *arg0, void *arg1);
extern struct { s32 f0; s32 f1; s32 f2; s32 f3; } mv03_00_rate_t[];
void mv03_00(PLW *arg0, void *arg1);
void mv03_00(PLW *arg0, void *arg1) {
    arg0->routine_2 += 1;
    arg0->dir = M2C_FIELD(arg1, s8 *, 0xA4);
    pet1e_char_set(arg0, 9);
    arg0->vel_x = mv03_00_rate_t[(*(&arg0->pal_id + (0)))].f0;
    arg0->acc_x = mv03_00_rate_t[(*(&arg0->pal_id + (0)))].f1;
    arg0->vel_y = mv03_00_rate_t[(*(&arg0->pal_id + (0)))].f2;
    arg0->acc_y = mv03_00_rate_t[(*(&arg0->pal_id + (0)))].f3;
    if (arg0->dir != 0) {
        arg0->vel_x = -arg0->vel_x;
        arg0->acc_x = -arg0->acc_x;
    }
    arg0->unk_021 = (*(&arg0->pal_id + (0)));
    arg0->link = pshl1e_set(arg0, 1, 0);
    CpSnd_wk_vo_Req(arg0, 0x2A);
    CpSnd_wk_vo_Req(arg0, 0x2B);
    mv03_01(arg0, arg1);
}

static s32 pet1e_hit_ck(void *arg0);
extern u8 mv03_time_t[3];
void mv03_01(void *arg0, void *arg1) {
    ef_char_move(arg0);
    pl_rate_add(arg0);
    if (pet1e_hit_ck(arg0) == 1) {
        M2C_FIELD(arg0, s8 *, 6) = (s8) (M2C_FIELD(arg0, s8 *, 6) + 1);
        pet1e_char_set(arg0, 0xA);
        pl_rate_clr(arg0);
        if (M2C_FIELD(arg0, s8 *, 0xA4) == 0) {
            M2C_FIELD(arg0, s8 *, 0x22) = 4;
        } else {
            M2C_FIELD(arg0, s8 *, 0x22) = 0x1C;
        }
        M2C_FIELD(arg0, s16 *, 0x1C) = (s16) mv03_time_t[M2C_FIELD(arg0, s8 *, 0x25)];
        M2C_FIELD(arg0, s16 *, 0x1E) = 0x14;
        M2C_FIELD(arg1, s16 *, 0x3CA) = 0x14;
        return;
    }
    if (pet1e_hit_ck(arg0) == -1) {
        action_set(arg0, 2);
    }
    if (M2C_FIELD(arg0, s32 *, 0x94) >= 0) {
        action_set(arg0, 2);
    }
}

void mv03_02(PLW *wk, PLW *other);
void mv03_02(PLW *wk, PLW *other) {
    union {
        V3f f;
        s16 h[6];
    } pos;
    PLW *opp;
    s8 d;

    opp = other->opp;
    ef_char_move(wk);
    if (wk->timer2-- == 0) {
        wk->timer2 = 1;
        pos.f = *(V3f *)&opp->pos_fx_x;
        pos.h[3] += (s16)(64.0f * wk->scale_y);
        wk->unk_022 = pl1e_get_dir((u8 *)wk + 0x3C, (M2C_UNK *)&pos);
        d = wk->unk_022;
        if ((s8)(-d & 0x1F) - 0x10 < 0) {
            wk->unk_022 = d + 1;
        } else {
            wk->unk_022 = d - 1;
        }
    }
    pl1e_rate_sub(wk, 0x78);
    if (pet1e_hit_ck(wk) != 0) {
        wk->timer2 = 0x14;
        ((s16 *)other->unk_3C0)[5] = 0x14;
        if (wk->dir == 0) {
            wk->unk_022 = 4;
        } else {
            wk->unk_022 = 0x1C;
        }
    }
    switch (((s16 *)other->unk_3C0)[5]) {
    case 0:
        break;
    case 1:
        if ((u8) wk->unk_021 != 0) {
            if (opp->vital < 0) {
                action_set(wk, 2);
                return;
            }
            wk->unk_021 = (u8) wk->unk_021 - 1;
            wk->link = pshl1e_set(wk, 1, 1);
            CpSnd_wk_vo_Req(wk, 0x2B);
        }
    default:
        ((s16 *)other->unk_3C0)[5] -= 1;
        break;
    }
    if (wk->timer-- == 0) {
        action_set(wk, 2);
    }
}

extern void (*pet1e_mv04_jmp__217[])();
void pet1e_mv04();
void pet1e_mv04(void *arg0, void *arg1) {
    if ((M2C_FIELD(arg1, s8 *, 4) != 1) || (M2C_FIELD(arg1, s8 *, 5) != 0)) {
        action_set(arg0, 2);
        return;
    }
    pet1e_mv04_jmp__217[M2C_FIELD(arg0, s8 *, 6)]();
}

void mv04_00(PLW *wk, PLW *other);
void mv04_00(PLW *wk, PLW *other) {
    wk->routine_2 += 1;
    prio_sub(wk, (s32) other, 0);
    wk->dir = other->dir;
    mv04_01(wk, other);
}

extern s16 tomari_pos_t[];
static s32 basho_ck2(void *arg0, s32 arg1, s32 arg2);
void mv04_01(PLW *wk, PLW *other) {
    union {
        V3f f;
        s16 h[6];
    } pos;
    f32 sc;
    s32 x;

    ef_char_move();
    pos.f = *(V3f *)&other->pos_fx_x;
    sc = wk->scale_x;
    x = fptosi((f32)pos.h[1] + (f32)tomari_pos_t[4] * sc);
    if (basho_ck2(wk, x, fptosi((f32)other->ground_y + (f32)tomari_pos_t[5] * sc)) == 0) {
        pet1e_pos_set(wk, other, &pos, 4);
        pos.h[3] = other->ground_y + fptosi((f32)tomari_pos_t[5] * wk->scale_y);
        wk->unk_022 = pl1e_get_dir((u8 *)wk + 0x3C, (M2C_UNK *)&pos);
        pl1e_rate_sub(wk, 0x17C);
    }
    if (other->unk_3C8[0] != 0) {
        wk->routine_2 += 1;
        pet1e_char_set(wk, 7);
    }
}

static s32 pet1e_eye_ck();
void mv04_02(void *arg0, void *arg1);
void mv04_02(void *arg0, void *arg1) {
    u8 *src = (u8 *) arg1;
    u8 *dst = (u8 *) arg0;
    s32 temp_s0;

    ef_char_move();
    *(u8 *) (dst + 0xA4) = *(u8 *) (src + 0x1B6);
    if (pet1e_eye_ck(dst, src) == 0) {
        if (*(s8 *) (src + 0x3C8) == 0) {
            prio_sub((PLW *)dst, (s32)((s32)src), 1);
            action_set(dst, 2);
            return;
        }
        *(s16 *) (dst + 0x3E) = *(s16 *) (src + 0x3E);
        temp_s0 = *(s16 *) (src + 0x42);
        *(s16 *) (dst + 0x42) = (s16) (temp_s0 + fptosi(88.0f * *(f32 *) (dst + 0x4C)));
    }
}

extern void (*pet1e_mv05_jmp__246[])();
void pet1e_mv05();
void pet1e_mv05(void *arg0, void *arg1) {
    if ((M2C_FIELD(arg1, s8 *, 4) != 1) || (M2C_FIELD(arg1, s8 *, 5) != 0)) {
        action_set(arg0, 2);
        return;
    }
    pet1e_mv05_jmp__246[M2C_FIELD(arg0, s8 *, 6)]();
}

void mv05_01(PLW *arg0, PLW *arg1);
void mv05_00(PLW *arg0, PLW *arg1);
void mv05_00(PLW *arg0, PLW *arg1) {
    s32 d;

    arg0->routine_2 += 1;
    prio_sub(arg0, (s32) arg1, 0);
    arg0->dir = arg1->dir;
    arg0->pal_id = arg1->strength;
    arg0->vel_x = 0xC0000;
    arg0->acc_x = -0x20000;
    arg0->vel_y = -0x48000;
    arg0->acc_y = 0;
    d = arg0->pos_y - (s16) (s32)((f32) M2C_FIELD(arg1, s16 *, 0x20E) + 64.0f * arg0->scale_y);
    arg0->vel_y = -((d / 10) << 0x10);
    if (arg0->dir != 0) {
        arg0->vel_x = -arg0->vel_x;
        arg0->acc_x = -arg0->acc_x;
    }
    mv05_01(arg0, arg1);
}

extern s32 mv05_01_rate_t[];
extern s16 mv05_01_time_t[3];
void mv05_01(PLW *arg0, PLW *arg1) {
    f32 temp_f2;
    f32 lim;
    s32 temp_s2;

    ef_char_move(arg0);
    pl_rate_add(arg0);
    temp_s2 = arg1->ground_y;
    temp_f2 = arg0->scale_y;
    lim = temp_s2;
    lim += 64.0f * temp_f2;
    if ((f32) arg0->pos_y <= lim) {
        arg0->pos_y = temp_s2 + fptosi(48.0f * temp_f2);
        arg0->routine_2 += 1;
        pet1e_char_set(arg0, 0xF);
        pl_rate_clr(arg1);
        arg0->vel_x = mv05_01_rate_t[arg0->pal_id];
        if (arg0->dir != 0) {
            arg0->vel_x = -arg0->vel_x;
        }
        arg0->timer = mv05_01_time_t[arg0->pal_id];
        arg0->link = pshl1e_set(arg0, 2, 0);
        CpSnd_wk_vo_Req(arg0, 0x29);
        arg0->unk_08F = 0;
    }
}

void mv05_02(PLW *wk, s32 arg1) {
    u8 temp_v1;
    s16 temp_a0;

    if (pet1e_hit_stop_ck(wk) == 0) {
        ef_char_move(wk);
        temp_v1 = (u8) wk->unk_08F;
        if (temp_v1 != 0) {
            wk->unk_08F = temp_v1 - 1;
            return;
        }
        pl_rate_add_x(wk);
        temp_a0 = wk->timer;
        wk->timer = temp_a0 - 1;
        if (temp_a0 == 0) {
            pl_rate_clr(wk);
            prio_sub(wk, arg1, 1);
            action_set(wk, 2);
            return;
        }
    }
}


extern void (*pet1e_mv06_jmp__280[])();
void pet1e_mv06();
void pet1e_mv06(void *arg0, void *arg1) {
    if ((M2C_FIELD(arg1, s8 *, 4) != 1) || (M2C_FIELD(arg1, s8 *, 5) != 0)) {
        action_set(arg0, 2);
        M2C_FIELD(arg0, s8 *, 2) = 1;
        return;
    }
    pet1e_mv06_jmp__280[M2C_FIELD(arg0, s8 *, 6)]();
}

void mv06_01(PLW *wk, void *arg1);
void mv06_00(void *arg0, void *arg1);
void mv06_00(void *arg0, void *arg1) {
    M2C_FIELD(arg0, s8 *, 6) = (s8) (M2C_FIELD(arg0, s8 *, 6) + 1);
    M2C_FIELD(arg0, s8 *, 0xA4) = (s8) M2C_FIELD(arg1, s8 *, 0xA4);
    pet1e_char_set(arg0, 3);
    pl_rate_clr(arg0);
    M2C_FIELD(arg0, s32 *, 0x94) = 0x60000;
    mv06_01(arg0, arg1);
}

void mv06_01(PLW *wk, void *arg1) {
    f32 temp_f2;
    s32 temp_s1;

    ef_char_move(wk);
    pl_rate_add_y(wk);
    temp_s1 = M2C_FIELD(arg1, s16 *, 0x20E);
    temp_f2 = wk->scale_y;
    if (((f32) temp_s1 + (192.0f * temp_f2)) <= (f32) wk->pos_y) {
        wk->pos_y = temp_s1 + fptosi(208.0f * temp_f2);
        wk->routine_2 += 1;
        wk->disp_on = 0;
    }
}

void mv06_02(void *arg0, void *arg1);
void mv06_02(void *arg0, void *arg1) {
    ef_char_move(arg0);
    if (M2C_FIELD(arg1, s16 *, 0x3C2) == 0) {
        action_set(arg0, 2);
        M2C_FIELD(arg0, s8 *, 2) = 1;
    }
}

extern void (*pet1e_mv07_jmp__306[])();
void pet1e_mv07();
void pet1e_mv07(PLW *wk) {
    pet1e_mv07_jmp__306[wk->routine_2]();
}

void mv07_01(void *arg0, M2C_UNK arg1);
void mv07_00(void *arg0, M2C_UNK arg1);
void mv07_00(void *arg0, M2C_UNK arg1) {
    M2C_FIELD(arg0, s8 *, 6) = (s8) (M2C_FIELD(arg0, s8 *, 6) + 1);
    pet1e_char_set(arg0, 3);
    prio_sub(arg0, arg1, 0);
    mv07_01(arg0, arg1);
}

void mv07_01(void *arg0, M2C_UNK arg1) {
    M2C_UNK sp30[4];

    ef_char_move(arg0);
    pet1e_pos_set(arg0, arg1, sp30, 0);
    M2C_FIELD(arg0, s8 *, 0x22) = pl1e_get_dir((u8 *)arg0 + 0x3C, sp30);
    pl1e_rate_sub(arg0, 0x64);
    if (basho_ck(arg0, arg1, 0) != 0) {
        M2C_FIELD(arg0, s8 *, 6) = (s8) (M2C_FIELD(arg0, s8 *, 6) + 1);
        pet1e_char_set(arg0, 0xC);
    }
}

void mv07_02();
void mv07_02(void *arg0) {
    ef_char_move();
    if (M2C_FIELD(arg0, s8 *, 0xB3) < 0) {
        M2C_FIELD(arg0, s8 *, 6) = (s8) (M2C_FIELD(arg0, s8 *, 6) + 1);
        pet1e_char_set(arg0, 0xE);
    }
}

void mv07_03(PLW *wk) {
    ef_char_move();
}

extern void (*pet1e_mv08_jmp__331[])();
void pet1e_mv08();
void pet1e_mv08(PLW *wk) {
    pet1e_mv08_jmp__331[wk->routine_2]();
}

void mv08_01(void *arg0, M2C_UNK arg1);
void mv08_00(void *arg0, M2C_UNK arg1);
void mv08_00(void *arg0, M2C_UNK arg1) {
    M2C_FIELD(arg0, s8 *, 6) = (s8) (M2C_FIELD(arg0, s8 *, 6) + 1);
    pet1e_char_set(arg0, 3);
    prio_sub(arg0, arg1, 1);
    mv08_01(arg0, arg1);
}

void mv08_01(void *arg0, M2C_UNK arg1) {
    M2C_UNK sp30[4];

    ef_char_move(arg0);
    pet1e_pos_set(arg0, arg1, sp30, 2);
    M2C_FIELD(arg0, s8 *, 0x22) = pl1e_get_dir((u8 *)arg0 + 0x3C, sp30);
    pl1e_rate_sub(arg0, 0x64);
    if (basho_ck(arg0, arg1, 2) != 0) {
        M2C_FIELD(arg0, s8 *, 6) = (s8) (M2C_FIELD(arg0, s8 *, 6) + 1);
        pet1e_char_set(arg0, 0xC);
    }
}

void mv08_02();
void mv08_02(void *arg0) {
    ef_char_move();
    if (M2C_FIELD(arg0, s8 *, 0xB3) < 0) {
        M2C_FIELD(arg0, s8 *, 6) = (s8) (M2C_FIELD(arg0, s8 *, 6) + 1);
        pet1e_char_set(arg0, 0xD);
    }
}

void mv08_03(PLW *wk) {
    ef_char_move();
}

extern void (*pet1e_mv09_jmp__356[])();
void pet1e_mv09();
void pet1e_mv09(PLW *wk) {
    pet1e_mv09_jmp__356[wk->routine_2]();
}

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Mv09Pos;
void mv09_01(PLW *wk, s8 *arg1);
void mv09_00(PLW *wk, void *src);
void mv09_00(PLW *wk, void *src) {
    Mv09Pos pos;

    wk->routine_2 += 1;
    wk->dir = M2C_FIELD(src, s8 *, 0xA4);
    pet1e_char_set(wk, 0xE);
    prio_sub(wk, (s32)src, 1);
    pet1e_pos_set(wk, src, &pos, 6);
    *(Mv09Pos *)((u8 *)wk + 0x3C) = pos;
    mv09_01(wk, src);
}

void mv09_01(PLW *wk, s8 *arg1) {
    s32 t;
    if (Sys->unk_13F[3] == 0) {
        ef_char_move(wk);
        t = (arg1[0xB0] != 0) ^ 1;
        if (t == 1) {
            wk->routine_2 += 1;
            pet1e_char_set(wk, 0x10);
        }
    }
}

void mv09_02(s32 arg0, void *arg1);
void mv09_02(s32 arg0, void *arg1) {
    ef_char_move(arg0);
    if (M2C_FIELD(arg1, s8 *, 0xB0) == 2) {
        action_set(arg0, 2);
    }
}

extern void (*pet1e_mv0a_jmp__379[])();
void pet1e_mv0a();
void pet1e_mv0a(void *arg0, void *arg1) {
    if ((M2C_FIELD(arg1, s8 *, 4) != 1) || (M2C_FIELD(arg1, s8 *, 5) != 0) || (M2C_FIELD(arg1, s8 *, 6) != 0) || (M2C_FIELD(arg1, u8 *, 0x1B7) != 0)) {
        M2C_FIELD(arg1, s16 *, 0x3CE) = 0;
        action_set(arg0, 2);
        return;
    }
    pet1e_mv0a_jmp__379[M2C_FIELD(arg0, s8 *, 6)]();
}

void mv0a_00(void *arg0, M2C_UNK arg1);
void mv0a_00(void *arg0, M2C_UNK arg1) {
    M2C_FIELD(arg0, s8 *, 6) = (s8) (M2C_FIELD(arg0, s8 *, 6) + 1);
    pet1e_char_set(arg0, 3);
    prio_sub(arg0, arg1, 1);
    mv0a_01(arg0, arg1);
}

void mv0a_01(void *arg0, M2C_UNK arg1) {
    M2C_UNK sp30[4];

    ef_char_move(arg0);
    pet1e_pos_set(arg0, arg1, sp30, 8);
    M2C_FIELD(arg0, s8 *, 0x22) = pl1e_get_dir((u8 *)arg0 + 0x3C, sp30);
    pl1e_rate_sub(arg0, 0x50);
    if (basho_ck(arg0, arg1, 8) != 0) {
        M2C_FIELD(arg0, s8 *, 6) = (s8) (M2C_FIELD(arg0, s8 *, 6) + 1);
        pet1e_char_set(arg0, 0xC);
    }
}


void mv0a_02(void *arg0, void *arg1);
void mv0a_02(void *arg0, void *arg1) {
    s16 var_v0;

    ef_char_move();
    if (M2C_FIELD(arg0, s8 *, 0xA4) == 0) {
        var_v0 = M2C_FIELD(arg1, s16 *, 0x3E) + fptosi(M2C_FIELD(arg0, f32 *, 0x48) * (f32) (((s8 *)foot_yure_t.v_u8)[M2C_FIELD(arg1, s8 *, 0xB1) * 2]));
        M2C_FIELD(arg0, s16 *, 0x3E) = var_v0;
    } else {
        var_v0 = M2C_FIELD(arg1, s16 *, 0x3E) - fptosi(M2C_FIELD(arg0, f32 *, 0x48) * (f32) (((s8 *)foot_yure_t.v_u8)[M2C_FIELD(arg1, s8 *, 0xB1) * 2]));
        M2C_FIELD(arg0, s16 *, 0x3E) = var_v0;
    }
    M2C_FIELD(arg0, s16 *, 0x42) = (s16) (M2C_FIELD(arg1, s16 *, 0x42) + fptosi(M2C_FIELD(arg0, f32 *, 0x4C) * (f32) (((s8 *)(foot_yure_t.v_u8 + 1))[M2C_FIELD(arg1, s8 *, 0xB1) * 2])));
    if (M2C_FIELD(arg0, s8 *, 0xB3) < 0) {
        M2C_FIELD(arg0, s8 *, 6) = (s8) (M2C_FIELD(arg0, s8 *, 6) + 1);
        pet1e_char_set(arg0, 8);
    }
}

extern u8 foot_char_t[];
void mv0a_03(PLW *wk, void *arg1);
void mv0a_03(PLW *wk, void *arg1)
{
  ef_char_move();
  *(V3f *)((u8 *)wk + 0x3C) = *(V3f *)((u8 *)arg1 + 0x3C);
  if (wk->dir == 0)
  {
    wk->pos_x = wk->pos_x + fptosi(wk->scale_x * ((f32) foot_yure_t.v_s8[(*((s8 *) (((s8 *) arg1) + 0xB1))) * 2]));
  }
  else
  {
    wk->pos_x = wk->pos_x - fptosi(wk->scale_x * ((f32) foot_yure_t.v_s8[(*((s8 *) (((s8 *) arg1) + 0xB1))) * 2]));
  }
  wk->pos_y = wk->pos_y + fptosi(wk->scale_y * ((f32) foot_yure_t.v_s8[((*((s8 *) (((s8 *) arg1) + 0xB1))) * 2) + 1]));
  if ((*((s8 *) (((s8 *) wk) + 0xB3))) < 0)
  {
    switch (foot_char_t[Rnd() & 0x1F])
    {
      case 0:
        pet1e_char_set2(wk, 8);
        break;

      case 1:
        pet1e_char_set2(wk, 0x11);
        break;

      case 2:
        pet1e_char_set2(wk, 0xE);
        break;

      case 3:
        pet1e_char_set2(wk, 0x12);
        break;

    }

  }
}

extern void (*pet1e_mv0b_jmp__423[2])();
void pet1e_mv0b();
void pet1e_mv0b(PLW *wk) {
    pet1e_mv0b_jmp__423[wk->routine_2]();
}

void mv0b_01(PLW *wk, void *arg1);
extern struct { s32 f0; s32 f1; } mv0b_00_rate_t[];
void mv0b_00(PLW *arg0, PLW *arg1);
void mv0b_00(PLW *arg0, PLW *arg1) {
    arg0->routine_2 += 1;
    arg0->unk_08F = 0;
    arg0->dir = arg1->dir;
    pet1e_char_set(arg0, 0xB);
    arg0->link = pshl1e_set(arg0, 4, 0);
    CpSnd_pl_vo_Req(arg1, 0x29);
    pl_rate_clr(arg0);
    arg0->vel_x = mv0b_00_rate_t[arg0->pal_id].f0;
    arg0->vel_y = mv0b_00_rate_t[arg0->pal_id].f1;
    if (arg0->dir != 0) {
        arg0->vel_x = -arg0->vel_x;
    }
    mv0b_01(arg0, arg1);
}

void mv0b_01(PLW *wk, void *arg1) {
    s16 temp_a0;
    u8 timer;

    if (pet1e_hit_stop_ck(wk) != 0) {
        return;
    }

    ef_char_move(wk);
    timer = *((u8 *)wk + 0x8F);
    if (timer != 0) {
        *(u8 *)((u32)wk + 0x8F) = timer - 1;
        return;
    }

    pl_rate_add(wk);
    temp_a0 = *(s16 *)((u8 *)arg1 + 0x20E);
    if (temp_a0 >= *(s16 *)((u8 *)wk + 0x42)) {
        *(s16 *)((u32)wk + 0x42) = temp_a0;
        *(s32 *)((u8 *)wk + 0x14) = 0;
        action_set(wk, 2);
    }
}

extern void (*pet1e_mv0c_jmp__445[])();
void pet1e_mv0c();
void pet1e_mv0c(PLW *wk) {
    pet1e_mv0c_jmp__445[wk->routine_2]();
}

void mv0c_00(void *arg0, M2C_UNK arg1);
void mv0c_00(void *arg0, M2C_UNK arg1) {
    M2C_FIELD(arg0, s8 *, 6) = (s8) (M2C_FIELD(arg0, s8 *, 6) + 1);
    pet1e_char_set(arg0, 3);
    prio_sub(arg0, arg1, 1);
    mv0c_01(arg0, arg1);
}

void mv0c_01(PLW *wk, PLW *arg1) {
    s16 sp40[6];
    s32 temp_v0;
    PLW *temp_s0;

    temp_s0 = *(PLW **) ((u8 *) arg1 + 0x3D8);
    ef_char_move(wk);
    *(V3f *) sp40 = *(V3f *) &temp_s0->pos_fx_x;
    if (temp_s0->dir == 0) {
        sp40[1] += (s16)(6.0f * temp_s0->scale_x);
    } else {
        sp40[1] -= (s16)(6.0f * temp_s0->scale_x);
    }
    sp40[3] += (s16)(52.0f * temp_s0->scale_y);
    wk->unk_022 = pl1e_get_dir(&wk->pos_fx_x, (M2C_UNK *) sp40);
    pl1e_rate_sub(wk, 0xC8);
    temp_v0 = basho_ck3(wk, arg1);
    if (temp_v0 == 0) {
        wk->dir = arg1->dir ^ 1;
        return;
    }
    wk->dir = arg1->dir;
    if (temp_v0 == 1) {
        wk->routine_2 += 1;
        pet1e_char_set(wk, 0xC);
    }
}

void mv0c_02();
void mv0c_02(void *arg0) {
    ef_char_move();
    if (M2C_FIELD(arg0, s8 *, 0xB3) < 0) {
        M2C_FIELD(arg0, s8 *, 6) = (s8) (M2C_FIELD(arg0, s8 *, 6) + 1);
        pet1e_char_set2(arg0, 0xE);
    }
}

void mv0c_03(PLW *wk) {
    ef_char_move();
}

void pet1e_die(PLW *wk) {
    wk->routine_0 += 1;
    wk->disp_on = 0;
    pet1e_ers();
}

void pet1e_ers(PLW *wk) {
    Push_work();
}

static s32 pet1e_ere_ck(void *arg0, void *arg1) {
    if (M2C_FIELD(arg1, s8 *, 0x3C0) == 9) {
        ((struct { s8 p[0x3c0]; s8 v; } *)arg1)->v = 0;
        ((struct { s8 p[0x3c9]; s8 v; } *)arg1)->v = 0;
        action_set(arg0, 0xB);
        M2C_FIELD(arg0, u8 *, 0x25) = (u8) M2C_FIELD(arg1, u8 *, 0x142);
        return 1;
    }
    return 0;
}

static s32 pet1e_amube_ck(void *arg0, void *arg1) {
    if (M2C_FIELD(arg1, s8 *, 0x3C0) == 1) {
        ((struct { s8 p[0x3c0]; s8 v; } *)arg1)->v = 0;
        ((struct { s8 p[0x3c9]; s8 v; } *)arg1)->v = 0;
        action_set(arg0, 1);
        M2C_FIELD(arg0, u8 *, 0x25) = (u8) M2C_FIELD(arg1, u8 *, 0x142);
        return 1;
    }
    return 0;
}

static s32 pet1e_etwo_ck(void *arg0, void *arg1) {
    if (M2C_FIELD(arg1, s8 *, 0x3C0) == 2) {
        ((struct { s8 p[0x3c0]; s8 v; } *)arg1)->v = 0;
        ((struct { s8 p[0x3c9]; s8 v; } *)arg1)->v = 0;
        action_set(arg0, 3);
        M2C_FIELD(arg0, u8 *, 0x25) = (u8) M2C_FIELD(arg1, u8 *, 0x142);
        return 1;
    }
    return 0;
}

static s32 pet1e_tukamaru_ck(void *arg0, void *arg1) {
    if (M2C_FIELD(arg1, s8 *, 0x3C0) == 3) {
        ((struct { s8 p[0x3c0]; s8 v; } *)arg1)->v = 0;
        ((struct { s8 p[0x3c9]; s8 v; } *)arg1)->v = 0;
        action_set(arg0, 4);
        M2C_FIELD(arg0, u8 *, 0x25) = (u8) M2C_FIELD(arg1, u8 *, 0x142);
        return 1;
    }
    return 0;
}

static s32 pet1e_eye_ck(void *arg0, void *arg1) {
    if (M2C_FIELD(arg1, s8 *, 0x3C0) == 1) {
        ((struct { s8 p[0x3c0]; s8 v; } *)arg1)->v = 0;
        ((struct { s8 p[0x3c9]; s8 v; } *)arg1)->v = 0;
        action_set(arg0, 1);
        M2C_FIELD(arg0, u8 *, 0x25) = (u8) M2C_FIELD(arg1, u8 *, 0x142);
        return 1;
    }
    return 0;
}

static s32 pet1e_iru_ck(void *arg0, void *arg1) {
    if (M2C_FIELD(arg1, s8 *, 0x3C0) == 4) {
        ((struct { s8 p[0x3c0]; s8 v; } *)arg1)->v = 0;
        ((struct { s8 p[0x3c9]; s8 v; } *)arg1)->v = 0;
        action_set(arg0, 5);
        M2C_FIELD(arg0, u8 *, 0x25) = (u8) M2C_FIELD(arg1, u8 *, 0x142);
        return 1;
    }
    return 0;
}

static s32 pet1e_siri_ck(void *arg0, void *arg1) {
    if (M2C_FIELD(arg1, s8 *, 0x3C0) == 5) {
        ((struct { s8 p[0x3c0]; s8 v; } *)arg1)->v = 0;
        ((struct { s8 p[0x3c9]; s8 v; } *)arg1)->v = 0;
        action_set(arg0, 6);
        M2C_FIELD(arg0, u8 *, 0x25) = (u8) M2C_FIELD(arg1, u8 *, 0x142);
        return 1;
    }
    return 0;
}

static s32 pet1e_win_ck(void *arg0, void *arg1) {
    if (M2C_FIELD(arg1, s8 *, 0x3C0) == 6) {
        ((struct { s8 p[0x3c0]; s8 v; } *)arg1)->v = 0;
        ((struct { s8 p[0x3c9]; s8 v; } *)arg1)->v = 0;
        action_set(arg0, 7);
        M2C_FIELD(arg0, u8 *, 0x25) = (u8) M2C_FIELD(arg1, u8 *, 0x142);
        return 1;
    }
    return 0;
}

static s32 pet1e_win2_ck(void *arg0, void *arg1) {
    if (M2C_FIELD(arg1, s8 *, 0x3C0) == 0xA) {
        if (M2C_FIELD(arg1, s32 *, 0x3D8) != 0) {
            if (M2C_FIELD(arg1, s8 *, 0x3DD) == 2) {
                ((struct { s8 p[0x3c0]; s8 v; } *)arg1)->v = 0;
                ((struct { s8 p[0x3c9]; s8 v; } *)arg1)->v = 0;
                action_set(arg0, 0xC);
                M2C_FIELD(arg0, u8 *, 0x25) = (u8) M2C_FIELD(arg1, u8 *, 0x142);
                return 1;
            }
        }
    }
    return 0;
}

static s32 pet1e_lose_ck(void *arg0, void *arg1) {
    if (M2C_FIELD(arg1, s8 *, 4) == 1) {
        if (M2C_FIELD(arg1, s8 *, 5) == 5) {
            M2C_FIELD(arg1, s8 *, 0x3C9) = 0;
            action_set(arg0, 8);
            M2C_FIELD(arg0, u8 *, 0x25) = (u8) M2C_FIELD(arg1, u8 *, 0x142);
            return 1;
        }
    }
    return 0;
}

static s32 pet1e_app_ck(void *arg0, void *arg1) {
    if (M2C_FIELD(arg1, s8 *, 0x3C0) == 7) {
        ((struct { s8 p[0x3c0]; s8 v; } *)arg1)->v = 0;
        ((struct { s8 p[0x3c9]; s8 v; } *)arg1)->v = 0;
        action_set(arg0, 9);
        M2C_FIELD(arg0, u8 *, 0x25) = (u8) M2C_FIELD(arg1, u8 *, 0x142);
        return 1;
    }
    return 0;
}

static s32 pet1e_foot_ck(PLW *wk, PLW *opp) {
    struct {
        s8 p0[4];
        s8 unk_04;
        s8 unk_05;
        s8 unk_06;
        s8 p7[0x1B0];
        u8 unk_1B7;
        s8 p1B8[0x208];
        s8 unk_3C0;
        s8 p3C1[8];
        s8 unk_3C9;
        s8 p3CA[4];
        s16 unk_3CE;
    } *o = (void *)opp;
    s16 temp_v1;

    if ((o->unk_04 == 1) && (o->unk_05 == 0) && (o->unk_06 == 0) && (o->unk_1B7 == 0)) {
        temp_v1 = o->unk_3CE;
        o->unk_3CE = temp_v1 + 1;
        if (temp_v1 > 0x12C) {
            o->unk_3C0 = 8;
        }
    } else {
        o->unk_3CE = 0;
    }
    if (o->unk_3C0 == 8) {
        o->unk_3C0 = 0;
        o->unk_3C9 = 0;
        o->unk_3CE = 0;
        action_set(wk, 0xA);
        wk->pal_id = opp->strength;
        return 1;
    }
    return 0;
}

void ef_char_set(void *, void *, s8);
static void pet1e_char_set(PLW *arg0, s32 arg1) {
    PLW *o;
    u8 *a;
    u8 *d;
    u8 *w;
    u8 *p;

    o = arg0->owner;
    a = o->cd->anim;
    w = o->unk_3C0;
    p = &((u8 *)w)[5];
    d = a + M2C_FIELD(a, s32 *, 0xC);
    if (o->unk_3C5[0] != (s8)arg1) {
        *p = arg1;
        ef_char_set(arg0, d, (s8)arg1);
    }
}

static void pet1e_char_set2(PLW *arg0, s32 arg1) {
    PLW *temp_v1;
    u8 *temp_a3;
    u8 *anim_data;

    temp_v1 = arg0->owner;
    temp_a3 = temp_v1->cd->anim;
    anim_data = temp_a3 + M2C_FIELD(temp_a3, s32 *, 0xC);
    temp_v1->unk_3C5[0] = arg1;
    ef_char_set(arg0, anim_data, (s8)arg1);
}


void action_set(arg0, arg1)
void *arg0;
s32 arg1;
{
    M2C_FIELD(arg0, s8 *, 5) = arg1;
    M2C_FIELD(arg0, s8 *, 7) = 0;
    M2C_FIELD(arg0, s8 *, 6) = 0;
    M2C_FIELD(arg0, s32 *, 0x14) = 0;
}

extern s16 tomari_pos_t[];
static s32 basho_ck(void *a0, s32 a1, s32 a2) {
    s16 px;
    s16 py;
    s32 a;
    s32 b;
    s32 dx;
    s32 dy;

    if (((PLW *) a1)->dir != 0) {
        px = ((PLW *) a1)->pos_x - (s16) (s32)(((PLW *) a0)->scale_x * (f32) tomari_pos_t[(u8) a2]);
    } else {
        px = ((PLW *) a1)->pos_x + (s16) (s32)(((PLW *) a0)->scale_x * (f32) tomari_pos_t[(u8) a2]);
    }
    py = ((PLW *) a1)->pos_y + (s32)(((PLW *) a0)->scale_y * (f32) (&tomari_pos_t[1])[(u8) a2]);
    dx = ((PLW *) a0)->pos_x - px;
    if (dx < 3 && dx > -3) {
        dy = ((PLW *) a0)->pos_y - py;
        if (dy < 3 && dy > -3) {
            return 1;
        }
    }
    return 0;
}

static s32 basho_ck2(void *arg0, s32 arg1, s32 arg2) {
    s32 temp_v0;
    s32 temp_v0_2;

    temp_v0 = M2C_FIELD(arg0, s16 *, 0x3E) - (s16) arg1;
    if ((temp_v0 < 3) && (temp_v0 > -3)) {
        temp_v0_2 = M2C_FIELD(arg0, s16 *, 0x42) - (s16) arg2;
        if ((temp_v0_2 < 3) && (temp_v0_2 > -3)) {
            return 1;
        }
    }
    return 0;
}

static s32 basho_ck3(PLW *arg0, void *arg1) {
    PLW *t;
    s16 px;
    s16 py;
    s32 dx;
    s32 dy;

    t = M2C_FIELD(arg1, PLW **, 0x3D8);
    if (t->dir == 0) {
        px = t->pos_x + (s16) (6.0f * t->scale_x);
    } else {
        px = t->pos_x - (s16) (6.0f * t->scale_x);
    }
    py = t->pos_y + (s32)(52.0f * t->scale_y);
    dx = arg0->pos_x - px;
    if (dx < 3 && dx > -3) {
        dy = arg0->pos_y - py;
        if (dy < 3 && dy > -3) {
            return 1;
        }
    }
    if (dx < 0x10 && dx > -0x10) {
        dy = arg0->pos_y - py;
        if (dy < 0x10 && dy > -0x10) {
            return 2;
        }
    }
    return 0;
}

static void prio_sub(PLW *wk, s32 unused, s32 arg2) {
    if (arg2 == 0) {
        wk->sort_prio = -1;
    } else {
        wk->sort_prio = 1;
    }
}

void pet1e_pos_set(PLW *wk, PLW *other, s16 *pos, s32 ix) {
    *(V3f *)pos = *(V3f *)&other->pos_fx_x;
    if (other->dir == 0) {
        pos[1] = pos[1] + (s32)(wk->scale_x * (f32)tomari_pos_t[ix]);
    } else {
        pos[1] = pos[1] - (s32)(wk->scale_x * (f32)tomari_pos_t[ix]);
    }
    ix++;
    pos[3] = pos[3] + (s32)(wk->scale_y * (f32)tomari_pos_t[ix]);
}

static s32 pet1e_hit_stop_ck(void *arg0) {
    void *temp_a2;

    temp_a2 = *(void **)((u8 *)arg0 + 0x14);
    if (temp_a2 != 0 && *(s8 *)((u8 *)temp_a2 + 0) != 0 && *(s8 *)((u8 *)temp_a2 + 4) == 1 &&
        *(s8 *)((u8 *)temp_a2 + 1) == *(s8 *)((u8 *)arg0 + 1) &&
        *(s8 *)((u8 *)temp_a2 + 0x8C) == *(s8 *)((u8 *)arg0 + 0x8C) &&
        arg0 == *(void **)((u8 *)temp_a2 + 0x14) && *(s8 *)((u8 *)temp_a2 + 0x14E) != 0) {
        return 1;
    }
    return 0;
}

static s32 pet1e_hit_ck(void *arg0) {
    s8 temp_v0;
    s8 temp_v1;
    void *temp_a1;

    temp_a1 = M2C_FIELD(arg0, void **, 0x14);
    if (temp_a1 != 0) {
        if ((((s8 *)temp_a1)[0] != 0) && (((s8 *)temp_a1)[1] == ((s8 *)arg0)[1]) && (((s8 *)temp_a1)[0x8C] == ((s8 *)arg0)[0x8C]) && (arg0 == *(void **)((s8 *)temp_a1 + 0x14))) {
            temp_v1 = ((s8 *)temp_a1)[4];
            if (temp_v1 >= 2) {
                return -1;
            }
            if (temp_v1 == 1) {
                temp_v0 = ((s8 *)temp_a1)[0x153];
                if (temp_v0 != 0) {
                    return temp_v0;
                }
            }
        }
    }
    return 0;
}
