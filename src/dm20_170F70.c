#include "common.h"
#include "plw.h"
void dm20_01_work_move_01_01(PLW *wk); /* D16: a0 accesses fit PLW */
void dm20_01_work_move_05(PLW *wk); /* D16: a0 accesses fit PLW */
PLW *Pull_work(s32 parent, s32 kind, s32 mode); /* D16: object work (handler at PLW.move 0x10); pull.c returns it as void * */
#include "m2c.h"
static void dm20_01_mes_move(void);
static void dm20_01_cam_move(void);
s32 Push_work();
static void dm20_01_work_die();

s32 CheckDemoCut(s32 arg0);
s32 CheckDemoCut(s32 arg0) {
    if (M2C_FIELD(Sys, s8 *, 0x177) != 0) {
        return 0;
    }
    if (screen_fade_ck() != 0) {
        return 0;
    }
    if (Start_demo_cut() != 0) {
        M2C_FIELD(Sys, s8 *, 0x177) = 1;
        if (arg0 != 0) {
            if (M2C_FIELD(Sys, s8 *, 0x108) != 0) {
                screen_fade_set(-1, 0x14, 1);
            } else if (M2C_FIELD(Sys, s8 *, 0x11F) < 2) {
                screen_fade_set(-0x10000, 0x14, 1);
            } else {
                screen_fade_set(-0xEFEFF0, 0x14, 1);
            }
            if (arg0 & 2) {
                sdStreamFadeOutN(0x28);
                M2C_FIELD(Sys, s8 *, 0x181) = 0;
            }
            sdAllSoundOffN();
        }
        return 1;
    }
    return 0;
}

void draw_dm23();
s32 CheckDemoCut(s32 arg0);
extern void (*dm20_01_main_jmp__38[])();
s32 Dm20_01_set();
s32 Dm20_01_set(void) {
    dm20_01_main_jmp__38[Sys->unk_000[7]]();
    if (Sys->unk_000[7] == 0) {
        return 1;
    }
    if ((M2C_FIELD(Sys, s16 *, 0xE) == 1) && (CheckDemoCut(2) != 0)) {
        Sys->unk_000[7] = 3;
    }
    if (M2C_FIELD(Sys, s8 *, 0x177) == 0) {
        Work_move(3);
        Work_move(6);
    }
    fog_move();
    GameTransSet((s32 *) draw_dm23);
    return 0;
}

static void dm20_01_mes_init();
static void dm20_01_cam_init(void);
void dm20_01_init(void);
void dm20_01_init(void) {
    if (M2C_FIELD(Sys, s8 *, 0x177) != 0) {
        Sys->unk_000[7] = 0;
        return;
    }
    Sys->unk_000[7] += 1;
    M2C_FIELD(Sys, s16 *, 0x14) = 0;
    M2C_FIELD(Sys, s16 *, 0x12) = 0;
    M2C_FIELD(Sys, s16 *, 0x10) = 0;
    M2C_FIELD(Sys, s16 *, 0xE) = 0;
    M2C_FIELD(Sys, s16 *, 0xA) = 0;
    M2C_FIELD(Sys, s16 *, 0xC) = 0;
    if (Sys->unk_03B[0xCD] != 0) {
        M2C_FIELD(Sys, s16 *, 0xE) = 0;
    } else {
        M2C_FIELD(Sys, s16 *, 0xE) = 1;
    }
    Palette_Init();
    Texture_Init();
    Work_init_all();
    LoadReqKill();
    camera_init(0);
    bg_set(0);
    fog_init(3);
    light_set(0);
    dm20_01_cam_init();
    dm20_01_mes_init();
    ending_sl_vo_work_init();
    load(0x17);
    load_demo_message();
    sdDemoVoiceLoadN(0);
    if (Sys->unk_03B[0x1E] != 0) {
        load_req(6);
        load_req(0);
        load_req_player_face(1 << (1 - Sys->unk_03B[0xD6]));
    }
}

M2C_UNK CpSnd_sl_vo_Req(M2C_UNK, M2C_UNK, M2C_UNK);
static void dm20_01_work_set(void);
extern u8 *dm20_01_cam_tbl[2];
void dm20_01_wait(void);
void dm20_01_wait(void) {
    u8 *p;
    s8 temp_v1;

    if (LoadBusyCheck() == 0) {
        Sys->unk_000[7] += 1;
        dm20_01_work_set();
        screen_init();
        screen_fade_set(-1, 0x14, 0);
        sdStreamStopN();
        CpSnd_stream_play(0x22);
        p = dm20_01_cam_tbl[M2C_FIELD(Sys, s16 *, 0xE)];
        temp_v1 = p[M2C_FIELD(Sys, s16 *, 0x12) * 8 + 4];
        if (temp_v1 >= 0) {
            CpSnd_sl_vo_Req(temp_v1 & 0xFF, 8, 0);
        }
    }
}

