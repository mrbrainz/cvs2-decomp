#include "common.h"
#include "plw.h"
#include "m2c.h"
extern void (*type00_mov_tbl__68[])();
void type00_mov();
void pls02_ers();
void pls02_die();

INCLUDE_ASM("asm/nonmatchings/pls02", pls02_set);

INCLUDE_ASM("asm/nonmatchings/pls02", pls02_move);

extern void (*pls02_jmp_tbl__53[])();
void type00_move();
void type00_move(PLW *wk) {
    pls02_jmp_tbl__53[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pls02", type00_int);

void type00_mov(PLW *wk) {
    type00_mov_tbl__68[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pls02", ty00_m00);

M2C_UNK ef_char_set(PLW *, u8 *, M2C_UNK);
void ty00_m01();
void ty00_m01(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    ef_char_move();
    if (M2C_FIELD(temp_s0, s16 *, 0x1E) != 0) {
        wk->unk_005 += 1;
        temp_v1 = temp_s0->cd->anim;
        ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 3);
    }
}

INCLUDE_ASM("asm/nonmatchings/pls02", ty00_m02);

M2C_UNK pl_rate_add(PLW *);
s32 screen_lr_ck(PLW *);
void ty00_m03();
void ty00_m03(PLW *wk) {
    ef_char_move();
    pl_rate_add(wk);
    if (screen_lr_ck(wk) == 0) {
        wk->unk_004 += 1;
        wk->unk_002[0] = 0;
    }
}

void pls02_die(PLW *wk) {
    wk->unk_004 += 1;
    pls02_ers(wk);
}

void pls02_ers(PLW *wk) {
    Push_work();
}
