#include "common.h"
#include "plw.h"
static void dm25_work_calc(PLW *wk); /* D16: a0 accesses fit PLW */
PLW *Pull_work(PLW *parent, s32 kind, s32 mode); /* D16: object work (handler at PLW.move 0x10); pull.c returns it as void * */
#include "m2c.h"
static void dm25_mes_move(void);
static void dm25_work_mov(PLW *wk);
extern struct { s16 timer; s8 fade; s8 voice; } dm25_time_tbl[];
extern void (*dm25_work_move_jp__141[])();
static void dm25_work_move();
void dm25_work_mov00();
s32 Push_work();
static void dm25_work_die();

void draw_dm23();
s32 CheckDemoCut(M2C_UNK);
extern void (*dm25_main_jmp__38[])();
s32 Dm25_set();
s32 Dm25_set(void) {
    dm25_main_jmp__38[Sys->unk_000[7]]();
    if (Sys->unk_000[7] == 0) {
        return 1;
    }
    if (CheckDemoCut(1) != 0) {
        Sys->unk_000[7] = 3;
    }
    if (M2C_FIELD(Sys, s8 *, 0x177) == 0) {
        Work_move(5);
        Work_move(6);
    }
    GameTransSet((s32 *) draw_dm23);
    return 0;
}

static void dm25_mes_init();
void dm25_init(PLW *wk);
void dm25_init(PLW *wk) {
    if (M2C_FIELD(Sys, s8 *, 0x177) != 0) {
        Sys->unk_000[7] = 0;
        M2C_FIELD(Sys, s8 *, 0x177) = 0;
        return;
    }
    Sys->unk_000[7] += 1;
    M2C_FIELD(Sys, s16 *, 0xE) = 0;
    M2C_FIELD(Sys, s16 *, 0x10) = 0;
    M2C_FIELD(Sys, s16 *, 0x12) = 0;
    M2C_FIELD(Sys, s16 *, 0x14) = 0;
    M2C_FIELD(Sys, s16 *, 0xC) = 0;
    Sys->unk_000[0x2E] = 1;
    Sys->unk_03B[0xD7] = 1;
    Palette_Init();
    Texture_Init();
    Work_init_all();
    LoadReqKill();
    camera_init(0);
    bg_set(0);
    fog_init(0);
    light_set(0);
    dm25_mes_init();
    ending_sl_vo_work_init();
    load(0x1C);
    load_demo_message();
    sdDemoVoiceLoadN(1);
    M2C_FIELD(Sys, s16 *, 0x14) = (s16) dm25_time_tbl[M2C_FIELD(Sys, s16 *, 0xE)].timer;
}

static void dm25_work_set(void);

void dm25_wait();
void dm25_wait(void) {
    s8 temp_v1;

    if (LoadBusyCheck() == 0) {
        Sys->unk_000[7] += 1;
        dm25_work_set();
        screen_fade_set(-0x10000, 0x14, 0);
        sdStreamStopN();
        CpSnd_stream_play(0x20);
        M2C_FIELD(Sys, s16 *, 0xC) = 1;
        temp_v1 = dm25_time_tbl[M2C_FIELD(Sys, s16 *, 0xE)].voice;
        if (temp_v1 >= 0) {
            CpSnd_sl_vo_Req(temp_v1 & 0xFF, 8, 0);
        }
    }
}

M2C_UNK ending_sl_vo_move();
void dm25_move(PLW *wk);
void dm25_move(PLW *wk) {
    s32 uninit_a0;
    SYS *var_a0;
    s16 temp_v1;
    s8 temp_v1_2;

    var_a0 = Sys;
    temp_v1 = M2C_FIELD(var_a0, s16 *, 0x14) - 1;
    M2C_FIELD(var_a0, s16 *, 0x14) = temp_v1;
    if ((s16) temp_v1 <= 0) {
        M2C_FIELD(Sys, s16 *, 0xE) = (s16) (M2C_FIELD(Sys, s16 *, 0xE) + 1);
        M2C_FIELD(Sys, s16 *, 0x14) = (s16) dm25_time_tbl[M2C_FIELD(Sys, s16 *, 0xE)].timer;
        if (dm25_time_tbl[M2C_FIELD(Sys, s16 *, 0xE)].fade != 0) {
            screen_fade_set(-0xEFEFF0, 0x14, 1);
            ending_sl_vo_init(0, 5, 0x14);
        }
        temp_v1_2 = dm25_time_tbl[M2C_FIELD(Sys, s16 *, 0xE)].voice;
        if (temp_v1_2 >= 0) {
            CpSnd_sl_vo_Req(temp_v1_2 & 0xFF, 8, 0);
        }
        var_a0 = (SYS *) M2C_FIELD(Sys, s16 *, 0x14);
        if (var_a0 == (SYS *)-1) {
            Sys->unk_000[7] += 1;
            return;
        }
        goto block_7;
    }
block_7:
    ending_sl_vo_move();
    dm25_mes_move();
}

