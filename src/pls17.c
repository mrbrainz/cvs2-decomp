#include "common.h"
#include "plw.h"
#include "m2c.h"
void pls17_ers();
void pls17_die();

INCLUDE_ASM("asm/nonmatchings/pls17", pls17_set);

INCLUDE_ASM("asm/nonmatchings/pls17", efct_set_0027DE20);

INCLUDE_ASM("asm/nonmatchings/pls17", pls17_move);

INCLUDE_ASM("asm/nonmatchings/pls17", pls17_int);

INCLUDE_ASM("asm/nonmatchings/pls17", pls17_mov);

INCLUDE_ASM("asm/nonmatchings/pls17", efct_set2);

INCLUDE_ASM("asm/nonmatchings/pls17", pls17_move2);

void pls17_int2();
void pls17_int2(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    pls17_int(wk);
    M2C_FIELD(wk, s32 *, 0x28) = (s32) M2C_FIELD(temp_s0, s32 *, 0x28);
}

INCLUDE_ASM("asm/nonmatchings/pls17", pls17_mov2);

INCLUDE_ASM("asm/nonmatchings/pls17", free_set2_0027E340);

INCLUDE_ASM("asm/nonmatchings/pls17", pls17_move3);

void pls17_int3();
void pls17_int3(PLW *wk) {
    pls17_int(wk);
    wk->unk_01C[0xA] = 4;
    wk->unk_01C[0xB] = 1;
    M2C_FIELD(wk, s32 *, 0x60) = 0x3F333333;
    M2C_FIELD(wk, s32 *, 0x28) = (s32) (M2C_FIELD(wk, s32 *, 0x28) | 0x20);
}

INCLUDE_ASM("asm/nonmatchings/pls17", free_set3);

INCLUDE_ASM("asm/nonmatchings/pls17", efct_set3);

INCLUDE_ASM("asm/nonmatchings/pls17", free_set4);

INCLUDE_ASM("asm/nonmatchings/pls17", pls17_move4);

INCLUDE_ASM("asm/nonmatchings/pls17", pls17_int4);

extern void (*pls17_jmp_mv4_tbl__181[])();
void pls17_mov4();
void pls17_mov4(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    if (wk->unk_001 != temp_s0->unk_001) {
        Push_work();
        return;
    }
    pls17_jmp_mv4_tbl__181[wk->unk_005]();
    M2C_FIELD(wk, s32 *, 0x28) = (s32) M2C_FIELD(temp_s0, s32 *, 0x28);
}

INCLUDE_ASM("asm/nonmatchings/pls17", pls17_mv40);

INCLUDE_ASM("asm/nonmatchings/pls17", pls17_mv41);

void pls17_mv42();
void pls17_mv42(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_002[0] = 0;
    }
    ef_char_move();
}

INCLUDE_ASM("asm/nonmatchings/pls17", pls17_move5);

void pls17_die(PLW *wk) {
    wk->unk_004 += 1;
    pls17_ers(wk);
}

void pls17_ers(PLW *wk) {
    Push_work();
}
