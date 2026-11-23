#include "common.h"
#include "plw.h"
extern void (*ex_mode_move_jp__133[])();
static void ex_mode_move();
#include "m2c.h"

void arrow_flash_move(PLW *arg0, s32 arg1);
void arrow_flash_move(PLW *arg0, s32 arg1) {
    f32 var_f0;
    s8 temp_a2;

    temp_a2 = arg0->unk_005;
    switch (temp_a2) {
    case 0:
        if (arg0->step != 0) {
            arg0->unk_002 = 0;
            break;
        }
        arg0->unk_005 = temp_a2 + 1;
    case 1:
        arg0->unk_005 += 1;
        arg0->timer = 0x28;
        arg0->unk_002 = 1;
        arg0->disp_flags |= 0x20;
        arg0->alpha = 1.0f;
        arg0->unk_074 = 3.0f / (f32) arg0->timer;
        arg0->unk_078 = 1.0f / (f32) arg0->timer;
    case 2:
        arg0->timer -= 1;
        if (arg0->timer == 0) {
            if (arg0->step != 0) {
                arg0->unk_005 += 1;
            } else {
                arg0->timer = 0x28;
                arg0->unk_034 = M2C_FIELD(arg0, f32 *, 0x58);
                arg0->alpha = 1.0f;
            }
        }
        if (arg1 != 0) {
            arg0->unk_034 = arg0->unk_034 - arg0->unk_074;
        } else {
            arg0->unk_034 = arg0->unk_034 + arg0->unk_074;
        }
        arg0->alpha = arg0->alpha - arg0->unk_078;
        break;
    case 3:
        if (arg0->step == 0) {
            arg0->unk_005 = 1;
        } else {
            arg0->unk_002 = 0;
        }
        arg0->unk_034 = M2C_FIELD(arg0, f32 *, 0x58);
        break;
    }
}

void arrow_flash_move2(PLW *arg0, s32 arg1);
void arrow_flash_move2(PLW *arg0, s32 arg1) {
    f32 var_f0;
    s8 temp_a2;

    temp_a2 = arg0->unk_005;
    switch (temp_a2) {
    case 0:
        if (arg0->step != 0) {
            arg0->unk_002 = 0;
            break;
        }
        arg0->unk_005 = temp_a2 + 1;
    case 1:
        arg0->unk_005 += 1;
        arg0->timer = 0x28;
        arg0->unk_002 = 1;
        arg0->disp_flags |= 0x20;
        arg0->alpha = 1.0f;
        arg0->unk_070 = 3.0f / (f32) arg0->timer;
        arg0->unk_078 = 1.0f / (f32) arg0->timer;
    case 2:
        arg0->timer -= 1;
        if (arg0->timer == 0) {
            if (arg0->step != 0) {
                arg0->unk_005 += 1;
            } else {
                arg0->timer = 0x28;
                arg0->unk_030 = M2C_FIELD(arg0, f32 *, 0x54);
                arg0->alpha = 1.0f;
            }
        }
        if (arg1 == 0) {
            arg0->unk_030 = arg0->unk_030 - arg0->unk_070;
        } else {
            arg0->unk_030 = arg0->unk_030 + arg0->unk_070;
        }
        arg0->alpha = arg0->alpha - arg0->unk_078;
        break;
    case 3:
        if (arg0->step == 0) {
            arg0->unk_005 = 1;
        } else {
            arg0->unk_002 = 0;
        }
        arg0->unk_030 = M2C_FIELD(arg0, f32 *, 0x54);
        break;
    }
}

INCLUDE_ASM("asm/nonmatchings/ex", extra_option_move);

extern s8 CS_Option_Work[];
static void restore_extra_option2(void);
extern s8 D_0046A699[];
extern s8 extra_option_buff[];
static void restore_extra_option();
static void restore_extra_option(void) {
    CS_Option_Work[0x44] = (s8) extra_option_buff[0];
    CS_Option_Work[0x45] = (s8) extra_option_buff[1];
    CS_Option_Work[0x46] = (s8) extra_option_buff[2];
    CS_Option_Work[0x47] = (s8) extra_option_buff[3];
    CS_Option_Work[0x48] = (s8) extra_option_buff[4];
    CS_Option_Work[0x49] = (s8) extra_option_buff[5];
    CS_Option_Work[0x4a] = (s8) extra_option_buff[6];
    CS_Option_Work[0x4b] = (s8) extra_option_buff[7];
    CS_Option_Work[0x4c] = (s8) extra_option_buff[8];
    CS_Option_Work[0x4d] = (s8) D_0046A699[0];
    restore_extra_option2();
}

extern M2C_UNK restore_ex_tbl;
extern M2C_UNK restore_gg_tbl;
extern M2C_UNK restore_gg_tbl2;
static void restore_extra_option2(void) {
    CS_Option_Work[0x46] = ((s8 *)&restore_ex_tbl)[CS_Option_Work[0x46]];
    CS_Option_Work[0x47] = ((s8 *)&restore_ex_tbl)[CS_Option_Work[0x47]];
    CS_Option_Work[0x44] = ((s8 *)&restore_gg_tbl)[CS_Option_Work[0x44]];
    CS_Option_Work[0x45] = ((s8 *)&restore_gg_tbl)[CS_Option_Work[0x45]];
    CS_Option_Work[0x4a] = ((s8 *)&restore_gg_tbl2)[CS_Option_Work[0x4a]];
    CS_Option_Work[0x4b] = ((s8 *)&restore_gg_tbl2)[CS_Option_Work[0x4b]];
}

static s32 exop_gurad_sub(s8 arg0);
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

static s32 exop_gc_sub(s8 arg0);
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

static s32 exop_gauge_sub(s8 arg0);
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

INCLUDE_ASM("asm/nonmatchings/ex", ex_model_001);

extern u8 ex_model_002_pos[];
void ex_model_002(PLW *arg0);
void ex_model_002(PLW *arg0) {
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
        M2C_FIELD(arg0, f32 *, 0x54) = -750.0f;
        M2C_FIELD(arg0, f32 *, 0x58) = *(f32 *)((u8 *)ex_model_002_pos + (M2C_FIELD(Sys, s16 *, 0xC) * 4));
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
                arg0->unk_030 = -750.0f;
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
            arg0->unk_034 = *(f32 *)((u8 *)ex_model_002_pos + (M2C_FIELD(Sys, s16 *, 0xC) * 4));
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

INCLUDE_ASM("asm/nonmatchings/ex", ex_model_004_sub);

INCLUDE_ASM("asm/nonmatchings/ex", ex_model_004);

s64 fptodp(f32);
s32 _dpfle(s64, s64);
static void ex_model_005_sub(PLW *arg0);
static void ex_model_005_sub(PLW *arg0) {
    PLW *temp_s0;

    temp_s0 = arg0->owner;
    if (temp_s0->unk_034 <= -802.0) {
        arg0->unk_002 = 0;
        return;
    }
    arg0->unk_002 = 1;
    arg0->unk_034 = (f32) (-80.0f * (temp_s0->unk_034 / -80.2f));
    arg0->unk_030 = 0;
}

INCLUDE_ASM("asm/nonmatchings/ex", ex_model_005);

INCLUDE_ASM("asm/nonmatchings/ex", extra_op_set00);
