#include "common.h"
#include "plw.h"
PLW *Pull_work(s32 parent, s32 kind, s32 mode); /* D16: object work (handler at PLW.move 0x10); pull.c returns it as void * */
/* D16: data tables typed from asm load widths (try/scratch/d16/census2.py) and row strides; sizes from symbol_addrs */
extern f32 dm20_campos_tbl[2][3];
extern f32 dm20_camtar_tbl[2][3];
#include "m2c.h"
static void dm20_mes_move(void);
static void dm20_work_mov(PLW *wk);
static void dm20_cam_move(void);
extern union { u8 v_u8[0x28 / 1]; s8 v_s8[0x28 / 1]; } dm20_set_tbl;
s32 Push_work();
void dm20_work_mov01();

void draw_dm20();
s32 CheckDemoCut(M2C_UNK);
extern void (*dm20_main_jmp__38[])();
s32 Dm20_set();
s32 Dm20_set(void) {
    if ((Sys->unk_032 == 0) || (Sys->unk_000[7] == 0)) {
        dm20_main_jmp__38[Sys->unk_000[7]]();
        if (Sys->unk_000[7] == -1) {
            Sys->unk_000[7] = 0;
            return 1;
        }
        if (CheckDemoCut(0) != 0) {
            screen_fade_set(-1, 0x28, 6);
            Sys->unk_000[7] = 3;
        }
        if (M2C_FIELD(Sys, s8 *, 0x177) == 0) {
            Work_move(5);
            Work_move(7);
            Work_move(6);
        }
        goto block_8;
    }
block_8:
    GameTransSet((s32 *) draw_dm20);
    return 0;
}

extern s8 stage_type;
static void dm20_cam_init(void);
M2C_UNK fog_set_stage();
M2C_UNK load_demo_message();
void dm20_wait();
void dm20_init();
void dm20_init(void) {
    if (LoadBusyCheck() == 0) {
        Sys->unk_000[7] += 1;
        M2C_FIELD(Sys, s8 *, 0x177) = 0;
        M2C_FIELD(Sys, s16 *, 0x14) = 0;
        M2C_FIELD(Sys, s16 *, 0x12) = 0;
        M2C_FIELD(Sys, s16 *, 0x10) = 0;
        Palette_Init();
        Texture_Init();
        Work_init_all();
        LoadReqKill();
        stage_type = 7;
        camera_init(1);
        bg_set(0);
        fog_set_stage();
        light_set_stage();
        dm20_cam_init();
        load(0x21);
        load(0);
        load_demo_message();
        dm20_wait();
    }
}

M2C_UNK CpSnd_stream_play(M2C_UNK);
static void dm20_mes_init(void);
static void dm20_work_set(void);
static void dm20_work_move();
M2C_UNK screen_init();
M2C_UNK stage_set_init();
void dm20_wait();
void dm20_wait(void) {
    Sys->unk_000[7] += 1;
    screen_init();
    stage_set_init();
    dm20_mes_init();
    dm20_work_set();
    screen_fade_set(-1, 0x28, 5);
    sdStreamStopN();
    CpSnd_stream_play(0x1E);
}

extern u8 dm20_cam_tbl[];
void dm20_move(PLW *wk);
void dm20_move(PLW *wk) {
    s32 uninit_a0;
    SYS *var_a0;
    s16 temp_v1;

    var_a0 = Sys;
    temp_v1 = M2C_FIELD(var_a0, s16 *, 0x10) - 1;
    M2C_FIELD(var_a0, s16 *, 0x10) = temp_v1;
    if ((s16) temp_v1 <= 0) {
        M2C_FIELD(Sys, s16 *, 0x12) = (s16) (M2C_FIELD(Sys, s16 *, 0x12) + 1);
        M2C_FIELD(Sys, s16 *, 0x10) = *((s16 *) (dm20_cam_tbl + (M2C_FIELD(Sys, s16 *, 0x12) * 8)));
        if (((s8 (*)[8]) &dm20_cam_tbl[6])[M2C_FIELD(Sys, s16 *, 0x12)][0] == 1) {
            screen_fade_set(-1, 0x28, 6);
        }
        var_a0 = (SYS *) M2C_FIELD(Sys, s16 *, 0x10);
        if (var_a0 == (SYS *)-1) {
            Sys->unk_000[7] += 1;
            return;
        }
        goto block_5;
    }
block_5:
    dm20_cam_move();
    dm20_mes_move();
}

