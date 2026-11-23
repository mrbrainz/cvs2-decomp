#include "common.h"
#include "plw.h"
#include "m2c.h"
s32 Push_hitck();
extern s32 fptosi(f32 x);
void pshl0f_00_ers();

static void pshl0f_00_move();
s32 pshl0f_set();
s32 pshl0f_set(PLW *arg0, s32 arg1) {
    PLW *temp_v0;

    temp_v0 = (void *) (Pull_hitck(0, 0x80, 0));
    if (temp_v0 != 0) {
        temp_v0->unk_000 = 1;
        temp_v0->move = (void (*)(PLW *))pshl0f_00_move;
        temp_v0->unk_020 = (s8) arg1;
        temp_v0->unk_142 = (u8) arg0->unk_142;
        temp_v0->unk_15A = (s16) arg0->unk_15A;
        temp_v0->unk_15C = (u8) arg0->unk_15C;
        temp_v0->unk_08E = 0;
        temp_v0->owner = arg0;
        temp_v0->unk_0AF = (s8) arg0->unk_0AF;
        temp_v0->unk_08C = (s8) arg0->unk_08C;
        temp_v0->unk_001 = (s8) arg0->unk_001;
        temp_v0->unk_000 = 1;
        temp_v0->unk_024 = 2;
    }
    arg0->shell = temp_v0;
    return (s32) temp_v0;
}

extern void (*pshl0f_00_jmp_tbl__44[])();
static void pshl0f_00_move();
static void pshl0f_00_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl0f_00_jmp_tbl__44[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl0f", pshl0f_00_int);

M2C_UNK shell_char_move();
void pshl0f_00_mov(PLW *wk);
void pshl0f_00_mov(PLW *wk) {
    s16 temp_v1_3;
    s8 temp_v1;
    s32 temp_v1_2;

    if (pshl_hit_stop_ck() == 0) {
        if (wk->unk_005 != 0) {
            temp_v1 = wk->unk_006;
            if (temp_v1 == 0) {
                wk->unk_006 = temp_v1 + 1;
                *(u8 *) &wk->unk_08F = 2;
                shell_char_move(wk);
            } else {
                temp_v1_2 = *(volatile u8 *) &wk->unk_08F - 1;
                *(u8 *) &wk->unk_08F = temp_v1_2;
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

        if (screen_lr_ck(wk) == 0) {
            wk->unk_002 = 0;
            wk->unk_004 += 1;
            wk->unk_005 = 0;
            wk->unk_006 = 0;
            wk->step = 0;
        } else {
            temp_v1_3 = wk->timer;
            wk->timer = temp_v1_3 - 1;
            if (temp_v1_3 <= 0) {
                wk->unk_004 += 1;
                wk->unk_005 = 0;
                wk->unk_006 = 0;
                wk->step = 0;
            }
        }
        shell_char_move(wk);
        wk->pos_fx_x += wk->vel_x;
    }
}

extern void (*pshl0f_00_die_tbl__102[2])();
void pshl0f_00_die();
void pshl0f_00_die(PLW *wk) {
    pshl0f_00_die_tbl__102[wk->unk_005]();
}

void pshl0f_00_die0(PLW *wk);
void pshl0f_00_die0(PLW *wk) {
    PLW *temp_v1;
    PLW *temp_a1;
    s8 temp_v1_2;
    u8 *temp_a1_2;
    u8 *temp_a1_3;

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
    temp_a1_2 = temp_v1->cd->anim;
    temp_v1_2 = wk->unk_020;
    temp_a1_3 = &temp_a1_2[M2C_FIELD(temp_a1_2, s32 *, 8)];
    if (temp_v1_2 == 0) {
        shell_char_set(wk, temp_a1_3, 7);
    } else if (temp_v1_2 == 1) {
        shell_char_set(wk, temp_a1_3, 8);
    } else if (temp_v1_2 == 5) {
        shell_char_set(wk, temp_a1_3, 0xB);
    } else {
        shell_char_set(wk, temp_a1_3, 9);
    }
}

void pshl0f_00_die1();
void pshl0f_00_die1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_005 = 0;
    }
    shell_char_move();
}

void pshl0f_00_ers(PLW *wk) {
    Push_hitck();
}
