#include "common.h"
#include "plw.h"
void dm24_work_mov04(PLW *wk); /* D16: a0 accesses fit PLW */
void dm24_work_calc(PLW *wk); /* D16: a0 accesses fit PLW */
PLW *Pull_work(PLW *parent, s32 kind, s32 mode); /* D16: object work (handler at PLW.move 0x10); pull.c returns it as void * */
#include "m2c.h"
static void dm24_work_mov(PLW *wk);
extern union { s8 v_s8[0x40 / 1]; u8 v_u8[0x40 / 1]; } dm24_set_tbl;
static void dm24_work_ini(PLW *wk);
static void dm24_mes_move(void);
extern struct { s16 timer; s8 fade; s8 voice; } dm24_time_tbl[];
void dm24_work_mov00();
s32 Push_work();
static void dm24_work_die();

void draw_dm23();
s32 CheckDemoCut(M2C_UNK);
extern void (*dm24_main_jmp__38[])();
s32 Dm24_set();
s32 Dm24_set(void) {
    dm24_main_jmp__38[Sys->unk_000[7]]();
    if (Sys->unk_000[7] == 0) {
        return 1;
    }
    if (CheckDemoCut(1) != 0) {
        Sys->unk_000[7] = 3;
    }
    if (M2C_FIELD(Sys, s8 *, 0x177) == 0) {
        Work_move(5);
    }
    GameTransSet((s32 *) draw_dm23);
    return 0;
}

static void dm24_mes_init();
void dm24_init(PLW *wk);
void dm24_init(PLW *wk) {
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
    dm24_mes_init();
    ending_sl_vo_work_init();
    load(0x1B);
    load_demo_message();
    sdDemoVoiceLoadN(1);
    M2C_FIELD(Sys, s16 *, 0x14) = (s16) dm24_time_tbl[M2C_FIELD(Sys, s16 *, 0xE)].timer;
}

static void dm24_work_set(void);

void dm24_wait();
void dm24_wait(void) {
    s8 temp_v1;

    if (LoadBusyCheck() == 0) {
        Sys->unk_000[7] += 1;
        dm24_work_set();
        screen_fade_set(-0x10000, 0x14, 0);
        sdStreamStopN();
        CpSnd_stream_play(0x20);
        M2C_FIELD(Sys, s16 *, 0xC) = 1;
        temp_v1 = dm24_time_tbl[M2C_FIELD(Sys, s16 *, 0xE)].voice;
        if (temp_v1 >= 0) {
            CpSnd_sl_vo_Req(temp_v1 & 0xFF, 8, 0);
        }
    }
}

M2C_UNK ending_sl_vo_move();
void dm24_move(PLW *wk);
void dm24_move(PLW *wk) {
    s32 uninit_a0;
    SYS *var_a0;
    s16 temp_v1;
    s8 temp_v1_2;

    var_a0 = Sys;
    temp_v1 = M2C_FIELD(var_a0, s16 *, 0x14) - 1;
    M2C_FIELD(var_a0, s16 *, 0x14) = temp_v1;
    if ((s16) temp_v1 <= 0) {
        M2C_FIELD(Sys, s16 *, 0xE) = (s16) (M2C_FIELD(Sys, s16 *, 0xE) + 1);
        M2C_FIELD(Sys, s16 *, 0x14) = (s16) dm24_time_tbl[M2C_FIELD(Sys, s16 *, 0xE)].timer;
        if (dm24_time_tbl[M2C_FIELD(Sys, s16 *, 0xE)].fade != 0) {
            screen_fade_set(-0xEFEFF0, 0x3C, 1);
            ending_sl_vo_init(0, 2, 0x3C);
        }
        temp_v1_2 = dm24_time_tbl[M2C_FIELD(Sys, s16 *, 0xE)].voice;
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
    dm24_mes_move();
}

M2C_UNK CpSnd_sl_vo_Req(M2C_UNK, M2C_UNK, M2C_UNK);
void dm24_exit();
void dm24_exit(PLW *wk) {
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
        CpSnd_sl_vo_Req(3, 8, 0);
        if (M2C_FIELD(Sys, s8 *, 0x181) == 0) {
            sdStreamStopN();
        }
        M2C_FIELD(Sys, s8 *, 0x177) = 0;
        Work_chain_init(5);
    }
}

