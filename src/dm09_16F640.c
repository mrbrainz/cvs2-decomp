#include "common.h"
#include "plw.h"
PLW *Pull_work(s32 parent, s32 kind, s32 mode); /* D16: object work (handler at PLW.move 0x10); pull.c returns it as void * */
#include "m2c.h"
static void scale_xy_move01(PLW *wk);
static void scale_xy_move02(PLW *wk);
extern void (*dm09_02_move_jp__38[])();
void dm09_02_move();

void dm09_02_move(PLW *wk) {
    dm09_02_move_jp__38[wk->unk_023]();
}

static void scale_z_move00(void *arg0);
extern u8 dm09_02_0000_scl[];
extern s16 dm09_02_0000_tm[];
void dm09_02_0000(PLW *wk);
void dm09_02_0000(PLW *wk) {
    s8 temp_a1;
    s32 i;
    u8 *q;

    wk->timer2 += 1;
    temp_a1 = wk->routine_0;
    switch (temp_a1) {
    case 0:
        wk->routine_0 = temp_a1 + 1;
        wk->disp_on = 1;
        wk->step = 0;
        wk->routine_2 = 0;
        wk->routine_1 = 0;
        wk->unk_022 = 0;
    case 1:
        scale_z_move00(wk);
        if (wk->timer2 >= dm09_02_0000_tm[wk->unk_022]) {
            wk->unk_022 += 1;
            if (wk->unk_022 >= 5) {
                wk->routine_0 += 1;
                wk->disp_on = 0;
                return;
            }
            i = wk->unk_022;
            wk->unk_070 = (*(f32 *)(dm09_02_0000_scl + i * 8) - wk->scale_x) / (f32) (dm09_02_0000_tm[i] - wk->timer2);
            q = dm09_02_0000_scl + 4;
            i = wk->unk_022;
            wk->unk_074 = (*(f32 *)(q + i * 8) - wk->scale_y) / (f32) (dm09_02_0000_tm[i] - wk->timer2);
        }
        wk->scale_x = wk->scale_x + wk->unk_070;
        wk->scale_y = wk->scale_y + wk->unk_074;
        break;
    case 2:
        Push_work(wk);
        break;
    }
}

static void scale_z_move00(void *arg0) {
    struct { s8 p[0x28]; s32 v; } *fa_arg0_28;
    struct { s8 p[0x78]; f32 v; } *fa_arg0_78;
    struct { s8 p[0x84]; f32 v; } *fa_arg0_84;
    struct { s8 p[0x5]; s8 v; } *fa_arg0_5;
    s8 temp_a1;

    fa_arg0_5 = (void *)arg0;
    fa_arg0_84 = (void *)arg0;
    fa_arg0_78 = (void *)arg0;
    fa_arg0_28 = (void *)arg0;
    temp_a1 = fa_arg0_5->v;
    switch (temp_a1) {                              /* irregular */
    case 0:
        fa_arg0_5->v = (s8) (temp_a1 + 1);
        fa_arg0_28->v = (s32) (fa_arg0_28->v | 8);
        fa_arg0_78->v = 3.0f;
        /* fallthrough */
    case 1:
        if (M2C_FIELD(arg0, s16 *, 0x1E) > 0x78) {
            fa_arg0_5->v = (s8) (fa_arg0_5->v + 1);
            return;
        }
        fa_arg0_84->v = (f32) (fa_arg0_84->v + fa_arg0_78->v);
    case 2:
        break;
    }
}

void dm09_02_0001(PLW *wk);
void dm09_02_0001(PLW *wk) {
    s8 temp_a1;

    wk->timer2 += 1;
    temp_a1 = wk->routine_0;
    switch (temp_a1) {
    case 0:
        wk->routine_0 = temp_a1 + 1;
        wk->disp_on = 1;
        /* fallthrough */
    case 1:
        scale_xy_move01(wk);
        if (wk->timer2 >= 0x14) {
            wk->routine_0 += 1;
            wk->disp_flags |= 0x20;
            wk->alpha = 1.0f;
            wk->unk_078 = (f32)(1.0f / (f32)(0x30 - wk->timer2));
            return;
        }
        break;
    case 2:
        scale_xy_move01(wk);
        if (wk->timer2 >= 0x30) {
            wk->routine_0 += 1;
            wk->disp_on = 0;
            return;
        }
        wk->alpha = wk->alpha - wk->unk_078;
        return;
    case 3:
        Push_work();
        break;
    }
}

