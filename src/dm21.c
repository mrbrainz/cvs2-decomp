#include "common.h"
#include "plw.h"
PLW *Pull_work(PLW *parent, s32 kind, s32 mode); /* D16: object work (handler at PLW.move 0x10); pull.c returns it as void * */
#include "m2c.h"
static void dm21_cam_init();
static void dm21_cam_move(void);
static void dm21_mes_move(void);
typedef struct { f32 x, y, z; } DM20Vec;
static DM20Vec dm21_calc_point3(DM20Vec *a, DM20Vec *b, s32 count, s32 index);
extern struct { s16 timer; s8 pad[4]; s8 fade; s8 voice; } dm21_cam_tbl[];
s32 Push_work();
void dm21_work_mov01();

void draw_dm23();
extern void (*dm21_main_jmp__38[])();
s32 Dm21_set();
s32 Dm21_set(void) {
    dm21_main_jmp__38[Sys->unk_000[7]]();
    if (Sys->unk_000[7] == 0) {
        return 1;
    }
    Work_move(3);
    Work_move(6);
    GameTransSet((s32 *) draw_dm23);
    return 0;
}

static void dm21_mes_init();
void dm21_init(PLW *wk);
void dm21_init(PLW *wk) {
    s16 temp_a0;

    if (LoadBusyCheck() == 0) {
        Sys->unk_000[7] += 1;
        M2C_FIELD(Sys, s16 *, 0xC) = 0;
        M2C_FIELD(Sys, s16 *, 0xE) = 0;
        M2C_FIELD(Sys, s16 *, 0x10) = 0;
        M2C_FIELD(Sys, s16 *, 0x12) = 0;
        M2C_FIELD(Sys, s16 *, 0x14) = 0;
        temp_a0 = (Rnd() & 1) + 1;
        M2C_FIELD(Sys, s16 *, 0x10) = temp_a0;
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
        ending_sl_vo_work_init();
        dm21_cam_init();
        dm21_mes_init();
        load(0x18);
        load_demo_message();
    }
}

static void dm21_work_set(void);
M2C_UNK ending_sl_vo_init(M2C_UNK, M2C_UNK, M2C_UNK);

void dm21_wait();
void dm21_wait(void) {
    s8 temp_v0;

    if (LoadBusyCheck() == 0) {
        Sys->unk_000[7] += 1;
        dm21_work_set();
        screen_fade_set(-1, 0x14, 0);
        temp_v0 = dm21_cam_tbl[M2C_FIELD(Sys, s16 *, 0x12)].voice;
        if (temp_v0 >= 0) {
            CpSnd_sl_vo_Req(temp_v0 & 0xFF, 8, 0);
        }
        sdStreamFadeOutN(0x1E0);
        ending_sl_vo_init(0, 0, 0x1E0);
    }
}