extern u8 dm24_mes_tbl[];
static void dm24_mes_init(PLW *wk) {
    M2C_FIELD(Sys, s16 *, 0x12) = 0;
    M2C_FIELD(Sys, s16 *, 0x10) = (s16) (((s32 *)dm24_mes_tbl)[M2C_FIELD(Sys, s16 *, 0x12)]);
    nfInit(0);
}

M2C_UNK dm_mes_put00();
static void dm24_mes_move(void) {
    s16 *p = &M2C_FIELD(Sys, s16 *, 0x10);
    s32 temp_a1;
    s16 temp_v1_2;
    s8 temp_a0;

    if (*p >= 0) {
        if ((s16)(--*p) == 0) {
            M2C_FIELD(Sys, s16 *, 0x12) = (s16) (M2C_FIELD(Sys, s16 *, 0x12) + 1);
            M2C_FIELD(Sys, s16 *, 0x10) = *(s16 *)(dm24_mes_tbl + (M2C_FIELD(Sys, s16 *, 0x12) * 4));
            if (M2C_FIELD(Sys, s16 *, 0x10) < 0) {
                return;
            }
        }
        temp_a1 = M2C_FIELD(Sys, s16 *, 0x12) * 4;
        temp_a0 = *(dm24_mes_tbl + 3 + temp_a1);
        if (temp_a0 >= 0) {
            temp_v1_2 = *(dm24_mes_tbl + 2 + temp_a1) + 0xF;
            if (temp_a0 == 0xD) {
                dm_mes_put00(temp_v1_2, 2, 3);
                return;
            }
            dm_mes_put00(temp_v1_2, 4, 0xA);
        }
    }
}

static void dm24_work_move();


static void dm24_work_set(void) {
    PLW *temp_v0;
    s32 var_s0;
    s8 *var_s1;

    var_s1 = dm24_set_tbl.v_s8;
    var_s0 = 0;
loop_1:
    if (*var_s1 >= 0) {
        if ((temp_v0 = (void *) (Pull_work(0, 5, 0))) != 0) {
            temp_v0->move = dm24_work_move;
            temp_v0->vel_y = var_s0;
            dm24_work_ini(temp_v0);
            var_s1 += 4;
            var_s0 += 1;
            goto loop_1;
        }
    }
}


extern u8 model_work[];
extern f32 dm24_fad_tbl[8][4];
extern f32 dm24_pos_tbl[26][3];
extern s32 dm24_tbl[16];
static void dm24_work_ini(PLW *wk) {
    struct ini_vec3 { f32 x, y, z; };
    struct r170_vec4 { f32 x, y, z, w; };
    void *temp_a2;
    void *temp_a3;
    void *temp_t2;
    void *temp_v1;

    wk->vel_x = 0;
    temp_v1 = (u8 *)dm24_set_tbl.v_u8 + (wk->vel_y * 4);
    temp_t2 = (void *) ((((s32 *)dm24_tbl)[M2C_FIELD(temp_v1, s8 *, 1)]) + (wk->vel_x * 8));
    wk->disp_flags = 0x421;
    temp_a3 = (u8 *)dm24_pos_tbl + (M2C_FIELD(temp_t2, s8 *, 2) * 0xC);
    *(struct ini_vec3 *)&wk->pos3d_x = *(struct ini_vec3 *)temp_a3;
    *(struct ini_vec3 *)&wk->unk_054_bits = *(struct ini_vec3 *)&wk->pos3d_x;
    temp_a2 = (u8 *)dm24_fad_tbl + (M2C_FIELD(temp_t2, s8 *, 5) * 0x10);
    *(struct r170_vec4 *)((u8 *)(wk) + 96) = *(struct r170_vec4 *)((u8 *)(temp_a2) + 0);
    wk->unk_020 = M2C_FIELD(temp_v1, s8 *, 2);
    wk->unk_023 = M2C_FIELD(temp_v1, s8 *, 3);
    wk->model_id = (s16) M2C_FIELD(temp_v1, s8 *, 0);
    wk->model = model_work + 0x40;
    wk->timer = M2C_FIELD(temp_t2, s16 *, 0);
    wk->disp_on = M2C_FIELD(temp_t2, s8 *, 7);
}

