#include "common.h"
#include "plw.h"
#include "m2c.h"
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
    dm08_id_jmp__254[wk->unk_020[3]]();
}

extern void (*dm08_id00_jmp__259[2])();
void dm08_id00();
void dm08_id00(PLW *wk) {
    dm08_id00_jmp__259[wk->unk_004]();
}

void dm08_id00_init(PLW *wk) {

}

void dm08_id00_move(PLW *wk) {

}

extern void (*dm08_id01_jmp__272[2])();
void dm08_id01();
void dm08_id01(PLW *wk) {
    dm08_id01_jmp__272[wk->unk_004]();
}

extern u8 model_work[];
void dm08_id01_init();
void dm08_id01_init(PLW *wk) {
    wk->unk_004 += 1;
    if (wk->unk_006 != 0) {
        wk->step = 0x4F;
    }
    M2C_FIELD(wk, s16 *, 0x88) = (s16) wk->step;
    M2C_FIELD(wk, void **, 0x2C) = (void *) (model_work + 0x40);
}

void dm08_id01_move(PLW *wk) {

}

extern void (*dm08_id02_jmp__287[2])();
void dm08_id02();
void dm08_id02(PLW *wk) {
    dm08_id02_jmp__287[wk->unk_004]();
}

void dm08_id02_init();
void dm08_id02_init(PLW *wk) {
    wk->unk_004 += 1;
    wk->unk_028 = (s32) (wk->unk_028 & ~0xE);
    wk->unk_028 = (s32) (wk->unk_028 | 0x4000);
    M2C_FIELD(wk, s32 *, 0x54) = 0x3B800000;
    M2C_FIELD(wk, s32 *, 0x58) = 0x3B800000;
}

INCLUDE_ASM("asm/nonmatchings/dm08", dm08_id02_move);

extern void (*dm08_id03_jmp__319[2])();
void dm08_id03();
void dm08_id03(PLW *wk) {
    dm08_id03_jmp__319[wk->unk_004]();
}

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
