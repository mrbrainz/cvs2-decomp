#include "common.h"
#include "plw.h"
#include "m2c.h"

void draw_ambience_set(float);
static void draw_stage();
static void draw_cockpit_front();
static void draw_cockpit_back();
static void draw_playe_name(void);
extern void SerifuDraw(void);
static void draw_work_stack(void);
extern s32 flMeltTransUpdate(void *);
extern u8 pl_mt[];
void draw_game(void);
void draw_game(void) {
    draw_ambience_set(1.0f);
    draw_stage();
    draw_cockpit_back();
    draw_bilinear_set(0);
    draw_playe_name();
    SerifuDraw();
    draw_work_stack();
    draw_bilinear_set(1);
    draw_cockpit_front();
    flMeltTransUpdate(pl_mt);
    flMeltTransUpdate(pl_mt + 0x14);
}

static s32 draw_initialize(void) {
    draw_ambience_set(1.0f);
    draw_bilinear_set(1);
    return cpSetTrnslMode(4, 5);
}

M2C_UNK camera_set_on_cockpit_grid();
static M2C_UNK draw_initialize();
static void draw_work_model(s32 arg0);
M2C_UNK flClear(M2C_UNK, M2C_UNK);
void draw_here();
void draw_here(void) {
    draw_initialize();
    flClear(0, 0);
    camera_set_on_cockpit_grid();
    draw_work_model(8);
}

M2C_UNK camera_set_on_cockpit2_grid();
static M2C_UNK draw_initialize();
static void draw_work_model(s32 arg0);
void draw_dm00();
void draw_dm00(void) {
    draw_initialize();
    camera_set_on_cockpit2_grid();
    draw_work_model(5);
}

void draw_dm23();
void draw_dm23(void) {
    draw_initialize();
    camera_set_on_cockpit_grid();
    draw_work_model(5);
    camera_set_on_demo_grid(0);
    draw_work_model(3);
    camera_set_on_demo_grid(1);
    draw_work_model(4);
    camera_set_on_cockpit_grid();
    draw_work_model(6);
}

M2C_UNK camera_set_on_stage_grid(M2C_UNK);
void draw_dm20();
void draw_dm20(void) {
    draw_initialize();
    camera_set_on_stage_grid(0);
    draw_work_model(7);
    camera_set_on_cockpit_grid();
    draw_work_model(5);
    camera_set_on_cockpit_grid();
    draw_work_model(6);
}

M2C_UNK camera_set_on_demo_grid(M2C_UNK);
void draw_dm29();
void draw_dm29(void) {
    draw_initialize();
    camera_set_on_demo_grid(0);
    draw_work_model(4);
    camera_set_on_demo_grid(0);
    draw_work_model(5);
    camera_set_on_demo_grid(1);
    draw_work_model(3);
}

void draw_AdDemo();
void draw_AdDemo(void) {
    draw_initialize();
    camera_set_on_ad_demo_grid(0);
    draw_work_model(0);
    camera_set_on_ad_demo_grid(1);
    draw_work_model(1);
    camera_set_on_ad_demo_grid(2);
    draw_work_model(3);
    camera_set_on_ad_demo_grid(3);
    draw_work_model(4);
    camera_set_on_cockpit_grid();
    draw_work_model(5);
}

M2C_UNK camera_set_on_ad_demo_grid(M2C_UNK);
void draw_AdDemo00();
void draw_AdDemo00(void) {
    draw_initialize();
    camera_set_on_ad_demo_grid(0);
    draw_work_model(0);
    camera_set_on_ad_demo_grid(1);
    draw_work_model(1);
    camera_set_on_cockpit_grid();
    draw_work_model(5);
}

void draw_AdDemo01();
void draw_AdDemo01(void) {
    draw_initialize();
    camera_set_on_ad_demo_grid(0);
    draw_work_model(3);
    camera_set_on_ad_demo_grid(1);
    draw_work_model(4);
    camera_set_on_cockpit_grid();
    draw_work_model(5);
}

static void draw_work_model2(s32 arg0);
void draw_AdDemo2();
void draw_AdDemo2(void) {
    draw_initialize();
    camera_set_on_ad_demo_grid(0);
    draw_work_model(0);
    camera_set_on_ad_demo_grid(1);
    draw_work_model2(1);
    camera_set_on_cockpit_grid();
    draw_work_model(5);
}

