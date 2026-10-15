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
void pshl1d_00_ers();

INCLUDE_ASM("asm/nonmatchings/pshl1d", pshl1d_set);

extern void (*pshl1d_00_jmp_tbl__45[])();
void pshl1d_00_move();
void pshl1d_00_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl1d_00_jmp_tbl__45[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl1d", pshl1d_00_int);

void pshl1d_00_mov();
void pshl1d_00_mov(PLW *wk) {
    s16 temp_v1;

    if (pshl_hit_stop_ck() == 0) {
        if ((screen_lr_ck(wk) == 0) || (temp_v1 = wk->timer, wk->timer = (s16) (temp_v1 - 1), (temp_v1 <= 0))) {
            wk->unk_004 += 1;
            wk->unk_005 = 0;
            wk->unk_006 = 0;
            wk->step = 0;
            wk->unk_002 = 0;
        }
        shell_char_move(wk);
        wk->pos_fx_x = (s32) (wk->pos_fx_x + wk->vel_x);
    }
}

extern void (*pshl1d_01_jmp_tbl__70[])();
void pshl1d_01_move();
void pshl1d_01_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl1d_01_jmp_tbl__70[wk->unk_004]();
}

extern u8 pshl1d_01_spd_tbl[];
void pshl1d_01_int();
void pshl1d_01_int(PLW *wk) {
    pshl1d_00_int(wk);
    wk->vel_x = (((s32 *)pshl1d_01_spd_tbl)[wk->unk_142]);
    wk->vel_y = 0;
    if (wk->dir == 0) {
        wk->vel_x = -wk->vel_x;
    }
}

extern void (*pshl1d_02_jmp_tbl__84[])();
void pshl1d_02_move();
void pshl1d_02_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl1d_02_jmp_tbl__84[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl1d", pshl1d_02_int);

INCLUDE_ASM("asm/nonmatchings/pshl1d", pshl1d_02_mov);

extern void (*pshl1d_03_jmp_tbl__118[])();
void pshl1d_03_move();
void pshl1d_03_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl1d_03_jmp_tbl__118[wk->unk_004]();
}

void pshl1d_03_int();
void pshl1d_03_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    pshl1d_00_int(wk);
    wk->vel_x = (((s32 *)pshl1d_01_spd_tbl)[wk->unk_142]);
    wk->vel_y = 0;
    if (wk->dir == 0) {
        wk->vel_x = -wk->vel_x;
    }
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], wk->unk_142 + 6);
}

extern void (*pshl1d_04_jmp_tbl__133[])();
void pshl1d_04_move();
void pshl1d_04_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl1d_04_jmp_tbl__133[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl1d", pshl1d_04_int);

INCLUDE_ASM("asm/nonmatchings/pshl1d", pshl1d_04_mov);

extern void (*pshl1d_00_die_tbl__169[2])();
void pshl1d_00_die();
void pshl1d_00_die(PLW *wk) {
    pshl1d_00_die_tbl__169[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pshl1d", pshl1d_00_die0);

M2C_UNK shell_char_move();
void pshl1d_00_die1();
void pshl1d_00_die1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_005 = 0;
    }
    shell_char_move();
}

void pshl1d_00_ers(PLW *wk) {
    wk->unk_14C = 0;
    Push_hitck();
}
