#include "common.h"
#include "plw.h"
static void dm02_move_008(PLW *wk); /* D16: a0 accesses fit PLW */
void dm02_move_017(PLW *wk); /* D16: a0 accesses fit PLW */
PLW *Pull_work(s32 parent, s32 kind, s32 mode); /* D16: object work (handler at PLW.move 0x10); pull.c returns it as void * */
/* D16: data tables typed from asm load widths (try/scratch/d16/census2.py) and row strides; sizes from symbol_addrs */
extern f32 dm02_001_pull_pos[12];
extern f32 dm02_010_pos_tbl[4][3];
extern f32 dm02_ang_move_tbl[2][3];
extern f32 dm02_pos_move_tbl[7][3];
extern f32 dm02_pos_tbl[22][3];
extern f32 mv05_team1_pos[2][3];
extern f32 mv05_team2_pos[12][3];
extern f32 mv05_team3_pos[18][3];
extern f32 mv17_team1_pos[2][3];
extern f32 mv17_team2_pos[36];
extern f32 mv17_team3_pos[54];
#include "m2c.h"
void sel_spark_set(PLW *wk);
static void dm02_move_009_sub(PLW *wk);
static s32 reader_pl_type(PLW *wk);
void dm02_move_000();
void dm02_move_001();
void dm02_move_002();
static void dm02_move_003(PLW *wk);
static void dm02_move_004(PLW *wk);
void dm02_move_005();
void dm02_move_006();
void dm02_move_007();
void dm02_move_009();
void dm02_move_010();
void dm02_move_011();
void dm02_move_012();
void dm02_move_013();
void dm02_move_014();
void dm02_move_015();
void dm02_move_016();
void dm02_move_017();
static void dm02_move();

static void dm02_move(PLW *wk) {
    static void (*id_jmp[])() = {
        dm02_move_000,
        dm02_move_001,
        dm02_move_002,
        dm02_move_003,
        dm02_move_004,
        dm02_move_005,
        dm02_move_006,
        dm02_move_007,
        dm02_move_008,
        dm02_move_009,
        dm02_move_010,
        dm02_move_011,
        dm02_move_012,
        dm02_move_013,
        dm02_move_014,
        dm02_move_015,
        dm02_move_016,
        dm02_move_017
    };
    id_jmp[wk->unk_023]();
}

extern SELECT_WORK SelectWork;
void dm02_move_000();
void dm02_move_000(PLW *wk) {
    s8 temp_a3;

    temp_a3 = wk->routine_0;
    switch (temp_a3) {                              /* irregular */
    case 0:
        if ((s32) SelectWork.unk_0A >= wk->timer) {
            wk->routine_0 = temp_a3 + 1;
            wk->disp_on = 1;
        }
        /* fallthrough */
    case 1:
        break;
    }
}

void dm02_move_001(PLW *wk);
void dm02_move_001(PLW *wk) {
    s8 r;
    s16 t;
    f32 f;

    r = wk->routine_0;
    switch (r) {
    case 0:
        if ((u8)wk->unk_021 == 0) {
            if ((s32)SelectWork.unk_0A >= wk->timer) {
                wk->routine_0 = r + 1;
                wk->disp_on = 1;
                wk->timer = 0x28;
            }
        } else {
            if ((s32)SelectWork.unk_0A >= wk->timer) {
                wk->routine_0 = r + 1;
                wk->disp_flags |= 0x4400;
                M2C_FIELD(wk, s32 *, 0x100) = 0;
                M2C_FIELD(wk, f32 *, 0x104) = 0.0f;
                wk->color_r = 1.0f;
                wk->color_g = 1.0f;
                wk->color_b = 1.0f;
                wk->disp_on = 1;
                if ((u8)wk->unk_021 == 2) {
                    wk->timer = 10;
                } else {
                    wk->timer = 20;
                }
                t = wk->timer;
                f = 0.5f / (f32)(s16)(t + t * (t - 1) / 2);
                wk->unk_070 = f;
                wk->unk_054 = f * (f32)wk->timer;
                wk->unk_070 = -wk->unk_070;
            }
        }
        break;
    case 1:
        if ((u8)wk->unk_021 == 0) {
            switch (wk->routine_1) {
            case 0:
                if (--wk->timer <= 0) {
                    wk->timer = 10;
                    wk->alpha = 1.0f;
                    wk->disp_flags |= 0x20;
                    wk->unk_054 = 1.0f / (f32)wk->timer;
                    wk->routine_1++;
                }
                break;
            case 1:
                if (--wk->timer <= 0) {
                    wk->routine_0++;
                    wk->disp_on = 0;
                } else {
                    wk->alpha = wk->alpha - wk->unk_054;
                }
                break;
            }
        } else {
            if (!(SelectWork.unk_0A & 3)) {
                sel_spark_set(wk);
            }
            switch (wk->routine_1) {
            case 0:
                if (--wk->timer <= 0) {
                    wk->routine_1++;
                    wk->timer = 30;
                    f = 1.0f / (f32)wk->timer;
                    wk->unk_078 = f;
                    wk->unk_05C = f * (f32)wk->timer;
                    wk->unk_078 = -wk->unk_078;
                } else {
                    M2C_FIELD(wk, f32 *, 0x104) = M2C_FIELD(wk, f32 *, 0x104) - wk->unk_054;
                    wk->unk_054 = wk->unk_054 + wk->unk_070;
                }
                break;
            case 1:
                if (--wk->timer <= 0) {
                    wk->routine_0++;
                    wk->disp_on = 0;
                } else {
                    wk->color_r = wk->color_r - wk->unk_05C;
                    wk->unk_05C = wk->unk_05C + wk->unk_078;
                    wk->color_g = wk->color_b = wk->color_r;
                }
                break;
            }
        }
        break;
    case 2:
        Push_work();
        break;
    }
}

extern u8 model_work[];
void dm02_move_002(PLW *wk);
void dm02_move_002(PLW *wk) {
    s8 r;
    s32 t;
    u16 c;

    r = wk->routine_0;
    switch (r) {
    case 0:
        if ((s32)SelectWork.unk_0A < wk->timer) {
            break;
        }
        wk->routine_0 = r + 1;
        wk->disp_on = 1;
    case 1:
        if (SelectWork.unk_18 == 0x30 || SelectWork.unk_18 == 3 || (c = SelectWork.unk_0C) == 0) {
            wk->routine_0++;
            break;
        }
        switch ((u8)wk->unk_021) {
        case 0:
            t = c / 6;
            break;
        case 1:
            t = c / 60;
            break;
        case 2:
            t = c / 600;
            break;
        }
        t %= 10;
        if (wk->vel_x != t + 3) {
            wk->vel_x = t + 3;
            wk->model_id = wk->vel_x;
            wk->model = model_work + 0x40;
        }
        break;
    case 2:
        break;
    }
}

