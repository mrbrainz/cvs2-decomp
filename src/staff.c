#include "common.h"
#include "plw.h"
extern void (*staff_mv_jmp__243[])();
static void staff_mv();
#include "m2c.h"
typedef struct { f32 x, y, z; } V3f;
void staff_mv03();

void draw_dm29();
extern void (*staff_roll_jmp__38[])();
s32 StaffrollMain();
s32 StaffrollMain(void) {
    staff_roll_jmp__38[Sys->unk_000[4]]();
    Work_move(4);
    Work_move(5);
    Work_move(3);
    return GameTransSet((s32 *) draw_dm29);
}

M2C_UNK Work_init_all();
M2C_UNK screen_fade_set(M2C_UNK, M2C_UNK, M2C_UNK);
static void staff_model_set(void);
extern u8 col_no;
extern u8 fn_size;
extern M2C_UNK *staff_ptr;
extern u8 staff_tbl[];
void staff_roll00(void);
void staff_roll00(void) {
    s8 temp_v1;

    Sys->unk_000[4] += 1;
    sdAllSoundOffN();
    Palette_Init();
    Texture_Init();
    nfInit(0);
    Work_init_all();
    player_work->unk_518[0xC] = 0;
    player_work->unk_518[0xD] = 1;
    player_work->unk_518[0xE] = 2;
    player_work[1].unk_518[0xC] = 0;
    player_work[1].unk_518[0xD] = 1;
    player_work[1].unk_518[0xE] = 2;
    screen_init();
    camera_init(2);
    bg_set(0);
    fog_init(0);
    light_set(0);
    load(0x20);
    temp_v1 = Sys->unk_03B[0xCE];
    switch (temp_v1) {                              /* irregular */
    case 0:
    case 3:
    case 4:
        screen_fade_set(-1, 0x1E, 0);
        break;
    case 1:
    case 2:
        screen_fade_set(-0x10000, 0x1E, 0);
        break;
    }
    M2C_FIELD(Sys, s16 *, 8) = 0;
    M2C_FIELD(Sys, s16 *, 0xC) = 0x50;
    M2C_FIELD(Sys, s16 *, 0xE) = 0xB4;
    M2C_FIELD(Sys, s16 *, 0xA) = 0;
    M2C_FIELD(Sys, s16 *, 0x14) = 0;
    M2C_FIELD(Sys, s16 *, 0x16) = 0;
    staff_model_set();
    staff_ptr = (void *)staff_tbl;
    col_no = 0;
    fn_size = 0;
    CpSnd_stream_play(0x24);
    LoadReqKill();
    if (Sys->unk_03B[0x1E] != 0) {
        load_req(8);
        load_req(0x16);
    }
}

extern f32 set_x;
extern f32 name_sz_tbl[2];
extern s16 wait_time_tbl[5];
static void staff_end();
s32 Start_demo_cut();
static void staff_model_set2(void);
static void thunder_set0(void);
static void thunder_set1(void);
static void staff_name_set(s32 arg0, u8 arg1, u8 arg2, f32 arg3);
void staff_roll01(void);
void staff_roll01(void) {
    s32 c;
    s32 n;

    if (Start_demo_cut() != 0) {
        staff_end();
    }
    M2C_FIELD(Sys, s16 *, 0xA) += 1;
    if (M2C_FIELD(Sys, s16 *, 0x14) != 0) {
        M2C_FIELD(Sys, s16 *, 0x14) -= 1;
    }
    if (M2C_FIELD(Sys, s16 *, 0x16) == 0 && Sys->unk_03B[0xCE] != 0) {
        if (--M2C_FIELD(Sys, s16 *, 0xC) < 0) {
            M2C_FIELD(Sys, s16 *, 0xC) = 0xA0;
            thunder_set0();
        }
        if (--M2C_FIELD(Sys, s16 *, 0xE) < 0) {
            M2C_FIELD(Sys, s16 *, 0xE) = 0x168;
            thunder_set1();
        }
    }
    if (*(u8 *)staff_ptr != 0xFF) {
        if (--M2C_FIELD(Sys, s16 *, 8) <= 0) {
            M2C_FIELD(Sys, s16 *, 8) = wait_time_tbl[Sys->unk_03B[0xCE]];
            set_x = 0.0f;
            col_no = 0;
            while ((c = *(u8 *)staff_ptr) != 0xFE) {
                if (c < 0x80) {
                    if (c != 0x7F) {
                        f32 x;
                        staff_name_set(c, col_no, fn_size, (x = set_x));
                    }
                    set_x += name_sz_tbl[fn_size];
                } else if (c < 0x90) {
                    col_no = c & 0xF;
                } else if (c < 0xA0) {
                    fn_size = c & 0xF;
                } else if (c < 0xF0) {
                    n = c - 0xA0;
                    if (n < 2) {
                        set_x = 0.0f;
                    } else {
                        set_x = ((f32)(n - 1) * -name_sz_tbl[fn_size]) / 2.0f;
                    }
                } else if (c == 0xF1) {
                    M2C_FIELD(Sys, s16 *, 0x16) = 1;
                    staff_model_set2();
                }
                staff_ptr = (M2C_UNK *)((u8 *)staff_ptr + 1);
            }
            staff_ptr = (M2C_UNK *)((u8 *)staff_ptr + 1);
        }
    } else {
        Sys->unk_000[4] += 1;
        Sys->unk_000[5] = 0;
        M2C_FIELD(Sys, s16 *, 0xA) = 0;
    }
}

