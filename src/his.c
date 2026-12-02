#include "common.h"
#include "plw.h"
extern void (*his_mode_move_jp__144[])();
static void his_mode_move();
static void history_op_set01(void);
#include "m2c.h"
static void history_op_set00(void);
static void history_op_set02(void);

static void history_op_set01(void);
extern s16 op_free;
extern s8 his_lever;
extern s8 op_his_clear;
void history_option_move(void);
void history_option_move(void) {
    s32 s0;

    switch (M2C_FIELD(Sys, s8 *, 6)) {
    case 0:
        M2C_FIELD(Sys, s8 *, 6) += 1;
        cs_option_init_sub();
        nfInit(0);
        load(0x2C);
        load(7);
        op_free = 0;
        M2C_FIELD(Sys, s16 *, 0xA) = 0;
        M2C_FIELD(Sys, s16 *, 0x10) = 0;
        break;
    case 1:
        if (LoadBusyCheck() != 0) {
            break;
        }
        M2C_FIELD(Sys, s8 *, 6) += 1;
        sel_item00_set();
    case 2:
        M2C_FIELD(Sys, s8 *, 6) += 1;
        option_set_common_sub();
        M2C_FIELD(Sys, s16 *, 8) = 0x14;
        M2C_FIELD(Sys, s16 *, 0xE) = 0;
        M2C_FIELD(Sys, s16 *, 0xA) = M2C_FIELD(Sys, s16 *, 0xA) % 3;
        M2C_FIELD(Sys, s16 *, 0x10) = M2C_FIELD(Sys, s16 *, 0x10) & 1;
        op_free = op_free % 3;
        history_op_set00();
        screen_fade_set(-1, M2C_FIELD(Sys, s16 *, 8), 0);
        return;
    case 3:
        M2C_FIELD(Sys, s16 *, 8) -= 1;
        if (M2C_FIELD(Sys, s16 *, 8) > 0) {
            break;
        }
        M2C_FIELD(Sys, s8 *, 6) += 1;
        break;
    case 4:
        if (shot_ok_ck() != 0) {
            switch (M2C_FIELD(Sys, s16 *, 0xC)) {
            case 4:
                M2C_FIELD(Sys, s8 *, 6) = 0xA;
                break;
            case 3:
                M2C_FIELD(Sys, s16 *, 0x12) = 1;
                history_op_set01();
                M2C_FIELD(Sys, s16 *, 8) = 0;
                M2C_FIELD(Sys, s8 *, 6) = 8;
                break;
            default:
                M2C_FIELD(Sys, s16 *, 8) = 0x14;
                screen_fade_set(-1, M2C_FIELD(Sys, s16 *, 8), 1);
                M2C_FIELD(Sys, s8 *, 6) = 5;
                his_rank_init();
                break;
            }
            return;
        } else if (M2C_FIELD(Sys, s16 *, 8) == 0) {
            if (shot_ng_ck_no_snd() != 0) {
                if (M2C_FIELD(Sys, s16 *, 0xC) != 4) {
                    M2C_FIELD(Sys, s16 *, 8) = 8;
                    M2C_FIELD(Sys, s16 *, 0xC) = 4;
                    cs_snd_can(0);
                }
            } else {
                s0 = op_swdata() & 0xFFFF;
                if (s0 & 3) {
                    M2C_FIELD(Sys, s16 *, 8) = 8;
                    cs_snd_cur(0);
                    if (s0 & 1) {
                        M2C_FIELD(Sys, s16 *, 0xC) -= 1;
                    }
                    if (s0 & 2) {
                        M2C_FIELD(Sys, s16 *, 0xC) += 1;
                    }
                    M2C_FIELD(Sys, s16 *, 0xC) = (M2C_FIELD(Sys, s16 *, 0xC) + 5) % 5;
                } else if (s0 & 0xC) {
                    switch (M2C_FIELD(Sys, s16 *, 0xC)) {
                    case 0:
                        cs_snd_cur2(0);
                        if (s0 & 4) {
                            M2C_FIELD(Sys, s16 *, 0xA) += 1;
                            his_lever = 1;
                        }
                        if (s0 & 8) {
                            M2C_FIELD(Sys, s16 *, 0xA) -= 1;
                            his_lever = 2;
                        }
                        M2C_FIELD(Sys, s16 *, 0xA) = (M2C_FIELD(Sys, s16 *, 0xA) + 3) % 3;
                        break;
                    case 2:
                        cs_snd_cur2(0);
                        if (s0 & 4) {
                            M2C_FIELD(Sys, s16 *, 0x10) -= 1;
                            his_lever = 1;
                        }
                        if (s0 & 8) {
                            M2C_FIELD(Sys, s16 *, 0x10) += 1;
                            his_lever = 2;
                        }
                        M2C_FIELD(Sys, s16 *, 0x10) = M2C_FIELD(Sys, s16 *, 0x10) & 1;
                        break;
                    case 1:
                        cs_snd_cur2(0);
                        if (s0 & 4) {
                            op_free += 1;
                            his_lever = 1;
                        }
                        if (s0 & 8) {
                            op_free -= 1;
                            his_lever = 2;
                        }
                        op_free = (op_free + 3) % 3;
                        break;
                    default:
                        break;
                    }
                } else {
                    his_lever = 0;
                }
            }
        } else {
            M2C_FIELD(Sys, s16 *, 8) -= 1;
        }
        break;
    case 5:
        M2C_FIELD(Sys, s16 *, 8) -= 1;
        if (M2C_FIELD(Sys, s16 *, 8) >= 0) {
            break;
        }
        M2C_FIELD(Sys, s8 *, 6) += 1;
        M2C_FIELD(Sys, s16 *, 8) = 0x14;
        screen_fade_set(-1, M2C_FIELD(Sys, s16 *, 8), 0);
        his_rank_move();
        M2C_FIELD(Sys, s16 *, 0xE) = 1;
        break;
    case 6:
        M2C_FIELD(Sys, s8 *, 6) += 1;
        M2C_FIELD(Sys, s16 *, 0xE) = 0;
        history_op_set02();
    case 7:
        M2C_FIELD(Sys, s16 *, 8) -= 1;
        his_rank_move();
        if (M2C_FIELD(Sys, s16 *, 8) > 0) {
            break;
        }
        M2C_FIELD(Sys, s8 *, 6) += 1;
    case 8:
        switch (M2C_FIELD(Sys, s16 *, 0xC)) {
        case 0:
        case 1:
        case 2:
            his_rank_move();
            if (shot_ng_ck() != 0) {
                cs_snd_can(0);
                M2C_FIELD(Sys, s8 *, 6) = 9;
                M2C_FIELD(Sys, s16 *, 8) = 0x14;
                screen_fade_set(-1, M2C_FIELD(Sys, s16 *, 8), 1);
            }
            break;
        case 3:
            if (shot_ng_ck() != 0) {
                M2C_FIELD(Sys, s8 *, 6) = 4;
            } else if (shot_ok_ck() != 0) {
                if (M2C_FIELD(Sys, s16 *, 0x12) != 0) {
                    M2C_FIELD(Sys, s8 *, 6) = 4;
                } else {
                    Rank_work_init();
                    op_his_clear = 1;
                    M2C_FIELD(Sys, s8 *, 6) = 4;
                }
            } else {
                s0 = op_swdata() & 0xFFFF;
                if (s0 & 0xC) {
                    cs_snd_cur2(0);
                    if (s0 & 4) {
                        M2C_FIELD(Sys, s16 *, 0x12) -= 1;
                    }
                    if (s0 & 8) {
                        M2C_FIELD(Sys, s16 *, 0x12) += 1;
                    }
                    M2C_FIELD(Sys, s16 *, 0x12) = M2C_FIELD(Sys, s16 *, 0x12) & 1;
                }
            }
            break;
        default:
            break;
        }
        break;
    case 9:
        M2C_FIELD(Sys, s16 *, 8) -= 1;
        if (M2C_FIELD(Sys, s16 *, 8) < 0) {
            M2C_FIELD(Sys, s16 *, 0xE) = 1;
            M2C_FIELD(Sys, s8 *, 6) = 2;
        }
        his_rank_move();
        break;
    case 10:
        M2C_FIELD(Sys, s8 *, 6) += 1;
        M2C_FIELD(Sys, s16 *, 8) = 0x15;
        screen_fade_set(-1, 0x14, 1);
        break;
    case 11:
        M2C_FIELD(Sys, s16 *, 8) -= 1;
        if (M2C_FIELD(Sys, s16 *, 8) > 0) {
            break;
        }
        option_menu_return();
        break;
    }
}

