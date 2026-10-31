#include "common.h"
#include "plw.h"
#include "m2c.h"

s32 fptosi(f32);
extern f32 cam_w[];
s32 get_2d_pan(void *arg0);
s32 get_2d_pan(void *arg0) {
    s32 var_v1;

    var_v1 = (s16) fptosi((f32) M2C_FIELD(arg0, s16 *, 0x3E) -
                          (((384.0f * cam_w[0]) / 640.0f) - 192.0f));
    if (var_v1 < 0) {
        var_v1 = 0;
    }
    if ((s16) var_v1 > 0x17F) {
        var_v1 = 0x17F;
    }
    return var_v1 & 0xFFFF;
}

INCLUDE_ASM("asm/nonmatchings/rank", get_2d_pan2);

M2C_UNK GameTransSet(M2C_UNK *);
M2C_UNK Work_move(M2C_UNK);
extern u8 draw_dm00[];
extern void (*rank_demo_jmp__38[])();
void Ranking_demo();
void Ranking_demo(void) {
    rank_demo_jmp__38[Sys->unk_000[2]]();
    Work_move(5);
    GameTransSet((void *)draw_dm00);
}

INCLUDE_ASM("asm/nonmatchings/rank", rank_demo00);

s32 get_rankin();
s32 get_rankin(void *arg0) {
    s32 var_v0;
    u8 *var_a0;

    var_a0 = arg0;
    var_v0 = 0xA;
loop_1:
    if (M2C_FIELD(var_a0, s8 *, 4) != 0) {
        return var_v0;
    }
    var_v0 -= 1;
    var_a0 -= 0x20;
    if (var_v0 <= 0) {
        return 0;
    }
    goto loop_1;
}

INCLUDE_ASM("asm/nonmatchings/rank", rank_demo01);

void rank_demo02();
void rank_demo02(void) {
    s16 temp_v1;

    temp_v1 = M2C_FIELD(Sys, s16 *, 8) - 1;
    M2C_FIELD(Sys, s16 *, 8) = temp_v1;
    if ((s16) temp_v1 == 0) {
        Sys->unk_000[2] += 1;
    }
    if (M2C_FIELD(Sys, s16 *, 8) == 0x3C) {
        sdStreamFadeOutN(0x1E);
    }
}


extern u8 rank_type_tbl__131[4];

void rank_demo03(void) {
    sdStreamStopN();
    Work_init_all();
    Sys->unk_000[1] += 1;
    Sys->unk_000[7] = 0;
    Sys->unk_000[6] = 0;
    Sys->unk_000[5] = 0;
    Sys->unk_000[4] = 0;
    Sys->unk_000[3] = 0;
    Sys->unk_000[2] = 0;
    Sys->unk_000[0x26] += 1;
    if (!(Sys->unk_000[0x26] & 1)) {
        Sys->unk_03B[0x1F] += 1;
        if (Sys->unk_03B[0x1F] > 2) {
            Sys->unk_03B[0x1F] = 0;
        }
        Sys->unk_03B[0x1D] = (s8) rank_type_tbl__131[Sys->unk_03B[0x1F]];
    }
}

INCLUDE_ASM("asm/nonmatchings/rank", Rank_work_init);

INCLUDE_ASM("asm/nonmatchings/rank", rank_data_set);