static void staff_model_sub2(s8 arg0, s8 arg1, s8 arg2, s16 arg3);
extern s16 end_time_tbl__109[];
void staff_roll02(void);
void staff_roll02(void) {
    s32 temp_v0;
    s8 temp_a1;

    temp_v0 = Start_demo_cut();
    if (temp_v0 != 0) {
        staff_end();
    }
    M2C_FIELD(Sys, s16 *, 0xA) = (s16) (M2C_FIELD(Sys, s16 *, 0xA) + 1);
    temp_a1 = Sys->unk_000[5];
    switch (temp_a1) {
    case 0:
        if (M2C_FIELD(Sys, s16 *, 0xA) > end_time_tbl__109[Sys->unk_03B[0xCE]]) {
            Sys->unk_000[5] += 1;
            staff_model_sub2(7, 0, 0, 0);
            return;
        }
        return;
    case 1:
        if (M2C_FIELD(Sys, s16 *, 0xA) > (end_time_tbl__109[Sys->unk_03B[0xCE]] + 0x1F4)) {
            Sys->unk_000[5] += 1;
            return;
        }
        break;
    case 2:
        Sys->unk_000[4] += 1;
        Sys->unk_000[5] = 0;
        M2C_FIELD(Sys, s16 *, 0xA) = 0;
        screen_fade_set(-0x01000000, 0x1E, 1);
        break;
    }
}

void staff_roll03();
void staff_roll03(void) {
    if (screen_fade_ck() == 0) {
        Work_init_all();
        Sys->unk_000[3] += 1;
        Sys->unk_000[4] = 0;
    }
}

static void staff_end(void) {
    Sys->unk_000[4] = 3;
    Sys->unk_000[5] = 0;
    screen_fade_set(0xFF000000, 0x1E, 1);
    sdStreamFadeOutN(0x3C);
}

static void staff_model_sub4(s8 arg0, s8 arg1, s8 arg2, s16 arg3);
static void staff_model_set(void) {
    void *temp_v0;
    void *temp_v0_2;

    if (Sys->unk_03B[0xCE] > 0) {
        staff_model_sub4(0, 0, 0, 0);
        staff_model_sub4(0, 1, 0, 0);
        staff_model_sub4(0, 2, 0, 0);
        staff_model_sub4(2, 0, 0, 0);
    }
    if (Sys->unk_03B[0xCE] >= 3) {
        if ((temp_v0 = (void *) Pull_work(0, 3, 0)) != 0) {
            M2C_FIELD(temp_v0, void (**)(), 0x10) = staff_mv;
            M2C_FIELD(temp_v0, s8 *, 0x23) = 5;
            temp_v0_2 = (void *) Pull_work((s32) temp_v0, 3, 2);
            if (temp_v0_2 != 0) {
                M2C_FIELD(temp_v0_2, void (**)(), 0x10) = staff_mv;
                M2C_FIELD(temp_v0_2, s8 *, 0x23) = 9;
                M2C_FIELD(temp_v0_2, void **, 0x18) = temp_v0;
            }
        }
    }
}

static void staff_model_sub(s8 arg0, s8 arg1, u8 arg2, s16 arg3);
static void staff_model_set2(void);
static void staff_model_set2(void) {
    u32 i;
    if (Sys->unk_03B[0xCE] >= 3) {
        staff_model_sub4(2, 1, 0, 0);
        i = 0;
        goto check;
    loop:
        staff_model_sub(4, (s8)i, 0, 0);
        i++;
    check:
        if (i < 12) goto loop;
    }
}

extern u8 rnd_tbl__160[8];
extern u8 time_tbl__159[6];
static void thunder_set0(void);
static void thunder_set0(void) {
    s32 i;
    s32 col;
    u8 *p;

    col = Rnd() & 7;
    p = time_tbl__159;
    i = 0;
    do {
        staff_model_sub(1, (s8) i, rnd_tbl__160[col], *p);
        i += 1;
        p += 1;
    } while (i < 6);
    M2C_FIELD(Sys, s16 *, 0x14) = 2;
}