M2C_UNK CpSnd_sl_vo_Req(M2C_UNK, M2C_UNK, M2C_UNK);
void dm25_exit();
void dm25_exit(PLW *wk) {
    if (screen_fade_ck() == 0) {
        Sys->unk_000[7] = 0;
        M2C_FIELD(Sys, s16 *, 0xE) = 0;
        M2C_FIELD(Sys, s16 *, 0x10) = 0;
        M2C_FIELD(Sys, s16 *, 0x12) = 0;
        M2C_FIELD(Sys, s16 *, 0x14) = 0;
        M2C_FIELD(Sys, s8 *, 0x181) = 0;
        if (M2C_FIELD(Sys, s16 *, 0xC) != 0) {
            M2C_FIELD(Sys, s8 *, 0x181) = 1;
        }
        CpSnd_sl_vo_Req(6, 8, 0);
        if (M2C_FIELD(Sys, s8 *, 0x181) == 0) {
            sdStreamStopN();
        }
        M2C_FIELD(Sys, s8 *, 0x177) = 0;
        Work_chain_init(5);
    }
}

extern u8 dm25_mes_tbl[];
static void dm25_mes_init(PLW *wk) {
    M2C_FIELD(Sys, s16 *, 0x12) = 0;
    M2C_FIELD(Sys, s16 *, 0x10) = (s16) (((s32 *)dm25_mes_tbl)[M2C_FIELD(Sys, s16 *, 0x12)]);
    nfInit(0);
}

M2C_UNK dm_mes_put00(s64, M2C_UNK, M2C_UNK);
static void dm25_mes_move(void) {
    s32 temp_a0;

    if (M2C_FIELD(Sys, s16 *, 0x10) < 0) return;
    if (--M2C_FIELD(Sys, s16 *, 0x10) == 0) {
        M2C_FIELD(Sys, s16 *, 0x12) += 1;
        M2C_FIELD(Sys, s16 *, 0x10) = *(s16 *)(dm25_mes_tbl + (M2C_FIELD(Sys, s16 *, 0x12) * 4));
        if (M2C_FIELD(Sys, s16 *, 0x10) < 0) return;
    }
    temp_a0 = M2C_FIELD(Sys, s16 *, 0x12) * 4;
    if ((s8)(dm25_mes_tbl + 3)[temp_a0] >= 0) {
        dm_mes_put00((s16)(*((dm25_mes_tbl + 2) + temp_a0) + 0x1A), 5, 3);
    }
}

static void dm25_work_ini(PLW *wk);
extern u8 dm25_set_tbl[];
static void dm25_work_set(void) {
    PLW *wk;
    s32 i;
    s8 *p;

    i = 0;
    p = (s8 *)dm25_set_tbl;
    while (1) {
        if (p[0] < 0) {
            break;
        }
        if (p[3] != 0) {
            if ((wk = (PLW *)Pull_work(0, 6, 0)) == 0) {
                return;
            }
        } else {
            if ((wk = (PLW *)Pull_work(0, 5, 0)) == 0) {
                return;
            }
        }
        wk->move = dm25_work_move;
        wk->unk_023 = i;
        dm25_work_ini(wk);
        p += 4;
        i++;
    }
}