void draw_AdDemo3();
void draw_AdDemo3(void) {
    draw_initialize();
    camera_set_on_ad_demo_grid(0);
    draw_work_model(0);
    camera_set_on_ad_demo_grid(1);
    draw_work_model2(1);
    camera_set_on_ad_demo_grid(2);
    draw_work_model(3);
    camera_set_on_cockpit_grid();
    draw_work_model(5);
}

M2C_UNK camera_set_on_net_grid(M2C_UNK);
void draw_net_mode();
void draw_net_mode(void) {
    draw_initialize();
    camera_set_on_net_grid(1);
    draw_work_model(5);
    camera_set_on_net_grid(0);
    draw_work_model(3);
}

M2C_UNK draw_reverse_screen();
static void draw_stage(void) {
    s32 var_s0;

    if (M2C_FIELD(Sys, s16 *, 0x11C) == 0) {
        var_s0 = 0;
        if (Sys->unk_03B[0xE0] == 0) {
            if ((u8) player_work->super_freeze != 0) {
                if (player_work->unk_518[0x25] == 0) {
                    var_s0 = 1;
                    goto block_5;
                }
            } else {
block_5:
                if ((u8) player_work[1].super_freeze != 0) {
                    if (player_work[1].unk_518[0x25] == 0) {
                        var_s0 = 1;
                        goto block_8;
                    }
                } else {
                    goto block_9;
                }
            }
        } else {
block_8:
block_9:
            camera_set_on_stage_grid(0);
            draw_work_model(7);
            if (var_s0 != 0) {
                flClear(0, 0);
                if (Sys->unk_032 == 0) {
                    draw_reverse_screen();
                }
            }
        }
    }
}

M2C_UNK camera_set_on_gauge_grid();
static void draw_cockpit_front(void) {
    if (Sys->unk_137[3] == 0) {
        if (Sys->unk_03B[0xE0] == 4) {
            if (M2C_FIELD(Sys, s16 *, 0x11C) == 0) {
                goto block_4;
            }
        } else {
block_4:
            flClear(0, 0);
            camera_set_on_gauge_grid();
            draw_work_model(6);
        }
    }
}

M2C_UNK camera_set_on_gauge_grid();
static void draw_cockpit_back(void) {
    if (Sys->unk_137[3] == 0) {
        if (Sys->unk_03B[0xE0] == 4) {
            if (M2C_FIELD(Sys, s16 *, 0x11C) == 0) {
                goto block_4;
            }
        } else {
block_4:
            flClear(0, 0);
            camera_set_on_gauge_grid();
            draw_work_model(5);
        }
    }
}

extern u8 *Work_chain_top[];
void draw_work_board_sub(void *);
void draw_work_board_sub2(void *);
void draw_work_model_sub(void *, s32);
void draw_work_sprite_sub(void *);
static void draw_work_model(s32 arg0) {
    u8 *list[300];
    s32 n;
    u8 *p;
    u8 *a;
    u8 *b;
    u8 **v;
    u8 **s1;
    s32 i;
    s32 a2;
    s32 a3;
    s32 fl;
    s32 t0;
    u8 **t1;
    f32 f0;
    f32 f1;

    n = 0;
    if ((arg0 & 0xFF) == 7) {
        p = Work_chain_top[arg0 & 0xFF];
        if (p != 0) {
            do {
                if (*(s8 *)(p + 2) != 0) {
                    fl = *(s32 *)(p + 0x28);
                    if (fl & 0x8000) {
                        draw_work_sprite_sub(p);
                    } else if (fl & 0x10000) {
                        draw_work_board_sub(p);
                    } else if (fl & 0x40000) {
                        draw_work_board_sub2(p);
                    } else if (*(s32 *)(p + 0x2C) != 0) {
                        draw_work_model_sub(p, arg0);
                    }
                }
                p = *(u8 **)(p + 0xC);
            } while (p != 0);
        }
    } else {
        p = Work_chain_top[arg0 & 0xFF];
        if (p != 0) {
            s1 = list;
            v = s1;
            do {
                *v = p;
                p = *(u8 **)(p + 0xC);
                v++;
                n++;
            } while (p != 0);
            t0 = n - 1;
            if (t0 >= 0) {
                do {
                    a3 = -1;
                    a2 = 1;
                    if (t0 > 0) {
                        do {
                            a = list[a2 - 1];
                            b = list[a2];
                            if (*(s32 *)(a + 0x28) & 1) {
                                f1 = *(f32 *)(a + 0x38);
                            } else {
                                f1 = 0.0f;
                            }
                            if (*(s32 *)(b + 0x28) & 1) {
                                f0 = *(f32 *)(b + 0x38);
                            } else {
                                f0 = 0.0f;
                            }
                            if (!(f1 <= f0)) {
                                a3 = a2 - 1;
                                list[a3] = b;
                                list[a2] = a;
                            }
                            a2 += 1;
                        } while (t0 >= a2);
                    }
                    t0 = a3;
                } while (a3 >= 0);
                }
            for (i = 0; i < n; i++) {
                {
                    a = *s1;
                    if (*(s8 *)(a + 2) != 0) {
                        fl = *(s32 *)(a + 0x28);
                        if (fl & 0x8000) {
                            draw_work_sprite_sub(a);
                        } else if (fl & 0x10000) {
                            draw_work_board_sub(a);
                        } else if (fl & 0x40000) {
                            draw_work_board_sub2(a);
                        } else if (*(s32 *)(a + 0x2C) != 0) {
                            draw_work_model_sub(a, arg0);
                        }
                    }
                    s1++;
                }
            }
        }
    }
}

