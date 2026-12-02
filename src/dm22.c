#include "common.h"
#include "plw.h"
static void dm22_work_mov(PLW *wk); /* D16: a0 accesses fit PLW */
PLW *Pull_work(s32 parent, s32 kind, s32 mode); /* D16: object work (handler at PLW.move 0x10); pull.c returns it as void * */
/* D16: data tables typed from asm load widths (try/scratch/d16/census2.py) and row strides; sizes from symbol_addrs */
extern f32 dm22_campos_tbl[4][3];
extern f32 dm22_camtar_tbl[4][3];
extern f32 dm22_fad_tbl[2][4];
#include "m2c.h"
static void dm22_cam_init(void);
static void dm22_work_flash(void *arg0);
s32 Push_work();
void dm22_work_mov01();

void draw_dm23();
s32 CheckDemoCut(M2C_UNK);
extern void (*dm22_main_jmp__38[])();
s32 Dm22_set();
s32 Dm22_set(void) {
    dm22_main_jmp__38[Sys->unk_000[7]]();
    if (Sys->unk_000[7] == 0) {
        return 1;
    }
    if (CheckDemoCut(1) != 0) {
        Sys->unk_000[7] = 3;
    }
    if (M2C_FIELD(Sys, s8 *, 0x177) == 0) {
        Work_move(6);
        Work_move(3);
        Work_move(4);
    }
    GameTransSet((s32 *) draw_dm23);
    return 0;
}

static void dm22_mes_init();
void dm22_init(PLW *wk);
void dm22_init(PLW *wk) {
    if (M2C_FIELD(Sys, s8 *, 0x177) != 0) {
        Sys->unk_000[7] = 0;
        if (Sys->unk_03B[0xE4] < 2) {
            M2C_FIELD(Sys, s8 *, 0x177) = 0;
        }
    } else {
        Sys->unk_000[7] += 1;
        M2C_FIELD(Sys, s16 *, 0xC) = 0;
        M2C_FIELD(Sys, s16 *, 0xE) = 0;
        M2C_FIELD(Sys, s16 *, 0x10) = 0;
        M2C_FIELD(Sys, s16 *, 0x12) = 0;
        M2C_FIELD(Sys, s16 *, 0x14) = 0;
        M2C_FIELD(Sys, s16 *, 0xA) = 0;
        M2C_FIELD(Sys, s16 *, 0x12) = (s16) Sys->unk_03B[0xE4];
        Sys->unk_000[0x2E] = 1;
        Sys->unk_03B[0xD7] = 1;
        Palette_Init();
        Texture_Init();
        Work_init_all();
        LoadReqKill();
        camera_init(0);
        dm22_cam_init();
        ending_sl_vo_work_init();
        bg_set(0);
        fog_init(0);
        light_set(0);
        load(0x19);
        dm22_mes_init();
        load_demo_message();
        sdDemoVoiceLoadN(0);
    }
}

