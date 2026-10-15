#include "common.h"
#include "plw.h"
#include "m2c.h"
s32 Push_hitck();
void pshl00_00_ers();

void pshl00_01_move();
void pshl00_00_move();
s32 pshl00_set();
s32 pshl00_set(PLW *arg0, s32 arg1) {
    void (*var_v1)();
    void *temp_v0;

    temp_v0 = (void *) (Pull_hitck(0, 0x80, 0));
    if (temp_v0 != 0) {
        if ((arg1 & 0xFF) != 1) {
            M2C_FIELD(temp_v0, void (**)(), 0x10) = pshl00_00_move;
        } else {
            M2C_FIELD(temp_v0, void (**)(), 0x10) = pshl00_01_move;
        }
        M2C_FIELD(temp_v0, PLW **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) arg0->unk_001;
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) arg0->unk_548;
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x20) = (s8) arg1;
        M2C_FIELD(temp_v0, u8 *, 0x142) = (u8) arg0->unk_142;
        M2C_FIELD(temp_v0, s8 *, 0xAF) = (s8) arg0->unk_0AF;
        M2C_FIELD(temp_v0, s16 *, 0x15A) = (s16) arg0->unk_15A;
        M2C_FIELD(temp_v0, u8 *, 0x15C) = (u8) arg0->unk_15C;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, s8 *, 0x24) = 2;
    }
    M2C_FIELD(arg0, void **, 0x3AC) = temp_v0;
    return (s32) temp_v0;
}

extern void (*pshl00_00_jmp_tbl__47[])();
void pshl00_00_move();
void pshl00_00_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl00_00_jmp_tbl__47[wk->unk_004]();
}

extern void (*pshl00_01_jmp_tbl__55[])();
void pshl00_01_move();
void pshl00_01_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl00_01_jmp_tbl__55[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl00", pshl00_00_int);

INCLUDE_ASM("asm/nonmatchings/pshl00", pshl00_00_mov);

INCLUDE_ASM("asm/nonmatchings/pshl00", pshl00_01_mov);

extern void (*pshl00_00_die_tbl__129[2])();
void pshl00_00_die();
void pshl00_00_die(PLW *wk) {
    pshl00_00_die_tbl__129[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pshl00", pshl00_00_die0);

M2C_UNK shell_char_move();
void pshl00_00_die1();
void pshl00_00_die1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_005 = 0;
    }
    shell_char_move();
}

void pshl00_00_ers(PLW *wk) {
    Push_hitck();
}
