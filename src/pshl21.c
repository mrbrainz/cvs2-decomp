#include "common.h"
#include "plw.h"
#include "m2c.h"
static void pshl21_rate_move();
extern void (*pshl21_00_die_tbl__90[])();
void pshl21_00_die();
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
M2C_UNK Push_hitck();
void pshl21_00_ers();

static void pshl21_00_move();
s32 pshl21_set();
s32 pshl21_set(PLW *arg0, s32 arg1) {
    PLW *temp_v0;

    temp_v0 = (void *) (Pull_hitck(0, 0x80, 0));
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))pshl21_00_move;
        temp_v0->owner = arg0;
        temp_v0->unk_001 = (s8) arg0->unk_001;
        temp_v0->unk_08C = (s8) arg0->unk_548;
        temp_v0->unk_08E = 0;
        temp_v0->unk_020 = (s8) arg1;
        temp_v0->unk_142 = (u8) arg0->unk_142;
        temp_v0->unk_0AF = (s8) arg0->unk_0AF;
        temp_v0->unk_15A = (s16) arg0->unk_15A;
        temp_v0->unk_15C = (u8) arg0->unk_15C;
        temp_v0->unk_000 = 1;
        temp_v0->unk_024 = 2;
    }
    arg0->shell = temp_v0;
    return (s32) temp_v0;
}

extern void (*pshl21_00_jmp_tbl__44[])();
static void pshl21_00_move();
static void pshl21_00_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl21_00_jmp_tbl__44[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl21", pshl21_00_int);

M2C_UNK shell_char_move();
M2C_UNK shell_char_move();
M2C_UNK shell_char_move();
void pshl21_00_mov(PLW *wk);
void pshl21_00_mov(PLW *wk) {
    s16 temp_v1_3;
    s8 temp_v1;
    s32 temp_v1_2;

    if (pshl_hit_stop_ck() == 0) {
        if (wk->unk_005 != 0) {
            temp_v1 = wk->unk_006;
            if (temp_v1 == 0) {
                wk->unk_006 = temp_v1 + 1;
                *(u8 *)&wk->unk_08F = 2;
                shell_char_move(wk);
            } else {
                temp_v1_2 = *(volatile u8 *)&wk->unk_08F - 1;
                *(u8 *)&wk->unk_08F = temp_v1_2;
                if ((u8)temp_v1_2 == 0) {
                    wk->unk_000 = 1;
                    wk->unk_004 = 1;
                    wk->unk_005 = 0;
                    wk->unk_006 = 0;
                    wk->step = 0;
                    pshl_tbl_set((s32) wk, (s32) (u8) wk->unk_020);
                }
            }
            return;
        }
        {
            if (screen_lr_ck(wk) == 0) {
                wk->unk_002 = 0;
                wk->timer2 = 1;
                wk->unk_004 += 1;
                wk->unk_005 = 0;
                wk->unk_006 = 0;
                wk->step = 0;
                goto block_11;
            }
            temp_v1_3 = wk->timer;
            wk->timer = temp_v1_3 - 1;
            if (temp_v1_3 <= 0) {
                wk->unk_000 = 2;
                wk->timer2 = 1;
                wk->unk_004 += 1;
                wk->unk_005 = 0;
                wk->unk_006 = 0;
                wk->step = 0;
block_11:;
            }
            shell_char_move(wk);
            pshl21_rate_move(wk);
        }
    }
}

void pshl21_00_die(PLW *wk) {
    pshl21_00_die_tbl__90[wk->unk_005]();
}

void pshl21_00_die1();
void pshl21_00_die0(PLW *wk);
void pshl21_00_die0(PLW *wk) {
    PLW *owner;
    PLW *opp;

    owner = wk->owner;
    opp = owner->opp;
    wk->unk_005 += 1;
    if (wk->unk_14F[2] != 0) {
        opp->unk_1D6 -= 1;
        if (opp->shell == wk) {
            opp->shell = 0;
        }
    } else {
        owner->unk_1D6 -= 1;
        owner->shell = 0;
    }
    wk->acc_x = -wk->vel_x / 24;
    pshl21_00_die1(wk);
}

void pshl21_00_die1(PLW *wk) {
    u8 *temp_a1;
    u8 *temp_a1_2;
    PLW *hp_owner = wk->owner;

    wk->unk_005 += 1;
    temp_a1 = hp_owner->cd->anim;
    temp_a1_2 = &temp_a1[M2C_FIELD(temp_a1, s32 *, 8)];
    if (wk->timer2 == 0) {
        wk->unk_005 += 1;
        wk->vel_x = 0;
        wk->acc_x = 0;
        if (wk->unk_020 <= 0) {
            shell_char_set(wk, temp_a1_2, 8);
        } else {
            shell_char_set(wk, temp_a1_2, 9);
        }
    } else {
        if (wk->unk_020 <= 0) {
            shell_char_set(wk, temp_a1_2, 6);
        } else {
            shell_char_set(wk, temp_a1_2, 7);
        }
        wk->vel_x = wk->vel_x / 2;
    }
    shell_char_move(wk);
    pshl21_rate_move(wk);
}

void pshl21_00_die2();
void pshl21_00_die2(PLW *wk) {
    shell_char_move();
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_005 = 0;
        return;
    }
    pshl21_rate_move(wk);
}

void pshl21_00_die3();
void pshl21_00_die3(PLW *wk) {
    shell_char_move();
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_005 = 0;
    }
}

void pshl21_00_ers(PLW *wk) {
    Push_hitck();
}

static void pshl21_rate_move(PLW *wk) {
    s32 temp_a1;

    temp_a1 = wk->vel_x;
    if (temp_a1 != 0) {
        M2C_FIELD(wk, s32 *, 0x3C) = (s32) (M2C_FIELD(wk, s32 *, 0x3C) + temp_a1);
        wk->vel_x += wk->acc_x;
        if ((wk->vel_x * wk->acc_x) > 0) {
            wk->vel_x = 0;
            wk->acc_x = 0;
        }
    }
}
