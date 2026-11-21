#include "common.h"
#include "plw.h"
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/win", CpuHereCheck);

INCLUDE_ASM("asm/nonmatchings/win", BossBattleCheck);

extern s8 stage_type;
s8 Pl_color_set(s8, M2C_UNK);
M2C_UNK nando_init();
s8 player_face_type_check(s8, s8);
extern s8 pl_type_tbl__215[4];
void BossBattleSet(PLW *wk);
void BossBattleSet(PLW *wk) {
    s8 *b;
    s32 var_a1;
    s8 var_v0;

    b = (s8 *) wk->opp;
    if (Sys->unk_03B[0xE4] < 2) {
        var_v0 = 8;
    } else {
        var_v0 = 9;
    }
    stage_type = var_v0;
    b[0x52C] = (s8) (Rnd() % 6U);
    b[0x53D] = player_face_type_check(b[0x548], b[0x52C]);
    b[0x52D] = 1;
    b[0x524] = 0;
    b[0x51C] = pl_type_tbl__215[Sys->unk_03B[0xE4] & 3];
    if (Sys->unk_03B[0x13] == 1) {
        b[0x528] = 1;
    } else {
        b[0x528] = 3;
    }
    b[0x520] = Pl_color_set(b[0x548], 0);
    var_a1 = 1;
    do {
        s8 *p = b + var_a1;
        p[0x524] = -1;
        p[0x51C] = -1;
        p[0x528] = -1;
        var_a1 += 1;
        p[0x520] = -1;
    } while (var_a1 < 4);
    if (Sys->unk_03B[0xCF] == 0) {
        Sys->unk_03B[0x19] = 7;
        nando_init();
    }
}

extern void (*win_demo_jmp__241[])();
void WinDemo();
void WinDemo(PLW *wk) {
    win_demo_jmp__241[Sys->unk_000[4]]();
}

INCLUDE_ASM("asm/nonmatchings/win", win_demo00);

M2C_UNK GameTransSet(M2C_UNK *);
M2C_UNK Work_move(M2C_UNK);
extern u8 draw_dm00[];
s32 Clear_demo_cut();
M2C_UNK match_IO_get();
s32 match_IO_read();
void win_demo01(PLW *wk);
void win_demo01(PLW *wk) {
    PLW *var_a0;
    s32 temp_v0;
    s8 temp_a0;
    s8 temp_v1;

    temp_a0 = Sys->unk_03B[0xB];
    if (temp_a0 == 5) {
        temp_v0 = match_IO_read();
        switch (temp_v0) {
        case 1:
            match_IO_get();
            break;
        case 0:
            GameTransSet((s32 *) draw_dm00);
            return;
        case -1:
            ret_lobby_init(0);
            return;
        }
    }
    if (Sys->unk_032 == 0) {
            M2C_FIELD(Sys, s16 *, 0xE) = (s16) (M2C_FIELD(Sys, s16 *, 0xE) + 1);
            if (Sys->unk_03B[0xE3] != 0) {
                Sys->unk_000[0x2E] = 1;
            }
            if ((Sys->unk_03B[0xC8] == 0) || (Sys->unk_033[3] != 0)) {
                Sys->unk_000[0x2E] = 1;
                Sys->unk_03B[0xD7] = 1;
            } else {
                Sys->unk_000[0x2E] = 0;
            }
            if (screen_fade_ck() == 0) {
                if ((Sys->unk_03B[0xB] != 5) && (Clear_demo_cut() != 0)) {
                    M2C_FIELD(Sys, s16 *, 0xE) = 0x78;
                }
                if (M2C_FIELD(Sys, s16 *, 0xE) == 0x78) {
                    Sys->unk_000[4] += 1;
                    M2C_FIELD(Sys, s16 *, 0x10) = 0x384;
                    if ((M2C_FIELD(Sys, s8 *, 0x17F) == 0) && (Sys->unk_03B[0xC8] != 0) && (Sys->unk_033[3] == 0)) {
                        Sys->unk_000[0x2E] = 0;
                    }
                    if (Sys->unk_03B[0xE3] != 0) {
                        if (Sys->unk_03B[0xC8] == 1) {
                            var_a0 = player_work;
                        } else {
                            var_a0 = &player_work[1];
                        }
                        temp_v1 = var_a0->unk_54B[0];
                        if (!(temp_v1 & 1) && (var_a0->unk_518[2] == 0)) {
                            var_a0->unk_54B[0] = temp_v1 | 1;
                            Sys->unk_000[4] = 5;
                            Sys->unk_000[0x2E] = 1;
                            Sys->unk_033[0] = 0;
                            Sys->unk_032 = 0;
                        }
                    }
                }
            }
        Work_move(5);
        GameTransSet((s32 *) draw_dm00);
    }
}