void dm20_fwait();
void dm20_fwait(PLW *wk) {
    if (screen_fade_ck() == 0) {
        Sys->unk_000[7] += 1;
    }
}

M2C_UNK sdStreamStopN();
void dm20_exit();
void dm20_exit(PLW *wk) {
    Sys->unk_000[7] = -1;
    M2C_FIELD(Sys, s16 *, 0x14) = 0;
    M2C_FIELD(Sys, s16 *, 0x12) = 0;
    M2C_FIELD(Sys, s16 *, 0x10) = 0;
    M2C_FIELD(Sys, s16 *, 0xC) = 0;
    M2C_FIELD(Sys, s16 *, 0xE) = 0;
    M2C_FIELD(Sys, s8 *, 0x177) = 0;
    sdStreamStopN();
}

static void dm20_cam_init(void) {
    typedef struct { f32 x, y, z; } DM20Vec;
    extern DM20Vec cam_w[];
    extern f32 dm20_lnsang_tbl[1];
    s32 off;
    s8 pi;
    s8 ti;

    M2C_FIELD(Sys, s16 *, 0x12) = 0;
    off = M2C_FIELD(Sys, s16 *, 0x12) * 8;
    pi = *(s8 *)((s8 *)&dm20_cam_tbl[2] + off);
    ti = *(s8 *)((s8 *)&dm20_cam_tbl[3] + off);
    cam_w[0] = *(DM20Vec *)dm20_campos_tbl[pi];
    cam_w[1] = *(DM20Vec *)dm20_camtar_tbl[ti];
    cam_w[4].x = dm20_lnsang_tbl[*(s8 *)((s8 *)&dm20_cam_tbl[4] + off)];
    cam_w[4].y = 0.0f;
    M2C_FIELD(Sys, s16 *, 0x10) = *(s16 *)(dm20_cam_tbl + off);
}

typedef struct { f32 x, y, z; } DM20Vec;
static DM20Vec dm20_calc_point3(DM20Vec *arg1, DM20Vec *arg2, s32 arg3, s32 arg4);
extern void (*dm20_work_move_jp__176[2])();
extern f32 dm20_lnsang_tbl[1];
extern DM20Vec cam_w[];
static void dm20_cam_move(void) {
    struct { s16 timer; s8 pad[4]; s8 voice; } *prev;
    s32 index;
    struct { s16 timer; s8 pad[4]; s8 voice; } *cur;
    s32 count;

    cur = (void *)(dm20_cam_tbl + M2C_FIELD(Sys, s16 *, 0x12) * 8);
    if (cur->pad[3] != 0) {
        cam_w[0] = *(DM20Vec *)dm20_campos_tbl[cur->pad[0]];
        cam_w[1] = *(DM20Vec *)dm20_camtar_tbl[cur->pad[1]];
        cam_w[4].x = dm20_lnsang_tbl[cur->pad[2]];
        return;
    }
    prev = (void *)(dm20_cam_tbl + (M2C_FIELD(Sys, s16 *, 0x12) - 1) * 8);
    count = cur->timer;
    index = count - M2C_FIELD(Sys, s16 *, 0x10);
    if (prev->pad[0] != cur->pad[0]) {
        cam_w[0] = dm20_calc_point3((DM20Vec *)dm20_campos_tbl[prev->pad[0]], (DM20Vec *)dm20_campos_tbl[cur->pad[0]], count, index);
    }
    if (prev->pad[1] != cur->pad[1]) {
        cam_w[1] = dm20_calc_point3((DM20Vec *)dm20_camtar_tbl[prev->pad[1]], (DM20Vec *)dm20_camtar_tbl[cur->pad[1]], count, index);
    }
}

