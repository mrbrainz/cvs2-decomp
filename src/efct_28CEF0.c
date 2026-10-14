#include "common.h"
#include "plw.h"
extern void (*pls2a_ty00_tbl__106[])();
void type00_move_0028D4B0();
void efct_ers_0028DBF0();
void efct_die_0028DBE0();

INCLUDE_ASM("asm/nonmatchings/efct_28CEF0", efct2a_set);

INCLUDE_ASM("asm/nonmatchings/efct_28CEF0", free_set_0028CF20);

INCLUDE_ASM("asm/nonmatchings/efct_28CEF0", pls2a_set);

INCLUDE_ASM("asm/nonmatchings/efct_28CEF0", efct_set_0028D020);

INCLUDE_ASM("asm/nonmatchings/efct_28CEF0", free_move_0028D090);

INCLUDE_ASM("asm/nonmatchings/efct_28CEF0", efct_move_0028D120);

INCLUDE_ASM("asm/nonmatchings/efct_28CEF0", free_int_0028D1B0);

INCLUDE_ASM("asm/nonmatchings/efct_28CEF0", efct_int_0028D260);

INCLUDE_ASM("asm/nonmatchings/efct_28CEF0", free_mov_0028D320);

INCLUDE_ASM("asm/nonmatchings/efct_28CEF0", efct_mov_0028D3B0);

INCLUDE_ASM("asm/nonmatchings/efct_28CEF0", pls2a_move);

void type00_move_0028D4B0(PLW *wk) {
    pls2a_ty00_tbl__106[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/efct_28CEF0", type00_int_0028D4D0);

INCLUDE_ASM("asm/nonmatchings/efct_28CEF0", type00_mov_0028D5D0);

INCLUDE_ASM("asm/nonmatchings/efct_28CEF0", type01_move_0028D610);

INCLUDE_ASM("asm/nonmatchings/efct_28CEF0", type01_int_0028D630);

INCLUDE_ASM("asm/nonmatchings/efct_28CEF0", type02_move_0028D7F0);

INCLUDE_ASM("asm/nonmatchings/efct_28CEF0", type02_int_0028D810);

INCLUDE_ASM("asm/nonmatchings/efct_28CEF0", type02_mov_0028D940);

INCLUDE_ASM("asm/nonmatchings/efct_28CEF0", type03_move_0028D970);

INCLUDE_ASM("asm/nonmatchings/efct_28CEF0", type03_int_0028D990);

INCLUDE_ASM("asm/nonmatchings/efct_28CEF0", type03_mov_0028DB70);

void efct_die_0028DBE0(PLW *wk) {
    wk->unk_004 += 1;
    efct_ers_0028DBF0(wk);
}

void efct_ers_0028DBF0(PLW *wk) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/efct_28CEF0", free_char_set_0028DC00);

INCLUDE_ASM("asm/nonmatchings/efct_28CEF0", efct_char_set_0028DC80);
