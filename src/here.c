#include "common.h"
#include "plw.h"
#include "m2c.h"

extern s8 reload_flag;
extern void (*here_demo_jmp__38[])();

void HereDemoMain(void);
void HereDemoMain(void) {
    reload_flag = 0;
    here_demo_jmp__38[Sys->unk_033[0]]();
}

void here_display_control_set(void);
void here_come_set(PLW *);
void here_demo00(void);
void here_demo00(void) {
    Sys->unk_033[0] += 1;
    Sys->unk_03B[0xE9] = 1;
    M2C_FIELD(Sys, s16 *, 0x48) = 0x3C;
    sdAllSoundOffN();
    LoadReqKill();
    CpSnd_stream_play(0x1A);
    here_display_control_set();
}

void here_demo01(void);
void here_demo01(void) {
    s16 temp_v1;

    temp_v1 = M2C_FIELD(Sys, s16 *, 0x48) - 1;
    M2C_FIELD(Sys, s16 *, 0x48) = temp_v1;
    if ((s16) temp_v1 == 0) {
        Sys->unk_033[0] += 1;
        M2C_FIELD(Sys, s16 *, 0x48) = 0x3E;
        bg_set(0);
        Work_chain_init(0);
        Work_chain_init(1);
        Work_chain_init(2);
        Work_chain_init(3);
        Work_chain_init(4);
        Work_chain_init(5);
        Work_chain_init(6);
        Work_chain_init(7);
        Hitck_init();
        Player_work_init(0);
        Player_work_init(1);
        WorkStackClear();
    }
}

void here_demo02(void);
void here_demo02(void) {
    s16 temp_v1;

    temp_v1 = M2C_FIELD(Sys, s16 *, 0x48) - 1;
    M2C_FIELD(Sys, s16 *, 0x48) = temp_v1;
    if ((s16) temp_v1 == 0) {
        Sys->unk_033[0] += 1;
        M2C_FIELD(Sys, s16 *, 0x48) = 0xA;
    }
}

void here_demo03(void);
void here_demo03(void) {
    s16 temp_v1;

    temp_v1 = M2C_FIELD(Sys, s16 *, 0x48) - 1;
    M2C_FIELD(Sys, s16 *, 0x48) = temp_v1;
    if ((s16) temp_v1 == 0) {
        Sys->unk_033[0] = 4;
        M2C_FIELD(Sys, s16 *, 0x48) = 0xB4;
    }
}

void here_demo05(void);
void here_demo05(void) {
    s16 temp_v1;

    temp_v1 = M2C_FIELD(Sys, s16 *, 0x48) - 1;
    M2C_FIELD(Sys, s16 *, 0x48) = temp_v1;
    if ((s16) temp_v1 == 0) {
        Sys->unk_000[2] = 0;
        Sys->unk_000[3] = 0;
        Sys->unk_000[4] = 0;
        Sys->unk_000[5] = 0;
        Sys->unk_000[6] = 0;
        Sys->unk_000[7] = 0;
        Sys->unk_033[0] = 0;
        Sys->unk_032 = 0;
        Sys->unk_03B[0xE9] = 0;
        Sys->unk_000[0x2E] = 1;
        screen_init();
    }
}

extern s8 reload_flag;
extern char draw_here[];
extern void (*here_demo_jmp__71[])();
s32 CpuHereMain(void);
s32 CpuHereMain(void) {
    reload_flag = 0;
    here_demo_jmp__71[Sys->unk_033[0]]();
    Work_move(8);
    return GameTransSet((s32 *) draw_here);
}

void cpu_here00(void);
void cpu_here00(void) {
    Sys->unk_033[0] += 1;
    Sys->unk_03B[0xE9] = 1;
    M2C_FIELD(Sys, s16 *, 0x48) = 0x3C;
    sdAllSoundOffN();
    CpSnd_stream_play(0x1B);
    here_display_control_set();
}

