#include "common.h"
#include "plw.h"
#include "m2c.h"
void efct0b_die();
s32 Push_work();
void efct0b_ers();

void *Pull_work(M2C_UNK, M2C_UNK, M2C_UNK);
extern u8 efct0b_move[];
s32 efct0b_set();
s32 efct0b_set(void *arg0) {
    PLW *temp_v0;

    temp_v0 = Pull_work(0, 0, 0);
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))efct0b_move;
        temp_v0->owner = arg0;
        temp_v0->unk_001 = (s8) M2C_FIELD(arg0, s8 *, 1);
        temp_v0->unk_08C = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        temp_v0->unk_08E = 1;
        temp_v0->unk_000 = 1;
    }
    return (s32) temp_v0;
}

INCLUDE_ASM("asm/nonmatchings/efct0b", efct0b_move);

INCLUDE_ASM("asm/nonmatchings/efct0b", efct0b_int);

void efct0b_char_set(PLW *wk);
void efct0b_mov(PLW *wk);
void efct0b_mov(PLW *wk) {
    typedef struct { float x, y, z; } EffectPosition;
    PLW *temp_s0;

    temp_s0 = wk->owner;
    if (wk->unk_001 != temp_s0->unk_001) {
        Push_work();
        return;
    }
    efct0b_char_set(wk);
    wk->dir = temp_s0->dir;
    *(EffectPosition *)((char *)wk + 0x3C) = *(EffectPosition *)((char *)temp_s0 + 0x3C);
}

void efct0b_die(PLW *wk) {
    wk->unk_004 += 1;
    wk->unk_002 = 0;
}

void efct0b_ers(PLW *wk) {
    Push_work();
}

void efct0b_char_set(PLW *wk) {
    PLW *temp_a3;
    u8 *temp_a1;
    u8 *temp_a2;
    u8 temp_v1;

    temp_a3 = wk->owner;
    temp_a2 = temp_a3->cd->anim;
    temp_a1 = &temp_a2[M2C_FIELD(temp_a2, s32 *, 0xC)];
    if (temp_a3->frame->eff_no != 0) {
        wk->unk_002 = 1;
        if (wk->unk_022 == (temp_v1 = temp_a3->frame->eff_no)) {
            if (temp_a3->unk_14E == 0) {
                ef_char_move();
            }
        } else {
            wk->unk_022 = (s8) temp_v1;
            ef_char_set(wk, temp_a1, (s32) temp_a3->frame->eff_no);
        }
    } else {
        wk->unk_002 = 0;
        wk->unk_022 = 0;
    }
}

extern u8 efct0b_move2[];
void efct0b_set2();
void efct0b_set2(void *arg0) {
    PLW *temp_v0;

    temp_v0 = Pull_work(0, 0, 0);
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))efct0b_move2;
        temp_v0->owner = arg0;
        temp_v0->unk_001 = (s8) M2C_FIELD(arg0, s8 *, 1);
        temp_v0->unk_08C = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        temp_v0->unk_08E = 1;
        temp_v0->unk_000 = 1;
    }
}

INCLUDE_ASM("asm/nonmatchings/efct0b", efct0b_move2);

INCLUDE_ASM("asm/nonmatchings/efct0b", efct0b_int2);

INCLUDE_ASM("asm/nonmatchings/efct0b", efct0b_mov2);
