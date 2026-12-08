#include "common.h"
#include "plw.h"
PLW *Pull_work(PLW *parent, s32 kind, s32 mode); /* D16: object work (handler at PLW.move 0x10); pull.c returns it as void * */
#include "m2c.h"
void dm23_mes_move(void);
static void dm23_cam_move(void);
static void dm23_work_calc(PLW *wk);
static void dm23_work_mov(PLW *wk);
extern void (*dm23_work_move_jp__230[])();
static void dm23_work_move();
void dm23_work_mov04();
void dm23_work_mov01();
void dm23_work_mov00();
s32 Push_work();
static void dm23_work_die();

void draw_dm23();
extern void (*dm23_main_jmp__38[])();
s32 Dm23_set();
s32 Dm23_set(void) {
    s32 var_a0;

    dm23_main_jmp__38[Sys->unk_000[7]]();
    if (Sys->unk_000[7] == 0) {
        return 1;
    }
    if (M2C_FIELD(Sys, s16 *, 0xA) == 0) {
        if (M2C_FIELD(Sys, s16 *, 0x10) < 3) {
            var_a0 = 1;
        } else {
            var_a0 = 2;
        }
        if (CheckDemoCut(var_a0) != 0) {
            Sys->unk_000[7] = 3;
        }
    }
    if (M2C_FIELD(Sys, s8 *, 0x177) == 0) {
        Work_move(5);
        Work_move(3);
        Work_move(6);
    }
    GameTransSet((s32 *) draw_dm23);
    return 0;
}

static M2C_UNK dm23_cam_init(void);
static s32 dm23_mes_init();
M2C_UNK load_demo_message();
M2C_UNK sdDemoVoiceLoadN(M2C_UNK);
void dm23_init();
void dm23_init(void) {
    s8 temp_v1;

    if (M2C_FIELD(Sys, s8 *, 0x177) != 0) {
        Sys->unk_000[7] = 0;
        return;
    }
    Sys->unk_000[7] += 1;
    M2C_FIELD(Sys, s16 *, 0x10) = 0;
    M2C_FIELD(Sys, s16 *, 0xE) = 0;
    M2C_FIELD(Sys, s16 *, 0xC) = 0;
    M2C_FIELD(Sys, s16 *, 0x14) = 0;
    M2C_FIELD(Sys, s16 *, 0x12) = 0;
    temp_v1 = Sys->unk_03B[0xE4];
    if (temp_v1 == 0) {
        M2C_FIELD(Sys, s16 *, 0xA) = 1;
    } else if (temp_v1 == 1) {
        M2C_FIELD(Sys, s16 *, 0xA) = 2;
    } else {
        M2C_FIELD(Sys, s16 *, 0xA) = 0;
    }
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
    dm23_cam_init();
    dm23_mes_init();
    ending_sl_vo_work_init();
    load_demo_message();
    sdDemoVoiceLoadN(0);
    load(26);
}

typedef struct { u8 pad[7]; s8 value; } Cam;
static void dm23_work_set(void);
extern Cam *dm23_cam_tbl[];
void dm23_wait(void);
void dm23_wait(void) {
    s8 temp_v1;

    if (LoadBusyCheck() == 0) {
        Sys->unk_000[7] += 1;
        dm23_work_set();
        if (M2C_FIELD(Sys, s16 *, 0xA) != 0) {
            sdStreamStopN();
            CpSnd_stream_play(0x23);
        }
        screen_fade_set(-1, 0x14, 0);
        temp_v1 = dm23_cam_tbl[M2C_FIELD(Sys, s16 *, 0xA)][M2C_FIELD(Sys, s16 *, 0x10)].value;
        if (temp_v1 >= 0) {
            CpSnd_sl_vo_Req(temp_v1 & 0xFF, 8, 0);
        }
    }
}

