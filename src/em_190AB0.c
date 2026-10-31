#include "common.h"
#include "plw.h"
#include "m2c.h"
void fog_move();

INCLUDE_ASM("asm/nonmatchings/em_190AB0", em_jatck_ck);

INCLUDE_ASM("asm/nonmatchings/em_190AB0", em_guard_ck);

s32 em_guard_sub(void *arg0);
s32 em_guard_sub(void *arg0) {
    s8 temp_v1;
    u8 temp_v0;
    void *temp_a1;

    temp_a1 = M2C_FIELD(arg0, void **, 0x3B0);
    if ((M2C_FIELD(arg0, s8 *, 0x157) != 0) && (M2C_FIELD(temp_a1, s8 *, 0x157) == 0)) {
        return 0;
    }
    if (M2C_FIELD(temp_a1, u8 *, 0x197) != 0) {
        return 1;
    }
    temp_v1 = M2C_FIELD(M2C_FIELD(temp_a1, void **, 0x3A4), s8 *, 3);
    if (temp_v1 < 0) {
        return 0;
    }
    temp_v0 = M2C_FIELD(temp_a1, u8 *, 0x1AF);
    if ((temp_v0 != 0) && (temp_v0 & 0xFF) && (temp_v1 >= 0)) {
        return (M2C_FIELD(temp_a1, u8 *, 0x1B5) != 0) ^ 1;
    }
    return 0;
}

void em_guard_set();
void em_guard_set(PLW *wk) {
    PLW *temp_v1;
    s32 var_a1;

    temp_v1 = wk->opp;
    var_a1 = 0;
    if (temp_v1->unk_157 == 0) {
        if ((u8) temp_v1->unk_196[2] != 0) {
            var_a1 = 1;
            goto block_4;
        }
        if (temp_v1->unk_1B7 != 0) {
            var_a1 = 1;
block_4:;
        }
    }
    if (var_a1 != 0) {
        wk->unk_1B7 = 1;
        wk->unk_004 = 1;
        wk->unk_005 = 0;
        wk->unk_006 = 6;
        wk->step = 2;
        pl_char_set(wk, 0, 0x18);
        return;
    }
    wk->unk_1B7 = 0;
    wk->unk_004 = 1;
    wk->unk_005 = 0;
    wk->unk_006 = 6;
    wk->step = 0;
    pl_char_set(wk, 0, 0x15);
}

INCLUDE_ASM("asm/nonmatchings/em_190AB0", em_delta_ck);

INCLUDE_ASM("asm/nonmatchings/em_190AB0", fog_init);

void fog_move(PLW *wk) {

}

extern s8 stage_type;
s32 fog_set_stage(void);
s32 fog_set_stage(void) {
    s32 var_v1;

    var_v1 = stage_type;
    if (var_v1 == 4) {
        if (Sys->unk_03B[0xC6] > 0) {
            var_v1 = 0xB;
        }
    }
    return fog_init(var_v1 + 8);
}
