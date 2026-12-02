#include "common.h"
#include "plw.h"
#include "m2c.h"
static void win_message(PLW *wk);

s8 Pl_color_set(s8, M2C_UNK);
s8 player_face_type_check(s8, s8);
void CpuHereCheck(PLW *wk);
void CpuHereCheck(PLW *wk) {
    extern s8 stage_type;
    s8 *b;
    s32 var_a1;
    s8 flags;
    s8 temp_s1;
    s8 temp_v0;

    Sys->unk_03B[0xE3] = 0;
    if (M2C_FIELD(Sys, s8 *, 0x17F) != 0) {
        return;
    }
    if (wk->unk_518[2] != 0) {
        return;
    }
    flags = wk->unk_54B[0];
    b = (s8 *)wk->opp;
    if (flags & 1) {
        if (flags & 0x40) {
            return;
        }
        stage_type = M2C_FIELD(Sys, s8 *, 0x180);
    } else if (Sys->unk_000[2] == 2 && Sys->unk_03B[0xB] == 0 && Sys->unk_03B[0xD6] != -1 && Sys->unk_03B[0xC8] != 3 && Sys->unk_13F[9] == 0 && wk->unk_518[0x17] == 4 && wk->is_cpu == 0 && !(flags & 0x40) && wk->unk_518[0x2D] == 0 && wk->unk_518[0x2B] < 6 && Sys->unk_13F[wk->slot + 0x3B] < 3) {
        temp_v0 = wk->unk_518[0x2C];
        if (temp_v0 == 0) {
            M2C_FIELD(Sys, s8 *, 0x17E) = Rnd() & 3;
        } else {
            M2C_FIELD(Sys, s8 *, 0x17E) = (temp_v0 - 1) & 3;
        }
        M2C_FIELD(Sys, s8 *, 0x180) = stage_type;
    } else {
        return;
    }
    {
        SYS *sys = Sys;
        temp_s1 = !(M2C_FIELD(sys, s8 *, 0x17E) & 1) ? 0xA : 0x16;
        sys->unk_03B[0xE3] = 1;
    }
    b[0x52C] = (s8) (Rnd() % 6U);
    b[0x53D] = player_face_type_check(b[0x548], b[0x52C]);
    b[0x52D] = 1;
    b[0x524] = 0;
    b[0x51C] = temp_s1;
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
        p[0x528] = 0;
        var_a1 += 1;
        p[0x520] = 0;
    } while (var_a1 < 4);
}

void BossBattleCheck(PLW *wk);
void BossBattleCheck(PLW *wk) {
    PLW *p;
    s32 n;
    s32 t1;
    s32 a0;
    s8 who;
    s8 flags;
    s8 t2;
    s8 sel;
    u32 sum;

    Sys->unk_13F[9] = 0;
    if (Sys->unk_000[2] != 2) return;
    if (M2C_FIELD(Sys, s8 *, 0x17F) != 0) return;
    if (Sys->unk_03B[0xB] != 0) return;
    who = Sys->unk_03B[0xD6];
    if (who == -1) return;
    if (Sys->unk_03B[0xD5] != 0) return;
    if (Sys->unk_03B[0xE3] != 0) return;
    p = &player_work[who];
    if (p->unk_518[2] != 0) return;
    if (Sys->unk_03B[0xC5] != 4) return;
    if (p->is_cpu != 0) return;
    flags = p->unk_54B[0];
    if ((flags & 2) != 0) return;
    t1 = flags & 1;
    n = 0;
    if (t1 != 0 && (flags & 0x20)) {
        n += 1;
    }
    sum = M2C_FIELD(p, s32 *, 0x530) + M2C_FIELD(p, s32 *, 0x4E4);
    if (sum >= 0x16E360U) {
        n += 1;
    }
    sel = p->slot;
    t2 = Sys->unk_13F[sel + 0xD];
    if (t2 > 0) {
        n += 1;
    }
    if (n >= 2) {
        Sys->unk_13F[9] = 2;
    } else {
        n = 0;
        if (t1 != 0) {
            n += 1;
        }
        if (sum >= 0xF4240U) {
            n += 1;
        }
        if ((t2 + Sys->unk_13F[sel + 0xB] >= 4) || (M2C_FIELD(&Sys->unk_000[sel], s8 *, 0x17C) >= 2)) {
            n += 1;
        }
        if (n < 2) return;
        Sys->unk_13F[9] = 1;
    }
    p->unk_54B[0] |= 2;
    if (M2C_FIELD(Sys, s8 *, 0x17E) < 2) {
        a0 = (Sys->unk_13F[9] == 1) ? 0xD : 0x2D;
    } else {
        a0 = (Sys->unk_13F[9] == 1) ? 0x19 : 0x2E;
    }
    switch (a0) {
    case 0xD:
        Sys->unk_03B[0xE4] = 0;
        break;
    case 0x19:
        Sys->unk_03B[0xE4] = 1;
        break;
    case 0x2D:
        Sys->unk_03B[0xE4] = 2;
        break;
    case 0x2E:
        Sys->unk_03B[0xE4] = 3;
        break;
    }
}

