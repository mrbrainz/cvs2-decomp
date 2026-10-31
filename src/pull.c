#include "common.h"
#include "plw.h"
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/pull", Work_init);

INCLUDE_ASM("asm/nonmatchings/pull", Work_chain_init);


extern u8 Work_chain_top[];

void Work_move(s32 arg0) {
    void *var_s0;

    var_s0 = (void *) ((((s32 *)Work_chain_top)[(arg0 & 0xFF)]));
    if (var_s0 != 0) {
        do {
            M2C_FIELD(var_s0, s32 (**)(void *), 0x10)(var_s0);
            var_s0 = M2C_FIELD(var_s0, void **, 0xC);
        } while (var_s0 != 0);
    }
}

INCLUDE_ASM("asm/nonmatchings/pull", Pull_work);

INCLUDE_ASM("asm/nonmatchings/pull", Pull_work_top);

INCLUDE_ASM("asm/nonmatchings/pull", Pull_work_end);

INCLUDE_ASM("asm/nonmatchings/pull", Pull_work_prev);

INCLUDE_ASM("asm/nonmatchings/pull", Pull_work_next);

INCLUDE_ASM("asm/nonmatchings/pull", Push_work);

INCLUDE_ASM("asm/nonmatchings/pull", Hitck_init);

extern M2C_UNK Hitck_chain_top;
void Hitck_move(s32 arg0);
void Hitck_move(s32 arg0) {
    void *var_s0;

    var_s0 = (void *) (*(&Hitck_chain_top + (arg0 & 0x7F)));
    if (var_s0 != 0) {
        do {
            M2C_FIELD(var_s0, M2C_UNK (**)(void *), 0x10)(var_s0);
            var_s0 = M2C_FIELD(var_s0, void **, 0xC);
        } while (var_s0 != 0);
    }
}

INCLUDE_ASM("asm/nonmatchings/pull", Pull_hitck);

INCLUDE_ASM("asm/nonmatchings/pull", Pull_hitck_top);

INCLUDE_ASM("asm/nonmatchings/pull", Pull_hitck_end);

INCLUDE_ASM("asm/nonmatchings/pull", Pull_hitck_prev);

INCLUDE_ASM("asm/nonmatchings/pull", Pull_hitck_next);

INCLUDE_ASM("asm/nonmatchings/pull", Push_hitck);

INCLUDE_ASM("asm/nonmatchings/pull", push_stack);

INCLUDE_ASM("asm/nonmatchings/pull", WorkStackClear);

INCLUDE_ASM("asm/nonmatchings/pull", WorkStackSort);

INCLUDE_ASM("asm/nonmatchings/pull", Player_trans);

INCLUDE_ASM("asm/nonmatchings/pull", Work_trans);

INCLUDE_ASM("asm/nonmatchings/pull", Hitck_trans);
