#include "common.h"
#include "plw.h"
#include "m2c.h"
s32 Push_hitck();
void pshl01_00_ers();

void *Pull_hitck(M2C_UNK, M2C_UNK, M2C_UNK);
extern s32 pshl01_set_tbl__38;
s32 pshl01_set();
s32 pshl01_set(PLW *arg0, s32 arg1) {
    void *temp_v0;

    temp_v0 = Pull_hitck(0, 0x80, 0);
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, s32 *, 0x10) = (s32) pshl01_set_tbl__38;
        M2C_FIELD(temp_v0, PLW **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) arg0->unk_044[0x48];
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) arg0->unk_001;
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

INCLUDE_ASM("asm/nonmatchings/pshl01", pshl01_00_mov);

extern void (*pshl01_00_die_tbl__72[2])();
void pshl01_00_die();
void pshl01_00_die(PLW *wk) {
    pshl01_00_die_tbl__72[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pshl01", pshl01_00_die0);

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