extern u8 time_tbl__174;
static void thunder_set1(void);
static void thunder_set1(void) {
    s32 i;
    s32 col;
    u8 *p;

    col = (Rnd() & 1) * 2;
    p = &time_tbl__174;
    i = 0;
    do {
        staff_model_sub(1, i + 6, col + 1, *p);
        i += 1;
        p += 1;
    } while (i < 6);
    M2C_FIELD(Sys, s16 *, 0x14) = 2;
}

static void staff_model_sub(s8 arg0, s8 arg1, u8 arg2, s16 arg3) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 5, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(), 0x10) = staff_mv;
        M2C_FIELD(temp_v0, s8 *, 0x23) = arg0;
        M2C_FIELD(temp_v0, s8 *, 0x20) = arg1;
        M2C_FIELD(temp_v0, s8 *, 0x21) = arg2;
        M2C_FIELD(temp_v0, s16 *, 0x1E) = arg3;
    }
}

static void staff_model_sub2(s8 arg0, s8 arg1, s8 arg2, s16 arg3) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 3, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(), 0x10) = staff_mv;
        M2C_FIELD(temp_v0, s8 *, 0x23) = arg0;
        M2C_FIELD(temp_v0, s8 *, 0x20) = arg1;
        M2C_FIELD(temp_v0, s8 *, 0x21) = arg2;
        M2C_FIELD(temp_v0, s16 *, 0x1E) = arg3;
    }
}

extern u8 pos_tbl_num[];
static void staff_model_sub3(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
static void staff_model_sub3(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 i;
    void *wk;
    void *p;
    u8 n;

    for (i = 2; i >= 0; i--) {
        if ((wk = (void *) Pull_work(0, 3, 0)) == 0) {
            return;
        }
        M2C_FIELD(wk, void (**)(), 0x10) = staff_mv;
        M2C_FIELD(wk, s8 *, 0x23) = arg0;
        M2C_FIELD(wk, s8 *, 0x20) = arg1;
        M2C_FIELD(wk, s8 *, 0x21) = i;
    }
    arg1 = player_work[Sys->unk_13F[0]].unk_518[4 + (s8)arg1];
    n = pos_tbl_num[(u32)(arg1 + 0x30)];
    arg0 = 0;
    if (0 < n) {
        do {
            p = (void *) Pull_work((s32) wk, 3, 2);
            if (p == 0) {
                return;
            }
            M2C_FIELD(p, void (**)(), 0x10) = staff_mv;
            M2C_FIELD(p, s8 *, 0x23) = 10;
            M2C_FIELD(p, s8 *, 0x20) = arg1 + 0x30;
            M2C_FIELD(p, s8 *, 0x21) = arg0;
            arg0++;
            M2C_FIELD(p, void **, 0x18) = wk;
        } while (arg0 < n);
    }
}

static void staff_model_sub4(s8 arg0, s8 arg1, s8 arg2, s16 arg3) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 4, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(), 0x10) = staff_mv;
        M2C_FIELD(temp_v0, s8 *, 0x23) = arg0;
        M2C_FIELD(temp_v0, s8 *, 0x20) = arg1;
        M2C_FIELD(temp_v0, s8 *, 0x21) = arg2;
        M2C_FIELD(temp_v0, s16 *, 0x1E) = arg3;
    }
}

extern u8 model_work[];
extern f32 name_fad_tbl[];
extern M2C_UNK name_scl_tbl;
extern f32 wait_speed_tbl[];
static void staff_name_set(s32 arg0, u8 arg1, u8 arg2, f32 arg3) {
    f32 *temp_t0;
    f32 var_f0;
    f32 var_f1;
    s32 temp_a2;
    s32 temp_t1;
    u32 temp_v1;
    u32 temp_v1_2;
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 3, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(), 0x10) = staff_mv;
        M2C_FIELD(temp_v0, s8 *, 2) = 1;
        M2C_FIELD(temp_v0, s8 *, 0x23) = 6;
        M2C_FIELD(temp_v0, s8 *, 0x20) = arg0;
        M2C_FIELD(temp_v0, s8 *, 0x21) = arg1;
        M2C_FIELD(temp_v0, s8 *, 0x22) = arg2;
        M2C_FIELD(temp_v0, f32 *, 0x30) = arg3;
        M2C_FIELD(temp_v0, s32 *, 0x28) = (s32) (M2C_FIELD(temp_v0, s32 *, 0x28) | 0x4411);
        M2C_FIELD(temp_v0, s16 *, 0x88) = 0x21;
        M2C_FIELD(temp_v0, u8 **, 0x2C) = (u8 *) (model_work + 0x40);
        temp_a2 = arg0 & 0xFF;
        temp_v1 = (u8)(temp_a2 % 9);
        var_f0 = (f32) (u32) temp_v1;
        temp_v1_2 = (u8)(temp_a2 / 9);
        M2C_FIELD(temp_v0, f32 *, 0x100) = (f32) (0.109375f * var_f0);
        var_f1 = (f32) (u32) temp_v1_2;
        M2C_FIELD(temp_v0, f32 *, 0x104) = (f32) (0.109375f * var_f1);
        M2C_FIELD(temp_v0, f32 *, 0x58) = wait_speed_tbl[Sys->unk_03B[0xCE]];
        temp_t0 = (f32 *) ((u8 *)&name_scl_tbl + ((arg2 & 0xFF) * 4));
        temp_t1 = (arg1 & 0xFF) * 3;
        M2C_FIELD(temp_v0, f32 *, 0x48) = (f32) *temp_t0;
        M2C_FIELD(temp_v0, f32 *, 0x4C) = (f32) *temp_t0;
        M2C_FIELD(temp_v0, f32 *, 0x50) = 1.0f;
        M2C_FIELD(temp_v0, f32 *, 0x64) = name_fad_tbl[temp_t1];
        M2C_FIELD(temp_v0, f32 *, 0x68) = name_fad_tbl[temp_t1 + 1];
        M2C_FIELD(temp_v0, f32 *, 0x6C) = name_fad_tbl[temp_t1 + 2];
    }
}

