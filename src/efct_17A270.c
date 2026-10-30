#include "common.h"
#include "plw.h"
#include "m2c.h"
void free_set();
void efct_set();
void efct_ers();
void efct_die();

void efct01_set();
void efct01_set(PLW *arg0) {
    free_set(arg0);
    efct_set(arg0);
}

void efct0f_set();
void efct0f_set(PLW *arg0) {
    free_set(arg0);
    efct_set(arg0);
}

void efct1e_set();
void efct1e_set(PLW *wk) {
    free_set(wk);
    efct_set(wk);
}

void efct22_set();
void efct22_set(PLW *arg0) {
    free_set(arg0);
    efct_set(arg0);
}

void efct25_set();
void efct25_set(PLW *arg0) {
    free_set(arg0);
    efct_set(arg0);
}

void efct26_set();
void efct26_set(PLW *arg0) {
    free_set(arg0);
    efct_set(arg0);
}

void efct29_set();
void efct29_set(PLW *arg0) {
    free_set(arg0);
    efct_set(arg0);
}

void efct2b_set();
void efct2b_set(PLW *arg0) {
    free_set(arg0);
    efct_set(arg0);
}

void efct2c_set();
void efct2c_set(PLW *wk) {
    free_set(wk);
    efct_set(wk);
}

void *Pull_work(M2C_UNK, M2C_UNK, M2C_UNK);
extern u8 free_move[];
void free_set(void *arg0) {
    void *temp_v0;

    temp_v0 = Pull_work(0, 0, 0);
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)free_move;
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
    }
}

void *Pull_work(M2C_UNK, M2C_UNK, M2C_UNK);
extern u8 efct_move[];
void efct_set(void *arg0) {
    void *temp_v0;

    temp_v0 = Pull_work(0, 0, 0);
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)efct_move;
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
    }
}

INCLUDE_ASM("asm/nonmatchings/efct_17A270", free_move);

INCLUDE_ASM("asm/nonmatchings/efct_17A270", efct_move);

INCLUDE_ASM("asm/nonmatchings/efct_17A270", free_int);

INCLUDE_ASM("asm/nonmatchings/efct_17A270", efct_int);

INCLUDE_ASM("asm/nonmatchings/efct_17A270", free_mov);

INCLUDE_ASM("asm/nonmatchings/efct_17A270", efct_mov);

void efct_die(PLW *wk) {
    wk->unk_004 += 1;
    efct_ers(wk);
}

void efct_ers(PLW *wk) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/efct_17A270", free_char_set);

void efct_char_set(PLW *wk);
void efct_char_set(PLW *wk) {
    PLW *temp_a3;
    u8 *temp_a1;
    u8 *temp_a2;
    u8 temp_v1;

    temp_a3 = wk->owner;
    temp_a2 = temp_a3->cd->anim;
    temp_a1 = &temp_a2[M2C_FIELD(temp_a2, s32 *, 0xC)];
    if (temp_a3->frame->unk_13 != 0) {
        wk->unk_002 = 1;
        if (wk->unk_022 == (temp_v1 = temp_a3->frame->unk_13)) {
            if (temp_a3->unk_14E == 0) {
                ef_char_move();
            }
        } else {
            wk->unk_022 = (s8) temp_v1;
            ef_char_set(wk, temp_a1, (s32) temp_a3->frame->unk_13);
        }
    } else {
        wk->unk_002 = 0;
        wk->unk_022 = 0;
    }
}
