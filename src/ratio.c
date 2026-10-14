#include "common.h"
#include "plw.h"
void ratio_sub_end();

INCLUDE_ASM("asm/nonmatchings/ratio", ratio_select);

INCLUDE_ASM("asm/nonmatchings/ratio", ratio_sel_sub);

INCLUDE_ASM("asm/nonmatchings/ratio", ratio_sub_init);

INCLUDE_ASM("asm/nonmatchings/ratio", ratio_sub_wait);

INCLUDE_ASM("asm/nonmatchings/ratio", ratio_sub_sel);

INCLUDE_ASM("asm/nonmatchings/ratio", ratio_sub_dec);

void ratio_sub_end(void) {

}

INCLUDE_ASM("asm/nonmatchings/ratio", ratio_ratio_adjust);

INCLUDE_ASM("asm/nonmatchings/ratio", ratio_sel_pl_check);

INCLUDE_ASM("asm/nonmatchings/ratio", ratio_sel_team_check);