void cpu_here05(void);
void cpu_here05(void) {
    s16 temp_v1;

    temp_v1 = M2C_FIELD(Sys, s16 *, 0x48) - 1;
    M2C_FIELD(Sys, s16 *, 0x48) = temp_v1;
    if ((s16) temp_v1 == 0) {
        Sys->unk_000[4] = 4;
        Sys->unk_033[0] = 0;
        Sys->unk_032 = 0;
        Sys->unk_03B[0xE9] = 0;
        Sys->unk_000[0x2E] = 1;
        Work_init_all(4);
        screen_init();
    }
}

extern void (*here_work_move_jp__86[])();
static void here_work_move(void *item);
static void here_work_move(void *item) {
    here_work_move_jp__86[*(signed char *)((char *)item + 0x23)]();
}

typedef struct {
    f32 r, g, b, a;
} Color4f_here;
extern Color4f_here here_rgb_tbl;
void here_flash_set(PLW *arg0);

void here_work_0000(PLW *arg0);
void here_work_0000(PLW *arg0) {
    f32 temp_f0;

    switch (arg0->routine_0) {
    case 0:
        arg0->routine_0 += 1;
        arg0->disp_on = 1;
        arg0->timer = 0x3C;
        M2C_FIELD(arg0, f32 *, 0x54) = 0.99f / (f32) arg0->timer;
        /* fallthrough */
    case 1:
        arg0->timer -= 1;
        if (arg0->timer <= 0) {
            arg0->routine_0 += 1;
            arg0->alpha = 0.99f;
            arg0->disp_on = 1;
            arg0->disp_flags = 0x10400;
            arg0->alpha = 1.0f;
            break;
        }
        arg0->alpha = arg0->alpha + M2C_FIELD(arg0, f32 *, 0x54);
        break;
    case 2:
        if (Sys->unk_033[0] >= 3) {
            arg0->routine_0 += 1;
            arg0->timer = 0;
            arg0->timer2 = 2;
        }
        break;
    case 3:
        if (Sys->unk_033[0] != 3) {
            arg0->routine_0 += 1;
            arg0->color_r = 0.0f;
            arg0->color_g = 0.0f;
            arg0->color_b = 0.0f;
            break;
        }
        arg0->timer += 1;
        if (arg0->timer >= arg0->timer2) {
            arg0->timer = 0;
            arg0->color_r -= 1.0f;
            if (arg0->color_r < 0.0f) {
                arg0->color_r = 1.0f;
            }
            temp_f0 = arg0->color_r;
            arg0->color_b = temp_f0;
            arg0->color_g = temp_f0;
        }
        break;
    case 4:
        break;
    }
}

void here_col_chg(PLW *arg0);
extern f32 here_move_tbl_l[];
extern f32 here_move_tbl_r[];
extern s16 here_timer_tbl[];