static void scale_xy_move01(PLW *wk) {
    s8 t = wk->routine_1;
    f32 f;

    switch (t) {
    case 0:
        if (wk->timer2 < 0xA) {
            break;
        }
        wk->routine_1 = t + 1;
        f = 150.0f - wk->scale_x;
        wk->unk_070 = f / (f32) (0x1E - wk->timer2);
        f = 10.0f - wk->scale_y;
        wk->unk_074 = f / (f32) (0x1E - wk->timer2);
    case 1:
        if (wk->timer2 > 0x1E) {
            wk->routine_1 += 1;
            break;
        }
        wk->scale_x = wk->scale_x + wk->unk_070;
        wk->scale_y = wk->scale_y + wk->unk_074;
        break;
    case 2:
        break;
    }
}

void dm09_02_0002(PLW *wk);
void dm09_02_0002(PLW *wk) {
    s8 temp_a1;

    wk->timer2 += 1;
    temp_a1 = wk->routine_0;
    switch (temp_a1) {
    case 0:
        wk->routine_0 += 1;
        wk->disp_on = 1;
        wk->disp_flags |= 6;
        /* fallthrough */
    case 1:
        scale_xy_move02(wk);
        if (wk->timer2 >= 0x32) {
            wk->routine_0 += 1;
            wk->disp_flags |= 0x20;
            wk->alpha = 1.0f;
            wk->unk_078 = (f32) (1.0f / (f32) (0x46 - wk->timer2));
            return;
        }
        break;
    case 2:
        scale_xy_move02(wk);
        if (wk->timer2 >= 0x46) {
            wk->routine_0 += 1;
            wk->disp_on = 0;
            return;
        }
        wk->alpha = wk->alpha - wk->unk_078;
        return;
    case 3:
        Push_work();
        break;
    }
}

static void scale_xy_move02(PLW *wk) {
    s8 t = wk->routine_1;
    f32 f;

    switch (t) {
    case 0:
        if (wk->timer2 < 0x28) {
            break;
        }
        wk->routine_1 = t + 1;
        f = 100.0f - wk->scale_y;
        wk->unk_058 = f / (f32) (0x3C - wk->timer2);
        f = 100.0f - wk->scale_z;
        wk->unk_05C = f / (f32) (0x3C - wk->timer2);
        f = 225.0f - wk->rot_x;
        wk->unk_070 = f / (f32) (0x3C - wk->timer2);
        f = 90.0f - wk->rot_y;
        wk->unk_074 = f / (f32) (0x3C - wk->timer2);
    case 1:
        if (wk->timer2 > 0x3C) {
            wk->routine_1 += 1;
            break;
        }
        wk->scale_y = wk->scale_y + wk->unk_058;
        wk->scale_z = wk->scale_z + wk->unk_05C;
        wk->rot_x = wk->scale_x + wk->unk_070;
        wk->rot_y = wk->scale_y + wk->unk_074;
        break;
    case 2:
        break;
    }
}