void dm20_01_move(void);
void dm20_01_move(void) {
    s8 v;
    s32 t;
    u8 *a0;
    if (M2C_FIELD(Sys, s8 *, 0x177) == 0) {
        t = M2C_FIELD(Sys, s16 *, 0x10) - 1;
        M2C_FIELD(Sys, s16 *, 0x10) = t;
        if ((s16)t <= 0) {
            M2C_FIELD(Sys, s16 *, 0x12) += 1;
            if ((s8)dm20_01_cam_tbl[M2C_FIELD(Sys, s16 *, 0xE)][M2C_FIELD(Sys, s16 *, 0x12) * 8 + 6] == 1) {
                M2C_FIELD(Sys, s16 *, 0x12) += *(&player_work->unk_518[0x15] + (Sys->unk_03B[0xD6] * 0x5D0)) - 1;
            } else if ((s8)dm20_01_cam_tbl[M2C_FIELD(Sys, s16 *, 0xE)][M2C_FIELD(Sys, s16 *, 0x12) * 8 + 6] == 2) {
                M2C_FIELD(Sys, s16 *, 0x12) += 1;
                if ((s8)dm20_01_cam_tbl[M2C_FIELD(Sys, s16 *, 0xE)][M2C_FIELD(Sys, s16 *, 0x12) * 8 + 6] == 2) {
                    M2C_FIELD(Sys, s16 *, 0x12) += 1;
                }
            }
            a0 = dm20_01_cam_tbl[M2C_FIELD(Sys, s16 *, 0xE)];
            M2C_FIELD(Sys, s16 *, 0x10) = *(s16 *)(a0 + M2C_FIELD(Sys, s16 *, 0x12) * 8);
            if ((s8)a0[M2C_FIELD(Sys, s16 *, 0x12) * 8 + 7] != 0) {
                screen_fade_set(-1, 0x14, 1);
            }
            v = (s8)dm20_01_cam_tbl[M2C_FIELD(Sys, s16 *, 0xE)][M2C_FIELD(Sys, s16 *, 0x12) * 8 + 4];
            if (v >= 0) {
                CpSnd_sl_vo_Req(v & 0xFF, 8, 0);
            }
            if (M2C_FIELD(Sys, s16 *, 0xE) == 1 && M2C_FIELD(Sys, s16 *, 0x12) == 7) {
                sdStreamFadeOutN(0x3C);
            }
            if (M2C_FIELD(Sys, s16 *, 0x10) == -1) {
                Sys->unk_000[7] += 1;
                return;
            }
        }
        ending_sl_vo_move();
        dm20_01_cam_move();
        dm20_01_mes_move();
    }
}

void dm20_01_exit();
void dm20_01_exit(PLW *wk) {
    s16 temp_a0;

    if (screen_fade_ck() == 0) {
        Sys->unk_000[7] = 0;
        M2C_FIELD(Sys, s16 *, 0x14) = 0;
        M2C_FIELD(Sys, s16 *, 0x12) = 0;
        M2C_FIELD(Sys, s16 *, 0x10) = 0;
        M2C_FIELD(Sys, s16 *, 0xE) = 0;
        M2C_FIELD(Sys, s16 *, 0xA) = 0;
        M2C_FIELD(Sys, s16 *, 0xC) = 0;
        Work_chain_init(5);
        Work_chain_init(3);
        temp_a0 = M2C_FIELD(Sys, s16 *, 0xE);
        if ((temp_a0 == 1) && (M2C_FIELD(Sys, s8 *, 0x177) != 0)) {
            sdStreamStopN(temp_a0, Sys);
            CpSnd_sl_vo_Req(1, 8, 0);
        }
    }
}

