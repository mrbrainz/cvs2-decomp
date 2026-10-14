#include "common.h"
#include "plw.h"
#include "m2c.h"

s32 GameTransSet(M2C_UNK *);
M2C_UNK Work_move(M2C_UNK);
extern u8 draw_dm00[];
extern void (*gameover_main_jmp__38[])();
s32 GameoverMainMove();
s32 GameoverMainMove(void) {
    gameover_main_jmp__38[Sys->unk_000[3]]();
    Work_move(5);
    return GameTransSet((void *)draw_dm00);
}

INCLUDE_ASM("asm/nonmatchings/gameover", gameover_load);

INCLUDE_ASM("asm/nonmatchings/gameover", gameover_init);

INCLUDE_ASM("asm/nonmatchings/gameover", gameover_move);

s32 AutoSave();
void gameover_save();
void gameover_save(void) {
    if (AutoSave() == 0) {
        Sys->unk_000[3] += 1;
    }
}

INCLUDE_ASM("asm/nonmatchings/gameover", gameover_exit);

extern void (*gover_move_jp__136[2])();
void gover_set_move();
void gover_set_move(void *arg0) {
    gover_move_jp__136[M2C_FIELD(arg0, s8 *, 0x23)]();
}

INCLUDE_ASM("asm/nonmatchings/gameover", gover_set_0000);

INCLUDE_ASM("asm/nonmatchings/gameover", gover_set_0001);

INCLUDE_ASM("asm/nonmatchings/gameover", gemeover_set00);

INCLUDE_ASM("asm/nonmatchings/gameover", gemeover_set01);

void *Pull_work(M2C_UNK, M2C_UNK, M2C_UNK);
extern u8 sand_storm[];
void sand_storm_set();
void sand_storm_set(void) {
    void *temp_v0;

    temp_v0 = Pull_work(0, 5, 0);
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)sand_storm;
        M2C_FIELD(Sys, s16 *, 0xE) = -1;
    }
}

INCLUDE_ASM("asm/nonmatchings/gameover", sand_storm);

INCLUDE_ASM("asm/nonmatchings/gameover", name_entry_set);

INCLUDE_ASM("asm/nonmatchings/gameover", name_entry_set2);

void mdl_pos_set();
void mdl_pos_set(void *arg0, void *arg1) {
    M2C_FIELD(arg0, f32 *, 0x30) = (f32) M2C_FIELD(arg1, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 0x34) = (f32) M2C_FIELD(arg1, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x38) = (f32) M2C_FIELD(arg1, f32 *, 8);
    M2C_FIELD(arg0, f32 *, 0x54) = (f32) ((M2C_FIELD(arg1, f32 *, 0xC) - M2C_FIELD(arg1, f32 *, 0)) / (f32) M2C_FIELD(arg0, s16 *, 0x1C));
    M2C_FIELD(arg0, f32 *, 0x58) = (f32) ((M2C_FIELD(arg1, f32 *, 0x10) - M2C_FIELD(arg1, f32 *, 4)) / (f32) M2C_FIELD(arg0, s16 *, 0x1C));
    M2C_FIELD(arg0, f32 *, 0x5C) = (f32) ((M2C_FIELD(arg1, f32 *, 0x14) - M2C_FIELD(arg1, f32 *, 8)) / (f32) M2C_FIELD(arg0, s16 *, 0x1C));
}

void mdl_rot_set();
void mdl_rot_set(void *arg0, void *arg1) {
    M2C_FIELD(arg0, s32 *, 0x7C) = 0;
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) M2C_FIELD(arg1, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) M2C_FIELD(arg1, f32 *, 8);
    M2C_FIELD(arg0, f32 *, 0x74) = (f32) ((M2C_FIELD(arg1, f32 *, 0x10) - M2C_FIELD(arg1, f32 *, 4)) / (f32) M2C_FIELD(arg0, s16 *, 0x1C));
    M2C_FIELD(arg0, f32 *, 0x78) = (f32) ((M2C_FIELD(arg1, f32 *, 0x14) - M2C_FIELD(arg1, f32 *, 8)) / (f32) M2C_FIELD(arg0, s16 *, 0x1C));
}

void rate_add();
void rate_add(void *arg0) {
    M2C_FIELD(arg0, f32 *, 0x30) = (f32) (M2C_FIELD(arg0, f32 *, 0x30) + M2C_FIELD(arg0, f32 *, 0x54));
    M2C_FIELD(arg0, f32 *, 0x34) = (f32) (M2C_FIELD(arg0, f32 *, 0x34) + M2C_FIELD(arg0, f32 *, 0x58));
    M2C_FIELD(arg0, f32 *, 0x38) = (f32) (M2C_FIELD(arg0, f32 *, 0x38) + M2C_FIELD(arg0, f32 *, 0x5C));
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + M2C_FIELD(arg0, f32 *, 0x74));
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + M2C_FIELD(arg0, f32 *, 0x78));
}

INCLUDE_ASM("asm/nonmatchings/gameover", name_entry_move);

INCLUDE_ASM("asm/nonmatchings/gameover", entry_mv00);

INCLUDE_ASM("asm/nonmatchings/gameover", entry_mv02);

INCLUDE_ASM("asm/nonmatchings/gameover", entry_mv03);
