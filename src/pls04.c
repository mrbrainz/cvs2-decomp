#include "common.h"
#include "plw.h"
#include "m2c.h"
s32 Push_work();
void pls04_ers();

INCLUDE_ASM("asm/nonmatchings/pls04", pls04_set);

INCLUDE_ASM("asm/nonmatchings/pls04", free_set_00275F70);

INCLUDE_ASM("asm/nonmatchings/pls04", pls04_move);

INCLUDE_ASM("asm/nonmatchings/pls04", pls04_int);

void pls04_mov();
void pls04_mov(PLW *wk) {
    PLW *temp_s0;
    s8 temp_a0_2;
    s8 temp_a1;
    u16 temp_a0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    ef_char_move();
    wk->pos_x = temp_s0->pos_x;
    temp_a1 = temp_s0->unk_004;
    if ((temp_a1 == 1) && (temp_s0->unk_005 == 7) && (temp_s0->unk_01C[4] == 2)) {
        if (temp_s0->frm_03 != 2) {
            wk->unk_004 += 1;
            wk->unk_002[0] = 0;
        }
    } else {
        if ((u8) temp_s0->unk_190[2] != 0) {
            wk->unk_004 += 1;
            wk->unk_002[0] = 0;
            return;
        }
        if ((temp_a1 != 1) || (temp_s0->unk_005 != 0) || (temp_s0->unk_006 != 7) || ((temp_a0 = (u16) temp_s0->unk_200, (temp_a0 != 3)) && (temp_a0 != 4)) || ((temp_a0_2 = temp_s0->step, (temp_a0_2 != 2)) && (temp_a0_2 != 3))) {
            wk->unk_004 += 1;
            temp_v1 = temp_s0->cd->anim;
            ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 8);
        }
    }
}

void pls04_die();
void pls04_die(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        pls04_ers();
        return;
    }
    ef_char_move();
}

void pls04_ers(PLW *wk) {
    Push_work();
}
