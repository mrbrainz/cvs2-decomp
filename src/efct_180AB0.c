#include "common.h"
#include "plw.h"
#include "m2c.h"
void free_set_00180AE0();
void efct_set_00180B50();
void efct_ers_00180F90();
void efct_die_00180F80();

void efct11_set();
void efct11_set(PLW *arg0) {
    free_set_00180AE0(arg0);
    efct_set_00180B50(arg0);
}

void *Pull_work(M2C_UNK, M2C_UNK, M2C_UNK);
extern u8 free_move_00180BC0[];
void free_set_00180AE0(void *arg0) {
    void *temp_v0;

    temp_v0 = Pull_work(0, 0, 0);
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)free_move_00180BC0;
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
    }
}

void *Pull_work(M2C_UNK, M2C_UNK, M2C_UNK);
extern u8 efct_move_00180C90[];
void efct_set_00180B50(void *arg0) {
    void *temp_v0;

    temp_v0 = Pull_work(0, 0, 0);
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)efct_move_00180C90;
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
    }
}

INCLUDE_ASM("asm/nonmatchings/efct_180AB0", free_move_00180BC0);

INCLUDE_ASM("asm/nonmatchings/efct_180AB0", efct_move_00180C90);

INCLUDE_ASM("asm/nonmatchings/efct_180AB0", free_int_00180D60);

INCLUDE_ASM("asm/nonmatchings/efct_180AB0", efct_int_00180E00);

INCLUDE_ASM("asm/nonmatchings/efct_180AB0", free_mov_00180EA0);

INCLUDE_ASM("asm/nonmatchings/efct_180AB0", efct_mov_00180F10);

void efct_die_00180F80(PLW *wk) {
    wk->unk_004 += 1;
    efct_ers_00180F90(wk);
}

void efct_ers_00180F90(PLW *wk) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/efct_180AB0", free_char_set_00180FA0);

INCLUDE_ASM("asm/nonmatchings/efct_180AB0", efct_char_set_00181030);