static void his_mode_move(void *arg0) {
    his_mode_move_jp__144[M2C_FIELD(arg0, s8 *, 0x23)]();
}

s32 op_dead_check(s32);
void his_model_000();
void his_model_000(s32 a0) {
    struct { s8 p[0x2]; s8 v; } *fa_a0_2;
    struct { s8 p[0x4]; s8 v; } *fa_a0_4;
    s8 temp_a1;

    fa_a0_4 = (void *)a0;
    fa_a0_2 = (void *)a0;
    temp_a1 = fa_a0_4->v;
    switch (temp_a1) {                              /* irregular */
    case 0x0:
        fa_a0_4->v = (s8) (temp_a1 + 1);
        fa_a0_2->v = 1;
        /* fallthrough */
    case 0x1:
        op_dead_check(a0);
        break;
    case 0x63:
        Push_work();
        break;
    }
}

extern u8 his_model_001_pos[];
void his_model_001(PLW *arg0);
void his_model_001(PLW *arg0) {
    s32 uninit_v0;
    s8 temp_a1;

    temp_a1 = arg0->routine_0;
    switch (temp_a1) {                              /* irregular */
    case 0x0:
        arg0->routine_0 = (s8) (temp_a1 + 1);
        arg0->disp_on = 1;
        arg0->unk_020 = (s8) Sys->unk_000[0xC];
        arg0->pos3d_y = *(f32 *)((u8 *)his_model_001_pos + (M2C_FIELD(Sys, s16 *, 0xC) * 4));
        /* fallthrough */
    case 0x1:
        if ((op_dead_check((s32) arg0) == 0) && (arg0->unk_020 != M2C_FIELD(Sys, s16 *, 0xC))) {
            arg0->routine_0 = (s8) (arg0->routine_0 + 1);
            arg0->timer = 6;
            arg0->unk_020 = (s8) Sys->unk_000[0xC];
            break;
        }
        break;
    case 0x2:
        if (op_dead_check((s32) arg0) == 0) {
            arg0->timer = (s16) (arg0->timer - 1);
            if (arg0->timer <= 0) {
                arg0->routine_0 = 1;
                arg0->pos3d_y = *(f32 *)((u8 *)his_model_001_pos + (M2C_FIELD(Sys, s16 *, 0xC) * 4));
                break;
            }
        }
        break;
    case 0x63:
        Push_work(arg0);
        break;
    }
}

