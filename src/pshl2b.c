#include "common.h"
#include "plw.h"
#include "m2c.h"
extern void (*pshl2b_00_jmp_tbl__52[])();
void pshl2b_00_move();
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
M2C_UNK Push_hitck();
void pshl2b_ers();

void pshl2b_move();
void pshl2b_set(void *arg0, s8 arg1);
void pshl2b_set(void *arg0, s8 arg1) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_hitck(0, 0x80, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(), 0x10) = pshl2b_move;
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x20) = arg1;
        M2C_FIELD(temp_v0, u8 *, 0x142) = (u8) M2C_FIELD(arg0, u8 *, 0x142);
        M2C_FIELD(temp_v0, u8 *, 0x15C) = (u8) M2C_FIELD(arg0, u8 *, 0x15C);
        M2C_FIELD(temp_v0, s8 *, 0xAF) = (s8) M2C_FIELD(arg0, s8 *, 0xAF);
        M2C_FIELD(temp_v0, s16 *, 0x15A) = (s16) M2C_FIELD(arg0, s16 *, 0x15A);
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, s8 *, 0x24) = (s8) M2C_FIELD(arg0, s8 *, 0x24);
    }
    M2C_FIELD(arg0, void **, 0x3AC) = temp_v0;
}

extern void (*pshl2b_jmp_tbl__44[2])();
void pshl2b_move();
void pshl2b_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl2b_jmp_tbl__44[wk->unk_020]();
}

void pshl2b_00_move(PLW *wk) {
    pshl2b_00_jmp_tbl__52[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl2b", pshl2b_00_int);

INCLUDE_ASM("asm/nonmatchings/pshl2b", pshl2b_00_mov);

extern void (*pshl2b_00_die_tbl__85[2])();
void pshl2b_00_die();
void pshl2b_00_die(PLW *wk) {
    pshl2b_00_die_tbl__85[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pshl2b", pshl2b_00_die0);

M2C_UNK shell_char_move();
void pshl2b_00_die1();
void pshl2b_00_die1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_005 = 0;
    }
    shell_char_move();
}

void pshl2b_ers(PLW *wk) {
    Push_hitck();
}
