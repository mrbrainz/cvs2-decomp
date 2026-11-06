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
void pshl2d_00_ers();

extern u8 pshl2d_set_tbl__38[];
s32 pshl2d_set();
s32 pshl2d_set(PLW *arg0, s32 arg1) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_hitck(0, 0x80, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, s32 *, 0x10) = (s32) (((s32 *)pshl2d_set_tbl__38)[(arg1 & 0xFF)]);
        M2C_FIELD(temp_v0, s8 *, 0x20) = (s8) arg1;
        M2C_FIELD(temp_v0, u8 *, 0x142) = (u8) arg0->unk_142;
        M2C_FIELD(temp_v0, u8 *, 0x15C) = (u8) arg0->unk_15C;
        M2C_FIELD(temp_v0, s8 *, 0xAF) = (s8) arg0->unk_0AF;
        M2C_FIELD(temp_v0, s16 *, 0x15A) = (s16) arg0->unk_15A;
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) arg0->unk_548;
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, PLW **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) arg0->unk_001;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, s8 *, 0x24) = 2;
    }
    M2C_FIELD(arg0, void **, 0x3AC) = temp_v0;
    return (s32) temp_v0;
}

extern void (*pshl2d_00_jmp_tbl__45[])();
void pshl2d_00_move();
void pshl2d_00_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl2d_00_jmp_tbl__45[wk->unk_004]();
}

extern void (*pshl2d_01_jmp_tbl__53[])();
void pshl2d_01_move();
void pshl2d_01_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl2d_01_jmp_tbl__53[wk->unk_004]();
}

extern void (*pshl2d_02_jmp_tbl__61[])();
void pshl2d_02_move();
void pshl2d_02_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl2d_02_jmp_tbl__61[wk->unk_004]();
}

extern void (*pshl2d_05_jmp_tbl__69[])();
void pshl2d_05_move();
void pshl2d_05_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl2d_05_jmp_tbl__69[wk->unk_004]();
}

extern void (*pshl2d_08_jmp_tbl__77[])();
void pshl2d_08_move();
void pshl2d_08_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl2d_08_jmp_tbl__77[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl2d", pshl2d_00_int);

INCLUDE_ASM("asm/nonmatchings/pshl2d", pshl2d_01_int);

INCLUDE_ASM("asm/nonmatchings/pshl2d", pshl2d_02_int);

INCLUDE_ASM("asm/nonmatchings/pshl2d", pshl2d_05_int);

INCLUDE_ASM("asm/nonmatchings/pshl2d", pshl2d_08_int);

M2C_UNK shell_char_move();
void pshl2d_00_mov(PLW *wk);
void pshl2d_00_mov(PLW *wk) {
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
            } else if (temp_s1->ground_y > wk->pos_y) {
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

extern void (*pshl2d_00_die_tbl__146[2])();
void pshl2d_00_die();
void pshl2d_00_die(PLW *wk) {
    pshl2d_00_die_tbl__146[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pshl2d", pshl2d_00_die0);

void pshl2d_00_die1();
void pshl2d_00_die1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_005 = 0;
    }
    shell_char_move();
}

void pshl2d_00_ers(PLW *wk) {
    Push_hitck();
}
