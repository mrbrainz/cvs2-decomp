#include "common.h"
#include "plw.h"
#include "m2c.h"
void free_set_00286F20();
void efct_set_00286F90();
void efct_ers_002873B0();
void efct_die_002873A0();

void efct24_set();
void efct24_set(PLW *arg0) {
    free_set_00286F20(arg0);
    efct_set_00286F90(arg0);
}

void *Pull_work(M2C_UNK, M2C_UNK, M2C_UNK);
extern u8 free_move_00287000[];
void free_set_00286F20(void *arg0) {
    void *temp_v0;

    temp_v0 = Pull_work(0, 0, 0);
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)free_move_00287000;
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
    }
}

void *Pull_work(M2C_UNK, M2C_UNK, M2C_UNK);
extern u8 efct_move_00287090[];
void efct_set_00286F90(void *arg0) {
    void *temp_v0;

    temp_v0 = Pull_work(0, 0, 0);
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)efct_move_00287090;
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
    }
}

INCLUDE_ASM("asm/nonmatchings/efct_286EF0", free_move_00287000);

INCLUDE_ASM("asm/nonmatchings/efct_286EF0", efct_move_00287090);

INCLUDE_ASM("asm/nonmatchings/efct_286EF0", free_int_00287120);

INCLUDE_ASM("asm/nonmatchings/efct_286EF0", efct_int_002871D0);

INCLUDE_ASM("asm/nonmatchings/efct_286EF0", free_mov_00287280);

INCLUDE_ASM("asm/nonmatchings/efct_286EF0", efct_mov_00287310);

void efct_die_002873A0(PLW *wk) {
    wk->unk_004 += 1;
    efct_ers_002873B0(wk);
}

void efct_ers_002873B0(PLW *wk) {
    Push_work();
}

void free_char_set_002873C0(PLW *wk);
void free_char_set_002873C0(PLW *wk) {
    PLW *temp_a2;
    u8 *temp_a1;
    u8 *temp_a3;

    temp_a2 = wk->owner;
    temp_a3 = temp_a2->cd->anim;
    temp_a1 = &temp_a3[M2C_FIELD(temp_a3, s32 *, 0xC)];
    if (temp_a2->frame->eff_no != 0) {
        wk->unk_002 = 1;
        if (wk->unk_022 == temp_a2->frame->eff_no) {
            ef_char_move();
            return;
        }
        wk->unk_022 = (s8) temp_a2->frame->eff_no;
        ef_char_set(wk, temp_a1, (s32) temp_a2->frame->eff_no);
        return;
    }
    wk->unk_002 = 0;
    wk->unk_022 = 0;
}

void efct_char_set_00287440(PLW *wk);
void efct_char_set_00287440(PLW *wk) {
    PLW *temp_a2;
    u8 *temp_a1;
    u8 *temp_a3;

    temp_a2 = wk->owner;
    temp_a3 = temp_a2->cd->anim;
    temp_a1 = &temp_a3[M2C_FIELD(temp_a3, s32 *, 0xC)];
    if (temp_a2->frame->unk_13 != 0) {
        wk->unk_002 = 1;
        if (wk->unk_022 == temp_a2->frame->unk_13) {
            ef_char_move();
            return;
        }
        wk->unk_022 = (s8) temp_a2->frame->unk_13;
        ef_char_set(wk, temp_a1, (s32) temp_a2->frame->unk_13);
        return;
    }
    wk->unk_002 = 0;
    wk->unk_022 = 0;
}

void pls24_move();
s32 pls24_set();
s32 pls24_set(PLW *arg0, s32 arg1) {
    PLW *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))pls24_move;
        temp_v0->unk_020 = (s8) arg1;
        temp_v0->owner = arg0;
        temp_v0->unk_001 = (s8) arg0->unk_001;
        temp_v0->unk_08C = (s8) arg0->unk_548;
        temp_v0->unk_08E = 0;
        temp_v0->unk_000 = 1;
    }
    return (s32) temp_v0;
}

INCLUDE_ASM("asm/nonmatchings/efct_286EF0", pls24_move);
