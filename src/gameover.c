#include "common.h"
#include "plw.h"
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/gameover", GameoverMainMove);

INCLUDE_ASM("asm/nonmatchings/gameover", gameover_load);

INCLUDE_ASM("asm/nonmatchings/gameover", gameover_init);

INCLUDE_ASM("asm/nonmatchings/gameover", gameover_move);

INCLUDE_ASM("asm/nonmatchings/gameover", gameover_save);

INCLUDE_ASM("asm/nonmatchings/gameover", gameover_exit);

extern void (*gover_move_jp__136[2])();
void gover_set_move();
void gover_set_move(void *arg0) {
    gover_move_jp__136[M2C_FIELD(arg0, s8 *, 0x23)]();
}

INCLUDE_ASM("asm/nonmatchings/gameover", gover_set_0000);

INCLUDE_ASM("asm/nonmatchings/gameover", gover_set_0001);

INCLUDE_ASM("asm/nonmatchings/gameover", gemeover_set00);

INCLUDE_ASM("asm/nonmatchings/gameover", gemeover_set01);

INCLUDE_ASM("asm/nonmatchings/gameover", sand_storm_set);

INCLUDE_ASM("asm/nonmatchings/gameover", sand_storm);

INCLUDE_ASM("asm/nonmatchings/gameover", name_entry_set);

INCLUDE_ASM("asm/nonmatchings/gameover", name_entry_set2);

INCLUDE_ASM("asm/nonmatchings/gameover", mdl_pos_set);

INCLUDE_ASM("asm/nonmatchings/gameover", mdl_rot_set);

INCLUDE_ASM("asm/nonmatchings/gameover", rate_add);

INCLUDE_ASM("asm/nonmatchings/gameover", name_entry_move);

INCLUDE_ASM("asm/nonmatchings/gameover", entry_mv00);

INCLUDE_ASM("asm/nonmatchings/gameover", entry_mv02);

INCLUDE_ASM("asm/nonmatchings/gameover", entry_mv03);