M2C_UNK ending_sl_vo_move();
void dm21_move(PLW *wk);
void dm21_move(PLW *wk) {
    s32 uninit_a0;
    SYS *var_a0;
    s16 temp_v1;
    s8 temp_v1_2;

    var_a0 = Sys;
    temp_v1 = M2C_FIELD(var_a0, s16 *, 0x14) - 1;
    M2C_FIELD(var_a0, s16 *, 0x14) = temp_v1;
    if ((s16) temp_v1 <= 0) {
        M2C_FIELD(Sys, s16 *, 0x12) = (s16) (M2C_FIELD(Sys, s16 *, 0x12) + 1);
        M2C_FIELD(Sys, s16 *, 0x14) = (s16) dm21_cam_tbl[M2C_FIELD(Sys, s16 *, 0x12)].timer;
        if (dm21_cam_tbl[M2C_FIELD(Sys, s16 *, 0x12)].fade != 0) {
            screen_fade_set(-1, 0x14, 1);
            ending_sl_vo_init(0, 2, 0x14);
        }
        temp_v1_2 = dm21_cam_tbl[M2C_FIELD(Sys, s16 *, 0x12)].voice;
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
    dm21_cam_move();
    dm21_mes_move();
}

M2C_UNK CpSnd_sl_vo_Req(M2C_UNK, M2C_UNK, M2C_UNK);
void dm21_exit();
void dm21_exit(PLW *wk) {
    if (screen_fade_ck() == 0) {
        Sys->unk_000[7] = 0;
        M2C_FIELD(Sys, s16 *, 0xC) = 0;
        M2C_FIELD(Sys, s16 *, 0xE) = 0;
        M2C_FIELD(Sys, s16 *, 0x10) = 0;
        M2C_FIELD(Sys, s16 *, 0x12) = 0;
        M2C_FIELD(Sys, s16 *, 0x14) = 0;
        CpSnd_sl_vo_Req(3, 8, 0);
        Work_chain_init(6);
        Work_chain_init(3);
    }
}

static void dm21_cam_init() {
    extern DM20Vec dm21_campos_tbl[];
    extern DM20Vec dm21_camtar_tbl[];
    extern f32 cam_w[];
    s32 tar;
    s32 pos;
    SYS *s;
    s16 i;
    s = (SYS *)Sys;
    i = M2C_FIELD(s, s16 *, 0x12);
    tar = dm21_cam_tbl[i].pad[1];
    pos = dm21_cam_tbl[i].pad[0];
    *(DM20Vec *)&cam_w[0] = dm21_campos_tbl[pos];
    *(DM20Vec *)&cam_w[3] = dm21_camtar_tbl[tar];
    M2C_FIELD(s, s16 *, 0x14) = dm21_cam_tbl[i].timer;
}

extern void (*dm21_work_move_jp__156[2])();
extern DM20Vec dm21_campos_tbl[];
extern DM20Vec dm21_camtar_tbl[];
extern DM20Vec cam_w[];
static void dm21_cam_move(void) {
    struct { s16 timer; s8 pad[4]; s8 fade; s8 voice; } *prev;
    struct { s16 timer; s8 pad[4]; s8 fade; s8 voice; } *cur;
    s16 i = M2C_FIELD(Sys, s16 *, 0x12);
    s32 index;
    s32 count;

    cur = (void *)&dm21_cam_tbl[i];
    count = cur->timer;
    index = count - M2C_FIELD(Sys, s16 *, 0x14);
    if (cur->pad[3] != 0) {
        cam_w[0] = dm21_campos_tbl[cur->pad[0]];
        cam_w[1] = dm21_camtar_tbl[cur->pad[1]];
        return;
    }
    prev = (void *)&dm21_cam_tbl[i - 1];
    if (prev->pad[0] != cur->pad[0]) {
        cam_w[0] = dm21_calc_point3(&dm21_campos_tbl[prev->pad[0]], &dm21_campos_tbl[cur->pad[0]], count, index);
    }
    if (prev->pad[1] != cur->pad[1]) {
        cam_w[1] = dm21_calc_point3(&dm21_camtar_tbl[prev->pad[1]], &dm21_camtar_tbl[cur->pad[1]], count, index);
    }
}

extern struct dm21_entry { s16 delay; u8 code; s8 flag; } dm21_mes_tbl[];
static void dm21_mes_init();
static void dm21_mes_init(PLW *wk) {
    M2C_FIELD(Sys, s16 *, 0xE) = 0;
    M2C_FIELD(Sys, s16 *, 0xC) = (s16) (((s32 *)dm21_mes_tbl)[M2C_FIELD(Sys, s16 *, 0xE)]);
    nfInit(0);
}

M2C_UNK dm_mes_put00(s64, M2C_UNK, M2C_UNK);
static void dm21_mes_move(void) {
    s16 temp_v1;
    s32 temp_a0;

    if ((M2C_FIELD(Sys, s16 *, 0xC) >= 0) &&
        ((temp_v1 = *(volatile s16 *)((u8 *)Sys + 0xC) - 1,
          M2C_FIELD(Sys, s16 *, 0xC) = temp_v1,
          ((s16) temp_v1 != 0)) ||
         (M2C_FIELD(Sys, s16 *, 0xE) = (s16) (M2C_FIELD(Sys, s16 *, 0xE) + 1),
          M2C_FIELD(Sys, s16 *, 0xC) = dm21_mes_tbl[M2C_FIELD(Sys, s16 *, 0xE)].delay,
          (M2C_FIELD(Sys, s16 *, 0xC) >= 0)))) {
        temp_a0 = M2C_FIELD(Sys, s16 *, 0xE) * 4;
        if (dm21_mes_tbl[M2C_FIELD(Sys, s16 *, 0xE)].flag >= 0) {
            dm_mes_put00((s16) dm21_mes_tbl[M2C_FIELD(Sys, s16 *, 0xE)].code, 1, 0);
        }
    }
}

static void dm21_work_ini(PLW *wk);
static void dm21_work_move();
extern u8 dm21_set_tbl[];
static void dm21_work_set(void) {
    s32 i;
    s8 *p;
    s8 t;
    PLW *wk;

    p = (s8 *)dm21_set_tbl;
    i = 0;
    while (1) {
        t = p[0];
        if (t < 0) {
            break;
        }
        if (M2C_FIELD(Sys, s16 *, 0x10) & p[2]) {
            if (t == 0) {
                if ((wk = (PLW *)Pull_work(0, 6, 1)) == 0) {
                    return;
                }
            } else {
                if ((wk = (PLW *)Pull_work(0, 3, 1)) == 0) {
                    break;
                }
            }
            wk->move = dm21_work_move;
            wk->unk_023 = i;
            wk->disp_on = 0;
            dm21_work_ini(wk);
        }
        p += 4;
        i++;
    }
}

extern u8 model_work[];
extern u8 dm21_pos_tbl[];
extern u8 dm21_set_tbl[];
extern u8 dm21_tbl[];
static void dm21_work_ini(PLW *wk) {
    void *temp_a2;
    void *temp_t1;
    void *temp_t2;

    wk->vel_x = 0;
    temp_t2 = (u8 *)dm21_set_tbl + (wk->unk_023 * 4);
    temp_t1 = (void *) ((((s32 *)dm21_tbl)[M2C_FIELD(temp_t2, s8 *, 1)]) + (wk->vel_x * 8));
    temp_a2 = (u8 *)dm21_pos_tbl + (M2C_FIELD(temp_t1, s8 *, 2) * 0xC);
    { struct vec3 { f32 x, y, z; }; *(struct vec3 *)((char *)wk + 0x30) = *(struct vec3 *)((char *)temp_a2 + 0); }
    wk->disp_flags = 1;
    wk->acc_y = (s32) M2C_FIELD(temp_t2, s8 *, 0);
    wk->model_id = (s16) wk->acc_y;
    wk->model = model_work + 0x40;
    wk->timer = M2C_FIELD(temp_t1, s16 *, 0);
    wk->disp_on = M2C_FIELD(temp_t1, s8 *, 7);
}

static void dm21_work_move(PLW *wk) {
    dm21_work_move_jp__156[wk->routine_0]();
}

extern u8 dm21_set_tbl[];
extern u8 dm21_tbl[];
void dm21_work_mov00(PLW *wk);
void dm21_work_mov00(PLW *wk) {
    u8 *temp_a3;
    s16 t;

    if (Sys->unk_000[7] == 0) {
        wk->disp_on = 0;
        wk->routine_0 += 1;
        return;
    }
    temp_a3 = dm21_set_tbl + (wk->unk_023 * 4);
    t = wk->timer - 1;
    wk->timer = t;
    if (t <= 0) {
        wk->vel_x += 1;
        wk->timer = *(s16 *)(((s32 *)dm21_tbl)[M2C_FIELD(temp_a3, s8 *, 1)] + (wk->vel_x * 8));
        if (wk->timer < 0) {
            wk->disp_on = 0;
            wk->routine_0 += 1;
            return;
        }
    }
    wk->disp_on = M2C_FIELD(((((s32 *)dm21_tbl)[M2C_FIELD(temp_a3, s8 *, 1)]) + (wk->vel_x * 8)), s8 *, 7);
}

void dm21_work_mov01(PLW *wk) {
    Push_work();
}

static DM20Vec dm21_calc_point3(DM20Vec *a, DM20Vec *b, s32 count, s32 index) {
    DM20Vec result;
    f32 divisor = count;
    f32 multiplier = index;

    result.x = a->x + multiplier * ((b->x - a->x) / divisor);
    result.y = a->y + multiplier * ((b->y - a->y) / divisor);
    result.z = a->z + multiplier * ((b->z - a->z) / divisor);
    return result;
}
