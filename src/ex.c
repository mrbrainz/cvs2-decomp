#include "common.h"
#include "plw.h"
extern void (*ex_mode_move_jp__133[])();
static void ex_mode_move();
#include "m2c.h"

void arrow_flash_move(PLW *arg0, s32 arg1);
void arrow_flash_move(PLW *arg0, s32 arg1) {
    f32 var_f0;
    s8 temp_a2;

    temp_a2 = arg0->routine_1;
    switch (temp_a2) {
    case 0:
        if (arg0->step != 0) {
            arg0->disp_on = 0;
            break;
        }
        arg0->routine_1 = temp_a2 + 1;
    case 1:
        arg0->routine_1 += 1;
        arg0->timer = 0x28;
        arg0->disp_on = 1;
        arg0->disp_flags |= 0x20;
        arg0->alpha = 1.0f;
        arg0->unk_074 = 3.0f / (f32) arg0->timer;
        arg0->unk_078 = 1.0f / (f32) arg0->timer;
    case 2:
        arg0->timer -= 1;
        if (arg0->timer == 0) {
            if (arg0->step != 0) {
                arg0->routine_1 += 1;
            } else {
                arg0->timer = 0x28;
                arg0->pos3d_y = arg0->unk_058;
                arg0->alpha = 1.0f;
            }
        }
        if (arg1 != 0) {
            arg0->pos3d_y = arg0->pos3d_y - arg0->unk_074;
        } else {
            arg0->pos3d_y = arg0->pos3d_y + arg0->unk_074;
        }
        arg0->alpha = arg0->alpha - arg0->unk_078;
        break;
    case 3:
        if (arg0->step == 0) {
            arg0->routine_1 = 1;
        } else {
            arg0->disp_on = 0;
        }
        arg0->pos3d_y = arg0->unk_058;
        break;
    }
}

void arrow_flash_move2(PLW *arg0, s32 arg1);
void arrow_flash_move2(PLW *arg0, s32 arg1) {
    f32 var_f0;
    s8 temp_a2;

    temp_a2 = arg0->routine_1;
    switch (temp_a2) {
    case 0:
        if (arg0->step != 0) {
            arg0->disp_on = 0;
            break;
        }
        arg0->routine_1 = temp_a2 + 1;
    case 1:
        arg0->routine_1 += 1;
        arg0->timer = 0x28;
        arg0->disp_on = 1;
        arg0->disp_flags |= 0x20;
        arg0->alpha = 1.0f;
        arg0->unk_070 = 3.0f / (f32) arg0->timer;
        arg0->unk_078 = 1.0f / (f32) arg0->timer;
    case 2:
        arg0->timer -= 1;
        if (arg0->timer == 0) {
            if (arg0->step != 0) {
                arg0->routine_1 += 1;
            } else {
                arg0->timer = 0x28;
                arg0->pos3d_x = arg0->unk_054;
                arg0->alpha = 1.0f;
            }
        }
        if (arg1 == 0) {
            arg0->pos3d_x = arg0->pos3d_x - arg0->unk_070;
        } else {
            arg0->pos3d_x = arg0->pos3d_x + arg0->unk_070;
        }
        arg0->alpha = arg0->alpha - arg0->unk_078;
        break;
    case 3:
        if (arg0->step == 0) {
            arg0->routine_1 = 1;
        } else {
            arg0->disp_on = 0;
        }
        arg0->pos3d_x = arg0->unk_054;
        break;
    }
}

