#include "common.h"
#include "plw.h"
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/pull", Work_init);

extern u8 Work_chain_ctr[];
extern u8 Work_chain_end[];
extern u8 Work_chain_top[];
void Work_chain_init(s32 arg0);
void Work_chain_init(s32 arg0) {
    void *var_s0;
    void **temp_s1;
    s32 temp_s2;
    s32 temp_s3;

    temp_s3 = arg0 & 0xFF;
    temp_s2 = temp_s3 * 4;
    temp_s1 = (void *) (Work_chain_top + temp_s2);
    var_s0 = *temp_s1;
    if (var_s0 != 0) {
        do {
            Push_work(var_s0);
            var_s0 = M2C_FIELD(var_s0, void **, 0xC);
        } while (var_s0 != 0);
    }
    *temp_s1 = 0;
    *(s32 *)(Work_chain_end + temp_s2) = 0;
    *(s16 *)(Work_chain_ctr + (temp_s3 * 2)) = 0;
}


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

void Pull_work_top(void *arg0, void *arg1, s32 arg2);
void Pull_work_top(void *arg0, void *arg1, s32 arg2) {
    s32 temp_a0;
    void **temp_a0_2;
    void **temp_a2;

    temp_a0 = (arg2 & 0xFF) * 4;
    temp_a2 = (void *) ((u8 *)Work_chain_top + temp_a0);
    if (*temp_a2 == 0) {
        temp_a0_2 = (void **)((u8 *)Work_chain_end + temp_a0);
        if (*temp_a0_2 == 0) {
            *temp_a0_2 = arg1;
            *temp_a2 = arg1;
            return;
        }
    }
    M2C_FIELD(arg1, s32 *, 8) = 0;
    M2C_FIELD(arg1, void **, 0xC) = (void *) *temp_a2;
    M2C_FIELD(*temp_a2, void **, 8) = arg1;
    *temp_a2 = arg1;
}

void Pull_work_end(s32 unused, void *arg1, s32 arg2);
void Pull_work_end(s32 unused, void *arg1, s32 arg2) {
    s32 temp_a0;
    void **temp_a0_2;
    void **temp_a2;
    void **temp_a3;

    temp_a0 = (arg2 & 0xFF) * 4;
    temp_a3 = (void *) ((u8 *)Work_chain_top + temp_a0);
    if (*temp_a3 == 0) {
        temp_a2 = (void *) ((u8 *)Work_chain_end + temp_a0);
        if (*temp_a2 == 0) {
            *temp_a2 = arg1;
            *temp_a3 = arg1;
            return;
        }
    }
    temp_a0_2 = (void *) ((u8 *)Work_chain_end + temp_a0);
    M2C_FIELD(arg1, s32 *, 0xC) = 0;
    M2C_FIELD(arg1, void **, 8) = (void *) *temp_a0_2;
    M2C_FIELD(*temp_a0_2, void **, 0xC) = arg1;
    *temp_a0_2 = arg1;
}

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

extern M2C_UNK Hitck_chain_end;
void Pull_hitck_top(void *arg0, void *arg1, s32 arg2);
void Pull_hitck_top(void *arg0, void *arg1, s32 arg2) {
    s32 temp_a0;
    void **temp_a0_2;
    void **temp_a2;

    temp_a0 = (arg2 & 0xFF) * 4;
    temp_a2 = (void **) ((u8 *) &Hitck_chain_top + temp_a0);
    if (*temp_a2 == 0) {
        temp_a0_2 = (void **) ((u8 *) &Hitck_chain_end + temp_a0);
        if (*temp_a0_2 == 0) {
            *temp_a0_2 = arg1;
            *temp_a2 = arg1;
            return;
        }
    }
    M2C_FIELD(arg1, s32 *, 8) = 0;
    M2C_FIELD(arg1, void **, 0xC) = (void *) *temp_a2;
    M2C_FIELD(*temp_a2, void **, 8) = arg1;
    *temp_a2 = arg1;
}

extern M2C_UNK Hitck_chain_end;
void Pull_hitck_end(void *arg0, void *arg1, s32 arg2);
void Pull_hitck_end(void *arg0, void *arg1, s32 arg2) {
    s32 temp_a0;
    void **temp_a0_2;
    void **temp_a2;
    void **temp_a3;

    temp_a0 = (arg2 & 0xFF) * 4;
    temp_a3 = (void **) ((char *) &Hitck_chain_top + temp_a0);
    if (*temp_a3 == 0) {
        temp_a2 = (void **) ((char *) &Hitck_chain_end + temp_a0);
        if (*temp_a2 == 0) {
            *temp_a2 = arg1;
            *temp_a3 = arg1;
            return;
        }
        goto block_4;
    }
block_4:
    temp_a0_2 = (void **) ((char *) &Hitck_chain_end + temp_a0);
    M2C_FIELD(arg1, s32 *, 0xC) = 0;
    M2C_FIELD(arg1, void **, 8) = (void *) *temp_a0_2;
    M2C_FIELD(*temp_a0_2, void **, 0xC) = arg1;
    *temp_a0_2 = arg1;
}

INCLUDE_ASM("asm/nonmatchings/pull", Pull_hitck_prev);

INCLUDE_ASM("asm/nonmatchings/pull", Pull_hitck_next);

INCLUDE_ASM("asm/nonmatchings/pull", Push_hitck);

INCLUDE_ASM("asm/nonmatchings/pull", push_stack);

INCLUDE_ASM("asm/nonmatchings/pull", WorkStackClear);

INCLUDE_ASM("asm/nonmatchings/pull", WorkStackSort);

INCLUDE_ASM("asm/nonmatchings/pull", Player_trans);

INCLUDE_ASM("asm/nonmatchings/pull", Work_trans);

INCLUDE_ASM("asm/nonmatchings/pull", Hitck_trans);
