#include "common.h"
#include "plw.h"
void stage_vs_nando();
void point_change();
s32 nando_cut();
extern s16 nando_point;
void nando_calc();

INCLUDE_ASM("asm/nonmatchings/nando", nando_init);

INCLUDE_ASM("asm/nonmatchings/nando", training_nando_check);

INCLUDE_ASM("asm/nonmatchings/nando", nando_set_sub);

INCLUDE_ASM("asm/nonmatchings/nando", stage_nando);

INCLUDE_ASM("asm/nonmatchings/nando", round_nando);

void stage_vs_nando(void) {
    player_work->unk_1DD = 0x10;
    player_work[1].unk_1DD = 0x10;
}

INCLUDE_ASM("asm/nonmatchings/nando", nando_move);

void point_change(void) {
    s32 var_a0;

    var_a0 = (s16) nando_point >> 3;
    if (nando_point < 0) {
        var_a0 = (s32) (nando_point + 7) >> 3;
    }
    Sys->unk_03B[0xC7] = (s8) var_a0;
}

INCLUDE_ASM("asm/nonmatchings/nando", clr_nando);

INCLUDE_ASM("asm/nonmatchings/nando", timer_nando);

INCLUDE_ASM("asm/nonmatchings/nando", nando_limit);

INCLUDE_ASM("asm/nonmatchings/nando", nando_em_set);

INCLUDE_ASM("asm/nonmatchings/nando", nando_em_set_sub);

void nando_calc(s32 arg0) {
    nando_point += arg0;
    nando_cut();
}

INCLUDE_ASM("asm/nonmatchings/nando", nando_cut);

INCLUDE_ASM("asm/nonmatchings/nando", cont_nando);

INCLUDE_ASM("asm/nonmatchings/nando", round_end_nando);

INCLUDE_ASM("asm/nonmatchings/nando", nando_check_ck);

INCLUDE_ASM("asm/nonmatchings/nando", nage_nando);

INCLUDE_ASM("asm/nonmatchings/nando", special_nando);

INCLUDE_ASM("asm/nonmatchings/nando", super_nando);

INCLUDE_ASM("asm/nonmatchings/nando", atemi_nando);

INCLUDE_ASM("asm/nonmatchings/nando", combo_nando);

INCLUDE_ASM("asm/nonmatchings/nando", touroku_nando);

INCLUDE_ASM("asm/nonmatchings/nando", em_level_set);

INCLUDE_ASM("asm/nonmatchings/nando", em_level_sub);

INCLUDE_ASM("asm/nonmatchings/nando", oni_tbl_set);

INCLUDE_ASM("asm/nonmatchings/nando", oni_country);