extern void (*dm24_work_move_jp__140[])();
static void dm24_work_move();
static void dm24_work_move(PLW *wk) {
    dm24_work_mov(wk);
    dm24_work_move_jp__140[wk->unk_020](wk);
}

void dm24_work_mov00(PLW *wk) {
    dm24_work_calc(wk);
}

typedef struct { s8 a[8]; } m01_tbl;
extern m01_tbl anon_149_003F01B0;
void dm24_work_mov01(PLW *wk);
void dm24_work_mov01(PLW *wk) {
    m01_tbl sp18;
    s16 temp_v1;

    sp18 = anon_149_003F01B0;
    switch (wk->vel_x) {
    case 1:
        temp_v1 = wk->timer;
        wk->pos3d_y = *(f32 *)&wk->unk_058_bits + (0.01f * (f32)sp18.a[(s8)((temp_v1 / 2) % 8)]);
        break;
    default:
        dm24_work_calc(wk);
        break;
    }
}

typedef struct { f32 x, y, z; } m2_v3;
extern m01_tbl anon_160_003F01B8;
extern m01_tbl anon_161_003F01C0;
extern f32 dm24_scl_tbl[];
void dm24_work_mov02(PLW *wk);
void dm24_work_mov02(PLW *wk) {
    m01_tbl ofs;
    m01_tbl tim;

    ofs = anon_160_003F01B8;
    tim = anon_161_003F01C0;
    if (wk->routine_0 == 0) {
        wk->routine_0++;
        *(m2_v3 *)&wk->unk_054 = *(m2_v3 *)&wk->pos3d_x;
        *(m2_v3 *)&wk->unk_070 = *(m2_v3 *)dm24_scl_tbl;
        wk->acc_x = 0;
        wk->timer2 = tim.a[wk->acc_x];
    }
    if (--wk->timer2 <= 0) {
        wk->acc_x = (wk->acc_x + 1) % 8;
        wk->timer2 = tim.a[wk->acc_x];
    }
    switch (wk->vel_x) {
    case 0:
    case 1:
        dm24_work_calc(wk);
        return;
    case 2:
        dm24_work_calc(wk);
    default:
        wk->pos3d_x = wk->unk_054 + 0.001f * (f32)ofs.a[wk->acc_x];
        break;
    }
}

