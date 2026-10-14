#include "common.h"
#include "plw.h"
extern void (*dm03_id_jmp__168[])();
void dm03_mv();

INCLUDE_ASM("asm/nonmatchings/dm03", Dm03_set);

INCLUDE_ASM("asm/nonmatchings/dm03", Dm03_set10);

INCLUDE_ASM("asm/nonmatchings/dm03", get_tbl_num);

INCLUDE_ASM("asm/nonmatchings/dm03", get_seq_idx);

INCLUDE_ASM("asm/nonmatchings/dm03", dm03_tbl_set);

INCLUDE_ASM("asm/nonmatchings/dm03", dm03_pos_set);

INCLUDE_ASM("asm/nonmatchings/dm03", dm03_ang_set);

INCLUDE_ASM("asm/nonmatchings/dm03", dm03_scl_set);

INCLUDE_ASM("asm/nonmatchings/dm03", dm03_alp_set);

void dm03_mv(PLW *wk) {
    dm03_id_jmp__168[wk->unk_01C[7]]();
}

INCLUDE_ASM("asm/nonmatchings/dm03", dm03_id00);

INCLUDE_ASM("asm/nonmatchings/dm03", dm03_id00_init);

INCLUDE_ASM("asm/nonmatchings/dm03", dm03_id00_move);

INCLUDE_ASM("asm/nonmatchings/dm03", dm03_id01);

INCLUDE_ASM("asm/nonmatchings/dm03", dm03_id01_init);

INCLUDE_ASM("asm/nonmatchings/dm03", dm03_id01_move);

INCLUDE_ASM("asm/nonmatchings/dm03", dm03_id02);

INCLUDE_ASM("asm/nonmatchings/dm03", dm03_id02_init);

INCLUDE_ASM("asm/nonmatchings/dm03", dm03_id02_move);

INCLUDE_ASM("asm/nonmatchings/dm03", dm03_id03);

INCLUDE_ASM("asm/nonmatchings/dm03", dm03_id03_init);

INCLUDE_ASM("asm/nonmatchings/dm03", dm03_id03_move);

INCLUDE_ASM("asm/nonmatchings/dm03", dm03_id04);

INCLUDE_ASM("asm/nonmatchings/dm03", dm03_id04_init);

INCLUDE_ASM("asm/nonmatchings/dm03", dm03_id04_move);

INCLUDE_ASM("asm/nonmatchings/dm03", dm03_id05);

INCLUDE_ASM("asm/nonmatchings/dm03", dm03_id05_init);

INCLUDE_ASM("asm/nonmatchings/dm03", dm03_id05_move);

INCLUDE_ASM("asm/nonmatchings/dm03", dm03_id06);

INCLUDE_ASM("asm/nonmatchings/dm03", id06_uv_set);

INCLUDE_ASM("asm/nonmatchings/dm03", dm03_id06_init);

INCLUDE_ASM("asm/nonmatchings/dm03", dm03_id06_move);

INCLUDE_ASM("asm/nonmatchings/dm03", dm03_id07);

INCLUDE_ASM("asm/nonmatchings/dm03", dm03_id07_init);

INCLUDE_ASM("asm/nonmatchings/dm03", dm03_id07_move);

INCLUDE_ASM("asm/nonmatchings/dm03", dm03_id08);

INCLUDE_ASM("asm/nonmatchings/dm03", dm03_id08_init);

INCLUDE_ASM("asm/nonmatchings/dm03", dm03_id08_move);

INCLUDE_ASM("asm/nonmatchings/dm03", dm03_id09);

INCLUDE_ASM("asm/nonmatchings/dm03", dm03_id09_init);

INCLUDE_ASM("asm/nonmatchings/dm03", dm03_id09_move);

INCLUDE_ASM("asm/nonmatchings/dm03", dm03_id0a);

INCLUDE_ASM("asm/nonmatchings/dm03", dm03_id0a_init);

INCLUDE_ASM("asm/nonmatchings/dm03", dm03_id0a_move);

INCLUDE_ASM("asm/nonmatchings/dm03", dm03_id0b);

INCLUDE_ASM("asm/nonmatchings/dm03", dm03_id0b_init);

INCLUDE_ASM("asm/nonmatchings/dm03", dm03_id0b_move);

INCLUDE_ASM("asm/nonmatchings/dm03", dm03_id0c);

INCLUDE_ASM("asm/nonmatchings/dm03", dm03_id0c_init);

INCLUDE_ASM("asm/nonmatchings/dm03", dm03_id0c_move);

INCLUDE_ASM("asm/nonmatchings/dm03", dm03_id0d);

INCLUDE_ASM("asm/nonmatchings/dm03", dm03_id0d_init);

INCLUDE_ASM("asm/nonmatchings/dm03", dm03_id0d_move);

INCLUDE_ASM("asm/nonmatchings/dm03", dm03_id0e);

INCLUDE_ASM("asm/nonmatchings/dm03", dm03_id0e_init);

INCLUDE_ASM("asm/nonmatchings/dm03", dm03_id0e_move);

INCLUDE_ASM("asm/nonmatchings/dm03", dm03_id0f);

INCLUDE_ASM("asm/nonmatchings/dm03", dm03_id0f_init);

INCLUDE_ASM("asm/nonmatchings/dm03", dm03_id0f_move);

INCLUDE_ASM("asm/nonmatchings/dm03", dm03_id10);

INCLUDE_ASM("asm/nonmatchings/dm03", dm03_id10_init);

INCLUDE_ASM("asm/nonmatchings/dm03", dm03_id10_move);

INCLUDE_ASM("asm/nonmatchings/dm03", dm03_id11);

INCLUDE_ASM("asm/nonmatchings/dm03", dm03_id11_move);

INCLUDE_ASM("asm/nonmatchings/dm03", dm03_id12);

INCLUDE_ASM("asm/nonmatchings/dm03", dm03_id12_init);

INCLUDE_ASM("asm/nonmatchings/dm03", dm03_id12_move);