void here_work_0001(PLW *arg0);
void here_work_0001(PLW *arg0) {
    switch (arg0->routine_0) {
    case 0:
        if (Sys->unk_033[0] >= 2) {
            arg0->routine_0 += 1;
            arg0->disp_on = 1;
            arg0->timer2 = 0;
            arg0->timer = 0;
            arg0->unk_022 = 0;
            arg0->routine_1 = 0;
        } else {
            break;
        }
        /* fallthrough */
    case 1:
        arg0->timer2 += 1;
        here_col_chg(arg0);
        if (arg0->timer2 >= here_timer_tbl[arg0->unk_022]) {
            arg0->unk_022 += 1;
            if (arg0->unk_020 >= 3) {
                M2C_FIELD(arg0, f32 *, 0x74) = (here_move_tbl_r[arg0->unk_022] - M2C_FIELD(arg0, f32 *, 0x80)) / (f32) (here_timer_tbl[arg0->unk_022] - arg0->timer2);
            } else {
                M2C_FIELD(arg0, f32 *, 0x74) = (here_move_tbl_l[arg0->unk_022] - M2C_FIELD(arg0, f32 *, 0x80)) / (f32) (here_timer_tbl[arg0->unk_022] - arg0->timer2);
            }
        }
        if (arg0->timer2 > 0xB3) {
            arg0->routine_0 += 1;
            M2C_FIELD(arg0, f32 *, 0x78) = 0.0f;
        } else {
            f32 tmp = M2C_FIELD(arg0, f32 *, 0x80);
            M2C_FIELD(arg0, f32 *, 0x80) = tmp + M2C_FIELD(arg0, f32 *, 0x74);
        }
        break;
    case 2:
        arg0->timer2 += 1;
        here_col_chg(arg0);
        if (arg0->timer2 >= here_timer_tbl[arg0->unk_022]) {
            s8 idx;
            arg0->unk_022 += 1;
            idx = arg0->unk_022;
            if (idx >= 0xA) {
                arg0->routine_0 += 1;
                arg0->disp_on = 0;
                break;
            }
            if (arg0->unk_020 >= 3) {
                f32 num = here_move_tbl_r[idx] - arg0->pos3d_z;
                M2C_FIELD(arg0, f32 *, 0x78) = num / (f32) (here_timer_tbl[idx] - arg0->timer2);
            } else {
                f32 num = here_move_tbl_l[idx] - arg0->pos3d_z;
                M2C_FIELD(arg0, f32 *, 0x78) = num / (f32) (here_timer_tbl[idx] - arg0->timer2);
            }
        }
        arg0->pos3d_z = arg0->pos3d_z + M2C_FIELD(arg0, f32 *, 0x78);
        break;
    case 3:
        break;
    }
}

void here_col_chg(PLW *arg0) {
    switch (arg0->routine_1) {
    case 0:
        if (arg0->timer2 >= 0x3C) {
            arg0->routine_1 += 1;
            if (arg0->unk_020 == 0) {
                here_flash_set(arg0);
            }
            M2C_FIELD(arg0, f32 *, 0x54) = ((&here_rgb_tbl)[1].g - arg0->color_r) / (f32) (0x3D - arg0->timer2);
            M2C_FIELD(arg0, f32 *, 0x58) = ((&here_rgb_tbl)[1].b - arg0->color_g) / (f32) (0x3D - arg0->timer2);
            M2C_FIELD(arg0, f32 *, 0x5C) = ((&here_rgb_tbl)[1].a - arg0->color_b) / (f32) (0x3D - arg0->timer2);
        } else {
            break;
        }
        /* fallthrough */
    case 1:
        if (arg0->timer2 >= 0x3D) {
            arg0->routine_1 += 1;
            M2C_FIELD(arg0, f32 *, 0x54) = ((&here_rgb_tbl)[2].g - arg0->color_r) / (f32) (0x3E - arg0->timer2);
            M2C_FIELD(arg0, f32 *, 0x58) = ((&here_rgb_tbl)[2].b - arg0->color_g) / (f32) (0x3E - arg0->timer2);
            M2C_FIELD(arg0, f32 *, 0x5C) = ((&here_rgb_tbl)[2].a - arg0->color_b) / (f32) (0x3E - arg0->timer2);
            break;
        }
        arg0->color_r = arg0->color_r + M2C_FIELD(arg0, f32 *, 0x54);
        arg0->color_g = arg0->color_g + M2C_FIELD(arg0, f32 *, 0x58);
        arg0->color_b = arg0->color_b + M2C_FIELD(arg0, f32 *, 0x5C);
        break;
    case 2:
        if (arg0->timer2 > 0x3E) {
            arg0->routine_1 += 1;
        } else {
            arg0->color_r = arg0->color_r + M2C_FIELD(arg0, f32 *, 0x54);
            arg0->color_g = arg0->color_g + M2C_FIELD(arg0, f32 *, 0x58);
            arg0->color_b = arg0->color_b + M2C_FIELD(arg0, f32 *, 0x5C);
        }
        break;
    case 3:
        break;
    }
}