extern void (*dm20_01_work_move00_jp__228[2])();
extern void (*dm20_01_work_move01_jp__256[2])();
extern void (*dm20_01_work_move02_jp__285[2])();
extern void (*dm20_01_work_move_jp__213[])();
static void dm20_01_cam_init(void) {
    typedef struct { f32 x, y, z; } V;
    extern V dm20_01_campos_tbl[];
    extern V dm20_01_camtar_tbl[];
    extern f32 dm20_01_lnsang_tbl[1];
    extern V cam_w[];
    struct { s16 timer; s8 pad[4]; s8 voice; } *cur;
    s32 a;
    s32 b;
    s16 t;

    M2C_FIELD(Sys, s16 *, 0x12) = 0;
    cur = (void *)(M2C_FIELD(Sys, s16 *, 0x12) * 8 + (s32)dm20_01_cam_tbl[M2C_FIELD(Sys, s16 *, 0xE)]);
    a = cur->pad[0];
    b = cur->pad[1];
    t = cur->timer;
    cam_w[0] = dm20_01_campos_tbl[a];
    cam_w[1] = dm20_01_camtar_tbl[b];
    cam_w[4].x = dm20_01_lnsang_tbl[0];
    M2C_FIELD(Sys, s16 *, 0x10) = t;
}

typedef struct { f32 x, y, z; } DM20Vec;
static DM20Vec dm20_01_calc_point3(DM20Vec *a, DM20Vec *b, s32 count, s32 index);
extern DM20Vec dm20_01_campos_tbl[];
extern DM20Vec dm20_01_camtar_tbl[];
extern f32 dm20_01_lnsang_tbl[1];
extern DM20Vec cam_w[];
static void dm20_01_cam_move(void) {
    struct { s16 timer; s8 pad[4]; s8 voice; } *prev;
    s32 index;
    struct { s16 timer; s8 pad[4]; s8 voice; } *cur;
    s32 count;
    u8 *tb;

    tb = dm20_01_cam_tbl[M2C_FIELD(Sys, s16 *, 0xE)];
    cur = (void *)(tb + M2C_FIELD(Sys, s16 *, 0x12) * 8);
    if (cur->pad[3] != 0) {
        cam_w[0] = dm20_01_campos_tbl[cur->pad[0]];
        cam_w[1] = dm20_01_camtar_tbl[cur->pad[1]];
        cam_w[4].x = dm20_01_lnsang_tbl[0];
        return;
    }
    prev = (void *)(tb + (M2C_FIELD(Sys, s16 *, 0x12) - 1) * 8);
    count = cur->timer;
    index = count - M2C_FIELD(Sys, s16 *, 0x10);
    if (prev->pad[0] != cur->pad[0]) {
        cam_w[0] = dm20_01_calc_point3(&dm20_01_campos_tbl[prev->pad[0]], &dm20_01_campos_tbl[cur->pad[0]], count, index);
    }
    if (prev->pad[1] != cur->pad[1]) {
        cam_w[1] = dm20_01_calc_point3(&dm20_01_camtar_tbl[prev->pad[1]], &dm20_01_camtar_tbl[cur->pad[1]], count, index);
    }
}

extern u8 dm20_01_mes_tbl[];
static void dm20_01_mes_init(PLW *wk) {
    s32 var_v0;

    if (M2C_FIELD(Sys, s16 *, 0xE) == 1) {
        var_v0 = 3;
    } else {
        var_v0 = *(&player_work->unk_518[0x15] + (Sys->unk_03B[0xD6] * 0x5D0)) - 1;
    }
    M2C_FIELD(Sys, s16 *, 0xC) = 0;
    M2C_FIELD(Sys, s16 *, 0xA) = (s16) *(s32 *)(*(s32 *)(dm20_01_mes_tbl + (var_v0 * 4)) + (M2C_FIELD(Sys, s16 *, 0xC) * 4));
    M2C_FIELD(Sys, s8 *, 0x162) = (s8) (*(&player_work->slot + (Sys->unk_03B[0xD6] * 0x5D0)) * 3);
    nfInit(0);
}

extern s8 reload_flag;
void dm_mes_put00(s32, s32, s32);
static void dm20_01_mes_move(void) {
    s16 idx;
    SYS *s;
    s32 t1;
    s8 *e;
    u8 **rp;

    if (M2C_FIELD(Sys, s16 *, 0xE) == 1) {
        idx = 3;
    } else {
        idx = *(&player_work->unk_518[0x15] + (Sys->unk_03B[0xD6] * 0x5D0)) - 1;
    }
    if (M2C_FIELD(Sys, s16 *, 0xA) >= 0) {
        if (--M2C_FIELD(Sys, s16 *, 0xA) == 0) {
            rp = (u8 **)(dm20_01_mes_tbl + idx * 4);
            M2C_FIELD(Sys, s16 *, 0xC) += 1;
            M2C_FIELD(Sys, s16 *, 0xA) = *(s16 *)(*rp + M2C_FIELD(Sys, s16 *, 0xC) * 4);
            if (M2C_FIELD(s = Sys, s16 *, 0xA) < 0) {
                return;
            }
            t1 = (M2C_FIELD(s, s16 *, 0xC) * 4 + *(s8 **)(dm20_01_mes_tbl + idx * 4))[3] - 1;
            if (t1 > 0) {
                M2C_FIELD(s, s8 *, 0x162) = t1 + *(&player_work->slot + (s->unk_03B[0xD6] * 0x5D0)) * 3;
                reload_flag = 9;
            }
        }
        e = *(s8 **)(dm20_01_mes_tbl + idx * 4); e = (s8 *)((M2C_FIELD(Sys, s16 *, 0xC) << 2) + (s32)e);
        if (e[3] >= 0) {
            dm_mes_put00((s16) ((u8 *)e)[2], 1, 0);
        }
    }
}

