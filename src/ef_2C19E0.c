#include "common.h"
#include "plw.h"
extern void (*set02_jmp__172[])();
static void set02_mv();
#include "m2c.h"

static void ef_hit_comn(void *arg0, s16 arg1, s16 arg2, s8 arg3, s32 arg4);
static void hit_efct_set(PLW *wk, s16 arg1, s16 arg2);
void ef_hit_set(PLW *wk);
void ef_hit_set(PLW *wk) {
    ATKBOX *atk;
    PLW *opp;
    s16 x;
    s16 y;
    s32 ok;
    s32 i;
    s32 k;
    opp = wk->opp;
    atk = wk->hit_atk;
    x = wk->hit_mark_x;
    y = wk->hit_mark_y;
    ok = 1;
    if ((u8)opp->unk_196[0] == 0 && opp->char_id == CHAR_BAL) {
        ok = 0;
    }
    if (ok != 0 && ((k = atk->unk_0F) == 6 || k == 0x15 || (u32)(k - 7) < 2U)) {
        if (wk->counter_hit != 0) {
            ef_hit_comn(wk, x, y, 2, 6);
            for (i = 0; i < 3; i++) {
                ef_hit_comn(wk, x, y, 3, i + 0xE);
            }
        } else if (atk->kind > 0) {
            ef_hit_comn(wk, x, y, 2, 7);
            if (atk->kind == 2) {
                for (i = 0; i < 3; i++) {
                    ef_hit_comn(wk, x, y, 3, i + 0xE);
                }
            } else {
                for (i = 0; i < 3; i++) {
                    ef_hit_comn(wk, x, y, 3, i + 0xB);
                }
            }
        } else {
            for (i = 0; i < 3; i++) {
                ef_hit_comn(wk, x, y, 3, i + 8);
            }
        }
        hit_efct_set(wk, x, y);
        return;
    }
    ef_hit_comn(wk, x, y, 0, atk->kind);
    ef_hit_comn(wk, x, y, 1, atk->kind + 3);
    if (atk->kind > 0) {
        ef_hit_comn(wk, x, y, 2, 7);
    }
    if (wk->counter_hit != 0) {
        ef_hit_comn(wk, x, y, 2, 6);
    }
    hit_efct_set(wk, x, y);
}

void ef_phit_set(PLW *arg0, s16 arg1, s16 arg2);
void ef_phit_set(PLW *arg0, s16 arg1, s16 arg2) {
    if (arg0->dir != 0) {
        arg1 = arg0->pos_x - arg1;
    } else {
        arg1 = arg0->pos_x + arg1;
    }
    arg2 = arg2 + arg0->pos_y;
    ef_hit_comn(arg0, arg1, arg2, 0, 0);
    ef_hit_comn(arg0, arg1, arg2, 1, 3);
    if (arg0->counter_hit != 0) {
        ef_hit_comn(arg0, arg1, arg2, 2, 6);
    }
}

void ef_phit_blade_set(PLW *arg0, s16 arg1, s16 arg2);
void ef_phit_blade_set(PLW *arg0, s16 arg1, s16 arg2) {
    PLW *o = arg0->opp;
    s32 i;
    if (o->dir != 0) {
        arg1 = o->pos_x - arg1;
    } else {
        arg1 = o->pos_x + arg1;
    }
    arg2 = arg2 + o->pos_y;
    for (i = 0; i < 3; i++) {
        ef_hit_comn(arg0, arg1, arg2, 3, i + 8);
    }
    hit_efct_set(arg0, arg1, arg2);
}

void ef_phit_spe_set(PLW *arg0, s16 arg1, s16 arg2);
void ef_phit_spe_set(PLW *arg0, s16 arg1, s16 arg2) {
    if (arg0->dir != 0) {
        arg1 = arg0->pos_x - arg1;
    } else {
        arg1 = arg0->pos_x + arg1;
    }
    arg2 = arg2 + arg0->pos_y;
    ef_hit_comn(arg0, arg1, arg2, 0, 1);
    ef_hit_comn(arg0, arg1, arg2, 1, 4);
    ef_hit_comn(arg0, arg1, arg2, 2, 7);
}