s32 ratio_sel_pl_check(void *arg0);
static void dm02_move_003(PLW *wk) {
    s32 v;
    s32 old;
    u8 n;

    switch (wk->routine_0) {
    case 0:
        if (ratio_sel_pl_check(&player_work[(u8)wk->unk_021]) == 0 || ratio_sel_team_check(&player_work[(u8)wk->unk_021]) == 0) {
            wk->routine_0 = 3;
        } else {
            wk->routine_0++;
        }
    case 1:
        if ((s32)SelectWork.unk_0A < wk->timer) {
            break;
        }
        wk->routine_0++;
        wk->disp_on = 1;
    case 2:
        n = wk->unk_021;
        old = wk->vel_x;
        v = old;
        switch (player_work[n].unk_518[0x15]) {
        case 2:
            if (SelectWork.unk_16[n] != 0) {
                v = 0x10;
            } else {
                v = 0xD;
            }
            break;
        case 3:
            v = 0x10;
            break;
        }
        if (v != old) {
            wk->vel_x = v;
            wk->model_id = wk->vel_x;
            wk->model = model_work + 0x40;
        }
        break;
    case 3:
        Push_work(wk);
        break;
    }
}

static void dm0204_uv_set(void *arg0, s8 arg1);
static void dm02_move_004(PLW *wk);
static void dm02_move_004(PLW *wk) {
    s8 t;
    u8 n;

    switch (wk->routine_0) {
    case 0:
        if (ratio_sel_pl_check(&player_work[(u8)wk->unk_021]) == 0 || ratio_sel_team_check(&player_work[(u8)wk->unk_021]) == 0) {
            wk->routine_0 = 3;
        } else {
            wk->routine_0++;
            wk->disp_flags |= 0x4000;
            wk->char_id = reader_pl_type(wk);
            dm0204_uv_set(wk, wk->char_id);
        }
    case 1:
        if ((s32)SelectWork.unk_0A < wk->timer) {
            break;
        }
        wk->routine_0++;
    case 2:
        t = reader_pl_type(wk);
        if (wk->char_id != t) {
            wk->char_id = t;
            dm0204_uv_set(wk, wk->char_id);
        }
        n = wk->unk_021;
        if (player_work[n].unk_518[0x15] == 2 && SelectWork.unk_16[n] == 0) {
            wk->disp_on = 0;
        } else {
            wk->disp_on = 1;
        }
        break;
    case 3:
        Push_work(wk);
        break;
    }
}

static s32 reader_pl_type(PLW *wk) {
    PLW *p;

    p = &player_work[(u8) wk->unk_021];
    switch (p->unk_518[0x15]) {
    case 2:
        switch (SelectWork.unk_16[p->slot]) {
        case 0:
            return wk->char_id;
        case 1:
            return p->unk_518[4];
        case 2:
            return p->unk_518[5];
        }
        break;
    case 3:
        return p->unk_518[4 + SelectWork.unk_16[p->slot]];
    }
    return p->unk_518[4];
}

extern u8 dm02_pl_type_uv[];
static void dm0204_uv_set(void *arg0, s8 arg1) {
    s32 temp_a1;

    temp_a1 = arg1 * 2;
    M2C_FIELD(arg0, f32 *, 0x100) = ((f32 *)dm02_pl_type_uv)[temp_a1];
    M2C_FIELD(arg0, f32 *, 0x104) = ((f32 *)(dm02_pl_type_uv + 4))[temp_a1];
}

extern s8 rank_demo_jmp__38[];
void dm02_move_005(PLW *wk);
void dm02_move_005(PLW *wk) {
    struct dm02_v3 { f32 a, b, c; };
    PLW *p;
    s8 t;
    s32 v;
    u8 u;

    t = wk->routine_0;
    p = &player_work[(u8)wk->unk_021];
    switch (t) {
    case 0:
        if ((s32)SelectWork.unk_0A < wk->timer) {
            break;
        }
        wk->routine_0 = t + 1;
        wk->disp_on = 1;
        wk->disp_flags |= 0x4000;
        dm0204_uv_set(wk, p->unk_518[4 + wk->unk_020]);
    case 1:
        v = 3 - *(wk->unk_020 + (SelectWork.unk_16[p->slot] * 3 + (rank_demo_jmp__38 + 7 + p->unk_518[0x15] * 9)));
        if (wk->vel_x != v + 0x11) {
            wk->vel_x = v + 0x11;
            wk->model_id = wk->vel_x;
            wk->model = model_work + 0x40;
            dm0204_uv_set(wk, p->unk_518[4 + wk->unk_020]);
        }
        switch (p->unk_518[0x15]) {
        case 1:
            *(struct dm02_v3 *)&wk->pos3d_x = *(struct dm02_v3 *)mv05_team1_pos[(u8)wk->unk_021];
            break;
        case 2:
            u = wk->unk_021;
            *(struct dm02_v3 *)&wk->pos3d_x = *(struct dm02_v3 *)(wk->unk_020 + (SelectWork.unk_16[u] * 2 + (mv05_team2_pos + u * 6)));
            break;
        case 3:
            u = wk->unk_021;
            *(struct dm02_v3 *)&wk->pos3d_x = *(struct dm02_v3 *)(wk->unk_020 + (SelectWork.unk_16[u] * 3 + (mv05_team3_pos + u * 9)));
            break;
        }
        break;
    }
}

extern u8 model_work[];
void dm02_move_006(PLW *wk);
void dm02_move_006(PLW *wk) {
    struct dm02_v3 { f32 a, b, c; };
    s8 t;
    PLW *ow;
    s32 v;

    t = wk->routine_0;
    ow = wk->owner;
    switch (t) {
    case 0:
        if ((s32) SelectWork.unk_0A < wk->timer) {
            break;
        }
        wk->routine_0 = t + 1;
        wk->disp_on = 1;
    case 1:
        v = ow->vel_x - 0x11;
        v += 0x15;
        if (wk->vel_x != v) {
            wk->vel_x = v;
            wk->model_id = wk->vel_x;
            wk->model = model_work + 0x40;
        }
        *(struct dm02_v3 *)&wk->pos3d_x = *(struct dm02_v3 *)&ow->pos3d_x;
        break;
    }
}

