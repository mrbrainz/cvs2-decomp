#include "common.h"
#include "plw.h"
#include "m2c.h"
s32 Push_hitck();
void pshl10_00_ers();

extern M2C_UNK pshl10_set_tbl__38;
s32 pshl10_set(void *arg0, s8 arg1);
s32 pshl10_set(void *arg0, s8 arg1) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_hitck(0, 0x80, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, s32 *, 0x10) = ((s32 *) &pshl10_set_tbl__38)[(u8) arg1];
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x20) = arg1;
        M2C_FIELD(temp_v0, u8 *, 0x142) = (u8) M2C_FIELD(arg0, u8 *, 0x142);
        M2C_FIELD(temp_v0, s8 *, 0xAF) = (s8) M2C_FIELD(arg0, s8 *, 0xAF);
        M2C_FIELD(temp_v0, s16 *, 0x15A) = (s16) M2C_FIELD(arg0, s16 *, 0x15A);
        M2C_FIELD(temp_v0, u8 *, 0x15C) = (u8) M2C_FIELD(arg0, u8 *, 0x15C);
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, s8 *, 0x24) = 2;
        M2C_FIELD(arg0, void **, 0x14) = temp_v0;
    }
    M2C_FIELD(arg0, void **, 0x3AC) = temp_v0;
    return (s32) temp_v0;
}

extern void (*pshl10_00_jmp_tbl__45[])();
void pshl10_00_move();
void pshl10_00_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl10_00_jmp_tbl__45[wk->unk_004]();
}

extern void (*pshl10_01_jmp_tbl__53[])();
void pshl10_01_move();
void pshl10_01_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl10_01_jmp_tbl__53[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl10", pshl10_00_int);

INCLUDE_ASM("asm/nonmatchings/pshl10", pshl10_01_int);

INCLUDE_ASM("asm/nonmatchings/pshl10", pshl10_00_mov);

M2C_UNK shell_char_move();
void pshl10_01_mov();
void pshl10_01_mov(PLW *wk) {
    s16 temp_v1;

    if (pshl_hit_stop_ck() == 0) {
        if (screen_lr_ck(wk) == 0) {
            wk->unk_002 = 0;
            wk->unk_004 += 1;
            wk->unk_005 = 0;
            wk->unk_006 = 0;
            wk->step = 0;
            goto block_5;
        }
        temp_v1 = wk->timer;
        wk->timer = temp_v1 - 1;
        if (temp_v1 <= 0) {
            wk->unk_004 += 1;
            wk->unk_005 = 0;
            wk->unk_006 = 0;
            wk->step = 0;
block_5:;
        }
        shell_char_move(wk);
        wk->pos_fx_x += wk->vel_x;
    }
}

extern void (*pshl10_00_die_tbl__106[2])();
void pshl10_00_die();
void pshl10_00_die(PLW *wk) {
    pshl10_00_die_tbl__106[wk->unk_005]();
}

void pshl10_00_die0();
void pshl10_00_die0(PLW *wk) {
    struct { s8 p[0x14]; s32 v; } *fa_temp_a1_14;
    struct { s8 p[0x3ac]; s32 v; } *fa_temp_a1_3AC;
    PLW *temp_a1;

    temp_a1 = wk->owner;

    fa_temp_a1_3AC = (void *)temp_a1;

    fa_temp_a1_14 = (void *)temp_a1;
    wk->unk_14C = 1;
    wk->unk_005 += 1;
    temp_a1->unk_1D6 -= 1;
    fa_temp_a1_3AC->v = 0;
    wk->pos_x = temp_a1->pos_x;
    if (wk == temp_a1->link) {
        fa_temp_a1_14->v = 0;
    }
}

void pshl10_00_die1();
void pshl10_00_die1(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_005 = 0;
    }
    shell_char_move(wk);
    wk->pos_x = temp_s0->pos_x;
}

extern void (*pshl10_01_die_tbl__123[2])();
void pshl10_01_die();
void pshl10_01_die(PLW *wk) {
    pshl10_01_die_tbl__123[wk->unk_005]();
}

void pshl10_01_die0();
void pshl10_01_die0(PLW *wk) {
    struct { s8 p[0x14]; s32 v; } *fa_temp_s0_14;
    struct { s8 p[0x3ac]; s32 v; } *fa_temp_s0_3AC;
    struct { s8 p[0x3ac]; s32 v; } *fa_temp_v1_3AC;
    PLW *temp_s0;
    PLW *temp_v1;
    u8 *temp_v1_2;

    temp_s0 = wk->owner;

    fa_temp_s0_3AC = (void *)temp_s0;

    fa_temp_s0_14 = (void *)temp_s0;
    temp_v1 = temp_s0->opp;
    fa_temp_v1_3AC = (void *)temp_v1;
    wk->unk_005 += 1;
    if (wk->unk_14F[2] != 0) {
        temp_v1->unk_1D6 -= 1;
        if (temp_v1->shell == wk) {
            fa_temp_v1_3AC->v = 0;
        }
    } else {
        temp_s0->unk_1D6 -= 1;
        fa_temp_s0_3AC->v = 0;
    }
    temp_v1_2 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1_2[M2C_FIELD(temp_v1_2, s32 *, 8)], 3);
    if (wk == temp_s0->link) {
        fa_temp_s0_14->v = 0;
    }
}

M2C_UNK shell_char_move();
void pshl10_01_die1();
void pshl10_01_die1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_005 = 0;
    }
    shell_char_move();
}

void pshl10_00_ers(PLW *wk) {
    Push_hitck();
}