void flmatrLoad(void *, s32);
void flvecApplyMat33(void *, void *, void *);
static void draw_work_model2(s32 arg0) {
    u8 *list[300];
    f32 key[300];
    f32 mat[16];
    f32 v[3];
    s32 n;
    u8 *p;
    u8 *a;
    u8 *b;
    u8 **lp;
    f32 *kp;
    u8 **s1;
    s32 i;
    s32 a2;
    s32 a3;
    s32 fl;
    s32 t0;
    f32 f0;
    f32 f1;

    n = 0;
    flmatrLoad(mat, 0x21);
    if ((arg0 & 0xFF) == 7) {
        p = Work_chain_top[arg0 & 0xFF];
        if (p != 0) {
            do {
                if (*(s8 *)(p + 2) != 0) {
                    fl = *(s32 *)(p + 0x28);
                    if (fl & 0x8000) {
                        draw_work_sprite_sub(p);
                    } else if (fl & 0x10000) {
                        draw_work_board_sub(p);
                    } else if (fl & 0x40000) {
                        draw_work_board_sub2(p);
                    } else if (*(s32 *)(p + 0x2C) != 0) {
                        draw_work_model_sub(p, arg0);
                    }
                }
                p = *(u8 **)(p + 0xC);
            } while (p != 0);
        }
    } else {
        p = Work_chain_top[arg0 & 0xFF];
        if (p != 0) {
            s1 = list;
            kp = key;
            lp = s1;
            do {
                *lp = p;
                if (*(s32 *)(p + 0x28) & 1) {
                    v[0] = 0.0f;
                    v[1] = 0.0f;
                    v[2] = *(f32 *)(p + 0x38);
                    flvecApplyMat33(v, v, mat);
                    *kp = v[2];
                } else {
                    *kp = 0.0f;
                }
                p = *(u8 **)(p + 0xC);
                lp++;
                kp++;
                n++;
            } while (p != 0);
            t0 = n - 1;
            if (t0 >= 0) {
                do {
                    a3 = -1;
                    a2 = 1;
                    if (t0 > 0) {
                        do {
                            a = list[a2 - 1];
                            b = list[a2];
                            f0 = key[a2 - 1];
                            f1 = key[a2];
                            if (!(f0 <= f1)) {
                                a3 = a2 - 1;
                                list[a3] = b;
                                list[a2] = a;
                                key[a3] = f1;
                                key[a2] = f0;
                            }
                            a2 += 1;
                        } while (t0 >= a2);
                    }
                    t0 = a3;
                } while (a3 >= 0);
            }
            for (i = 0; i < n; i++) {
                {
                    a = *s1;
                    if (*(s8 *)(a + 2) != 0) {
                        fl = *(s32 *)(a + 0x28);
                        if (fl & 0x8000) {
                            draw_work_sprite_sub(a);
                        } else if (fl & 0x10000) {
                            draw_work_board_sub(a);
                        } else if (fl & 0x40000) {
                            draw_work_board_sub2(a);
                        } else if (*(s32 *)(a + 0x2C) != 0) {
                            draw_work_model_sub(a, arg0);
                        }
                    }
                    s1++;
                }
            }
        }
    }
}

