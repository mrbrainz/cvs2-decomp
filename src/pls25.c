#include "common.h"
#include "plw.h"
extern void (*pls25_ty00_tbl__54[])();
void type00_move_00287A20();
void pls25_ers();
void pls25_die();

INCLUDE_ASM("asm/nonmatchings/pls25", pls25_set);

extern void (*pls25_jmp_tbl__44[])();
void pls25_move(PLW *wk);
void pls25_move(PLW *wk) {
    PLW *temp_a2;
    PLW *temp_a3;
    s8 temp_a1;

    temp_a2 = wk->owner;
    temp_a1 = wk->unk_001;
    temp_a3 = temp_a2->opp;
    if ((temp_a1 != temp_a2->unk_001) || ((u8) temp_a2->unk_190[2] != 0)) {
        Push_work(wk);
        return;
    }
    if ((u8) temp_a3->unk_1A3[1] == 0) {
        pls25_jmp_tbl__44[wk->unk_020](wk);
    }
}

void type00_move_00287A20(PLW *wk) {
    pls25_ty00_tbl__54[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pls25", type00_int_00287A40);

INCLUDE_ASM("asm/nonmatchings/pls25", type00_mov_00287B40);

extern void (*pls25_ty01_tbl__70[])();
void type01_move_00287BA0();
void type01_move_00287BA0(PLW *wk) {
    pls25_ty01_tbl__70[wk->unk_004]();
}

void type01_mov_00287BC0();
void type01_mov_00287BC0(PLW *wk) {
    ef_char_move();
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_002 = 0;
    }
}

extern void (*pls25_ty02_tbl__81[])();
void type02_move_00287C00();
void type02_move_00287C00(PLW *wk) {
    pls25_ty02_tbl__81[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pls25", type02_int_00287C20);

INCLUDE_ASM("asm/nonmatchings/pls25", type02_mov_00287D40);

void pls25_die(PLW *wk) {
    wk->unk_004 += 1;
    pls25_ers(wk);
}

void pls25_ers(PLW *wk) {
    Push_work();
}