INCLUDE_ASM("asm/nonmatchings/win", win_demo02);

void win_demo03(PLW *wk);
void win_demo03(PLW *wk)
{
  s32 temp_v0;
  if (Sys->unk_03B[0xB] == 5)
  {
    temp_v0 = match_IO_read();
    switch (temp_v0)
    {
      case 1:
        match_IO_get();
        break;

      case 0:
        win_message(0);
        GameTransSet((s32 *) draw_dm00);
        return;

      case -1:
        ret_lobby_init(0);
        goto done;

    }

  }
  if (Sys->unk_032 == 0)
  {
    if ((Sys->unk_03B[0xC8] == 0) || (Sys->unk_033[3] != 0))
    {
      Sys->unk_000[0x2E] = 1;
      Sys->unk_03B[0xD7] = 1;
    }
    else
    {
      Sys->unk_000[0x2E] = 0;
    }
    *((s16 *) (((s8 *) Sys) + 0xE)) = (s16) ((*((s16 *) (((s8 *) Sys) + 0xE))) + 1);
    if ((*((s16 *) (((s8 *) Sys) + 0xE))) == 0x12C)
    {
      CpSnd_stream_play(0x1C);
    }
    if ((Clear_demo_cut() != 0) || ((*((s16 *) (((s8 *) Sys) + 0xE))) == 0x15E))
    {
      Sys->unk_000[5] = 0;
      Sys->unk_000[0x2E] = 1;
      Sys->unk_000[4] += 1;
      Work_move(5);
      GameTransSet((s32 *) draw_dm00);
      if (Sys->unk_03B[0xB] == 5)
      {
        com_load_set(1);
      }
    }
    else
    {
      win_message((PLW *) 1);
      Work_move(5);
      GameTransSet((s32 *) draw_dm00);
    }
    done:
    return;

  }
}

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
        temp_v1->unk_518[0xC] = 0;
        temp_v1->unk_518[0xD] = 1;
        temp_v1->unk_518[0xE] = 2;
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

extern u8 *RAM_FREE_WORK_START;
extern u32 *mes_adrs;
u8 *get_mess_adrs(s8 arg0);
u8 *get_mess_adrs(s8 arg0) {
    return RAM_FREE_WORK_START + mes_adrs[arg0] + 0x300000;
}

INCLUDE_ASM("asm/nonmatchings/win", win_message);

INCLUDE_ASM("asm/nonmatchings/win", VersusResult);

INCLUDE_ASM("asm/nonmatchings/win", ReplayResult);

void dc15_mv();
static void dc15_model_set(PLW *wk);
static void dc15_model_set(PLW *wk) {
    extern void dc15_mv();
    s8 temp_a0;
    s8 temp_a0_2;
    s32 var_s0;
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v0_3;
    void *temp_v0_4;

    var_s0 = 0;
    do {
        temp_v0 = (void *) (Pull_work(0, 5, 0));
        if (temp_v0 == 0) {
            return;
        }
        M2C_FIELD(temp_v0, void (**)(PLW *), 0x10) = dc15_mv;
        M2C_FIELD(temp_v0, s8 *, 0x20) = var_s0;
        var_s0 += 1;
        M2C_FIELD(temp_v0, s8 *, 0x23) = 0;
    } while (var_s0 < 3);

    temp_v0_2 = (void *) (Pull_work(0, 5, 0));
    if ((temp_v0_2 != 0) && (M2C_FIELD(temp_v0_2, void (**)(PLW *), 0x10) = dc15_mv, M2C_FIELD(temp_v0_2, s8 *, 0x23) = 1, temp_v0_3 = (void *)Pull_work(0, 5, 0), (temp_v0_3 != 0))) {
        M2C_FIELD(temp_v0_3, void (**)(PLW *), 0x10) = dc15_mv;
        M2C_FIELD(temp_v0_3, s8 *, 0x23) = 2;
        M2C_FIELD(temp_v0_3, s8 *, 0x20) = 0;
        temp_a0 = Sys->unk_03B[0xD6];
        if (temp_a0 == -1) {
            M2C_FIELD(temp_v0_3, s8 *, 0x22) = -1;
        } else if (temp_a0 == 0) {
            M2C_FIELD(temp_v0_3, s8 *, 0x22) = 0;
        } else {
            M2C_FIELD(temp_v0_3, s8 *, 0x22) = 1;
        }
        temp_v0_4 = (void *)Pull_work(0, 5, 0);
        if (temp_v0_4 != 0) {
            M2C_FIELD(temp_v0_4, void (**)(PLW *), 0x10) = dc15_mv;
            M2C_FIELD(temp_v0_4, s8 *, 0x23) = 2;
            M2C_FIELD(temp_v0_4, s8 *, 0x20) = 1;
            temp_a0_2 = Sys->unk_03B[0xD6];
            if (temp_a0_2 == -1) {
                M2C_FIELD(temp_v0_4, s8 *, 0x22) = -1;
                return;
            }
            if (temp_a0_2 == 1) {
                M2C_FIELD(temp_v0_4, s8 *, 0x22) = 0;
                return;
            }
            M2C_FIELD(temp_v0_4, s8 *, 0x22) = 1;
        }
    }
}

