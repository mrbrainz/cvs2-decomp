#include "common.h"
#include "plw.h"
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
M2C_UNK Push_hitck();
void pshl23_ers();

INCLUDE_ASM("asm/nonmatchings/pshl23", pshl23_set);

extern void (*pshl23_jmp_tbl__53[])();
void pshl23_move();
void pshl23_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl23_jmp_tbl__53[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl23", pshl23_int);

void pshl23_mov();
void pshl23_mov(PLW *wk) {
    PLW *temp_s0;
    s16 temp_a0;

    temp_s0 = wk->owner;
    if (pshl_hit_stop_ck() == 0) {
        shell_char_move(wk);
        if (wk->frm_03 == 0) {
            wk->pos_fx_x += wk->vel_x;
            wk->pos_fx_y += wk->vel_y;
        }
        if (screen_lr_ck(wk) == 0) {
            wk->unk_004 += 1;
            wk->unk_002 = 0;
            return;
        }
        temp_a0 = wk->timer;
        wk->timer = temp_a0 - 1;
        if (temp_a0 <= 0) {
            wk->unk_004 = wk->unk_004 + 1;
            goto block_9;
        }
        if (wk->pos_y < temp_s0->ground_y) {
            wk->unk_004 = wk->unk_004 + 1;
block_9:;
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/pshl23", pshl23_die);

void pshl23_ers(PLW *wk) {
    Push_hitck();
}