extern s32 *dm20_mes_tbl[2];
static void dm20_mes_init(void) {
    s32 var_v1;

    var_v1 = 1;
    if (Sys->unk_03B[0xC8] == 1) {
        var_v1 = 0;
    }
    M2C_FIELD(Sys, s16 *, 0xE) = 0;
    M2C_FIELD(Sys, s16 *, 0xC) = (s16) dm20_mes_tbl[var_v1][M2C_FIELD(Sys, s16 *, 0xE)];
    nfInit(0);
    dm_mes_ini();
}

void dm_mes_put01(s16, s8, s16);
extern f32 anon_127_003F0128;
extern s32 draw_dm_mes[];
extern u8 pl_sex_tbl[];
static void dm20_mes_move(void) {
    s16 col[2];
    s32 v;
    s8 n;
    s8 *p;
    s8 pl;

    *(f32 *)col = anon_127_003F0128;
    if (M2C_FIELD(Sys, s16 *, 0xC) >= 0) {
        v = (Sys->unk_03B[0xC8] == 1) ? 0 : 1;
        n = v;
        if (--M2C_FIELD(Sys, s16 *, 0xC) == 0) {
            M2C_FIELD(Sys, s16 *, 0xE) += 1;
            M2C_FIELD(Sys, s16 *, 0xC) = (s16)dm20_mes_tbl[n][M2C_FIELD(Sys, s16 *, 0xE)];
        }
        p = (s8 *)dm20_mes_tbl[n]; p = (s8 *)((M2C_FIELD(Sys, s16 *, 0xE) << 2) + (s32)p);
        if (p[3] >= 0) {
            pl = player_work[p[3]].unk_518[4];
            dm_mes_put01(pl + 0xC0, p[2], col[pl_sex_tbl[pl]]);
            GameTransSet(draw_dm_mes);
        }
    }
}

static void dm20_work_move();
extern f32 anon_154_003F012C;
static void dm20_work_ini(PLW *wk);
static void dm20_work_set(void) {
    u8 t[4];
    s32 i;
    PLW *wk;
    s8 *tbl;

    *(f32 *)t = anon_154_003F012C;
    tbl = dm20_set_tbl.v_s8;
    i = 0;
    for (;;) {
        if (tbl[0] < 0) {
            break;
        }
        if ((wk = Pull_work(0, t[tbl[3]], 0)) == 0) {
            break;
        }
        wk->move = dm20_work_move;
        wk->unk_023 = i;
        wk->unk_002 = 0;
        dm20_work_ini(wk);
        tbl += 4;
        i++;
    }
}

typedef struct { f32 x, y, z; } Dm20V3;
extern u8 model_work[];
extern u8 dm20_tbl[];
extern Dm20V3 dm20_pos_tbl[];
extern Dm20V3 dm20_scl_tbl[];
extern Dm20V3 dm20_ang_tbl[];
static void dm20_work_ini(PLW *wk) {
    s8 *set;
    s8 *rec;

    wk->vel_x = 0;
    set = &dm20_set_tbl.v_s8[wk->unk_023 * 4];
    rec = (s8 *)(((s32 *)dm20_tbl)[set[1]] + wk->vel_x * 8);
    *(Dm20V3 *)&wk->unk_030 = dm20_pos_tbl[rec[2]];
    *(Dm20V3 *)&wk->unk_048 = dm20_scl_tbl[rec[3]];
    *(Dm20V3 *)&wk->unk_07C = dm20_ang_tbl[rec[4]];
    wk->disp_flags = 0x1F;
    wk->unk_088 = set[0];
    wk->unk_02C = model_work + 0x40;
    wk->timer = *(s16 *)rec;
    wk->unk_002 = rec[7];
}

