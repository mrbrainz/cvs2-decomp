#include "common.h"
#include "plw.h"
extern void (*op_sound_move_jp__342[])();
static void op_sound_move();
#include "m2c.h"
void op_sound_005();

INCLUDE_ASM("asm/nonmatchings/op_1A97D0", sound_option_move);

static void op_sound_add(s8 arg0);
static void op_sound_add(s8 arg0) {
    M2C_FIELD(Sys, s16 *, 0xA) += arg0;
    M2C_FIELD(Sys, s16 *, 0xA) = (s16) ((s32) (M2C_FIELD(Sys, s16 *, 0xA) + 0x23) % 35);
}

INCLUDE_ASM("asm/nonmatchings/op_1A97D0", op_sound_enable_sub);

static void op_sound_move(void *arg0) {
    op_sound_move_jp__342[M2C_FIELD(arg0, s8 *, 0x23)]();
}

s32 op_dead_check(s32);
void op_sound_000();
void op_sound_000(s32 a0) {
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

extern u8 op_sound_001_pos[];
void op_sound_001(PLW *arg0);
void op_sound_001(PLW *arg0) {
    s32 uninit_v0;
    s8 temp_a1;

    temp_a1 = arg0->unk_004;
    switch (temp_a1) {                              /* irregular */
    case 0x0:
        arg0->unk_004 = (s8) (temp_a1 + 1);
        arg0->unk_002 = 1;
        arg0->unk_020 = (s8) Sys->unk_000[0xC];
        arg0->unk_034 = *(f32 *)((u8 *)op_sound_001_pos + (M2C_FIELD(Sys, s16 *, 0xC) * 4));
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
                arg0->unk_034 = *(f32 *)((u8 *)op_sound_001_pos + (M2C_FIELD(Sys, s16 *, 0xC) * 4));
                break;
            }
        }
        break;
    case 0x63:
        Push_work(arg0);
        break;
    }
}

extern u8 op_sound_002_pos[];
void op_sound_002(PLW *arg0);
void op_sound_002(PLW *arg0) {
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
        arg0->unk_030 = -10.0f;
        arg0->unk_034 = 30.0f;
        arg0->unk_038 = 550.0f;
        M2C_FIELD(arg0, f32 *, 0x54) = -730.0f;
        M2C_FIELD(arg0, f32 *, 0x58) = 365.0f;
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
            arg0->unk_034 = *(f32 *)((u8 *)op_sound_002_pos + (M2C_FIELD(Sys, s16 *, 0xC) * 4));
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
void op_sound_003(PLW *arg0);
void op_sound_003(PLW *arg0) {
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

INCLUDE_ASM("asm/nonmatchings/op_1A97D0", op_sound_004_sub);

void op_sound_004(PLW *arg0);
void op_sound_004(PLW *arg0) {
    s8 temp_a2;

    temp_a2 = arg0->unk_004;
    switch (temp_a2) {
    case 0x0:
        arg0->unk_004 = (s8) (temp_a2 + 1);
        arg0->unk_002 = 1;
        if (arg0->unk_022 == 2) {
            arg0->unk_034 = -160.0f;
        }
        arg0->unk_021 = (s8) Sys->unk_000[0xC];
        arg0->unk_005 = 0;
        /* fallthrough */
    case 0x1:
        if (op_dead_check((s32) arg0) == 0) {
            if ((u8)arg0->unk_021 != (u8)Sys->unk_000[0xC]) {
                arg0->unk_004 = (s8) (arg0->unk_004 + 1);
                arg0->timer = 6;
                arg0->unk_021 = (s8) Sys->unk_000[0xC];
                break;
            }
            op_sound_004_sub(arg0);
        }
        break;
    case 0x2:
        if (op_dead_check((s32) arg0) == 0) {
            arg0->timer = (s16) (arg0->timer - 1);
            if (arg0->timer <= 0) {
                arg0->unk_004 = 1;
                arg0->unk_005 = 0;
                op_sound_004_sub(arg0);
                break;
            }
        }
        break;
    case 0x63:
        Push_work(arg0);
        break;
    }
}

void op_sound_005(void) {

}

INCLUDE_ASM("asm/nonmatchings/op_1A97D0", op_sound_006);

INCLUDE_ASM("asm/nonmatchings/op_1A97D0", op_sound_set00);

struct batch_v3 { f32 x,y,z; };
extern u8 model_work[];
extern u8 op_p3_tbl[];
static void sound_window_set(void);
static void sound_window_set(void) {
    void *temp_v0;
    f32 *tbl;
    f32 *tbl2;

    temp_v0 = (void *) (Pull_work(0, 3, 1));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(), 0x10) = op_sound_move;
        M2C_FIELD(temp_v0, s32 *, 0x28) = 1;
        M2C_FIELD(temp_v0, s8 *, 2) = 0;
        M2C_FIELD(temp_v0, s32 *, 0x90) = 0x1F;
        M2C_FIELD(temp_v0, s16 *, 0x88) = (s16) M2C_FIELD(temp_v0, s32 *, 0x90);
        M2C_FIELD(temp_v0, u8 **, 0x2C) = (u8 *) (model_work + 0x40);
        M2C_FIELD(temp_v0, s8 *, 0x23) = 6;
        tbl = (f32 *) op_p3_tbl;
        *(struct batch_v3 *)((u8 *)temp_v0 + 0x30) = *(struct batch_v3 *)tbl;
        tbl2 = (f32 *) (op_p3_tbl + 0xC);
        *(struct batch_v3 *)((u8 *)temp_v0 + 0x7C) = *(struct batch_v3 *)tbl2;
    }
}
