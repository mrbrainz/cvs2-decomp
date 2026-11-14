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
void pshl23_ers();

INCLUDE_ASM("asm/nonmatchings/pshl23", pshl23_set);

extern void (*pshl23_jmp_tbl__53[])();
static void pshl23_move();
static void pshl23_move(PLW *wk) {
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

void pshl23_die(PLW *arg0, s32 arg1, s32 arg2);
void pshl23_die(PLW *arg0, s32 arg1, s32 arg2) {
    PLW *temp_a1;
    PLW *temp_v1;
    s8 temp_v0;
    u8 *temp_v1_2;

    temp_v1 = arg0->owner;
    temp_v0 = arg0->unk_005;
    temp_a1 = temp_v1->opp;
    if (temp_v0 == 0) {
        arg0->unk_005 = temp_v0 + 1;
        if (arg0->unk_14F[2] != 0) {
            temp_a1->unk_1D6 -= 1;
            if (temp_a1->shell == arg0) {
                temp_a1->shell = 0;
            }
        } else {
            temp_v1->unk_1D6 -= 1;
            temp_v1->shell = 0;
        }
        temp_v1_2 = temp_v1->cd->anim;
        shell_char_set(arg0, temp_v1_2 + M2C_FIELD(temp_v1_2, s32 *, 8), 1);
        return;
    }
    shell_char_move((s32) arg0, (s32) temp_a1, arg2);
    if ((s8) arg0->frm_flags < 0) {
        arg0->unk_004 += 1;
        arg0->unk_005 = 0;
    }
}

void pshl23_ers(PLW *wk) {
    Push_hitck();
}
