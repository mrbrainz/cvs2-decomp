#include "common.h"
#include "plw.h"
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/ef_2C2D60", ef_guard_set);

INCLUDE_ASM("asm/nonmatchings/ef_2C2D60", ef_pguard_sp_set);

INCLUDE_ASM("asm/nonmatchings/ef_2C2D60", ef_gcrush_set);

INCLUDE_ASM("asm/nonmatchings/ef_2C2D60", ef_mark_comn);

INCLUDE_ASM("asm/nonmatchings/ef_2C2D60", motion_move);

INCLUDE_ASM("asm/nonmatchings/ef_2C2D60", ef_guard_move);

INCLUDE_ASM("asm/nonmatchings/ef_2C2D60", ef_guard_move0);

INCLUDE_ASM("asm/nonmatchings/ef_2C2D60", ef_guard_move3);

extern u8 model_work[];
void set03_char_set();
void set03_char_set(void *arg0, void *arg1) {
    M2C_FIELD(arg0, void **, 0xB8) = arg1;
    M2C_FIELD(arg0, s8 *, 0x90) = (s8) M2C_FIELD(arg1, s8 *, 0);
    M2C_FIELD(arg0, s8 *, 0x91) = (s8) M2C_FIELD(arg1, s8 *, 1);
    M2C_FIELD(arg0, s16 *, 0x92) = (s16) M2C_FIELD(arg1, s16 *, 2);
    M2C_FIELD(arg0, s16 *, 0x88) = (s16) M2C_FIELD(arg1, s16 *, 2);
    M2C_FIELD(arg0, void **, 0x2C) = (void *) (model_work + 0x20);
}

INCLUDE_ASM("asm/nonmatchings/ef_2C2D60", set03_char_move);