extern s8 stage_type;
M2C_UNK nando_init();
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

M2C_UNK GameTransSet(M2C_UNK *);
M2C_UNK Work_move(M2C_UNK);
extern u8 *RAM_FREE_WORK_START;
extern u8 draw_dm00[];
M2C_UNK Dm06_set();
M2C_UNK load_win_message();
M2C_UNK sdContVoiceLoadN();
M2C_UNK set_mess_adrs(s8 arg0, u16 arg1);
extern s8 mes_end;
extern s16 mes_kind;
extern s8 mes_r_no;
void win_demo00(void);
void win_demo00(void) {
    PLW *var_v0_2;
    s32 temp_a1;
    u8 *pb;
    s8 sa;
    u8 *pb2;
    u8 *pb3;
    s32 c;
    s32 v;
    s8 cc;
    s8 temp_a2;

    if (LoadBusyCheck() == 0) {
        Palette_Init();
        Texture_Init();
        Work_init_all();
        camera_init(0);
        bg_set(0);
        light_set(0);
        fog_init(0);
        if (Sys->unk_03B[0x1E] != 0) {
            memcpy(RAM_FREE_WORK_START + 0x300000, RAM_FREE_WORK_START, 0x18B000);
            load_set(8);
            load_set(7);
            if (M2C_FIELD(Sys, s8 *, 0x17F) != 0) {
                goto block_5;
            }
            if (Sys->unk_03B[3] == 0) {
block_5:
                load_set(0x16);
                sdContVoiceLoadN();
            } else if (Sys->unk_03B[0xC8] != 0) {
                if (Sys->unk_033[3] != 0) {
                    goto block_9;
                }
            } else {
block_9:
                load_set(0x16);
                sdContVoiceLoadN();
            }
            if ((Sys->unk_03B[0xC8] != 0) && (Sys->unk_033[3] == 0)) {
                load_req(6);
                load_req(0);
                load_req_player_face(1 << (1 - Sys->unk_03B[0xD6]));
            } else if (Sys->unk_126[3] != 0) {
                load_req(6);
            }
        } else {
            load(8);
            load_set(7);
            if (M2C_FIELD(Sys, s8 *, 0x17F) != 0) {
                goto block_19;
            }
            if (Sys->unk_03B[3] == 0) {
block_19:
                load(0x16);
                sdContVoiceLoadN();
            } else if (Sys->unk_03B[0xC8] != 0) {
                if (Sys->unk_033[3] != 0) {
                    goto block_23;
                }
            } else {
block_23:
                load(0x16);
                sdContVoiceLoadN();
            }
            load_win_message();
        }
        Sys->unk_000[4] += 1;
        M2C_FIELD(Sys, s16 *, 0xE) = 0;
        M2C_FIELD(Sys, s16 *, 0x10) = 0;
        Sys->unk_000[0x2E] = 1;
        if (Sys->unk_03B[0xC8] == 0 || Sys->unk_033[3] != 0) {
            Sys->unk_03B[0xD7] = 1;
        }
        screen_fade_set(0, 0x20, 5);
        Dm06_set();
        c = Sys->unk_03B[0xC8];
        cc = (s8)c;
        if (c == 0 || cc == 3 || Sys->unk_03B[0xB] != 0) {
            v = (s8)((Rnd() % 3U) + 0x12);
        } else {
            if (cc == 1) {
                var_v0_2 = player_work;
            } else {
                var_v0_2 = &player_work[1];
            }
            if (var_v0_2->unk_518[0x17] == 4) {
                v = 0x15;
            } else {
                v = (s8)((Rnd() % 3U) + 0x12);
            }
        }
        CpSnd_stream_play(v & 0xFF);
        mes_end = 0;
        mes_r_no = 0;
        temp_a1 = (u32)(Rnd() & 7) % 8U;
        temp_a2 = Sys->unk_03B[0xD6];
        pb = (u8 *)&player_work[temp_a2];
        pb2 = (u8 *)((s8)pb[0x52E] + (s32)pb);
        pb3 = (u8 *)((s8)pb2[0x524] + (s32)pb);
        sa = (s8)pb3[0x51C];
        mes_kind = 2;
        set_mess_adrs(sa, temp_a1);
        if (Sys->unk_03B[0xB] == 5) {
            com_load_set(0);
        }
        nfInit(0);
        Work_move(5);
        GameTransSet((s32 *) draw_dm00);
    }
}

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