extern u8 his_model_002_pos[];
void his_model_002(PLW *arg0);
void his_model_002(PLW *arg0) {
    s32 uninit_v0;
    s8 temp_a1;
    f32 num;

    temp_a1 = arg0->routine_0;
    switch (temp_a1) {                              /* irregular */
    case 0x0:
        arg0->routine_0 = (s8) (temp_a1 + 1);
        arg0->disp_on = 1;
        arg0->disp_flags = (s32) (arg0->disp_flags | 6);
        arg0->rot_x = 360.0f;
        arg0->rot_y = 360.0f;
        arg0->timer = 0xA;
        num = arg0->rot_x;
        arg0->unk_070 = num / (f32)arg0->timer;
        num = arg0->rot_y;
        arg0->unk_074 = num / (f32)arg0->timer;
        arg0->pos3d_x = 50.0f;
        arg0->pos3d_y = 30.0f;
        arg0->pos3d_z = 150.0f;
        arg0->unk_054 = -730.0f;
        arg0->unk_058 = *(f32 *)((u8 *)his_model_002_pos + (M2C_FIELD(Sys, s16 *, 0xC) * 4));
        arg0->unk_05C = -880.0f;
        arg0->unk_054 = (f32) ((arg0->unk_054 - arg0->pos3d_x) / (f32) arg0->timer);
        arg0->unk_058 = (f32) ((arg0->unk_058 - arg0->pos3d_y) / (f32) arg0->timer);
        arg0->unk_05C = (f32) ((arg0->unk_05C - arg0->pos3d_z) / (f32) arg0->timer);
        /* fallthrough */
    case 0x1:
        if (op_dead_check((s32) arg0) == 0) {
            arg0->timer = (s16) (arg0->timer - 1);
            if (arg0->timer <= 0) {
                arg0->routine_0 = (s8) (arg0->routine_0 + 1);
                arg0->rot_y = 0.0f;
                arg0->rot_x = 0.0f;
                arg0->timer2 = 0;
                arg0->pos3d_x = -730.0f;
                arg0->pos3d_z = -880.0f;
                break;
            }
            arg0->rot_x = (f32) (arg0->rot_x - arg0->unk_070);
            arg0->rot_y = (f32) (arg0->rot_y - arg0->unk_074);
            arg0->pos3d_x = (f32) (arg0->pos3d_x + arg0->unk_054);
            arg0->pos3d_y = (f32) (arg0->pos3d_y + arg0->unk_058);
            arg0->pos3d_z = (f32) (arg0->pos3d_z + arg0->unk_05C);
            break;
        }
        break;
    case 0x2:
        if (op_dead_check((s32) arg0) == 0) {
            arg0->timer2 = (s16) (arg0->timer2 + 4);
            if ((s16)(arg0->timer2 + 0) > 0x168) {
                arg0->timer2 = 0;
            }
            arg0->rot_x = (f32) (arg0->timer2 * 2);
            arg0->rot_y = (f32) arg0->timer2;
            arg0->pos3d_y = *(f32 *)((u8 *)his_model_002_pos + (M2C_FIELD(Sys, s16 *, 0xC) * 4));
            break;
        }
        break;
    case 0x63:
        Push_work(arg0);
        break;
    }
}

