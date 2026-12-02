#include "common.h"
#include "plw.h"
static void work_kill();
extern s32 bonus_gp[];
void bonus_gp_calc();
#include "m2c.h"
static void sign_pit03_mv();
static void sign_pit02_mv();
static void sign_pit01_mv();

void bonus_gp_calc(void *arg0, s32 arg1) {
    if (M2C_FIELD(arg0, s8 *, 0x549) == 0) {
        bonus_gp[5] = arg1;
    }
}

static s32 pull_sign_sub(void *arg0, M2C_UNK arg1, M2C_UNK arg2);
extern void *ctrl_work;
void sign_control(PLW *wk);
void PullSign(void);
void PullSign(void) {
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v0_6;
    s32 temp_v0_7;
    s32 temp_v0_8;
    void *temp_v0;
    void *temp_v0_5;

    if ((temp_v0 = (void *)Pull_work(0, 6, 0)) != 0) {
        (&ctrl_work)[0] = temp_v0;
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)sign_control;
        M2C_FIELD(temp_v0, PLW **, 0x18) = &player_work[1];
        M2C_FIELD(temp_v0, s8 *, 0x8C) = 0;
        temp_v0_2 = pull_sign_sub(temp_v0, 0, 2);
        if (temp_v0_2 != 0) {
            M2C_FIELD(temp_v0, s32 *, 0xA8) = temp_v0_2;
            temp_v0_3 = pull_sign_sub(temp_v0, 0, 1);
            if (temp_v0_3 != 0) {
                M2C_FIELD(temp_v0, s32 *, 0xA4) = temp_v0_3;
                temp_v0_4 = pull_sign_sub(temp_v0, 0, 0);
                if (temp_v0_4 != 0) {
                    M2C_FIELD(temp_v0, s32 *, 0xA0) = temp_v0_4;
                    if ((temp_v0_5 = (void *)Pull_work(0, 6, 0)) != 0) {
                        (&ctrl_work)[1] = temp_v0_5;
                        M2C_FIELD(temp_v0_5, M2C_UNK **, 0x10) = (void *)sign_control;
                        M2C_FIELD(temp_v0_5, PLW **, 0x18) = player_work;
                        M2C_FIELD(temp_v0_5, s8 *, 0x8C) = 1;
                        temp_v0_6 = pull_sign_sub(temp_v0_5, 1, 2);
                        if (temp_v0_6 != 0) {
                            M2C_FIELD(temp_v0_5, s32 *, 0xA8) = temp_v0_6;
                            temp_v0_7 = pull_sign_sub(temp_v0_5, 1, 1);
                            if (temp_v0_7 != 0) {
                                M2C_FIELD(temp_v0_5, s32 *, 0xA4) = temp_v0_7;
                                temp_v0_8 = pull_sign_sub(temp_v0_5, 1, 0);
                                if (temp_v0_8 != 0) {
                                    M2C_FIELD(temp_v0_5, s32 *, 0xA0) = temp_v0_8;
                                    player_work->unk_518[0x23] = -1;
                                    player_work[1].unk_518[0x23] = -1;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

extern void (*sign_jmp_tbl__685[])();
static void sign_mv(void *arg0);
static s32 pull_sign_sub(void *arg0, M2C_UNK arg1, M2C_UNK arg2) {
    struct { s8 p[0x14]; void *v; } *fa_14;
    struct { s8 p[0x20]; s8 v; } *fa_20;
    struct { s8 p[0x23]; s8 v; } *fa_23;
    struct { s8 p[0x28]; s32 v; } *fa_28;
    struct { s8 p[0x80]; s32 v; } *fa_80;
    struct { s8 p[0x8c]; s8 v; } *fa_8C;
    struct { s8 p[0x2]; s8 v; } *fa_2;
    s32 i;
    void *temp_s1;
    PLW *temp_s2;
    void *var_v0;

    var_v0 = (void *)Pull_work(arg0, 6, 2);
    if (var_v0 == 0) {
        return 0;
    }
    fa_2 = var_v0;
    fa_8C = var_v0;
    fa_80 = var_v0;
    fa_28 = var_v0;
    fa_23 = var_v0;
    fa_20 = var_v0;
    fa_14 = var_v0;
    M2C_FIELD(var_v0, void **, 0x10) = (void *)sign_mv;
    temp_s2 = &player_work[1 - (s8)arg1];
    M2C_FIELD(var_v0, PLW **, 0x18) = temp_s2;
    fa_2->v = 0;
    fa_28->v |= 1;
    fa_20->v = 0;
    fa_8C->v = (s8)arg1;
    fa_23->v = (s8)arg2;
    fa_14->v = arg0;
    if (arg1 != 0) {
        fa_28->v |= 4;
        fa_80->v = 0x43340000;
    }
    i = 1;
    temp_s1 = var_v0;
    do {
        var_v0 = (void *)Pull_work(var_v0, 6, 2);
        if (var_v0 == 0) {
            return 0;
        }
        fa_2 = var_v0;
        fa_8C = var_v0;
        fa_80 = var_v0;
        fa_28 = var_v0;
        fa_23 = var_v0;
        fa_20 = var_v0;
        fa_14 = var_v0;
        M2C_FIELD(var_v0, void **, 0x10) = (void *)sign_mv;
        M2C_FIELD(var_v0, PLW **, 0x18) = temp_s2;
        fa_2->v = 0;
        fa_28->v |= 1;
        fa_20->v = i;
        fa_8C->v = (s8)arg1;
        fa_23->v = (s8)arg2;
        fa_14->v = temp_s1;
        if (fa_8C->v != 0) {
            if ((i == 0) || (i == 5)) {
                fa_28->v |= 4;
                fa_80->v = 0x43340000;
            }
        }
        i += 1;
    } while (i <= 0xB);
    return (s32)temp_s1;
}

static void sign_pit_mv(void *arg0);
static void gp_point_set(PLW *arg0, PLW *arg1);
static void gp_point_set(PLW *arg0, PLW *arg1) {
    void sign_pit_mv(void *);
    s8 temp_a0;
    s8 temp_v1;
    s32 var_a0;
    PLW *temp_v0;

    if ((Sys->unk_03B[0xD5] == 0) && (arg1->opp->is_cpu == 0) && ((temp_a0 = arg0->obj_prio, ((temp_a0 < 4) != 0)) || (temp_a0 > 0x11)) && (arg0->vel_y == 0)) {
        arg0->vel_y = 1;
        temp_v0 = (PLW *) (Pull_work(0, 6, 0));
        if (temp_v0 != 0) {
            M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)sign_pit_mv;
            var_a0 = 1;
            temp_v0->disp_on = 1;
            temp_v0->unk_023 = 5;
            temp_v0->unk_020 = (s8) arg0->unk_023;
            if (arg0->vel_x < 0) {
                var_a0 = 1;
            } else {
                var_a0 = 0;
            }
            temp_v0->unk_021 = var_a0;
            temp_v0->disp_flags = (s32) (temp_v0->disp_flags | 5);
            temp_v1 = arg1->opp->slot;
            temp_v0->pl_slot = temp_v1;
            if (temp_v1 != 0) {
                temp_v0->rot_y_bits = 0x43340000;
            }
            pl_gp_calc(arg1->opp, arg0->vel_x, -1);
        }
    }
}

extern u16 sign_mes_mdl[];
extern u8 sign_pos_tbl[];
extern u8 model_work[];
static void sign_mess_set(PLW *wk, s16 mes);
static void sign_mess_set(PLW *wk, s16 mes) {
    typedef struct { f32 x, y, z; } V3M;
    s32 v;
    s32 n;
    PLW *opp;

    wk->disp_flags &= ~0x10;
    wk->disp_on = 1;
    wk->timer = 0;
    v = wk->vel_x;
    n = ((v < 0) ? -v : v) / 100;
    switch (wk->unk_020) {
    case 0:
        *(V3M *)&wk->pos3d_x = ((V3M *)sign_pos_tbl)[wk->pl_slot + wk->unk_023 * 4];
        if (Sys->unk_031[0] != 0) {
            wk->pos3d_y = wk->pos3d_y - 1.0f;
        }
    case 1:
        wk->model_id = sign_mes_mdl[(mes << 1) + wk->unk_020];
        wk->model = model_work + 0x40;
        break;
    case 2:
    case 3:
    case 4:
        wk->disp_on = 0;
        break;
    case 5:
        if (v < 0) {
            wk->model_id = 0xFD;
            wk->model = model_work + 0x40;
        } else {
            wk->model_id = 0xB3;
            wk->model = model_work + 0x40;
        }
        break;
    case 6:
        if (n < 100) {
            wk->disp_on = 0;
            break;
        }
        if (n < 1000) {
            goto sign;
        }
        wk->model_id = n / 1000 + 0xDD;
        wk->model = model_work + 0x40;
        break;
    case 7:
        if (n < 100) {
            goto sign;
        }
        wk->model_id = (n % 1000) / 100 + 0xDD;
        wk->model = model_work + 0x40;
        break;
    case 8:
        wk->model_id = (n % 100) / 10 + 0xDD;
        wk->model = model_work + 0x40;
        break;
    case 9:
        wk->model_id = n % 10 + 0xDD;
        wk->model = model_work + 0x40;
        break;
    case 10:
        wk->model_id = 0xE9;
        wk->model = model_work + 0x40;
        break;
    case 11:
        if (n < 1000) {
            wk->disp_on = 0;
            break;
        }
    sign:
        if (v < 0) {
            wk->model_id = 0xE8;
            wk->model = model_work + 0x40;
        } else {
            wk->model_id = 0xE7;
            wk->model = model_work + 0x40;
        }
        break;
    }
    opp = wk->owner->opp;
    if (wk->unk_020 >= 5 && wk->unk_020 < 12 && opp->is_cpu != 0) {
        wk->disp_on = 0;
    }
}

extern u8 sign_pos_tbl[];
static void sign_pos_calc();
static void sign_pos_calc(void *arg0) {
    void *temp_v1;

    temp_v1 = (u8 *)sign_pos_tbl + ((M2C_FIELD(arg0, s8 *, 0x8C) + (M2C_FIELD(arg0, s8 *, 0x23) * 4)) * 0xC);
    M2C_FIELD(arg0, f32 *, 0x30) = (f32) (M2C_FIELD(arg0, f32 *, 0x30) + ((M2C_FIELD(temp_v1, f32 *, 0x18) - M2C_FIELD(temp_v1, f32 *, 0)) / 6.0f));
    M2C_FIELD(arg0, f32 *, 0x34) = (f32) (M2C_FIELD(arg0, f32 *, 0x34) + ((M2C_FIELD(temp_v1, f32 *, 0x1C) - M2C_FIELD(temp_v1, f32 *, 4)) / 6.0f));
    M2C_FIELD(arg0, f32 *, 0x38) = (f32) (M2C_FIELD(arg0, f32 *, 0x38) + ((M2C_FIELD(temp_v1, f32 *, 0x20) - M2C_FIELD(temp_v1, f32 *, 8)) / 6.0f));
}

typedef struct { f32 x, y, z; } V3W;
extern f32 sign_ofst_pos[][3];
extern f32 sign_ofst_pos1[][3];
static void sign_pos_calc_cw(PLW *a, PLW *b);
static void sign_pos_calc_cw(PLW *a, PLW *b) {
    a->disp_flags = a->disp_flags & ~0x10;
    a->disp_flags = a->disp_flags | (b->disp_flags & 0x10);
    *(V3W *)&a->scale_x = *(V3W *)&b->scale_x;
    if (a->pl_slot == 0) {
        a->pos3d_x = b->pos3d_x + sign_ofst_pos[a->unk_020][0];
        a->pos3d_y = b->pos3d_y + sign_ofst_pos[a->unk_020][1];
        a->pos3d_z = b->pos3d_z + sign_ofst_pos[a->unk_020][2];
    } else {
        a->pos3d_x = b->pos3d_x + sign_ofst_pos1[a->unk_020][0];
        a->pos3d_y = b->pos3d_y + sign_ofst_pos1[a->unk_020][1];
        a->pos3d_z = b->pos3d_z + sign_ofst_pos1[a->unk_020][2];
    }
}

extern u8 model_work[];
static void sign_num_set(void *arg0, s32 arg1);
static void sign_num_set(void *arg0, s32 arg1) {
    s8 t;

    if (M2C_FIELD(arg0, s8 *, 0x24) != 3) {
        M2C_FIELD(arg0, s8 *, 2) = 0;
        return;
    }
    t = M2C_FIELD(arg0, s8 *, 0x20);
    if (t == 2) {
        M2C_FIELD(arg0, s8 *, 2) = (arg1 < 100) ? 0 : 1;
        M2C_FIELD(arg0, s32 *, 0x28) |= 0x10;
        M2C_FIELD(arg0, s32 *, 0x48) = 0x3E800000;
        M2C_FIELD(arg0, s32 *, 0x4C) = 0x3E3851EC;
        M2C_FIELD(arg0, s32 *, 0x50) = 0x3F800000;
        M2C_FIELD(arg0, s16 *, 0x88) = (arg1 / 100) + 0xF0;
        M2C_FIELD(arg0, u8 **, 0x2C) = model_work + 0x40;
    } else if (t == 3) {
        M2C_FIELD(arg0, s8 *, 2) = (arg1 < 10) ? 0 : 1;
        M2C_FIELD(arg0, s32 *, 0x28) |= 0x10;
        M2C_FIELD(arg0, s32 *, 0x48) = 0x3E800000;
        M2C_FIELD(arg0, s32 *, 0x4C) = 0x3E3851EC;
        M2C_FIELD(arg0, s32 *, 0x50) = 0x3F800000;
        M2C_FIELD(arg0, s16 *, 0x88) = ((arg1 / 10) % 10) + 0xF0;
        M2C_FIELD(arg0, u8 **, 0x2C) = model_work + 0x40;
    } else if (t == 4) {
        M2C_FIELD(arg0, s8 *, 2) = (arg1 != 0) ? 1 : 0;
        M2C_FIELD(arg0, s32 *, 0x28) |= 0x10;
        M2C_FIELD(arg0, s32 *, 0x48) = 0x3E800000;
        M2C_FIELD(arg0, s32 *, 0x4C) = 0x3E3851EC;
        M2C_FIELD(arg0, s32 *, 0x50) = 0x3F800000;
        M2C_FIELD(arg0, s16 *, 0x88) = (arg1 % 10) + 0xF0;
        M2C_FIELD(arg0, u8 **, 0x2C) = model_work + 0x40;
    }
}

static void work_kill(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0) != 0) {
        M2C_FIELD(arg0, s8 *, 4) = 2;
    }
}

s32 next_score_ck(void);
s32 next_score_ck(void) {
    PLW *p1 = &player_work[0];
    PLW *p2 = &player_work[1];

    if ((pl_win_ck(p1) != 0) || (pl_win_ck(p2) != 0)) {
        if (((p1->routine_0 == 1) && (p1->routine_1 == 4)) ||
            ((p1->routine_0 == 1) && (p1->routine_1 == 5)) ||
            ((p2->routine_0 == 1) && (p2->routine_1 == 4)) ||
            ((p2->routine_0 == 1) && (p2->routine_1 == 5)) ||
            ((p1->routine_1 == 6) && (p2->routine_1 == 6))) {
            return 1;
        }
    }
    return 0;
}

extern s32 clr_bonus_wk[];
extern s32 ratio_bonus[4][2];
void ClearBonusCalc(s8 arg0);
void ClearBonusCalc(s8 arg0) {
    struct { s8 p[0x4e4]; s32 v; } *fa_temp_v1_4E4;
    PLW *temp_v1;
    s32 temp_a0_2;
    s16 temp_a3;
    s32 var_a0;
    s32 var_a1;
    s32 var_a1_2;
    s32 var_a2;
    s64 temp_a0;
    s32 temp_a2;
    s8 temp_a2_2;

    if (Sys->unk_03B[0xD5] == 0) {
        if (arg0 >= 0) {
            temp_v1 = &player_work[arg0];
            fa_temp_v1_4E4 = (void *)temp_v1;
            fa_temp_v1_4E4->v = 0;
            if (temp_v1->is_cpu == 0) {
                clr_bonus_wk[1] = 0;
                temp_a0_2 = temp_v1->vital;
                if (temp_a0_2 == 0) {
                    clr_bonus_wk[0] = 0x7530;
                } else {
                    temp_a2 = (s16) temp_a0_2;
                    if (temp_a2 <= M2C_FIELD(temp_v1, s16 *, 0x246)) {
                        clr_bonus_wk[0] = 0x1388;
                    } else {
                        temp_a3 = temp_v1->vital_max;
                        var_a1 = temp_a3 >> 2;
                        if (temp_a3 < 0) {
                            var_a1 = (s32) (temp_a3 + 3) >> 2;
                        }
                        if (temp_a2 <= (var_a1 * 3)) {
                            clr_bonus_wk[0] = 0x2710;
                        } else if (temp_a2 == temp_a3) {
                            clr_bonus_wk[0] = 0x4E20;
                            clr_bonus_wk[1] = 0xC350;
                        }
                    }
                }
                var_a2 = 0;
                var_a1_2 = 0;
                for (; var_a2 < (s32) (u8) temp_v1->unk_190[1]; var_a2++) {
                    if (var_a2 < 9) {
                        var_a1_2 += 0x1388;
                    } else if (var_a2 < 0x11) {
                        var_a1_2 += 0xBB8;
                    } else {
                        var_a1_2 += 0x3E8;
                    }
                }
                if (var_a1_2 > 0xF423F) {
                    var_a1_2 = 0xF423F;
                }
                clr_bonus_wk[2] = var_a1_2;
                clr_bonus_wk[3] = 0;
                if (Sys->unk_13F[7] != 0) {
                    temp_a2_2 = Sys->unk_13F[6];
                    var_a0 = temp_a2_2 * 0x2710;
                    if (temp_a2_2 == 7) {
                        var_a0 += ratio_bonus[temp_v1->ratio][1];
                    } else {
                        var_a0 += ratio_bonus[temp_v1->ratio][0];
                    }
                    clr_bonus_wk[3] = var_a0;
                }
                clr_bonus_wk[4] = 0;
                fa_temp_v1_4E4->v = (s32) (clr_bonus_wk[3] + (clr_bonus_wk[2] + (clr_bonus_wk[0] + clr_bonus_wk[1])));
            }
        }
    }
}

static void push_q(void *arg0, s32 arg1, s32 arg2);
extern s32 clr_bonus_wk[];
void SignBoardSet(s8 arg0, s32 arg1);
void SignBoardSet(s8 arg0, s32 arg1) {
    void *p;
    s32 i;

    if (Sys->unk_03B[0xD5] == 0) {
        i = arg0;
        if (i >= 0) {
            p = (&ctrl_work)[i];
            if (M2C_FIELD(&player_work[i], s8 *, 0x549) == 0) {
                if (arg1 == 0) {
                    push_q(p, 0x1B, clr_bonus_wk[0]);
                    if (clr_bonus_wk[1] != 0) {
                        push_q(p, 0x19, clr_bonus_wk[1]);
                    }
                    if (clr_bonus_wk[2] != 0) {
                        push_q(p, 0x1D, clr_bonus_wk[2]);
                    }
                    work_kill(M2C_FIELD(p, void **, 0xA0));
                    work_kill(M2C_FIELD(p, void **, 0xA4));
                    work_kill(M2C_FIELD(p, void **, 0xA8));
                    return;
                }
                if (clr_bonus_wk[3] != 0) {
                    push_q(p, 0x1C, clr_bonus_wk[3]);
                }
                if (clr_bonus_wk[4] != 0) {
                    push_q(p, 0x1E, clr_bonus_wk[4]);
                }
                if ((Sys->unk_03B[0xCD] != 0) && (Sys->unk_03B[0xCE] >= 3)) {
                    push_q(p, 0x1E, 0x493E0);
                }
                work_kill(M2C_FIELD(p, void **, 0xA0));
                work_kill(M2C_FIELD(p, void **, 0xA4));
                work_kill(M2C_FIELD(p, void **, 0xA8));
            }
        }
    }
}

extern void *ctrl_work;
void SignBoardErase(s8 arg0);
void SignBoardErase(s8 arg0) {
    void *p;
    s32 i;
    i = arg0;
    if (i >= 0) {
        p = (&ctrl_work)[i];
        work_kill(M2C_FIELD(p, void **, 0xA0));
        work_kill(M2C_FIELD(p, void **, 0xA4));
        work_kill(M2C_FIELD(p, void **, 0xA8));
    }
}

static void push_q(void *arg0, s32 arg1, s32 arg2) {
    u8 *q;
    PLW *p;
    s32 i;
    PLW **pp;
    u8 k;

    for (i = 2, pp = (PLW **)((s32)arg0 + 0xA0); i != 0; i--, pp++) {
        p = *pp;
        if (p->work_status != 0 && p->obj_prio == (u8)arg1) {
            if ((u32)(p->obj_prio - 0x14) <= 2U || p->obj_prio == 3) {
                p->routine_0 = 3;
                p->acc_x = arg2;
                return;
            }
        }
    }
    q = (u8 *)arg0 + 0xA0;
    M2C_FIELD((q + M2C_FIELD(arg0, u8 *, 0xFD)), s8 *, 0xC) = arg1;
    k = M2C_FIELD(arg0, u8 *, 0xFD);
    M2C_FIELD(arg0, u8 *, 0xFD) = (u8)(k + 1);
    M2C_FIELD((q + (k * 4)), s32 *, 0x1C) = arg2;
    M2C_FIELD(arg0, u8 *, 0xFD) &= 0xF;
}

static void pull_q(void *arg0, void *arg1);
static void pull_q(void *arg0, void *arg1) {
    u8 temp_a2;
    u8 *temp_a3;

    temp_a3 = (u8 *)arg0 + 0xA0;
    M2C_FIELD(arg1, s8 *, 0x24) = (s8) M2C_FIELD((temp_a3 + M2C_FIELD(arg0, u8 *, 0xFC)), s8 *, 0xC);
    temp_a2 = M2C_FIELD(arg0, u8 *, 0xFC);
    M2C_FIELD(arg0, u8 *, 0xFC) = (u8) (temp_a2 + 1);
    M2C_FIELD(arg1, s32 *, 0x90) = (s32) M2C_FIELD((temp_a3 + (temp_a2 * 4)), s32 *, 0x1C);
    M2C_FIELD(arg0, u8 *, 0xFC) &= 0xF;
}

extern s32 bonus_gp_pts[];
void sign_control(PLW *wk) {
    PLW *pl;
    PLW *em;
    u8 *b;
    s32 i;
    u8 *q;
    s32 v;

    pl = wk->owner;
    em = pl->opp;
    if (wk->routine_0 == 0) {
        wk->routine_0 = wk->routine_0 + 1;
        q = (u8 *)wk + 0xA0;
        for (i = 0, b = q; i < 16; i++) {
            *(s8 *)(b + i + 0xC) = 0;
            *(s32 *)(q + 0x1C) = 0;
            q += 4;
        }
        ((u8 *)wk)[0xFD] = 0;
        ((u8 *)wk)[0xFC] = 0;
    }
    if (wk->unk_022 == 0 && ((s8 *)Sys)[0x115] == pl->slot + 1) {
        wk->unk_022 = 1;
        push_q(wk, 0, bonus_gp_pts[0]);
    }
    if (pl->unk_252[0] != 0) {
        pl->unk_252[0] = 0;
        push_q(wk, 1, bonus_gp_pts[1]);
    }
    if (*(u8 *)&em->unk_1D4[1] != 0) {
        *(u8 *)&em->unk_1D4[1] = 0;
        if (em->routine_2 == 0x13) {
            if (em->unk_022 >= 0) {
                push_q(wk, 0x13, 500);
            } else {
                push_q(wk, 0x13, -1000);
            }
        } else {
            push_q(wk, 0x13, bonus_gp_pts[19]);
        }
    } else if (em->is_cpu == 0 && *(u8 *)&em->reversal_flag != 0) {
        push_q(wk, 2, bonus_gp_pts[2]);
    }
    if (em->unk_1D7[1] > 0) {
        em->unk_1D7[1] = 0;
        if (Sys->unk_000[0x2F] == 0) {
            push_q(wk, 0x14, bonus_gp_pts[20]);
        } else {
            push_q(wk, 0x15, bonus_gp_pts[20]);
        }
        if (em->is_cpu != 0) {
            pl_gp_calc(em->opp, -50, 2);
        }
    }
    if (em->unk_1D7[1] < 0) {
        em->unk_1D7[1] = 0;
        push_q(wk, 0x16, bonus_gp_pts[22]);
        if (em->is_cpu != 0) {
            pl_gp_calc(em->opp, -50, 2);
        }
    }
    if (*(u8 *)&em->unk_17C[5] > 0) {
        *(u8 *)&em->unk_17C[5] = 0;
        push_q(wk, 0x12, bonus_gp_pts[18]);
    }
    if (em->atemi_sign > 0) {
        em->atemi_sign = 0;
        push_q(wk, 0x12, 5000);
    }
    if (em->atemi_sign < 0) {
        em->atemi_sign = 0;
        push_q(wk, 0x12, 3000);
    }
    if (pl->guard_crush != 0) {
        push_q(wk, 0x17, bonus_gp_pts[23]);
    }
    if (em->guard_crush != 0) {
        push_q(wk, 0x18, bonus_gp_pts[24]);
    }
    if (pl->combo_cnt > *(u8 *)&wk->unk_08F) {
        wk->unk_08F = pl->combo_cnt;
        if (pl->combo_cnt >= 2 && wk->pal_id == 0) {
            push_q(wk, 3, 0);
            wk->pal_id = 1;
            wk->is_square = wk->unk_08F = pl->combo_cnt;
        }
    } else if (pl->combo_cnt < *(u8 *)&wk->unk_08F) {
        wk->pal_id = 0;
        wk->unk_08F = 0;
    }
    if (wk->pal_id != 0) {
        u8 c = wk->unk_08F;
        if (c > *(u8 *)&wk->is_square) {
            wk->is_square = c;
        }
    }
    v = em->unk_518[0x23];
    if (v != -1) {
        if (v == 2) {
            switch (em->groove) {
            case -1:
            case 0:
            case 1:
            case 2:
                break;
            case 3:
            case 4:
            case 5:
                v += 1;
                break;
            }
        }
        if (v == 5) {
            if (((s8 *)Sys)[0x110] == 0) {
                if (em->is_cpu == 0) {
                    ((s8 *)(em->slot + (s32)Sys))[0x14C]++;
                    { s8 *p = (s8 *)Sys; if (p[em->slot + 0x14C] > 99) { p[em->slot + 0x14C] = 99; } }
                    if (em->groove == 5) {
                        { s8 *p = (s8 *)Sys; p[em->slot + 0x17C]++; }
                        { s8 *p = (s8 *)Sys; if (p[em->slot + 0x17C] > 99) { p[em->slot + 0x17C] = 99; } }
                    }
                } else {
                    ((s8 *)(pl->slot + (s32)Sys))[0x17A]++;
                    { s8 *p = (s8 *)Sys; if (p[pl->slot + 0x17A] > 99) { p[pl->slot + 0x17A] = 99; } }
                }
            }
            if (((s8 *)Sys)[0x46] == 1) {
                ((s8 *)Sys)[0x1E0] = 3;
            }
        } else if (v >= 2) {
            if (((s8 *)Sys)[0x110] == 0) {
                if (em->is_cpu == 0) {
                    ((s8 *)(em->slot + (s32)Sys))[0x14A]++;
                    { s8 *p = (s8 *)Sys; if (p[em->slot + 0x14A] > 99) { p[em->slot + 0x14A] = 99; } }
                    if (em->groove == 5) {
                        { s8 *p = (s8 *)Sys; p[em->slot + 0x17C]++; }
                        { s8 *p = (s8 *)Sys; if (p[em->slot + 0x17C] > 99) { p[em->slot + 0x17C] = 99; } }
                    }
                } else {
                    ((s8 *)(pl->slot + (s32)Sys))[0x17A]++;
                    { s8 *p = (s8 *)Sys; if (p[pl->slot + 0x17A] > 99) { p[pl->slot + 0x17A] = 99; } }
                }
            }
            if (((s8 *)Sys)[0x46] == 1) {
                ((s8 *)Sys)[0x1E0] = 2;
            }
        } else if (v == 1) {
            ((s8 *)Sys)[0x1E0] = 1;
        }
        push_q(wk, (u8)(v + 0x25), bonus_gp[5]);
        em->unk_518[0x23] = -1;
    }
}

extern s32 bonus_gp_pts[];
static void add_gp_calc(PLW *arg0);
static void add_gp_calc(PLW *arg0) {
    u8 t;
    s32 v;

    t = *(u8 *)&arg0->obj_prio;
    if (t == 3) {
        v = *(u8 *)&arg0->is_square;
        if (v > 0xF) {
            v = 0xF;
        }
        arg0->vel_x += bonus_gp_pts[(u8)((v > 1) ? (u8)(v + 2) : 3)];
        if (arg0->vel_x > 0xF423F) {
            arg0->vel_x = 0xF423F;
        }
        if (arg0->vel_x < -0xF423F) {
            arg0->vel_x = -0xF423F;
        }
    } else if ((t >= 4) && (t < 0x12)) {
        arg0->vel_x += bonus_gp_pts[3];
        if (arg0->vel_x > 0xF423F) {
            arg0->vel_x = 0xF423F;
        }
        if (arg0->vel_x < -0xF423F) {
            arg0->vel_x = -0xF423F;
        }
    }
}

static void add_gp_calc(PLW *arg0);
static void sign_type00_set(PLW *wk);
static void sign_type00_set(PLW *wk) {
    PLW *p;
    PLW *opp;
    s32 i;

    wk->work_status = 1;
    wk->disp_on = 1;
    wk->timer2 = 0;
    wk->timer = 0;
    *(s32 *)((u8 *)wk + 0x104) = 0;
    *(s32 *)((u8 *)wk + 0x100) = 0;
    wk->disp_flags &= ~0x10;
    wk->timer = 0;
    wk->pal_id = 0;
    wk->scale_x = 1.0f;
    wk->scale_y = 1.0f;
    wk->scale_z = 1.0f;
    wk->unk_08F = 0;
    add_gp_calc(wk);
    sign_mess_set(wk, wk->obj_prio);
    p = wk;
    opp = wk->owner->opp;
    for (i = 1; i <= 0xB; i++) {
        p = *(PLW **)((u8 *)p + 0xC);
        p->work_status = wk->work_status;
        p->routine_0 = 0;
        p->routine_1 = 0;
        p->obj_prio = wk->obj_prio;
        p->pal_id = wk->pal_id;
        p->vel_x = wk->vel_x;
        p->unk_08F = 0;
        sign_mess_set(p, p->obj_prio);
        if (p->unk_020 >= 2) {
            if ((p->obj_prio >= 4 && p->obj_prio <= 0x11) || Sys->unk_03B[0xD5] != 0 || opp->is_cpu != 0) {
                p->disp_on = 0;
            } else {
                p->disp_on = 1;
            }
        }
    }
}

typedef struct SignWork {
    /* 0x00 */ s8 unk_00;
    /* 0x01 */ s8 unk_01;
    /* 0x02 */ s8 unk_02;
    /* 0x03 */ s8 unk_03;
    /* 0x04 */ s8 unk_04;
    /* 0x05 */ s8 unk_05;
    /* 0x06 */ u8 pad_06[6];
    /* 0x0C */ struct SignWork *next;
    /* 0x10 */ u8 pad_10[0x14];
    /* 0x24 */ s8 unk_24;
    /* 0x25 */ s8 unk_25;
    /* 0x26 */ u8 pad_26[2];
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ u8 pad_2C[0x20];
    /* 0x4C */ f32 unk_4C;
    /* 0x50 */ u8 pad_50[0x3F];
    /* 0x8F */ s8 unk_8F;
    /* 0x90 */ s32 unk_90;
} SignWork;
static void sign_type00_end();
static void sign_type00_end(arg0)
    SignWork *arg0;
{
    SignWork *p;
    s32 i;

    arg0->unk_00 = 0;
    arg0->unk_04 = 0;
    arg0->unk_05 = 0;
    arg0->unk_02 = 0;
    arg0->unk_4C = 1.0f;
    arg0->unk_28 &= ~0x10;
    arg0->unk_25 = 0;
    arg0->unk_8F = 0;
    p = arg0;
    for (i = 1; i <= 0xB; i++) {
        p = p->next;
        p->unk_00 = arg0->unk_00;
        p->unk_02 = arg0->unk_02;
        p->unk_04 = 0;
        p->unk_05 = 0;
        p->unk_24 = arg0->unk_24;
        p->unk_25 = arg0->unk_25;
        p->unk_8F = 0;
        p->unk_90 = arg0->unk_90;
    }
}

extern u16 sign_mes_time[];
void sign_type00(PLW *wk, PLW *pl);
void sign_type00(PLW *wk, PLW *pl) {
    PLW *p;
    PLW *e;
    s32 n;
    s32 st;

loop:
    st = wk->routine_0;
    if (st == 0) {
        p = wk->link;
        if (((u8 *)p)[0xFC] == ((u8 *)p)[0xFD]) {
            return;
        }
        wk->routine_0 = st + 1;
        wk->routine_1 = 0;
        wk->vel_y = 0;
        pull_q(p, wk);
        wk->is_square = 0;
        sign_type00_set(wk);
    } else {
        if ((s8)st == 2) {
            if (wk->work_status != 0) {
                sign_type00_end(wk, pl);
                gp_point_set(wk, pl);
                goto loop;
            }
        } else if ((s8)st == 3) {
            gp_point_set(wk, pl);
            wk->routine_0 = 1;
            wk->routine_1 = 0;
            wk->vel_y = 0;
            wk->is_square = 0;
            wk->vel_x = wk->acc_x;
            sign_type00_set(wk);
        }
    }
    p = wk->link;
    if (wk->obj_prio == 3) {
        if (((u8 *)wk)[0x8E] < 10) {
            wk->model_id = 0xB1;
            wk->model = model_work + 0x40;
        } else {
            wk->model_id = 0xB0;
            wk->model = model_work + 0x40;
        }
    }
    switch (wk->routine_1) {
    case 0:
        wk->timer++;
        sign_pos_calc(wk);
        if (p->pal_id != 0 || wk->pal_id != 0) {
            if (Sys->unk_13F[1] == 3 && Sys->unk_03B[0xCC] != 0) {
                goto set0;
            }
        } else {
set0:
            wk->pal_id = 1;
        }
        if (wk->pal_id == 0) {
            wk->is_square = ((u8 *)p)[0x8E];
        }
        if (wk->timer > 6) {
            wk->timer = 0;
            wk->routine_1++;
        }
        return;
    case 1:
        if (p->pal_id != 0 || wk->pal_id != 0) {
            if (Sys->unk_13F[1] == 3 && Sys->unk_03B[0xCC] != 0) {
                goto set1;
            }
        } else {
set1:
            wk->pal_id = 1;
        }
        if (wk->pal_id == 0) {
            wk->is_square = ((u8 *)p)[0x8E];
        }
        wk->timer++;
        if (wk->timer > sign_mes_time[wk->obj_prio]) {
            if (wk->obj_prio != 3 || p->pal_id == 0 || wk->pal_id != 0) {
                wk->routine_1++;
                wk->timer = 0;
                wk->disp_flags |= 0x10;
                wk->scale_x = 1.0f;
                wk->scale_y = 1.0f;
                wk->scale_z = 1.0f;
                wk->unk_054 = -0.16666667f;
                gp_point_set(wk, pl);
            }
        }
        return;
    case 2:
        wk->timer++;
        wk->scale_y += wk->unk_054;
        if (wk->scale_y < 0.0f) {
            wk->scale_y = 0.0f;
        }
        if (wk->timer == 5) {
            e = (PLW *)Pull_work(0, 6, 0);
            if (e == 0) {
                return;
            }
            e->move = (void (*)(PLW *))sign_pit_mv;
            e->disp_on = 1;
            e->unk_023 = 4;
            e->disp_flags |= 0x19;
            *(V3W *)&e->pos3d_x = *(V3W *)&wk->pos3d_x;
            e->scale_y = 0.0f;
            e->scale_x = 0.0f;
            e->scale_z = 1.0f;
        }
        if (wk->timer > 6) {
            wk->routine_1++;
            wk->scale_y = 0.0f;
            wk->timer = 0;
        }
        return;
    case 3:
        if (wk->obj_prio == 3) {
            n = ((u8 *)wk)[0x8E] + 2;
            if (n >= 0xD) {
                n = 0xD;
            }
            wk->obj_prio = n;
            wk->routine_1 = 0;
            sign_type00_set(wk);
        } else {
            sign_type00_end(wk, pl);
        }
        return;
    }
}

void sign_type01(PLW *wk);
void sign_type01(PLW *wk) {
    PLW *p;

    if (wk->work_status != 0) {
        wk->work_status = *M2C_FIELD(wk, s8 **, 8);
        p = wk->link;
        if (wk->unk_020 == 0xB) {
            *(s32 *)((u8 *)wk + 0x90) = *(s32 *)((u8 *)p + 0x90);
            sign_mess_set(wk, wk->obj_prio);
        }
        sign_pos_calc_cw(wk, p);
        if (wk->unk_020 == 1 && wk->obj_prio == 3) {
            if (((u8 *)p)[0x8E] < 10) {
                wk->pos3d_x += -0.7f;
            } else if (((u8 *)p)[0x8E] < 100) {
                wk->pos3d_x += -0.35f;
            }
        }
    }
}

extern f32 num_pos_tbl__653[];
void sign_type02(PLW *wk);
void sign_type02(PLW *wk) {
    PLW *p;
    s32 n;
    u8 v;
    u8 w;

    if (wk->work_status != 0) {
        wk->work_status = *M2C_FIELD(wk, s8 **, 8);
        p = wk->link;
        wk->disp_flags = wk->disp_flags & ~0x10;
        wk->disp_flags = wk->disp_flags | (p->disp_flags & 0x10);
        wk->disp_flags = wk->disp_flags | 0x400;
        *(V3W *)&wk->scale_x = *(V3W *)&p->scale_x;
        wk->color_r = 1.0f;
        wk->color_g = 0.1875f;
        wk->color_b = 0.0f;
        v = p->is_square;
        if (v < 10) {
            n = 6;
        } else {
            n = (v < 100) ? 3 : 0;
        }
        wk->pos3d_x = p->pos3d_x + num_pos_tbl__653[wk->unk_020 - 2 + n];
        wk->pos3d_y = p->pos3d_y + sign_ofst_pos[wk->unk_020][1];
        wk->pos3d_z = p->pos3d_z + sign_ofst_pos[wk->unk_020][2];
        sign_num_set(wk, (u8)p->is_square);
        wk->scale_x = wk->scale_x * p->scale_x;
        wk->scale_y = wk->scale_y * p->scale_y;
        wk->scale_z = wk->scale_z * p->scale_z;
        if (wk->unk_020 == 4 && wk->disp_on != 0) {
            if (((u8 *)p)[0x8F] < ((u8 *)p)[0x8E]) {
                p->unk_08F = ((u8 *)p)[0x8E];
                add_gp_calc(p);
            }
        }
    }
}

void sign_type06(PLW *wk, PLW *pl);
void sign_type06(PLW *wk, PLW *pl) {
    PLW *p;

    if (wk->work_status != 0) {
        wk->work_status = *M2C_FIELD(wk, s8 **, 8);
        p = wk->link;
        if ((wk->obj_prio < 4 || wk->obj_prio > 0x11) && Sys->unk_03B[0xD5] == 0 && pl->opp->is_cpu == 0) {
            *(s32 *)((u8 *)wk + 0x90) = *(s32 *)((u8 *)p + 0x90);
            sign_mess_set(wk, wk->obj_prio);
        }
        sign_pos_calc_cw(wk, p);
    }
}

static void sign_mv(void *arg0) {
    sign_jmp_tbl__685[M2C_FIELD(arg0, s8 *, 0x20)](arg0, M2C_FIELD(arg0, s32 *, 0x18));
}

static M2C_UNK sign_pit00_mv(u8 *arg0);
static void sign_pit04_mv(u8 *arg0);
static void sign_pit05_mv(u8 *arg0);
static void sign_pit_mv(void *arg0) {
    s8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, s8 *, 0x23);
    switch (temp_v1) {
    case 0:
        sign_pit00_mv(arg0);
        return;
    case 1:
        sign_pit01_mv(arg0);
        return;
    case 2:
        sign_pit02_mv(arg0);
        return;
    case 3:
        sign_pit03_mv(arg0);
        return;
    case 4:
        sign_pit04_mv(arg0);
        return;
    case 5:
        sign_pit05_mv(arg0);
        /* fallthrough */
    default:
        return;
    }
}

extern f32 init_point__703[][2];
extern f32 half_point__704[][2];
extern f32 end_point__705[][2];
static M2C_UNK sign_pit00_mv(u8 *arg0) {
    s8 st;
    s16 t;

    st = *(s8 *)(arg0 + 4);
    switch (st) {
    case 0:
        *(s8 *)(arg0 + 4) = st + 1;
        *(s8 *)(arg0 + 2) = 1;
        *(f32 *)(arg0 + 0x80) = 0.0f;
        *(f32 *)(arg0 + 0x30) = init_point__703[*(s8 *)(arg0 + 0x20)][0];
        *(f32 *)(arg0 + 0x34) = init_point__703[*(s8 *)(arg0 + 0x20)][1];
        if (*(s8 *)(arg0 + 0x8C) != 0) {
            *(f32 *)(arg0 + 0x30) = -*(f32 *)(arg0 + 0x30);
            *(f32 *)(arg0 + 0x80) = 180.0f;
        }
        *(s16 *)(arg0 + 0x1C) = 4;
        *(s32 *)(arg0 + 0x28) |= 0xD;
        *(f32 *)(arg0 + 0x54) = (half_point__704[*(s8 *)(arg0 + 0x20)][0] - init_point__703[*(s8 *)(arg0 + 0x20)][0]) / 4.0f;
        *(f32 *)(arg0 + 0x58) = (half_point__704[*(s8 *)(arg0 + 0x20)][1] - init_point__703[*(s8 *)(arg0 + 0x20)][1]) / 4.0f;
        *(s16 *)(arg0 + 0x88) = 0xEC;
        *(u8 **)(arg0 + 0x2C) = model_work + 0x40;
        break;
    case 1:
        *(f32 *)(arg0 + 0x30) += *(f32 *)(arg0 + 0x54);
        *(f32 *)(arg0 + 0x34) += *(f32 *)(arg0 + 0x58);
        t = *(s16 *)(arg0 + 0x1C) - 1;
        *(s16 *)(arg0 + 0x1C) = t;
        if ((s16)t <= 0) {
            *(s8 *)(arg0 + 4) += 1;
            *(f32 *)(arg0 + 0x84) = 45.0f;
            *(f32 *)(arg0 + 0x30) = half_point__704[*(s8 *)(arg0 + 0x20)][0];
            *(f32 *)(arg0 + 0x34) = half_point__704[*(s8 *)(arg0 + 0x20)][1];
            *(f32 *)(arg0 + 0x54) = (end_point__705[*(s8 *)(arg0 + 0x20)][0] - half_point__704[*(s8 *)(arg0 + 0x20)][0]) / 4.0f;
            *(f32 *)(arg0 + 0x58) = (end_point__705[*(s8 *)(arg0 + 0x20)][1] - half_point__704[*(s8 *)(arg0 + 0x20)][1]) / 4.0f;
            *(s16 *)(arg0 + 0x1C) = 4;
        }
        break;
    case 2:
        *(f32 *)(arg0 + 0x30) += *(f32 *)(arg0 + 0x54);
        *(f32 *)(arg0 + 0x34) += *(f32 *)(arg0 + 0x58);
        t = *(s16 *)(arg0 + 0x1C) - 1;
        *(s16 *)(arg0 + 0x1C) = t;
        if ((s16)t < 0) {
            Push_work();
        }
        break;
    }
}

static void sign_pit01_mv(void) {

}

static void sign_pit02_mv(void) {

}

static void sign_pit03_mv(void) {

}

extern u8 model_work[];
static void sign_pit04_mv(u8 *arg0) {
    s8 temp_v1;
    s16 temp_v1_2;

    temp_v1 = *(s8 *)(arg0 + 4);
    if (temp_v1 == 0) {
        *(s8 *)(arg0 + 4) = (s8)(temp_v1 + 1);
        *(s16 *)(arg0 + 0x1C) = 0xC;
        *(f32 *)(arg0 + 0x54) = (f32)(2.0f / (f32)*(s16 *)(arg0 + 0x1C));
        *(f32 *)(arg0 + 0x58) = (f32)(90.0f / (f32)*(s16 *)(arg0 + 0x1C));
        *(f32 *)(arg0 + 0x5C) = (f32)(1.0f / (f32)(*(s16 *)(arg0 + 0x1C) / 2));
        *(s16 *)(arg0 + 0x88) = 0xCA;
        *(u8 **)(arg0 + 0x2C) = model_work + 0x40;
        *(s32 *)(arg0 + 0x28) |= 0x20;
        *(f32 *)(arg0 + 0x60) = 0.0f;
    }
    temp_v1_2 = *(s16 *)(arg0 + 0x1C) - 1;
    *(s16 *)(arg0 + 0x1C) = temp_v1_2;
    if ((s16)temp_v1_2 < 0) {
        Push_work();
        return;
    }
    *(f32 *)(arg0 + 0x48) += *(f32 *)(arg0 + 0x54);
    *(f32 *)(arg0 + 0x4C) += *(f32 *)(arg0 + 0x54);
    *(f32 *)(arg0 + 0x84) += *(f32 *)(arg0 + 0x58);
    *(f32 *)(arg0 + 0x60) += *(f32 *)(arg0 + 0x5C);
    if (*(s16 *)(arg0 + 0x1C) == 6) {
        *(f32 *)(arg0 + 0x5C) = -*(f32 *)(arg0 + 0x5C);
    }
}

extern u8 model_work[];
static void sign_pit05_mv(u8 *arg0) {
    s8 temp_v1;
    s16 temp_v1_2;
    s32 base;

    temp_v1 = *(s8 *)(arg0 + 4);
    if (temp_v1 == 0) {
        *(s8 *)(arg0 + 4) = (s8) (temp_v1 + 1);
        *(s16 *)(arg0 + 0x1C) = 0x18;
        *(f32 *)(arg0 + 0x54) = (f32) (1.0f / (f32) *(s16 *)(arg0 + 0x1C));
        base = (*(u8 *)(arg0 + 0x21) != 0) ? 0xFA : 0xDA;
        *(s16 *)(arg0 + 0x88) = base + *(s8 *)(arg0 + 0x20);
        *(u8 **)(arg0 + 0x2C) = model_work + 0x40;
        *(f32 *)(arg0 + 0x100) = 0.0f;
        *(s32 *)(arg0 + 0x38) = 0xC120CCCD;
        *(f32 *)(arg0 + 0x58) = -0.125f;
        *(f32 *)(arg0 + 0x60) = 1.0f;
        *(s32 *)(arg0 + 0x28) = (s32) (*(s32 *)(arg0 + 0x28) | 0x4020);
    }
    temp_v1_2 = *(s16 *)(arg0 + 0x1C) - 1;
    *(s16 *)(arg0 + 0x1C) = temp_v1_2;
    if ((s16) temp_v1_2 < 0) {
        Push_work();
        return;
    }
    if (*(s16 *)(arg0 + 0x1C) < 9) {
        *(f32 *)(arg0 + 0x60) += *(f32 *)(arg0 + 0x58);
    }
    *(f32 *)(arg0 + 0x100) -= *(f32 *)(arg0 + 0x54);
}