void ef_phit_spe_ctr_set(PLW *arg0, s16 arg1, s16 arg2);
void ef_phit_spe_ctr_set(PLW *arg0, s16 arg1, s16 arg2) {
    if (arg0->dir != 0) {
        arg1 = arg0->pos_x - arg1;
    } else {
        arg1 = arg0->pos_x + arg1;
    }
    arg2 = arg2 + arg0->pos_y;
    ef_hit_comn(arg0, arg1, arg2, 0, 1);
    ef_hit_comn(arg0, arg1, arg2, 1, 4);
    ef_hit_comn(arg0, arg1, arg2, 2, 7);
    ef_hit_comn(arg0, arg1, arg2, 2, 6);
}

void ef_phit_sup_set(PLW *arg0, s16 arg1, s16 arg2);
void ef_phit_sup_set(PLW *arg0, s16 arg1, s16 arg2) {
    if (arg0->dir != 0) {
        arg1 = arg0->pos_x - arg1;
    } else {
        arg1 = arg0->pos_x + arg1;
    }
    arg2 = arg2 + arg0->pos_y;
    ef_hit_comn(arg0, arg1, arg2, 0, 2);
    ef_hit_comn(arg0, arg1, arg2, 1, 5);
    ef_hit_comn(arg0, arg1, arg2, 2, 7);
}

extern u8 model_work[];
extern u8 set02_set_tbl[];
static void ef_hit_comn(void *arg0, s16 arg1, s16 arg2, s8 arg3, s32 arg4) {
    struct { s8 p[0x20]; s8 v; } *fa_temp_v0_20;
    struct { s8 p[0x23]; s8 v; } *fa_temp_v0_23;
    struct { s8 p[0x24]; s8 v; } *fa_temp_v0_24;
    struct { s8 p[0x26]; s8 v; } *fa_temp_v0_26;
    struct { s8 p[0x27]; s8 v; } *fa_temp_v0_27;
    struct { s8 p[0x28]; s32 v; } *fa_temp_v0_28;
    struct { s8 p[0x3e]; s16 v; } *fa_temp_v0_3E;
    struct { s8 p[0x42]; s16 v; } *fa_temp_v0_42;
    struct { s8 p[0x48]; f32 v; } *fa_temp_v0_48;
    struct { s8 p[0x4c]; f32 v; } *fa_temp_v0_4C;
    struct { s8 p[0x50]; s32 v; } *fa_temp_v0_50;
    struct { s8 p[0x64]; s32 v; } *fa_temp_v0_64;
    struct { s8 p[0x68]; s32 v; } *fa_temp_v0_68;
    struct { s8 p[0x6c]; s32 v; } *fa_temp_v0_6C;
    struct { s8 p[0x88]; s16 v; } *fa_temp_v0_88;
    struct { s8 p[0x8b]; s8 v; } *fa_temp_v0_8B;
    struct { s8 p[0x8c]; s8 v; } *fa_temp_v0_8C;
    struct { s8 p[0xac]; s16 v; } *fa_temp_v0_AC;
    struct { s8 p[0x1]; s8 v; } *fa_temp_v0_1;
    struct { s8 p[0x7]; s8 v; } *fa_temp_v0_7;
    s32 temp_s0;
    void *temp_t0;
    void *temp_v0;

    temp_s0 = arg4;
    temp_v0 = (void *) (Pull_work(0, 3, 0));
    fa_temp_v0_7 = (void *)temp_v0;
    fa_temp_v0_1 = (void *)temp_v0;
    fa_temp_v0_AC = (void *)temp_v0;
    fa_temp_v0_8C = (void *)temp_v0;
    fa_temp_v0_8B = (void *)temp_v0;
    fa_temp_v0_88 = (void *)temp_v0;
    fa_temp_v0_6C = (void *)temp_v0;
    fa_temp_v0_68 = (void *)temp_v0;
    fa_temp_v0_64 = (void *)temp_v0;
    fa_temp_v0_50 = (void *)temp_v0;
    fa_temp_v0_4C = (void *)temp_v0;
    fa_temp_v0_48 = (void *)temp_v0;
    fa_temp_v0_42 = (void *)temp_v0;
    fa_temp_v0_3E = (void *)temp_v0;
    fa_temp_v0_28 = (void *)temp_v0;
    fa_temp_v0_27 = (void *)temp_v0;
    fa_temp_v0_26 = (void *)temp_v0;
    fa_temp_v0_24 = (void *)temp_v0;
    fa_temp_v0_23 = (void *)temp_v0;
    fa_temp_v0_20 = (void *)temp_v0;
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(), 0x10) = set02_mv;
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        temp_t0 = &set02_set_tbl[temp_s0 * 0xC];
        fa_temp_v0_1->v = (s8) M2C_FIELD(arg0, s8 *, 1);
        fa_temp_v0_8C->v = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        fa_temp_v0_28->v = 0;
        fa_temp_v0_23->v = arg3;
        fa_temp_v0_20->v = temp_s0;
        if (fa_temp_v0_20->v == 3) {
            fa_temp_v0_20->v = 1;
        }
        fa_temp_v0_7->v = (s8) M2C_FIELD(temp_t0, s8 *, 0);
        fa_temp_v0_88->v = M2C_FIELD(temp_t0, s16 *, 0);
        M2C_FIELD(temp_v0, u8 **, 0x2C) = (u8 *) (model_work + 0x20);
        fa_temp_v0_24->v = (s8) M2C_FIELD(temp_t0, s8 *, 2);
        fa_temp_v0_8B->v = (s8) M2C_FIELD(temp_t0, s8 *, 3);
        fa_temp_v0_3E->v = arg1;
        fa_temp_v0_42->v = arg2;
        fa_temp_v0_48->v = (f32) M2C_FIELD(temp_t0, f32 *, 4);
        fa_temp_v0_4C->v = (f32) M2C_FIELD(temp_t0, f32 *, 8);
        fa_temp_v0_50->v = 0x3F800000;
        fa_temp_v0_AC->v = 0;
        fa_temp_v0_28->v = (s32) (fa_temp_v0_28->v | 0x400);
        fa_temp_v0_6C->v = 0x3F800000;
        fa_temp_v0_68->v = 0x3F800000;
        fa_temp_v0_64->v = 0x3F800000;
        fa_temp_v0_26->v = 4;
        fa_temp_v0_27->v = 1;
        fa_temp_v0_28->v = (s32) (fa_temp_v0_28->v | 0x40);
    }
}