struct batch_vec3 { f32 x, y, z; };
struct batch_vec4 { f32 x, y, z, w; };
extern u8 model_work[];
extern f32 dm25_fad_tbl[3][4];
extern f32 dm25_pos_tbl[12][3];
extern u8 dm25_set_tbl[];
extern s32 dm25_tbl[11];
static void dm25_work_ini(PLW *wk) {
    void *temp_a2;
    void *temp_a3;
    void *temp_t2;
    void *temp_v1;

    wk->vel_x = 0;
    temp_v1 = (u8 *)dm25_set_tbl + (wk->unk_023 * 4);
    temp_t2 = (void *) ((((s32 *)dm25_tbl)[M2C_FIELD(temp_v1, s8 *, 1)]) + (wk->vel_x * 8));
    wk->disp_flags = 0x421;
    temp_a3 = (u8 *)dm25_pos_tbl + (M2C_FIELD(temp_t2, s8 *, 2) * 0xC);
    *(struct batch_vec3 *)((u8 *)wk + 0x30) = *(struct batch_vec3 *)temp_a3;
    temp_a2 = (u8 *)dm25_fad_tbl + (M2C_FIELD(temp_t2, s8 *, 5) * 0x10);
    *(struct batch_vec4 *)((u8 *)wk + 0x60) = *(struct batch_vec4 *)temp_a2;
    wk->model_id = (s16) M2C_FIELD(temp_v1, s8 *, 0);
    wk->model = model_work + 0x40;
    wk->unk_020 = M2C_FIELD(temp_v1, s8 *, 2);
    wk->timer = M2C_FIELD(temp_t2, s16 *, 0);
    wk->disp_on = M2C_FIELD(temp_t2, s8 *, 7);
}

static void dm25_work_move(PLW *wk) {
    dm25_work_move_jp__141[wk->unk_020]();
}

void dm25_work_mov00(PLW *wk) {
    dm25_work_mov(wk);
}

void dm25_work_mov01(PLW *wk);
void dm25_work_mov01(PLW *wk) {
    f32 f;

    dm25_work_mov(wk);
    if (wk->routine_1 == 0) {
        wk->routine_1 = wk->routine_1 + 1;
        wk->disp_flags = wk->disp_flags | 0x10;
        wk->scale_x = 0.0f;
        wk->scale_y = 0.0f;
        wk->scale_z = 1.0f;
        wk->unk_070 = wk->unk_074 = 0.125f;
    }
    switch (wk->vel_x) {
    case 0:
    case 1:
    case 2:
        break;
    case 3:
        wk->scale_x = wk->scale_x + wk->unk_070;
        wk->scale_y = wk->scale_y + wk->unk_074;
        if (wk->timer < 2) {
            wk->color_b = 0.0f;
        }
        break;
    default:
        wk->color_b = 0.0f;
        if (wk->timer % 2 != 0) {
            wk->color_r = wk->color_g = 1.0f;
            f = wk->color_g;
            wk->color_g = 0.18f * f;
        } else {
            wk->color_r = wk->color_g = 0.9f;
            f = wk->color_g;
            wk->color_g = 0.18f * f;
        }
        break;
    }
}

extern u8 model_work[];
void dm25_work_mov02();
void dm25_work_mov02(PLW *wk) {
    s16 temp_v1;
    s32 var_a0;

    dm25_work_mov(wk);
    temp_v1 = wk->timer;
    var_a0 = temp_v1 >> 1;
    if (temp_v1 < 0) {
        var_a0 = (s32) (temp_v1 + 1) >> 1;
    }
    if ((var_a0 % 2) == 0) {
        wk->acc_x = (s32) (wk->acc_x + 1) % 8;
        wk->model_id = (s16) (M2C_FIELD(wk, s16 *, 0x94) + (s16) wk->acc_x);
        wk->model = (void *) (model_work + 0x40);
    }
}

f32 flSin(f32, s8);

void dm25_work_mov03(PLW *wk) {
    f32 temp_f0;
    s16 temp_v1;
    s8 temp_a0;

    dm25_work_mov(wk);
    temp_a0 = wk->routine_0;
    switch (temp_a0) {                              /* irregular */
    case 0:
        wk->routine_0 = temp_a0 + 1;
        wk->disp_flags |= 0xA;
        wk->timer2 = 0;
        wk->unk_070 = 1.0f;
        wk->unk_078 = 1.0f;
        /* fallthrough */
    case 1:
        temp_v1 = wk->timer2 + 1;
        wk->timer2 = temp_v1;
        if ((s16) temp_v1 == 0xB4) {
            wk->timer2 = 0;
            wk->unk_070 *= -1.0f;
            wk->unk_078 *= -1.0f;
        }
        temp_f0 = flSin((3.1415927f * (f32) wk->timer2) / 180.0f, temp_a0);
        wk->rot_z = (f32) (temp_f0 * wk->unk_078);
        wk->rot_x = (f32) (temp_f0 * wk->unk_070);
    }
}