static void restore_extra_option();
static s32 exop_gurad_sub(s8 arg0);
static s32 exop_gc_sub(s8 arg0);
static s32 exop_gauge_sub(s8 arg0);
extern s8 extra_option_buff[];
extern CS_OPTION_WORK CS_Option_Work;
extern s8 D_0046A699[];
extern s8 option_init_tbl[];
static void extra_op_set00(void);
extern s8 extra_option_max[];
u16 op_swdata(void);
void extra_option_move(void);
void extra_option_move(void) {
#pragma divbyzerocheck on
    s32 sw;
    s8 *p;

    switch (Sys->unk_000[6]) {
    case 0:
        Sys->unk_000[6] += 1;
        cs_option_init_sub();
        load(0x2B);
        load(7);
        return;
    case 1:
        if (LoadBusyCheck() == 0) {
            Sys->unk_000[6] += 1;
            M2C_FIELD(Sys, s16 *, 0x10) = 0x14;
            M2C_FIELD(Sys, s16 *, 0xE) = 0;
            M2C_FIELD(Sys, s16 *, 0xA) = 0;
            option_set_common();
            extra_op_set00();
            extra_option_buff[0] = exop_gauge_sub(CS_Option_Work.unk_40[4]);
            extra_option_buff[1] = exop_gauge_sub(CS_Option_Work.unk_40[5]);
            extra_option_buff[2] = exop_gurad_sub(CS_Option_Work.unk_40[6]);
            extra_option_buff[3] = exop_gurad_sub(CS_Option_Work.unk_40[7]);
            extra_option_buff[4] = CS_Option_Work.unk_40[8];
            extra_option_buff[5] = CS_Option_Work.unk_40[9];
            extra_option_buff[6] = exop_gc_sub(CS_Option_Work.unk_40[0xA]);
            extra_option_buff[7] = exop_gc_sub(CS_Option_Work.unk_40[0xB]);
            extra_option_buff[8] = CS_Option_Work.unk_40[0xC];
            D_0046A699[0] = CS_Option_Work.unk_40[0xD];
            screen_fade_set(-1, M2C_FIELD(Sys, s16 *, 0x10), 0);
        }
        break;
    case 2:
        M2C_FIELD(Sys, s16 *, 0x10) -= 1;
        if (M2C_FIELD(Sys, s16 *, 0x10) <= 0) {
            Sys->unk_000[6] += 1;
        }
        break;
    case 3:
        if (shot_ok_ck_no_snd() != 0) {
            if (M2C_FIELD(Sys, s16 *, 0xC) == 0xB) {
                cs_snd_ok(0);
                restore_extra_option();
                Sys->unk_000[6] = 4;
                return;
            }
            if (M2C_FIELD(Sys, s16 *, 0xC) == 0xA) {
                cs_snd_ok(0);
                extra_option_buff[0] = option_init_tbl[0x44];
                extra_option_buff[1] = option_init_tbl[0x45];
                extra_option_buff[2] = option_init_tbl[0x46];
                extra_option_buff[3] = option_init_tbl[0x47];
                extra_option_buff[4] = option_init_tbl[0x48];
                extra_option_buff[5] = option_init_tbl[0x49];
                extra_option_buff[6] = option_init_tbl[0x4A];
                extra_option_buff[7] = option_init_tbl[0x4B];
                extra_option_buff[8] = option_init_tbl[0x4C];
                D_0046A699[0] = option_init_tbl[0x4D];
                restore_extra_option();
                break;
            }
        }
        if (M2C_FIELD(Sys, s16 *, 8) == 0) {
            if (shot_ng_ck_no_snd() != 0 && M2C_FIELD(Sys, s16 *, 0xC) != 0xB) {
                M2C_FIELD(Sys, s16 *, 8) = 8;
                cs_snd_can(0);
                M2C_FIELD(Sys, s16 *, 0xC) = 0xB;
                return;
            }
            sw = op_swdata();
            if (sw & 3) {
                M2C_FIELD(Sys, s16 *, 8) = 8;
                cs_snd_cur(0);
                if (sw & 1) {
                    M2C_FIELD(Sys, s16 *, 0xC) -= 1;
                }
                if (sw & 2) {
                    M2C_FIELD(Sys, s16 *, 0xC) += 1;
                }
                M2C_FIELD(Sys, s16 *, 0xC) = (M2C_FIELD(Sys, s16 *, 0xC) + 0xC) % 12;
                return;
            }
            if (M2C_FIELD(Sys, s16 *, 0xC) < 0xA) {
                if (sw & 0xC) {
                    cs_snd_cur2(0);
                    if (sw & 4) {
                        M2C_FIELD(Sys, s16 *, 0xA) = 1;
                        extra_option_buff[M2C_FIELD(Sys, s16 *, 0xC)] -= 1;
                    } else if (sw & 8) {
                        M2C_FIELD(Sys, s16 *, 0xA) = 2;
                        extra_option_buff[M2C_FIELD(Sys, s16 *, 0xC)] += 1;
                    }
                    p = &extra_option_buff[M2C_FIELD(Sys, s16 *, 0xC)];
                    *p = (*p + extra_option_max[M2C_FIELD(Sys, s16 *, 0xC)]) % extra_option_max[M2C_FIELD(Sys, s16 *, 0xC)];
                    restore_extra_option();
                    return;
                }
                M2C_FIELD(Sys, s16 *, 0xA) = 0;
            }
        } else {
            M2C_FIELD(Sys, s16 *, 8) -= 1;
        }
        break;
    case 4:
        Sys->unk_000[6] += 1;
        M2C_FIELD(Sys, s16 *, 0x10) = 0x15;
        screen_fade_set(-1, 0x14, 1);
        restore_extra_option();
        break;
    case 5:
        M2C_FIELD(Sys, s16 *, 0x10) -= 1;
        if (M2C_FIELD(Sys, s16 *, 0x10) <= 0) {
            option_menu_return();
        }
        break;
    }
}
#pragma divbyzerocheck off

