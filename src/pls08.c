#include "common.h"
#include "plw.h"
s32 Push_work();
void pls08_ers();

INCLUDE_ASM("asm/nonmatchings/pls08", pls08_set);

INCLUDE_ASM("asm/nonmatchings/pls08", pls08_move);

INCLUDE_ASM("asm/nonmatchings/pls08", type00_move_00276E40);

INCLUDE_ASM("asm/nonmatchings/pls08", type00_int_00276E60);

INCLUDE_ASM("asm/nonmatchings/pls08", type00_mov_00276F10);

INCLUDE_ASM("asm/nonmatchings/pls08", ty00_m00_00276F30);

INCLUDE_ASM("asm/nonmatchings/pls08", ty00_m01_00277030);

INCLUDE_ASM("asm/nonmatchings/pls08", ty00_m02_002770B0);

INCLUDE_ASM("asm/nonmatchings/pls08", ty00_m03_00277100);

INCLUDE_ASM("asm/nonmatchings/pls08", type01_move);

INCLUDE_ASM("asm/nonmatchings/pls08", type01_int);

INCLUDE_ASM("asm/nonmatchings/pls08", type01_mov);

INCLUDE_ASM("asm/nonmatchings/pls08", ty01_m00);

INCLUDE_ASM("asm/nonmatchings/pls08", ty01_m01);

INCLUDE_ASM("asm/nonmatchings/pls08", pls08_die);

void pls08_ers(PLW *wk) {
    Push_work();
}