M2C_UNK ending_sl_vo_move();
void dm23_move(void);
void dm23_move(void) {
    s8 temp_v1;

    s32 t;
    s16 a2;

    t = M2C_FIELD(Sys, s16 *, 0xC) - 1;
    M2C_FIELD(Sys, s16 *, 0xC) = t;
    if ((s16)t <= 0) {
        M2C_FIELD(Sys, s16 *, 0x10) = M2C_FIELD(Sys, s16 *, 0x10) + 1;
        M2C_FIELD(Sys, s16 *, 0xC) = *(s16 *)&dm23_cam_tbl[M2C_FIELD(Sys, s16 *, 0xA)][M2C_FIELD(Sys, s16 *, 0x10)];
        a2 = M2C_FIELD(Sys, s16 *, 0xA);
        if ((s8)dm23_cam_tbl[a2][M2C_FIELD(Sys, s16 *, 0x10)].pad[4] != 0) {
            if (a2 == 0) {
                screen_fade_set(-0x10000, 0xAF, 1);
                sdStreamFadeOutN(0xBF);
            } else {
                screen_fade_set(-0x10000, 0x3C, 1);
                sdStreamFadeOutN(0x3C);
            }
            ending_sl_vo_init(0, 2, 0x3C);
        }
        temp_v1 = dm23_cam_tbl[M2C_FIELD(Sys, s16 *, 0xA)][M2C_FIELD(Sys, s16 *, 0x10)].value;
        if (temp_v1 >= 0) {
            CpSnd_sl_vo_Req(temp_v1 & 0xFF, 8, 0);
        }
        if (M2C_FIELD(Sys, s16 *, 0xC) == -1) {
            Sys->unk_000[7] += 1;
            return;
        }
    }
    ending_sl_vo_move();
    dm23_cam_move();
    dm23_mes_move();
}

void dm23_exit();
void dm23_exit(PLW *wk) {
    if (screen_fade_ck() == 0) {
        if ((M2C_FIELD(Sys, s8 *, 0x177) != 0) && (M2C_FIELD(Sys, s16 *, 0xA) == 0)) {
            if (M2C_FIELD(Sys, s16 *, 0x10) < 3) {
                M2C_FIELD(Sys, s8 *, 0x181) = 1;
            } else {
                M2C_FIELD(Sys, s8 *, 0x181) = 0;
                sdStreamStopN();
            }
        } else {
            sdStreamStopN();
            M2C_FIELD(Sys, s8 *, 0x181) = 0;
        }
        Sys->unk_000[7] = 0;
        M2C_FIELD(Sys, s16 *, 0x10) = 0;
        M2C_FIELD(Sys, s16 *, 0xE) = 0;
        M2C_FIELD(Sys, s16 *, 0xC) = 0;
        M2C_FIELD(Sys, s16 *, 0x14) = 0;
        M2C_FIELD(Sys, s16 *, 0x12) = 0;
        M2C_FIELD(Sys, s16 *, 0xA) = 0;
        Work_chain_init(5);
        Work_chain_init(3);
    }
}

typedef struct { f32 x, y, z; } DmV3;
extern DmV3 dm23_campos_tbl[];
extern DmV3 dm23_camtar_tbl[];
static M2C_UNK dm23_cam_init(void) {
    extern f32 cam_w[];
    s32 tar;
    s16 t;
    s32 pos;
    SYS *s;
    Cam *c;
    M2C_FIELD(Sys, s16 *, 0x10) = 0;
    s = (SYS *)Sys;
    c = dm23_cam_tbl[M2C_FIELD(s, s16 *, 0xA)]; c = (Cam *)((M2C_FIELD(s, s16 *, 0x10) << 3) + (s32)c);
    tar = (s8)c->pad[3];
    t = *(s16 *)c;
    pos = (s8)c->pad[2];
    *(DmV3 *)&cam_w[0] = dm23_campos_tbl[pos];
    *(DmV3 *)&cam_w[3] = dm23_camtar_tbl[tar];
    M2C_FIELD(s, s16 *, 0xC) = t;
}

