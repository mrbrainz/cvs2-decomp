#include "common.h"
#include "plw.h"
#include "m2c.h"
s32 Push_hitck();
void pshl0f_00_ers();

void pshl0f_00_move();
s32 pshl0f_set();
s32 pshl0f_set(PLW *arg0, s32 arg1) {
    PLW *temp_v0;

    temp_v0 = (void *) (Pull_hitck(0, 0x80, 0));
    if (temp_v0 != 0) {
        temp_v0->unk_000 = 1;
        M2C_FIELD(temp_v0, void (**)(), 0x10) = pshl0f_00_move;
        M2C_FIELD(temp_v0, s8 *, 0x20) = (s8) arg1;
        temp_v0->unk_142 = (u8) arg0->unk_142;
        temp_v0->unk_15A = (s16) arg0->unk_15A;
        temp_v0->unk_15C = (u8) arg0->unk_15C;
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        temp_v0->owner = arg0;
        temp_v0->unk_0AF = (s8) arg0->unk_0AF;
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) arg0->unk_070[0x1C];
        temp_v0->unk_001 = (s8) arg0->unk_001;
        temp_v0->unk_000 = 1;
        M2C_FIELD(temp_v0, s8 *, 0x24) = 2;
    }
    arg0->shell = temp_v0;
    return (s32) temp_v0;
}

extern void (*pshl0f_00_jmp_tbl__44[])();
void pshl0f_00_move();
void pshl0f_00_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl0f_00_jmp_tbl__44[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl0f", pshl0f_00_int);

INCLUDE_ASM("asm/nonmatchings/pshl0f", pshl0f_00_mov);

extern void (*pshl0f_00_die_tbl__102[2])();
void pshl0f_00_die();
void pshl0f_00_die(PLW *wk) {
    pshl0f_00_die_tbl__102[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pshl0f", pshl0f_00_die0);

M2C_UNK shell_char_move();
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
