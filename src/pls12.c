#include "common.h"
#include "plw.h"
#include "m2c.h"
extern void (*pls12_jmp_tbl__65[])();
void pls12_move00();
s32 Push_work();
void pls12_ers();
void pls12_die();

void free_set_0027C770(PLW *, s32);
void pls12_set();
void pls12_set(PLW *arg0, s32 arg1) {
    u32 temp_v1;

    temp_v1 = arg1 & 0xFF;
    switch (temp_v1) {
    case 0:
        free_set_0027C770(arg0, 0);
        return;
    case 1:
        free_set_0027C770(arg0, 1);
        return;
    case 2:
        free_set_0027C770(arg0, 2);
        return;
    case 3:
        free_set_0027C770(arg0, 3);
        return;
    case 4:
        free_set_0027C770(arg0, 4);
        return;
    case 5:
        free_set_0027C770(arg0, 5);
        /* fallthrough */
    default:
        return;
    }
}

void pls12_move();
void free_set_0027C770(PLW *arg0, s32 arg1) {
    PLW *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))pls12_move;
        temp_v0->owner = arg0;
        temp_v0->unk_001 = (s8) arg0->unk_001;
        temp_v0->unk_08C = (s8) arg0->unk_08C;
        temp_v0->unk_020 = (s8) arg1;
        temp_v0->unk_000 = 1;
        temp_v0->unk_024 = 3;
    }
}

INCLUDE_ASM("asm/nonmatchings/pls12", pls12_move);

void pls12_move00(PLW *wk) {
    pls12_jmp_tbl__65[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pls12", pls12_int);

extern void (*pls12_mjmp_tbl0__78[2])();
void pls12_mov();
void pls12_mov(PLW *wk) {
    pls12_mjmp_tbl0__78[wk->unk_005]();
}

s32 screen_lr_ck();
void pls12_mov00(PLW *wk);
void pls12_mov00(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    if (wk->dir == 0) {
        wk->vel_x += wk->acc_x;
        wk->pos_fx_x -= wk->vel_x;
    } else {
        wk->vel_x += wk->acc_x;
        wk->pos_fx_x = wk->pos_fx_x + wk->vel_x;
    }
    wk->vel_y += wk->acc_y;
    wk->pos_fx_y += wk->vel_y;
    if (screen_lr_ck(wk) == 0) {
        wk->unk_005 += 1;
    } else if (((temp_s0->unk_004 != 1) && (temp_s0->unk_005 != 1)) || (wk->pos_y < temp_s0->ground_y)) {
        wk->unk_005 += 1;
        wk->pos_y = temp_s0->ground_y;
        wk->pos_y_frac = 0;
        temp_v1 = temp_s0->cd->anim;
        ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 0x11);
    }
    ef_char_move(wk);
}

void pls12_mov01();
void pls12_mov01(PLW *wk) {
    if (screen_lr_ck() == 0) {
        wk->unk_004 += 1;
    }
}

extern void (*pls12_jmp_tbl1__104[])();
void pls12_move01();
void pls12_move01(PLW *wk) {
    if (Sys->unk_13F[3] == 0) {
        pls12_jmp_tbl1__104[wk->unk_004]();
    }
}

INCLUDE_ASM("asm/nonmatchings/pls12", pls12_int1);

extern void (*pls12_mjmp_tbl1__119[2])();
void pls12_mov1();
void pls12_mov1(PLW *wk) {
    pls12_mjmp_tbl1__119[wk->unk_005]();
}

void pls12_mov10(PLW *wk);
void pls12_mov10(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    if (wk->dir == 0) {
        wk->vel_x += wk->acc_x;
        wk->pos_fx_x -= wk->vel_x;
    } else {
        wk->vel_x += wk->acc_x;
        wk->pos_fx_x += wk->vel_x;
    }
    wk->vel_y += wk->acc_y;
    wk->pos_fx_y += wk->vel_y;
    if (screen_lr_ck(wk) == 0) {
        wk->unk_005 += 1;
    } else {
        if ((temp_s0->unk_004 != 1) && (temp_s0->unk_005 != 1)) {
            wk->unk_004 = wk->unk_004 + 1;
            goto block_13;
        }
        if (wk->dir != 0) {
            if (!(((f32) temp_s0->pos_x + (72.0f * temp_s0->unk_048)) < (f32) wk->pos_x)) {
                wk->unk_004 = wk->unk_004 + 1;
                goto block_13;
            }
        } else if (((f32) temp_s0->pos_x - (72.0f * temp_s0->unk_048)) <= (f32) wk->pos_x) {
            wk->unk_004 = wk->unk_004 + 1;
block_13:;
        }
    }
    ef_char_move(wk);
}

void pls12_mov11();
void pls12_mov11(PLW *wk) {
    if (screen_lr_ck() == 0) {
        wk->unk_004 += 1;
    }
}

extern void (*pls12_jmp_tbl2__151[])();
void pls12_move02();
void pls12_move02(PLW *wk) {
    pls12_jmp_tbl2__151[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pls12", pls12_int2);

extern void (*pls12_mjmp_tbl2__161[2])();
void pls12_mov2();
void pls12_mov2(PLW *wk) {
    wk->unk_024 = 2;
    wk->unk_08B = -1;
    if (Sys->unk_13F[3] == 0) {
        pls12_mjmp_tbl2__161[wk->unk_005]();
    }
}

void pls12_mov20();
void pls12_mov20(PLW *wk) {
    PLW *temp_s1;

    temp_s1 = wk->owner;
    if (screen_lr_ck(wk) == 0) {
        wk->unk_005 += 1;
    } else {
        if ((temp_s1->unk_004 != 1) && (temp_s1->unk_005 != 1)) {
            wk->unk_004 = wk->unk_004 + 1;
            goto block_7;
        }
        if ((s8) wk->frm_flags < 0) {
            wk->unk_004 = wk->unk_004 + 1;
block_7:;
        }
    }
    ef_char_move(wk);
}

void pls12_mov21();
void pls12_mov21(PLW *wk) {
    if (screen_lr_ck() == 0) {
        wk->unk_004 += 1;
    }
}

extern void (*pls12_jmp_tbl3__187[])();
void pls12_move03();
void pls12_move03(PLW *wk) {
    pls12_jmp_tbl3__187[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pls12", pls12_int3);

void pls12_mov3();
void pls12_mov3(PLW *wk) {
    ef_char_move();
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
    }
}

void pls12_die(PLW *wk) {
    wk->unk_004 += 1;
}

void pls12_ers(PLW *wk) {
    Push_work();
}
