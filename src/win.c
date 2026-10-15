#include "common.h"
#include "plw.h"
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/win", CpuHereCheck);

INCLUDE_ASM("asm/nonmatchings/win", BossBattleCheck);

INCLUDE_ASM("asm/nonmatchings/win", BossBattleSet);

extern void (*win_demo_jmp__241[])();
void WinDemo();
void WinDemo(PLW *wk) {
    win_demo_jmp__241[Sys->unk_000[4]]();
}

INCLUDE_ASM("asm/nonmatchings/win", win_demo00);

INCLUDE_ASM("asm/nonmatchings/win", win_demo01);

INCLUDE_ASM("asm/nonmatchings/win", win_demo02);

INCLUDE_ASM("asm/nonmatchings/win", win_demo03);

extern u8 draw_dm00[];
void win_demo04();
void win_demo04(PLW *wk) {
    PLW *temp_v1;
    s16 temp_v0_2;
    s8 temp_a1;
    s8 temp_v0;

    temp_v0 = Sys->unk_000[5];
    if (temp_v0 == 0) {
        screen_fade_set(0, 0, 6);
        Sys->unk_000[5] += 1;
        M2C_FIELD(Sys, s16 *, 0x12) = 0x27;
    } else if ((s8) temp_v0 == 1) {
        temp_v0_2 = M2C_FIELD(Sys, s16 *, 0x12) - 1;
        M2C_FIELD(Sys, s16 *, 0x12) = temp_v0_2;
        if ((s16) temp_v0_2 < 0) {
            Sys->unk_000[5] += 1;
        }
    } else {
        temp_a1 = Sys->unk_03B[0xD6];
        temp_v1 = &player_work[temp_a1];
        temp_v1->unk_502[0x22] = 0;
        temp_v1->unk_502[0x23] = 1;
        temp_v1->unk_502[0x24] = 2;
        Work_init_all();
        if (Sys->unk_03B[0xB] == 5) {
            Sys->unk_000[3] = 6;
            Sys->unk_000[4] = 0;
            if (Sys->unk_152[1] != 0) {
                ToSelect();
            }
        } else {
            Sys->unk_000[3] = 0;
            Sys->unk_000[4] = 0;
        }
        Sys->unk_000[5] = 0;
        M2C_FIELD(Sys, s16 *, 0xE) = 0;
        M2C_FIELD(Sys, s16 *, 0x10) = 0;
        M2C_FIELD(Sys, s16 *, 0x12) = 0;
        Sys->unk_000[0x2E] = 1;
        sdStreamStopN();
    }
    Work_move(5);
    GameTransSet((s32 *) draw_dm00);
}

M2C_UNK CpuHereMain();
M2C_UNK GameTransSet(M2C_UNK *);
M2C_UNK Work_move(M2C_UNK);
extern u8 draw_dm00[];
void win_demo05();
void win_demo05(PLW *wk) {
    Work_move(5);
    GameTransSet((void *)draw_dm00);
    CpuHereMain();
}

s32 Dm20_set();
void win_demo06();
void win_demo06(PLW *wk) {
    if (Dm20_set() != 0) {
        Sys->unk_000[4] = 4;
    }
}

INCLUDE_ASM("asm/nonmatchings/win", set_mess_adrs);

INCLUDE_ASM("asm/nonmatchings/win", get_mess_adrs);

INCLUDE_ASM("asm/nonmatchings/win", win_message);

INCLUDE_ASM("asm/nonmatchings/win", VersusResult);

INCLUDE_ASM("asm/nonmatchings/win", ReplayResult);

INCLUDE_ASM("asm/nonmatchings/win", dc15_model_set);

INCLUDE_ASM("asm/nonmatchings/win", dc15_model_set2);

INCLUDE_ASM("asm/nonmatchings/win", dc15_mv);
