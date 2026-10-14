#include "common.h"
#include "plw.h"
void yasakazuki_die();
s32 Push_hitck();
void pshl11_ers();

INCLUDE_ASM("asm/nonmatchings/pshl11", yasakazuki_set);

INCLUDE_ASM("asm/nonmatchings/pshl11", yasakazuki_move);

INCLUDE_ASM("asm/nonmatchings/pshl11", yasakazuki_int);

INCLUDE_ASM("asm/nonmatchings/pshl11", yasakazuki_mov);

void yasakazuki_die(PLW *wk) {
    wk->unk_004 += 1;
}

INCLUDE_ASM("asm/nonmatchings/pshl11", pshl11_set);

INCLUDE_ASM("asm/nonmatchings/pshl11", pshl11_02_set);

INCLUDE_ASM("asm/nonmatchings/pshl11", pshl11_00_move);

INCLUDE_ASM("asm/nonmatchings/pshl11", pshl11_01_move);

INCLUDE_ASM("asm/nonmatchings/pshl11", pshl11_02_move);

INCLUDE_ASM("asm/nonmatchings/pshl11", pshl11_00_int);

INCLUDE_ASM("asm/nonmatchings/pshl11", pshl11_01_int);

INCLUDE_ASM("asm/nonmatchings/pshl11", pshl11_02_int);

INCLUDE_ASM("asm/nonmatchings/pshl11", pshl11_00_mov);

INCLUDE_ASM("asm/nonmatchings/pshl11", pshl11_01_mov);

INCLUDE_ASM("asm/nonmatchings/pshl11", pshl11_02_mov);

INCLUDE_ASM("asm/nonmatchings/pshl11", pshl11_00_die);

INCLUDE_ASM("asm/nonmatchings/pshl11", pshl11_00_die0);

INCLUDE_ASM("asm/nonmatchings/pshl11", pshl11_00_die1);

INCLUDE_ASM("asm/nonmatchings/pshl11", pshl11_01_die);

INCLUDE_ASM("asm/nonmatchings/pshl11", pshl11_01_die0);

INCLUDE_ASM("asm/nonmatchings/pshl11", pshl11_01_die1);

INCLUDE_ASM("asm/nonmatchings/pshl11", pshl11_02_die);

INCLUDE_ASM("asm/nonmatchings/pshl11", pshl11_02_die0);

INCLUDE_ASM("asm/nonmatchings/pshl11", pshl11_02_die1);

void pshl11_ers(PLW *wk) {
    Push_hitck();
}