void dm02_move_007();
void dm02_move_007(PLW *wk) {
    struct { s8 p[0x1e]; s16 v; } *fa_wk_1E;
    struct { s8 p[0x28]; s32 v; } *fa_wk_28;
    struct { s8 p[0x48]; s32 v; } *fa_wk_48;
    struct { s8 p[0x4c]; f32 v; } *fa_wk_4C;
    struct { s8 p[0x50]; s32 v; } *fa_wk_50;
    struct { s8 p[0x74]; f32 v; } *fa_wk_74;
    s8 temp_a1;

    fa_wk_74 = (void *)wk;
    fa_wk_50 = (void *)wk;
    fa_wk_4C = (void *)wk;
    fa_wk_48 = (void *)wk;
    fa_wk_28 = (void *)wk;
    fa_wk_1E = (void *)wk;
    temp_a1 = wk->routine_0;
    switch (temp_a1) {                              /* irregular */
    case 0:
        wk->routine_0 = temp_a1 + 1;
        fa_wk_28->v = (s32) (fa_wk_28->v | 0x10);
        fa_wk_50->v = 0x3F800000;
        fa_wk_48->v = 0x3F800000;
        fa_wk_4C->v = 0.0f;
        fa_wk_1E->v = (s16) (0x5F - wk->timer);
        fa_wk_74->v = (f32) (1.0f / (f32) fa_wk_1E->v);
        /* fallthrough */
    case 1:
        if ((s32) SelectWork.unk_0A >= wk->timer) {
            wk->routine_0 += 1;
            wk->disp_on = 1;
        case 2:
            fa_wk_1E->v = (s16) (fa_wk_1E->v - 1);
            if (fa_wk_1E->v <= 0) {
                wk->routine_0 += 1;
                fa_wk_4C->v = 1.0f;
                break;
            }
            fa_wk_4C->v = (f32) (fa_wk_4C->v + fa_wk_74->v);
            break;
        }
    case 3:
        break;
    case 4:
        Push_work();
        break;
    }
}

static void dm02_move_008(PLW *wk) {
    extern u8 dm02_move_index_tbl[7][3];
    extern s16 dm02_time_move_tbl[4];
    s8 step;
    f32 d;
    f32 f;

    step = wk->routine_0;
    switch (step) {
    case 0:
        wk->routine_0 = step + 1;
        wk->timer2 = dm02_time_move_tbl[dm02_move_index_tbl[(u8)wk->unk_021][2]];
        wk->timer2 -= wk->timer;
        if (dm02_move_index_tbl[(u8)wk->unk_021][0] != 0) {
            switch (wk->unk_022) {
            case 0:
                f = dm02_pos_move_tbl[dm02_move_index_tbl[(u8)wk->unk_021][0]][0];
                f -= wk->pos3d_x;
                wk->unk_054 = f / (f32)wk->timer2;
                f = dm02_pos_move_tbl[dm02_move_index_tbl[(u8)wk->unk_021][0]][1];
                f -= wk->pos3d_y;
                wk->unk_058 = f / (f32)wk->timer2;
                f = dm02_pos_move_tbl[dm02_move_index_tbl[(u8)wk->unk_021][0]][2];
                f -= wk->pos3d_z;
                wk->unk_05C = f / (f32)wk->timer2;
                wk->unk_078 = 0.0f;
                wk->unk_074 = 0.0f;
                wk->unk_070 = 0.0f;
                break;
            case 1:
                d = (s16)(wk->timer2 + wk->timer2 * (wk->timer2 - 1) / 2);
                f = wk->pos3d_x;
                f = (dm02_pos_move_tbl[dm02_move_index_tbl[(u8)wk->unk_021][0]][0] - f) / d;
                wk->unk_070 = f;
                wk->unk_054 = f * (f32)wk->timer2;
                wk->unk_070 = -wk->unk_070;
                f = dm02_pos_move_tbl[dm02_move_index_tbl[(u8)wk->unk_021][0]][1] - wk->pos3d_y;
                f = f / d;
                wk->unk_074 = f;
                wk->unk_058 = f * (f32)wk->timer2;
                wk->unk_074 = -wk->unk_074;
                f = dm02_pos_move_tbl[dm02_move_index_tbl[(u8)wk->unk_021][0]][2] - wk->pos3d_z;
                f = f / d;
                wk->unk_078 = f;
                wk->unk_05C = f * (f32)wk->timer2;
                wk->unk_078 = -wk->unk_078;
                break;
            }
        } else {
            wk->unk_05C = 0.0f;
            wk->unk_058 = 0.0f;
            wk->unk_054 = 0.0f;
            wk->unk_078 = 0.0f;
            wk->unk_074 = 0.0f;
            wk->unk_070 = 0.0f;
        }
        if (dm02_move_index_tbl[(u8)wk->unk_021][1] != 0) {
            wk->disp_flags |= 0xE;
            switch (wk->unk_022) {
            case 0:
                f = dm02_ang_move_tbl[dm02_move_index_tbl[(u8)wk->unk_021][1]][0];
                f -= wk->rot_x;
                M2C_FIELD(wk, f32 *, 0xA0) = f / (f32)wk->timer2;
                f = dm02_ang_move_tbl[dm02_move_index_tbl[(u8)wk->unk_021][1]][1];
                f -= wk->rot_y;
                M2C_FIELD(wk, f32 *, 0xA4) = f / (f32)wk->timer2;
                f = dm02_ang_move_tbl[dm02_move_index_tbl[(u8)wk->unk_021][1]][2];
                f -= wk->rot_z;
                M2C_FIELD(wk, f32 *, 0xA8) = f / (f32)wk->timer2;
                M2C_FIELD(wk, f32 *, 0xB4) = 0.0f;
                M2C_FIELD(wk, f32 *, 0xB0) = 0.0f;
                M2C_FIELD(wk, f32 *, 0xAC) = 0.0f;
                break;
            case 1:
                d = (s16)(wk->timer2 + wk->timer2 * (wk->timer2 - 1) / 2);
                f = dm02_ang_move_tbl[dm02_move_index_tbl[(u8)wk->unk_021][1]][0] - wk->rot_x;
                f = f / d;
                M2C_FIELD(wk, f32 *, 0xAC) = f;
                M2C_FIELD(wk, f32 *, 0xA0) = f * (f32)wk->timer2;
                M2C_FIELD(wk, f32 *, 0xAC) = -M2C_FIELD(wk, f32 *, 0xAC);
                f = dm02_ang_move_tbl[dm02_move_index_tbl[(u8)wk->unk_021][1]][1] - wk->rot_y;
                f = f / d;
                M2C_FIELD(wk, f32 *, 0xB0) = f;
                M2C_FIELD(wk, f32 *, 0xA4) = f * (f32)wk->timer2;
                M2C_FIELD(wk, f32 *, 0xB0) = -M2C_FIELD(wk, f32 *, 0xB0);
                f = dm02_ang_move_tbl[dm02_move_index_tbl[(u8)wk->unk_021][1]][2] - wk->rot_z;
                f = f / d;
                M2C_FIELD(wk, f32 *, 0xB4) = f;
                M2C_FIELD(wk, f32 *, 0xA8) = f * (f32)wk->timer2;
                M2C_FIELD(wk, f32 *, 0xB4) = -M2C_FIELD(wk, f32 *, 0xB4);
                break;
            }
        } else {
            wk->disp_flags &= ~0xE;
            M2C_FIELD(wk, f32 *, 0xA8) = 0.0f;
            M2C_FIELD(wk, f32 *, 0xA4) = 0.0f;
            M2C_FIELD(wk, f32 *, 0xA0) = 0.0f;
            M2C_FIELD(wk, f32 *, 0xB4) = 0.0f;
            M2C_FIELD(wk, f32 *, 0xB0) = 0.0f;
            M2C_FIELD(wk, f32 *, 0xAC) = 0.0f;
        }
    case 1:
        if ((s32)SelectWork.unk_0A >= wk->timer) {
            wk->routine_0 += 1;
            wk->disp_on = 1;
        case 2:
            wk->timer2 = wk->timer2 - 1;
            if (wk->timer2 <= 0) {
                wk->routine_0 += 1;
                if (dm02_move_index_tbl[(u8)wk->unk_021][0] != 0) {
                    wk->pos3d_x = dm02_pos_move_tbl[dm02_move_index_tbl[(u8)wk->unk_021][0]][0];
                    wk->pos3d_y = dm02_pos_move_tbl[dm02_move_index_tbl[(u8)wk->unk_021][0]][1];
                    wk->pos3d_z = dm02_pos_move_tbl[dm02_move_index_tbl[(u8)wk->unk_021][0]][2];
                }
                if (dm02_move_index_tbl[(u8)wk->unk_021][1] != 0) {
                    wk->rot_x = dm02_ang_move_tbl[dm02_move_index_tbl[(u8)wk->unk_021][1]][0];
                    wk->rot_y = dm02_ang_move_tbl[dm02_move_index_tbl[(u8)wk->unk_021][1]][1];
                    wk->rot_z = dm02_ang_move_tbl[dm02_move_index_tbl[(u8)wk->unk_021][1]][2];
                }
                break;
            }
            wk->pos3d_x = wk->pos3d_x + wk->unk_054;
            wk->unk_054 = wk->unk_054 + wk->unk_070;
            wk->pos3d_y = wk->pos3d_y + wk->unk_058;
            wk->unk_058 = wk->unk_058 + wk->unk_074;
            wk->pos3d_z = wk->pos3d_z + wk->unk_05C;
            wk->unk_05C = wk->unk_05C + wk->unk_078;
            { f32 *r = (f32 *)((u8 *)wk + 0xA0);
            wk->rot_x = wk->rot_x + r[0];
            r[0] = r[0] + r[3]; }
            wk->rot_y += M2C_FIELD(wk, f32 *, 0xA4);
            M2C_FIELD(wk, f32 *, 0xA4) += M2C_FIELD(wk, f32 *, 0xB0);
            wk->rot_z += M2C_FIELD(wk, f32 *, 0xA8);
            M2C_FIELD(wk, f32 *, 0xA8) += M2C_FIELD(wk, f32 *, 0xB4);
            break;
        }
    case 3:
        break;
    }
}