typedef struct {
    f32 f[4];
} Color4f;
extern Color4f op_argb_tbl[];
void his_model_003(PLW *arg0);
void his_model_003(PLW *arg0) {
    s8 temp_a1;

    temp_a1 = arg0->routine_0;
    switch (temp_a1) {                              /* irregular */
    case 0x0:
        arg0->routine_0 = (s8) (temp_a1 + 1);
        arg0->disp_on = 1;
        arg0->unk_020 = (s8) Sys->unk_000[0xC];
        if (arg0->unk_022 == M2C_FIELD(Sys, s16 *, 0xC)) {
            *(Color4f *)((u8 *)arg0 + 0x60) = op_argb_tbl[7];
        } else {
            *(Color4f *)((u8 *)arg0 + 0x60) = op_argb_tbl[5];
        }
        /* fallthrough */
    case 0x1:
        if (op_dead_check((s32) arg0) == 0) {
            if (arg0->unk_020 != M2C_FIELD(Sys, s16 *, 0xC)) {
                arg0->routine_0 = (s8) (arg0->routine_0 + 1);
                arg0->timer = 6;
                arg0->unk_020 = (s8) Sys->unk_000[0xC];
                break;
            }
        }
        break;
    case 0x2:
        if (op_dead_check((s32) arg0) == 0) {
            arg0->timer = (s16) (arg0->timer - 1);
            if (arg0->timer <= 0) {
                arg0->routine_0 = 1;
                if (arg0->unk_022 == M2C_FIELD(Sys, s16 *, 0xC)) {
                    *(Color4f *)((u8 *)arg0 + 0x60) = op_argb_tbl[7];
                } else {
                    *(Color4f *)((u8 *)arg0 + 0x60) = op_argb_tbl[5];
                }
                break;
            }
        }
        break;
    case 0x63:
        Push_work(arg0);
        break;
    }
}

extern u8 model_work[];
static void his_model_004_sub(PLW *arg0);
static void his_model_004_sub(PLW *arg0) {
    s32 t;

    if (arg0->unk_022 == M2C_FIELD(Sys, s16 *, 0xC)) {
        *(Color4f *)((u8 *)arg0 + 0x60) = op_argb_tbl[6];
    } else {
        *(Color4f *)((u8 *)arg0 + 0x60) = op_argb_tbl[8];
    }
    switch (arg0->unk_022) {
    case 0:
        t = M2C_FIELD(Sys, s16 *, 0xA);
        arg0->model_id = *(s16 *)&arg0->vel_x + t;
        arg0->model = model_work + 0x40;
        break;
    case 1:
        t = op_free;
        arg0->model_id = *(s16 *)&arg0->vel_x + t;
        arg0->model = model_work + 0x40;
        break;
    case 2:
        t = M2C_FIELD(Sys, s16 *, 0x10);
        arg0->model_id = *(s16 *)&arg0->vel_x + t;
        arg0->model = model_work + 0x40;
        break;
    }
}