void here_work_0002(PLW *arg0);
void here_work_0002(PLW *arg0) {
    PLW *temp_a3;

    temp_a3 = arg0->owner;
    switch (arg0->routine_0) {
    case 0:
        arg0->routine_0 += 1;
        arg0->disp_on = 1;
        arg0->disp_flags |= 0x20;
        arg0->alpha = 0.0f;
        arg0->timer = 2;
        arg0->unk_070 = 1.0f / (f32) arg0->timer;
        break;
    case 1:
        arg0->timer -= 1;
        if (arg0->timer <= 0) {
            arg0->routine_0 += 1;
            arg0->alpha = 1.0f;
        } else {
            f32 tmp = arg0->alpha;
            arg0->alpha = tmp + arg0->unk_070;
        }
        arg0->pos3d_z = temp_a3->pos3d_z;
        break;
    case 2:
        arg0->pos3d_z = temp_a3->pos3d_z;
        arg0->disp_on = temp_a3->disp_on;
        break;
    }
}

PLW *Pull_work(s32, s32, s32);
void here_display_control_set(void) {
    PLW *temp_v0;

    if ((temp_v0 = Pull_work(0, 8, 1)) != 0) {
        temp_v0->move = (void (*)(PLW *)) here_work_move;
        temp_v0->unk_023 = 0;
        temp_v0->disp_on = 0;
        temp_v0->disp_flags = 0x40421;
        temp_v0->pos3d_z = -2.0f;
        temp_v0->alpha = 0.0f;
        temp_v0->color_r = 0.0f;
        temp_v0->color_g = 0.0f;
        temp_v0->color_b = 0.0f;
        here_come_set(temp_v0);
    }
}

void here_work_move();
extern u8 model_work[];

void here_come_set(PLW *arg0);
void here_come_set(PLW *arg0) {
    PLW *temp_v0;
    s8 var_s0;
    f32 *var_s1;
    extern f32 here_come_pos[];

    var_s1 = here_come_pos;
    for (var_s0 = 0; var_s0 < 7; var_s0++) {
        temp_v0 = (void *)Pull_work(0, 8, 1);
        if (temp_v0 == 0) {
            return;
        }
        temp_v0->move = (void (*)(PLW *)) here_work_move;
        temp_v0->disp_on = 0;
        temp_v0->unk_020 = 0;
        temp_v0->unk_023 = 1;
        temp_v0->unk_022 = 0;
        temp_v0->disp_flags = 0x405;
        temp_v0->vel_x = var_s0;
        temp_v0->model_id = temp_v0->vel_x;
        temp_v0->model = model_work + 0x80;
        temp_v0->unk_020 = var_s0;
        temp_v0->pos3d_x = 0.0f;
        temp_v0->pos3d_y = 0.0f;
        temp_v0->pos3d_z = 0.0f;
        temp_v0->rot_x = 0.0f;
        temp_v0->rot_y = *var_s1++;
        temp_v0->unk_058 = 0.0f;
        temp_v0->rot_z = 0.0f;
        *(Color4f_here *)&temp_v0->alpha = here_rgb_tbl;
        temp_v0->owner = arg0;
    }
}

void here_flash_set(PLW *arg0) {
    PLW *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 8, 1));
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *)) here_work_move;
        temp_v0->disp_on = 0;
        temp_v0->unk_020 = 0;
        temp_v0->unk_023 = 2;
        temp_v0->unk_022 = 0;
        temp_v0->disp_flags = 0x401;
        temp_v0->vel_x = 7;
        temp_v0->model_id = (s16) M2C_FIELD(temp_v0, s32 *, 0x90);
        temp_v0->model = model_work + 0x80;
        temp_v0->pos3d_x = 0.0f;
        temp_v0->pos3d_y = 0.0f;
        temp_v0->pos3d_z = 0.0f;
        *(Color4f_here *)&temp_v0->alpha = here_rgb_tbl;
        temp_v0->owner = arg0;
    }
}