extern u8 uv009_tbl[];
void dm02_move_009(PLW *wk);
void dm02_move_009(PLW *wk) {
    s8 temp_a2;

    temp_a2 = wk->routine_0;
    switch (temp_a2) {                              /* irregular */
    case 0:
        if ((s32) SelectWork.unk_0A >= wk->timer) {
            wk->routine_0 = temp_a2 + 1;
            wk->disp_on = 1;
            wk->timer = 0x1E;
            if (ratio_sel_pl_check(&player_work[(u8) wk->unk_021]) == 0) {
                wk->routine_0 = 3;
                dm02_move_009_sub(wk);
                return;
            }
            wk->disp_flags |= 0x4000;
        case 1:
            {
                f32 *base0 = (f32 *)uv009_tbl;
                f32 *base1 = (f32 *)(uv009_tbl + 4);
                M2C_FIELD(wk, f32 *, 0x100) = *(f32 *)((u8 *)base0 + ((SelectWork.unk_0A & 3) * 8));
                M2C_FIELD(wk, f32 *, 0x104) = *(f32 *)((u8 *)base1 + ((SelectWork.unk_0A & 3) * 8));
            }
            wk->timer -= 1;
            if (wk->timer <= 0) {
                wk->routine_0 += 1;
                wk->disp_flags &= ~0x4000;
            case 2:
                dm02_move_009_sub(wk);
            }
        } else {
        case 3:
            break;
        }
        break;
    }
}

static void dm02_move_009_sub(PLW *wk) {
    s32 u;
    s8 k;
    s32 v;
    PLW *p;

    u = (u8)wk->unk_021;
    p = &player_work[u];
    k = p->unk_518[0x15];
    switch (k) {
    case 1:
        if (u != 0) {
            v = 0x49;
        } else {
            v = 0x2D;
        }
        break;
    case 2:
        if (u != 0) {
            v = 0x4A;
        } else {
            v = 0x2E;
        }
        v += wk->unk_020 + SelectWork.unk_16[u] * k;
        break;
    case 3:
        if (u != 0) {
            v = 0x50;
        } else {
            v = 0x34;
        }
        v += wk->unk_020 + SelectWork.unk_16[u] * k;
        break;
    }
    wk->pos3d_x = 0.0f;
    wk->pos3d_y = 0.0f;
    wk->pos3d_z = -34.98f;
    wk->disp_flags |= 1;
    if (wk->vel_x != v) {
        wk->vel_x = v;
        wk->model_id = wk->vel_x;
        wk->model = model_work + 0x40;
    }
}