void win_demo02(PLW *wk);
void win_demo02(PLW *wk) {
    s32 temp_v0;
    s16 t;

    if (Sys->unk_03B[0xB] == 5) {
        temp_v0 = match_IO_read();
        switch (temp_v0) {
        case 1:
            match_IO_get();
            break;
        case 0:
            win_message(0);
            GameTransSet((s32 *) draw_dm00);
            return;
        case -1:
            ret_lobby_init(0);
            return;
        }
    }
    if (Sys->unk_032 == 0) {
        if ((Sys->unk_03B[0xC8] == 0) || (Sys->unk_033[3] != 0)) {
            Sys->unk_000[0x2E] = 1;
            Sys->unk_03B[0xD7] = 1;
        } else {
            Sys->unk_000[0x2E] = 0;
        }
        if ((mes_end != 0) && (Clear_demo_cut() != 0)) {
            M2C_FIELD(Sys, s16 *, 0x10) = 0;
        }
        t = M2C_FIELD(Sys, s16 *, 0x10) - 1;
        M2C_FIELD(Sys, s16 *, 0x10) = t;
        if (t < 0) {
            if (Sys->unk_03B[0xC8] != 0) {
                Sys->unk_000[4] += 1;
            } else {
                if (M2C_FIELD(Sys, s8 *, 0x17F) != 0) {
                    Sys->unk_000[2] = 5;
                    Sys->unk_000[3] = 1;
                    Sys->unk_000[4] = 0;
                } else {
                    if (Sys->unk_03B[3] != 0) {
                        Sys->unk_000[2] = 3;
                    } else {
                        Sys->unk_000[2] = 5;
                    }
                    Sys->unk_000[4] = 0;
                    Sys->unk_000[3] = 0;
                }
                Sys->unk_13F[6] = 0;
            }
        }
        win_message((PLW *)1);
        Work_move(5);
        GameTransSet((s32 *) draw_dm00);
    }
}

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

extern u32 *mes_adrs;
extern s16 mes_cnt;
M2C_UNK set_mess_adrs(s8 arg0, u16 arg1) {
    u16 idx = arg1;

    mes_adrs = (u32 *)(RAM_FREE_WORK_START + ((s32 *)(RAM_FREE_WORK_START + ((s32 *)(RAM_FREE_WORK_START + *(s32 *)(RAM_FREE_WORK_START + 0x300000) + 0x300000))[arg0] + 0x300000))[idx] + 0x300000);
    mes_cnt = ((s8 *)(RAM_FREE_WORK_START + ((s32 *)(RAM_FREE_WORK_START + *(s32 *)(RAM_FREE_WORK_START + 0x300004) + 0x300000))[arg0] + 0x300000))[idx];
}

extern u8 *RAM_FREE_WORK_START;
extern u32 *mes_adrs;
u8 *get_mess_adrs(s8 arg0);
u8 *get_mess_adrs(s8 arg0) {
    return RAM_FREE_WORK_START + mes_adrs[arg0] + 0x300000;
}