void his_model_004(PLW *arg0);
void his_model_004(PLW *arg0) {
    switch (arg0->routine_0) {
    case 0:
        arg0->routine_0 += 1;
        arg0->disp_on = 1;
        arg0->unk_021 = Sys->unk_000[0xC];
        arg0->routine_1 = 0;
        arg0->pos3d_y = arg0->unk_020 * -0x82;
        /* fallthrough */
    case 1:
        if (op_dead_check((s32)arg0) == 0) {
            if ((u8)arg0->unk_021 != (u8)Sys->unk_000[0xC]) {
                arg0->routine_0 += 1;
                arg0->timer = 6;
                arg0->unk_021 = Sys->unk_000[0xC];
            } else {
                his_model_004_sub(arg0);
            }
        }
        break;
    case 2:
        if (op_dead_check((s32)arg0) == 0) {
            arg0->timer -= 1;
            if (arg0->timer <= 0) {
                arg0->routine_0 = 1;
                arg0->routine_1 = 0;
                his_model_004_sub(arg0);
            }
        }
        break;
    case 0x63:
        Push_work();
        break;
    }
}

extern s8 his_lever;
static void his_model_005_sub(PLW *arg0);
static void his_model_005_sub(PLW *arg0) {
    if (M2C_FIELD(Sys, s16 *, 0xC) == arg0->unk_020) {
        arg0->disp_on = 1;
        switch (his_lever) {
        case 1:
            if (arg0->unk_022 == 0) {
                arg0->timer = 6;
            }
            break;
        case 2:
            if (arg0->unk_022 != 0) {
                arg0->timer = 6;
            }
            break;
        }
        if (arg0->timer != 0) {
            arg0->timer -= 1;
            *(Color4f *)&arg0->alpha = op_argb_tbl[6];
        } else {
            *(Color4f *)&arg0->alpha = op_argb_tbl[10];
        }
    } else {
        arg0->disp_on = 0;
        arg0->timer = 0;
        *(Color4f *)&arg0->alpha = op_argb_tbl[5];
    }
}

static void his_model_005_sub(PLW *arg0);
void his_model_005(PLW *arg0);
void his_model_005(PLW *arg0) {
    switch (arg0->routine_0) {
    case 0:
        arg0->routine_0 += 1;
        arg0->disp_on = 0;
        arg0->timer = 0;
        arg0->unk_021 = M2C_FIELD(Sys, s16 *, 0xC);
        /* fallthrough */
    case 1:
        if (op_dead_check((s32)arg0) == 0) {
            if (arg0->unk_021 != M2C_FIELD(Sys, s16 *, 0xC)) {
                arg0->routine_0 += 1;
                arg0->timer = 6;
                arg0->unk_021 = M2C_FIELD(Sys, s16 *, 0xC);
            } else {
                his_model_005_sub(arg0);
            }
        }
        break;
    case 2:
        if (op_dead_check((s32)arg0) == 0) {
            arg0->timer -= 1;
            if (arg0->timer <= 0) {
                arg0->routine_0 = 1;
            }
        }
        break;
    case 0x63:
        Push_work();
        break;
    }
}

void gfDisp_yu(f32 x, s32 col, f32 y, void *str);
void nfSetColor(s32);
void yes_no_disp_yu(s32, s32);
extern char *his_data_clr_mes;
void his_model_006(PLW *arg0);
void his_model_006(PLW *arg0) {
    char buf[0x48];

    switch (arg0->routine_0) {
    case 0:
        arg0->routine_0 += 1;
        arg0->disp_on = 1;
        /* fallthrough */
    case 1:
        if (Sys->unk_000[6] != 8) {
            arg0->routine_0 = 0x63;
            arg0->disp_on = 0;
            break;
        }
        nfSetColor(0);
        strcpy(buf, *(char **)((u8 *)&his_data_clr_mes));
        gfDisp_yu((f32)(0x140U - ((u32)strlen(buf) / 2) * 10), 0, 320.0f, buf);
        yes_no_disp_yu(Sys->unk_000[0x12], 0x15E);
        break;
    case 0x63:
        Push_work();
        break;
    }
}