static void dm02_00_set3(PLW *wk);
f32 stg_tblmove_calc(void *, s32, s32, s32);
extern s8 dm02_010_tbl[8];
extern f32 dm02_ang_tbl[5][3];
void dm02_move_010(PLW *wk);
void dm02_move_010(PLW *wk) {
    typedef struct { f32 x, y, z; } V3;
    s32 id;
    s8 t;
    u8 n;
    f32 f;

    t = wk->routine_0;
    switch (t) {
    case 0:
        if ((s32)SelectWork.unk_0A < wk->timer) {
            break;
        }
        wk->routine_0 = t + 1;
        wk->disp_on = 1;
        wk->disp_flags |= 8;
        *(V3 *)&wk->pos3d_x = *(V3 *)dm02_010_pos_tbl[(u8)wk->unk_021];
        *(V3 *)&wk->rot_x = *(V3 *)dm02_ang_tbl[0];
        if (wk->unk_022 == 0) {
            wk->disp_flags |= 0x400;
            wk->color_r_bits = 0;
            wk->color_g_bits = 0;
            wk->color_b_bits = 0;
            wk->timer2 = 0;
        }
    case 1:
        if (wk->unk_022 == 0) {
            if (++wk->timer2 >= 120) {
                wk->timer2 = 0;
            }
            f = stg_tblmove_calc(dm02_010_tbl, 120, wk->timer2, 2);
            wk->color_r = f;
            wk->color_b = f;
            wk->color_g = f;
        }
        n = wk->unk_021;
        switch (player_work[n].unk_518[0x15]) {
        case 1:
            if (wk->unk_022 != 0) {
                id = 0x43;
            } else {
                id = 0x3D;
            }
            break;
        case 2:
            switch (SelectWork.unk_16[n]) {
            case 0:
                *(V3 *)&wk->pos3d_x = *(V3 *)dm02_010_pos_tbl[n];
                *(V3 *)&wk->rot_x = *(V3 *)dm02_ang_tbl[0];
                if (wk->unk_022 != 0) {
                    id = 0x44;
                } else {
                    id = 0x3E;
                }
                break;
            case 1:
                *(V3 *)&wk->pos3d_x = ((V3 *)dm02_010_pos_tbl[2])[(u8)n];
                *(V3 *)&wk->rot_x = *(V3 *)dm02_ang_tbl[0];
                if (wk->unk_022 != 0) {
                    id = 0x45;
                } else {
                    id = 0x3F;
                }
                break;
            case 2:
                *(V3 *)&wk->pos3d_x = ((V3 *)dm02_010_pos_tbl[2])[(u8)n];
                *(V3 *)&wk->rot_x = *(V3 *)dm02_ang_tbl[4];
                if (wk->unk_022 != 0) {
                    id = 0x45;
                } else {
                    id = 0x3F;
                }
                break;
            }
            break;
        case 3:
            if (wk->unk_022 != 0) {
                id = 0x46;
            } else {
                id = 0x40;
            }
            id += SelectWork.unk_16[n];
            break;
        }
        if (wk->vel_x != id) {
            wk->vel_x = id;
            wk->model_id = wk->vel_x;
            wk->model = model_work + 0x40;
        }
        if (SelectWork.unk_18 & (1 << (u8)wk->unk_021)) {
            if (wk->unk_022 == 0) {
                wk->routine_0++;
                wk->timer = 50;
                dm02_00_set3(wk);
                return;
            }
            wk->routine_0 = 3;
            return;
        }
        break;
    case 2:
        wk->timer -= 1;
        if (wk->timer <= 0) {
            wk->routine_0++;
            wk->color_b_bits = 0;
            wk->color_g_bits = 0;
            wk->color_r_bits = 0;
            wk->timer = 0;
            return;
        }
        if (++wk->timer2 >= 8) {
            wk->timer2 = 0;
        }
        f = stg_tblmove_calc(dm02_010_tbl, 8, wk->timer2, 2);
        wk->color_r = f;
        wk->color_b = f;
        wk->color_g = f;
        break;
    case 3:
        break;
    }
}

void dm02_move_011(PLW *wk);
void dm02_move_011(PLW *wk) {
    s32 v;
    PLW *p;
    s8 t;
    s8 m;

    p = &player_work[(u8)wk->unk_021];
    t = wk->routine_0;
    switch (t) {
    case 0:
        wk->routine_0 = t + 1;
        if (ratio_sel_pl_check(&player_work[(u8)wk->unk_021]) == 0 || ratio_sel_team_check(&player_work[(u8)wk->unk_021]) == 0) {
            wk->routine_0 = 3;
            break;
        }
    case 1:
        if ((s32)SelectWork.unk_0A < wk->timer) {
            break;
        }
        wk->routine_0++;
        wk->disp_on = 1;
    case 2:
        m = (s8)((s8)(SelectWork.unk_16[(u8)wk->unk_021] + wk->unk_022) + 3) % 3;
        switch (p->unk_518[0x15]) {
        case 2:
            v = m + 0x22;
            break;
        case 3:
            v = m + 0x25;
            break;
        }
        if (wk->vel_x != v) {
            wk->vel_x = v;
            wk->model_id = wk->vel_x;
            wk->model = model_work + 0x40;
        }
        break;
    case 3:
        Push_work(wk);
        break;
    }
}

void dm02_move_012(PLW *wk) {
    f32 flSin(f32);
    PLW *p;
    s8 team;
    s8 save;
    s16 t;
    s16 t2;

    if (wk->vel_x >= 0x1E) {
        team = 1;
    } else {
        team = 0;
    }
    switch (wk->routine_0) {
    case 0:
        p = &player_work[team];
        if (ratio_sel_pl_check(p) == 0 || ratio_sel_team_check(p) == 0) {
            wk->routine_0 = 9;
            break;
        }
        if (wk->unk_022 != 0) {
            wk->disp_flags |= 0x20;
            wk->alpha = 0.9f;
        }
    case 1:
    case 2:
        save = wk->unk_022;
        wk->unk_022 = 1;
        dm02_move_008(wk);
        wk->unk_022 = save;
        break;
    case 3:
        wk->routine_0 += 1;
        wk->char_id = SelectWork.unk_16[team];
        wk->unk_054 = wk->pos3d_x;
        wk->step = 0;
        wk->timer = 0;
        wk->timer2 = 0x28;
    case 4:
        if (SelectWork.unk_18 & (1 << team)) {
            wk->routine_0 = 6;
            break;
        }
        wk->routine_0 += 1;
    case 5:
        wk->timer += 1;
        t = wk->timer;
        t2 = wk->timer2;
        if (t >= t2) {
            wk->timer = 0;
            wk->routine_0 = 4;
            break;
        }
        switch (wk->vel_x) {
        case 0x1A:
        case 0x1B:
        case 0x1E:
        case 0x1F:
            wk->pos3d_x = wk->unk_054 - 0.5f * flSin(3.1415927f * ((180.0f / (f32)t2) * (f32)t) / 180.0f);
            break;
        default:
            wk->pos3d_x = wk->unk_054 + 0.5f * flSin(3.1415927f * ((180.0f / (f32)t2) * (f32)t) / 180.0f);
            break;
        }
        break;
    case 6:
    case 7:
    case 8:
        break;
    case 9:
        Push_work(wk);
        break;
    }
}


void dm02_move_013();
void dm02_move_013(PLW *wk) {
    PLW *temp_a3;
    s8 temp_a2;

    temp_a2 = wk->routine_0;
    temp_a3 = wk->owner;
    switch (temp_a2) {                              /* irregular */
    case 0:
        wk->routine_0 = temp_a2 + 1;
        wk->disp_on = 1;
        /* fallthrough */
    case 1:
        if (temp_a3->timer == 0) {
            wk->routine_0 += 1;
            wk->disp_on = 0;
        }
        wk->color_r = (f32) temp_a3->color_r;
        wk->color_g = (f32) temp_a3->color_g;
        wk->color_b = (f32) temp_a3->color_b;
        break;
    case 2:
        Push_work();
        break;
    }
}

void dm02_move_014(PLW *wk);
void dm02_move_014(PLW *wk) {
    s8 temp_a2;

    temp_a2 = wk->routine_0;
    switch (temp_a2) {                              /* irregular */
    case 0:
        if ((s32) SelectWork.unk_0A >= 0x37) {
            wk->routine_0 = temp_a2 + 1;
            wk->timer = 0x32;
            wk->disp_on = 1;
            CpSnd_sl_vo_Req((((u8) wk->unk_021 * 4) + 1) & 0xFF, 8, 0);
            break;
        }
        break;
    case 1:
        wk->timer -= 1;
        if (wk->timer <= 0) {
            wk->routine_0 += 1;
            wk->disp_on = 0;
            return;
        }
        break;
    case 2:
        Push_work();
        break;
    }
}