extern s16 mes_cnt;
extern u8 mes_color_tbl[];
extern s8 mes_disp_buff0[];
extern s8 mes_disp_buff1[];
extern s16 mes_idx[2];
extern s16 mes_len[2];
extern s16 mes_timer;
extern u8 pl_sex_tbl[];
extern s8 *r_ptr0;
extern s8 *r_ptr1;
extern s8 *w_ptr0;
extern s8 *w_ptr1;
void nfSetColor(s32);
void nfDisp(char *, f32, f32, f32);
static void win_message(PLW *wk) {
#pragma divbyzerocheck on
    char buf[80];
    f32 y;
    f32 z;
    PLW *p;
    s8 *s;
    s32 i;
    s32 sex;
    s8 c;
    s8 n;

    p = &player_work[Sys->unk_03B[0xD6]];
    sex = pl_sex_tbl[p->unk_518[p->unk_518[p->unk_518[0x16] + 0xC] + 4]];
    if (M2C_FIELD(Sys, s16 *, 0xE) < 0x78) return;
    switch (mes_r_no) {
    case 0:
        memset(mes_disp_buff0, 0, 0x50);
        memset(mes_disp_buff1, 0, 0x50);
        if (wk == 0) break;
        mes_r_no += 1;
        w_ptr0 = mes_disp_buff0;
        w_ptr1 = mes_disp_buff1;
        mes_idx[1] = 0;
        mes_timer = 0;
        mes_idx[0] = 0;
        switch (mes_kind) {
        case 0:
            s = (s8 *)get_mess_adrs(0);
            mes_len[0] = strlen(s);
            r_ptr0 = s;
            s = (s8 *)get_mess_adrs(1);
            mes_len[1] = strlen(s);
            r_ptr1 = s;
            break;
        case 1:
        case 2:
            s = (s8 *)get_mess_adrs(0);
            mes_len[0] = strlen(s);
            r_ptr0 = s;
            if (mes_cnt == 2) {
                s = (s8 *)get_mess_adrs(1);
                mes_len[1] = strlen(s);
                r_ptr1 = s;
            } else {
                mes_len[1] = 0;
            }
            break;
        }
    case 1:
        if (wk != 0) {
            if (Clear_demo_cut() != 0) {
                mes_r_no = 4;
                break;
            }
            mes_timer -= 1;
        }
        if (mes_timer > 0) break;
        mes_timer = 2;
        if (mes_len[0] == mes_idx[0]) {
            mes_r_no += 1;
            break;
        }
        *w_ptr0 = *r_ptr0;
        r_ptr0++;
        w_ptr0++;
        mes_idx[0]++;
        break;
    case 2:
        if (wk != 0) {
            if (Clear_demo_cut() != 0) {
                mes_r_no = 4;
                break;
            }
            mes_timer -= 1;
        }
        if (mes_timer > 0) break;
        mes_timer = 2;
        if (mes_len[1] == mes_idx[1]) {
            mes_r_no += 1;
            break;
        }
        *w_ptr1 = *r_ptr1;
        r_ptr1++;
        w_ptr1++;
        mes_idx[1]++;
        break;
    case 3:
        mes_end = 1;
        break;
    case 4:
        for (i = mes_idx[0]; i < mes_len[0]; i++) {
            *w_ptr0 = *r_ptr0;
            r_ptr0++;
            w_ptr0++;
            mes_idx[0]++;
        }
        for (i = mes_idx[1]; i < mes_len[1]; i++) {
            *w_ptr1 = *r_ptr1;
            r_ptr1++;
            w_ptr1++;
            mes_idx[1]++;
        }
        mes_end = 1;
        break;
    }
    switch (mes_kind) {
    case 0:
        strcpy(buf, mes_disp_buff0);
        n = p->unk_518[0x16];
        if (p->unk_518[p->unk_518[n + 0xC] + 4] == 0x27) {
            c = p->unk_518[p->unk_518[(n + 1) % p->unk_518[0x15] + 0xC] + 4];
            if (c == 8 || c == 0x27) {
                nfSetColor(0xB);
            } else {
                nfSetColor(sex * 2 + 6);
            }
        } else {
            nfSetColor(sex * 2 + 6);
        }
        nfDisp(buf, 108.0f, 300.0f, 13.0f);
        sex = pl_sex_tbl[p->unk_518[p->unk_518[(p->unk_518[0x16] + 1) % p->unk_518[0x15] + 0xC] + 4]];
        strcpy(buf, mes_disp_buff1);
        n = p->unk_518[0x16];
        if (p->unk_518[p->unk_518[(n + 1) % p->unk_518[0x15] + 0xC] + 4] == 0x27) {
            nfSetColor(mes_color_tbl[p->unk_518[p->unk_518[n + 0xC] + 4]]);
        } else {
            nfSetColor(sex * 2 + 7);
        }
        nfDisp(buf, 154.0f, 380.0f, 13.0f);
        break;
    case 1:
        strcpy(buf, mes_disp_buff0);
        nfSetColor(sex * 2 + 7);
        if (mes_cnt == 2) {
            nfDisp(buf, 122.0f, 352.0f, 13.0f);
            strcpy(buf, mes_disp_buff1);
            if (p->unk_518[p->unk_518[p->unk_518[0x16] + 0xC] + 4] == 0x27) {
                nfSetColor(0xA);
            }
            nfDisp(buf, 122.0f, 386.0f, 13.0f);
        } else {
            nfDisp(buf, 122.0f, 372.0f, 13.0f);
        }
        break;
    case 2:
        strcpy(buf, mes_disp_buff0);
        nfSetColor(sex * 2 + 6);
        if (mes_cnt == 2) {
            { f32 y1 = 354.0f; f32 z1 = 13.0f; nfDisp(buf, 122.0f, y1, z1); }
            strcpy(buf, mes_disp_buff1);
            if (p->unk_518[p->unk_518[p->unk_518[0x16] + 0xC] + 4] == 0x27) {
                nfSetColor(0xA);
            }
            { f32 y2 = 388.0f; f32 z2 = 13.0f; nfDisp(buf, 122.0f, y2, z2); }
        } else {
            y = 372.0f; z = 13.0f; nfDisp(buf, 122.0f, y, z);
        }
        break;
    }
}
#pragma divbyzerocheck off

