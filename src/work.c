#include "common.h"
#include "plw.h"
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/work", Work_init_all);

M2C_UNK Hitck_init();
M2C_UNK Player_work_init(M2C_UNK);
M2C_UNK WorkStackClear();
M2C_UNK Work_init();
void Work_init_all_all();
void Work_init_all_all(void) {
    Work_init();
    Hitck_init();
    Player_work_init(0);
    Player_work_init(1);
    WorkStackClear();
}

INCLUDE_ASM("asm/nonmatchings/work", Player_work_init_sys);

INCLUDE_ASM("asm/nonmatchings/work", Player_work_init);

INCLUDE_ASM("asm/nonmatchings/work", pl_local_work_init);
