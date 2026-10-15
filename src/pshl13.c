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
void pshl13_ers();

INCLUDE_ASM("asm/nonmatchings/pshl13", pshl13_00_set);

extern void (*pshl13_00_jmp_tbl__45[])();
void pshl13_00_move();
void pshl13_00_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl13_00_jmp_tbl__45[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl13", pshl13_00_int);

INCLUDE_ASM("asm/nonmatchings/pshl13", pshl13_00_mov);

extern void (*pshl13_01_jmp_tbl__83[])();
void pshl13_01_move();
void pshl13_01_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl13_01_jmp_tbl__83[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl13", pshl13_01_int);

INCLUDE_ASM("asm/nonmatchings/pshl13", pshl13_01_mov);

extern void (*pshl13_die_tbl__127[2])();
void pshl13_01_die();
void pshl13_01_die(PLW *wk) {
    pshl13_die_tbl__127[wk->unk_005]();
}

void pshl13_01_die0();
void pshl13_01_die0(PLW *wk) {
    struct { s8 p[0x3ac]; s32 v; } *fa_temp_s0_3AC;
    struct { s8 p[0x3ac]; s32 v; } *fa_temp_s1_3AC;
    PLW *temp_s0;
    PLW *temp_s1;
    u8 *temp_v1;

    temp_s0 = wk->owner;

    fa_temp_s0_3AC = (void *)temp_s0;
    temp_s1 = temp_s0->opp;
    fa_temp_s1_3AC = (void *)temp_s1;
    wk->unk_005 += 1;
    if ((wk->unk_153 == 1) && (wk->unk_144 < 0)) {
        wk->unk_153 = 0;
        CpSnd_cm_vo_Req(temp_s1, 2);
    }
    if (wk->unk_14F[2] != 0) {
        temp_s1->unk_1D6 -= 1;
        if (M2C_FIELD(temp_s1, PLW **, 0x3AC) == wk) {
            fa_temp_s1_3AC->v = 0;
        }
    } else {
        temp_s0->unk_1D6 -= 1;
        fa_temp_s0_3AC->v = 0;
    }
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], 0xB);
}

extern void (*pshl13_die_tbl__145[2])();
void pshl13_die();
void pshl13_die(PLW *wk) {
    pshl13_die_tbl__145[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pshl13", pshl13_die0);

M2C_UNK shell_char_move();
void pshl13_die1();
void pshl13_die1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_005 = 0;
    }
    shell_char_move();
}

void pshl13_ers(PLW *wk) {
    Push_hitck();
}
