#include "common.h"
#include "plw.h"
void ef_gr_set();

INCLUDE_ASM("asm/nonmatchings/ef_2C12A0", ef_gr_hit_set);

INCLUDE_ASM("asm/nonmatchings/ef_2C12A0", ef_sp_gr_hit_set);

void ef_gr_set(void *a0, void *a1, void *a2) {
    ef_gr_hit_public(a0, a1, a2, (void *)2);
}

INCLUDE_ASM("asm/nonmatchings/ef_2C12A0", ef_sp_wall_hit_set);

INCLUDE_ASM("asm/nonmatchings/ef_2C12A0", ef_bomb_set);

INCLUDE_ASM("asm/nonmatchings/ef_2C12A0", ef_gr_hit_public);

INCLUDE_ASM("asm/nonmatchings/ef_2C12A0", ef_gr_hit_move);