extern s16 Psw[];
extern char anon_665[];
extern char anon_666[];
extern char anon_667[];
extern char anon_668[];
extern char anon_669[];
extern char anon_670[];
extern char anon_671[];
extern char anon_672[];
extern char anon_673[];
extern char anon_674[];
extern char anon_675[];
extern char buff_1p[];
extern char buff_2p[];
s32 GTrPrint(s32, s32, s32, const char *, ...);

s32 VersusResult(void) {
    extern f32 cursor_h;
    extern s8 sel_mode;
    void dc15_model_set();
    u16 sw;
    s8 save;
    s32 total;
    s32 rate;
    s32 w1;

    sw = Psw[0x12] | (Psw[0xC] | (Psw[2] | Psw[8]));
    switch (Sys->unk_000[4]) {
    case 0:
        Palette_Init();
        Texture_Init();
        Work_init_all();
        camera_init(0);
        bg_set(0);
        fog_init(0);
        light_set(0);
        load(0x33);
        load(7);
        Sys->unk_000[4] += 1;
        cursor_h = -5.0f;
        sel_mode = 0;
        screen_fade_set(0, 0, 5);
        sel_item00_set();
        dc15_model_set();
        CpSnd_stream_play(0x1D);
        break;
    case 1:
        if (screen_fade_ck() == 0) {
            Sys->unk_000[4] += 1;
        }
        break;
    case 2:
        if (joy_ok_ck_each(0) != 0 || joy_ok_ck_each(1) != 0) {
            Sys->unk_000[4] += 1;
            screen_fade_set(-1, 0x1E, 1);
            CpSnd_cm_sd_Req(0x92, 8);
            if (sel_mode != 1) {
                sdStreamFadeOutN(0x1E);
            }
        } else if (joy_cancel_ck_each(0) != 0 || joy_cancel_ck_each(1) != 0) {
            if (sel_mode != 2) {
                CpSnd_cm_sd_Req(0x93, 8);
            }
            sel_mode = 2;
        } else if (sw & 1) {
            sel_mode -= 1;
            if (sel_mode < 0) {
                sel_mode = 2;
            }
            CpSnd_cm_sd_Req(0x90, 8);
        } else if (sw & 2) {
            sel_mode += 1;
            if (sel_mode > 2) {
                sel_mode = 0;
            }
            CpSnd_cm_sd_Req(0x90, 8);
        }
        break;
    case 3:
        if (screen_fade_ck() == 0) {
            Sys->unk_000[4] += 1;
        }
        break;
    case 4:
        switch (sel_mode) {
        case 0:
            ToSelect();
            break;
        case 1:
            save = Sys->unk_000[0x2D];
            Sys->unk_000[0x2D] = 3;
            if (replay_save_move() != 0) {
                Sys->unk_000[4] = 5;
                Sys->unk_000[0x2D] = save;
                break;
            }
            Sys->unk_000[0x2D] = save;
            return;
        case 2:
            sdStreamStopN();
            CS_SoftReset(1);
            return;
        }
        break;
    case 5:
        Palette_Init();
        Texture_Init();
        Work_init_all();
        camera_init(0);
        load(0x33);
        load(7);
        Sys->unk_000[4] = 1;
        screen_fade_set(-1, 0x1E, 0);
        sel_item00_set();
        dc15_model_set();
        break;
    }
    GTrPrint(0x7E, 0xC0, 0x10, anon_665);
    GTrPrint(0x17C, 0xC0, 0x10, anon_665);
    total = M2C_FIELD(Sys, s8 *, 0x163);
    sprintf(buff_1p, anon_666, player_work[0].unk_4D2[9], total);
    sprintf(buff_2p, anon_666, player_work[1].unk_4D2[9], total);
    GTrPrint(0x7E, 0xD8, 0x10, anon_667, buff_1p);
    GTrPrint(0x17C, 0xD8, 0x10, anon_667, buff_2p);
    GTrPrint(0x66, 0x100, 0x10, anon_668);
    GTrPrint(0x164, 0x100, 0x10, anon_668);
    GTrPrint(0x9E, 0x100, 0x10, anon_669);
    GTrPrint(0x19C, 0x100, 0x10, anon_669);
    if (player_work[0].unk_4D2[9] != 0) {
        rate = (s32)(100.0f * ((f32)player_work[0].unk_4D2[9] / (f32)total));
        sprintf(buff_1p, anon_670, rate);
    } else {
        rate = 0;
        sprintf(buff_1p, anon_670, 0);
    }
    w1 = player_work[1].unk_4D2[9];
    if (w1 != 0) {
        if (M2C_FIELD(Sys, s8 *, 0x163) == player_work[0].unk_4D2[9] + (s8)w1) {
            sprintf(buff_2p, anon_670, 100 - rate);
        } else {
            sprintf(buff_2p, anon_670, (s32)(100.0f * ((f32)w1 / (f32)total)));
        }
    } else {
        sprintf(buff_2p, anon_670, 0);
    }
    GTrPrint(0xE6, 0x100, 0x10, anon_671, buff_1p);
    GTrPrint(0x1E4, 0x100, 0x10, anon_671, buff_2p);
    GTrPrint(0x10A, 0x147, 0x10, anon_672);
    GTrPrint(0xF0, 0x167, 0x10, anon_673);
    GTrPrint(0x158, 0x167, 0x10, anon_674);
    GTrPrint(0x124, 0x187, 0x10, anon_675);
    Work_move(5);
    GameTransSet((s32 *)draw_dm00);
}