struct vec3f_007 { f32 x, y, z; };
extern u16 Psw[];
void arrow_flash_move(PLW *, s32);
s32 hr_scr_ok_check(s32);
void his_model_007(s32 a0);
void his_model_007(s32 a0) {
    PLW *arg0 = (PLW *)a0;
    u16 sw;
    s8 temp_a1;

    temp_a1 = arg0->routine_0;
    switch (temp_a1) {
    case 0:
        arg0->routine_0 = temp_a1 + 1;
        arg0->disp_on = 1;
        arg0->routine_1 = 0;
        *(struct vec3f_007 *)&arg0->unk_054_bits = *(struct vec3f_007 *)&arg0->pos3d_x;
        /* fallthrough */
    case 1:
        if (arg0->unk_022 != 0) {
            if (Sys->unk_000[0x2D] & 1) {
                sw = Psw[0];
            } else {
                sw = Psw[0xA];
            }
            if ((((sw & 1) && (arg0->unk_020 == 0)) || ((sw & 2) && (arg0->unk_020 == 1))) && (hr_scr_ok_check(arg0->unk_020) != 0)) {
                arg0->step = 0;
            } else {
                arg0->step = 1;
            }
            arrow_flash_move(arg0, arg0->unk_020);
        } else {
            arg0->disp_on = hr_scr_ok_check(arg0->unk_020);
        }
        op_dead_check(a0);
        break;
    case 0x63:
        Push_work(arg0);
        break;
    }
}

typedef struct { s32 id; s8 b; s8 c; } HisSet00Ent;
extern HisSet00Ent history_set00_tbl[2];
extern HisSet00Ent history_set00_tbl2[5];
extern HisSet00Ent history_set00_tbl3[3];
static void history_op_set00(void) {
    typedef struct { f32 x, y, z; } HisPos3;
    extern HisPos3 op_p3_tbl[];
    PLW *wk;
    s32 i;
    HisSet00Ent *p;
    s32 j;
    s32 y;
    s32 k;
    f32 one;

    p = history_set00_tbl;
    for (i = 0; i < sizeof(history_set00_tbl) / sizeof(HisSet00Ent); p++, i++) {
        wk = (PLW *)Pull_work(0, 3, 0);
        if (wk == 0) {
            return;
        }
        wk->move = (void (*)(PLW *))his_mode_move;
        wk->disp_flags = 1;
        wk->disp_on = 0;
        wk->vel_x = p->id;
        wk->model_id = *(s16 *)&wk->vel_x;
        wk->model = model_work + 0x40;
        wk->unk_023 = p->b;
        *(HisPos3 *)&wk->pos3d_x = op_p3_tbl[0];
        *(HisPos3 *)((u8 *)wk + 0x7C) = op_p3_tbl[1];
        *(Color4f *)&wk->alpha = op_argb_tbl[p->c];
        if ((one = 1.0f) != wk->color_r || one != wk->color_g || one != wk->color_b) {
            wk->disp_flags |= 0x400;
        }
        if (!(1.0f == wk->alpha)) {
            wk->disp_flags |= 0x20;
        }
        wk->timer = 0;
        wk->timer2 = 0;
        wk->unk_022 = 0;
    }
    p = history_set00_tbl2;
    for (i = 0; i < sizeof(history_set00_tbl2) / sizeof(HisSet00Ent); p++, i++) {
        wk = (PLW *)Pull_work(0, 3, 0);
        if (wk == 0) {
            return;
        }
        wk->move = (void (*)(PLW *))his_mode_move;
        wk->disp_flags = 0x401;
        wk->disp_on = 0;
        wk->vel_x = p->id;
        wk->unk_022 = p->b;
        wk->model_id = *(s16 *)&wk->vel_x;
        wk->model = model_work + 0x40;
        wk->unk_023 = 3;
        *(HisPos3 *)&wk->pos3d_x = op_p3_tbl[0];
        *(HisPos3 *)((u8 *)wk + 0x7C) = op_p3_tbl[1];
        if (wk->unk_022 == M2C_FIELD(Sys, s16 *, 0xC)) {
            *(Color4f *)&wk->alpha = op_argb_tbl[7];
        } else {
            *(Color4f *)&wk->alpha = op_argb_tbl[5];
        }
        wk->timer = 0;
        wk->timer2 = 0;
    }
    p = history_set00_tbl3;
    for (i = 0; i < sizeof(history_set00_tbl3) / sizeof(HisSet00Ent); p++, i++) {
        wk = (PLW *)Pull_work(0, 3, 0);
        if (wk == 0) {
            return;
        }
        wk->move = (void (*)(PLW *))his_mode_move;
        wk->disp_flags = 0x401;
        wk->disp_on = 0;
        wk->vel_x = p->id;
        wk->model_id = *(s16 *)&wk->vel_x;
        wk->model = model_work + 0x40;
        wk->unk_022 = p->b;
        wk->unk_023 = 4;
        wk->unk_020 = i;
        *(HisPos3 *)&wk->pos3d_x = op_p3_tbl[0];
        *(HisPos3 *)((u8 *)wk + 0x7C) = op_p3_tbl[1];
        if (wk->unk_022 == M2C_FIELD(Sys, s16 *, 0xC)) {
            *(Color4f *)&wk->alpha = op_argb_tbl[7];
        } else {
            *(Color4f *)&wk->alpha = op_argb_tbl[5];
        }
        wk->timer = 0;
        wk->timer2 = 0;
    }
    for (j = 0, y = 0; j < 3; j++) {
        for (k = 0; k < 2; k++) {
            wk = (PLW *)Pull_work(0, 3, 0);
            if (wk == 0) {
                return;
            }
            wk->move = (void (*)(PLW *))his_mode_move;
            wk->disp_flags = 0x401;
            wk->disp_on = 0;
            wk->vel_x = k + 0x10;
            wk->model_id = *(s16 *)&wk->vel_x;
            wk->model = model_work + 0x40;
            wk->unk_023 = 5;
            wk->unk_020 = j;
            wk->unk_022 = k;
            *(HisPos3 *)&wk->pos3d_x = op_p3_tbl[0];
            wk->pos3d_y = y;
            *(HisPos3 *)((u8 *)wk + 0x7C) = op_p3_tbl[1];
            *(Color4f *)&wk->alpha = op_argb_tbl[7];
        }
        y -= 0x82;
    }
    option_bg_set(0xC);
}