static void set02_mv(void *arg0) {
    set02_jmp__172[M2C_FIELD(arg0, s8 *, 0x23)]();
}

extern u8 model_work[];
void ef_hit_move00(PLW *arg0);
void ef_hit_move00(PLW *arg0) {
    s16 temp_v1_2;
    s8 temp_v1;

    temp_v1 = arg0->routine_0;
    if (temp_v1 == 0) {
        arg0->routine_0 = (s8) (temp_v1 + 1);
        arg0->timer = 0xF;
        arg0->timer2 = 0;
        arg0->disp_on = 1;
        arg0->ang_z = (s16) (((Rnd() & 0xF) << 0xC) + 0x800);
    }
    temp_v1_2 = arg0->timer - 1;
    arg0->timer = temp_v1_2;
    if ((s16) temp_v1_2 < 0) {
        Push_work(arg0);
        return;
    }
    arg0->model_id = (s16) arg0->timer2;
    arg0->model = (u8 *) (model_work + 0x20);
    arg0->timer2 = (s16) (arg0->timer2 + 1);
}

void ef_hit_move01(PLW *wk);
void ef_hit_move01(PLW *wk) {
    struct { s8 p[0x54]; f32 a; f32 b; } *f = (void *) wk;
    f32 fa, fb;
    s16 t;
    s8 st;

    st = wk->routine_0;
    switch (st) {
    case 0:
        wk->routine_0 = (s8) (st + 1);
        wk->disp_on = 1;
        wk->timer = 6;
        f->a = 2.0f / (f32) wk->timer;
        f->b = -0.19999999f / (f32) wk->timer;
        wk->ang_z = (s16) (((Rnd() & 0xF) << 0xC) + 0x800);
        /* fallthrough */
    case 1:
        fa = f->a;
        wk->scale_x = wk->scale_x + fa;
        fb = f->b;
        wk->scale_y = wk->scale_y + fb;
        t = wk->timer - 1;
        wk->timer = t;
        if (t < 0) {
            wk->routine_0 = (s8) (wk->routine_0 + 1);
            wk->timer = 3;
            f->a = 2.0f / (f32) wk->timer;
            f->b = -0.75f / (f32) wk->timer;
        }
        break;
    case 2:
        fa = f->a;
        wk->scale_x = wk->scale_x + fa;
        fb = f->b;
        wk->scale_y = wk->scale_y + fb;
        t = wk->timer - 1;
        wk->timer = t;
        if (t < 0) {
            Push_work(wk);
        }
        break;
    case 3:
        break;
    }
}