static void staff_mv(void *arg0) {
    staff_mv_jmp__243[M2C_FIELD(arg0, s8 *, 0x23)]();
}

extern u8 mdl_tbl__248[4];
extern f32 pos_tbl__249[];
void staff_mv00(PLW *wk);
void staff_mv00(PLW *wk) {
    s32 st = wk->routine_0;
    s8 c;
    s16 t16;

    if (st == 0) {
        wk->routine_0 = st + 1;
        wk->disp_on = 1;
        wk->model_id = mdl_tbl__248[wk->unk_020];
        M2C_FIELD(wk, u8 **, 0x2C) = (u8 *) (model_work + 0x40);
        wk->disp_flags = wk->disp_flags | 0x401;
        wk->pos3d_z = pos_tbl__249[wk->unk_020];
        wk->color_b = 0.5f;
        wk->color_g = 0.5f;
        wk->color_r = 0.5f;
        return;
    }
    c = st;
    if (c == 1) {
        if ((M2C_FIELD(Sys, s16 *, 0x16) != 0) && (Sys->unk_03B[0xCE] >= 3)) {
            wk->routine_0 = st + 1;
            M2C_FIELD(wk, s16 *, 0x1C) = 0xFA;
            M2C_FIELD(wk, f32 *, 0x54) = 0.5f / (f32) M2C_FIELD(wk, s16 *, 0x1C);
        }
        if (M2C_FIELD(Sys, s16 *, 0x14) != 0) {
            wk->color_b = 1.0f;
            wk->color_g = 1.0f;
            wk->color_r = 1.0f;
            return;
        }
        wk->color_b = 0.5f;
        wk->color_g = 0.5f;
        wk->color_r = 0.5f;
        return;
    }
    if (c == 2) {
        f32 f;
        M2C_FIELD(wk, f32 *, 0x64) += M2C_FIELD(wk, f32 *, 0x54);
        f = M2C_FIELD(wk, f32 *, 0x64);
        M2C_FIELD(wk, f32 *, 0x6C) = f;
        M2C_FIELD(wk, f32 *, 0x68) = f;
        t16 = M2C_FIELD(wk, s16 *, 0x1C) - 1;
        M2C_FIELD(wk, s16 *, 0x1C) = t16;
        if ((s16)t16 <= 0) {
            wk->routine_0 = wk->routine_0 + 1;
            wk->color_b = 1.0f;
            wk->color_g = 1.0f;
            wk->color_r = 1.0f;
        }
    }
}

extern u8 model_work[];
f32 motion_float_liner(s32, s32, s32);
extern u8 mdl_tbl__284[];
extern u8 mot_data_tbl__279[];
extern V3f pos_tbl__282[];
extern f32 pos_z_tbl__283[];
extern u8 scl_x_tbl__280[];
extern u8 scl_y_tbl__281[];
void staff_mv01(PLW *wk);
void staff_mv01(PLW *wk) {
    s8 st = wk->routine_0;
    s16 t;

    switch (st) {
    case 0:
        wk->routine_0 = st + 1;
        wk->disp_flags = wk->disp_flags | 0x11;
        wk->scale_z_bits = 0x3F800000;
        wk->timer = 0;
        *(V3f *)((u8 *)wk + 0x30) = pos_tbl__282[M2C_FIELD(wk, u8 *, 0x21)];
        wk->model_id = mdl_tbl__284[wk->unk_020];
        M2C_FIELD(wk, u8 **, 0x2C) = (u8 *) (model_work + 0x40);
        wk->pos3d_z = wk->pos3d_z + pos_z_tbl__283[wk->model_id];
        return;
    case 1:
        t = wk->timer2 - 1;
        wk->timer2 = t;
        if ((s16)t >= 0) {
            return;
        }
        wk->routine_0 = wk->routine_0 + 1;
        wk->disp_on = 1;
    case 2:
        wk->scale_x = motion_float_liner(((s32 *)mot_data_tbl__279)[scl_x_tbl__280[wk->unk_020]], wk->timer, 4) / 16.0f;
        wk->scale_y = motion_float_liner(((s32 *)mot_data_tbl__279)[scl_y_tbl__281[wk->unk_020]], wk->timer, 4) / 16.0f;
        wk->timer += 1;
        if (wk->timer > 6) {
            Push_work(wk);
        }
        break;
    }
}