static void dm23_cam_shake_mov(void);
static void dm23_calc_point3(void *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4);
extern DmV3 dm23_campos_tbl[];
extern DmV3 dm23_camtar_tbl[];
static void dm23_cam_move(void) {
    extern DmV3 cam_w[];
    DmV3 tar;
    Cam *tbl;
    Cam *prev;
    Cam *cur;
    s16 time;
    s32 cnt;
    s16 idx;
    DmV3 *src; DmV3 *dst;

    tbl = dm23_cam_tbl[M2C_FIELD(Sys, s16 *, 0xA)];
    idx = M2C_FIELD(Sys, s16 *, 0x10);
    prev = &tbl[idx - 1];
    cur = &tbl[idx];
    time = *(s16 *)cur;
    cnt = time - M2C_FIELD(Sys, s16 *, 0xC);
    if ((s8)cur->pad[5] != 0) {
        cam_w[0] = dm23_campos_tbl[(s8)cur->pad[2]];
        cam_w[1] = dm23_camtar_tbl[(s8)cur->pad[3]];
        return;
    }
    if ((s8)prev->pad[2] != (s8)cur->pad[2]) {
        src = &dm23_campos_tbl[(s8)prev->pad[2]]; dst = &dm23_campos_tbl[(s8)cur->pad[2]]; dm23_calc_point3(cam_w, src, dst, time, cnt);
    }
    src = &dm23_camtar_tbl[(s8)prev->pad[3]]; dst = &dm23_camtar_tbl[(s8)cur->pad[3]]; dm23_calc_point3(&tar, src, dst, time, cnt);
    cam_w[1] = tar;
    dm23_cam_shake_mov();
}

static f32 dm23_calc_point(f32 arg0, f32 arg1, s32 arg2, s32 arg3);
typedef union { s64 d; s8 b[8]; } DM23_TBL8;
extern DM23_TBL8 anon_144_003F0198;
extern DM23_TBL8 anon_145_003F01A0;
extern f32 cam_w[];
f32 flSin(f32);
static void dm23_cam_shake_mov(void) {
    DM23_TBL8 a;
    DM23_TBL8 b;
    s16 t;
    s8 i;
    f32 y;
    f32 x;
    f32 s;
    f32 pb0;
    f32 pb1;
    f32 pa0;
    f32 pa1;

    a = anon_144_003F0198;
    b = anon_145_003F01A0;
    if ((s8)dm23_cam_tbl[M2C_FIELD(Sys, s16 *, 0xA)][M2C_FIELD(Sys, s16 *, 0x10)].pad[6] != 0) {
        t = M2C_FIELD(Sys, s16 *, 0xC);
        i = 8 - (s8)((t / 4) % 7 + 1);
        y = 0.01f * a.b[i - 1];
        pb0 = 0.01f * b.b[i - 1];
        pb1 = 0.01f * b.b[i];
        x = dm23_calc_point(y, 0.01f * a.b[i], 4, 4 - (s8)(t % 4));
        y = dm23_calc_point(pb0, pb1, 4, 4 - (s8)(t % 4));
        if ((s8)dm23_cam_tbl[M2C_FIELD(Sys, s16 *, 0xA)][M2C_FIELD(Sys, s16 *, 0x10)].pad[6] < 2) {
            cam_w[3] += x;
            cam_w[4] += y;
        } else {
            s = (3.1415927f * ((f32)M2C_FIELD(Sys, s16 *, 0xC) / 1.9444444f)) / 180.0f;
            x *= flSin(s);
            s = y * flSin(s);
            cam_w[3] += x;
            cam_w[4] += s;
        }
    }
}

extern u8 dm23_mes_tbl[];
static s32 dm23_mes_init(void) {
    M2C_FIELD(Sys, s16 *, 0x12) = 0;
    M2C_FIELD(Sys, s16 *, 0x14) = (s16) *(s32 *)((((s32 *)dm23_mes_tbl)[M2C_FIELD(Sys, s16 *, 0xA)]) + (M2C_FIELD(Sys, s16 *, 0x12) * 4));
    return nfInit(0);
}