f32 motion_float_liner(s32, s32, s32);
extern s8 D_003F142A[4];
extern s8 set02_alp_mot[8];
extern s32 set02_e149_alp[2];
extern s32 set02_e149_scl[2];
void ef_hit_move02(PLW *wk);
void ef_hit_move02(PLW *wk) {
    struct { s8 p[0x1c]; s16 v; } *a1c = (void *)wk;
    f32 t;
    s8 st;

    st = wk->routine_0;
    switch (st) {
    case 0:
        wk->disp_on = 1;
        wk->timer = 0;
        wk->routine_0 = wk->routine_0 + 1;
    case 1:
        wk->scale_x = motion_float_liner(set02_e149_scl[wk->unk_020], wk->timer, set02_alp_mot[2 + wk->unk_020]) / 16.0f;
        wk->scale_y = motion_float_liner(set02_e149_scl[wk->unk_020], wk->timer, set02_alp_mot[2 + wk->unk_020]) / 16.0f;
        t = motion_float_liner(set02_e149_alp[wk->unk_020], wk->timer, set02_alp_mot[6 + wk->unk_020]) / 16.0f;
        wk->color_r = t;
        wk->color_b = t;
        wk->color_g = t;
        a1c->v = a1c->v + 1;
        if (wk->timer > D_003F142A[wk->unk_020]) {
            wk->routine_0 = 2;
        }
        break;
    case 2:
        Push_work(wk);
        break;
    }
}

extern s8 set02_cnt_tbl4[7];
extern s32 set02_mot_tbl4[7];
void ef_hit_move03(PLW *wk);
void ef_hit_move03(PLW *wk) {
    s8 idx;
    s32 *m;
    s8 *c;
    s8 st;

    st = wk->routine_0;
    switch (st) {
    case 0:
        wk->ang_z = (s16) (((Rnd() & 0xF) << 0xC) + 0x800);
        switch (wk->unk_020) {
        case 8:
        case 11:
        case 14:
            wk->routine_0 = wk->routine_0 + 1;
            wk->disp_on = 1;
            wk->timer2 = 8;
            wk->unk_022 = 0;
            break;
        case 9:
        case 12:
        case 15:
            wk->routine_0 = wk->routine_0 + 1;
            wk->disp_on = 1;
            wk->timer2 = 0x13;
            wk->unk_022 = 2;
            break;
        case 10:
        case 13:
        case 16:
            wk->routine_0 = wk->routine_0 + 1;
            wk->disp_on = 1;
            wk->timer2 = 0xB;
            wk->unk_022 = 4;
            wk->disp_flags |= 0x20;
            break;
        }
    case 1:
        if (wk->timer >= wk->timer2) {
            wk->routine_0 = wk->routine_0 + 1;
            wk->disp_on = 0;
            return;
        }
        idx = wk->unk_022;
        m = &set02_mot_tbl4[idx];
        c = &set02_cnt_tbl4[idx];
        wk->scale_x = motion_float_liner(m[0], wk->timer, c[0]) / 16.0f;
        wk->scale_y = motion_float_liner(m[1], wk->timer, c[1]) / 16.0f;
        if (wk->unk_022 == 4) {
            wk->alpha = motion_float_liner(m[2], wk->timer, c[2]) / 16.0f;
        }
        wk->timer = wk->timer + 1;
        return;
    case 2:
        Push_work(wk);
        return;
    }
}

