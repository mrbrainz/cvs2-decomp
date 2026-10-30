#include "common.h"
#include "plw.h"
#include "m2c.h"
extern void (*pshl12_00_jmp_tbl__52[])();
void pshl12_00_move();
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
M2C_UNK Push_hitck();
void pshl12_ers();

void pshl12_move();
s32 pshl12_00_set();
s32 pshl12_00_set(PLW *arg0, s32 arg1) {
    PLW *temp_v0;

    temp_v0 = (void *) (Pull_hitck(0, 0x80, 0));
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))pshl12_move;
        temp_v0->owner = arg0;
        temp_v0->unk_001 = (s8) arg0->unk_001;
        temp_v0->unk_08C = (s8) arg0->unk_548;
        temp_v0->unk_08E = 0;
        temp_v0->unk_020 = (s8) arg1;
        temp_v0->unk_142 = (u8) arg0->unk_142;
        temp_v0->unk_0AF = (s8) arg0->unk_0AF;
        temp_v0->unk_15C = (u8) arg0->unk_15C;
        temp_v0->unk_15A = (s16) arg0->unk_15A;
        temp_v0->unk_000 = 1;
        temp_v0->unk_024 = 2;
        arg0->unk_1D6 += 1;
    }
    arg0->shell = temp_v0;
    return (s32) temp_v0;
}

extern void (*pshl12_jmp_tbl__44[])();
void pshl12_move();
void pshl12_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl12_jmp_tbl__44[wk->unk_020]();
}

void pshl12_00_move(PLW *wk) {
    pshl12_00_jmp_tbl__52[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl12", pshl12_00_int);

M2C_UNK shell_char_move();
void pshl12_00_mov();
void pshl12_00_mov(PLW *wk) {
    PLW *temp_s1;

    temp_s1 = wk->owner;
    if (pshl_hit_stop_ck() == 0) {
        if (screen_lr_ck(wk) == 0) {
            wk->unk_004 = wk->unk_004 + 1;
            goto block_7;
        }
        if (((temp_s1->unk_004 != 1) && (temp_s1->unk_005 != 1)) || ((s8) wk->frm_flags < 0)) {
            wk->unk_004 = wk->unk_004 + 1;
block_7:;
        }
        shell_char_move(wk);
    }
}

M2C_UNK shell_char_move();
void pshl12_00_die();
void pshl12_00_die(PLW *wk) {
    PLW *temp_v1;

    temp_v1 = wk->owner;
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_002 = 0;
        temp_v1->unk_1D6 -= 1;
        temp_v1->shell = 0;
    } else {
        wk->unk_14C = 1;
    }
    shell_char_move();
}

void pshl12_ers(PLW *wk) {
    Push_hitck();
}

extern void (*pshl12_08_jmp_tbl__91[])();
void pshl12_08_move();
void pshl12_08_move(PLW *wk) {
    pshl12_08_jmp_tbl__91[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl12", pshl12_08_int);

void pshl12_08_mov();
void pshl12_08_mov(PLW *wk) {
    if (pshl_hit_stop_ck() == 0) {
        wk->pos_fx_x = (s32) (wk->pos_fx_x + wk->vel_x);
        if (screen_lr_ck(wk) == 0) {
            wk->unk_004 += 1;
            wk->unk_002 = 0;
        }
        shell_char_move(wk);
    }
}

extern void (*pshl12_08_die_tbl__118[2])();
void pshl12_08_die();
void pshl12_08_die(PLW *wk) {
    pshl12_08_die_tbl__118[wk->unk_005]();
}

void pshl12_08_die0(PLW *wk);
void pshl12_08_die0(PLW *wk) {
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
    shell_char_set(wk, &temp_v1_2[M2C_FIELD(temp_v1_2, s32 *, 8)], 0xC);
}

M2C_UNK shell_char_move();
void pshl12_08_die1();
void pshl12_08_die1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_005 = 0;
    }
    shell_char_move();
}
