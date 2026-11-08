#include "common.h"
#include "plw.h"
extern void (*his_mode_move_jp__144[])();
void his_mode_move();
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/his", history_option_move);

void his_mode_move(void *arg0) {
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

INCLUDE_ASM("asm/nonmatchings/his", his_model_002);

INCLUDE_ASM("asm/nonmatchings/his", his_model_003);

INCLUDE_ASM("asm/nonmatchings/his", his_model_004_sub);

INCLUDE_ASM("asm/nonmatchings/his", his_model_004);

INCLUDE_ASM("asm/nonmatchings/his", his_model_005_sub);

INCLUDE_ASM("asm/nonmatchings/his", his_model_005);

INCLUDE_ASM("asm/nonmatchings/his", his_model_006);

INCLUDE_ASM("asm/nonmatchings/his", his_model_007);

INCLUDE_ASM("asm/nonmatchings/his", history_op_set00);

INCLUDE_ASM("asm/nonmatchings/his", history_op_set01);

INCLUDE_ASM("asm/nonmatchings/his", history_op_set02);
