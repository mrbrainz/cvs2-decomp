#include "common.h"
#include "plw.h"
extern void (*dm02_id_jmp__38[])();
void dm02_move();

void dm02_move(PLW *wk) {
    dm02_id_jmp__38[wk->unk_01C[7]]();
}

INCLUDE_ASM("asm/nonmatchings/dm02", dm02_move_000);

INCLUDE_ASM("asm/nonmatchings/dm02", dm02_move_001);

INCLUDE_ASM("asm/nonmatchings/dm02", dm02_move_002);

INCLUDE_ASM("asm/nonmatchings/dm02", dm02_move_003);

INCLUDE_ASM("asm/nonmatchings/dm02", dm02_move_004);

INCLUDE_ASM("asm/nonmatchings/dm02", reader_pl_type);

INCLUDE_ASM("asm/nonmatchings/dm02", dm0204_uv_set);

INCLUDE_ASM("asm/nonmatchings/dm02", dm02_move_005);

INCLUDE_ASM("asm/nonmatchings/dm02", dm02_move_006);

INCLUDE_ASM("asm/nonmatchings/dm02", dm02_move_007);

INCLUDE_ASM("asm/nonmatchings/dm02", dm02_move_008);

INCLUDE_ASM("asm/nonmatchings/dm02", dm02_move_009);

INCLUDE_ASM("asm/nonmatchings/dm02", dm02_move_009_sub);

INCLUDE_ASM("asm/nonmatchings/dm02", dm02_move_010);

INCLUDE_ASM("asm/nonmatchings/dm02", dm02_move_011);

INCLUDE_ASM("asm/nonmatchings/dm02", dm02_move_012);

INCLUDE_ASM("asm/nonmatchings/dm02", dm02_move_013);

INCLUDE_ASM("asm/nonmatchings/dm02", dm02_move_014);

INCLUDE_ASM("asm/nonmatchings/dm02", dm02_move_015);

INCLUDE_ASM("asm/nonmatchings/dm02", dm02_move_016);

INCLUDE_ASM("asm/nonmatchings/dm02", dm02_move_017);

INCLUDE_ASM("asm/nonmatchings/dm02", dm02_00_set);

INCLUDE_ASM("asm/nonmatchings/dm02", dm02_00_set2_sub);

INCLUDE_ASM("asm/nonmatchings/dm02", dm02_00_set2);

INCLUDE_ASM("asm/nonmatchings/dm02", dm02_00_set3);

INCLUDE_ASM("asm/nonmatchings/dm02", dm02_00_set4);

INCLUDE_ASM("asm/nonmatchings/dm02", sel_spark_set);