void dm02_move_015(PLW *wk);
void dm02_move_015(PLW *wk) {
    typedef struct { f32 x, y, z; } V3;
    extern u16 dm02_015_tbl[2];
    s8 temp_a2;
    *(V3 *)&wk->pos3d_x = *(V3 *)&wk->owner->pos3d_x;
    switch (wk->routine_0) {
    case 0:
        if (ratio_sel_pl_check(&player_work[wk->unk_022]) != 0) {
            if (ratio_sel_team_check(&player_work[wk->unk_022]) == 0) {
block_9:
                wk->routine_0 = 4;
                break;
            }
            wk->routine_0 += 1;
        case 1:
            if ((s32) SelectWork.unk_0A >= wk->timer) {
                wk->routine_0 += 1;
                wk->char_id = SelectWork.unk_16[wk->unk_022];
            case 2:
                temp_a2 = wk->unk_022;
                if (SelectWork.unk_18 & (1 << temp_a2)) {
                    wk->routine_0 = 4;
                    wk->disp_on = 0;
                    break;
                }
                if (wk->char_id != SelectWork.unk_16[temp_a2]) {
                    wk->char_id = SelectWork.unk_16[temp_a2];
                    if (dm02_015_tbl[(u8) wk->unk_021] & (player_work[wk->unk_022].psw_src[2] | player_work[wk->unk_022].psw_src[8])) {
                        wk->routine_0 += 1;
                        wk->disp_on = 1;
                        wk->timer = 2;
                        break;
                    }
                    wk->disp_on = 0;
                    break;
                }
                wk->disp_on = 0;
                break;
            }
            break;
        }
        goto block_9;
    case 3:
        wk->timer -= 1;
        if (wk->timer <= 0) {
            wk->routine_0 = 2;
            break;
        }
        break;
    case 4:
        Push_work(wk);
        break;
    }
}

void dm02_move_016();
void dm02_move_016(PLW *wk) {
    struct { s8 p[0x1c]; s16 v; } *fa_wk_1C;
    struct { s8 p[0x30]; f32 v; } *fa_wk_30;
    struct { s8 p[0x34]; f32 v; } *fa_wk_34;
    struct { s8 p[0x58]; f32 v; } *fa_wk_58;
    s8 temp_a1;

    fa_wk_58 = (void *)wk;
    fa_wk_34 = (void *)wk;
    fa_wk_30 = (void *)wk;
    fa_wk_1C = (void *)wk;
    temp_a1 = wk->routine_0;
    switch (temp_a1) {                              /* irregular */
    case 0:
        wk->routine_0 = temp_a1 + 1;
        fa_wk_1C->v = 8;
        /* fallthrough */
    case 1:
        if (SelectWork.unk_0A & 1) {
            wk->disp_on = 1;
        } else {
            wk->disp_on = 0;
        }
        fa_wk_1C->v = (s16) (fa_wk_1C->v - 1);
        if (fa_wk_1C->v < 0) {
            wk->routine_0 += 1;
            wk->disp_on = 0;
            break;
        }
        fa_wk_30->v = (f32) (fa_wk_30->v + wk->unk_054);
        fa_wk_34->v = (f32) (fa_wk_34->v + fa_wk_58->v);
        fa_wk_58->v = (f32) (fa_wk_58->v + wk->unk_074);
        break;
    case 2:
        Push_work();
        break;
    }
}

extern s8 rank_demo_jmp__38[];
void dm02_move_017(PLW *wk) {
    struct dm02_v3 { f32 a, b, c; };
    PLW *p;
    s8 t;
    s32 v;
    u8 u;

    t = wk->routine_0;
    p = &player_work[(u8)wk->unk_021];
    switch (t) {
    case 0:
        if ((s32)SelectWork.unk_0A < wk->timer) {
            break;
        }
        wk->routine_0 = t + 1;
        wk->disp_on = 1;
    case 1:
        v = *(wk->unk_020 + (SelectWork.unk_16[p->slot] * 3 + (rank_demo_jmp__38 + 7 + p->unk_518[0x15] * 9)));
        if (wk->vel_x != v + 0x65) {
            wk->vel_x = v + 0x65;
            wk->model_id = wk->vel_x;
            wk->model = model_work + 0x40;
        }
        switch (p->unk_518[0x15]) {
        case 1:
            *(struct dm02_v3 *)&wk->pos3d_x = *(struct dm02_v3 *)mv17_team1_pos[(u8)wk->unk_021];
            break;
        case 2:
            u = wk->unk_021;
            *(struct dm02_v3 *)&wk->pos3d_x = *(struct dm02_v3 *)(wk->unk_020 * 3 + (SelectWork.unk_16[u] * 6 + (mv17_team2_pos + u * 18)));
            break;
        case 3:
            u = wk->unk_021;
            *(struct dm02_v3 *)&wk->pos3d_x = *(struct dm02_v3 *)(wk->unk_020 * 3 + (SelectWork.unk_16[u] * 9 + (mv17_team3_pos + u * 27)));
            break;
        }
        break;
    }
}

typedef struct { u16 id; s8 pos; u8 ang; s8 f4; s8 f5; s8 f6; s8 f7; s16 timer; } DM02_SET;
extern DM02_SET dm02_00_tbl[22];
extern DM02_SET dm02_00_tbl2[4];
extern f32 dm02_ang_tbl[5][3];
void dm02_00_set(PLW *wk);
void dm02_00_set(PLW *wk) {
    typedef struct { f32 x, y, z; } V3;
    PLW *w;
    PLW *w2;
    s32 i;
    DM02_SET *t;
    PLW *par;
    DM02_SET *t2;
    s32 j;

    t = dm02_00_tbl;
    for (i = 0; i < 22U; i++) {
        if ((w = Pull_work(0, 5, 1)) == 0) {
            return;
        }
        w->move = dm02_move;
        w->disp_on = 0;
        w->vel_x = t->id;
        w->model_id = (s16)w->vel_x;
        w->model = model_work + 0x40;
        *(V3 *)&w->pos3d_x = *(V3 *)dm02_pos_tbl[t->pos];
        *(V3 *)&w->rot_x = *(V3 *)dm02_ang_tbl[t->ang];
        w->timer = t->timer;
        w->unk_023 = t->f5;
        w->unk_021 = t->f6;
        w->unk_022 = t->f4;
        w->timer2 = 0;
        t++;
        w->disp_flags = 1;
    }
    t2 = dm02_00_tbl2;
    for (j = 0; j < 4U; j++, t2++) {
        if ((par = Pull_work(0, 5, 1)) == 0) {
            return;
        }
        par->move = dm02_move;
        par->disp_on = 0;
        par->vel_x = t2->id;
        par->model_id = (s16)par->vel_x;
        par->model = model_work + 0x40;
        *(V3 *)&par->pos3d_x = *(V3 *)dm02_pos_tbl[t2->pos];
        *(V3 *)&par->rot_x = *(V3 *)dm02_ang_tbl[t2->ang];
        par->timer = t2->timer;
        par->unk_023 = t2->f5;
        par->unk_021 = t2->f6;
        par->unk_022 = t2->f4;
        par->timer2 = 0;
        par->disp_flags = 1;
        w2 = Pull_work((s32)par, 5, 2);
        if (w2 == 0) {
            return;
        }
        w2->move = dm02_move;
        w2->disp_on = 0;
        w2->vel_x = j + 0x61;
        w2->model_id = (s16)w2->vel_x;
        w2->model = model_work + 0x40;
        *(V3 *)&w2->pos3d_x = *(V3 *)&par->pos3d_x;
        *(V3 *)&w2->rot_x = *(V3 *)&par->rot_x;
        w2->timer = par->timer;
        w2->unk_023 = 0xF;
        w2->unk_021 = j & 1;
        if (j >= 2) {
            w2->unk_022 = 1;
            w2->color_r = 0.0f;
            w2->color_g = 0.2f;
            w2->color_b = 1.0f;
        } else {
            w2->unk_022 = 0;
            w2->color_r = 1.0f;
            w2->color_g = 0.16799999773f;
            w2->color_b = 0.0f;
        }
        w2->timer2 = 0;
        w2->disp_flags = 0x401;
        w2->owner = par;
    }
}