static void dm20_work_move(PLW *wk) {
    dm20_work_move_jp__176[wk->unk_004]();
}


extern u8 dm20_tbl[];
void dm20_work_mov00(PLW *wk);
void dm20_work_mov00(PLW *wk) {
    s16 temp_v1;
    void *temp_s0;

    if (Sys->unk_000[7] != 2) {
        wk->unk_002 = 0;
        wk->unk_004 += 1;
        return;
    }
    temp_s0 = (u8 *)dm20_set_tbl.v_u8 + (wk->unk_023 * 4);
    temp_v1 = wk->timer - 1;
    wk->timer = temp_v1;
    if ((s16) temp_v1 <= 0) {
        wk->vel_x += 1;
        wk->timer = *(s32 *)((((s32 *)dm20_tbl)[M2C_FIELD(temp_s0, s8 *, 1)]) + (wk->vel_x * 8));
        if (wk->timer < 0) {
            wk->unk_002 = 0;
            wk->unk_004 += 1;
            return;
        }
        goto block_6;
    }
block_6:
    dm20_work_mov(wk);
    wk->unk_002 = M2C_FIELD(((((s32 *)dm20_tbl)[M2C_FIELD(temp_s0, s8 *, 1)]) + (wk->vel_x * 8)), s8 *, 7);
}

void dm20_work_mov01(PLW *wk) {
    Push_work();
}

static void dm20_work_mov(PLW *wk) {
    s8 *set;
    s8 *base;
    s8 *prev;
    s32 t;
    s8 *rec;
    s16 time;

    set = &dm20_set_tbl.v_s8[wk->unk_023 * 4];
    base = (s8 *)((s32 *)dm20_tbl)[set[1]];
    rec = base + wk->vel_x * 8;
    if (rec[6] != 0) {
        *(Dm20V3 *)&wk->unk_030 = dm20_pos_tbl[rec[2]];
        *(Dm20V3 *)&wk->unk_048 = dm20_scl_tbl[rec[3]];
        *(Dm20V3 *)&wk->unk_07C = dm20_ang_tbl[rec[4]];
        return;
    }
    time = *(s16 *)rec;
    prev = base + (wk->vel_x - 1) * 8;
    t = time - wk->timer;
    if (prev[2] != rec[2]) {
        *(DM20Vec *)&wk->unk_030 = dm20_calc_point3((DM20Vec *)&dm20_pos_tbl[prev[2]], (DM20Vec *)&dm20_pos_tbl[rec[2]], time, t);
    }
    if (prev[3] != rec[3]) {
        *(DM20Vec *)&wk->unk_048 = dm20_calc_point3((DM20Vec *)&dm20_scl_tbl[prev[3]], (DM20Vec *)&dm20_scl_tbl[rec[3]], time, t);
    }
    if (prev[4] != rec[4]) {
        *(DM20Vec *)&wk->unk_07C = dm20_calc_point3((DM20Vec *)&dm20_ang_tbl[prev[4]], (DM20Vec *)&dm20_ang_tbl[rec[4]], time, t);
    }
}
static DM20Vec dm20_calc_point3(DM20Vec *arg1, DM20Vec *arg2, s32 arg3, s32 arg4) {
    DM20Vec pos;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;

    temp_f2 = (f32) arg3;
    temp_f3 = arg1->x;
    temp_f1 = (f32) arg4;
    pos.x = temp_f3 + (temp_f1 * ((arg2->x - temp_f3) / temp_f2));
    temp_f3_2 = arg1->y;
    pos.y = temp_f3_2 + (temp_f1 * ((arg2->y - temp_f3_2) / temp_f2));
    temp_f3_3 = arg1->z;
    pos.z = temp_f3_3 + (temp_f1 * ((arg2->z - temp_f3_3) / temp_f2));
    return pos;
}