static s32 hit_combo_check(u8 *arg0, u8 arg1, u8 arg2);
static void set02_ef_move(PLW *wk);
static void hit_efct_set(PLW *wk, s16 arg1, s16 arg2) {
    extern u8 model_tbl__242[3];
    extern f32 scale_tbl__243[];
    extern u8 model_work[];
    s32 i;
    s32 j;
    s32 n;
    f32 *sc;
    s32 mdl;
    PLW *p;

    mdl = M2C_FIELD(wk->hit_atk, s8 *, 0x13);
    if (mdl == 3) {
        mdl = 1;
    }
    sc = scale_tbl__243;
    for (i = 0; i < 3; i++, sc++) {
        n = hit_combo_check((u8 *)wk, mdl, i);
        j = 0;
        if (0 < n) do {
            p = (PLW *)Pull_work(0, 3, 0);
            if (p == 0) {
                return;
            }
            M2C_FIELD(p, void **, 0x10) = (void *)set02_ef_move;
            M2C_FIELD(p, void **, 0x18) = wk;
            M2C_FIELD(p, s8 *, 1) = wk->char_id;
            M2C_FIELD(p, s8 *, 0x8C) = wk->slot;
            M2C_FIELD(p, s32 *, 0x28) = 0;
            M2C_FIELD(p, s8 *, 0x20) = i;
            M2C_FIELD(p, s8 *, 0x21) = j;
            M2C_FIELD(p, s16 *, 0x88) = model_tbl__242[mdl];
            M2C_FIELD(p, u8 **, 0x2C) = model_work + 0x20;
            M2C_FIELD(p, s8 *, 0x24) = 5;
            p->vel_x = (p->pos_x = arg1);
            p->vel_y = (p->pos_y = arg2);
            M2C_FIELD(p, f32 *, 0x48) = *sc;
            M2C_FIELD(p, f32 *, 0x4C) = *sc;
            M2C_FIELD(p, s32 *, 0x50) = 0x3F800000;
            M2C_FIELD(p, s16 *, 0xAC) = 0;
            M2C_FIELD(p, s32 *, 0x28) |= 0x400;
            M2C_FIELD(p, s32 *, 0x6C) = 0x3F800000;
            M2C_FIELD(p, s32 *, 0x68) = 0x3F800000;
            M2C_FIELD(p, s32 *, 0x64) = 0x3F800000;
            M2C_FIELD(p, s8 *, 0x26) = 4;
            M2C_FIELD(p, s8 *, 0x27) = 1;
            M2C_FIELD(p, s32 *, 0x28) |= 0x40;
            M2C_FIELD(p, s8 *, 0xAB) = 0x10;
            M2C_FIELD(p, s8 *, 0xAA) = 0x10;
            M2C_FIELD(p, s8 *, 0xA9) = 0x10;
            M2C_FIELD(p, s8 *, 0xA8) = 0x10;
        } while (++j < n);
    }
}

extern u16 particle_num[][3];
static s32 hit_combo_check(u8 *arg0, u8 arg1, u8 arg2) {
    s32 temp_a3;
    s32 var_v0;

    temp_a3 = *(arg0 + 0x184);
    if (temp_a3 > 2) {
        var_v0 = particle_num[arg1][arg2] - temp_a3;
        if (var_v0 <= 0) { var_v0 = 1; goto end; }
    } else {
        var_v0 = particle_num[arg1][arg2];
    }
 end:
    return var_v0;
}

f32 flTan(f32);
extern f32 particle_data[][3];
static void set02_ef_move(PLW *wk) {
    PLW *ow;
    s32 d;
    f32 s;
    f32 b;
    f32 sc;
    s32 r;
    f32 t;
    s8 st;

    st = wk->routine_0;
    ow = wk->owner;
    switch (st) {
    case 0:
        wk->routine_0 = st + 1;
        wk->disp_on = 1;
        wk->unk_054 = particle_data[wk->unk_020][0] + (f32)(Rnd() % 3U);
        s = (b = particle_data[wk->unk_020][1]) / 10.0f;
        t = s * (f32)(Rnd() % 6U);
        wk->unk_070 = t + b;
        wk->ang_z = ((Rnd() % 0x1800U) & 0xFFFF) - ((0x1000 - (s16)(u16)(((u8)ow->bound_kind << 8) & 0xFF00)) & 0xFFFF);
        wk->dir = ow->opp_dir;
        break;
    case 1:
        wk->timer += 1;
        if (!((f32)wk->timer <= particle_data[wk->unk_020][2])) {
            wk->unk_054 -= wk->unk_070;
            if (wk->unk_054 < 1.0f) {
                wk->timer = 0;
                wk->disp_on = 0;
                wk->routine_0 += 1;
                break;
            }
            sc = 1.0f - 1.0f / wk->unk_054;
            wk->color_r = sc;
            wk->color_b = sc;
            wk->color_g = sc;
        }
        if (wk->dir == 0) {
            r = (s32)wk->unk_054;
            wk->pos_x = wk->pos_x + r;
        } else {
            r = (s32)wk->unk_054;
            wk->pos_x = wk->pos_x - r;
        }
        d = wk->vel_x - wk->pos_x;
        if (d < 0) {
            d = -d;
        }
        t = flTan(3.1415927f * (f32)(u16)wk->ang_z / 180.0f);
        wk->pos_y = wk->vel_y + (s32)(t * (f32)d);
        if (screen_in_ck(wk) == 0) {
            wk->disp_on = 0;
            wk->routine_0 += 1;
        }
        break;
    case 2:
        Push_work(wk);
        break;
    }
}
