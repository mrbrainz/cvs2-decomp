#include "common.h"
#include "plw.h"
#include "m2c.h"
void efct2d_ers();
void efct2d_die();

void *Pull_work(M2C_UNK, M2C_UNK, M2C_UNK);
extern u8 efct2d_move[];
void efct2d_set();
void efct2d_set(void *arg0) {
    PLW *temp_v0;

    temp_v0 = Pull_work(0, 0, 0);
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))efct2d_move;
        temp_v0->owner = arg0;
        temp_v0->unk_001 = (s8) M2C_FIELD(arg0, s8 *, 1);
        temp_v0->unk_08C = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        temp_v0->unk_08E = 0;
        temp_v0->unk_000 = 1;
    }
}

INCLUDE_ASM("asm/nonmatchings/efct2d", efct2d_move);

INCLUDE_ASM("asm/nonmatchings/efct2d", efct2d_int);

INCLUDE_ASM("asm/nonmatchings/efct2d", efct2d_mov);

void efct2d_die(PLW *wk) {
    wk->unk_004 += 1;
    efct2d_ers(wk);
}

void efct2d_ers(PLW *wk) {
    Push_work();
}

void efct2d_char_set(PLW *wk);
void efct2d_char_set(PLW *wk) {
    PLW *temp_a2;
    u8 *temp_a3;
    u8 *temp_a1;

    temp_a2 = wk->owner;
    temp_a3 = temp_a2->cd->anim;
    temp_a1 = &temp_a3[*(s32 *)(temp_a3 + 0xC)];
    if (temp_a2->frame->eff_no != 0) {
        wk->unk_002 = 1;
        ef_char_set(wk, temp_a1, (s32) temp_a2->frame->eff_no);
        return;
    }
    wk->unk_002 = 0;
    wk->unk_022 = 0;
}