static void dm20_01_work_move(PLW *wk);
extern s8 *dm20_01_set_tbl[1];
extern s32 *dm20_01_tbl[1];
static void dm20_01_work_set(void) {
    s32 var_s0;
    s32 var_s1;
    s8 temp_v1;
    void *var_v0;

    var_s0 = 0;
    var_s1 = 0;
    while (1) {
        s8 *p = dm20_01_set_tbl[*(s16 *)((u8 *)Sys + 0xE)];
        temp_v1 = p[var_s1];
        if (temp_v1 < 0) {
            break;
        }
        if (temp_v1 == 0x36) {
            var_v0 = (void *)Pull_work(0, 6, 0);
            if (var_v0 == 0) {
                return;
            }
        } else {
            var_v0 = (void *)Pull_work(0, 3, 0);
            if (var_v0 == 0) {
                break;
            }
        }
        M2C_FIELD(var_v0, void (**)(PLW *), 0x10) = dm20_01_work_move;
        M2C_FIELD(var_v0, s32 *, 0x9C) = var_s0;
        var_s0 += 1;
        M2C_FIELD(var_v0, s8 *, 0x23) = dm20_01_set_tbl[*(s16 *)((u8 *)Sys + 0xE)][var_s1 + 3];
        M2C_FIELD(var_v0, s8 *, 0x20) = dm20_01_set_tbl[*(s16 *)((u8 *)Sys + 0xE)][var_s1 + 2];
        M2C_FIELD(var_v0, s8 *, 0x22) = dm20_01_set_tbl[*(s16 *)((u8 *)Sys + 0xE)][var_s1];
        var_s1 += 4;
        M2C_FIELD(var_v0, s8 *, 2) = 0;
    }
}

static void dm20_01_work_move(PLW *wk) {
    s32 *temp_a3_2;
    s32 temp_a3;
    s32 temp_a2;
    s32 temp_v1;
    void *temp_v1_2;
    s8 *temp_a1;

    if (Sys->unk_000[7] > 2) {
        wk->disp_on = 0;
        dm20_01_work_die();
        return;
    }
    if (wk->routine_0 != 0) {
        temp_a3 = M2C_FIELD(Sys, s16 *, 0xE);
        temp_a2 = wk->acc_y * 4;
        temp_a1 = dm20_01_set_tbl[temp_a3] + temp_a2;
        temp_a3_2 = dm20_01_tbl[temp_a3];
        temp_v1 = wk->timer - 1;
        wk->timer = temp_v1;
        if ((s16) temp_v1 <= 0) {
            wk->acc_x += 1;
            temp_v1_2 = (void *) (temp_a3_2[temp_a1[1]] + (wk->acc_x * 8));
            wk->timer = M2C_FIELD(temp_v1_2, s16 *, 0);
            if (wk->timer < 0) {
                wk->disp_on = 0;
                dm20_01_work_die();
                return;
            }
            wk->disp_on = M2C_FIELD(temp_v1_2, s8 *, 7);
        }
    }
    dm20_01_work_move_jp__213[wk->unk_020]();
}

void dm20_01_work_move_00();
void dm20_01_work_move_00(PLW *wk) {
    dm20_01_work_move00_jp__228[wk->routine_0]();
}