void staff_mv02(PLW *wk);
void staff_mv02(PLW *wk) {
    s8 st = wk->routine_0;
    s16 t;

    switch (st) {
    case 0:
        wk->routine_0 = st + 1;
        wk->disp_on = 1;
        wk->unk_058 = 0.054545455f;
        wk->alpha = 1.0f;
        wk->disp_flags = wk->disp_flags | 0x25;
        wk->model_id = wk->unk_020 + 10;
        M2C_FIELD(wk, u8 **, 0x2C) = (u8 *) (model_work + 0x40);
        if (wk->unk_020 != 0) {
            wk->rot_y = 0.0f;
            wk->routine_0 = 3;
            wk->pos3d_z = -3000.0f;
            break;
        }
        wk->disp_flags = wk->disp_flags | 0x400;
        wk->color_r = wk->color_g = wk->color_b = 0.6f;
        break;
    case 1:
        wk->rot_y += wk->unk_058;
        if (!(wk->rot_y < 360.0f)) {
            wk->rot_y = 0.0f;
        }
        if (M2C_FIELD(Sys, s16 *, 0x16) != 0 && Sys->unk_03B[0xCE] >= 3) {
            wk->routine_0 = wk->routine_0 + 1;
            wk->timer = 0xF0;
            wk->unk_054 = -1.0f / (f32) wk->timer;
        }
        if (M2C_FIELD(Sys, s16 *, 0x14) != 0) {
            wk->color_r = wk->color_g = wk->color_b = 1.0f;
            break;
        }
        wk->color_r = wk->color_g = wk->color_b = 0.6f;
        break;
    case 2:
        wk->alpha += wk->unk_054;
        wk->rot_y += wk->unk_058;
        if (!(wk->rot_y < 360.0f)) {
            wk->rot_y = 0.0f;
        }
        t = wk->timer - 1;
        wk->timer = t;
        if (t <= 0) {
            Push_work(wk);
        }
        break;
    case 3:
        break;
    }
}

void staff_mv03(void) {

}

