#include "common.h"
#include "plw.h"
extern void (*bat_400_jp__163[])();
void bat_400();
void pl0e_bat_die();
s32 Push_work();
void pl0e_bat_erase();

INCLUDE_ASM("asm/nonmatchings/bat", pl0e_bat_set);

INCLUDE_ASM("asm/nonmatchings/bat", rate_add_nm);

INCLUDE_ASM("asm/nonmatchings/bat", rate_add_sub);

INCLUDE_ASM("asm/nonmatchings/bat", pl0e_bat_main);

INCLUDE_ASM("asm/nonmatchings/bat", bat_prio_set);

INCLUDE_ASM("asm/nonmatchings/bat", bat_000);

INCLUDE_ASM("asm/nonmatchings/bat", bat_100);

INCLUDE_ASM("asm/nonmatchings/bat", bat_100_init);

INCLUDE_ASM("asm/nonmatchings/bat", bat_100_move);

INCLUDE_ASM("asm/nonmatchings/bat", bat_200);

INCLUDE_ASM("asm/nonmatchings/bat", bat_200_init);

INCLUDE_ASM("asm/nonmatchings/bat", bat_200_move);

INCLUDE_ASM("asm/nonmatchings/bat", bat_300);

INCLUDE_ASM("asm/nonmatchings/bat", bat_300_init);

void bat_400(PLW *wk) {
    bat_400_jp__163[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/bat", bat_400_init);

INCLUDE_ASM("asm/nonmatchings/bat", bat_400_move);

INCLUDE_ASM("asm/nonmatchings/bat", bat_500);

INCLUDE_ASM("asm/nonmatchings/bat", bat_500_init);

INCLUDE_ASM("asm/nonmatchings/bat", bat_500_move);

INCLUDE_ASM("asm/nonmatchings/bat", bat_700);

INCLUDE_ASM("asm/nonmatchings/bat", bat_700_init);

INCLUDE_ASM("asm/nonmatchings/bat", bat_700_move);

INCLUDE_ASM("asm/nonmatchings/bat", bat_800);

INCLUDE_ASM("asm/nonmatchings/bat", bat_800_init);

INCLUDE_ASM("asm/nonmatchings/bat", bat_800_move);

INCLUDE_ASM("asm/nonmatchings/bat", bat_800_die);

INCLUDE_ASM("asm/nonmatchings/bat", bat_900);

INCLUDE_ASM("asm/nonmatchings/bat", bat_900_init);

INCLUDE_ASM("asm/nonmatchings/bat", bat_a00);

INCLUDE_ASM("asm/nonmatchings/bat", bat_a00_init);

INCLUDE_ASM("asm/nonmatchings/bat", bat_a00_move);

INCLUDE_ASM("asm/nonmatchings/bat", bat_b00);

INCLUDE_ASM("asm/nonmatchings/bat", bat_b00_init);

INCLUDE_ASM("asm/nonmatchings/bat", bat_b00_move);

INCLUDE_ASM("asm/nonmatchings/bat", bat_b00_die);

INCLUDE_ASM("asm/nonmatchings/bat", bat_c00);

INCLUDE_ASM("asm/nonmatchings/bat", bat_c00_init);

INCLUDE_ASM("asm/nonmatchings/bat", bat_c00_move);

INCLUDE_ASM("asm/nonmatchings/bat", bat_d00);

INCLUDE_ASM("asm/nonmatchings/bat", bat_d00_init);

INCLUDE_ASM("asm/nonmatchings/bat", bat_d00_move);

INCLUDE_ASM("asm/nonmatchings/bat", bat_d00_die);

void pl0e_bat_die(PLW *wk) {
    wk->unk_004 += 1;
    wk->unk_002[0] = 0;
}

void pl0e_bat_erase(PLW *wk) {
    Push_work();
}