M2C_UNK CpSnd_sl_vo_Req(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK dm22_work_set(s32);
static s32 st08_01_set(void);
void dm22_wait();
void dm22_wait(void) {
    if (LoadBusyCheck() == 0) {
        Sys->unk_000[7] += 1;
        dm22_work_set(M2C_FIELD(Sys, s16 *, 0x12));
        st08_01_set();
        screen_fade_set(-1, 0x14, 0);
        sdStreamStopN();
        CpSnd_stream_play(0x1F);
        M2C_FIELD(Sys, s16 *, 0xA) = 1;
        CpSnd_sl_vo_Req(2, 8, 0);
        CpSnd_sl_vo_Req(8, 8, 0);
    }
}

static void dm22_cam_move(void);
static void dm22_mes_move(void);
M2C_UNK ending_sl_vo_move();
extern struct { s16 a; s8 pos; s8 tar; s8 c; s8 pad; s8 d; s8 pad2; } dm22_cam_tbl[];

void dm22_move(void) {
    s16 temp;

    temp = M2C_FIELD(Sys, s16 *, 0x14) - 1;
    M2C_FIELD(Sys, s16 *, 0x14) = temp;
    if (temp <= 0) {
        s8 snd;
        M2C_FIELD(Sys, s16 *, 0x10) = (s16) (M2C_FIELD(Sys, s16 *, 0x10) + 1);
        M2C_FIELD(Sys, s16 *, 0x14) = dm22_cam_tbl[M2C_FIELD(Sys, s16 *, 0x10)].a;
        if (dm22_cam_tbl[M2C_FIELD(Sys, s16 *, 0x10)].d != 0) {
            screen_fade_set(-0x10000, 0x14, 1);
            if (M2C_FIELD(Sys, s16 *, 0x12) > 1) {
                ending_sl_vo_init(0, 2, 0x14);
            }
            ending_sl_vo_init(0, 8, 0x14);
        }
        snd = dm22_cam_tbl[M2C_FIELD(Sys, s16 *, 0x10)].c;
        if (snd >= 0) {
            CpSnd_sl_vo_Req(snd & 0xFF, 8, 0);
        }
        if (M2C_FIELD(Sys, s16 *, 0x14) == -1) {
            ((s8 *)Sys)[7] += 1;
            return;
        }
    }
    ending_sl_vo_move();
    dm22_cam_move();
    dm22_mes_move();
}

void dm22_exit();
void dm22_exit(PLW *wk) {
    if (screen_fade_ck() == 0) {
        if (M2C_FIELD(Sys, s16 *, 0x12) < 2) {
            M2C_FIELD(Sys, s8 *, 0x177) = 0;
            if (M2C_FIELD(Sys, s16 *, 0xA) != 0) {
                M2C_FIELD(Sys, s8 *, 0x181) = 1;
                goto block_7;
            }
        } else if ((M2C_FIELD(Sys, s8 *, 0x177) != 0) && (M2C_FIELD(Sys, s16 *, 0xA) != 0)) {
            M2C_FIELD(Sys, s8 *, 0x181) = 1;
block_7:;
        }
        Sys->unk_000[7] = 0;
        M2C_FIELD(Sys, s16 *, 0xC) = 0;
        M2C_FIELD(Sys, s16 *, 0xE) = 0;
        M2C_FIELD(Sys, s16 *, 0x10) = 0;
        M2C_FIELD(Sys, s16 *, 0x12) = 0;
        M2C_FIELD(Sys, s16 *, 0x14) = 0;
        M2C_FIELD(Sys, s16 *, 0xA) = 0;
        CpSnd_sl_vo_Req(3, 8, 0);
        CpSnd_sl_vo_Req(9, 8, 0);
        Work_chain_init(5);
        Work_chain_init(3);
    }
}

static void dm22_cam_init(void) {
    typedef struct { f32 x, y, z; } V;
    extern struct { V pos; V tar; f32 pad[10]; } cam_w[];
    s32 idx;
    s32 p;
    s32 t;

    M2C_FIELD(Sys, s16 *, 0x10) = 0;
    idx = M2C_FIELD(Sys, s16 *, 0x10);
    p = dm22_cam_tbl[idx].pos;
    cam_w[0].pos = *(V *)dm22_campos_tbl[p];
    t = dm22_cam_tbl[idx].tar;
    cam_w[0].tar = *(V *)dm22_camtar_tbl[t];
    cam_w[1].pos = ((V *)&dm22_campos_tbl[1])[p];
    cam_w[1].tar = ((V *)&dm22_camtar_tbl[1])[t];
    M2C_FIELD(Sys, s16 *, 0x14) = dm22_cam_tbl[idx].a;
}

typedef struct { f32 x, y, z; } DM22Vec;
static DM22Vec dm22_calc_point3(DM22Vec *a, DM22Vec *b, s32 arg3, s32 arg4);
extern struct { DM22Vec pos; DM22Vec tar; f32 pad[10]; } cam_w[];
static void dm22_cam_move(void) {
    struct dm22_cent { s16 t; s8 pos; s8 tar; s8 b4; s8 flag; s8 b6; s8 b7; };
    struct dm22_cent *prev;
    s32 n;
    struct dm22_cent *cur;
    s32 t;
    s16 idx;
    s32 pp;
    s32 cp;

    idx = M2C_FIELD(Sys, s16 *, 0x10);
    cur = &((struct dm22_cent *)dm22_cam_tbl)[idx];
    if (cur->flag != 0) {
        cam_w[0].pos = *(DM22Vec *)dm22_campos_tbl[cur->pos];
        cam_w[0].tar = *(DM22Vec *)dm22_camtar_tbl[cur->tar];
        cam_w[1].pos = ((DM22Vec *)&dm22_campos_tbl[1])[cur->pos];
        cam_w[1].tar = ((DM22Vec *)&dm22_camtar_tbl[1])[cur->tar];
        return;
    }
    prev = &((struct dm22_cent *)dm22_cam_tbl)[idx - 1];
    t = cur->t;
    n = t - M2C_FIELD(Sys, s16 *, 0x14);
    pp = prev->pos;
    cp = cur->pos;
    if (pp != cp) {
        cam_w[0].pos = dm22_calc_point3((DM22Vec *)dm22_campos_tbl[pp], (DM22Vec *)dm22_campos_tbl[cp], t, n);
        cam_w[1].pos = dm22_calc_point3((DM22Vec *)dm22_campos_tbl[pp + 1], (DM22Vec *)dm22_campos_tbl[cp + 1], t, n);
    }
    pp = prev->tar;
    cp = cur->tar;
    if (pp != cp) {
        cam_w[0].tar = dm22_calc_point3((DM22Vec *)dm22_camtar_tbl[pp], (DM22Vec *)dm22_camtar_tbl[cp], t, n);
        cam_w[1].tar = dm22_calc_point3((DM22Vec *)dm22_camtar_tbl[pp + 1], (DM22Vec *)dm22_camtar_tbl[cp + 1], t, n);
    }
}

extern u8 dm22_mes_tbl[];
static void dm22_mes_init();
static void dm22_mes_init(PLW *wk) {
    M2C_FIELD(Sys, s16 *, 0xE) = 0;
    M2C_FIELD(Sys, s16 *, 0xC) = (s16) *(s32 *)((((s32 *)dm22_mes_tbl)[M2C_FIELD(Sys, s16 *, 0x12)]) + (M2C_FIELD(Sys, s16 *, 0xE) * 4));
    nfInit(0);
}

M2C_UNK dm_mes_put00(s64, s64, s64);
static void dm22_mes_move(void) {
    struct dm22_entry { s16 delay; u8 code; s8 flag; };
    s32 off;
    struct dm22_entry *e;
    s16 *p = &M2C_FIELD(Sys, s16 *, 0xC);

    if (*p < 0) return;
    if ((s16)(--*p) == 0) {
        M2C_FIELD(Sys, s16 *, 0xE) += 1;
        M2C_FIELD(Sys, s16 *, 0xC) = ((struct dm22_entry **)dm22_mes_tbl)[M2C_FIELD(Sys, s16 *, 0x12)][M2C_FIELD(Sys, s16 *, 0xE)].delay;
        if (M2C_FIELD(Sys, s16 *, 0xC) < 0) return;
    }
    off = M2C_FIELD(Sys, s16 *, 0xE) * 4;
    e = (struct dm22_entry *)(off + (s32)((struct dm22_entry **)dm22_mes_tbl)[M2C_FIELD(Sys, s16 *, 0x12)]);
    if (e->flag >= 0) {
        dm_mes_put00((s16)e->code, (s16)(e->flag & 0xF), 3);
    }
}

typedef struct { u8 b[2]; } dm22_u8x2;
extern dm22_u8x2 anon_155_003F0180;

extern u8 dm22_set_tbl[];
static void dm22_work_ini(PLW *wk);
static void dm22_work_move();
M2C_UNK dm22_work_set(s32 arg0) {
    s32 i;
    s32 mask;
    dm22_u8x2 tbl;
    s8 *p;
    PLW *wk;

    mask = 1 << arg0;
    tbl = anon_155_003F0180;
    i = 0;
    p = (s8 *)dm22_set_tbl;
    for (;;) {
        if (p[0] < 0) {
            break;
        }
        if (mask & p[2]) {
            if ((wk = Pull_work(0, tbl.b[p[3]], 0)) != 0) {
                wk->move = dm22_work_move;
                wk->unk_023 = i;
                wk->unk_020 = arg0;
                dm22_work_ini(wk);
            } else {
                break;
            }
        }
        p += 4;
        i++;
    }
}


struct batch_vec3 { f32 x, y, z; };
extern u8 model_work[];
extern f32 dm22_pos_tbl[8][3];
extern f32 dm22_scl_tbl[2][3];
extern u8 dm22_set_tbl[];
extern s32 dm22_tbl[10];
static void dm22_work_ini(PLW *wk);
static void dm22_work_ini(PLW *wk) {
    void *temp_a3;
    void *temp_t0;
    void *temp_t3;
    void *temp_v1;

    wk->vel_x = 0;
    temp_v1 = (u8 *)dm22_set_tbl + (wk->unk_023 * 4);
    temp_t3 = (void *) ((((s32 *)dm22_tbl)[M2C_FIELD(temp_v1, s8 *, 1)]) + (wk->vel_x * 8));
    temp_t0 = (u8 *)dm22_pos_tbl + (M2C_FIELD(temp_t3, s8 *, 2) * 0xC);
    *(struct batch_vec3 *)((u8 *)wk + 0x30) = *(struct batch_vec3 *)temp_t0;
    temp_a3 = (u8 *)dm22_scl_tbl + (M2C_FIELD(temp_t3, s8 *, 3) * 0xC);
    *(struct batch_vec3 *)((u8 *)wk + 0x48) = *(struct batch_vec3 *)temp_a3;
    wk->acc_y = (s32) M2C_FIELD(temp_v1, s8 *, 0);
    wk->disp_flags = 0x31;
    wk->model_id = (s16) M2C_FIELD(temp_v1, s8 *, 0);
    wk->model = model_work + 0x40;
    wk->timer = M2C_FIELD(temp_t3, s16 *, 0);
    wk->disp_on = M2C_FIELD(temp_t3, s8 *, 7);
}

extern void (*dm22_work_move_jp__179[2])();
static void dm22_work_move();
static void dm22_work_move(PLW *wk) {
    dm22_work_move_jp__179[wk->routine_0]();
}

extern u8 dm22_set_tbl[];
extern s32 dm22_tbl[10];
void dm22_work_mov00(PLW *wk);
void dm22_work_mov00(PLW *wk) {
    s16 temp_v1;
    void *temp_a0;
    u8 *temp_s0;

    if (Sys->unk_000[7] == 0) {
        wk->disp_on = 0;
        wk->routine_0 += 1;
        return;
    }
    temp_s0 = dm22_set_tbl + (wk->unk_023 * 4);
    temp_v1 = wk->timer - 1;
    wk->timer = temp_v1;
    if ((s16) temp_v1 <= 0) {
        wk->vel_x += 1;
        temp_a0 = (void *) ((((s32 *)dm22_tbl)[M2C_FIELD(temp_s0, s8 *, 1)]) + (wk->vel_x * 8));
        wk->timer = M2C_FIELD(temp_a0, s16 *, 0);
        wk->disp_on = M2C_FIELD(temp_a0, s8 *, 7);
        if (wk->timer < 0) {
            wk->disp_on = 0;
            wk->routine_0 += 1;
            return;
        }
    }
    dm22_work_mov(wk);
    if (M2C_FIELD(temp_s0, s8 *, 0) == 0xE) {
        dm22_work_flash(wk);
    }
}

void dm22_work_mov01(PLW *wk) {
    Push_work();
}

static f32 dm22_calc_point(f32 arg0, f32 arg1, s32 arg2, s32 arg3);
static f32 dm22_calc_point(f32 arg0, f32 arg1, s32 arg2, s32 arg3);
static void dm22_work_mov(PLW *wk) {
    struct dm22_ent { s16 t; s8 pos; s8 scl; s8 b4; s8 fad; s8 flag; s8 b7; };
    struct dm22_v3 { f32 x, y, z; };
    struct dm22_v4 { f32 a, b, c, d; };
    struct dm22_ent *base;
    struct dm22_ent *prev;
    s32 n;
    struct dm22_ent *cur;
    s32 t;

    base = (struct dm22_ent *)dm22_tbl[M2C_FIELD((u8 *)dm22_set_tbl + wk->unk_023 * 4, s8 *, 1)];
    cur = &base[wk->vel_x];
    if (cur->flag != 0) {
        *(struct dm22_v3 *)&wk->pos3d_x = *(struct dm22_v3 *)dm22_pos_tbl[cur->pos];
        *(struct dm22_v3 *)&wk->scale_x = *(struct dm22_v3 *)dm22_scl_tbl[cur->scl];
        *(struct dm22_v4 *)&wk->alpha = *(struct dm22_v4 *)dm22_fad_tbl[cur->fad];
        return;
    }
    t = cur->t;
    prev = &base[wk->vel_x - 1];
    n = t - wk->timer;
    if (prev->pos != cur->pos) {
        *(DM22Vec *)&wk->pos3d_x = dm22_calc_point3((DM22Vec *)dm22_pos_tbl[prev->pos], (DM22Vec *)dm22_pos_tbl[cur->pos], t, n);
    }
    if (prev->scl != cur->scl) {
        *(DM22Vec *)&wk->scale_x = dm22_calc_point3((DM22Vec *)dm22_scl_tbl[prev->scl], (DM22Vec *)dm22_scl_tbl[cur->scl], t, n);
    }
    if (prev->fad != cur->fad) {
        wk->alpha = dm22_calc_point(dm22_fad_tbl[prev->fad][0], dm22_fad_tbl[cur->fad][0], t, n);
    }
}

typedef struct {
    u8 pad0[5];
    s8 f5;
    u8 pad6[0x18];
    s16 f1e;
    u8 pad20[8];
    s32 f28;
    u8 pad2c[0x58];
    f32 f84;
} Dm22FlashWork;
static void dm22_work_flash(void *arg0) {
    Dm22FlashWork *w = (Dm22FlashWork *)arg0;
    s32 half;

    if (w->f5 == 0) {
        w->f5 = w->f5 + 1;
        w->f28 |= 8;
    }

    w->f1e = (s16)((w->f1e + 1) % 256);
    half = w->f1e / 2;
    w->f84 = 8.0f * (f32)(s8)(half % 2);
}

static DM22Vec dm22_calc_point3(DM22Vec *a, DM22Vec *b, s32 arg3, s32 arg4) {
    DM22Vec pos;

    pos.x = dm22_calc_point(a->x, b->x, arg3, arg4);
    pos.y = dm22_calc_point(a->y, b->y, arg3, arg4);
    pos.z = dm22_calc_point(a->z, b->z, arg3, arg4);
    return pos;
}

static f32 dm22_calc_point(f32 arg0, f32 arg1, s32 arg2, s32 arg3) {
    return arg0 + ((f32) arg3 * ((arg1 - arg0) / (f32) arg2));
}

static void st08_01_move(void *arg0);
typedef struct { f32 x, y, z; } st08_V3f;
extern u8 st08_pos_tbl[];
static s32 st08_01_set(void) {
    void *temp_v0;
    s32 var_s0;
    st08_V3f *var_s1;

    var_s1 = (st08_V3f *)st08_pos_tbl;
    var_s0 = 0;
    do {
        temp_v0 = Pull_work(0, 4, 1);
        if (temp_v0 == 0) {
            break;
        }
        M2C_FIELD(temp_v0, void (**)(void *), 0x10) = st08_01_move;
        *(u8 *)((u8 *)temp_v0 + 0x23) = (u8)((var_s0 % 5) + 9);
        *(s16 *)((u8 *)temp_v0 + 0x88) = (s16)*(u8 *)((u8 *)temp_v0 + 0x23);
        M2C_FIELD(temp_v0, u8 **, 0x2C) = (u8 *)(model_work + 0x40);
        *(s8 *)((u8 *)temp_v0 + 0x21) = (s8)var_s0;
        *(s16 *)((u8 *)temp_v0 + 0x1C) = 0;
        *(st08_V3f *)((u8 *)temp_v0 + 0x54) = *var_s1;
        *(st08_V3f *)((u8 *)temp_v0 + 0x30) = *(st08_V3f *)((u8 *)temp_v0 + 0x54);
        var_s1++;
        *(s32 *)((u8 *)temp_v0 + 0x28) = 1;
        *(s8 *)((u8 *)temp_v0 + 0x2) = 1;
        var_s0 += 1;
    } while (var_s0 < 0xF);
    return (s32)temp_v0;
}

extern u8 model_work[];
s32 fptodp(f32);
static void st08_01_move(void *arg0);
static void st08_01_move(void *arg0) {
    struct { s8 p[0x1c]; s16 v; } *fa_arg0_1C;
    struct { s8 p[0x30]; f32 v; } *fa_arg0_30;
    struct { s8 p[0x34]; f32 v; } *fa_arg0_34;
    struct { s8 p[0x88]; s16 v; } *fa_arg0_88;
    s16 temp_v1;

    fa_arg0_88 = (void *)arg0;
    fa_arg0_34 = (void *)arg0;
    fa_arg0_30 = (void *)arg0;
    fa_arg0_1C = (void *)arg0;
    if (_dpfle(fptodp(fa_arg0_34->v), -40.0) != 0) {
        fa_arg0_30->v = (f32) M2C_FIELD(arg0, f32 *, 0x54);
        fa_arg0_34->v = 40.0f;
    }
    fa_arg0_30->v = (f32) (0.1f + fa_arg0_30->v);
    fa_arg0_34->v = (f32) (fa_arg0_34->v - 2.0f);
    fa_arg0_88->v = (s16) (((s32) (M2C_FIELD(arg0, s8 *, 0x23) + fa_arg0_1C->v) % 5) + 9);
    M2C_FIELD(arg0, u8 **, 0x2C) = (u8 *) (model_work + 0x40);
    temp_v1 = fa_arg0_1C->v + 1;
    fa_arg0_1C->v = temp_v1;
    if ((s16) temp_v1 >= 5) {
        fa_arg0_1C->v = 0;
    }
}
