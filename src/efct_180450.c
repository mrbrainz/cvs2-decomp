#include "common.h"
#include "plw.h"
#include "m2c.h"
void efct_ers_001806E0();
void efct_die_001806D0();

void efct_move_001804D0();
void efct0e_set();
void efct0e_set(PLW *wk) {
    PLW *temp_s0;
    PLW *temp_v0;

    temp_s0 = wk->owner;
    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))efct_move_001804D0;
        temp_v0->owner = temp_s0;
        temp_v0->unk_001 = (s8) temp_s0->unk_001;
        temp_v0->unk_08C = (s8) temp_s0->unk_548;
        temp_v0->unk_08E = 0;
        temp_v0->link = wk;
        temp_v0->unk_000 = 1;
    }
}

INCLUDE_ASM("asm/nonmatchings/efct_180450", efct_move_001804D0);

INCLUDE_ASM("asm/nonmatchings/efct_180450", efct_int_00180580);

INCLUDE_ASM("asm/nonmatchings/efct_180450", efct_mov_00180620);

void efct_die_001806D0(PLW *wk) {
    wk->unk_004 += 1;
    efct_ers_001806E0(wk);
}

void efct_ers_001806E0(PLW *wk) {
    Push_work();
}

void efct_char_set_001806F0(PLW *wk);
void efct_char_set_001806F0(PLW *wk) {
    PLW *temp_a2;
    u8 *temp_a1;
    u8 *temp_a3;
    u8 temp_v1;

    temp_a2 = wk->link;
    temp_a3 = wk->owner->cd->anim;
    temp_a1 = &temp_a3[M2C_FIELD(temp_a3, s32 *, 0xC)];
    temp_v1 = temp_a2->frame->eff_no;
    if (temp_v1 != 0) {
        wk->unk_002 = 1;
        if (wk->unk_022 == (temp_v1 = temp_a2->frame->eff_no)) {
            ef_char_move();
            return;
        }
        wk->unk_022 = (s8) temp_v1;
        ef_char_set(wk, temp_a1, (s32) temp_a2->frame->eff_no);
        return;
    }
    wk->unk_002 = 0;
    wk->unk_022 = 0;
}
