#include "common.h"
#include "plw.h"
extern void (*dm08_id_jmp__254[])();
void dm08_mv();
void dm08_id01_move();
void dm08_id00_move();
void dm08_id00_init();

INCLUDE_ASM("asm/nonmatchings/dm08", Dm08_set);

INCLUDE_ASM("asm/nonmatchings/dm08", get_gp_pts);

INCLUDE_ASM("asm/nonmatchings/dm08", rank_set_sub);

INCLUDE_ASM("asm/nonmatchings/dm08", rank_pull_sub);

INCLUDE_ASM("asm/nonmatchings/dm08", Set_rank_name);

INCLUDE_ASM("asm/nonmatchings/dm08", SetGroove);

INCLUDE_ASM("asm/nonmatchings/dm08", set_groove_sub);

void dm08_mv(PLW *wk) {
    dm08_id_jmp__254[wk->unk_01C[7]]();
}

INCLUDE_ASM("asm/nonmatchings/dm08", dm08_id00);

void dm08_id00_init(PLW *wk) {

}

void dm08_id00_move(PLW *wk) {

}

INCLUDE_ASM("asm/nonmatchings/dm08", dm08_id01);

INCLUDE_ASM("asm/nonmatchings/dm08", dm08_id01_init);

void dm08_id01_move(PLW *wk) {

}

INCLUDE_ASM("asm/nonmatchings/dm08", dm08_id02);

INCLUDE_ASM("asm/nonmatchings/dm08", dm08_id02_init);

INCLUDE_ASM("asm/nonmatchings/dm08", dm08_id02_move);

INCLUDE_ASM("asm/nonmatchings/dm08", dm08_id03);

INCLUDE_ASM("asm/nonmatchings/dm08", pl_face_uv);

INCLUDE_ASM("asm/nonmatchings/dm08", dm08_id03_init);

INCLUDE_ASM("asm/nonmatchings/dm08", dm08_id03_move);

INCLUDE_ASM("asm/nonmatchings/dm08", dm08_id04);

INCLUDE_ASM("asm/nonmatchings/dm08", dm08_id05);

INCLUDE_ASM("asm/nonmatchings/dm08", dm08_id06);

INCLUDE_ASM("asm/nonmatchings/dm08", dm08_id07);

INCLUDE_ASM("asm/nonmatchings/dm08", dm08_id08);

INCLUDE_ASM("asm/nonmatchings/dm08", dm08_id09);

INCLUDE_ASM("asm/nonmatchings/dm08", dm08_id0a);

INCLUDE_ASM("asm/nonmatchings/dm08", dm08_id0b);

INCLUDE_ASM("asm/nonmatchings/dm08", dm08_id0c);

INCLUDE_ASM("asm/nonmatchings/dm08", dm08_id0d);

INCLUDE_ASM("asm/nonmatchings/dm08", dm08_id0e);