static void dc15_model_set2(PLW *wk);
extern char anon_757[];
extern char anon_758[];
extern char anon_759[];
extern char anon_760[];
extern char anon_761[];
extern char anon_762[];extern u8 player_name_init_tbl[];
s32 ReplayResult(void);
s32 ReplayResult(void) {
    extern f32 cursor_h;
    extern s8 sel_mode;
    void dc15_model_set2();
    extern union { s8 a[0x1F4]; struct { s8 pA_u8[0xA]; u8 fA_u8; u8 fB_u8; }; struct { s8 p15_s8[0x15]; s8 f15_s8; }; struct { s8 p1F2_s8[0x1F2]; s8 f1F2_s8; s8 f1F3_s8; }; } ReplayWork;
    u16 flags;
    u16 sw;
    s32 p1;
    s32 p2;
    s32 i;
    u8 *rp;
    s32 y;
    u8 *rp2;
    s32 y2;
    s32 j;

    flags = Sys->unk_000[0x2D];
    sw = 0;
    p1 = flags & 1;
    if (p1) {
        sw |= (u16)(Psw[2] | Psw[8]);
    }
    p2 = flags & 2;
    if (p2) {
        sw |= (u16)(Psw[0xC] | Psw[0x12]);
    }
    switch (Sys->unk_000[4]) {
    case 0:
        Palette_Init();
        Texture_Init();
        Work_init_all();
        camera_init(0);
        bg_set(0);
        fog_init(0);
        light_set(0);
        load(0x33);
        load(7);
        Sys->unk_000[4] += 1;
        cursor_h = -3.8f;
        sel_mode = 0;
        screen_fade_set(0, 0, 5);
        sel_item00_set();
        dc15_model_set2();
        CpSnd_stream_play(0x1D);
        break;
    case 1:
        if (screen_fade_ck() == 0) {
            Sys->unk_000[4] += 1;
        }
        break;
    case 2:
        if ((p1 && joy_ok_ck_each(0) != 0) || (p2 && joy_ok_ck_each(1) != 0)) {
            Sys->unk_000[4] += 1;
            screen_fade_set(-1, 0x1E, 1);
            CpSnd_cm_sd_Req(0x92, 8);
            if (sel_mode != 1 && sel_mode != 2) {
                sdStreamFadeOutN(0x1E);
            }
        } else if ((p1 && joy_cancel_ck_each(0) != 0) || (p2 && joy_cancel_ck_each(1) != 0)) {
            if (sel_mode != 3) {
                CpSnd_cm_sd_Req(0x93, 8);
            }
            sel_mode = 3;
        } else if (sw & 1) {
            sel_mode -= 1;
            if (sel_mode < 0) {
                sel_mode = 3;
            }
            CpSnd_cm_sd_Req(0x90, 8);
        } else if (sw & 2) {
            sel_mode += 1;
            if (sel_mode > 3) {
                sel_mode = 0;
            }
            CpSnd_cm_sd_Req(0x90, 8);
        }
        break;
    case 3:
        if (screen_fade_ck() == 0) {
            Sys->unk_000[4] += 1;
        }
        break;
    case 4:
        switch (sel_mode) {
        case 0:
            sdStreamStopN();
            ToSelect();
            break;
        case 1:
            if (replay_copy_move() != 0) {
                Sys->unk_000[4] = 5;
                break;
            }
            return;
        case 2:
            ToFileSelect2();
            break;
        case 3:
            sdStreamStopN();
            CS_SoftReset(1);
            return;
        }
        break;
    case 5:
        Palette_Init();
        Texture_Init();
        Work_init_all();
        camera_init(0);
        load(0x33);
        load(7);
        Sys->unk_000[4] = 1;
        screen_fade_set(-1, 0x1E, 0);
        sel_item00_set();
        dc15_model_set2();
        break;
    }
    if (ReplayWork.f15_s8 & 1) {
        GTrPrint(0x76, 0xB8, 0x10, anon_757);
    } else {
        GTrPrint(0x76, 0xB8, 0x10, anon_758);
    }
    rp = (u8 *)&ReplayWork;
    y = 0xD0;
    for (i = 0; i < ReplayWork.fA_u8; i++) {
        no2code(&player_name_init_tbl[rp[0xC] * 8], buff_1p);
        GTrPrint(0x76, (s16)y, 0x10, anon_667, buff_1p);
        rp++;
        y += 0x10;
    }
    sprintf(buff_1p, anon_759, ReplayWork.f1F2_s8 - 8);
    GTrPrint(0x76, 0x108, 0x10, anon_667, buff_1p);
    if (ReplayWork.f15_s8 & 2) {
        GTrPrint(0x174, 0xB8, 0x10, anon_757);
    } else {
        GTrPrint(0x174, 0xB8, 0x10, anon_758);
    }
    rp2 = (u8 *)&ReplayWork;
    y2 = 0xD0;
    for (j = 0; j < ReplayWork.fB_u8; j++) {
        no2code(&player_name_init_tbl[rp2[0xF] * 8], buff_2p);
        GTrPrint(0x174, (s16)y2, 0x10, anon_667, buff_2p);
        rp2++;
        y2 += 0x10;
    }
    sprintf(buff_2p, anon_759, ReplayWork.f1F3_s8 - 8);
    GTrPrint(0x174, 0x108, 0x10, anon_667, buff_2p);
    GTrPrint(0x110, 0x147, 0x10, anon_760);
    GTrPrint(0xE0, 0x15F, 0x10, anon_673);
    GTrPrint(0x148, 0x15F, 0x10, anon_761);
    GTrPrint(0xF0, 0x177, 0x10, anon_762);
    GTrPrint(0x124, 0x18F, 0x10, anon_675);
    Work_move(5);
    GameTransSet((s32 *)draw_dm00);
}