extern u8 model_work[];
extern u8 dm20_01_fad_tbl[];
extern u8 dm20_01_pos_tbl[];
extern u8 dm20_01_scl_tbl[];
void dm20_01_work_move_00_00(PLW *wk);
void dm20_01_work_move_00_00(PLW *wk) {
    struct v3 { f32 x, y, z; };
    struct v4 { f32 x, y, z, w; };
    u8 *a;
    u8 *e;
    u8 *b;

    wk->acc_x = 0;
    wk->routine_0 += 1;
    a = (u8 *)(*(s32 *)((u8 *)&dm20_01_set_tbl + M2C_FIELD(Sys, s16 *, 0xE) * 4) + wk->acc_y * 4);
    {
        s32 off = wk->acc_x * 8;
        s32 bs = *(s32 *)(*(s32 *)((u8 *)&dm20_01_tbl + M2C_FIELD(Sys, s16 *, 0xE) * 4) + M2C_FIELD(a, s8 *, 1) * 4);
        e = (u8 *)(bs + off);
    }
    *(struct v3 *)((u8 *)wk + 0x30) = *(struct v3 *)(dm20_01_pos_tbl + M2C_FIELD(e, s8 *, 2) * 0xC);
    *(struct v3 *)((u8 *)wk + 0x48) = *(struct v3 *)(dm20_01_scl_tbl + M2C_FIELD(e, s8 *, 3) * 0xC);
    *(struct v4 *)((u8 *)wk + 0x60) = *(struct v4 *)(dm20_01_fad_tbl + M2C_FIELD(e, s8 *, 2) * 0x10);
    wk->disp_flags = 0x411;
    wk->model_id = (s16) M2C_FIELD(a, s8 *, 0);
    wk->model = model_work + 0x40;
    wk->timer = M2C_FIELD(e, s16 *, 0);
    wk->disp_on = M2C_FIELD(e, s8 *, 7);
}

static f32 dm20_01_calc_point(s32 a, s32 b, f32 x, f32 y);
void dm20_01_work_move_00_01(PLW *wk);
void dm20_01_work_move_00_01(PLW *wk) {
    struct v3 { f32 x, y, z; };
    struct v4 { f32 x, y, z, w; };
    s8 *a;
    s32 bs;
    s8 *p;
    s32 idx;
    s8 *e;
    s32 n;

    a = (s8 *)(*(s32 *)((u8 *)&dm20_01_set_tbl + M2C_FIELD(Sys, s16 *, 0xE) * 4) + wk->acc_y * 4);
    bs = *(s32 *)(*(s32 *)((u8 *)&dm20_01_tbl + M2C_FIELD(Sys, s16 *, 0xE) * 4) + a[1] * 4);
    e = (s8 *)(bs + wk->acc_x * 8);
    if (e[6] != 0) {
        *(struct v3 *)&wk->pos3d_x = *(struct v3 *)(dm20_01_pos_tbl + e[2] * 0xC);
        *(struct v4 *)&wk->alpha = *(struct v4 *)(dm20_01_fad_tbl + e[5] * 0x10);
        *(struct v3 *)&wk->scale_x = *(struct v3 *)(dm20_01_scl_tbl + e[3] * 0xC);
        return;
    }
    n = *(s16 *)e;
    p = (s8 *)(bs + (wk->acc_x - 1) * 8);
    idx = n - wk->timer;
    if (p[3] != e[3]) {
        *(DM20Vec *)&wk->scale_x = dm20_01_calc_point3((DM20Vec *)(dm20_01_scl_tbl + p[3] * 0xC), (DM20Vec *)(dm20_01_scl_tbl + e[3] * 0xC), n, idx);
    }
    if (p[5] != e[5]) {
        wk->disp_flags |= 0x420;
        wk->alpha = dm20_01_calc_point(n, idx, *(f32 *)(dm20_01_fad_tbl + p[5] * 0x10), *(f32 *)(dm20_01_fad_tbl + e[5] * 0x10));
        wk->color_r = dm20_01_calc_point(n, idx, ((f32 *)(dm20_01_fad_tbl + 4))[p[5] * 4], ((f32 *)(dm20_01_fad_tbl + 4))[e[5] * 4]);
        wk->color_g = dm20_01_calc_point(n, idx, ((f32 *)(dm20_01_fad_tbl + 8))[p[5] * 4], ((f32 *)(dm20_01_fad_tbl + 8))[e[5] * 4]);
        wk->color_b = dm20_01_calc_point(n, idx, ((f32 *)(dm20_01_fad_tbl + 0xC))[p[5] * 4], ((f32 *)(dm20_01_fad_tbl + 0xC))[e[5] * 4]);
    }
}

void dm20_01_work_move_01();
void dm20_01_work_move_01(PLW *wk) {
    dm20_01_work_move01_jp__256[wk->routine_0]();
}

