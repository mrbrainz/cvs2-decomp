#include "common.h"
#include "plw.h"
#include "m2c.h"
extern void (*type00_jmp_tbl__138[])();
void type00_move_0028ACA0();
void efct_ers_0028AA60();
void pls28_die();
s32 Push_work();
void pls28_ers();
void efct_die_0028AA50();

void efct28_set();
void efct28_set(PLW *arg0) {
    free_set_0028A5E0(arg0);
    efct_set_0028A650(arg0);
}

INCLUDE_ASM("asm/nonmatchings/efct_28A5B0", free_set_0028A5E0);

INCLUDE_ASM("asm/nonmatchings/efct_28A5B0", efct_set_0028A650);

INCLUDE_ASM("asm/nonmatchings/efct_28A5B0", free_move_0028A6C0);

INCLUDE_ASM("asm/nonmatchings/efct_28A5B0", efct_move_0028A750);

INCLUDE_ASM("asm/nonmatchings/efct_28A5B0", free_int_0028A7E0);

INCLUDE_ASM("asm/nonmatchings/efct_28A5B0", efct_int_0028A8A0);

INCLUDE_ASM("asm/nonmatchings/efct_28A5B0", free_mov_0028A970);

INCLUDE_ASM("asm/nonmatchings/efct_28A5B0", efct_mov_0028A9E0);

void efct_die_0028AA50(PLW *wk) {
    wk->unk_004 += 1;
    efct_ers_0028AA60(wk);
}

void efct_ers_0028AA60(PLW *wk) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/efct_28A5B0", free_char_set_0028AA70);

INCLUDE_ASM("asm/nonmatchings/efct_28A5B0", efct_char_set_0028AAF0);

void pls28_move();
s32 pls28_set();
s32 pls28_set(PLW *arg0, s32 arg1) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, void (**)(PLW *), 0x10) = pls28_move;
        M2C_FIELD(temp_v0, PLW **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) arg0->unk_001;
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) arg0->unk_044[0x48];
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x24) = 2;
        M2C_FIELD(temp_v0, s8 *, 0x20) = (s8) arg1;
    }
    return (s32) temp_v0;
}

INCLUDE_ASM("asm/nonmatchings/efct_28A5B0", pls28_move);

void type00_move_0028ACA0(PLW *wk) {
    type00_jmp_tbl__138[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/efct_28A5B0", type00_int_0028ACC0);

INCLUDE_ASM("asm/nonmatchings/efct_28A5B0", type00_mov_0028ADC0);

extern void (*type01_jmp_tbl__165[])();
void type01_move_0028AEB0();
void type01_move_0028AEB0(PLW *wk) {
    type01_jmp_tbl__165[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/efct_28A5B0", type01_int_0028AED0);

INCLUDE_ASM("asm/nonmatchings/efct_28A5B0", type01_mov_0028AFE0);

void pls28_die(PLW *wk) {
    wk->unk_004 += 1;
    wk->unk_002[0] = 0;
}

void pls28_ers(PLW *wk) {
    Push_work();
}

void pls28_char_set();
void pls28_char_set(PLW *arg0, s32 arg1) {
    u8 *temp_v1;

    temp_v1 = arg0->owner->cd->anim;
    ef_char_set(arg0, temp_v1 + M2C_FIELD(temp_v1, s32 *, 0xC), arg1);
}
