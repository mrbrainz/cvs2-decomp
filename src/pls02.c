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

void ty00_m00();
void ty00_m00(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    ef_char_move();
    pl_rate_add(wk);
    if (wk->pos_y < M2C_FIELD(temp_s0, s16 *, 0x20E)) {
        wk->unk_005 += 1;
        temp_v1 = temp_s0->cd->anim;
        ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 1);
        pl_land_sd(temp_s0);
    }
}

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

M2C_UNK ef_phit_spe_set(PLW *, M2C_UNK, M2C_UNK);
M2C_UNK pl_punch1_sd(PLW *);
void ty00_m02();
void ty00_m02(PLW *wk) {
    PLW *temp_s1;
    u8 *temp_v1;

    temp_s1 = wk->owner;
    ef_char_move();
    if (temp_s1->unk_3C0[1] == 1) {
        wk->unk_005 += 1;
        temp_v1 = temp_s1->cd->anim;
        ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 2);
        ef_phit_spe_set(wk, 0, 0x30);
        pl_punch1_sd(temp_s1);
        wk->unk_090 = 0x40000;
        wk->unk_098 = 0;
        wk->unk_094 = 0;
        wk->unk_09C = 0;
        if (wk->dir != 0) {
            wk->unk_090 = -wk->unk_090;
            wk->unk_098 = -wk->unk_098;
        }
    }
}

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