M2C_UNK dm_mes_put00(s32, s32, s32);
void dm23_mes_move(void) {
    struct dm23_entry { s16 delay; u8 code; s8 flag; };
    s32 off;
    struct dm23_entry *e;
    s16 *p = &M2C_FIELD(Sys, s16 *, 0x14);
    s8 flag;
    s16 code;
    s16 win;

    if (*p < 0) return;
    if ((s16)(--*p) == 0) {
        M2C_FIELD(Sys, s16 *, 0x12) += 1;
        M2C_FIELD(Sys, s16 *, 0x14) = ((struct dm23_entry **)dm23_mes_tbl)[M2C_FIELD(Sys, s16 *, 0xA)][M2C_FIELD(Sys, s16 *, 0x12)].delay;
        if (M2C_FIELD(Sys, s16 *, 0x14) < 0) return;
    }
    off = M2C_FIELD(Sys, s16 *, 0x12) * 4;
    e = (struct dm23_entry *)(off + (s32)((struct dm23_entry **)dm23_mes_tbl)[M2C_FIELD(Sys, s16 *, 0xA)]);
    if (e->flag >= 0) {
        flag = e->flag;
        code = e->code;
        if (flag == 1) {
            win = 0;
        } else {
            win = 3;
        }
        dm_mes_put00(code, flag, win);
    }
}

static void dm23_work_ini(PLW *wk);
typedef struct { u8 a[4]; } ws_tbl;
extern ws_tbl anon_208_003F01A8;
extern u8 dm23_set_tbl[];
static void dm23_work_set(void) {
    ws_tbl sp4C;
    s8 *p;
    s32 i;
    PLW *wk;

    sp4C = anon_208_003F01A8;
    for (i = 0; ; i++) {
        p = (s8 *)(((s32 *)dm23_set_tbl)[M2C_FIELD(Sys, s16 *, 0xA)] + i * 8);
        if (p[0] < 0) {
            break;
        }
        if ((wk = (PLW *)Pull_work(0, sp4C.a[p[3]], 1)) == 0) {
            break;
        }
        wk->vel_y = p[0];
        wk->move = dm23_work_move;
        wk->unk_023 = p[5];
        wk->vel_x = i;
        wk->unk_020 = p[4];
        wk->disp_on = 0;
        dm23_work_ini(wk);
    }
}

extern u8 model_work[];
extern u8 dm23_ang_tbl[];
extern u8 dm23_fad_tbl[];
extern u8 dm23_pos_tbl[];
extern u8 dm23_scl_tbl[];
extern u8 dm23_set_tbl[];
extern u8 dm23_tbl[];
static void dm23_work_ini(PLW *wk) {
    struct r170_vec3 { f32 x, y, z; };
    struct r170_vec4 { f32 x, y, z, w; };
    s8 *temp_v1;
    s8 *temp_a1;

    wk->unk_022 = 0;
    temp_v1 = (s8 *) ((((s32 *)dm23_set_tbl)[M2C_FIELD(Sys, s16 *, 0xA)]) + (wk->vel_x * 8));
    temp_a1 = (s8 *) ((((s32 *)dm23_tbl)[temp_v1[1]]) + (wk->unk_022 * 8));
    *(struct r170_vec3 *)((u8 *)wk + 0x30) = *(struct r170_vec3 *)(dm23_pos_tbl + temp_a1[2] * 0xC);
    *(struct r170_vec3 *)((u8 *)wk + 0x48) = *(struct r170_vec3 *)(dm23_scl_tbl + temp_a1[3] * 0xC);
    *(struct r170_vec3 *)((u8 *)wk + 0x7C) = *(struct r170_vec3 *)(dm23_ang_tbl + temp_a1[4] * 0xC);
    *(struct r170_vec4 *)((u8 *)wk + 0x60) = *(struct r170_vec4 *)(dm23_fad_tbl + temp_a1[5] * 0x10);
    wk->disp_flags = 0x41F;
    wk->model_id = (s16) temp_v1[0];
    wk->model = model_work + 0x40;
    wk->timer = *(s16 *)temp_a1;
    wk->disp_on = temp_a1[7];
}

static void dm23_work_move(PLW *wk) {
    dm23_work_move_jp__230[wk->unk_020]();
}

void dm23_work_mov00(PLW *wk) {
    dm23_work_mov(wk);
}

void dm23_work_mov01(PLW *wk) {
    dm23_work_mov(wk);
}

