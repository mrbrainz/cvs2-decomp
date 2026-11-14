#include "common.h"
#include "plw.h"
extern void (*set02_jmp__172[])();
static void set02_mv();
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/ef_2C19E0", ef_hit_set);

INCLUDE_ASM("asm/nonmatchings/ef_2C19E0", ef_phit_set);

INCLUDE_ASM("asm/nonmatchings/ef_2C19E0", ef_phit_blade_set);

INCLUDE_ASM("asm/nonmatchings/ef_2C19E0", ef_phit_spe_set);

INCLUDE_ASM("asm/nonmatchings/ef_2C19E0", ef_phit_spe_ctr_set);

INCLUDE_ASM("asm/nonmatchings/ef_2C19E0", ef_phit_sup_set);

INCLUDE_ASM("asm/nonmatchings/ef_2C19E0", ef_hit_comn);

static void set02_mv(void *arg0) {
    set02_jmp__172[M2C_FIELD(arg0, s8 *, 0x23)]();
}

extern u8 model_work[];
void ef_hit_move00(PLW *arg0);
void ef_hit_move00(PLW *arg0) {
    s16 temp_v1_2;
    s8 temp_v1;

    temp_v1 = arg0->unk_004;
    if (temp_v1 == 0) {
        arg0->unk_004 = (s8) (temp_v1 + 1);
        arg0->timer = 0xF;
        arg0->timer2 = 0;
        arg0->unk_002 = 1;
        arg0->unk_0AC = (s16) (((Rnd() & 0xF) << 0xC) + 0x800);
    }
    temp_v1_2 = arg0->timer - 1;
    arg0->timer = temp_v1_2;
    if ((s16) temp_v1_2 < 0) {
        Push_work(arg0);
        return;
    }
    arg0->unk_088 = (s16) arg0->timer2;
    arg0->unk_02C = (u8 *) (model_work + 0x20);
    arg0->timer2 = (s16) (arg0->timer2 + 1);
}

INCLUDE_ASM("asm/nonmatchings/ef_2C19E0", ef_hit_move01);

INCLUDE_ASM("asm/nonmatchings/ef_2C19E0", ef_hit_move02);

INCLUDE_ASM("asm/nonmatchings/ef_2C19E0", ef_hit_move03);

INCLUDE_ASM("asm/nonmatchings/ef_2C19E0", hit_efct_set);

extern u16 particle_num[][3];
static s32 hit_combo_check(u8 *arg0, u8 arg1, u8 arg2);
static s32 hit_combo_check(u8 *arg0, u8 arg1, u8 arg2) {
    s32 temp_a3;
    s32 var_v0;

    temp_a3 = *(arg0 + 0x184);
    if (temp_a3 > 2) {
        var_v0 = particle_num[arg1][arg2] - temp_a3;
        if (var_v0 <= 0) { var_v0 = 1; goto end; }
    } else {
        var_v0 = particle_num[arg1][arg2];
    }
 end:
    return var_v0;
}

INCLUDE_ASM("asm/nonmatchings/ef_2C19E0", set02_ef_move);