static void work_pos_calc(V3f *dst, V3f *a, V3f *b, s32 total, s32 cur);
typedef struct { s16 time; s8 pos; s8 ang; s8 scl; s8 flag; } DM29SET;
typedef struct { u8 mdl; s8 set; } DM29INIT;
extern DM29INIT init_tbl[];
extern DM29SET *set_tbl[];
extern V3f dm29_pos_tbl[];
extern V3f dm29_ang_tbl[];
extern V3f dm29_scl_tbl[];
void staff_mv04(PLW *wk);
void staff_mv04(PLW *wk);
void staff_mv04(PLW *wk) {
    s8 st = wk->routine_0;
    s16 t;
    DM29INIT *ini;
    DM29SET *e;
    DM29SET *s0;
    DM29SET *s1;
    s32 f;
    V3f p;
    V3f a;
    V3f c;

    switch (st) {
    case 0:
        wk->routine_0 = st + 1;
        wk->timer2 = 0xB4;
        break;
    case 1:
        t = wk->timer2 - 1;
        wk->timer2 = t;
        if ((s16)t >= 0) {
            break;
        }
        wk->timer2 = 0;
        wk->routine_0 = wk->routine_0 + 1;
        wk->disp_on = 1;
        wk->disp_flags = wk->disp_flags | 0x17;
        wk->unk_022 = 0;
        if (wk->unk_020 <= 6 || wk->unk_020 == 11) {
            wk->disp_flags = wk->disp_flags | 0x400;
            if (wk->unk_020 == 0) {
                wk->color_r = wk->color_g = wk->color_b = 0.3f;
            } else {
                wk->color_r = wk->color_g = wk->color_b = 0.8f;
            }
        }
        if (wk->unk_020 >= 7 && wk->unk_020 < 11) {
            wk->disp_flags = wk->disp_flags | 0x20;
            wk->alpha = 0.0f;
            wk->timer2 = 100;
            wk->unk_054 = 1.0f / (f32)wk->timer2;
        }
        ini = &init_tbl[wk->unk_020];
        e = &set_tbl[ini->set][wk->unk_022];
        *(V3f *)((u8 *)wk + 0x30) = dm29_pos_tbl[e->pos];
        *(V3f *)((u8 *)wk + 0x7C) = dm29_ang_tbl[e->ang];
        *(V3f *)((u8 *)wk + 0x48) = dm29_scl_tbl[e->scl];
        wk->model_id = ini->mdl;
        M2C_FIELD(wk, u8 **, 0x2C) = (u8 *) (model_work + 0x40);
        break;
    case 2:
        t = wk->timer - 1;
        wk->timer = t;
        if ((s16)t < 0) {
            wk->unk_022 = wk->unk_022 + 1;
            ini = &init_tbl[wk->unk_020];
            e = &set_tbl[ini->set][wk->unk_022];
            t = e->time;
            wk->timer = t;
            if (t < 0) {
                f = e->flag;
                if (f == 0) {
                    wk->routine_0 = 0;
                } else if ((s8)f < 0) {
                    Push_work(wk);
                } else {
                    wk->routine_0 = wk->routine_0 + 1;
                }
                return;
            }
        }
        ini = &init_tbl[wk->unk_020];
        e = set_tbl[ini->set];
        s1 = &e[wk->unk_022];
        if (s1->flag != 0) {
            *(V3f *)((u8 *)wk + 0x30) = dm29_pos_tbl[s1->pos];
            *(V3f *)((u8 *)wk + 0x7C) = dm29_ang_tbl[s1->ang];
            *(V3f *)((u8 *)wk + 0x48) = dm29_scl_tbl[s1->scl];
            break;
        }
        s0 = &e[wk->unk_022 - 1];
        work_pos_calc(&p, &dm29_pos_tbl[s0->pos], &dm29_pos_tbl[s1->pos], s1->time, s1->time - wk->timer);
        *(V3f *)((u8 *)wk + 0x30) = p;
        work_pos_calc(&a, &dm29_ang_tbl[s0->ang], &dm29_ang_tbl[s1->ang], s1->time, s1->time - wk->timer);
        *(V3f *)((u8 *)wk + 0x7C) = a;
        work_pos_calc(&c, &dm29_scl_tbl[s0->scl], &dm29_scl_tbl[s1->scl], s1->time, s1->time - wk->timer);
        *(V3f *)((u8 *)wk + 0x48) = c;
        if (wk->timer2 != 0) {
            wk->timer2 -= 1;
            wk->alpha += wk->unk_054;
            if (!(wk->alpha < 1.0f)) {
                wk->alpha = 1.0f;
            }
        }
        break;
    case 3:
        break;
    }
}

static void work_pos_calc(V3f *dst, V3f *a, V3f *b, s32 total, s32 cur) {
    V3f t;

    t.x = a->x + (f32)cur * ((b->x - a->x) / (f32)total);
    t.y = a->y + (f32)cur * ((b->y - a->y) / (f32)total);
    t.z = a->z + (f32)cur * ((b->z - a->z) / (f32)total);
    *dst = t;
}

void dm_mes_put(s32, s32, f32 *);
extern f32 mes_pos_tbl__388[];
void eplogue_mv(PLW *wk);
void eplogue_mv(PLW *wk) {
    PLW *pl;
    s8 st;
    s8 k;
    s8 r;
    s8 m;
    s16 t;

    pl = &player_work[Sys->unk_13F[0]];
    st = wk->routine_0;

    switch (st) {
    case 0:
        wk->routine_0 = st + 1;
        wk->disp_on = 1;
        wk->timer = 0x1E;
        wk->disp_flags |= 0x11;
        wk->pos3d_z = 58.0f;
        wk->unk_08A[0] = 1;
        wk->scale_x = wk->scale_y = wk->scale_z = 1.0f;
        k = pl->unk_518[0x14];
        if (k == 6 || k == 7) {
            r = *(s8 *)(((Sys->unk_13F[0] << 1) + (s32)Sys) + k + 0x1D6);
            if (r == 6) {
                m = 0;
            } else {
                m = r;
            }
        } else {
            m = k;
        }
        switch (m) {
        case 0:
        case 1:
        case 2:
            wk->model_id = 0x1F;
            wk->model = model_work + 0x40;
            break;
        case 3:
        case 4:
        case 5:
            wk->model_id = 0x20;
            wk->model = model_work + 0x40;
            break;
        }
        staff_model_sub3(8, 0, 0, 0);
        break;
    case 1:
        switch (wk->routine_1) {
        case 0:
            t = wk->timer - 1;
            wk->timer = t;
            if (t < 0) {
                wk->routine_1 += 1;
                wk->timer = 0x12C;
                wk->unk_022 = 0;
                wk->vel_y = 0;
                wk->vel_x = pl->unk_518[wk->vel_y + 4] * 3;
            }
            break;
        case 1:
            t = wk->timer - 1;
            wk->timer = t;
            if (t < 0) {
                if (wk->unk_022 == 2) {
                    wk->timer = 0x3C;
                } else {
                    wk->timer = 0x1E;
                }
                wk->routine_1 += 1;
            }
            dm_mes_put(wk->vel_x + 0x30 + wk->unk_022, 0, mes_pos_tbl__388);
            break;
        case 2:
            t = wk->timer - 1;
            wk->timer = t;
            if (t < 0) {
                if (wk->unk_022 == 2) {
                    wk->vel_y += 1;
                    if (wk->vel_y == pl->unk_518[0x15]) {
                        wk->routine_0 += 1;
                        wk->routine_1 = 0;
                        wk->timer = 0x20;
                        wk->unk_058 = 1.0f / (f32)wk->timer;
                    } else {
                        wk->routine_1 = 1;
                        wk->timer = 0x12C;
                        wk->unk_022 = 0;
                        wk->vel_x = pl->unk_518[wk->vel_y + 4] * 3;
                        staff_model_sub3(8, (s8)wk->vel_y, 0, 0);
                    }
                } else {
                    wk->unk_022 += 1;
                    wk->routine_1 = 1;
                    wk->timer = 0x12C;
                }
            }
            break;
        }
        break;
    case 2:
        wk->scale_y += wk->unk_058;
        t = wk->timer - 1;
        wk->timer = t;
        if (t <= 0) {
            wk->routine_0 += 1;
        }
        break;
    case 3:
        Push_work(wk);
        break;
    }
}

