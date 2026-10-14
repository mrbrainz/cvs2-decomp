#include "common.h"
#include "plw.h"

INCLUDE_ASM("asm/nonmatchings/select", disp_select);

INCLUDE_ASM("asm/nonmatchings/select", current_makedisp);

INCLUDE_ASM("asm/nonmatchings/select", first_makedisp);

INCLUDE_ASM("asm/nonmatchings/select", unify_khmem);

INCLUDE_ASM("asm/nonmatchings/select", select_tostr);

INCLUDE_ASM("asm/nonmatchings/select", select_subtostr);

INCLUDE_ASM("asm/nonmatchings/select", kh_learn);

INCLUDE_ASM("asm/nonmatchings/select", prev_learn);

INCLUDE_ASM("asm/nonmatchings/select", wd_learn);

extern s8 prev_yomi[];
void clear_prevwd();
void clear_prevwd(void) {
    prev_yomi[0] = 0;
}

INCLUDE_ASM("asm/nonmatchings/select", add_prevwd);

INCLUDE_ASM("asm/nonmatchings/select", raw_newwd);
