#include "common.h"
#include "plw.h"
#include "m2c.h"
typedef struct { f32 x, y, z; } V3f;
s32 Push_hitck();
void pshl0e_001_ers();

static void pshl0e_001_move();
s32 pshl0e_01_set(PLW *arg0);
s32 pshl0e_01_set(PLW *arg0) {
    PLW *temp_v0;

    if ((temp_v0 = (void *) (Pull_hitck(0, 0x80, 0))) != 0) {
        temp_v0->move = pshl0e_001_move;
        temp_v0->unk_142 = arg0->unk_142;
        temp_v0->owner = arg0;
        temp_v0->unk_0AF = arg0->unk_0AF;
        temp_v0->unk_15A = arg0->unk_15A;
        temp_v0->unk_15C = arg0->unk_15C;
        temp_v0->unk_08C = arg0->unk_548;
        temp_v0->unk_08E = 1;
        temp_v0->unk_001 = arg0->unk_001;
        temp_v0->unk_000 = 1;
        temp_v0->unk_024 = 2;
        efct0e_set(temp_v0, 1);
    }
    arg0->shell = temp_v0;
    return (s32) temp_v0;
}

static void pshl0e_esj_move();
s32 pshl0e_esj_set(PLW *arg0);
s32 pshl0e_esj_set(PLW *arg0) {
    PLW *temp_v0;

    if ((temp_v0 = (void *) (Pull_hitck(0, 0x80, 0))) != 0) {
        temp_v0->move = pshl0e_esj_move;
        temp_v0->unk_142 = arg0->unk_142;
        temp_v0->owner = arg0;
        temp_v0->unk_0AF = arg0->unk_0AF;
        temp_v0->unk_15A = arg0->unk_15A;
        temp_v0->unk_15C = arg0->unk_15C;
        temp_v0->unk_08C = arg0->unk_548;
        temp_v0->unk_08E = 1;
        temp_v0->unk_001 = arg0->unk_001;
        temp_v0->unk_000 = 1;
        temp_v0->unk_024 = 2;
        efct0e_set(temp_v0, 1);
    }
    arg0->shell = temp_v0;
    return (s32) temp_v0;
}

extern void (*pshl0e_001_jmp_tbl__50[])();
static void pshl0e_001_move();
static void pshl0e_001_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl0e_001_jmp_tbl__50[wk->unk_004]();
}

extern void (*pshl0e_esj_jmp_tbl__58[])();
static void pshl0e_esj_move();
static void pshl0e_esj_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl0e_esj_jmp_tbl__58[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl0e_2A17F0", pshl0e_001_int);

INCLUDE_ASM("asm/nonmatchings/pshl0e_2A17F0", pshl0e_esj_int);

M2C_UNK shell_char_move();
void pshl0e_001_mov(PLW *wk);
void pshl0e_001_mov(PLW *wk) {
    PLW *temp_s1;
    s16 temp_v1_3;
    s8 temp_v1;
    s32 temp_v1_2;

    temp_s1 = wk->owner;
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
                    pshl_tbl_set((s32) wk, 0);
                }
            }
            return;
        }
        {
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
                    wk->timer2 = 1;
                } else if (wk->pos_y <= temp_s1->ground_y) {
                    wk->unk_004 += 1;
                    wk->unk_005 = 0;
                    wk->unk_006 = 0;
                    wk->step = 0;
                    pl_setoff_sd(wk);
                }
            }
            shell_char_move(wk);
            wk->pos_fx_x += wk->vel_x;
            wk->pos_fx_y += wk->vel_y;
        }
    }
}

void pshl0e_esj_mov(PLW *wk);
void pshl0e_esj_mov(PLW *wk) {
    PLW *temp_s1;
    s16 temp_v1_3;
    s8 temp_v1;
    s32 temp_v1_2;

    temp_s1 = wk->owner;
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
                    pshl_tbl_set((s32) wk, (wk->unk_142 + 6) & 0xFF);
                }
            }
            return;
        }
        {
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
                    wk->timer2 = 1;
                } else if (wk->pos_y <= temp_s1->ground_y) {
                    wk->unk_004 += 1;
                    wk->unk_005 = 0;
                    wk->unk_006 = 0;
                    wk->step = 0;
                    pl_setoff_sd(wk);
                }
            }
            shell_char_move(wk);
            wk->pos_fx_x += wk->vel_x;
            wk->pos_fx_y += wk->vel_y;
        }
    }
}

extern void (*pshl0e_001_die_tbl__124[2])();
void pshl0e_001_die();
void pshl0e_001_die(PLW *wk) {
    pshl0e_001_die_tbl__124[wk->unk_005]();
}

void pshl0e_001_die0(PLW *wk);
void pshl0e_001_die0(PLW *wk) {
    PLW *temp_s0;
    PLW *temp_v1;
    u8 *temp_a0;
    u8 *temp_a1;

    temp_s0 = wk->owner;
    temp_v1 = temp_s0->opp;
    wk->unk_005 += 1;
    if (wk->unk_14F[2] != 0) {
        temp_v1->unk_1D6 -= 1;
        if (temp_v1->shell == wk) {
            temp_v1->shell = 0;
        }
    } else {
        temp_s0->unk_1D6 -= 1;
        temp_s0->shell = 0;
    }
    wk->unk_08E = 0;
    temp_a0 = temp_s0->cd->anim;
    temp_a1 = &temp_a0[M2C_FIELD(temp_a0, s32 *, 8)];
    if (wk->timer2 == 0) {
        shell_char_set(wk, temp_a1, 0xA);
    } else {
        shell_char_set(wk, temp_a1, 0x15);
    }
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    wk->unk_048 *= 0.8f;
    wk->unk_04C *= 0.8f;
}

void pshl0e_001_die1();
void pshl0e_001_die1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_005 = 0;
        wk->unk_002 = 0;
    }
    shell_char_move();
}

void pshl0e_001_ers(PLW *wk) {
    Push_hitck();
}