void staff_mv06(PLW *wk);
void staff_mv06(PLW *wk) {
    s8 st = wk->routine_0;
    s16 t;

    switch (st) {
    case 0:
        wk->routine_0 += 1;
        wk->pos3d_z = 57.5f;
        wk->pos3d_y = -10.0f;
        wk->disp_flags |= 0x20;
        wk->alpha = 0.0f;
        wk->timer = 0x20;
        wk->unk_054 = 1.0f / (f32)wk->timer;
    case 1:
        if (!(wk->pos3d_y <= -8.7f)) {
            wk->routine_0 += 1;
        }
        break;
    case 2:
        wk->alpha += wk->unk_054;
        t = wk->timer - 1;
        wk->timer = t;
        if (t <= 0) {
            wk->alpha = 1.0f;
            wk->routine_0 += 1;
        }
        break;
    case 3:
        if (!(wk->pos3d_y <= 7.0f)) {
            wk->routine_0 = st + 1;
            wk->timer = 0x20;
        }
        break;
    case 4:
        wk->alpha -= wk->unk_054;
        t = wk->timer - 1;
        wk->timer = t;
        if (t <= 0) {
            wk->alpha = 0.0f;
            wk->routine_0 += 1;
        }
        break;
    case 5:
        break;
    }
    wk->pos3d_y += wk->unk_058;
    if (!(wk->pos3d_y <= 10.0f)) {
        Push_work(wk);
    }
}

extern u8 model_work[];
void staff_mv07(void *arg0);
void staff_mv07(void *arg0) {
    s16 temp_v1_2;
    s8 temp_v1;
    u8 offset;
    s8 *p = (s8 *)arg0;

    temp_v1 = p[4];
    if (temp_v1 == 0) {
        p[4] = (s8) (temp_v1 + 1);
        p[2] = 1;
        M2C_FIELD(arg0, s32 *, 0x28) = (s32) (M2C_FIELD(arg0, s32 *, 0x28) | 0x21);
        M2C_FIELD(arg0, s32 *, 0x38) = 0x42660000;
        M2C_FIELD(arg0, f32 *, 0x60) = 0.0f;
        M2C_FIELD(arg0, s16 *, 0x1C) = 0x20;
        M2C_FIELD(arg0, f32 *, 0x54) = (f32) (1.0f / (f32) M2C_FIELD(arg0, s16 *, 0x1C));
        M2C_FIELD(arg0, s16 *, 0x88) = 0x22;
        M2C_FIELD(arg0, u8 **, 0x2C) = (u8 *) (model_work + 0x40);
    }
    if (p[4] == 1) {
        M2C_FIELD(arg0, f32 *, 0x60) = (f32) (M2C_FIELD(arg0, f32 *, 0x60) + M2C_FIELD(arg0, f32 *, 0x54));
        offset = 0x60;
        temp_v1_2 = M2C_FIELD(arg0, s16 *, 0x1C) - 1;
        M2C_FIELD(arg0, s16 *, 0x1C) = temp_v1_2;
        if ((s16) temp_v1_2 <= 0) {
            p[4] = (s8) (p[4] + 1);
            M2C_FIELD(arg0, f32 *, offset) = 1.0f;
        }
    }
}