extern struct { s8 p[0x12]; s8 unk_12; } ReplayWork;
static void dc15_model_set2(PLW *wk);
static void dc15_model_set2(PLW *wk) {
    s8 temp_a0;
    s32 var_s0;
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v0_3;
    void *temp_v0_4;
    void *temp_v0_5;

    temp_v0 = (void *) (Pull_work(0, 5, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(PLW *), 0x10) = dc15_mv;
        M2C_FIELD(temp_v0, s8 *, 0x20) = 6;
        var_s0 = 1;
        M2C_FIELD(temp_v0, s8 *, 0x23) = 0;
        do {
            temp_v0_2 = (void *) (Pull_work(0, 5, 0));
            if (temp_v0_2 == 0) {
                return;
            }
            M2C_FIELD(temp_v0_2, void (**)(PLW *), 0x10) = dc15_mv;
            M2C_FIELD(temp_v0_2, s8 *, 0x20) = var_s0;
            var_s0 += 1;
            M2C_FIELD(temp_v0_2, s8 *, 0x23) = 0;
        } while (var_s0 < 3);

        temp_v0_3 = (void *) (Pull_work(0, 5, 0));
        if ((temp_v0_3 != 0) && (M2C_FIELD(temp_v0_3, void (**)(PLW *), 0x10) = dc15_mv, M2C_FIELD(temp_v0_3, s8 *, 0x23) = 1, temp_v0_4 = (void *)Pull_work(0, 5, 0), (temp_v0_4 != 0))) {
            M2C_FIELD(temp_v0_4, void (**)(PLW *), 0x10) = dc15_mv;
            M2C_FIELD(temp_v0_4, s8 *, 0x23) = 2;
            M2C_FIELD(temp_v0_4, s8 *, 0x20) = 0;
            temp_a0 = ReplayWork.unk_12;
            if (temp_a0 == -1) {
                M2C_FIELD(temp_v0_4, s8 *, 0x22) = -1;
            } else if (temp_a0 == 0) {
                M2C_FIELD(temp_v0_4, s8 *, 0x22) = 0;
            } else {
                M2C_FIELD(temp_v0_4, s8 *, 0x22) = 1;
            }
            temp_v0_5 = (void *)Pull_work(0, 5, 0);
            if (temp_v0_5 != 0) {
                M2C_FIELD(temp_v0_5, void (**)(PLW *), 0x10) = dc15_mv;
                M2C_FIELD(temp_v0_5, s8 *, 0x23) = 2;
                M2C_FIELD(temp_v0_5, s8 *, 0x20) = 1;
                if (ReplayWork.unk_12 == -1) {
                    M2C_FIELD(temp_v0_5, s8 *, 0x22) = -1;
                    return;
                }
                if (ReplayWork.unk_12 == 1) {
                    M2C_FIELD(temp_v0_5, s8 *, 0x22) = 0;
                    return;
                }
                M2C_FIELD(temp_v0_5, s8 *, 0x22) = 1;
            }
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/win", dc15_mv);