extern u8 dm20_01_pos_tbl_FubukiL[];
void dm20_01_work_move_01_00(PLW *wk);
void dm20_01_work_move_01_00(PLW *wk) {
    struct v3 { f32 x, y, z; };
    struct v4 { f32 x, y, z, w; };
    s8 fad[12] = { 3, 5, 4, 3, 4, 5, 3, 5, 3, 4, 5, 5 };
    s8 tm[12] = { 0, 8, 0x14, 8, 0x10, 0x2A, 0x12, 0x18, 0x24, 0, 0, 0 };
    s8 rot[12] = { 0, 5, 0xA, 0xF, 0x14, 4, 8, 0xC, 0x10, 2, 7, 0x12 };
    struct v3 spd = { -0.033333335f, -0.125f, -0.05f };
    s8 *a;
    u8 *e;
    s32 n;

    wk->routine_0 += 1;
    wk->acc_x = 0;
    n = M2C_FIELD(Sys, s16 *, 0xE);
    a = dm20_01_set_tbl[n] + wk->acc_y * 4;
    {
        s32 off = wk->acc_x * 8;
        s32 bs = dm20_01_tbl[n][a[1]];
        e = (u8 *)(bs + off);
    }
    wk->disp_flags = 0x403;
    *(struct v3 *)&wk->pos3d_x = *(struct v3 *)(dm20_01_pos_tbl_FubukiL + wk->unk_023 * 0xC);
    *(struct v3 *)&wk->unk_054 = spd;
    wk->vel_y = fad[wk->unk_023];
    *(struct v4 *)&wk->alpha = *(struct v4 *)(dm20_01_fad_tbl + wk->vel_y * 0x10);
    wk->rot_x = rot[wk->unk_023] * 18;
    wk->rot_y = 18.0f;
    wk->model_id = a[0];
    wk->model = model_work + 0x40;
    wk->timer2 = tm[wk->unk_023];
    wk->vel_x = 0xB4;
    wk->timer = *(s16 *)e;
    wk->disp_on = ((s8 *)e)[7];
}

void dm20_01_work_move_01_01(PLW *wk) {
    struct v3 { f32 x, y, z; };
    struct v4 { f32 x, y, z, w; };
    s8 *a;
    u8 *e;
    s32 n;
    f32 m;

    n = M2C_FIELD(Sys, s16 *, 0xE);
    a = dm20_01_set_tbl[n] + wk->acc_y * 4;
    {
        s32 off = wk->acc_x * 8;
        s32 bs = dm20_01_tbl[n][a[1]];
        e = (u8 *)(bs + off);
    }
    if (--wk->timer2 <= 0) {
        wk->timer2 = *(s16 *)&wk->vel_x;
        *(struct v3 *)&wk->pos3d_x = *(struct v3 *)(dm20_01_pos_tbl_FubukiL + wk->unk_023 * 0xC);
    }
    *(struct v4 *)&wk->alpha = *(struct v4 *)(dm20_01_fad_tbl + ((s8 *)e)[5] * 0x10);
    m = ((f32 *)(dm20_01_fad_tbl + 4))[wk->vel_y * 4];
    wk->color_r *= m;
    m = ((f32 *)(dm20_01_fad_tbl + 8))[wk->vel_y * 4];
    wk->color_g *= m;
    m = ((f32 *)(dm20_01_fad_tbl + 0xC))[wk->vel_y * 4];
    wk->color_b *= m;
    wk->pos3d_x = wk->pos3d_x + wk->unk_054;
    wk->pos3d_y = wk->pos3d_y + wk->unk_058;
    wk->pos3d_z = wk->pos3d_z + wk->unk_05C;
    wk->rot_x += wk->rot_y;
    if (wk->rot_x > 360.0f) {
        wk->rot_x -= 360.0f;
    }
}

void dm20_01_work_move_02();
void dm20_01_work_move_02(PLW *wk) {
    dm20_01_work_move02_jp__285[wk->routine_0]();
}

extern u8 dm20_01_pos_tbl_FubukiS[];
void dm20_01_work_move_02_00(PLW *wk);
void dm20_01_work_move_02_00(PLW *wk) {
    struct v3 { f32 x, y, z; };
    struct v4 { f32 x, y, z, w; };
    struct v3 spd = { -0.25f, -0.9375f, -0.375f };
    s8 *a;
    s8 *e;
    s32 n;
    s16 k;
    f32 m;

    wk->routine_0 += 1;
    wk->acc_x = 0;
    n = M2C_FIELD(Sys, s16 *, 0xE);
    a = dm20_01_set_tbl[n] + wk->acc_y * 4;
    {
        s32 off = wk->acc_x * 8;
        s32 bs = dm20_01_tbl[n][a[1]];
        e = (s8 *)(bs + off);
    }
    k = wk->unk_023 % 4;
    wk->disp_flags = 0x401;
    *(struct v3 *)&wk->pos3d_x = *(struct v3 *)(dm20_01_pos_tbl_FubukiS + k * 0xC);
    *(struct v3 *)&wk->unk_054 = spd;
    wk->unk_021 = a[0];
    *(struct v4 *)&wk->alpha = *(struct v4 *)(dm20_01_fad_tbl + e[5] * 0x10);
    wk->model_id = a[0];
    wk->model = model_work + 0x40;
    wk->vel_x = 0x258;
    wk->timer = *(s16 *)e;
    wk->disp_on = e[7];
    if (wk->unk_023 < 4) {
        wk->timer2 = *(s16 *)&wk->vel_x;
    } else {
        wk->timer2 = wk->vel_x / 2;
        wk->disp_on = 0;
    }
    wk->timer2 -= 0x118;
    m = 280.0f;
    wk->pos3d_x += wk->unk_054 * m;
    wk->pos3d_y = wk->pos3d_y + wk->unk_058 * m;
    wk->pos3d_z = wk->pos3d_z + wk->unk_05C * m;
    wk->unk_08F = wk->unk_023 * 6;
}

