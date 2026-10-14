#include "common.h"
#include "plw.h"
void dm06_id11_move();
void dm06_id11_init();
void dm06_id10_init();
void dm06_id03_move();
void dm06_id03_init();
s32 Push_work();
void dm06_id02_move();
void dm06_id01_move();

INCLUDE_ASM("asm/nonmatchings/dm06", Dm06_set);

INCLUDE_ASM("asm/nonmatchings/dm06", get_tbl_num_00168B70);

INCLUDE_ASM("asm/nonmatchings/dm06", get_seq_idx_00168BC0);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_tbl_set);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_pos_set);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_ang_set);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_scl_set);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_mv);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id00);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id00_init);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id00_move);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id01);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id01_init);

void dm06_id01_move(PLW *wk) {

}

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id02);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id02_init);

void dm06_id02_move(PLW *wk) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id03);

void dm06_id03_init(PLW *wk) {

}

void dm06_id03_move(PLW *wk) {

}

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id04);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id04_init);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id04_move);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id05);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id05_init);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id05_move);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id09);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id09_init);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id09_move);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id0a);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id0a_init);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id0a_move);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id0b);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id0b_init);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id0c);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id0c_init);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id0d);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id0d_init);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id0d_move);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id0e);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id0e_init);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id0e_move);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id0f);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id0f_init);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id0f_move);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id10);

void dm06_id10_init(PLW *wk) {
    dm06_id00_init(wk);
}

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id10_move);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id11);

void dm06_id11_init(PLW *wk) {

}

void dm06_id11_move(PLW *wk) {

}