static void dc15_mv(PLW *wk);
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

typedef struct { f32 r, g, b, a; } DcColor;
extern u8 model_work[];
extern DcColor color_tbl__842[];
extern f32 cursor_h;
extern s8 sel_mode;
static void dc15_mv(PLW *wk) {
    f32 f;

    switch (wk->unk_023) {
    case 0:
        if (wk->routine_0 == 0) {
            wk->routine_0 = wk->routine_0 + 1;
            wk->disp_on = 1;
            wk->model_id = wk->unk_020;
            wk->model = model_work + 0x40;
            if (wk->unk_020 == 1) {
                wk->disp_flags |= 0x421;
                wk->pos3d_z = -100.0f;
                wk->alpha = 0.7f;
                wk->color_r = 0.149f;
                wk->color_g = 0.066f;
                wk->color_b = 0.0f;
            }
        }
        break;
    case 1:
        if (wk->routine_0 == 0) {
            wk->routine_0 = wk->routine_0 + 1;
            wk->disp_on = 1;
            wk->disp_flags |= 0x421;
            wk->unk_022 = sel_mode;
            wk->pos3d_z = -50.0f;
            wk->model_id = 3;
            wk->model = model_work + 0x40;
        }
        if (wk->routine_0 == 1) {
            wk->routine_0 = 2;
            wk->timer = 30;
            wk->alpha = 1.0f;
            wk->color_r = 0.95f;
            wk->color_g = 0.1f;
            wk->color_b = 0.0f;
            f = wk->color_r;
            wk->unk_054 = f / (f32)wk->timer;
            f = wk->color_g;
            wk->unk_058 = f / (f32)wk->timer;
            f = wk->alpha;
            wk->unk_05C = f / (f32)wk->timer;
        } else if (wk->routine_0 == 2) {
            wk->alpha -= wk->unk_05C;
            if (--wk->timer <= 0) {
                wk->timer = 30;
                wk->unk_054 = -wk->unk_054;
                wk->unk_058 = -wk->unk_058;
                wk->unk_05C = -wk->unk_05C;
            }
        }
        if (sel_mode != wk->unk_022) {
            wk->unk_022 = sel_mode;
            wk->routine_0 = 1;
        }
        wk->pos3d_y = cursor_h * (f32)sel_mode;
        break;
    case 2:
        if (wk->routine_0 == 0) {
            wk->routine_0 = wk->routine_0 + 1;
            wk->disp_on = 1;
            wk->disp_flags |= 0x401;
            if (wk->unk_022 == -1) {
                wk->model_id = 7;
                wk->model = model_work + 0x40;
                *(DcColor *)&wk->alpha = color_tbl__842[2];
            } else {
                wk->model_id = wk->unk_022 + 4;
                wk->model = model_work + 0x40;
                *(DcColor *)&wk->alpha = color_tbl__842[wk->unk_022];
            }
            wk->pos3d_x = wk->unk_020 * 40;
        }
        break;
    }
}
