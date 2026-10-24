#include "common.h"
#include "plw.h"
#include "m2c.h"
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
M2C_UNK Push_hitck();
void pshl17_00_ers();

INCLUDE_ASM("asm/nonmatchings/pshl17", pshl17_00_set);

extern void (*pshl17_00_jmp_tbl__44[])();
void pshl17_00_move();
void pshl17_00_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl17_00_jmp_tbl__44[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl17", pshl17_00_int);

M2C_UNK shell_char_move();
void pshl17_00_mov();
void pshl17_00_mov(PLW *wk) {
    PLW *temp_s0;
    s16 temp_v1;

    temp_s0 = wk->owner;
    if (pshl_hit_stop_ck() == 0) {
        wk->pos_fx_x += wk->vel_x;
        wk->pos_fx_y += wk->vel_y;
        if ((screen_lr_ck(wk) == 0) || (temp_v1 = wk->timer, wk->timer = temp_v1 - 1, (temp_v1 <= 0))) {
            wk->unk_004 = wk->unk_004 + 1;
            goto block_6;
        }
        if (wk->pos_y < temp_s0->ground_y) {
            wk->unk_002 = 0;
            wk->unk_004 = wk->unk_004 + 1;
block_6:;
        }
        shell_char_move(wk);
    }
}

extern void (*pshl17_00_die_tbl__72[2])();
void pshl17_00_die();
void pshl17_00_die(PLW *wk) {
    pshl17_00_die_tbl__72[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pshl17", pshl17_00_die0);

M2C_UNK shell_char_move();
void pshl17_00_die1();
void pshl17_00_die1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_005 = 0;
    }
    shell_char_move();
}

void pshl17_00_ers(PLW *wk) {
    Push_hitck();
}
