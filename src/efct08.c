#include "common.h"
#include "plw.h"
#include "m2c.h"
void efct08_ers();
void efct08_die();

void *Pull_work(M2C_UNK, M2C_UNK, M2C_UNK);
extern u8 efct08_move[];
void efct08_set();
void efct08_set(void *arg0) {
    void *temp_v0;

    temp_v0 = Pull_work(0, 0, 0);
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)efct08_move;
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
    }
}

INCLUDE_ASM("asm/nonmatchings/efct08", efct08_move);

INCLUDE_ASM("asm/nonmatchings/efct08", efct08_int);

INCLUDE_ASM("asm/nonmatchings/efct08", efct08_mov);

void efct08_die(PLW *wk) {
    wk->unk_004 += 1;
    efct08_ers(wk);
}

void efct08_ers(PLW *wk) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/efct08", efct08_char_set);

void *Pull_work(M2C_UNK, M2C_UNK, M2C_UNK);
extern u8 efct08_mask_move[];
s32 efct08_mask_set();
s32 efct08_mask_set(void *arg0) {
    void *temp_v0;

    temp_v0 = Pull_work(0, 0, 0);
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)efct08_mask_move;
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
    }
    return (s32) temp_v0;
}

extern u8 mask_move[];
void mask_set();
void mask_set(void *arg0) {
    void *temp_v0;

    temp_v0 = Pull_work(0, 0, 0);
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)mask_move;
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
    }
}

INCLUDE_ASM("asm/nonmatchings/efct08", efct08_mask_move);

INCLUDE_ASM("asm/nonmatchings/efct08", efct08_mask_int);

INCLUDE_ASM("asm/nonmatchings/efct08", efct08_mask_mov);

INCLUDE_ASM("asm/nonmatchings/efct08", mask_char_set);

void mask_remove_ck();
void mask_remove_ck(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    if (!(Rnd() & 3)) {
        wk->unk_01C[6] = 0x10;
        CpSnd_pl_vo_Req(temp_s0, 2);
        mask_set(temp_s0);
    }
}

INCLUDE_ASM("asm/nonmatchings/efct08", mask_move);

INCLUDE_ASM("asm/nonmatchings/efct08", mask_int);

INCLUDE_ASM("asm/nonmatchings/efct08", mask_mov);

INCLUDE_ASM("asm/nonmatchings/efct08", mask_mv0);

INCLUDE_ASM("asm/nonmatchings/efct08", mask_mv1);

INCLUDE_ASM("asm/nonmatchings/efct08", mask_char_set2);

extern u8 efct08_nail_move[];
s32 efct08_nail_set();
s32 efct08_nail_set(PLW *arg0) {
    void *temp_v0;

    temp_v0 = Pull_work(0, 0, 0);
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)efct08_nail_move;
        M2C_FIELD(temp_v0, PLW **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) arg0->unk_001;
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) arg0->unk_548;
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
    }
    return (s32) temp_v0;
}

extern u8 nail_move[];
void nail_set();
void nail_set(void *arg0) {
    void *temp_v0;

    temp_v0 = Pull_work(0, 0, 0);
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)nail_move;
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
    }
}

INCLUDE_ASM("asm/nonmatchings/efct08", efct08_nail_move);

INCLUDE_ASM("asm/nonmatchings/efct08", efct08_nail_int);

INCLUDE_ASM("asm/nonmatchings/efct08", efct08_nail_mov);

INCLUDE_ASM("asm/nonmatchings/efct08", nail_char_set);

INCLUDE_ASM("asm/nonmatchings/efct08", nail_remove_ck);

INCLUDE_ASM("asm/nonmatchings/efct08", nail_move);

INCLUDE_ASM("asm/nonmatchings/efct08", nail_int);

INCLUDE_ASM("asm/nonmatchings/efct08", nail_mov);

INCLUDE_ASM("asm/nonmatchings/efct08", nail_mv0);

INCLUDE_ASM("asm/nonmatchings/efct08", nail_mv1);

INCLUDE_ASM("asm/nonmatchings/efct08", nail_char_set2);