static void dm24_calc_argb(void *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4);
static m2_v3 dm24_calc_point3(f32 *arg1, f32 *arg2, s32 arg3, s32 arg4);
void dm24_work_mov03(PLW *wk);
void dm24_work_mov03(PLW *wk) {
    typedef struct { f32 a, b, c, d; } m3_v4;
    m3_v4 c0;
    m3_v4 c1;
    m2_v3 p;
    s32 t;

    if (wk->routine_0 == 0) {
        wk->routine_0++;
        wk->disp_flags = 0x451;
        wk->blend_src = 4;
        wk->blend_dst = 1;
        *(m3_v4 *)&wk->alpha = *(m3_v4 *)dm24_fad_tbl[3];
        *(m2_v3 *)&wk->scale_x = *(m2_v3 *)&dm24_scl_tbl[6];
        wk->timer2 = 60;
        wk->acc_x = 20;
        wk->acc_y = wk->unk_023 * 30;
    }
    switch (wk->vel_x) {
    case 0:
    case 1:
        break;
    case 2:
        dm24_work_calc(wk);
    default:
        if (--wk->acc_y > 0) {
            break;
        }
        wk->acc_y = 0;
        if (--wk->timer2 <= 0) {
            wk->timer2 = 60;
            *(m2_v3 *)&wk->scale_x = *(m2_v3 *)&dm24_scl_tbl[6];
        } else {
            t = 60 - wk->timer2;
            p = dm24_calc_point3(&dm24_scl_tbl[6], &dm24_scl_tbl[9], 60, t);
            *(m2_v3 *)&wk->scale_x = p;
        }
        switch (wk->routine_1) {
        case 0:
            if (--wk->acc_x <= 0) {
                wk->routine_1++;
                wk->acc_x = 10;
                *(m3_v4 *)&wk->alpha = *(m3_v4 *)dm24_fad_tbl[0];
            } else {
                t = 20 - wk->acc_x;
                dm24_calc_argb(&c0, dm24_fad_tbl[3], dm24_fad_tbl[0], 20, t);
                *(m3_v4 *)&wk->alpha = c0;
            }
            break;
        case 1:
            if (--wk->acc_x <= 0) {
                wk->routine_1++;
                wk->acc_x = 30;
            }
            break;
        case 2:
            if (--wk->acc_x <= 0) {
                wk->routine_1 = 0;
                wk->acc_x = 20;
                *(m3_v4 *)&wk->alpha = *(m3_v4 *)dm24_fad_tbl[3];
            } else {
                t = 30 - wk->acc_x;
                dm24_calc_argb(&c1, dm24_fad_tbl[0], dm24_fad_tbl[3], 30, t);
                *(m3_v4 *)&wk->alpha = c1;
            }
            break;
        }
        break;
    }
}

void dm24_work_mov04(PLW *wk) {
    typedef struct { f32 a, b, c, d; } m4_v4;
    m4_v4 c0;
    m4_v4 c1;
    m2_v3 p;
    s16 k;
    s16 a;
    s16 c;
    s16 b;
    s16 e;
    s32 t;

    k = (wk->routine_1 != 0) ? 1 : 2;
    a = k * 26;
    c = k * 30;
    b = k * 4;
    e = k * 60;
    if (wk->routine_0 == 0) {
        wk->routine_0++;
        wk->disp_flags = 0x451;
        wk->blend_src = 4;
        wk->blend_dst = 1;
        *(m4_v4 *)&wk->alpha = *(m4_v4 *)dm24_fad_tbl[3];
        *(m2_v3 *)&wk->scale_x = *(m2_v3 *)&dm24_scl_tbl[6];
        wk->timer2 = e;
        wk->acc_x = a;
        wk->acc_y = 30;
    }
    switch (wk->vel_x) {
    case 0:
    case 1:
        break;
    case 2:
        dm24_work_calc(wk);
    default:
        if (--wk->acc_y > 0) {
            break;
        }
        wk->acc_y = 0;
        if (--wk->timer2 <= 0) {
            wk->routine_1++;
            wk->timer2 = 60;
            *(m2_v3 *)&wk->scale_x = *(m2_v3 *)&dm24_scl_tbl[6];
        } else {
            t = e - wk->timer2;
            p = dm24_calc_point3(&dm24_scl_tbl[6], &dm24_scl_tbl[12], e, t);
            *(m2_v3 *)&wk->scale_x = p;
        }
        switch (wk->routine_2) {
        case 0:
            if (--wk->acc_x <= 0) {
                wk->routine_2++;
                wk->acc_x = b;
                *(m4_v4 *)&wk->alpha = *(m4_v4 *)dm24_fad_tbl[0];
            } else {
                t = a - wk->acc_x;
                dm24_calc_argb(&c0, dm24_fad_tbl[3], dm24_fad_tbl[0], a, t);
                *(m4_v4 *)&wk->alpha = c0;
            }
            break;
        case 1:
            if (--wk->acc_x <= 0) {
                wk->routine_2++;
                wk->acc_x = c;
            }
            break;
        case 2:
            if (--wk->acc_x <= 0) {
                wk->routine_2 = 0;
                wk->acc_x = 26;
                *(m4_v4 *)&wk->alpha = *(m4_v4 *)dm24_fad_tbl[3];
            } else {
                t = c - wk->acc_x;
                dm24_calc_argb(&c1, dm24_fad_tbl[0], dm24_fad_tbl[3], c, t);
                *(m4_v4 *)&wk->alpha = c1;
            }
            break;
        }
        break;
    }
}