typedef struct { f32 x, y, z; } HisPos3;
extern u8 model_work[];
extern HisPos3 op_p3_tbl[];
static void history_op_set01(void) {
    PLW *wk;

    wk = (PLW *)Pull_work(0, 3, 0);
    if (wk != 0) {
        wk->move = (void (*)(PLW *))his_mode_move;
        wk->disp_flags = 1;
        wk->disp_on = 0;
        wk->vel_x = 0xB;
        wk->model_id = *(s16 *)&wk->vel_x;
        wk->model = model_work + 0x40;
        wk->unk_023 = 6;
        *(HisPos3 *)&wk->pos3d_x = op_p3_tbl[0];
        *(HisPos3 *)((u8 *)wk + 0x7C) = op_p3_tbl[1];
        *(Color4f *)&wk->alpha = op_argb_tbl[0];
        wk->timer = 0;
        wk->timer2 = 0;
        wk->unk_022 = 0;
    }
}

extern f32 his_op02_y[];
static void history_op_set02(void) {
    PLW *wk;
    s32 i;
    s32 j;

    for (j = 0; j < 2; j++) {
        for (i = 0; i < 2; i++) {
            wk = (PLW *)Pull_work(0, 3, 1);
            if (wk == 0) {
                return;
            }
            wk->move = (void (*)(PLW *))his_mode_move;
            wk->disp_flags = 1;
            wk->disp_on = 0;
            wk->vel_x = i + 0x18;
            wk->model_id = *(s16 *)&wk->vel_x;
            wk->model = model_work + 0x40;
            wk->unk_023 = 7;
            wk->unk_020 = i;
            wk->pos3d_x_bits = 0x40A00000;
            if (i & 1) {
                wk->pos3d_y_bits = 0x42640000;
            } else {
                wk->pos3d_y_bits = 0x42480000;
            }
            wk->unk_022 = j;
            if (wk->unk_022 != 0) {
                wk->pos3d_z_bits = 0x3C23D70A;
            } else {
                wk->pos3d_z_bits = 0;
            }
            *(HisPos3 *)((u8 *)wk + 0x7C) = op_p3_tbl[1];
            *(Color4f *)&wk->alpha = op_argb_tbl[0];
        }
    }
    for (i = 0; i < 5; i++) {
        wk = (PLW *)Pull_work(0, 3, 0);
        if (wk == 0) {
            return;
        }
        wk->move = (void (*)(PLW *))his_mode_move;
        wk->disp_flags = 0x421;
        wk->disp_on = 0;
        wk->vel_x = 0x1D;
        wk->model_id = *(s16 *)&wk->vel_x;
        wk->model = model_work + 0x40;
        wk->unk_023 = 0;
        wk->pos3d_x_bits = 0;
        wk->pos3d_y = his_op02_y[i];
        wk->pos3d_z_bits = 0xC4688000;
        *(HisPos3 *)((u8 *)wk + 0x7C) = op_p3_tbl[1];
        *(Color4f *)&wk->alpha = op_argb_tbl[3];
        wk->timer = 0;
        wk->timer2 = 0;
        wk->unk_022 = 0;
    }
    wk = (PLW *)Pull_work(0, 3, 0);
    if (wk == 0) {
        return;
    }
    wk->move = (void (*)(PLW *))his_mode_move;
    wk->disp_flags = 0x401;
    wk->disp_on = 0;
    wk->vel_x = 3;
    wk->model_id = *(s16 *)&wk->vel_x;
    wk->model = model_work + 0x40;
    wk->unk_023 = 0;
    *(HisPos3 *)&wk->pos3d_x = op_p3_tbl[0];
    *(HisPos3 *)((u8 *)wk + 0x7C) = op_p3_tbl[1];
    *(Color4f *)&wk->alpha = op_argb_tbl[4];
    wk = (PLW *)Pull_work(0, 3, 0);
    if (wk == 0) {
        return;
    }
    wk->move = (void (*)(PLW *))his_mode_move;
    wk->disp_flags = 1;
    wk->disp_on = 0;
    wk->vel_x = 4;
    wk->model_id = *(s16 *)&wk->vel_x;
    wk->model = model_work + 0x40;
    wk->unk_023 = 0;
    *(HisPos3 *)&wk->pos3d_x = op_p3_tbl[0];
    *(HisPos3 *)((u8 *)wk + 0x7C) = op_p3_tbl[1];
    *(Color4f *)&wk->alpha = op_argb_tbl[0];
    if (M2C_FIELD(Sys, s16 *, 0xC) == 2) {
        wk = (PLW *)Pull_work(0, 3, 0);
        if (wk == 0) {
            return;
        }
        wk->move = (void (*)(PLW *))his_mode_move;
        wk->disp_flags = 1;
        wk->disp_on = 0;
        wk->vel_x = 0x17 - M2C_FIELD(Sys, s16 *, 0x10);
        wk->model_id = *(s16 *)&wk->vel_x;
        wk->model = model_work + 0x40;
        wk->unk_023 = 0;
        *(HisPos3 *)&wk->pos3d_x = op_p3_tbl[0];
        *(HisPos3 *)((u8 *)wk + 0x7C) = op_p3_tbl[1];
        *(Color4f *)&wk->alpha = op_argb_tbl[0];
        wk->timer = 0;
        wk->timer2 = 0;
        wk->unk_022 = 0;
        return;
    }
    wk = (PLW *)Pull_work(0, 3, 0);
    if (wk == 0) {
        return;
    }
    wk->move = (void (*)(PLW *))his_mode_move;
    wk->disp_flags = 1;
    wk->disp_on = 0;
    if (M2C_FIELD(Sys, s16 *, 0xC) == 0) {
        wk->vel_x = 0x12;
    } else {
        wk->vel_x = 0x1F;
    }
    wk->model_id = *(s16 *)&wk->vel_x;
    wk->model = model_work + 0x40;
    wk->unk_023 = 0;
    *(HisPos3 *)&wk->pos3d_x = op_p3_tbl[0];
    *(HisPos3 *)((u8 *)wk + 0x7C) = op_p3_tbl[1];
    *(Color4f *)&wk->alpha = op_argb_tbl[0];
    wk->timer = 0;
    wk->timer2 = 0;
    wk->unk_022 = 0;
    wk = (PLW *)Pull_work(0, 3, 0);
    if (wk == 0) {
        return;
    }
    wk->move = (void (*)(PLW *))his_mode_move;
    wk->disp_flags = 1;
    wk->disp_on = 0;
    if (M2C_FIELD(Sys, s16 *, 0xC) == 0) {
        wk->vel_x = M2C_FIELD(Sys, s16 *, 0xA) + 0x13;
    } else {
        wk->vel_x = op_free + 0x13;
    }
    wk->model_id = *(s16 *)&wk->vel_x;
    wk->model = model_work + 0x40;
    wk->unk_023 = 0;
    *(HisPos3 *)&wk->pos3d_x = op_p3_tbl[0];
    *(HisPos3 *)((u8 *)wk + 0x7C) = op_p3_tbl[1];
    *(Color4f *)&wk->alpha = op_argb_tbl[0];
    wk->timer = 0;
    wk->timer2 = 0;
    wk->unk_022 = 0;
}