extern CS_OPTION_WORK CS_Option_Work;
static void restore_extra_option2(void);
extern s8 D_0046A699[];
extern s8 extra_option_buff[];
static void restore_extra_option(void) {
    CS_Option_Work.unk_40[0x4] = (s8) extra_option_buff[0];
    CS_Option_Work.unk_40[0x5] = (s8) extra_option_buff[1];
    CS_Option_Work.unk_40[0x6] = (s8) extra_option_buff[2];
    CS_Option_Work.unk_40[0x7] = (s8) extra_option_buff[3];
    CS_Option_Work.unk_40[0x8] = (s8) extra_option_buff[4];
    CS_Option_Work.unk_40[0x9] = (s8) extra_option_buff[5];
    CS_Option_Work.unk_40[0xA] = (s8) extra_option_buff[6];
    CS_Option_Work.unk_40[0xB] = (s8) extra_option_buff[7];
    CS_Option_Work.unk_40[0xC] = (s8) extra_option_buff[8];
    CS_Option_Work.unk_40[0xD] = (s8) D_0046A699[0];
    restore_extra_option2();
}

extern M2C_UNK restore_ex_tbl;
extern M2C_UNK restore_gg_tbl;
extern M2C_UNK restore_gg_tbl2;
static void restore_extra_option2(void) {
    CS_Option_Work.unk_40[0x6] = ((s8 *)&restore_ex_tbl)[CS_Option_Work.unk_40[0x6]];
    CS_Option_Work.unk_40[0x7] = ((s8 *)&restore_ex_tbl)[CS_Option_Work.unk_40[0x7]];
    CS_Option_Work.unk_40[0x4] = ((s8 *)&restore_gg_tbl)[CS_Option_Work.unk_40[0x4]];
    CS_Option_Work.unk_40[0x5] = ((s8 *)&restore_gg_tbl)[CS_Option_Work.unk_40[0x5]];
    CS_Option_Work.unk_40[0xA] = ((s8 *)&restore_gg_tbl2)[CS_Option_Work.unk_40[0xA]];
    CS_Option_Work.unk_40[0xB] = ((s8 *)&restore_gg_tbl2)[CS_Option_Work.unk_40[0xB]];
}

