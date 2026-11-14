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


static void pshl17_00_move();
void pshl17_00_set(void *arg0, s8 arg1) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_hitck(0, 0x80, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(), 0x10) = pshl17_00_move;
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x20) = arg1;
        M2C_FIELD(temp_v0, u8 *, 0x142) = (u8) M2C_FIELD(arg0, u8 *, 0x142);
        M2C_FIELD(temp_v0, u8 *, 0x15C) = (u8) M2C_FIELD(arg0, u8 *, 0x15C);
        M2C_FIELD(temp_v0, s8 *, 0xAF) = (s8) M2C_FIELD(arg0, s8 *, 0xAF);
        M2C_FIELD(temp_v0, s16 *, 0x15A) = (s16) M2C_FIELD(arg0, s16 *, 0x15A);
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, s8 *, 0x24) = 2;
        M2C_FIELD(arg0, u8 *, 0x1D6) += 1;
    }
    M2C_FIELD(arg0, void **, 0x3AC) = temp_v0;
}

extern void (*pshl17_00_jmp_tbl__44[])();
static void pshl17_00_move();
static void pshl17_00_move(PLW *wk) {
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

void pshl17_00_die0(PLW *wk);
void pshl17_00_die0(PLW *wk) {
    PLW *temp_v1;
    PLW *temp_a1;
    u8 *temp_v1_2;

    temp_v1 = wk->owner;
    temp_a1 = temp_v1->opp;
    wk->unk_005 += 1;
    if (wk->unk_14F[2] != 0) {
        temp_a1->unk_1D6 -= 1;
        if (temp_a1->shell == wk) {
            temp_a1->shell = 0;
        }
    } else {
        temp_v1->unk_1D6 -= 1;
        temp_v1->shell = 0;
    }
    temp_v1_2 = temp_v1->cd->anim;
    shell_char_set(wk, &temp_v1_2[M2C_FIELD(temp_v1_2, s32 *, 8)], 3);
}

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
