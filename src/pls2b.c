#include "common.h"
#include "plw.h"
#include "m2c.h"
extern void (*pls2b_jmp_tbl__59[])();
void pls2b_move00();
s32 Push_work();
void pls2b_ers();
void pls2b_die();

void free_set_0028DD70(void *arg0, s8 arg1);
void pls2b_set();
void pls2b_set(PLW *arg0, s32 arg1) {
    s32 temp_v1;

    temp_v1 = arg1 & 0xFF;
    switch (temp_v1) {                              /* irregular */
    case 0:
        free_set_0028DD70((void *)((s32) arg0), 0);
        break;
    case 1:
        free_set_0028DD70((void *)((s32) arg0), 1);
        break;
    case 2:
        free_set_0028DD70((void *)((s32) arg0), 2);
        break;
    }
}


s32 pls2b_move(void *);

void free_set_0028DD70(void *arg0, s8 arg1) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, s32 (**)(void *), 0x10) = pls2b_move;
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x8C);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x20) = arg1;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
    }
    pls2b_move(temp_v0);
}

INCLUDE_ASM("asm/nonmatchings/pls2b", pls2b_move);

void pls2b_move00(PLW *wk) {
    pls2b_jmp_tbl__59[wk->unk_004]();
}

extern void (*pls2b_jmp_tbl1__64[])();
void pls2b_move01();
void pls2b_move01(PLW *wk) {
    pls2b_jmp_tbl1__64[wk->unk_004]();
}

extern void (*pls2b_jmp_tbl1__69[])();
void pls2b_move02();
void pls2b_move02(PLW *wk) {
    pls2b_jmp_tbl1__69[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pls2b", pls2b_int);

INCLUDE_ASM("asm/nonmatchings/pls2b", pls2b_mov);

INCLUDE_ASM("asm/nonmatchings/pls2b", pls2b_int1);

INCLUDE_ASM("asm/nonmatchings/pls2b", pls2b_mov1);

INCLUDE_ASM("asm/nonmatchings/pls2b", pls2b_int2);

void pls2b_mov2();
void pls2b_mov2(PLW *wk) {
    if (wk->owner->unk_14E == 0) {
        ef_char_move();
    }
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
    }
}

void pls2b_die(PLW *wk) {
    wk->unk_004 += 1;
}

void pls2b_ers(PLW *wk) {
    Push_work();
}