static s32 exop_gurad_sub(s8 arg0) {
    s32 uninit_v0;
    s64 temp_a0;

    temp_a0 = arg0;
    switch (temp_a0) {                              /* irregular */
    case 0:
        uninit_v0 = 0; break;
    case 1:
        uninit_v0 = 1; break;
    case 4:
        uninit_v0 = 2; break;
    case 6:
        uninit_v0 = 3; break;
    case 13:
        uninit_v0 = 4; break;
    }
    return uninit_v0;
}

static s32 exop_gc_sub(s8 arg0) {
    s32 uninit_v0;
    s64 temp_a0;

    temp_a0 = arg0;
    switch (temp_a0) {
    case 0:
        uninit_v0 = 0;
        break;
    case 2:
        uninit_v0 = 1;
        break;
    case 3:
        uninit_v0 = 2;
        break;
    }
    return uninit_v0;
}

static s32 exop_gauge_sub(s8 arg0) {
    s32 uninit_v0;
    s64 temp_a0;

    temp_a0 = arg0;
    switch (temp_a0) {
    case 0:
        uninit_v0 = 0;
        break;
    case 2:
        uninit_v0 = 1;
        break;
    case 3:
        uninit_v0 = 2;
        break;
    }
    return uninit_v0;
}

static void ex_mode_move(void *arg0) {
    ex_mode_move_jp__133[M2C_FIELD(arg0, s8 *, 0x23)]();
}