extern f32 pos_z_tbl__470[];
void staff_mv08(PLW *wk);
void staff_mv08(PLW *wk) {
    s16 t;
    s32 n;

    switch (wk->routine_0) {
    case 0:
        wk->routine_0++;
        wk->disp_on = 1;
        wk->disp_flags = wk->disp_flags | 0x1;
        n = wk->unk_020 * 3 + 0x2C;
        n = M2C_FIELD(wk, u8 *, 0x21) + n;
        wk->model_id = n;
        M2C_FIELD(wk, u8 **, 0x2C) = (u8 *) (model_work + 0x40);
        wk->timer = 0x1E;
        M2C_FIELD(wk, f32 *, 0x58) = 1.0f / (f32) wk->timer;
        wk->disp_flags = wk->disp_flags | 0x21;
        wk->pos3d_x_bits = 0xBFD7559B;
        wk->pos3d_y_bits = 0x3F950481;
        wk->pos3d_z = wk->pos3d_z + pos_z_tbl__470[M2C_FIELD(wk, u8 *, 0x21)];
        wk->alpha = 0;
        break;
    case 1:
        t = wk->timer - 1;
        wk->timer = t;
        if ((s16)t <= 0) {
            wk->routine_0++;
            wk->timer = 0x1E;
        }
        break;
    case 2:
        wk->alpha += M2C_FIELD(wk, f32 *, 0x58);
        t = wk->timer - 1;
        wk->timer = t;
        if ((s16)t <= 0) {
            wk->alpha = 1.0f;
            wk->timer = 0x366;
            wk->routine_0++;
        }
        break;
    case 3:
        t = wk->timer - 1;
        wk->timer = t;
        if ((s16)t < 0) {
            wk->timer = 0x1E;
            M2C_FIELD(wk, f32 *, 0x58) = -1.0f / (f32) wk->timer;
            wk->routine_0++;
        }
        break;
    case 4:
        wk->alpha += M2C_FIELD(wk, f32 *, 0x58);
        t = wk->timer - 1;
        wk->timer = t;
        if ((s16)t < 0) {
            wk->alpha = 0;
            wk->routine_0++;
        }
        break;
    case 5:
        Push_work(wk);
        break;
    }
}

extern u8 model_work[];
void staff_mv09(PLW *wk);
void staff_mv09(PLW *wk) {
    s32 temp_a1_2;
    s8 temp_v1;
    PLW *temp_a1;

    temp_v1 = wk->routine_0;
    temp_a1 = M2C_FIELD(wk, void **, 0x18);
    if (temp_v1 == 0) {
        wk->routine_0 = (s8) (temp_v1 + 1);
        wk->disp_on = 1;
        wk->model_id = 0x27;
        M2C_FIELD(wk, u8 **, 0x2C) = (u8 *) (model_work + 0x40);
        wk->disp_flags = (s32) (wk->disp_flags | 0x11);
    }
    *(V3f *)((u8 *)wk + 0x30) = *(V3f *)((u8 *)temp_a1 + 0x30);
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_a1 + 0x48);
    temp_a1_2 = temp_a1->routine_0;
    if (temp_a1_2 == 3) {
        Push_work(wk);
    }
}

extern u8 name_tbl_ad[];
extern u8 pos_tbl_ad[];
void staff_mv0a(PLW *wk);
void staff_mv0a(PLW *wk) {
    PLW *par = wk->owner;
    u8 v;
    s32 t1;
    u8 *p2;
    u8 *nt;
    u32 q;
    u32 r;

    if (wk->routine_0 == 0) {
        wk->disp_on = 1;
        wk->routine_0 = wk->routine_0 + 1;
        wk->model_id = 0x21;
        M2C_FIELD(wk, u8 **, 0x2C) = (u8 *) (model_work + 0x40);
        wk->disp_flags = wk->disp_flags | 0x4031;
        t1 = wk->unk_020 * 4;
        nt = *(u8 **)(name_tbl_ad + t1);
        wk->pos3d_x = 0.1472f + *(f32 *)(*(u8 **)(pos_tbl_ad + t1) + (M2C_FIELD(wk, u8 *, 0x21) * 4));
        wk->pos3d_y_bits = 0x3F183E42;
        wk->pos3d_z_bits = 0x429E0000;
        p2 = nt + M2C_FIELD(wk, u8 *, 0x21);
        v = *p2;
        r = (v % 9) & 0xFF;
        M2C_FIELD(wk, f32 *, 0x100) = 0.109375f * (f32) r;
        q = (v / 9) & 0xFF;
        M2C_FIELD(wk, f32 *, 0x104) = 0.109375f * (f32) q;
        wk->alpha_bits = 0x3F800000;
        wk->scale_y_bits = 0x3E19999A;
        wk->scale_x_bits = 0x3E19999A;
        wk->scale_z_bits = 0x3F800000;
    }
    if (par->routine_0 == 5) {
        Push_work(wk);
        return;
    }
    wk->alpha = par->alpha;
}
