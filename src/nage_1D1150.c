#include "common.h"
#include "plw.h"
extern void (*nage_pdrive_tbl__995[])();
void nage_pdrive();

INCLUDE_ASM("asm/nonmatchings/nage_1D1150", nage_jman);

void nage_pdrive(PLW *wk) {
    nage_pdrive_tbl__995[(u8) wk->unk_3C2[3]]();
}

INCLUDE_ASM("asm/nonmatchings/nage_1D1150", nage_pdrive00);

INCLUDE_ASM("asm/nonmatchings/nage_1D1150", nage_pdrive01);

INCLUDE_ASM("asm/nonmatchings/nage_1D1150", nage_pdrive02);

INCLUDE_ASM("asm/nonmatchings/nage_1D1150", nage_pdrive03);

extern void (*nage_kami_tbl__1024[2])();
void nage_kami();
void nage_kami(PLW *wk) {
    nage_kami_tbl__1024[(u8) wk->unk_3C2[3]]();
}

INCLUDE_ASM("asm/nonmatchings/nage_1D1150", nage_kami00);

INCLUDE_ASM("asm/nonmatchings/nage_1D1150", nage_kami01);