static M2C_UNK dm02_00_set2_sub(s32 arg0, s32 arg1);
static M2C_UNK dm02_00_set2_sub(s32 arg0, s32 arg1) {
    typedef struct { f32 x, y, z; } V3;
    PLW *w;
    PLW *w2;
    s8 i;

    if ((w = Pull_work(0, 5, 1)) == 0) return;
    w->move = dm02_move;
    w->disp_on = 0;
    w->vel_x = 0x11;
    w->model_id = (s16)w->vel_x;
    w->model = model_work + 0x40;
    *(V3 *)&w->pos3d_x = *(V3 *)dm02_pos_tbl[0];
    *(V3 *)&w->rot_x = *(V3 *)dm02_ang_tbl[0];
    w->timer = 0x58;
    w->unk_023 = 5;
    w->unk_021 = arg0;
    w->unk_020 = arg1;
    w->unk_022 = 0;
    w->timer2 = 0;
    w->disp_flags = 1;
    if ((w2 = Pull_work((s32)w, 5, 2)) == 0) return;
    w2->move = dm02_move;
    w2->disp_on = 0;
    w2->vel_x = 0x15;
    w2->model_id = (s16)w2->vel_x;
    w2->model = model_work + 0x40;
    *(V3 *)&w2->pos3d_x = *(V3 *)dm02_pos_tbl[0];
    *(V3 *)&w2->rot_x = *(V3 *)dm02_ang_tbl[0];
    w2->timer = 0x58;
    w2->unk_023 = 6;
    w2->unk_021 = arg0;
    w2->unk_020 = arg1;
    w2->unk_022 = 0;
    w2->timer2 = 0;
    w2->disp_flags = 1;
    w2->owner = w;
    if ((w = Pull_work(0, 5, 1)) == 0) return;
    w->move = dm02_move;
    w->disp_on = 0;
    *(V3 *)&w->rot_x = *(V3 *)dm02_ang_tbl[0];
    switch (player_work[(u8)arg0].unk_518[0x15]) {
    case 1:
        w->vel_x = 0x59;
        break;
    case 2:
        w->vel_x = (s8)arg1 + 0x5A;
        break;
    case 3:
        w->vel_x = (s8)arg1 + 0x5C;
        break;
    }
    w->model_id = (s16)w->vel_x;
    w->model = model_work + 0x40;
    if (arg0 != 0) {
        *(V3 *)&w->pos3d_x = *(V3 *)dm02_pos_tbl[11];
    } else {
        *(V3 *)&w->pos3d_x = *(V3 *)dm02_pos_tbl[0];
    }
    w->pos3d_z_bits = 0xC20BEB85;
    w->timer = 0x37;
    w->unk_023 = 9;
    w->unk_021 = arg0;
    w->unk_020 = arg1;
    w->unk_022 = 0;
    w->timer2 = 0;
    w->disp_flags = 1;
    for (i = 0; i < 2; i++) {
        if ((w = Pull_work(0, 5, 1)) == 0) return;
        w->move = dm02_move;
        w->disp_on = 0;
        if (arg0 != 0) {
            *(V3 *)&w->pos3d_x = *(V3 *)dm02_pos_tbl[11];
        } else {
            *(V3 *)&w->pos3d_x = *(V3 *)dm02_pos_tbl[0];
        }
        *(V3 *)&w->rot_x = *(V3 *)dm02_ang_tbl[0];
        w->vel_x = 0x3D;
        w->model_id = (s16)w->vel_x;
        w->model = model_work + 0x40;
        w->timer = 0x37;
        w->unk_023 = 0xA;
        w->unk_021 = arg0;
        w->unk_020 = arg1;
        w->unk_022 = i;
        w->timer2 = 0;
        w->disp_flags = 1;
    }
    if ((w = Pull_work(0, 5, 1)) == 0) return;
    w->move = dm02_move;
    w->disp_on = 0;
    w->vel_x = 0x65;
    w->model_id = (s16)w->vel_x;
    w->model = model_work + 0x40;
    *(V3 *)&w->pos3d_x = *(V3 *)dm02_pos_tbl[0];
    *(V3 *)&w->rot_x = *(V3 *)dm02_ang_tbl[0];
    w->timer = 0x58;
    w->unk_023 = 0x11;
    w->unk_021 = arg0;
    w->unk_020 = arg1;
    w->unk_022 = 0;
    w->timer2 = 0;
    w->disp_flags = 1;
}

static M2C_UNK dm02_00_set2_sub(s32 arg0, s32 arg1);

void dm02_00_set2(void) {
    s32 var_s2;
    s32 var_s0;
    PLW *var_s1;

    var_s0 = 0;
    var_s1 = player_work;
    while ((var_s0 & 0xFF) < 2) {
        for (var_s2 = 0; (s8)var_s2 < var_s1->unk_518[0x15];
             var_s2 = (s8)(var_s2 + 1)) {
            dm02_00_set2_sub(var_s0, var_s2);
        }
        var_s0 = (var_s0 + 1) & 0xFF;
        var_s1 = (PLW *)((u8 *)var_s1 + 0x5D0);
    }
}

