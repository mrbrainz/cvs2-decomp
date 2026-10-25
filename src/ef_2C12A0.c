#include "common.h"
#include "plw.h"
#include "m2c.h"
void ef_gr_set();

 ef_gr_hit_public();

void ef_gr_hit_set(void *arg0, M2C_UNK arg1, M2C_UNK arg2) {
    Vib_req((s32) M2C_FIELD(arg0, s8 *, 0x548), 4);
    ef_gr_hit_public(arg0, arg1, arg2, 0);
}

 ef_gr_hit_public();

void ef_sp_gr_hit_set(void *arg0, M2C_UNK arg1, M2C_UNK arg2) {
    Vib_req((s32) M2C_FIELD(arg0, s8 *, 0x548), 4);
    ef_gr_hit_public(arg0, arg1, arg2, 1);
    ef_gr_hit_public(arg0, arg1, arg2, 0);
}

void ef_gr_set(void *a0, void *a1, void *a2) {
    ef_gr_hit_public((void *)((void *)(a0)), a1, a2, (void *)2);
}

void ef_sp_wall_hit_set();
void ef_sp_wall_hit_set(void *arg0, M2C_UNK arg1, M2C_UNK arg2) {
    Vib_req((s32) M2C_FIELD(arg0, s8 *, 0x548), 4);
    ef_gr_hit_public(arg0, arg1, arg2, 3);
}

M2C_UNK ef_explosion_set(void *, M2C_UNK, M2C_UNK);
void ef_bomb_set();
void ef_bomb_set(PLW *arg0, M2C_UNK arg1, M2C_UNK arg2) {
    Vib_req((s32) arg0->unk_08C, 4);
    ef_explosion_set(arg0, arg1, arg2);
}

INCLUDE_ASM("asm/nonmatchings/ef_2C12A0", ef_gr_hit_public);

INCLUDE_ASM("asm/nonmatchings/ef_2C12A0", ef_gr_hit_move);
