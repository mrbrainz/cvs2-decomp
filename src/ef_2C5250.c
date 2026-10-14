#include "common.h"
#include "plw.h"
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/ef_2C5250", ef_ikari_set);

INCLUDE_ASM("asm/nonmatchings/ef_2C5250", ef_mark_comn_002C5330);

M2C_UNK type00_move_002C54D0();
M2C_UNK type01_move_002C56F0();
void ef_ikari_move();
void ef_ikari_move(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0x20) == 0) {
        type00_move_002C54D0();
        return;
    }
    type01_move_002C56F0();
}

INCLUDE_ASM("asm/nonmatchings/ef_2C5250", type00_move_002C54D0);

INCLUDE_ASM("asm/nonmatchings/ef_2C5250", type01_move_002C56F0);