extern u8 dm20_01_pos_tbl_FubukiS[];

void dm20_01_work_move_02_01(PLW *wk) {
    struct v3 { f32 x, y, z; };
    struct v4 { f32 x, y, z, w; };
    s8 tbl[4] = { 0x0E, 0x0F, 0x02, 0x0F };
    s8 *a;
    u8 *e;
    s32 n;

    n = M2C_FIELD(Sys, s16 *, 0xE);
    a = dm20_01_set_tbl[n] + wk->acc_y * 4;
    {
        s32 off = wk->acc_x * 8;
        s32 bs = dm20_01_tbl[n][a[1]];
        e = (u8 *)(bs + off);
    }
    if (--wk->timer2 <= 0) {
        wk->timer2 = *(s16 *)&wk->vel_x;
        *(struct v3 *)&wk->pos3d_x = *(struct v3 *)(dm20_01_pos_tbl_FubukiS + (s8)(wk->unk_023 % 4) * 0xC);
        wk->disp_on = 1;
    }
    wk->pos3d_x = wk->pos3d_x + wk->unk_054;
    wk->pos3d_y = wk->pos3d_y + wk->unk_058;
    wk->pos3d_z = wk->pos3d_z + wk->unk_05C;
    *(struct v4 *)&wk->alpha = *(struct v4 *)(dm20_01_fad_tbl + (s8)e[5] * 0x10);
    (*(u8 *)&wk->unk_08F)++;
    wk->model_id = tbl[(*(u8 *)&wk->unk_08F / 8) % 4];
    wk->model = model_work + 0x40;
}

extern s8 dm20_01_plobj_posno[][4];
void dm20_01_work_move_03(PLW *wk);
void dm20_01_work_move_03(PLW *wk) {
    struct v3 { f32 x, y, z; };
    struct v4 { f32 x, y, z, w; };
    s8 *e;
    s32 n;
    s32 off;
    s8 *a;
    s32 bs;
    s8 k;

    off = wk->acc_x * 8;
    a = dm20_01_set_tbl[M2C_FIELD(Sys, s16 *, 0xE)] + wk->acc_y * 4;
    bs = dm20_01_tbl[M2C_FIELD(Sys, s16 *, 0xE)][a[1]];
    e = (s8 *)(bs + off);
    switch (wk->routine_0) {
    case 0:
        wk->routine_0++;
        wk->acc_x = 0;
        k = wk->unk_023;
        n = (s16)(player_work[Sys->unk_03B[0xD6]].unk_518[0x15] - 1);
        if (n < k) {
            wk->disp_on = 0;
            wk->routine_0++;
            break;
        }
        wk->disp_flags = 0x401;
        k = dm20_01_plobj_posno[n][wk->unk_023];
        *(struct v3 *)&wk->pos3d_x = *(struct v3 *)(dm20_01_pos_tbl + k * 0xC);
        wk->timer = *(s16 *)e;
        wk->model_id = wk->unk_022;
        wk->model = model_work + 0x40;
    case 1:
        *(struct v4 *)&wk->alpha = *(struct v4 *)(dm20_01_fad_tbl + e[5] * 0x10);
        wk->disp_on = e[7];
        break;
    }
}

