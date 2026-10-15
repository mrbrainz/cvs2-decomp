#include "common.h"
#include "plw.h"
#include "m2c.h"
extern void (*dm02_id_jmp__38[])();
void dm02_move();

void dm02_move(PLW *wk) {
    dm02_id_jmp__38[wk->unk_020[3]]();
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

void dm02_move_013();
void dm02_move_013(PLW *wk) {
    PLW *temp_a3;
    s8 temp_a2;

    temp_a2 = wk->unk_004;
    temp_a3 = wk->owner;
    switch (temp_a2) {                              /* irregular */
    case 0:
        wk->unk_004 = temp_a2 + 1;
        wk->unk_002[0] = 1;
        /* fallthrough */
    case 1:
        if (M2C_FIELD(temp_a3, s16 *, 0x1C) == 0) {
            wk->unk_004 += 1;
            wk->unk_002[0] = 0;
        }
        M2C_FIELD(wk, f32 *, 0x64) = (f32) M2C_FIELD(temp_a3, f32 *, 0x64);
        M2C_FIELD(wk, f32 *, 0x68) = (f32) M2C_FIELD(temp_a3, f32 *, 0x68);
        M2C_FIELD(wk, f32 *, 0x6C) = (f32) M2C_FIELD(temp_a3, f32 *, 0x6C);
        break;
    case 2:
        Push_work();
        break;
    }
}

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