s32 op_dead_check(s32);
void ex_model_000();
void ex_model_000(s32 a0) {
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

s64 dpmul(s64, s64);
f32 dptofp(s64);
s64 litodp(s16);
void ex_model_001(PLW *arg0, s32 arg1);
void ex_model_001(PLW *arg0, s32 arg1) {
    s8 temp_a2;

    temp_a2 = arg0->routine_0;
    switch (temp_a2) {
    case 0:
        arg0->routine_0 = (s8) (temp_a2 + 1);
        arg0->disp_on = 1;
        arg0->unk_020 = Sys->unk_000[0xC];
        arg0->pos3d_y = dptofp(dpmul(0xC0540CCCCCCCCCCDLL, litodp(M2C_FIELD(Sys, s16 *, 0xC))));
        /* fallthrough */
    case 1:
        if ((op_dead_check((s32)arg0) == 0) && (arg0->unk_020 != M2C_FIELD(Sys, s16 *, 0xC))) {
            arg0->routine_0 += 1;
            arg0->timer = 6;
            arg0->unk_020 = Sys->unk_000[0xC];
        }
        break;
    case 2:
        if (op_dead_check((s32)arg0) == 0) {
            arg0->timer -= 1;
            if (arg0->timer <= 0) {
                arg0->routine_0 = 1;
                arg0->pos3d_y = dptofp(dpmul(0xC0540CCCCCCCCCCDLL, litodp(M2C_FIELD(Sys, s16 *, 0xC))));
            }
        }
        break;
    case 0x63:
        Push_work(arg0, arg1);
        break;
    }
}

extern u8 ex_model_002_pos[];
void ex_model_002(PLW *arg0);
void ex_model_002(PLW *arg0) {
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
        arg0->unk_054 = -750.0f;
        arg0->unk_058 = *(f32 *)((u8 *)ex_model_002_pos + (M2C_FIELD(Sys, s16 *, 0xC) * 4));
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
                arg0->pos3d_x = -750.0f;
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
            arg0->pos3d_y = *(f32 *)((u8 *)ex_model_002_pos + (M2C_FIELD(Sys, s16 *, 0xC) * 4));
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
void ex_model_003(PLW *arg0);
void ex_model_003(PLW *arg0) {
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

extern s8 ex004_model_no[10][5];
extern u8 model_work[0x140];
static void ex_model_004_sub(PLW *arg0);
static void ex_model_004_sub(PLW *arg0) {
    if (arg0->unk_022 == M2C_FIELD(Sys, s16 *, 0xC)) {
        *(Color4f *)((u8 *)arg0 + 0x60) = op_argb_tbl[6];
    } else {
        *(Color4f *)((u8 *)arg0 + 0x60) = op_argb_tbl[8];
    }
    arg0->vel_x = ex004_model_no[arg0->unk_022][extra_option_buff[arg0->unk_020]];
    arg0->model_id = arg0->vel_x;
    arg0->model = model_work + 0x40;
}

void ex_model_004(PLW *arg0);
void ex_model_004(PLW *arg0) {
    s8 temp_a1;

    temp_a1 = arg0->routine_0;
    switch (temp_a1) {
    case 0x0:
        arg0->routine_0 = (s8) (temp_a1 + 1);
        arg0->disp_on = 1;
        arg0->unk_021 = (s8) M2C_FIELD(Sys, s8 *, 0xC);
        arg0->routine_1 = 0;
        arg0->pos3d_y = (f32) (arg0->unk_020 * -0x50);
        /* fallthrough */
    case 0x1:
        if (op_dead_check((s32) arg0) == 0) {
            if ((u8) arg0->unk_021 != (u8) M2C_FIELD(Sys, s8 *, 0xC)) {
                arg0->routine_0 = (s8) (arg0->routine_0 + 1);
                arg0->timer = 6;
                arg0->unk_021 = (s8) M2C_FIELD(Sys, s8 *, 0xC);
                break;
            }
            ex_model_004_sub(arg0);
            break;
        }
        break;
    case 0x2:
        if (op_dead_check((s32) arg0) == 0) {
            arg0->timer = (s16) (arg0->timer - 1);
            if (arg0->timer <= 0) {
                arg0->routine_0 = 1;
                arg0->routine_1 = 0;
                ex_model_004_sub(arg0);
                break;
            }
        }
        break;
    case 0x63:
        Push_work(arg0);
        break;
    }
}

s64 fptodp(f32);
s32 _dpfle(s64, s64);
static void ex_model_005_sub(PLW *arg0);
static void ex_model_005_sub(PLW *arg0) {
    PLW *temp_s0;

    temp_s0 = arg0->owner;
    if (temp_s0->pos3d_y <= -802.0) {
        arg0->disp_on = 0;
        return;
    }
    arg0->disp_on = 1;
    arg0->pos3d_y = (f32) (-80.0f * (temp_s0->pos3d_y / -80.2f));
    arg0->pos3d_x = 0;
}

void ex_model_005(PLW *arg0);
void ex_model_005(PLW *arg0) {
    s8 temp_a1;

    temp_a1 = arg0->routine_0;
    switch (temp_a1) {
    case 0x0:
        arg0->routine_0 = (s8) (temp_a1 + 1);
        arg0->disp_on = 1;
        arg0->timer = 0;
        /* fallthrough */
    case 0x1:
        if (op_dead_check((s32) arg0) == 0) {
            switch (M2C_FIELD(Sys, s16 *, 0xA)) {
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
                *(Color4f *)((u8 *)arg0 + 0x60) = op_argb_tbl[6];
            } else {
                *(Color4f *)((u8 *)arg0 + 0x60) = op_argb_tbl[10];
            }
            ex_model_005_sub(arg0);
        }
        break;
    case 0x63:
        Push_work(arg0);
        break;
    }
}

typedef struct { f32 x, y, z; } ExPos3;
typedef struct { s32 no; s8 a; s8 b; s8 pad[2]; } ExSet00Tbl;
extern ExPos3 op_p3_tbl[];
extern ExSet00Tbl extra_set00_tbl[];
extern ExSet00Tbl extra_set00_tbl2[];
extern ExSet00Tbl extra_set00_tbl3[];
static void extra_op_set00(void) {
    PLW *wk;
    f32 one;
    PLW *bg;
    s32 i;
    ExSet00Tbl *tbl;
    s32 k;

    tbl = extra_set00_tbl;
    for (i = 0; (u32)i < 2; i++) {
        if ((bg = (PLW *)Pull_work(0, 3, 0)) == 0) {
            return;
        }
        bg->move = (void (*)(PLW *))ex_mode_move;
        bg->disp_flags = 1;
        bg->disp_on = 0;
        bg->vel_x = tbl->no;
        bg->model_id = bg->vel_x;
        bg->model = model_work + 0x40;
        bg->unk_023 = tbl->a;
        *(ExPos3 *)&bg->pos3d_x = op_p3_tbl[0];
        *(ExPos3 *)((u8 *)bg + 0x7C) = op_p3_tbl[1];
        *(Color4f *)((u8 *)bg + 0x60) = op_argb_tbl[tbl->b];
        if ((one = 1.0f) != bg->color_r || one != bg->color_g || one != bg->color_b) {
            bg->disp_flags |= 0x400;
        }
        if (bg->alpha != 1.0f) {
            bg->disp_flags |= 0x20;
        }
        bg->timer = 0;
        bg->timer2 = 0;
        tbl++;
        bg->unk_022 = 0;
    }
    tbl = extra_set00_tbl2;
    for (i = 0; (u32)i < 0xC; i++) {
        if ((wk = (PLW *)Pull_work(0, 3, 0)) == 0) {
            return;
        }
        wk->move = (void (*)(PLW *))ex_mode_move;
        wk->disp_flags = 0x401;
        wk->disp_on = 0;
        wk->vel_x = tbl->no;
        wk->unk_022 = tbl->a;
        wk->model_id = wk->vel_x;
        wk->model = model_work + 0x40;
        wk->unk_023 = 3;
        *(ExPos3 *)&wk->pos3d_x = op_p3_tbl[0];
        *(ExPos3 *)((u8 *)wk + 0x7C) = op_p3_tbl[1];
        if (wk->unk_022 == 0) {
            *(Color4f *)((u8 *)wk + 0x60) = op_argb_tbl[7];
        } else {
            *(Color4f *)((u8 *)wk + 0x60) = op_argb_tbl[5];
        }
        wk->timer = 0;
        tbl++;
        wk->timer2 = 0;
    }
    tbl = extra_set00_tbl3;
    for (i = 0; (u32)i < 0xA; i++) {
        if ((wk = (PLW *)Pull_work(0, 3, 0)) == 0) {
            return;
        }
        wk->move = (void (*)(PLW *))ex_mode_move;
        wk->disp_flags = 0x401;
        wk->disp_on = 0;
        wk->vel_x = tbl->no;
        wk->model_id = wk->vel_x;
        wk->model = model_work + 0x40;
        wk->unk_022 = tbl->a;
        wk->unk_023 = 4;
        wk->unk_020 = i;
        *(ExPos3 *)&wk->pos3d_x = op_p3_tbl[0];
        *(ExPos3 *)((u8 *)wk + 0x7C) = op_p3_tbl[1];
        if (wk->unk_022 == 0) {
            *(Color4f *)((u8 *)wk + 0x60) = op_argb_tbl[7];
        } else {
            *(Color4f *)((u8 *)wk + 0x60) = op_argb_tbl[5];
        }
        wk->timer = 0;
        tbl++;
        wk->timer2 = 0;
    }
    for (k = 0; k < 2; k++) {
        if ((wk = (PLW *)Pull_work(0, 3, 0)) == 0) {
            return;
        }
        wk->move = (void (*)(PLW *))ex_mode_move;
        wk->disp_flags = 0x401;
        wk->disp_on = 0;
        wk->vel_x = k + 0x19;
        wk->model_id = wk->vel_x;
        wk->model = model_work + 0x40;
        wk->unk_023 = 5;
        wk->unk_022 = k;
        *(ExPos3 *)&wk->pos3d_x = op_p3_tbl[0];
        *(ExPos3 *)((u8 *)wk + 0x7C) = op_p3_tbl[1];
        *(Color4f *)((u8 *)wk + 0x60) = op_argb_tbl[7];
        wk->owner = bg;
    }
    option_bg_set(0x1B);
}
