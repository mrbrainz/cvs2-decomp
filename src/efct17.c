#include "common.h"
#include "plw.h"
#include "m2c.h"
void free_set_00181E80();
void efct_set_00181EF0();
void efct17_ers();
void efct17_die();

void efct17_set();
void efct17_set(PLW *wk) {
    free_set_00181E80(wk);
    efct_set_00181EF0(wk);
}

void *Pull_work(M2C_UNK, M2C_UNK, M2C_UNK);
extern u8 free17_move[];
void free_set_00181E80(void *arg0) {
    void *temp_v0;

    temp_v0 = Pull_work(0, 0, 0);
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)free17_move;
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
    }
}

void *Pull_work(M2C_UNK, M2C_UNK, M2C_UNK);
extern u8 efct17_move[];
void efct_set_00181EF0(void *arg0) {
    void *temp_v0;

    temp_v0 = Pull_work(0, 0, 0);
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)efct17_move;
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
    }
}

INCLUDE_ASM("asm/nonmatchings/efct17", free17_move);

INCLUDE_ASM("asm/nonmatchings/efct17", efct17_move);

INCLUDE_ASM("asm/nonmatchings/efct17", free17_int);

INCLUDE_ASM("asm/nonmatchings/efct17", efct17_int);

INCLUDE_ASM("asm/nonmatchings/efct17", free17_mov);

INCLUDE_ASM("asm/nonmatchings/efct17", efct17_mov);

void efct17_die(PLW *wk) {
    wk->unk_004 += 1;
    efct17_ers(wk);
}

void efct17_ers(PLW *wk) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/efct17", free17_char_set);

INCLUDE_ASM("asm/nonmatchings/efct17", efct17_char_set);