extern u8 dm25_set_tbl[];
extern s32 dm25_tbl[11];
static void dm25_work_mov(PLW *wk) {
    s16 temp_v0;
    s32 *temp_a1_2;
    s8 temp_a1;
    void *temp_a2;
    void *temp_v1;

    temp_a1 = Sys->unk_000[7];
    if (temp_a1 == 1) {
        return;
    }
    if (temp_a1 == 0 || temp_a1 == 3) {
        wk->disp_on = 0;
        dm25_work_die();
        return;
    }
    temp_a2 = (u8 *)dm25_set_tbl + (wk->unk_023 * 4);
    temp_v0 = wk->timer - 1;
    wk->timer = temp_v0;
    if ((s16) temp_v0 <= 0) {
        wk->vel_x += 1;
        temp_a1_2 = (void *) ((u8 *)dm25_tbl + (M2C_FIELD(temp_a2, s8 *, 1) * 4));
        temp_v1 = (void *) (*temp_a1_2 + (wk->vel_x * 8));
        wk->timer = M2C_FIELD(temp_v1, s16 *, 0);
        wk->disp_on = M2C_FIELD(temp_v1, s8 *, 7);
        if (wk->timer < 0) {
            wk->disp_on = 0;
            dm25_work_die();
            return;
        }
    }
    dm25_work_calc(wk);
}

static void dm25_work_die(PLW *wk) {
    Push_work();
}

typedef struct { f32 x, y, z; } DM25Vec;
static f32 dm25_calc_point(f32 arg0, f32 arg1, s32 arg2, s32 arg3);
static DM25Vec dm25_calc_point3(DM25Vec *a, DM25Vec *b, s32 arg3, s32 arg4);
static f32 dm25_calc_point(f32 arg0, f32 arg1, s32 arg2, s32 arg3);
static void dm25_work_calc(PLW *wk) {
    struct dm25_ent { s16 t; s8 pos; s8 b3; s8 b4; s8 fad; s8 flag; s8 b7; };
    struct dm25_v3 { f32 x, y, z; };
    struct dm25_v4 { f32 a, b, c, d; };
    struct dm25_ent *base;
    struct dm25_ent *prev;
    s32 n;
    struct dm25_ent *cur;
    s32 t;

    base = (struct dm25_ent *)dm25_tbl[M2C_FIELD((u8 *)dm25_set_tbl + wk->unk_023 * 4, s8 *, 1)];
    cur = &base[wk->vel_x];
    if (cur->flag != 0) {
        *(struct dm25_v3 *)&wk->pos3d_x = *(struct dm25_v3 *)dm25_pos_tbl[cur->pos];
        *(struct dm25_v4 *)&wk->alpha = *(struct dm25_v4 *)dm25_fad_tbl[cur->fad];
        return;
    }
    t = cur->t;
    prev = &base[wk->vel_x - 1];
    n = t - wk->timer;
    if (prev->pos != cur->pos) {
        *(DM25Vec *)&wk->pos3d_x = dm25_calc_point3((DM25Vec *)dm25_pos_tbl[prev->pos], (DM25Vec *)dm25_pos_tbl[cur->pos], t, n);
    }
    if (prev->fad != cur->fad) {
        wk->alpha = dm25_calc_point(dm25_fad_tbl[prev->fad][0], dm25_fad_tbl[cur->fad][0], t, n);
        wk->color_r = dm25_calc_point(dm25_fad_tbl[prev->fad][1], dm25_fad_tbl[cur->fad][1], t, n);
        wk->color_g = dm25_calc_point(dm25_fad_tbl[prev->fad][2], dm25_fad_tbl[cur->fad][2], t, n);
        wk->color_b = dm25_calc_point(dm25_fad_tbl[prev->fad][3], dm25_fad_tbl[cur->fad][3], t, n);
    }
}

static DM25Vec dm25_calc_point3(DM25Vec *a, DM25Vec *b, s32 arg3, s32 arg4) {
    DM25Vec pos;

    pos.x = dm25_calc_point(a->x, b->x, arg3, arg4);
    pos.y = dm25_calc_point(a->y, b->y, arg3, arg4);
    pos.z = dm25_calc_point(a->z, b->z, arg3, arg4);
    return pos;
}

static f32 dm25_calc_point(f32 arg0, f32 arg1, s32 arg2, s32 arg3) {
    return arg0 + ((f32) arg3 * ((arg1 - arg0) / (f32) arg2));
}