void dm23_work_mov02(PLW *wk);
void dm23_work_mov02(PLW *wk) {
    struct r170_vec3 { f32 x, y, z; };
    struct r170_vec3 sp20;
    s8 r;
    s8 *p;

    dm23_work_mov(wk);
    r = wk->routine_0;
    switch (r) {
    case 0:
        wk->routine_0 = r + 1;
        *(struct r170_vec3 *)((u8 *)wk + 0x70) = ((struct r170_vec3 *)(dm23_pos_tbl + 0x18))[wk->unk_023 * 2];
        *(struct r170_vec3 *)((u8 *)wk + 0x30) = *(struct r170_vec3 *)((u8 *)wk + 0x70);
        *(struct r170_vec3 *)((u8 *)wk + 0x54) = ((struct r170_vec3 *)(dm23_pos_tbl + 0x24))[wk->unk_023 * 2];
        p = (s8 *)(((s32 *)dm23_set_tbl)[M2C_FIELD(Sys, s16 *, 0xA)] + (wk->vel_x * 8));
        wk->acc_y = *(s16 *)(((s32 *)dm23_tbl)[p[1]] + 0x10);
        break;
    case 1:
        switch (wk->unk_022) {
        case 0:
        case 1:
            break;
        case 2:
            dm23_calc_point3(&sp20, (u8 *)wk + 0x70, (u8 *)wk + 0x54, wk->acc_y, wk->acc_y - wk->timer);
            *(struct r170_vec3 *)((u8 *)wk + 0x30) = sp20;
            break;
        case 3:
            wk->routine_0 = r + 1;
            break;
        }
        break;
    }
}

typedef struct { s32 a[4]; } m03_tbl;
extern m03_tbl anon_260_00387540;
void dm23_work_mov03(PLW *wk);
void dm23_work_mov03(PLW *wk) {
    m03_tbl sp20;
    f32 temp_f0;
    s16 temp_v1_2;
    s32 idx;
    s8 temp_v1;

    sp20 = anon_260_00387540;
    dm23_work_mov(wk);
    temp_v1 = wk->routine_0;
    switch (temp_v1) {
    case 0:
        wk->routine_0 = temp_v1 + 1;
        wk->disp_flags |= 0x10;
        wk->scale_z_bits = 0x3F800000;
        wk->scale_y = 1.0f;
        wk->scale_x = 1.0f;
        break;
    }
    temp_v1_2 = wk->timer;
    idx = (s8)((temp_v1_2 / 2) % 4);
    temp_f0 = 0.01f * (f32)sp20.a[idx];
    wk->scale_y = temp_f0;
    wk->scale_x = temp_f0;
}

void dm23_work_mov04(PLW *wk) {
    dm23_work_mov(wk);
}

static void dm23_work_mov(PLW *wk) {
    s8 *p;
    s8 *e;

    if (Sys->unk_000[7] != 2) {
        wk->disp_on = 0;
        dm23_work_die(wk);
        return;
    }
    p = (s8 *)(((s32 *)dm23_set_tbl)[M2C_FIELD(Sys, s16 *, 0xA)] + (wk->vel_x * 8));
    wk->disp_on = ((s8 *)(((s32 *)dm23_tbl)[p[1]] + (wk->unk_022 * 8)))[7];
    p = (s8 *)(((s32 *)dm23_set_tbl)[M2C_FIELD(Sys, s16 *, 0xA)] + (wk->vel_x * 8));
    if (--wk->timer <= 0) {
        wk->unk_022 += 1;
        e = (s8 *)(((s32 *)dm23_tbl)[p[1]] + (wk->unk_022 * 8));
        wk->timer = *(s16 *)e;
        if (wk->timer < 0) {
            wk->disp_on = 0;
            dm23_work_die(wk);
            return;
        }
        if (e[5] == 0) {
            wk->disp_flags |= 0x20;
        }
        wk->disp_on = e[7];
    }
    dm23_work_calc(wk);
}

static void dm23_work_die(PLW *wk) {
    Push_work();
}

