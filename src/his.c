#include "common.h"
#include "plw.h"
extern void (*his_mode_move_jp__144[])();
static void his_mode_move();
static void history_op_set01(void);
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/his", history_option_move);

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

    temp_a1 = arg0->unk_004;
    switch (temp_a1) {                              /* irregular */
    case 0x0:
        arg0->unk_004 = (s8) (temp_a1 + 1);
        arg0->unk_002 = 1;
        arg0->unk_020 = (s8) Sys->unk_000[0xC];
        arg0->unk_034 = *(f32 *)((u8 *)his_model_001_pos + (M2C_FIELD(Sys, s16 *, 0xC) * 4));
        /* fallthrough */
    case 0x1:
        if ((op_dead_check((s32) arg0) == 0) && (arg0->unk_020 != M2C_FIELD(Sys, s16 *, 0xC))) {
            arg0->unk_004 = (s8) (arg0->unk_004 + 1);
            arg0->timer = 6;
            arg0->unk_020 = (s8) Sys->unk_000[0xC];
            break;
        }
        break;
    case 0x2:
        if (op_dead_check((s32) arg0) == 0) {
            arg0->timer = (s16) (arg0->timer - 1);
            if (arg0->timer <= 0) {
                arg0->unk_004 = 1;
                arg0->unk_034 = *(f32 *)((u8 *)his_model_001_pos + (M2C_FIELD(Sys, s16 *, 0xC) * 4));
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

    temp_a1 = arg0->unk_004;
    switch (temp_a1) {                              /* irregular */
    case 0x0:
        arg0->unk_004 = (s8) (temp_a1 + 1);
        arg0->unk_002 = 1;
        M2C_FIELD(arg0, s32 *, 0x28) = (s32) (M2C_FIELD(arg0, s32 *, 0x28) | 6);
        M2C_FIELD(arg0, f32 *, 0x7C) = 360.0f;
        M2C_FIELD(arg0, f32 *, 0x80) = 360.0f;
        arg0->timer = 0xA;
        num = M2C_FIELD(arg0, f32 *, 0x7C);
        arg0->unk_070 = num / (f32)arg0->timer;
        num = M2C_FIELD(arg0, f32 *, 0x80);
        arg0->unk_074 = num / (f32)arg0->timer;
        arg0->unk_030 = 50.0f;
        arg0->unk_034 = 30.0f;
        arg0->unk_038 = 150.0f;
        M2C_FIELD(arg0, f32 *, 0x54) = -730.0f;
        M2C_FIELD(arg0, f32 *, 0x58) = *(f32 *)((u8 *)his_model_002_pos + (M2C_FIELD(Sys, s16 *, 0xC) * 4));
        M2C_FIELD(arg0, f32 *, 0x5C) = -880.0f;
        M2C_FIELD(arg0, f32 *, 0x54) = (f32) ((M2C_FIELD(arg0, f32 *, 0x54) - arg0->unk_030) / (f32) arg0->timer);
        M2C_FIELD(arg0, f32 *, 0x58) = (f32) ((M2C_FIELD(arg0, f32 *, 0x58) - arg0->unk_034) / (f32) arg0->timer);
        M2C_FIELD(arg0, f32 *, 0x5C) = (f32) ((M2C_FIELD(arg0, f32 *, 0x5C) - arg0->unk_038) / (f32) arg0->timer);
        /* fallthrough */
    case 0x1:
        if (op_dead_check((s32) arg0) == 0) {
            arg0->timer = (s16) (arg0->timer - 1);
            if (arg0->timer <= 0) {
                arg0->unk_004 = (s8) (arg0->unk_004 + 1);
                M2C_FIELD(arg0, f32 *, 0x80) = 0.0f;
                M2C_FIELD(arg0, f32 *, 0x7C) = 0.0f;
                arg0->timer2 = 0;
                arg0->unk_030 = -730.0f;
                arg0->unk_038 = -880.0f;
                break;
            }
            M2C_FIELD(arg0, f32 *, 0x7C) = (f32) (M2C_FIELD(arg0, f32 *, 0x7C) - arg0->unk_070);
            M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) - arg0->unk_074);
            arg0->unk_030 = (f32) (arg0->unk_030 + M2C_FIELD(arg0, f32 *, 0x54));
            arg0->unk_034 = (f32) (arg0->unk_034 + M2C_FIELD(arg0, f32 *, 0x58));
            arg0->unk_038 = (f32) (arg0->unk_038 + M2C_FIELD(arg0, f32 *, 0x5C));
            break;
        }
        break;
    case 0x2:
        if (op_dead_check((s32) arg0) == 0) {
            arg0->timer2 = (s16) (arg0->timer2 + 4);
            if ((s16)(arg0->timer2 + 0) > 0x168) {
                arg0->timer2 = 0;
            }
            M2C_FIELD(arg0, f32 *, 0x7C) = (f32) (arg0->timer2 * 2);
            M2C_FIELD(arg0, f32 *, 0x80) = (f32) arg0->timer2;
            arg0->unk_034 = *(f32 *)((u8 *)his_model_002_pos + (M2C_FIELD(Sys, s16 *, 0xC) * 4));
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

    temp_a1 = arg0->unk_004;
    switch (temp_a1) {                              /* irregular */
    case 0x0:
        arg0->unk_004 = (s8) (temp_a1 + 1);
        arg0->unk_002 = 1;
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
                arg0->unk_004 = (s8) (arg0->unk_004 + 1);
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
                arg0->unk_004 = 1;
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

INCLUDE_ASM("asm/nonmatchings/his", his_model_004_sub);

INCLUDE_ASM("asm/nonmatchings/his", his_model_004);

extern s8 his_lever;
static void his_model_005_sub(PLW *arg0);
static void his_model_005_sub(PLW *arg0) {
    if (M2C_FIELD(Sys, s16 *, 0xC) == arg0->unk_020) {
        arg0->unk_002 = 1;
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
        arg0->unk_002 = 0;
        arg0->timer = 0;
        *(Color4f *)&arg0->alpha = op_argb_tbl[5];
    }
}

static void his_model_005_sub(PLW *arg0);
void his_model_005(PLW *arg0);
void his_model_005(PLW *arg0) {
    switch (arg0->unk_004) {
    case 0:
        arg0->unk_004 += 1;
        arg0->unk_002 = 0;
        arg0->timer = 0;
        arg0->unk_021 = M2C_FIELD(Sys, s16 *, 0xC);
        /* fallthrough */
    case 1:
        if (op_dead_check((s32)arg0) == 0) {
            if (arg0->unk_021 != M2C_FIELD(Sys, s16 *, 0xC)) {
                arg0->unk_004 += 1;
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
                arg0->unk_004 = 1;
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

    switch (arg0->unk_004) {
    case 0:
        arg0->unk_004 += 1;
        arg0->unk_002 = 1;
        /* fallthrough */
    case 1:
        if (Sys->unk_000[6] != 8) {
            arg0->unk_004 = 0x63;
            arg0->unk_002 = 0;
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

    temp_a1 = arg0->unk_004;
    switch (temp_a1) {
    case 0:
        arg0->unk_004 = temp_a1 + 1;
        arg0->unk_002 = 1;
        arg0->unk_005 = 0;
        *(struct vec3f_007 *)&arg0->unk_054 = *(struct vec3f_007 *)&arg0->unk_030;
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
            arg0->unk_002 = hr_scr_ok_check(arg0->unk_020);
        }
        op_dead_check(a0);
        break;
    case 0x63:
        Push_work(arg0);
        break;
    }
}

INCLUDE_ASM("asm/nonmatchings/his", history_op_set00);

typedef struct { f32 x, y, z; } HisPos3;
extern u8 model_work[];
extern HisPos3 op_p3_tbl[];
static void history_op_set01(void);
static void history_op_set01(void) {
    PLW *wk;

    wk = (PLW *)Pull_work(0, 3, 0);
    if (wk != 0) {
        wk->move = (void (*)(PLW *))his_mode_move;
        wk->disp_flags = 1;
        wk->unk_002 = 0;
        wk->vel_x = 0xB;
        wk->unk_088 = *(s16 *)&wk->vel_x;
        wk->unk_02C = model_work + 0x40;
        wk->unk_023 = 6;
        *(HisPos3 *)&wk->unk_030 = op_p3_tbl[0];
        *(HisPos3 *)((u8 *)wk + 0x7C) = op_p3_tbl[1];
        *(Color4f *)&wk->alpha = op_argb_tbl[0];
        wk->timer = 0;
        wk->timer2 = 0;
        wk->unk_022 = 0;
    }
}

INCLUDE_ASM("asm/nonmatchings/his", history_op_set02);
