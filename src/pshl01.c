#include "common.h"
#include "plw.h"
#include "m2c.h"
s32 Push_hitck();
void pshl01_00_ers();

void *Pull_hitck(M2C_UNK, M2C_UNK, M2C_UNK);
extern s32 pshl01_set_tbl__38;
s32 pshl01_set();
s32 pshl01_set(PLW *arg0, s32 arg1) {
    PLW *temp_v0;

    temp_v0 = Pull_hitck(0, 0x80, 0);
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))pshl01_set_tbl__38;
        temp_v0->owner = arg0;
        temp_v0->unk_08C = (s8) arg0->unk_08C;
        temp_v0->unk_001 = (s8) arg0->unk_001;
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

extern void (*pshl01_00_jmp_tbl__45[])();
void pshl01_00_move();
void pshl01_00_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl01_00_jmp_tbl__45[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl01", pshl01_00_int);

M2C_UNK shell_char_move();
void pshl01_00_mov();
void pshl01_00_mov(PLW *wk) {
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

extern void (*pshl01_00_die_tbl__72[2])();
void pshl01_00_die();
void pshl01_00_die(PLW *wk) {
    pshl01_00_die_tbl__72[wk->unk_005]();
}

void pshl01_00_die0(PLW *wk);
void pshl01_00_die0(PLW *wk) {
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
void pshl01_00_die1();
void pshl01_00_die1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_005 = 0;
    }
    shell_char_move();
}

void pshl01_00_ers(PLW *wk) {
    Push_hitck();
}