static void dm23_calc_fade(void *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4);
static void dm23_work_calc(PLW *wk) {
    struct r170_vec3 { f32 x, y, z; };
    struct r170_vec4 { f32 x, y, z, w; };
    struct r170_vec4 fad;
    struct r170_vec3 pos;
    struct r170_vec3 scl;
    struct r170_vec3 ang;
    s8 *p;
    s8 *base;
    s8 *prev;
    s32 n;
    s8 *cur;
    s32 t;
    u8 *src;
    u8 *dst;

    p = (s8 *)(((s32 *)dm23_set_tbl)[M2C_FIELD(Sys, s16 *, 0xA)] + (wk->vel_x * 8));
    base = (s8 *)((s32 *)dm23_tbl)[p[1]];
    cur = base + wk->unk_022 * 8;
    if (cur[6] != 0) {
        *(struct r170_vec3 *)((u8 *)wk + 0x30) = *(struct r170_vec3 *)(dm23_pos_tbl + cur[2] * 0xC);
        *(struct r170_vec3 *)((u8 *)wk + 0x48) = *(struct r170_vec3 *)(dm23_scl_tbl + cur[3] * 0xC);
        *(struct r170_vec3 *)((u8 *)wk + 0x7C) = *(struct r170_vec3 *)(dm23_ang_tbl + cur[4] * 0xC);
        *(struct r170_vec4 *)((u8 *)wk + 0x60) = *(struct r170_vec4 *)(dm23_fad_tbl + cur[5] * 0x10);
        return;
    }
    t = *(s16 *)cur;
    prev = base + (wk->unk_022 - 1) * 8;
    n = t - wk->timer;
    if (prev[2] != cur[2]) {
        src = dm23_pos_tbl + prev[2] * 0xC;
        dst = dm23_pos_tbl + cur[2] * 0xC;
        dm23_calc_point3(&pos, src, dst, t, n);
        *(struct r170_vec3 *)((u8 *)wk + 0x30) = pos;
    }
    if (prev[3] != cur[3]) {
        src = dm23_scl_tbl + prev[3] * 0xC;
        dst = dm23_scl_tbl + cur[3] * 0xC;
        dm23_calc_point3(&scl, src, dst, t, n);
        *(struct r170_vec3 *)((u8 *)wk + 0x48) = scl;
    }
    if (prev[4] != cur[4]) {
        src = dm23_ang_tbl + prev[4] * 0xC;
        dst = dm23_ang_tbl + cur[4] * 0xC;
        dm23_calc_point3(&ang, src, dst, t, n);
        *(struct r170_vec3 *)((u8 *)wk + 0x7C) = ang;
    }
    if (prev[5] != cur[5]) {
        src = dm23_fad_tbl + prev[5] * 0x10;
        dst = dm23_fad_tbl + cur[5] * 0x10;
        dm23_calc_fade(&fad, src, dst, t, n);
        *(struct r170_vec4 *)((u8 *)wk + 0x60) = fad;
    }
}

static void dm23_calc_point3(void *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4) {
    struct vec3 { f32 x, y, z; } pos;

    pos.x = dm23_calc_point(M2C_FIELD(arg1, f32 *, 0), M2C_FIELD(arg2, f32 *, 0), arg3, arg4);
    pos.y = dm23_calc_point(M2C_FIELD(arg1, f32 *, 4), M2C_FIELD(arg2, f32 *, 4), arg3, arg4);
    pos.z = dm23_calc_point(M2C_FIELD(arg1, f32 *, 8), M2C_FIELD(arg2, f32 *, 8), arg3, arg4);
    *(struct vec3 *)arg0 = pos;
}

static void dm23_calc_fade(void *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4) {
    struct vec4 { f32 x, y, z, w; } pos;
    pos.x = dm23_calc_point(M2C_FIELD(arg1, f32 *, 0), M2C_FIELD(arg2, f32 *, 0), arg3, arg4);
    pos.y = dm23_calc_point(M2C_FIELD(arg1, f32 *, 4), M2C_FIELD(arg2, f32 *, 4), arg3, arg4);
    pos.z = dm23_calc_point(M2C_FIELD(arg1, f32 *, 8), M2C_FIELD(arg2, f32 *, 8), arg3, arg4);
    pos.w = dm23_calc_point(M2C_FIELD(arg1, f32 *, 12), M2C_FIELD(arg2, f32 *, 12), arg3, arg4);
    *(struct vec4 *)arg0 = pos;
}

static f32 dm23_calc_point(f32 arg0, f32 arg1, s32 arg2, s32 arg3) {
    return arg0 + ((f32)arg3 * ((arg1 - arg0) / (f32)arg2));
}