void EndingNameSet(PLW *wk, s16 n);
extern s8 *D_003866FC[];
void dm20_01_work_move_04(PLW *wk);
void dm20_01_work_move_04(PLW *wk) {
    struct v3 { f32 x, y, z; };
    struct v4 { f32 x, y, z, w; };
    s8 *e;
    s32 n;
    s32 off;
    s8 *a;
    s32 bs;

    off = wk->acc_x * 8;
    a = dm20_01_set_tbl[M2C_FIELD(Sys, s16 *, 0xE)] + wk->acc_y * 4;
    bs = dm20_01_tbl[M2C_FIELD(Sys, s16 *, 0xE)][a[1]];
    e = (s8 *)(bs + off);
    n = (s16)(D_003866FC[player_work[Sys->unk_03B[0xD6]].unk_518[0x15]][M2C_FIELD(Sys, s16 *, 0xC) * 4 + 3] - 1);
    switch (wk->routine_0) {
    case 0:
        wk->routine_0++;
        wk->acc_x = 0;
        wk->owner = &player_work[Sys->unk_03B[0xD6]];
        wk->disp_flags = 0x4401;
        *(struct v3 *)&wk->pos3d_x = *(struct v3 *)(dm20_01_pos_tbl + (e[2] + wk->unk_023) * 0xC);
        wk->timer = *(s16 *)e;
        wk->model_id = wk->unk_022;
        wk->model = model_work + 0x40;
    case 1:
        *(struct v4 *)&wk->alpha = *(struct v4 *)(dm20_01_fad_tbl + e[5] * 0x10);
        wk->disp_on = e[7];
        if (wk->disp_on == 0) {
            break;
        }
        wk->routine_0++;
    case 2:
        if ((s16)n < 0) {
            wk->routine_0++;
        } else {
            EndingNameSet(wk, n);
        }
        break;
    }
}

void dm20_01_work_move_05(PLW *wk) {
    struct v3 { f32 x, y, z; };
    s8 *e;
    s32 off;
    s8 *a;
    s32 bs;

    off = wk->acc_x * 8;
    a = dm20_01_set_tbl[M2C_FIELD(Sys, s16 *, 0xE)] + wk->acc_y * 4;
    bs = dm20_01_tbl[M2C_FIELD(Sys, s16 *, 0xE)][a[1]];
    e = (s8 *)(bs + off);
    switch (wk->routine_0) {
    case 0:
        wk->routine_0++;
        wk->acc_x = 0;
        wk->disp_flags = 1;
        *(struct v3 *)&wk->pos3d_x = *(struct v3 *)(dm20_01_pos_tbl + e[2] * 0xC);
        wk->timer = *(s16 *)e;
        wk->timer2 = 0;
        wk->model_id = wk->unk_022;
        wk->model = model_work + 0x40;
    case 1:
        wk->disp_on = e[7];
        if (wk->disp_on != 0) {
            wk->timer2++;
            wk->pos3d_y = ((wk->timer2 / 2) % 2) * 2;
        }
        break;
    }
}

void dm20_01_work_move_06(PLW *wk);
void dm20_01_work_move_06(PLW *wk) {
    struct v3 { f32 x, y, z; };
    struct v4 { f32 x, y, z, w; };
    s8 *e;
    s32 off;
    s8 *a;
    s32 bs;

    off = wk->acc_x * 8;
    a = dm20_01_set_tbl[M2C_FIELD(Sys, s16 *, 0xE)] + wk->acc_y * 4;
    bs = dm20_01_tbl[M2C_FIELD(Sys, s16 *, 0xE)][a[1]];
    e = (s8 *)(bs + off);
    switch (wk->routine_0) {
    case 0:
        wk->routine_0++;
        wk->acc_x = 0;
        wk->disp_flags = 0x401;
        *(struct v3 *)&wk->pos3d_x = *(struct v3 *)(dm20_01_pos_tbl + e[2] * 0xC);
        *(struct v4 *)&wk->alpha = *(struct v4 *)(dm20_01_fad_tbl + e[5] * 0x10);
        wk->timer = *(s16 *)e;
        wk->timer2 = 0;
        wk->model_id = wk->unk_022;
        wk->model = model_work + 0x40;
    case 1:
        wk->disp_on = e[7];
        if (wk->disp_on != 0) {
            return;
        }
        break;
    }
}

static void dm20_01_work_die(PLW *wk) {
    Push_work();
}

static DM20Vec dm20_01_calc_point3(DM20Vec *a, DM20Vec *b, s32 count, s32 index) {
    DM20Vec result;
    f32 divisor = count;
    f32 multiplier = index;
    result.x = a->x + multiplier * ((b->x - a->x) / divisor);
    result.y = a->y + multiplier * ((b->y - a->y) / divisor);
    result.z = a->z + multiplier * ((b->z - a->z) / divisor);
    return result;
}

static f32 dm20_01_calc_point(s32 a, s32 b, f32 x, f32 y) {
    return x + ((f32) b * ((y - x) / (f32) a));
}
