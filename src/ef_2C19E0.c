#include "common.h"
#include "plw.h"
extern void (*set02_jmp__172[])();
void set02_mv();
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/ef_2C19E0", ef_hit_set);

INCLUDE_ASM("asm/nonmatchings/ef_2C19E0", ef_phit_set);

INCLUDE_ASM("asm/nonmatchings/ef_2C19E0", ef_phit_blade_set);

INCLUDE_ASM("asm/nonmatchings/ef_2C19E0", ef_phit_spe_set);

INCLUDE_ASM("asm/nonmatchings/ef_2C19E0", ef_phit_spe_ctr_set);

INCLUDE_ASM("asm/nonmatchings/ef_2C19E0", ef_phit_sup_set);

INCLUDE_ASM("asm/nonmatchings/ef_2C19E0", ef_hit_comn);

void set02_mv(void *arg0) {
    set02_jmp__172[M2C_FIELD(arg0, s8 *, 0x23)]();
}

INCLUDE_ASM("asm/nonmatchings/ef_2C19E0", ef_hit_move00);

INCLUDE_ASM("asm/nonmatchings/ef_2C19E0", ef_hit_move01);

INCLUDE_ASM("asm/nonmatchings/ef_2C19E0", ef_hit_move02);

INCLUDE_ASM("asm/nonmatchings/ef_2C19E0", ef_hit_move03);

INCLUDE_ASM("asm/nonmatchings/ef_2C19E0", hit_efct_set);

INCLUDE_ASM("asm/nonmatchings/ef_2C19E0", hit_combo_check);

INCLUDE_ASM("asm/nonmatchings/ef_2C19E0", set02_ef_move);