M2C_UNK camera_set_on_player_grid(M2C_UNK);
M2C_UNK cptrans_bdogef(void *);
M2C_UNK cptrans_effect(void *);
M2C_UNK cptrans_player(void *);
extern s8 Trans_stk_ctr[8];
extern u8 Trans_stk_ptr[];
extern s32 sys_obj_prio[];
static void draw_work_stack(void)
{
  s32 var_s0;
  s32 var_s1;
  void **var_s2;
  u8 *var_s3;
  s8 *var_s4;
  void *temp_a0;
  flClear(0, 0);
  flSetRenderState(0x67, 3);
  *((s32 *) (((s8 *) Sys) + 0x28)) = 0;
  sys_obj_prio[0] = 0xBF59999A;
  sys_obj_prio[1] = 0xBF19999A;
  sys_obj_prio[2] = 0xBEB33334;
  sys_obj_prio[3] = 0xBDCCCCD0;
  sys_obj_prio[4] = 0x3E199998;
  sys_obj_prio[5] = 0x3ECCCCCC;
  sys_obj_prio[6] = 0x3F266666;
  sys_obj_prio[7] = 0x3F666666;
  camera_set_on_player_grid(0);
  var_s0 = 7;
  var_s3 = Trans_stk_ptr + 0xE00;
  var_s4 = Trans_stk_ctr + 7;
  do
  {
    var_s1 = 0;
    var_s2 = (void **) var_s3;
    for (; var_s1 < (*var_s4); var_s1++)
    {
      temp_a0 = *var_s2;
      switch (*((u8 *) (((s8 *) temp_a0) + 3)))
      {
        case 0xFF:
          cptrans_player(temp_a0);
          break;
        case 0x3:
        case 0x4:
          cptrans_effect(temp_a0);
          break;
        default:
          cptrans_bdogef(temp_a0);
          break;
      }
      var_s2++;
    }
    var_s0--;
    var_s3 -= 0x200;
    var_s4--;
  } while (var_s0 >= 0);

  flSetRenderState(0x67, 1);
}

M2C_UNK FontPut(f32, void *);
s32 no2code(void *, void *);
s32 strlen(const char *);
void *memcpy(void *, const void *, s32);
extern u8 player_name_init_tbl[];
static void draw_playe_name(void) {
    struct {
        s16 x;
        s16 y;
        s32 col;
        char str[0x38];
    } fp;
    char buf[0x20];
    s32 len;
    void *name;
    PLW *p;

    if (Sys->unk_137[3] == 0 && Sys->unk_032 == 0) {
        if (Sys->unk_03B[0xE0] != 4 || M2C_FIELD(Sys, s16 *, 0x11C) == 0) {
            cpSetTrnslMode(4, 5);
            camera_set_on_gauge_grid();
            p = &player_work[0];
            if (p->unk_025 > 7) {
                name = (u8 *)Sys + p->slot * 8 + 0x1C4;
            } else {
                name = player_name_init_tbl + p->char_id * 8;
            }
            no2code(name, buf);
            len = strlen(buf);
            fp.x = 0x20;
            fp.y = Sys->unk_03B[0xD8] + 0x3C;
            fp.col = 0x10;
            memcpy(fp.str, buf, len);
            fp.str[len] = 0;
            FontPut(100.0f, &fp);
            p = &player_work[1];
            if (p->unk_025 > 7) {
                name = (u8 *)Sys + p->slot * 8 + 0x1C4;
            } else {
                name = player_name_init_tbl + p->char_id * 8;
            }
            fp.x = (8 - no2code(name, buf)) * 14 + 0x1F0;
            len = strlen(buf);
            memcpy(fp.str, buf, len);
            fp.str[len] = 0;
            FontPut(100.0f, &fp);
        }
    }
}

extern s32 ScreenWork[];
M2C_UNK draw_fade_screen(s32);
void draw_screen();
void draw_screen(void) {
    draw_initialize();
    camera_set_on_cockpit_grid();
    draw_fade_screen(ScreenWork[0x2]);
}

void draw_wipe();
void draw_wipe(void) {
    draw_initialize();
    flClear(0, 0);
    camera_set_on_cockpit_grid();
    draw_work_model(9);
}
