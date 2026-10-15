#include "common.h"
#include "plw.h"
#include "m2c.h"
s32 Push_hitck();
void pshl0b_00_ers();

INCLUDE_ASM("asm/nonmatchings/pshl0b", pshl0b_set);

extern void (*pshl0b_00_jmp_tbl__45[])();
void pshl0b_00_move();
void pshl0b_00_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl0b_00_jmp_tbl__45[wk->unk_004]();
}

extern void (*pshl0b_01_jmp_tbl__53[])();
void pshl0b_01_move();
void pshl0b_01_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl0b_01_jmp_tbl__53[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl0b", pshl0b_00_int);

INCLUDE_ASM("asm/nonmatchings/pshl0b", pshl0b_01_int);

INCLUDE_ASM("asm/nonmatchings/pshl0b", pshl0b_00_mov);

INCLUDE_ASM("asm/nonmatchings/pshl0b", pshl0b_01_mov);

extern void (*pshl0b_04_jmp_tbl__124[])();
void pshl0b_04_move();
void pshl0b_04_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl0b_04_jmp_tbl__124[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl0b", pshl0b_04_int);

INCLUDE_ASM("asm/nonmatchings/pshl0b", pshl0b_04_mov);

extern void (*pshl0b_00_die_tbl__157[2])();
void pshl0b_00_die();
void pshl0b_00_die(PLW *wk) {
    pshl0b_00_die_tbl__157[wk->unk_005]();
}

void pshl0b_00_die0();
void pshl0b_00_die0(PLW *wk) {
    struct { s8 p[0x3ac]; s32 v; } *fa_temp_a1_3AC;
    struct { s8 p[0x3ac]; s32 v; } *fa_temp_a2_3AC;
    PLW *temp_a1;
    PLW *temp_a2;
    u8 *temp_v1;

    temp_a1 = wk->owner;

    fa_temp_a1_3AC = (void *)temp_a1;
    temp_a2 = temp_a1->opp;
    fa_temp_a2_3AC = (void *)temp_a2;
    wk->unk_005 += 1;
    wk->unk_000 = 2;
    if (wk->unk_14F[2] != 0) {
        temp_a2->unk_1D6 -= 1;
        if (M2C_FIELD(temp_a2, PLW **, 0x3AC) == wk) {
            fa_temp_a2_3AC->v = 0;
        }
    } else {
        temp_a1->unk_1D6 -= 1;
        fa_temp_a1_3AC->v = 0;
    }
    temp_v1 = temp_a1->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], wk->unk_142 + 6);
}

M2C_UNK shell_char_move();
void pshl0b_00_die1();
void pshl0b_00_die1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_005 = 0;
    }
    shell_char_move();
}

extern void (*pshl0b_01_die_tbl__178[2])();
void pshl0b_01_die();
void pshl0b_01_die(PLW *wk) {
    pshl0b_01_die_tbl__178[wk->unk_005]();
}

void pshl0b_01_die0();
void pshl0b_01_die0(PLW *wk) {
    struct { s8 p[0x3ac]; s32 v; } *fa_temp_a1_3AC;
    struct { s8 p[0x3ac]; s32 v; } *fa_temp_a2_3AC;
    PLW *temp_a1;
    PLW *temp_a2;
    u8 *temp_a1_2;
    u8 *temp_a1_3;

    temp_a1 = wk->owner;

    fa_temp_a1_3AC = (void *)temp_a1;
    temp_a2 = temp_a1->opp;
    fa_temp_a2_3AC = (void *)temp_a2;
    wk->unk_005 += 1;
    wk->unk_000 = 2;
    if (wk->unk_14F[2] != 0) {
        temp_a2->unk_1D6 -= 1;
        if (M2C_FIELD(temp_a2, PLW **, 0x3AC) == wk) {
            fa_temp_a2_3AC->v = 0;
        }
    } else {
        temp_a1->unk_1D6 -= 1;
        fa_temp_a1_3AC->v = 0;
    }
    temp_a1_2 = temp_a1->cd->anim;
    temp_a1_3 = &temp_a1_2[M2C_FIELD(temp_a1_2, s32 *, 8)];
    if (M2C_FIELD(wk, s16 *, 0x1E) != 0) {
        shell_char_set(wk, temp_a1_3, wk->unk_142 + 9);
        return;
    }
    shell_char_set(wk, temp_a1_3, wk->unk_142 + 0x15);
}

void pshl0b_01_die1();
void pshl0b_01_die1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_005 = 0;
    }
    shell_char_move();
}

extern void (*pshl0b_04_die_tbl__202[2])();
void pshl0b_04_die();
void pshl0b_04_die(PLW *wk) {
    pshl0b_04_die_tbl__202[wk->unk_005]();
}

void pshl0b_04_die0();
void pshl0b_04_die0(PLW *wk) {
    struct { s8 p[0x3ac]; s32 v; } *fa_temp_a1_3AC;
    struct { s8 p[0x3ac]; s32 v; } *fa_temp_a2_3AC;
    PLW *temp_a1;
    PLW *temp_a2;

    temp_a1 = wk->owner;

    fa_temp_a1_3AC = (void *)temp_a1;
    temp_a2 = temp_a1->opp;
    fa_temp_a2_3AC = (void *)temp_a2;
    wk->unk_005 += 1;
    if (wk->unk_14F[2] != 0) {
        temp_a2->unk_1D6 -= 1;
        if (M2C_FIELD(temp_a2, PLW **, 0x3AC) == wk) {
            fa_temp_a2_3AC->v = 0;
        }
    } else {
        temp_a1->unk_1D6 -= 1;
        fa_temp_a1_3AC->v = 0;
    }
    wk->unk_000 = 2;
}

INCLUDE_ASM("asm/nonmatchings/pshl0b", pshl0b_04_die1);

void pshl0b_00_ers(PLW *wk) {
    Push_hitck();
}