void dm24_work_mov05(PLW *wk);
void dm24_work_mov05(PLW *wk) {
    typedef struct { f32 a, b, c, d; } m5_v4;
    m5_v4 c0;
    m5_v4 c1;
    s32 t;

    if (wk->routine_0 == 0) {
        wk->routine_0++;
        wk->disp_flags = 0x411;
        *(m2_v3 *)&wk->unk_054 = *(m2_v3 *)&wk->pos3d_x;
        wk->acc_x = 0;
        wk->timer2 = 30;
        *(m5_v4 *)&wk->alpha = *(m5_v4 *)dm24_fad_tbl[6];
        *(m2_v3 *)&wk->scale_x = *(m2_v3 *)&dm24_scl_tbl[18];
    }
    switch (wk->vel_x) {
    case 0:
        *(m5_v4 *)&wk->alpha = *(m5_v4 *)dm24_fad_tbl[5];
        return;
    case 1:
    case 2:
        dm24_work_calc(wk);
    default:
        if (--wk->timer2 <= 0) {
            wk->timer2 = 30;
            wk->acc_x ^= 1;
        }
        if (wk->acc_x == 0) {
            t = 30 - wk->timer2;
            dm24_calc_argb(&c0, dm24_fad_tbl[6], dm24_fad_tbl[7], 30, t);
            *(m5_v4 *)&wk->alpha = c0;
        } else {
            t = 30 - wk->timer2;
            dm24_calc_argb(&c1, dm24_fad_tbl[7], dm24_fad_tbl[6], 30, t);
            *(m5_v4 *)&wk->alpha = c1;
        }
        if (wk->vel_x > 1) {
            wk->pos3d_x = wk->unk_054 + 0.2f * (f32)(s8)((wk->timer2 / 2) % 2);
        }
        break;
    }
}

typedef struct { f32 x, y, z; } m6_v3;
void dm24_work_mov06(PLW *wk);
void dm24_work_mov06(PLW *wk) {
    s8 temp_v1;
    s16 timer;

    temp_v1 = wk->routine_1;
    if (temp_v1 == 0) {
        wk->routine_1 = temp_v1 + 1;
        *(m6_v3 *)&wk->unk_054_bits = *(m6_v3 *)&wk->pos3d_x;
        wk->timer2 = 30;
    }
    timer = wk->timer2 - 1;
    wk->timer2 = timer;
    if (timer > 0) {
        wk->pos3d_y = *(f32 *)&wk->unk_058_bits + 0.2f * (f32)(s8)((wk->timer2 / 2) % 2);
        return;
    }
    wk->timer2 = 0;
}

static void dm24_work_mov(PLW *wk) {
    s16 timer;
    u8 *set;
    u8 *ent;

    if (Sys->unk_000[7] == 0) {
        wk->disp_on = 0;
        dm24_work_die(wk);
        return;
    }
    set = dm24_set_tbl.v_u8 + wk->vel_y * 4;
    timer = wk->timer - 1;
    wk->timer = timer;
    if (timer <= 0) {
        wk->vel_x += 1;
        ent = (u8 *)(((s32 *)dm24_tbl)[((s8 *)set)[1]] + wk->vel_x * 8);
        wk->timer = *(s16 *)ent;
        wk->disp_on = ((s8 *)ent)[7];
        if (wk->timer < 0) {
            wk->disp_on = 0;
            dm24_work_die(wk);
            return;
        }
    }
}

static void dm24_work_die(PLW *wk) {
    Push_work();
}