typedef struct { f32 x, y, z; } Vec3;
extern u8 model_work[];
extern f32 dm02_ang_tbl[5][3];
static void dm02_00_set3(PLW *wk) {
    struct { s8 p[0x1c]; s16 v; } *fa_temp_v0_1C;
    struct { s8 p[0x1e]; s16 v; } *fa_temp_v0_1E;
    struct { s8 p[0x21]; u8 v; } *fa_temp_v0_21;
    struct { s8 p[0x22]; s8 v; } *fa_temp_v0_22;
    struct { s8 p[0x23]; s8 v; } *fa_temp_v0_23;
    struct { s8 p[0x28]; s32 v; } *fa_temp_v0_28;
    struct { s8 p[0x30]; f32 v; } *fa_temp_v0_30;
    struct { s8 p[0x34]; s32 v; } *fa_temp_v0_34;
    struct { s8 p[0x38]; s32 v; } *fa_temp_v0_38;
    struct { s8 p[0x88]; s16 v; } *fa_temp_v0_88;
    struct { s8 p[0x90]; s32 v; } *fa_temp_v0_90;
    struct { s8 p[0x2]; s8 v; } *fa_temp_v0_2;
    void *temp_v0;

    temp_v0 = (void *) (Pull_work((s32) wk, 5, 2));
    fa_temp_v0_2 = (void *)temp_v0;
    fa_temp_v0_90 = (void *)temp_v0;
    fa_temp_v0_88 = (void *)temp_v0;
    fa_temp_v0_38 = (void *)temp_v0;
    fa_temp_v0_34 = (void *)temp_v0;
    fa_temp_v0_30 = (void *)temp_v0;
    fa_temp_v0_28 = (void *)temp_v0;
    fa_temp_v0_23 = (void *)temp_v0;
    fa_temp_v0_22 = (void *)temp_v0;
    fa_temp_v0_21 = (void *)temp_v0;
    fa_temp_v0_1E = (void *)temp_v0;
    fa_temp_v0_1C = (void *)temp_v0;
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(), 0x10) = dm02_move;
        fa_temp_v0_2->v = 0;
        fa_temp_v0_90->v = 0x5F;
        fa_temp_v0_88->v = (s16) fa_temp_v0_90->v;
        M2C_FIELD(temp_v0, u8 **, 0x2C) = (u8 *) (model_work + 0x40);
        fa_temp_v0_30->v = -16.914f;
        fa_temp_v0_34->v = 0x408E9FBE;
        fa_temp_v0_38->v = 0xC20C051F;
        if ((u8) wk->unk_021 != 0) {
            f32 d = 33.828f;
            fa_temp_v0_30->v = fa_temp_v0_30->v + d;
        }
        *(Vec3 *)((u8 *)temp_v0 + 0x7C) = *(Vec3 *)dm02_ang_tbl;
        fa_temp_v0_1C->v = 0;
        fa_temp_v0_1E->v = 0;
        fa_temp_v0_23->v = 0xD;
        fa_temp_v0_21->v = *(u8 *)&wk->unk_021;
        fa_temp_v0_22->v = (s8) wk->unk_022;
        fa_temp_v0_28->v = 0x401;
        M2C_FIELD(temp_v0, PLW **, 0x18) = wk;
    }
}

void dm02_00_set4(PLW *wk);
void dm02_00_set4(PLW *wk) {
    struct set4_vec3 { f32 x, y, z; };
    struct { s8 p[0x1c]; s16 v; } *fa_temp_v0_1C;
    struct { s8 p[0x1e]; s16 v; } *fa_temp_v0_1E;
    struct { s8 p[0x21]; s8 v; } *fa_temp_v0_21;
    struct { s8 p[0x22]; s8 v; } *fa_temp_v0_22;
    struct { s8 p[0x23]; s8 v; } *fa_temp_v0_23;
    struct { s8 p[0x28]; s32 v; } *fa_temp_v0_28;
    struct { s8 p[0x30]; f32 v; } *fa_temp_v0_30;
    struct { s8 p[0x34]; s32 v; } *fa_temp_v0_34;
    struct { s8 p[0x38]; s32 v; } *fa_temp_v0_38;
    struct { s8 p[0x88]; s16 v; } *fa_temp_v0_88;
    struct { s8 p[0x90]; s32 v; } *fa_temp_v0_90;
    struct { s8 p[0x2]; s8 v; } *fa_temp_v0_2;
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 5, 1));
    fa_temp_v0_2 = (void *)temp_v0;
    fa_temp_v0_90 = (void *)temp_v0;
    fa_temp_v0_88 = (void *)temp_v0;
    fa_temp_v0_38 = (void *)temp_v0;
    fa_temp_v0_34 = (void *)temp_v0;
    fa_temp_v0_30 = (void *)temp_v0;
    fa_temp_v0_28 = (void *)temp_v0;
    fa_temp_v0_23 = (void *)temp_v0;
    fa_temp_v0_22 = (void *)temp_v0;
    fa_temp_v0_21 = (void *)temp_v0;
    fa_temp_v0_1E = (void *)temp_v0;
    fa_temp_v0_1C = (void *)temp_v0;
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(), 0x10) = dm02_move;
        fa_temp_v0_2->v = 0;
        fa_temp_v0_90->v = 0x60;
        fa_temp_v0_88->v = (s16) fa_temp_v0_90->v;
        M2C_FIELD(temp_v0, u8 **, 0x2C) = (u8 *) (model_work + 0x40);
        fa_temp_v0_30->v = -16.914f;
        fa_temp_v0_34->v = 0x408E9FBE;
        fa_temp_v0_38->v = 0xC20BFCEE;
        if (wk->slot != 0) {
            fa_temp_v0_30->v += 33.828f;
        }
        *(struct set4_vec3 *)((u8 *)temp_v0 + 0x7C) = *(struct set4_vec3 *)dm02_ang_tbl;
        fa_temp_v0_1C->v = 0;
        fa_temp_v0_1E->v = 0;
        fa_temp_v0_23->v = 0xE;
        fa_temp_v0_21->v = (s8) wk->slot;
        fa_temp_v0_22->v = 0;
        fa_temp_v0_28->v = 1;
    }
}

u32 Rnd(void);
extern f32 dm02_001_pull_spx[];
extern f32 dm02_001_pull_spy[];
void sel_spark_set(PLW *wk) {
    s32 i;
    PLW *w;
    f32 *pos;
    f32 *spy;
    f32 *spx;
    struct { s8 p[0x104]; f32 v; } *fa_wk_104;

    fa_wk_104 = (void *)wk;
    pos = dm02_001_pull_pos;
    spy = dm02_001_pull_spy;
    spx = dm02_001_pull_spx;
    for (i = 0; i < 4; i++) {
        if ((w = Pull_work(0, 5, 1)) == 0) {
            return;
        }
        w->move = dm02_move;
        w->disp_on = 0;
        w->vel_x = Rnd() % 5 + 7;
        w->model_id = w->vel_x;
        w->model = model_work + 0x60;
        *(Vec3 *)&w->pos3d_x = *(Vec3 *)pos;
        w->pos3d_x = w->pos3d_x * fa_wk_104->v;
        w->unk_058 = *spy;
        w->unk_054 = *spx;
        w->unk_074 = -0.06f;
        w->timer = 0;
        w->timer2 = 0;
        w->unk_023 = 0x10;
        w->unk_022 = 0;
        w->disp_flags = 1;
        pos += 3;
        spy++;
        spx++;
    }
}