typedef struct {
    s8 p0[5];
    s8 state;
    s8 p6[0x18];
    s16 unk_1E;
    s8 p20[0x34];
    f32 unk_54;
    s8 p58[0x8];
    f32 unk_60;
} alp_wk;
static void alp_move03(alp_wk *wk);
typedef struct { f32 r, g, b; } dm09_rgb_t;
extern dm09_rgb_t dm09_02_0003_rgb[];
extern s16 dm09_02_0003_tm[];
void dm09_02_0003(PLW *wk);
void dm09_02_0003(PLW *wk) {
    s8 temp_a1;
    s8 a;
    f32 n;

    wk->timer2 += 1;
    temp_a1 = wk->routine_0;
    switch (temp_a1) {
    case 0:
        wk->routine_0 = temp_a1 + 1;
        wk->step = 0;
        wk->routine_2 = 0;
        wk->routine_1 = 0;
        wk->unk_022 = 0;
        /* fallthrough */
    case 1:
        alp_move03((void *)wk);
        if (wk->timer2 >= dm09_02_0003_tm[wk->unk_022]) {
            wk->unk_022 = wk->unk_022 + 1;
            a = wk->unk_022;
            if (a >= 7) {
                wk->routine_0 += 1;
                wk->disp_on = 0;
                break;
            }
            n = dm09_02_0003_rgb[a].r - wk->color_r;
            wk->unk_070 = n / (f32)(dm09_02_0003_tm[a] - wk->timer2);
            a = wk->unk_022;
            n = dm09_02_0003_rgb[a].g - wk->color_g;
            wk->unk_074 = n / (f32)(dm09_02_0003_tm[a] - wk->timer2);
            a = wk->unk_022;
            n = dm09_02_0003_rgb[a].b - wk->color_b;
            wk->unk_078 = n / (f32)(dm09_02_0003_tm[a] - wk->timer2);
            break;
        }
        wk->color_r = wk->color_r + wk->unk_070;
        wk->color_g = wk->color_g + wk->unk_074;
        wk->color_b = wk->color_b + wk->unk_078;
        break;
    case 2:
        Push_work(wk);
        break;
    }
}

static void alp_move03(alp_wk *wk) {
    switch (wk->state) {
    case 0:
        if (wk->unk_1E >= 0x32) {
            f32 f;
            wk->state++;
            f = wk->unk_60;
            wk->unk_54 = -f / (f32)(0xF0 - wk->unk_1E);
        }
        break;
    case 1:
        if (wk->unk_1E >= 0xF0) {
            wk->state++;
            break;
        }
        wk->unk_60 = wk->unk_60 + wk->unk_54;
        break;
    case 2:
        break;
    }
}

struct vec3 { f32 x, y, z; };
extern u8 model_work[];
extern struct vec3 akebono_init_ang[];
extern struct vec3 akebono_init_pos[];
extern struct vec3 akebono_init_scl[];
void dm09_akebono_set(PLW *wk);
void dm09_akebono_set(PLW *wk) {
    s8 i;
    struct vec3 *p = akebono_init_pos;
    struct vec3 *s = akebono_init_scl;
    struct vec3 *a = akebono_init_ang;
    for (i = 0; i < 3; i++) {
        u8 *w = (u8 *)Pull_work(0, 5, 0);
        if (w == 0) return;
        *(void **)(w + 0x10) = (void *)dm09_02_move;
        w[2] = 0;
        *(struct vec3 *)(w + 0x30) = *p;
        *(struct vec3 *)(w + 0x48) = *s;
        p++; s++;
        *(struct vec3 *)(w + 0x7C) = *a;
        w[0x23] = i;
        *(s32 *)(w + 0x28) = 0x11;
        *(s32 *)(w + 0x48) = 0x3F800000;
        *(s32 *)(w + 0x4C) = 0x3F800000;
        *(s16 *)(w + 0x1C) = 0;
        *(s16 *)(w + 0x1E) = 0;
        *(s32 *)(w + 0x90) = i + 0x31;
        a++;
        *(s16 *)(w + 0x88) = *(s16 *)(w + 0x90);
        *(void **)(w + 0x2C) = model_work + 0x60;
    }
}

void dm09_akebono_set2();
void dm09_akebono_set2(PLW *wk) {
    PLW *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 5, 0));
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))dm09_02_move;
        temp_v0->disp_on = 1;
        temp_v0->disp_flags = 0x10420;
        temp_v0->pos3d_x_bits = 0;
        temp_v0->pos3d_y_bits = 0;
        temp_v0->pos3d_z_bits = 0x42DC0000;
        temp_v0->unk_023 = 3;
        temp_v0->timer = 0;
        temp_v0->timer2 = 0;
        temp_v0->alpha_bits = 0x3F666666;
        temp_v0->color_r_bits = 0;
        temp_v0->color_g_bits = 0;
        temp_v0->color_b_bits = 0;
    }
}