static f32 dm24_calc_point(f32 arg0, f32 arg1, s32 arg2, s32 arg3);
void dm24_work_calc(PLW *wk) {
    typedef struct { f32 a, b, c, d; } c_v4;
    typedef struct { s16 t; s8 pos; s8 scl; s8 u4; s8 fad; s8 flag; s8 u7; } c_rec;
    c_rec *base;
    c_rec *prev;
    s16 t;
    s32 d;
    c_rec *cur;

    base = (c_rec *)dm24_tbl[M2C_FIELD((u8 *)dm24_set_tbl.v_u8 + (wk->vel_y * 4), s8 *, 1)];
    cur = &base[wk->vel_x];
    if (cur->flag != 0) {
        *(m2_v3 *)&wk->pos3d_x = *(m2_v3 *)dm24_pos_tbl[cur->pos];
        *(c_v4 *)&wk->alpha = *(c_v4 *)dm24_fad_tbl[cur->fad];
        *(m2_v3 *)&wk->scale_x = *(m2_v3 *)&dm24_scl_tbl[cur->scl * 3];
        return;
    }
    prev = &base[wk->vel_x - 1];
    t = cur->t;
    d = t - wk->timer;
    if (prev->pos != cur->pos) {
        *(m2_v3 *)&wk->pos3d_x = dm24_calc_point3(dm24_pos_tbl[prev->pos], dm24_pos_tbl[cur->pos], t, d);
    }
    if (prev->fad != cur->fad) {
        wk->alpha = dm24_calc_point(dm24_fad_tbl[prev->fad][0], dm24_fad_tbl[cur->fad][0], t, d);
        wk->color_r = dm24_calc_point(dm24_fad_tbl[prev->fad][1], dm24_fad_tbl[cur->fad][1], t, d);
        wk->color_g = dm24_calc_point(dm24_fad_tbl[prev->fad][2], dm24_fad_tbl[cur->fad][2], t, d);
        wk->color_b = dm24_calc_point(dm24_fad_tbl[prev->fad][3], dm24_fad_tbl[cur->fad][3], t, d);
    }
    if (prev->scl != cur->scl) {
        *(m2_v3 *)&wk->scale_x = dm24_calc_point3(&dm24_scl_tbl[prev->scl * 3], &dm24_scl_tbl[cur->scl * 3], t, d);
    }
}

static m2_v3 dm24_calc_point3(f32 *arg1, f32 *arg2, s32 arg3, s32 arg4) {
    m2_v3 pos;

    pos.x = dm24_calc_point(M2C_FIELD(arg1, f32 *, 0), M2C_FIELD(arg2, f32 *, 0), arg3, arg4);
    pos.y = dm24_calc_point(M2C_FIELD(arg1, f32 *, 4), M2C_FIELD(arg2, f32 *, 4), arg3, arg4);
    pos.z = dm24_calc_point(M2C_FIELD(arg1, f32 *, 8), M2C_FIELD(arg2, f32 *, 8), arg3, arg4);
    return pos;
}

static void dm24_calc_argb(void *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4) {
    struct vec4 { f32 x, y, z, w; } pos;
    pos.x = dm24_calc_point(M2C_FIELD(arg1, f32 *, 0), M2C_FIELD(arg2, f32 *, 0), arg3, arg4);
    pos.y = dm24_calc_point(M2C_FIELD(arg1, f32 *, 4), M2C_FIELD(arg2, f32 *, 4), arg3, arg4);
    pos.z = dm24_calc_point(M2C_FIELD(arg1, f32 *, 8), M2C_FIELD(arg2, f32 *, 8), arg3, arg4);
    pos.w = dm24_calc_point(M2C_FIELD(arg1, f32 *, 12), M2C_FIELD(arg2, f32 *, 12), arg3, arg4);
    *(struct vec4 *)arg0 = pos;
}

static f32 dm24_calc_point(f32 arg0, f32 arg1, s32 arg2, s32 arg3) {
    return arg0 + ((f32) arg3 * ((arg1 - arg0) / (f32) arg2));
}
