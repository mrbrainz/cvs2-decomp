#include "common.h"
#include "plw.h"
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
static void ge_model_020_sub();
extern void (*gr_mode_move_jp__751[])();
static void gr_edit_move();
#include "m2c.h"
s32 possibility_buy_goods(s32 arg0, s32 arg1);
s32 ex_usable_check();
typedef struct {
    float x;
    float y;
    float z;
} GeWinV3;
typedef struct {
    float x;
    float y;
} GeWinV2;
M2C_UNK spr_window_set(GeWinV3 *pos, GeWinV2 size);


M2C_UNK cpBeta(f32 *);
M2C_UNK spr_window_set(GeWinV3 *pos, GeWinV2 size) {
    union {
        f32 f[12];
        s32 i[12];
    } u;
    GeWinV3 p;
    f32 y;

    p = *pos;
    u.f[0] = p.x;
    y = p.y;
    u.f[1] = y;
    u.f[6] = p.x + 2.0f * (size.x - p.x);
    u.f[7] = y + 2.0f * (size.y - y);
    u.f[2] = u.f[8] = 0.01f + p.z;
    u.i[5] = u.i[11] = 0xFF000000;
    cpBeta(u.f);
    u.f[0] = p.x - 2.0f;
    u.f[1] = y - 2.0f;
    u.f[6] = u.f[0] + 2.0f * (size.x - u.f[0]);
    u.f[7] = u.f[1] + 2.0f * (size.y - u.f[1]);
    u.f[2] = u.f[8] = 0.02f + p.z;
    u.i[5] = u.i[11] = -1;
    cpBeta(u.f);
}

extern s32 draw_dm23[];
extern void (*groove_main_jp__75[])();
void GrooveEditMain();
void GrooveEditMain(void) {
    groove_main_jp__75[Sys->unk_000[3]]();
    Work_move(5);
    Work_move(3);
    GameTransSet(draw_dm23);
}

typedef struct {
    s16 money;
    s8 unk2;
    s8 gauge;
    s8 sys0[6];
    s8 sys1[10];
} GrooveWork;
extern GrooveWork gr_diff_w[2];
extern GrooveWork CS_Groove_Work[2];
static void groove_edit00_sub();
static void copy_groove_work(s32 arg0);
extern s8 ge_fire;
extern s8 mc_id;
void groove_edit00(void);
void groove_edit00(void) {
    if (LoadBusyCheck() == 0) {
        Sys->unk_000[3] += 1;
        Sys->unk_000[4] = 0;
        Sys->unk_000[5] = 0;
        mc_id = 0;
        Sys->unk_000[6] = 0;
        ge_fire = 0;
        groove_edit00_sub();
        copy_groove_work(2);
        gr_diff_w[0] = CS_Groove_Work[0];
        gr_diff_w[1] = CS_Groove_Work[1];
    }
}

static void groove_edit00_sub(void) {
    Palette_Init();
    Texture_Init();
    Work_init_all();
    LoadReqKill();
    camera_init(3);
    bg_set(0);
    fog_init(0);
    light_set(0);
    nfInit(0);
    load(0x32);
    load(7);
}

static M2C_UNK ge_warning_disp(s32 arg0);
s32 op_swdata();
s32 shot_ng_ck_no_snd();
s32 shot_ok_ck(void);
s32 shot_ok_ck_no_snd(void);
extern s16 ge_money[2];
extern s8 ge_yn_f;
extern s8 mc_id;
extern CS_OPTION_WORK CS_Option_Work;
extern void *ge_warning_mes_tbl[];
extern void gr_menu_set00(void);
extern void gr_menu_set01(void);
extern int shot_ng_ck(void);
extern void cs_snd_can(int);
extern void cs_snd_cur(int);
void groove_edit01(void);
void groove_edit01(void)
{
    unsigned short sw;

    switch (Sys->unk_000[4]) {
    case 0:
        Sys->unk_000[4]++;
        *(s16 *)((char *)Sys + 8) = 30;
        screen_fade_set(-1, *(s16 *)((char *)Sys + 8), 0);
        *(s16 *)((char *)Sys + 14) = 0;
        gr_menu_set00();
        break;

    case 1:
        *(s16 *)((char *)Sys + 8) -= 1;
        if (*(s16 *)((char *)Sys + 8) > 0) {
            break;
        }
        Sys->unk_000[4]++;
        *(s16 *)((char *)Sys + 8) = 0;
        /* fall through */
    case 2:
        if (shot_ng_ck_no_snd()) {
            if (Sys->unk_000[5] != 3) {
                cs_snd_can(0);
                Sys->unk_000[5] = 3;
            }
        } else if (shot_ok_ck()) {
            switch (Sys->unk_000[5]) {
            case 0:
            case 1:
            case 2:
                gr_menu_set01();
                Sys->unk_000[4] = 3;
                *(s16 *)((char *)Sys + 8) = 8;
                goto shared_exit;
            case 3:
                *(s16 *)((char *)Sys + 8) = 1;
                Sys->unk_000[4] = 8;
            default:
            shared_exit:
                return;
            }
        } else if (*(s16 *)((char *)Sys + 8) == 0) {
            sw = op_swdata();
            if (sw & 3) {
                *(s16 *)((char *)Sys + 8) = 8;
                cs_snd_cur(0);
                if (sw & 1) {
                    Sys->unk_000[5]--;
                }
                if (sw & 2) {
                    Sys->unk_000[5]++;
                }
                Sys->unk_000[5] = (Sys->unk_000[5] + 4) % 4;
            }
        } else {
            *(s16 *)((char *)Sys + 8) -= 1;
        }
        break;

    case 3:
        if (shot_ng_ck()) {
            Sys->unk_000[4] = 2;
        } else if (shot_ok_ck()) {
            if (Sys->unk_000[5] == 1) {
                if ((ge_money[0] > 4000 || ge_money[1] > 4000) &&
                    CS_Option_Work.unk_40[0xF] == 0) {
                    Sys->unk_000[4] = 5;
                } else if (Sys->unk_000[6] != mc_id) {
                    Sys->unk_000[4] = 4;
                    ge_yn_f = 1;
                } else {
                    Sys->unk_000[4] = 6;
                }
            } else {
                Sys->unk_000[4] = 6;
            }
        } else if (*(s16 *)((char *)Sys + 8) == 0) {
            sw = op_swdata();
            if (sw & 3) {
                *(s16 *)((char *)Sys + 8) = 8;
                cs_snd_cur(0);
                if (sw & 1) {
                    mc_id--;
                }
                if (sw & 2) {
                    mc_id++;
                }
                mc_id &= 1;
            }
        } else {
            *(s16 *)((char *)Sys + 8) -= 1;
        }
        break;

    case 4:
        if (shot_ok_ck()) {
            if (ge_yn_f == 0) {
                Sys->unk_000[4] = 6;
            } else {
                Sys->unk_000[4] = 2;
            }
        } else if (shot_ng_ck_no_snd()) {
            cs_snd_can(0);
            Sys->unk_000[4] = 2;
        } else {
            sw = op_swdata();
            if (sw & 0xC) {
                cs_snd_cur(0);
                if (sw & 4) {
                    ge_yn_f--;
                }
                if (sw & 8) {
                    ge_yn_f++;
                }
                ge_yn_f &= 1;
            }
        }
        ge_warning_disp((s32) ge_warning_mes_tbl[3]);
        yes_no_disp_yu(ge_yn_f, 0x124);
        break;

    case 5:
        if (shot_ok_ck_no_snd() || shot_ng_ck_no_snd()) {
            cs_snd_can(0);
            Sys->unk_000[4] = 2;
        }
        ge_warning_disp((s32) ge_warning_mes_tbl[1]);
        break;

    case 7:
        *(s16 *)((char *)Sys + 8) -= 1;
        if (*(s16 *)((char *)Sys + 8) <= 0) {
            *(s16 *)((char *)Sys + 14) = 1;
            Sys->unk_000[3] = 2;
            Sys->unk_000[4] = 0;
            *(s16 *)((char *)Sys + 10) = 0;
        }
        break;

    case 6:
        Sys->unk_000[4]++;
        *(s16 *)((char *)Sys + 8) = 21;
        screen_fade_set(-1, 20, 1);
        break;

    case 8:
        *(s16 *)((char *)Sys + 8) -= 1;
        if (*(s16 *)((char *)Sys + 8) <= 0) {
            Sys->unk_000[3] = 3;
            Sys->unk_000[4] = 0;
        }
        break;
    }
}

extern void (*groove_mode_jp__190[])();
void groove_edit02();
void groove_edit02(void) {
    groove_mode_jp__190[Sys->unk_000[5]]();
}

extern void (*mode_edit__195[])();
void mode_edit();
void mode_edit(void) {
    mode_edit__195[Sys->unk_000[4]]();
}

extern s8 ge_no;
static M2C_UNK gr_menu_set02(void);
extern s8 ge_gauge[2];
extern s8 mc_id;
void mode_edit_0000(void);
void mode_edit_0000(void) {
    s8 *temp_v1;

    Sys->unk_000[6] = mc_id;
    if (M2C_FIELD(Sys, s16 *, 0xA) != 0) {
        M2C_FIELD(Sys, s16 *, 0xA) -= 1;
        return;
    }
    Sys->unk_000[4] += 1;
    M2C_FIELD(Sys, s16 *, 0xA) = 0x15;
    screen_fade_set(-1, M2C_FIELD(Sys, s16 *, 0xA), 0);
    M2C_FIELD(Sys, s16 *, 0xE) = 0;
    temp_v1 = ge_gauge + mc_id;
    if (*temp_v1 < 0) {
        *temp_v1 = 6;
    }
    ge_no = 0;
    gr_menu_set02();
}

static void groove_money_limit_ck(void);
static void ge_mes_disp(s8 arg0);
extern s16 ge_money_tbl0[];
extern s8 ge_buyable;
extern s8 old_ge_r_no;
void mode_edit_0001(void);
void mode_edit_0001(void) {
    s32 sw;

    ge_mes_disp(0);
    if (M2C_FIELD(Sys, s16 *, 0xA) != 0) {
        M2C_FIELD(Sys, s16 *, 0xA) -= 1;
        return;
    }
    if (shot_ng_ck_no_snd() != 0) {
        if (ge_no == ge_gauge[mc_id]) {
            cs_snd_can(0);
            ge_money[mc_id] -= ge_money_tbl0[ge_no];
            groove_money_limit_ck();
            ge_gauge[mc_id] = 6;
        } else {
            if (ge_no == 7) {
                return;
            }
            ge_no = 7;
            cs_snd_can(0);
        }
        return;
    }
    if (shot_ok_ck() != 0) {
        switch (ge_no) {
        case 7:
            old_ge_r_no = Sys->unk_000[4];
            Sys->unk_000[4] = 6;
            break;
        case 8:
            Sys->unk_000[4] = 4;
            M2C_FIELD(Sys, s16 *, 0xA) = 0x15;
            screen_fade_set(-1, 0x14, 1);
            break;
        case 9:
            Sys->unk_000[4] = 2;
            M2C_FIELD(Sys, s16 *, 0xA) = 0x15;
            screen_fade_set(-1, 0x14, 1);
            break;
        default:
            if ((ge_buyable = possibility_buy_goods(0, 0)) != 0) {
                ge_gauge[mc_id] = ge_no;
            }
            break;
        }
        return;
    }
    if (M2C_FIELD(Sys, s16 *, 8) == 0) {
        sw = op_swdata() & 0xFFFF;
        if (sw & 3) {
            if (ge_no <= 7) {
                M2C_FIELD(Sys, s16 *, 8) = 8;
                cs_snd_cur(0);
                if (sw & 1) {
                    ge_no--;
                }
                if (sw & 2) {
                    ge_no++;
                }
                ge_no = (ge_no + 8) % 8;
                ge_buyable = 1;
            }
        } else if (sw & 4) {
            switch (ge_no) {
            case 7:
                cs_snd_cur2(0);
                ge_no = 8;
                break;
            case 8:
                cs_snd_cur2(0);
                ge_no = 9;
                break;
            case 9:
                cs_snd_cur2(0);
                ge_no = 7;
                break;
            }
        } else if (sw & 8) {
            switch (ge_no) {
            case 7:
                cs_snd_cur2(0);
                ge_no = 9;
                break;
            case 8:
                cs_snd_cur2(0);
                ge_no = 7;
                break;
            case 9:
                cs_snd_cur2(0);
                ge_no = 8;
                break;
            }
        }
    } else {
        M2C_FIELD(Sys, s16 *, 8) -= 1;
    }
}

static M2C_UNK gr_menu_set03(void);
extern s8 ge_no;
void mode_edit_0002();
void mode_edit_0002(void) {
    if (M2C_FIELD(Sys, s16 *, 0xA) != 0) {
        M2C_FIELD(Sys, s16 *, 0xA) -= 1;
        return;
    }
    Sys->unk_000[4] += 1;
    M2C_FIELD(Sys, s16 *, 0xA) = 0x15;
    screen_fade_set(-1, M2C_FIELD(Sys, s16 *, 0xA), 0);
    ge_no = 0;
    gr_menu_set03();
}

extern s8 ge_sys0_buff[][7];
void mode_edit_0003(void);
void mode_edit_0003(void) {
    s32 sw;

    ge_mes_disp(1);
    if (M2C_FIELD(Sys, s16 *, 0xA) != 0) {
        M2C_FIELD(Sys, s16 *, 0xA) -= 1;
        return;
    }
    if (shot_ng_ck_no_snd() != 0) {
        if (ge_no != 6) {
            ge_no = 6;
            cs_snd_can(0);
        }
        return;
    }
    if (shot_ok_ck_no_snd() != 0) {
        switch (ge_no) {
        case 6:
            cs_snd_ok(0);
            old_ge_r_no = Sys->unk_000[4];
            Sys->unk_000[4] = 6;
            break;
        case 7:
            cs_snd_ok(0);
            Sys->unk_000[4] = 0;
            M2C_FIELD(Sys, s16 *, 0xA) = 0x15;
            screen_fade_set(-1, 0x14, 1);
            break;
        case 8:
            cs_snd_ok(0);
            Sys->unk_000[4] = 4;
            M2C_FIELD(Sys, s16 *, 0xA) = 0x15;
            screen_fade_set(-1, 0x14, 1);
            break;
        default:
            if (ge_sys0_buff[mc_id][ge_no] != 0) {
                if ((ge_buyable = possibility_buy_goods(1, -1)) != 0) {
                    ge_sys0_buff[mc_id][ge_no]--;
                }
            } else {
                if ((ge_buyable = possibility_buy_goods(1, 1)) != 0) {
                    ge_sys0_buff[mc_id][ge_no]++;
                }
            }
            ge_sys0_buff[mc_id][ge_no] &= 1;
            break;
        }
        return;
    }
    if (M2C_FIELD(Sys, s16 *, 8) == 0) {
        sw = op_swdata() & 0xFFFF;
        if (sw & 3) {
            if (ge_no <= 6) {
                M2C_FIELD(Sys, s16 *, 8) = 8;
                cs_snd_cur(0);
                if (sw & 1) {
                    ge_no--;
                }
                if (sw & 2) {
                    ge_no++;
                }
                ge_no = (ge_no + 7) % 7;
                ge_buyable = 1;
            }
        } else if (sw & 0xC) {
            if (ge_no >= 6) {
                if (sw & 4) {
                    cs_snd_cur2(0);
                    switch (ge_no) {
                    case 6:
                        ge_no = 7;
                        break;
                    case 7:
                        ge_no = 8;
                        break;
                    case 8:
                        ge_no = 6;
                        break;
                    }
                } else if (sw & 8) {
                    cs_snd_cur2(0);
                    switch (ge_no) {
                    case 6:
                        ge_no = 8;
                        break;
                    case 7:
                        ge_no = 6;
                        break;
                    case 8:
                        ge_no = 7;
                        break;
                    }
                }
            } else {
                if (sw & 4) {
                    if ((ge_buyable = possibility_buy_goods(1, -1)) != 0) {
                        ge_sys0_buff[mc_id][ge_no]--;
                    }
                }
                if (sw & 8) {
                    if ((ge_buyable = possibility_buy_goods(1, 1)) != 0) {
                        ge_sys0_buff[mc_id][ge_no]++;
                    }
                }
                ge_sys0_buff[mc_id][ge_no] &= 1;
            }
        }
    } else {
        M2C_FIELD(Sys, s16 *, 8) -= 1;
    }
}

static M2C_UNK gr_menu_set04(void);
void mode_edit_0004();
void mode_edit_0004(void) {
    if (M2C_FIELD(Sys, s16 *, 0xA) != 0) {
        M2C_FIELD(Sys, s16 *, 0xA) -= 1;
        return;
    }
    Sys->unk_000[4] += 1;
    M2C_FIELD(Sys, s16 *, 0xA) = 0x15;
    screen_fade_set(-1, M2C_FIELD(Sys, s16 *, 0xA), 0);
    M2C_FIELD(Sys, s16 *, 0xE) = 0;
    ge_no = 0;
    gr_menu_set04();
}

static void subsystem_check(void);
extern s8 ge_sys1_buff[][10];
void mode_edit_0005(void);
void mode_edit_0005(void) {
    s32 sw;

    ge_mes_disp(2);
    if (M2C_FIELD(Sys, s16 *, 0xA) != 0) {
        M2C_FIELD(Sys, s16 *, 0xA) -= 1;
        return;
    }
    if (shot_ng_ck_no_snd() != 0) {
        if (ge_no != 0xA) {
            cs_snd_can(0);
            ge_no = 0xA;
        }
        return;
    }
    if (shot_ok_ck_no_snd() != 0) {
        switch (ge_no) {
        case 10:
            cs_snd_ok(0);
            old_ge_r_no = Sys->unk_000[4];
            Sys->unk_000[4] = 6;
            break;
        case 11:
            cs_snd_ok(0);
            Sys->unk_000[4] = 2;
            M2C_FIELD(Sys, s16 *, 0xA) = 0x15;
            screen_fade_set(-1, 0x14, 1);
            break;
        case 12:
            cs_snd_ok(0);
            Sys->unk_000[4] = 0;
            M2C_FIELD(Sys, s16 *, 0xA) = 0x15;
            screen_fade_set(-1, 0x14, 1);
            break;
        default:
            if (ge_sys1_buff[mc_id][ge_no] != 0) {
                if ((ge_buyable = possibility_buy_goods(2, -1)) != 0) {
                    ge_sys1_buff[mc_id][ge_no]--;
                }
            } else {
                if ((ge_buyable = possibility_buy_goods(2, 1)) != 0) {
                    ge_sys1_buff[mc_id][ge_no]++;
                }
            }
            ge_sys1_buff[mc_id][ge_no] &= 1;
            subsystem_check();
            break;
        }
        return;
    }
    if (M2C_FIELD(Sys, s16 *, 8) == 0) {
        sw = op_swdata() & 0xFFFF;
        if (sw & 3) {
            if (ge_no <= 10) {
                M2C_FIELD(Sys, s16 *, 8) = 8;
                cs_snd_cur(0);
                if (sw & 1) {
                    ge_no--;
                }
                if (sw & 2) {
                    ge_no++;
                }
                ge_no = (ge_no + 11) % 11;
                ge_buyable = 1;
            }
        } else if (sw & 0xC) {
            if (ge_no >= 10) {
                if (sw & 4) {
                    cs_snd_cur2(0);
                    switch (ge_no) {
                    case 10:
                        ge_no = 11;
                        break;
                    case 11:
                        ge_no = 12;
                        break;
                    case 12:
                        ge_no = 10;
                        break;
                    }
                } else if (sw & 8) {
                    cs_snd_cur2(0);
                    switch (ge_no) {
                    case 10:
                        ge_no = 12;
                        break;
                    case 11:
                        ge_no = 10;
                        break;
                    case 12:
                        ge_no = 11;
                        break;
                    }
                }
            } else {
                if (sw & 4) {
                    if ((ge_buyable = possibility_buy_goods(2, -1)) != 0) {
                        ge_sys1_buff[mc_id][ge_no]--;
                    }
                }
                if (sw & 8) {
                    if ((ge_buyable = possibility_buy_goods(2, 1)) != 0) {
                        ge_sys1_buff[mc_id][ge_no]++;
                    }
                }
                ge_sys1_buff[mc_id][ge_no] &= 1;
                subsystem_check();
            }
        }
    } else {
        M2C_FIELD(Sys, s16 *, 8) -= 1;
    }
}

extern s16 ge_money_tbl2[];
extern s8 ge_sys1_buff[][10];
static void subsystem_check(void) {
    switch (ge_no) {
    case 0:
        if (ge_sys1_buff[mc_id][0] == 0 && ge_sys1_buff[mc_id][1] == 0) {
            ge_sys1_buff[mc_id][1] = 1;
            ge_money[mc_id] -= ge_money_tbl2[1];
        }
        break;
    case 1:
        if (ge_sys1_buff[mc_id][0] == 0 && ge_sys1_buff[mc_id][1] == 0) {
            ge_sys1_buff[mc_id][0] = 1;
            ge_money[mc_id] -= ge_money_tbl2[0];
        }
        break;
    case 2:
        if (ge_sys1_buff[mc_id][2] == 0 && ge_sys1_buff[mc_id][3] == 0) {
            ge_sys1_buff[mc_id][3] = 1;
            ge_money[mc_id] -= ge_money_tbl2[3];
        }
        break;
    case 3:
        if (ge_sys1_buff[mc_id][2] == 0 && ge_sys1_buff[mc_id][3] == 0) {
            ge_sys1_buff[mc_id][2] = 1;
            ge_money[mc_id] -= ge_money_tbl2[2];
        }
        break;
    }
    groove_money_limit_ck();
}

extern s16 ge_money[2];
extern s8 ge_yn_f;
extern s8 mc_id;
void mode_edit_0006(void);
void mode_edit_0006(void) {
    if (((s16 *) &ge_money)[mc_id] > 0xFA0) {
        if (CS_Groove_Work[mc_id].unk2 != 0) {
            Sys->unk_000[4] = 8;
        } else {
            ge_yn_f = 1;
            Sys->unk_000[4] = 7;
        }
    } else {
        Sys->unk_000[4] = 8;
    }
}

void nfSetSize(f32);
extern void *ge_warning_mes_tbl[];
extern s8 old_ge_r_no;
void mode_edit_0007(void);
void mode_edit_0007(void) {
    s32 temp_v1;
    s32 var_a0;
    s32 var_s0;

    nfSetSize(1.0f);
    if (CS_Groove_Work[mc_id].unk2 != 0) {
        if (shot_ok_ck() != 0) {
            if (ge_yn_f != 0) {
                Sys->unk_000[4] = old_ge_r_no;
            } else {
                Sys->unk_000[4] = 8;
            }
        } else {
            temp_v1 = op_swdata() & 0xFFFF;
            if (temp_v1 & 0xC) {
                if (temp_v1 & 4) {
                    ge_yn_f -= 1;
                }
                if (temp_v1 & 8) {
                    ge_yn_f += 1;
                }
                ge_yn_f &= 1;
            }
        }
        yes_no_disp_yu(ge_yn_f, 0x12A);
        var_s0 = (s32)ge_warning_mes_tbl[0];
        goto block_15;
    }
    var_s0 = (s32)ge_warning_mes_tbl[1];
    if ((shot_ok_ck_no_snd() != 0) || (var_a0 = var_s0, (shot_ng_ck_no_snd() != 0))) {
        Sys->unk_000[4] = old_ge_r_no;
block_15:
        var_a0 = var_s0;
    }
    ge_warning_disp(var_a0);
}

static void ge_window_set(void);
static void ge_window_set(void) {
    GeWinV3 pos;
    GeWinV2 size;

    pos.x = 110.0f;
    pos.y = 110.0f;
    pos.z = 9.6999998f;
    size.x = 320.0f;
    size.y = 240.0f;
    spr_window_set(&pos, size);
}

void nfSetColor(s32);
void nfDisp(char *, f32, f32, f32);
char *strcpy(char *, const char *);
u32 strlen(const char *);
static M2C_UNK ge_warning_disp(s32 arg0) {
    char **tbl = (char **) arg0;
    char buf[0x80];

    nfSetSize(1.0f);
    nfSetColor(0);
    strcpy(buf, tbl[0]);
    nfDisp(buf, (f32) (0x140 - (strlen(buf) >> 1) * 10), 180.0f, 9.7f);
    strcpy(buf, tbl[1]);
    nfDisp(buf, (f32) (0x140 - (strlen(buf) >> 1) * 10), 208.0f, 9.7f);
    strcpy(buf, tbl[2]);
    nfDisp(buf, (f32) (0x140 - (strlen(buf) >> 1) * 10), 236.0f, 9.7f);
    ge_window_set();
}

void mode_edit_0008();
void mode_edit_0008(void) {
    Sys->unk_000[4] += 1;
    M2C_FIELD(Sys, s16 *, 0xA) = 0x15;
    screen_fade_set(-1, 0x14, 1);
}

void mode_edit_0009();
void mode_edit_0009(void) {
    M2C_FIELD(Sys, s16 *, 0xA) = (s16) (M2C_FIELD(Sys, s16 *, 0xA) - 1);
    if (M2C_FIELD(Sys, s16 *, 0xA) <= 0) {
        Sys->unk_000[3] = 1;
        M2C_FIELD(Sys, s16 *, 0xE) = 1;
        Sys->unk_000[4] = 0;
    }
}

static void restore_groove_work(s32);
static void restore_groove_work2(s8 arg0, s32 arg1);
extern s8 mc_w[8];
static M2C_UNK copy_buff_to_buff(s8 arg0, s8 arg1);
extern s8 ge_fire;
void mode_save(void);
void mode_save(void) {
    switch (Sys->unk_000[4]) {
    case 0:
        Sys->unk_000[4] += 1;
        if (Sys->unk_000[6] != mc_id) {
            copy_buff_to_buff(mc_id, (s8) ((s8) mc_id + 2));
            restore_groove_work2(Sys->unk_000[6], mc_id);
        } else {
            copy_buff_to_buff(mc_id, (s8) ((s8) mc_id + 2));
            restore_groove_work((s8) mc_id);
        }
        memory_card_move_init();
        break;
    case 1:
        if (memory_card_move(0x61) != 0) {
            Sys->unk_000[4] += 1;
            if (mc_w[3] > 0) {
                copy_groove_work(mc_id);
                gr_diff_w[mc_id] = CS_Groove_Work[mc_id];
            } else {
                copy_buff_to_buff((s8) (mc_id + 2), mc_id);
            }
        }
        break;
    case 2:
        Sys->unk_000[4] += 1;
        groove_edit00_sub();
        break;
    case 3:
        if (LoadBusyCheck() == 0) {
            Sys->unk_000[3] = 1;
            Sys->unk_000[4] = 0;
            ge_fire = 0;
        }
        break;
    }
}

extern s8 mc_w[8];
extern s8 ge_fire;
extern GrooveWork gr_diff_w[2];
void mode_load(void);
void mode_load(void) {
    switch (Sys->unk_000[4]) {
    case 0:
        Sys->unk_000[4] += 1;
        memory_card_move_init();
    case 1:
        if (memory_card_move(0x60) != 0) {
            Sys->unk_000[4] += 1;
            if (mc_w[3] > 0) {
                copy_groove_work(mc_id);
                gr_diff_w[mc_id] = CS_Groove_Work[mc_id];
            }
        }
        break;
    case 2:
        Sys->unk_000[4] += 1;
        groove_edit00_sub();
        break;
    case 3:
        if (LoadBusyCheck() == 0) {
            Sys->unk_000[4] += 1;
            Sys->unk_000[3] = 1;
            Sys->unk_000[4] = 0;
            ge_fire = 0;
        }
        break;
    }
}

void groove_edit03(void);
void groove_edit03(void) {
    s32 f;
    s8 i;
    s32 sw;

    switch (Sys->unk_000[4]) {
    case 0:
        f = 0;
        for (i = 0; i < 2; i++) {
            if (ge_gauge[i] != gr_diff_w[i].gauge) {
                f = 1;
                break;
            }
            if ((ge_sys0_buff[i][0] ^ 1) != gr_diff_w[i].sys0[0]) {
                f = 1;
                break;
            }
            if ((ge_sys0_buff[i][1] ^ 1) != gr_diff_w[i].sys0[1]) {
                f = 1;
                break;
            }
            if ((ge_sys0_buff[i][2] ^ 1) != gr_diff_w[i].sys0[2]) {
                f = 1;
                break;
            }
            if ((ge_sys0_buff[i][3] ^ 1) != gr_diff_w[i].sys0[3]) {
                f = 1;
                break;
            }
            if ((ge_sys0_buff[i][4] ^ 1) != gr_diff_w[i].sys0[4]) {
                f = 1;
                break;
            }
            if ((ge_sys0_buff[i][5] ^ 1) != gr_diff_w[i].sys0[5]) {
                f = 1;
                break;
            }
            if ((ge_sys1_buff[i][0] ^ 1) != gr_diff_w[i].sys1[0]) {
                f = 1;
                break;
            }
            if ((ge_sys1_buff[i][1] ^ 1) != gr_diff_w[i].sys1[1]) {
                f = 1;
                break;
            }
            if ((ge_sys1_buff[i][2] ^ 1) != gr_diff_w[i].sys1[2]) {
                f = 1;
                break;
            }
            if ((ge_sys1_buff[i][3] ^ 1) != gr_diff_w[i].sys1[3]) {
                f = 1;
                break;
            }
            if ((ge_sys1_buff[i][4] ^ 1) != gr_diff_w[i].sys1[4]) {
                f = 1;
                break;
            }
            if ((ge_sys1_buff[i][5] ^ 1) != gr_diff_w[i].sys1[5]) {
                f = 1;
                break;
            }
            if ((ge_sys1_buff[i][6] ^ 1) != gr_diff_w[i].sys1[6]) {
                f = 1;
                break;
            }
            if ((ge_sys1_buff[i][7] ^ 1) != gr_diff_w[i].sys1[7]) {
                f = 1;
                break;
            }
            if ((ge_sys1_buff[i][8] ^ 1) != gr_diff_w[i].sys1[8]) {
                f = 1;
                break;
            }
            if ((ge_sys1_buff[i][9] ^ 1) != gr_diff_w[i].sys1[9]) {
                f = 1;
                break;
            }
        }
        if (f != 0) {
            Sys->unk_000[4] += 1;
            ge_yn_f = 1;
        } else {
            Sys->unk_000[4] = 2;
        }
        break;
    case 1:
        nfSetSize(1.0f);
        if (shot_ok_ck() != 0) {
            if (ge_yn_f != 0) {
                Sys->unk_000[3] = 1;
                Sys->unk_000[4] = 2;
                M2C_FIELD(Sys, s16 *, 8) = 0;
            } else {
                Sys->unk_000[4] += 1;
            }
        } else {
            sw = op_swdata() & 0xFFFF;
            if (sw & 0xC) {
                if (sw & 4) {
                    ge_yn_f -= 1;
                }
                if (sw & 8) {
                    ge_yn_f += 1;
                }
                ge_yn_f &= 1;
            }
        }
        yes_no_disp_yu(ge_yn_f, 0x12A);
        ge_warning_disp((s32)ge_warning_mes_tbl[2]);
        break;
    case 2:
        Sys->unk_000[3] = 4;
        M2C_FIELD(Sys, s16 *, 8) = 0x3C;
        Sys->unk_000[4] = 0;
        break;
    }
}

void groove_edit04();
void groove_edit04(void) {
    if (M2C_FIELD(Sys, s16 *, 8) == 0x1F) {
        screen_fade_set(-1, 0x1E, 1);
        Sys->unk_000[3] = 5;
    }
    M2C_FIELD(Sys, s16 *, 8) = (s16) (M2C_FIELD(Sys, s16 *, 8) - 1);
}

M2C_UNK Work_chain_init(M2C_UNK);
M2C_UNK demo_exit_sub();
void groove_edit05();
void groove_edit05(void) {
    M2C_FIELD(Sys, s16 *, 8) = (s16) (M2C_FIELD(Sys, s16 *, 8) - 1);
    if (M2C_FIELD(Sys, s16 *, 8) <= 0) {
        Sys->unk_000[1] = 0;
        Work_chain_init(5);
        restore_groove_work(2);
        demo_exit_sub();
    }
}

extern s8 ge_sys0_buff[][7];
void copy_gr_sub(s32 arg0) {
    s8 i;

    i = arg0;
    ge_gauge[i] = CS_Groove_Work[i].gauge;
    ge_money[i] = CS_Groove_Work[i].money;
    ge_sys0_buff[i][0] = CS_Groove_Work[i].sys0[0] ^ 1;
    ge_sys0_buff[i][1] = CS_Groove_Work[i].sys0[1] ^ 1;
    ge_sys0_buff[i][2] = CS_Groove_Work[i].sys0[2] ^ 1;
    ge_sys0_buff[i][3] = CS_Groove_Work[i].sys0[3] ^ 1;
    ge_sys0_buff[i][4] = CS_Groove_Work[i].sys0[4] ^ 1;
    ge_sys0_buff[i][5] = CS_Groove_Work[i].sys0[5] ^ 1;
    ge_sys0_buff[i][6] = CS_Groove_Work[i].gauge;
    ge_sys1_buff[i][0] = CS_Groove_Work[i].sys1[0] ^ 1;
    ge_sys1_buff[i][1] = CS_Groove_Work[i].sys1[1] ^ 1;
    ge_sys1_buff[i][2] = CS_Groove_Work[i].sys1[2] ^ 1;
    ge_sys1_buff[i][3] = CS_Groove_Work[i].sys1[3] ^ 1;
    ge_sys1_buff[i][4] = CS_Groove_Work[i].sys1[4] ^ 1;
    ge_sys1_buff[i][5] = CS_Groove_Work[i].sys1[5] ^ 1;
    ge_sys1_buff[i][6] = CS_Groove_Work[i].sys1[6] ^ 1;
    ge_sys1_buff[i][7] = CS_Groove_Work[i].sys1[7] ^ 1;
    ge_sys1_buff[i][8] = CS_Groove_Work[i].sys1[8] ^ 1;
    ge_sys1_buff[i][9] = CS_Groove_Work[i].sys1[9] ^ 1;
    if (CS_Option_Work.unk_40[0xF] != 0) {
        CS_Groove_Work[i].unk2 = 1;
    } else {
        CS_Groove_Work[i].unk2 = 0;
    }
}

void copy_gr_sub(s32);
extern s8 ge_buyable;
static void copy_groove_work(s32 arg0) {
    ge_buyable = 1;
    switch ((s8)arg0) {
    case 0:
    case 1:
        copy_gr_sub(arg0);
        break;
    case 2:
        copy_gr_sub(0);
        copy_gr_sub(1);
        break;
    }
}

extern CS_OPTION_WORK CS_Option_Work;
extern s8 ge_sys0_buff[][7];
extern s8 ge_sys1_buff[][10];
static void restore_gr_sub(arg0, arg1) s8 arg0; s8 arg1; {
    CS_Groove_Work[arg1].gauge = ge_gauge[arg0];
    CS_Groove_Work[arg1].money = ge_money[arg0];
    CS_Groove_Work[arg1].sys0[0] = ge_sys0_buff[arg0][0] ^ 1;
    CS_Groove_Work[arg1].sys0[1] = ge_sys0_buff[arg0][1] ^ 1;
    CS_Groove_Work[arg1].sys0[2] = ge_sys0_buff[arg0][2] ^ 1;
    CS_Groove_Work[arg1].sys0[3] = ge_sys0_buff[arg0][3] ^ 1;
    CS_Groove_Work[arg1].sys0[4] = ge_sys0_buff[arg0][4] ^ 1;
    CS_Groove_Work[arg1].sys0[5] = ge_sys0_buff[arg0][5] ^ 1;
    CS_Groove_Work[arg1].sys1[0] = ge_sys1_buff[arg0][0] ^ 1;
    CS_Groove_Work[arg1].sys1[1] = ge_sys1_buff[arg0][1] ^ 1;
    CS_Groove_Work[arg1].sys1[2] = ge_sys1_buff[arg0][2] ^ 1;
    CS_Groove_Work[arg1].sys1[3] = ge_sys1_buff[arg0][3] ^ 1;
    CS_Groove_Work[arg1].sys1[4] = ge_sys1_buff[arg0][4] ^ 1;
    CS_Groove_Work[arg1].sys1[5] = ge_sys1_buff[arg0][5] ^ 1;
    CS_Groove_Work[arg1].sys1[6] = ge_sys1_buff[arg0][6] ^ 1;
    CS_Groove_Work[arg1].sys1[7] = ge_sys1_buff[arg0][7] ^ 1;
    CS_Groove_Work[arg1].sys1[8] = ge_sys1_buff[arg0][8] ^ 1;
    CS_Groove_Work[arg1].sys1[9] = ge_sys1_buff[arg0][9] ^ 1;
    if (CS_Option_Work.unk_40[0xF] != 0) {
        CS_Groove_Work[arg1].unk2 = 1;
    } else {
        CS_Groove_Work[arg1].unk2 = 0;
    }
}

extern s8 ge_buyable;
static void restore_groove_work(s32 arg0) {
    ge_buyable = 1;
    switch ((s8)arg0) {
    case 0:
    case 1:
        restore_gr_sub(arg0, arg0);
        break;
    case 2:
        restore_gr_sub(0, 0);
        restore_gr_sub(1, 1);
        break;
    }
}

static void restore_groove_work2(s8 arg0, s32 arg1) {
    ge_buyable = 1;
    restore_gr_sub(arg0, arg1);
}

static M2C_UNK copy_buff_to_buff(s8 arg0, s8 arg1) {
    s32 i;

    for (i = 0; i < 7; i++) {
        ge_sys0_buff[arg1][i] = ge_sys0_buff[arg0][i];
    }
    for (i = 0; i < 10; i++) {
        ge_sys1_buff[arg1][i] = ge_sys1_buff[arg0][i];
    }
}

extern s16 *ge_money_adrs[];
s32 possibility_buy_goods(s32 arg0, s32 arg1) {
    s8 mode = arg0;
    s8 flag;
    s16 total;
    s32 ret = 0;
    s16 *p = ge_money_adrs[mode] + ge_no;
    switch (mode) {
    case 0:
        flag = ge_no;
        break;
    case 1:
        flag = arg1 + ge_sys0_buff[mc_id][ge_no];
        flag &= 1;
        break;
    case 2:
        flag = arg1 + ge_sys1_buff[mc_id][ge_no];
        flag &= 1;
        break;
    }
    total = ge_money[mc_id];
    total += *p;
    if (arg0 == 0) {
        if (ge_no == ge_gauge[mc_id]) {
            ge_money[mc_id] -= ge_money_tbl0[ge_gauge[mc_id]];
            ge_gauge[mc_id] = 6;
        } else {
            ge_money[mc_id] = total;
            if (ge_gauge[mc_id] >= 0) {
                ge_money[mc_id] -= ge_money_tbl0[ge_gauge[mc_id]];
            }
            ret = 1;
        }
    } else if (!flag) {
        ret = 1;
        ge_money[mc_id] = total;
    } else {
        ret = 1;
        ge_money[mc_id] -= *p;
    }
    if (ret != 0) {
        if (arg0 != 0) {
            cs_snd_cur2(0);
        } else {
            cs_snd_ok(0);
        }
    }
    groove_money_limit_ck();
    return ret;
}

extern s8 mc_id;
static void groove_money_limit_ck(void) {
    s16 *temp_a0;
    s16 temp_v1;

    temp_a0 = (s16 *) &ge_money + mc_id;
    temp_v1 = *temp_a0;
    if (temp_v1 > 0x7530) {
        *temp_a0 = 0x752F;
        return;
    }
    if (temp_v1 < 0) {
        *temp_a0 = 0;
    }
}

s32 ex_usable_check(s16 *arg0) {
    return *arg0 < 0xFA1;
}

static void gr_edit_move(void *arg0) {
    gr_mode_move_jp__751[M2C_FIELD(arg0, s8 *, 0x23)]();
}

s32 op_dead_check(s32);
void ge_model_000();
void ge_model_000(s32 a0) {
    struct { s8 p[0x2]; s8 v; } *fa_a0_2;
    struct { s8 p[0x4]; s8 v; } *fa_a0_4;
    s8 temp_a1;

    fa_a0_4 = (void *)a0;
    fa_a0_2 = (void *)a0;
    temp_a1 = fa_a0_4->v;
    switch (temp_a1) {                              /* irregular */
    case 0x0:
        fa_a0_4->v = (s8) (temp_a1 + 1);
        fa_a0_2->v = 1;
        /* fallthrough */
    case 0x1:
        op_dead_check(a0);
        break;
    case 0x63:
        Push_work();
        break;
    }
}

void ge_model_001(PLW *arg0);
void ge_model_001(PLW *arg0) {
    struct ge_vec4 { f32 x,y,z,w; };
    extern struct ge_vec4 op_argb_tbl[];
    s8 temp_a0, temp_a1;
    temp_a1 = arg0->routine_0;
    switch (temp_a1) {
    case 0:
        arg0->routine_0 = temp_a1 + 1;
        arg0->disp_on = 1;
        arg0->unk_020 = Sys->unk_000[5];
        temp_a0 = arg0->unk_022;
        if (temp_a0 == Sys->unk_000[5]) {
            *(struct ge_vec4 *)&arg0->alpha = op_argb_tbl[7];
        } else {
            *(struct ge_vec4 *)&arg0->alpha = op_argb_tbl[5];
        }
    case 1:
        if (op_dead_check((s32)arg0) == 0 && arg0->unk_020 != Sys->unk_000[5]) {
            arg0->routine_0++;
            arg0->timer = 6;
            arg0->unk_020 = Sys->unk_000[5];
        }
        break;
    case 2:
        if (op_dead_check((s32)arg0) == 0) {
            arg0->timer--;
            if (arg0->timer <= 0) {
                arg0->routine_0 = 1;
                temp_a0 = arg0->unk_022;
                if (temp_a0 == Sys->unk_000[5]) {
                    *(struct ge_vec4 *)&arg0->alpha = op_argb_tbl[7];
                } else {
                    *(struct ge_vec4 *)&arg0->alpha = op_argb_tbl[5];
                }
            }
        }
        break;
    case 0x63:
        Push_work(arg0);
        break;
    }
}

extern u8 ge_model_002_y[];
void ge_model_002(PLW *arg0);
void ge_model_002(PLW *arg0) {
    s32 uninit_v0;
    s8 temp_a1;

    temp_a1 = arg0->routine_0;
    switch (temp_a1) {                              /* irregular */
    case 0x0:
        arg0->routine_0 = (s8) (temp_a1 + 1);
        arg0->disp_on = 1;
        arg0->unk_020 = (s8) Sys->unk_000[5];
        arg0->pos3d_x_bits = 0;
        arg0->pos3d_y = *(f32 *)((u8 *)ge_model_002_y + (Sys->unk_000[5] * 4));
        arg0->pos3d_z_bits = 0;
        /* fallthrough */
    case 0x1:
        if ((op_dead_check((s32) arg0) == 0) && (arg0->unk_020 != Sys->unk_000[5])) {
            arg0->routine_0 = (s8) (arg0->routine_0 + 1);
            arg0->timer = 6;
            arg0->unk_020 = (s8) Sys->unk_000[5];
            break;
        }
        break;
    case 0x2:
        if (op_dead_check((s32) arg0) == 0) {
            arg0->timer = (s16) (arg0->timer - 1);
            if (arg0->timer <= 0) {
                arg0->routine_0 = 1;
                arg0->pos3d_y = *(f32 *)((u8 *)ge_model_002_y + (Sys->unk_000[5] * 4));
                break;
            }
        }
        break;
    case 0x63:
        Push_work(arg0);
        break;
    }
}

extern u8 ge_model_003_y[];
void ge_model_003(PLW *arg0);
void ge_model_003(PLW *arg0) {
    s32 uninit_v0;
    s8 temp_a1;
    f32 num;

    temp_a1 = arg0->routine_0;
    switch (temp_a1) {                              /* irregular */
    case 0x0:
        arg0->routine_0 = (s8) (temp_a1 + 1);
        arg0->disp_on = 1;
        arg0->disp_flags = (s32) (arg0->disp_flags | 6);
        arg0->rot_x = 360.0f;
        arg0->rot_y = 360.0f;
        arg0->timer = 0xA;
        num = arg0->rot_x;
        arg0->unk_070 = num / (f32)arg0->timer;
        num = arg0->rot_y;
        arg0->unk_074 = num / (f32)arg0->timer;
        arg0->pos3d_x = 50.0f;
        arg0->pos3d_y = 30.0f;
        arg0->pos3d_z = 150.0f;
        arg0->unk_054 = -70.0f;
        arg0->unk_058 = *(f32 *)((u8 *)ge_model_003_y + (Sys->unk_000[5] * 4));
        arg0->unk_05C = -100.0f;
        arg0->unk_054 = (f32) ((arg0->unk_054 - arg0->pos3d_x) / (f32) arg0->timer);
        arg0->unk_058 = (f32) ((arg0->unk_058 - arg0->pos3d_y) / (f32) arg0->timer);
        arg0->unk_05C = (f32) ((arg0->unk_05C - arg0->pos3d_z) / (f32) arg0->timer);
        /* fallthrough */
    case 0x1:
        if (op_dead_check((s32) arg0) == 0) {
            arg0->timer = (s16) (arg0->timer - 1);
            if (arg0->timer < 0) {
                arg0->routine_0 = (s8) (arg0->routine_0 + 1);
                arg0->rot_y = 0.0f;
                arg0->rot_x = 0.0f;
                arg0->timer2 = 0;
                arg0->pos3d_z = -100.0f;
                break;
            }
            arg0->rot_x = (f32) (arg0->rot_x - arg0->unk_070);
            arg0->rot_y = (f32) (arg0->rot_y - arg0->unk_074);
            arg0->pos3d_x = (f32) (arg0->pos3d_x + arg0->unk_054);
            arg0->pos3d_y = (f32) (arg0->pos3d_y + arg0->unk_058);
            arg0->pos3d_z = (f32) (arg0->pos3d_z + arg0->unk_05C);
            break;
        }
        break;
    case 0x2:
        if (op_dead_check((s32) arg0) == 0) {
            arg0->timer2 = (s16) (arg0->timer2 + 4);
            if ((s16)(arg0->timer2 + 0) > 0x168) {
                arg0->timer2 = 0;
            }
            arg0->rot_x = (f32) (arg0->timer2 * 2);
            arg0->rot_y = (f32) arg0->timer2;
            arg0->pos3d_y = *(f32 *)((u8 *)ge_model_003_y + (Sys->unk_000[5] * 4));
            break;
        }
        break;
    case 0x63:
        Push_work(arg0);
        break;
    }
}

static s32 ex_sel_dead_check(s32 arg0);
static s32 ex_sel_dead_check(s32 arg0) {
    if (Sys->unk_000[4] != 3) {
        M2C_FIELD(arg0, s8 *, 4) = 0x63;
        M2C_FIELD(arg0, s8 *, 2) = 0;
        return 1;
    }
    return 0;
}

static s32 ex_sel_dead_check(s32 arg0);
void ge_model_004(PLW *arg0);
void ge_model_004(PLW *arg0) {
    struct ge_vec4 { f32 x,y,z,w; };
    extern struct ge_vec4 op_argb_tbl[];
    s8 temp_a0, temp_a1;
    temp_a1 = arg0->routine_0;
    switch (temp_a1) {
    case 0:
        arg0->routine_0 = temp_a1 + 1;
        arg0->disp_on = 1;
        arg0->unk_020 = mc_id;
        temp_a0 = arg0->unk_022;
        if (temp_a0 == mc_id) {
            *(struct ge_vec4 *)&arg0->alpha = op_argb_tbl[7];
        } else {
            *(struct ge_vec4 *)&arg0->alpha = op_argb_tbl[5];
        }
    case 1:
        if (ex_sel_dead_check((s32)arg0) == 0 && arg0->unk_020 != mc_id) {
            arg0->routine_0++;
            arg0->timer = 6;
            arg0->unk_020 = mc_id;
        }
        break;
    case 2:
        if (ex_sel_dead_check((s32)arg0) == 0) {
            arg0->timer--;
            if (arg0->timer <= 0) {
                arg0->routine_0 = 1;
                temp_a0 = arg0->unk_022;
                if (temp_a0 == mc_id) {
                    *(struct ge_vec4 *)&arg0->alpha = op_argb_tbl[7];
                } else {
                    *(struct ge_vec4 *)&arg0->alpha = op_argb_tbl[5];
                }
            }
        }
        break;
    case 0x63:
        Push_work(arg0);
        break;
    }
}

extern f32 ge_model_005_y[2];
void ge_model_005(PLW *arg0);
void ge_model_005(PLW *arg0) {
    s32 uninit_v0;
    s8 temp_a1;

    temp_a1 = arg0->routine_0;
    switch (temp_a1) {                              /* irregular */
    case 0x0:
        arg0->routine_0 = (s8) (temp_a1 + 1);
        arg0->disp_on = 1;
        arg0->unk_020 = (s8) mc_id;
        arg0->pos3d_y = ge_model_005_y[mc_id];
        /* fallthrough */
    case 0x1:
        if ((ex_sel_dead_check((s32) arg0) == 0) && (arg0->unk_020 != mc_id)) {
            arg0->routine_0 = (s8) (arg0->routine_0 + 1);
            arg0->timer = 6;
            arg0->unk_020 = (s8) mc_id;
            break;
        }
        break;
    case 0x2:
        if (ex_sel_dead_check((s32) arg0) == 0) {
            arg0->timer = (s16) (arg0->timer - 1);
            if (arg0->timer <= 0) {
                arg0->routine_0 = 1;
                arg0->pos3d_y = ge_model_005_y[mc_id];
                break;
            }
        }
        break;
    case 0x63:
        Push_work(arg0);
        break;
    }
}

extern f32 ge_model_006_y[2];
void ge_model_006(PLW *arg0);
void ge_model_006(PLW *arg0) {
    s32 uninit_v0;
    s8 temp_a1;
    f32 num;

    temp_a1 = arg0->routine_0;
    switch (temp_a1) {                              /* irregular */
    case 0x0:
        arg0->routine_0 = (s8) (temp_a1 + 1);
        arg0->disp_on = 1;
        arg0->disp_flags = (s32) (arg0->disp_flags | 6);
        arg0->rot_x = 360.0f;
        arg0->rot_y = 360.0f;
        arg0->timer = 0xA;
        num = arg0->rot_x;
        arg0->unk_070 = num / (f32)arg0->timer;
        num = arg0->rot_y;
        arg0->unk_074 = num / (f32)arg0->timer;
        arg0->pos3d_x = 50.0f;
        arg0->pos3d_y = 30.0f;
        arg0->pos3d_z = 150.0f;
        arg0->unk_054 = -6.5f;
        arg0->unk_058 = ge_model_006_y[mc_id];
        arg0->unk_05C = -13.0f;
        arg0->unk_054 = (f32) ((arg0->unk_054 - arg0->pos3d_x) / (f32) arg0->timer);
        arg0->unk_058 = (f32) ((arg0->unk_058 - arg0->pos3d_y) / (f32) arg0->timer);
        arg0->unk_05C = (f32) ((arg0->unk_05C - arg0->pos3d_z) / (f32) arg0->timer);
        /* fallthrough */
    case 0x1:
        if (ex_sel_dead_check((s32) arg0) == 0) {
            arg0->timer = (s16) (arg0->timer - 1);
            if (arg0->timer < 0) {
                arg0->routine_0 = (s8) (arg0->routine_0 + 1);
                arg0->rot_y = 0.0f;
                arg0->rot_x = 0.0f;
                arg0->timer2 = 0;
                arg0->pos3d_z = -13.0f;
                break;
            }
            arg0->rot_x = (f32) (arg0->rot_x - arg0->unk_070);
            arg0->rot_y = (f32) (arg0->rot_y - arg0->unk_074);
            arg0->pos3d_x = (f32) (arg0->pos3d_x + arg0->unk_054);
            arg0->pos3d_y = (f32) (arg0->pos3d_y + arg0->unk_058);
            arg0->pos3d_z = (f32) (arg0->pos3d_z + arg0->unk_05C);
            break;
        }
        break;
    case 0x2:
        if (ex_sel_dead_check((s32) arg0) == 0) {
            arg0->timer2 = (s16) (arg0->timer2 + 4);
            if ((s16)(arg0->timer2 + 0) > 0x168) {
                arg0->timer2 = 0;
            }
            arg0->rot_x = (f32) (arg0->timer2 * 2);
            arg0->rot_y = (f32) arg0->timer2;
            arg0->pos3d_y = ge_model_006_y[mc_id];
            break;
        }
        break;
    case 0x63:
        Push_work(arg0);
        break;
    }
}

void ge_model_007();
void ge_model_007(s32 a0) {
    struct { s8 p[0x2]; s8 v; } *fa_a0_2;
    struct { s8 p[0x4]; s8 v; } *fa_a0_4;
    s8 temp_a1;

    fa_a0_4 = (void *)a0;
    fa_a0_2 = (void *)a0;
    temp_a1 = fa_a0_4->v;
    switch (temp_a1) {                              /* irregular */
    case 0x0:
        fa_a0_4->v = (s8) (temp_a1 + 1);
        fa_a0_2->v = 1;
        /* fallthrough */
    case 0x1:
        ex_sel_dead_check(a0);
        break;
    case 0x63:
        Push_work();
        break;
    }
}

static s32 edit_dead_check(s32 arg0);
static s32 edit_dead_check(s32 arg0) {
    s8 temp_v1;

    if (op_dead_check(arg0) != 0) {
        return 1;
    }
    temp_v1 = Sys->unk_000[4];
    if (temp_v1 == M2C_FIELD(arg0, s8 *, 0x98) || temp_v1 == M2C_FIELD(arg0, s8 *, 0x9C)) {
        M2C_FIELD(arg0, s8 *, 4) = 0x63;
        M2C_FIELD(arg0, s8 *, 2) = 0;
        return 1;
    }
    return 0;
}

static s32 edit_dead_check(s32 arg0);
void ge_model_008();
void ge_model_008(s32 a0) {
    struct { s8 p[0x2]; s8 v; } *fa_a0_2;
    struct { s8 p[0x4]; s8 v; } *fa_a0_4;
    s8 temp_a1;

    fa_a0_4 = (void *)a0;
    fa_a0_2 = (void *)a0;
    temp_a1 = fa_a0_4->v;
    switch (temp_a1) {                              /* irregular */
    case 0x0:
        fa_a0_4->v = (s8) (temp_a1 + 1);
        fa_a0_2->v = 1;
        /* fallthrough */
    case 0x1:
        edit_dead_check(a0);
        break;
    case 0x63:
        Push_work();
        break;
    }
}

static void ge_model_009_flash(PLW *arg0);
static M2C_UNK ge_model_009_sub(PLW *wk); /* D16: called with the ge_model_009 PLW *; a1-a3 written before use */
void ge_model_009(PLW *arg0);
void ge_model_009(PLW *arg0) {
    s32 uninit_v0;
    s8 temp_a1;

    temp_a1 = arg0->routine_0;
    switch (temp_a1) {                              /* irregular */
    case 0x0:
        arg0->routine_0 = (s8) (temp_a1 + 1);
        arg0->disp_on = 1;
        arg0->unk_020 = (s8) ge_no;
        arg0->disp_flags = (s32) (arg0->disp_flags | 0x30);
        arg0->scale_x = 1.0f;
        arg0->alpha = 1.0f;
        arg0->vel_y = 0;
        if ((u8)arg0->unk_08F == 0) {
            arg0->scale_y = 0.95f;
        } else {
            arg0->scale_y = 1.0f;
        }
        arg0->scale_z = 1.0f;
        ge_model_009_sub(arg0);
        /* fallthrough */
    case 0x1:
        if (edit_dead_check((s32) arg0) == 0) {
            if (arg0->unk_020 != ge_no) {
                arg0->routine_0 = (s8) (arg0->routine_0 + 1);
                arg0->timer = 6;
                arg0->unk_020 = (s8) ge_no;
                break;
            }
            ge_model_009_flash(arg0);
            break;
        }
        break;
    case 0x2:
        if (edit_dead_check((s32) arg0) == 0) {
            arg0->timer = (s16) (arg0->timer - 1);
            if (arg0->timer <= 0) {
                arg0->routine_0 = 1;
                ge_model_009_sub(arg0);
                break;
            }
        }
        break;
    case 0x63:
        Push_work(arg0);
        break;
    }
}

extern u8 model_work[];
extern M2C_UNK ge_018_ge;
extern f32 ge_model_009_pos[3][13][2];
static M2C_UNK ge_model_009_sub(PLW *wk) {
    u8 k; s8 t; s32 n;
    k = wk->unk_08F;
    if (ge_no >= ((s8 *)&ge_018_ge)[k]) { t = ge_no - (((s8 *)&ge_018_ge)[k] - 1); } else { t = 0; }
    n = (s8)t;
    if (n != 0) {
        if (wk->vel_x != 0x11) {
            wk->vel_x = 0x11;
            wk->model_id = wk->vel_x;
            M2C_FIELD(wk, u8 **, 0x2C) = model_work + 0x40;
        }
        if ((s8)n == 1) {
            wk->scale_x_bits = 0x3F266666;
            wk->scale_y_bits = 0x3FC00000;
        } else {
            wk->scale_x_bits = 0x3F800000;
            wk->scale_y_bits = 0x3F800000;
        }
        wk->pos3d_z_bits = 0;
    } else {
        switch (k) {
        case 0:
        case 1:
            if (wk->vel_x != 0x17) {
                wk->vel_x = 0x17;
                wk->model_id = wk->vel_x;
                M2C_FIELD(wk, u8 **, 0x2C) = model_work + 0x40;
            }
            wk->pos3d_z_bits = 0xC2E2CCCD;
            break;
        case 2:
            if (wk->vel_x != 0x25) {
                wk->vel_x = 0x25;
                wk->model_id = wk->vel_x;
                M2C_FIELD(wk, u8 **, 0x2C) = model_work + 0x40;
            }
            wk->pos3d_z_bits = 0xC2E20000;
            break;
        }
        wk->scale_x_bits = 0x3F800000;
        if ((u8)wk->unk_08F == 0) {
            wk->scale_y_bits = 0x3F733333;
        } else {
            wk->scale_y_bits = 0x3F800000;
        }
        wk->alpha_bits = 0x3F800000;
    }
    wk->pos3d_x = ge_model_009_pos[(u8)wk->unk_08F][ge_no][0];
    wk->pos3d_y = ge_model_009_pos[(u8)wk->unk_08F][ge_no][1];
}

f32 flSin(f32);
extern s8 dec09_tbl[3];
extern M2C_UNK ge_018_ge;
static void ge_model_009_flash(PLW *arg0) {
    s32 max;
    s32 vel;

    if (ge_no >= ((s8 *)&ge_018_ge)[(u8)arg0->unk_08F]) {
        arg0->vel_y += 1;
        if (Sys->unk_000[4] != dec09_tbl[(u8)arg0->unk_08F]) {
            max = 0xA;
        } else {
            max = 0x1E;
        }
        vel = arg0->vel_y;
        if (vel >= max) {
            arg0->vel_y = 0;
            return;
        }
        arg0->alpha = flSin((3.1415927f * ((180.0f / (f32)max) * (f32)vel)) / 180.0f);
        return;
    }
    arg0->vel_y = 0;
}

extern f32 ge_model_010_xz[3][2];
extern f32 ge_model_010_y[3][13];
void ge_model_010(PLW *arg0);
void ge_model_010(PLW *arg0) {
    f32 num;
    s32 var_v0;
    s8 temp_a2;
    u8 temp_v0;

    temp_a2 = arg0->routine_0;
    switch (temp_a2) {                              /* switch 1; irregular */
    case 0x0:                                       /* switch 1 */
        arg0->routine_0 = (s8) (temp_a2 + 1);
        arg0->disp_on = 1;
        arg0->disp_flags = (s32) (arg0->disp_flags | 6);
        switch ((u8)arg0->unk_08F) {
        case 0:
            arg0->disp_flags |= 0x10;
            arg0->scale_x = 0.95f;
            arg0->scale_y = 0.95f;
            break;
        case 1:
            arg0->disp_flags |= 0x10;
            arg0->scale_x = 0.8f;
            arg0->scale_y = 0.8f;
            break;
        case 2:
            arg0->scale_x = 1.0f;
            arg0->scale_y = 1.0f;
            break;
        }
        arg0->rot_x = 360.0f;
        arg0->rot_y = 360.0f;
        arg0->timer = 0xA;
        num = arg0->rot_x;
        arg0->unk_070 = num / (f32)arg0->timer;
        num = arg0->rot_y;
        arg0->unk_074 = num / (f32)arg0->timer;
        arg0->pos3d_x = 50.0f;
        arg0->pos3d_y = 30.0f;
        arg0->pos3d_z = 150.0f;
        arg0->unk_054 = ge_model_010_xz[(u8)arg0->unk_08F][0];
        arg0->unk_058 = ge_model_010_y[(u8)arg0->unk_08F][ge_no];
        arg0->unk_05C = ge_model_010_xz[(u8)arg0->unk_08F][1];
        arg0->unk_054 = (f32) ((arg0->unk_054 - arg0->pos3d_x) / (f32) arg0->timer);
        arg0->unk_058 = (f32) ((arg0->unk_058 - arg0->pos3d_y) / (f32) arg0->timer);
        arg0->unk_05C = (f32) ((arg0->unk_05C - arg0->pos3d_z) / (f32) arg0->timer);
        /* fallthrough */
    case 0x1:                                       /* switch 1 */
        if (edit_dead_check((s32) arg0) == 0) {
            arg0->timer = (s16) (arg0->timer - 1);
            if (arg0->timer < 0) {
                arg0->routine_0 = (s8) (arg0->routine_0 + 1);
                arg0->rot_y = 0.0f;
                arg0->rot_x = 0.0f;
                arg0->timer2 = 0;
                break;
            }
            arg0->rot_x = (f32) (arg0->rot_x - arg0->unk_070);
            arg0->rot_y = (f32) (arg0->rot_y - arg0->unk_074);
            arg0->pos3d_x = (f32) (arg0->pos3d_x + arg0->unk_054);
            arg0->pos3d_y = (f32) (arg0->pos3d_y + arg0->unk_058);
            arg0->pos3d_z = (f32) (arg0->pos3d_z + arg0->unk_05C);
            break;
        }
        break;
    case 0x2:                                       /* switch 1 */
        if (edit_dead_check((s32) arg0) == 0) {
            arg0->timer2 = (s16) (arg0->timer2 + 4);
            if ((s16)(arg0->timer2 + 0) > 0x168) {
                arg0->timer2 = 0;
            }
            arg0->rot_x = (f32) (arg0->timer2 * 2);
            arg0->rot_y = (f32) arg0->timer2;
            arg0->pos3d_y = ge_model_010_y[(u8)arg0->unk_08F][ge_no];
            break;
        }
        break;
    case 0x63:                                      /* switch 1 */
        Push_work(arg0);
        break;
    }
}

void op_item_flash_sub(PLW *);
void ge_model_011(PLW *arg0);
void ge_model_011(PLW *arg0) {
    struct ge_vec4 { f32 x,y,z,w; };
    extern struct ge_vec4 op_argb_tbl[];
    s8 temp_a1;

    temp_a1 = arg0->routine_0;
    switch (temp_a1) {
    case 0:
        arg0->routine_0 = temp_a1 + 1;
        arg0->disp_on = 1;
        arg0->unk_020 = ge_no;
        arg0->routine_1 = 0;
        if (arg0->unk_022 == ge_no) {
            *(struct ge_vec4 *)&arg0->alpha = op_argb_tbl[7];
        } else {
            *(struct ge_vec4 *)&arg0->alpha = op_argb_tbl[5];
        }
        switch ((u8)arg0->unk_08F) {
        case 0:
            if (arg0->unk_022 == 9) {
                arg0->pos3d_x_bits = 0x4108A3D7;
            }
            break;
        case 1:
            if (arg0->unk_022 == 8) {
                arg0->pos3d_x_bits = 0x4108A3D7;
            }
            break;
        case 2:
            if (arg0->unk_022 == 0xC) {
                arg0->pos3d_x_bits = 0x4108A3D7;
            }
            break;
        }
    case 1:
        if (edit_dead_check((s32)arg0) == 0) {
            if (arg0->unk_020 != ge_no) {
                arg0->routine_0++;
                arg0->timer = 6;
                arg0->unk_020 = ge_no;
            } else if ((u8)arg0->unk_08F == 0) {
                if (arg0->unk_022 == ge_no) {
                    if (ge_gauge[mc_id] == arg0->unk_022) {
                        op_item_flash_sub(arg0);
                    } else {
                        *(struct ge_vec4 *)&arg0->alpha = op_argb_tbl[7];
                    }
                } else if (ge_gauge[mc_id] == arg0->unk_022) {
                    *(struct ge_vec4 *)&arg0->alpha = op_argb_tbl[8];
                } else {
                    *(struct ge_vec4 *)&arg0->alpha = op_argb_tbl[5];
                }
            }
        }
        break;
    case 2:
        if (edit_dead_check((s32)arg0) == 0) {
            arg0->timer--;
            if (arg0->timer <= 0) {
                arg0->routine_0 = 1;
                if ((u8)arg0->unk_08F == 0) {
                    if (arg0->unk_022 == ge_no) {
                        if (ge_gauge[mc_id] == arg0->unk_022) {
                            op_item_flash_sub(arg0);
                        } else {
                            *(struct ge_vec4 *)&arg0->alpha = op_argb_tbl[7];
                        }
                    } else if (ge_gauge[mc_id] == arg0->unk_022) {
                        *(struct ge_vec4 *)&arg0->alpha = op_argb_tbl[8];
                    } else {
                        *(struct ge_vec4 *)&arg0->alpha = op_argb_tbl[5];
                    }
                } else if (arg0->unk_022 == ge_no) {
                    *(struct ge_vec4 *)&arg0->alpha = op_argb_tbl[7];
                } else {
                    *(struct ge_vec4 *)&arg0->alpha = op_argb_tbl[5];
                }
            }
        }
        break;
    case 0x63:
        Push_work(arg0);
        break;
    }
}

struct ge_vec4 { f32 x,y,z,w; };
extern struct ge_vec4 op_argb_tbl[];
static void ge_model_012_sub(PLW *arg0);
static void ge_model_012_sub(PLW *arg0) {
    if (arg0->unk_022 == ge_no) {
        if (arg0->unk_020 == ge_sys0_buff[mc_id][ge_no]) {
            op_item_flash_sub(arg0);
            return;
        }
        *(struct ge_vec4 *)&arg0->alpha = op_argb_tbl[7];
    } else if (arg0->unk_020 == ge_sys0_buff[mc_id][arg0->unk_022]) {
        *(struct ge_vec4 *)&arg0->alpha = op_argb_tbl[8];
    } else {
        *(struct ge_vec4 *)&arg0->alpha = op_argb_tbl[5];
    }
}

static void ge_model_012_sub(PLW *arg0);
void ge_model_012(PLW *arg0);
void ge_model_012(PLW *arg0) {
    s32 uninit_v0;
    s8 temp_a1;

    temp_a1 = arg0->routine_0;
    switch (temp_a1) {                              /* irregular */
    case 0x0:
        arg0->routine_0 = (s8) (temp_a1 + 1);
        arg0->disp_on = 1;
        arg0->unk_021 = (s8) ge_no;
        arg0->routine_1 = 0;
        arg0->timer2 = 0;
        /* fallthrough */
    case 0x1:
        if (edit_dead_check((s32) arg0) == 0) {
            if ((u8) arg0->unk_021 != (u8) ge_no) {
                arg0->routine_0 = (s8) (arg0->routine_0 + 1);
                arg0->timer = 6;
                arg0->unk_021 = (s8) ge_no;
                break;
            }
            ge_model_012_sub(arg0);
            break;
        }
        break;
    case 0x2:
        if (edit_dead_check((s32) arg0) == 0) {
            arg0->timer = (s16) (arg0->timer - 1);
            if (arg0->timer <= 0) {
                arg0->routine_0 = 1;
                arg0->routine_1 = 0;
                ge_model_012_sub(arg0);
                break;
            }
        }
        break;
    case 0x63:
        Push_work(arg0);
        break;
    }
}

static void ge_model_013_sub(PLW *arg0);
static void ge_model_013_sub(PLW *arg0) {
    if (arg0->unk_022 == ge_no) {
        if (arg0->unk_020 == ge_sys1_buff[mc_id][ge_no]) {
            op_item_flash_sub(arg0);
            return;
        }
        *(struct ge_vec4 *)&arg0->alpha = op_argb_tbl[7];
    } else if (arg0->unk_020 == ge_sys1_buff[mc_id][arg0->unk_022]) {
        *(struct ge_vec4 *)&arg0->alpha = op_argb_tbl[8];
    } else {
        *(struct ge_vec4 *)&arg0->alpha = op_argb_tbl[5];
    }
}

static void ge_model_013_sub(PLW *arg0);
void ge_model_013(PLW *arg0);
void ge_model_013(PLW *arg0) {
    s32 uninit_v0;
    s8 temp_a1;

    temp_a1 = arg0->routine_0;
    switch (temp_a1) {                              /* irregular */
    case 0x0:
        arg0->routine_0 = (s8) (temp_a1 + 1);
        arg0->disp_on = 1;
        arg0->unk_021 = (s8) ge_no;
        arg0->routine_1 = 0;
        arg0->timer2 = 0;
        /* fallthrough */
    case 0x1:
        if (edit_dead_check((s32) arg0) == 0) {
            if ((u8) arg0->unk_021 != (u8) ge_no) {
                arg0->routine_0 = (s8) (arg0->routine_0 + 1);
                arg0->timer = 6;
                arg0->unk_021 = (s8) ge_no;
                break;
            }
            ge_model_013_sub(arg0);
            break;
        }
        break;
    case 0x2:
        if (edit_dead_check((s32) arg0) == 0) {
            arg0->timer = (s16) (arg0->timer - 1);
            if (arg0->timer <= 0) {
                arg0->routine_0 = 1;
                arg0->routine_1 = 0;
                ge_model_013_sub(arg0);
                break;
            }
        }
        break;
    case 0x63:
        Push_work(arg0);
        break;
    }
}

void ge_model_014(PLW *arg0);
void ge_model_014(PLW *arg0) {
    s32 uninit_v0;
    s8 temp_a1;

    temp_a1 = arg0->routine_0;
    switch (temp_a1) {                              /* irregular */
    case 0x0:
        arg0->routine_0 = (s8) (temp_a1 + 1);
        arg0->disp_on = 1;
        arg0->unk_021 = (s8) ge_no;
        arg0->disp_flags = (s32) (arg0->disp_flags | 0x10);
        arg0->scale_x_bits = 0x3F800000;
        arg0->scale_y = 0.0f;
        arg0->scale_z_bits = 0x3F800000;
        /* fallthrough */
    case 0x1:
        if ((edit_dead_check((s32) arg0) == 0) && (ge_sys1_buff[mc_id][arg0->unk_022] == 0)) {
            arg0->routine_0 = (s8) (arg0->routine_0 + 1);
            arg0->timer = 0xA;
            arg0->unk_058 = (f32) (1.0f / (f32) arg0->timer);
            break;
        }
        break;
    case 0x2:
        if (edit_dead_check((s32) arg0) == 0) {
            arg0->timer = (s16) (arg0->timer - 1);
            if (arg0->timer < 0) {
                arg0->routine_0 = (s8) (arg0->routine_0 + 1);
                break;
            }
            arg0->scale_y = (f32) (arg0->scale_y + arg0->unk_058);
            break;
        }
        break;
    case 0x3:
        if ((edit_dead_check((s32) arg0) == 0) && (ge_sys1_buff[mc_id][arg0->unk_022] != 0)) {
            arg0->routine_0 = (s8) (arg0->routine_0 + 1);
            arg0->timer = 0xA;
            arg0->unk_058 = (f32) (-1.0f / (f32) arg0->timer);
            break;
        }
        break;
    case 0x4:
        if (edit_dead_check((s32) arg0) == 0) {
            arg0->timer = (s16) (arg0->timer - 1);
            if (arg0->timer < 0) {
                arg0->routine_0 = 1;
                break;
            }
            arg0->scale_y = (f32) (arg0->scale_y + arg0->unk_058);
            break;
        }
        break;
    case 0x63:
        Push_work(arg0);
        break;
    }
}

void ge_model_015(PLW *arg0);
void ge_model_015(PLW *arg0) {
    s8 temp_a0, temp_a1;
    temp_a1 = arg0->routine_0;
    switch (temp_a1) {
    case 0:
        arg0->routine_0 = temp_a1 + 1;
        arg0->disp_on = 1;
        arg0->unk_020 = ge_no;
        temp_a0 = arg0->unk_022;
        if (temp_a0 == ge_no) {
            *(struct ge_vec4 *)&arg0->alpha = op_argb_tbl[7];
        } else if (ge_gauge[mc_id] == temp_a0) {
            *(struct ge_vec4 *)&arg0->alpha = op_argb_tbl[13];
        } else {
            *(struct ge_vec4 *)&arg0->alpha = op_argb_tbl[5];
        }
    case 1:
        if (edit_dead_check((s32)arg0) == 0 && arg0->unk_020 != ge_no) {
            arg0->routine_0++;
            arg0->timer = 6;
            arg0->unk_020 = ge_no;
        }
        break;
    case 2:
        if (edit_dead_check((s32)arg0) == 0) {
            arg0->timer--;
            if (arg0->timer <= 0) {
                arg0->routine_0 = 1;
                temp_a0 = arg0->unk_022;
                if (temp_a0 == ge_no) {
                    *(struct ge_vec4 *)&arg0->alpha = op_argb_tbl[7];
                } else if (ge_gauge[mc_id] == temp_a0) {
                    *(struct ge_vec4 *)&arg0->alpha = op_argb_tbl[13];
                } else {
                    *(struct ge_vec4 *)&arg0->alpha = op_argb_tbl[5];
                }
            }
        }
        break;
    case 0x63:
        Push_work(arg0);
        break;
    }
}

static void ge_model_017_sub(void *arg0);
void ge_model_016(PLW *arg0);
void ge_model_016(PLW *arg0) {
    s32 uninit_v0;
    s8 var_a1;

    var_a1 = arg0->routine_0;
    switch (var_a1) {                               /* irregular */
    case 0x0:
        arg0->routine_0 = (s8) (var_a1 + 1);
        arg0->disp_on = 0;
        arg0->unk_020 = (s8) ge_no;
        if (arg0->unk_022 == ge_no) {
            arg0->disp_on = 1;
        } else {
            arg0->disp_on = 0;
        }
        arg0->timer2 = 0;
        /* fallthrough */
    case 0x1:
        if (edit_dead_check((s32) arg0) == 0) {
            if (arg0->unk_020 != ge_no) {
                arg0->routine_0 = (s8) (arg0->routine_0 + 1);
                arg0->timer = 6;
                arg0->unk_020 = (s8) ge_no;
            }
            if (arg0->unk_023 == 0x11) {
                ge_model_017_sub(arg0);
                break;
            }
        } else {
            break;
        }
        break;
    case 0x2:
        if (edit_dead_check((s32) arg0) == 0) {
            arg0->timer = (s16) (arg0->timer - 1);
            if (arg0->timer <= 0) {
                var_a1 = 1;
                arg0->routine_0 = 1;
                if (arg0->unk_022 == ge_no) {
                    arg0->disp_on = 1;
                } else {
                    arg0->disp_on = 0;
                }
            }
            if (arg0->unk_023 == 0x11) {
                ge_model_017_sub(arg0);
                break;
            }
        }
        break;
    case 0x63:
        Push_work(arg0);
        break;
    }
}

extern u8 model_work[];
s64 stg_mdlmove_calc(M2C_UNK *, M2C_UNK, s16, M2C_UNK);
extern u8 ge_017_chr[];
static void ge_model_017_sub(void *arg0) {
    struct { s8 p[0x1e]; s16 v; } *fa_arg0_1E;
    struct { s8 p[0x88]; s16 v; } *fa_arg0_88;
    s16 temp_v1;
    s32 val;

    fa_arg0_88 = (void *)arg0;
    fa_arg0_1E = (void *)arg0;
    temp_v1 = fa_arg0_1E->v + 1;
    fa_arg0_1E->v = temp_v1;
    if ((s16) temp_v1 >= 0x30) {
        fa_arg0_1E->v = 0;
        return;
    }
    val = (s16) stg_mdlmove_calc((void *)ge_017_chr, 0x30, fa_arg0_1E->v, 6);
    val += M2C_FIELD(arg0, s16 *, 0x90);
    fa_arg0_88->v = val;
    M2C_FIELD(arg0, u8 **, 0x2C) = (u8 *) (model_work + 0x40);
}

extern M2C_UNK ge_018_ge;
void ge_model_018(PLW *arg0);
void ge_model_018(PLW *arg0) {
    s8 temp_a1;

    temp_a1 = arg0->routine_0;
    switch (temp_a1) {                              /* irregular */
    case 0x0:
        arg0->routine_0 = (s8) (temp_a1 + 1);
        arg0->disp_on = 1;
        /* fallthrough */
    case 0x1:
        if (edit_dead_check((s32) arg0) == 0) {
            if (ge_no >= ((s8 *) &ge_018_ge)[(u8) arg0->unk_08F]) {
                *(struct ge_vec4 *)((u8 *)arg0 + 0x60) = op_argb_tbl[7];
                break;
            }
            *(struct ge_vec4 *)((u8 *)arg0 + 0x60) = op_argb_tbl[5];
            break;
        }
        break;
    case 0x63:
        Push_work(arg0);
        break;
    }
}

void arrow_flash_move2(PLW *, s8);
void ge_model_019(PLW *arg0);
void ge_model_019(PLW *arg0) {
    s32 temp_a0;
    s8 temp_a1;
    f32 alpha;
    temp_a1 = arg0->routine_0;
    switch (temp_a1) {
    case 0:
        arg0->routine_0 = temp_a1 + 1;
        arg0->step = 1;
        arg0->disp_on = 1;
        arg0->disp_flags |= 0x20;
        arg0->unk_054 = arg0->pos3d_x;
    case 1:
        if (edit_dead_check((s32)arg0) == 0) {
            if (ge_no >= (temp_a0 = ((s8 *)&ge_018_ge)[(u8)arg0->unk_08F])) {
                alpha = arg0->alpha;
                *(struct ge_vec4 *)&arg0->alpha = op_argb_tbl[7];
                arg0->alpha = alpha;
                if (arg0->vel_x == 0x12) {
                    if (ge_no == temp_a0 + 1) arg0->step = 0;
                    else arg0->step = 1;
                } else if (ge_no == temp_a0 + 2) arg0->step = 0;
                else arg0->step = 1;
            } else {
                alpha = arg0->alpha;
                *(struct ge_vec4 *)&arg0->alpha = op_argb_tbl[5];
                arg0->alpha = alpha;
                arg0->step = 1;
            }
            arrow_flash_move2(arg0, (s8)(arg0->vel_x - 0x12));
        }
        break;
    case 0x63:
        Push_work(arg0);
        break;
    }
}

typedef struct { f32 x, y, z; } GV3;
extern char anon_1308[];
extern char anon_1309[];
void ge_model_020(PLW *wk);
void ge_model_020(PLW *wk) {
    char sp20[0x50];
    f32 sp70[4];

    switch (wk->routine_0) {
    case 0:
        wk->routine_0 += 1;
        wk->disp_on = 1;
        *(GV3 *)&wk->unk_070 = *(GV3 *)&wk->pos3d_x;
        wk->pos3d_x = 12.0f;
        wk->timer = 0x1E;
        dm09_dist_calc(sp70, &wk->pos3d_x, &wk->unk_070);
        dm09_sp_calc_us(sp70, &wk->unk_054_bits, &wk->unk_070, wk->timer);
        ge_model_020_sub(wk);
        /* fallthrough */
    case 1:
        if (edit_dead_check((s32)wk) == 0) {
            wk->timer -= 1;
            if (wk->timer < 0) {
                wk->routine_0 += 1;
                return;
            }
            dm09_pos_add(&wk->pos3d_x, &wk->unk_054_bits, &wk->unk_070);
        }
        break;
    case 2:
        if (edit_dead_check((s32)wk) == 0) {
            ge_model_020_sub(wk);
            nfSetSize(1.2f);
            nfSetColor(0x21);
            nfDisp(anon_1308, 470.0f, 336.0f, 11.0f);
            sprintf(sp20, anon_1309, 0xFA0);
            nfDisp(sp20, 490.0f, 336.0f, 11.0f);
            sprintf(sp20, anon_1309, ge_money[mc_id]);
            if (ge_money[mc_id] > 0xFA0) {
                nfSetColor(0x22);
            }
            nfDisp(sp20, 410.0f, 336.0f, 11.0f);
        }
        break;
    case 99:
        Push_work();
        break;
    }
}

static void ge_model_020_sub(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x64) = 0x3F800000;
    M2C_FIELD(arg0, s32 *, 0x68) = 0x3F48B439;
    M2C_FIELD(arg0, s32 *, 0x6C) = 0;
}

extern char **ge_mes_tbl[3][13];
extern s16 *ge_money_adrs[3];
extern char anon_1333[];
static void ge_mes_disp(s8 arg0) {
    char buf[0x80];
    s8 i;

    nfSetColor(0);
    nfSetSize(1.0f);
    strcpy(buf, ge_mes_tbl[arg0][ge_no][0]);
    nfDisp(buf, (f32) (0x140 - (strlen(buf) >> 1) * 10), 368.0f, 11.91f);
    switch (Sys->unk_000[4]) {
    case 1:
        if (ge_no >= 7) {
            return;
        }
        i = 0;
        break;
    case 3:
        if (ge_no >= 6) {
            return;
        }
        i = 1;
        break;
    case 5:
        if (ge_no >= 10) {
            return;
        }
        i = 2;
        break;
    default:
        return;
    }
    sprintf(buf, anon_1309, ge_money_adrs[i][ge_no]);
    nfDisp(buf, (f32) (0x118 - (strlen(buf) >> 1) * 10), 396.0f, 11.91f);
    nfDisp(anon_1333, (f32) (0x118 - (strlen(buf) >> 1) * 10), 396.0f, 11.91f);
}

PLW *Pull_work(s32 parent, s32 kind, s32 mode);
typedef struct { s32 id; s8 b4; s8 b5; s8 b6; s8 b7; } GeMenuSetTbl;
extern GeMenuSetTbl menu_set00_tbl1[];
extern GeMenuSetTbl menu_set00_tbl2[];
extern u8 model_work[];
void gr_menu_set00(void) {
    struct ge_vec3 { f32 x, y, z; };
    extern struct ge_vec3 ge_pos_tbl[];
    PLW *w;
    u32 i;
    GeMenuSetTbl *t;

    t = menu_set00_tbl1;
    i = 0;
    goto l1_t;
l1_b:
    if ((w = (PLW *)Pull_work(0, 5, 0)) == 0) {
        return;
    }
    w->move = (void (*)(PLW *))gr_edit_move;
    w->disp_on = 0;
    w->vel_x = t->id;
    w->model_id = w->vel_x;
    w->model = model_work + 0x40;
    w->unk_023 = t->b4;
    if (w->vel_x == 2) {
        *(struct ge_vec3 *)&w->pos3d_x = ge_pos_tbl[5];
    } else {
        *(struct ge_vec3 *)&w->pos3d_x = ge_pos_tbl[0];
    }
    *(struct ge_vec3 *)&w->rot_x = ge_pos_tbl[1];
    *(struct ge_vec4 *)&w->alpha = op_argb_tbl[t->b5];
    w->disp_flags |= 0x401;
    if (w->alpha != 1.0f) {
        w->disp_flags |= 0x20;
    }
    w->timer = 0;
    w->timer2 = 0;
    t++;
    i++;
    w->unk_022 = 0;
l1_t:
    if (i < 4) goto l1_b;
    t = menu_set00_tbl2;
    i = 0;
    goto l2_t;
l2_b:
    if ((w = (PLW *)Pull_work(0, 5, 0)) == 0) {
        return;
    }
    w->move = (void (*)(PLW *))gr_edit_move;
    w->disp_flags = 0x401;
    w->disp_on = 0;
    w->vel_x = t->id;
    w->unk_022 = t->b4;
    w->model_id = w->vel_x;
    w->model = model_work + 0x40;
    w->unk_023 = 1;
    *(struct ge_vec3 *)&w->pos3d_x = ge_pos_tbl[0];
    *(struct ge_vec3 *)&w->rot_x = ge_pos_tbl[1];
    if (w->unk_022 == Sys->unk_000[5]) {
        *(struct ge_vec4 *)&w->alpha = op_argb_tbl[7];
    } else {
        *(struct ge_vec4 *)&w->alpha = op_argb_tbl[5];
    }
    w->timer = 0;
    t++;
    i++;
    w->timer2 = 0;
l2_t:
    if (i < 4) goto l2_b;
    if (ge_fire == 0) {
        sel_item00_set();
        ge_fire = 1;
    }
}


extern GeMenuSetTbl menu_set01_tbl1[];
extern GeMenuSetTbl menu_set01_tbl2[];
extern u8 model_work[];
void gr_menu_set01(void) {
    struct ge_vec3 { f32 x, y, z; };
    extern struct ge_vec3 ge_pos_tbl[];
    PLW *w;
    u32 i;
    GeMenuSetTbl *t;

    t = menu_set01_tbl1;
    i = 0;
    goto l1_t;
l1_b:
    if ((w = (PLW *)Pull_work(0, 5, 0)) == 0) {
        return;
    }
    w->move = (void (*)(PLW *))gr_edit_move;
    w->disp_on = 0;
    w->vel_x = t->id;
    w->model_id = w->vel_x;
    w->model = model_work + 0x40;
    w->unk_023 = t->b4;
    *(struct ge_vec3 *)&w->pos3d_x = ge_pos_tbl[t->b6];
    *(struct ge_vec3 *)&w->rot_x = ge_pos_tbl[1];
    *(struct ge_vec4 *)&w->alpha = op_argb_tbl[t->b5];
    w->disp_flags |= 0x401;
    w->timer = 0;
    w->timer2 = 0;
    t++;
    i++;
    w->unk_022 = 0;
l1_t:
    if (i < 4) goto l1_b;
    t = menu_set01_tbl2;
    i = 0;
    goto l2_t;
l2_b:
    if ((w = (PLW *)Pull_work(0, 5, 0)) == 0) {
        return;
    }
    w->move = (void (*)(PLW *))gr_edit_move;
    w->disp_flags = 0x401;
    w->disp_on = 0;
    w->vel_x = t->id;
    w->unk_022 = t->b4;
    w->model_id = w->vel_x;
    w->model = model_work + 0x40;
    w->unk_023 = 4;
    *(struct ge_vec3 *)&w->pos3d_x = ge_pos_tbl[0];
    *(struct ge_vec3 *)&w->rot_x = ge_pos_tbl[1];
    if (w->unk_022 == Sys->unk_000[5]) {
        *(struct ge_vec4 *)&w->alpha = op_argb_tbl[7];
    } else {
        *(struct ge_vec4 *)&w->alpha = op_argb_tbl[5];
    }
    w->timer = 0;
    t++;
    i++;
    w->timer2 = 0;
l2_t:
    if (i < 2) goto l2_b;
}


PLW *Pull_work(s32 parent, s32 kind, s32 mode);
static M2C_UNK gr_menu_set02(void) {
    struct ge_vec3 { f32 x, y, z; };
    struct ge_menu_ent { s32 id; s8 b4; s8 b5; s8 pad[2]; };
    extern struct ge_vec3 ge_pos_tbl[];
    extern struct ge_menu_ent menu_set02_tbl1[];
    extern struct ge_menu_ent menu_set02_tbl2[];
    extern struct ge_menu_ent menu_set02_tbl3[];
    struct ge_menu_ent *t2;
    struct ge_menu_ent *t3;
    PLW *wk;
    u32 i;
    u32 j;
    u32 k;

    i = 0;
    goto l1_t;
l1_b:
    wk = Pull_work(0, 5, 0);
    if (wk == 0) return;
    wk->move = (void (*)(PLW *))gr_edit_move;
    wk->disp_on = 0;
    wk->vel_x = menu_set02_tbl1[i].id;
    wk->model_id = *(s16 *)&wk->vel_x;
    wk->model = model_work + 0x40;
    wk->unk_023 = menu_set02_tbl1[i].b4;
    switch (wk->vel_x) {
    case 1:
        *(struct ge_vec3 *)&wk->pos3d_x = ge_pos_tbl[12];
        break;
    case 15:
        *(struct ge_vec3 *)&wk->pos3d_x = ge_pos_tbl[13];
        break;
    case 23:
        *(struct ge_vec3 *)&wk->pos3d_x = ge_pos_tbl[10];
        break;
    case 26:
        *(struct ge_vec3 *)&wk->pos3d_x = ge_pos_tbl[11];
        break;
    default:
        *(struct ge_vec3 *)&wk->pos3d_x = ge_pos_tbl[0];
        break;
    }
    *(struct ge_vec3 *)&wk->rot_x = ge_pos_tbl[1];
    *(struct ge_vec4 *)&wk->alpha = op_argb_tbl[menu_set02_tbl1[i].b5];
    wk->disp_flags |= 0x401;
    if (wk->alpha != 1.0f) {
        wk->disp_flags |= 0x20;
    }
    wk->timer = 0;
    wk->timer2 = 0;
    wk->unk_08F = 0;
    wk->acc_x = 3;
    wk->acc_y = 5;
    i++;
l1_t:
    if (i < 10) goto l1_b;
    t2 = menu_set02_tbl2;
    j = 0;
    goto l2_t;
l2_b:
    wk = Pull_work(0, 5, 0);
    if (wk == 0) return;
    wk->move = (void (*)(PLW *))gr_edit_move;
    wk->disp_flags = 0x401;
    wk->disp_on = 0;
    wk->vel_x = t2->id;
    wk->unk_022 = t2->b4;
    wk->model_id = *(s16 *)&wk->vel_x;
    wk->model = model_work + 0x40;
    wk->unk_023 = 11;
    *(struct ge_vec3 *)&wk->pos3d_x = ge_pos_tbl[0];
    *(struct ge_vec3 *)&wk->rot_x = ge_pos_tbl[1];
    if (wk->unk_022 == ge_gauge[mc_id]) {
        *(struct ge_vec4 *)&wk->alpha = op_argb_tbl[7];
    } else {
        *(struct ge_vec4 *)&wk->alpha = op_argb_tbl[5];
    }
    wk->timer = 0;
    wk->timer2 = 0;
    wk->unk_08F = 0;
    wk->acc_x = 3;
    wk->acc_y = 5;
    t2++;
    j++;
l2_t:
    if (j < 10) goto l2_b;
    t3 = menu_set02_tbl3;
    k = 0;
    goto l3_t;
l3_b:
    wk = Pull_work(0, 5, 0);
    if (wk == 0) return;
    wk->move = (void (*)(PLW *))gr_edit_move;
    wk->disp_flags = 0x401;
    wk->disp_on = 0;
    wk->vel_x = t3->id;
    wk->unk_022 = t3->b5;
    wk->unk_023 = t3->b4;
    wk->model_id = *(s16 *)&wk->vel_x;
    wk->model = model_work + 0x40;
    switch (wk->vel_x) {
    case 74:
        *(struct ge_vec3 *)&wk->pos3d_x = ge_pos_tbl[6];
        break;
    case 75:
        *(struct ge_vec3 *)&wk->pos3d_x = ge_pos_tbl[15];
        break;
    case 76:
        *(struct ge_vec3 *)&wk->pos3d_x = ge_pos_tbl[3];
        break;
    case 77:
        *(struct ge_vec3 *)&wk->pos3d_x = ge_pos_tbl[7];
        break;
    case 78:
        *(struct ge_vec3 *)&wk->pos3d_x = ge_pos_tbl[4];
        break;
    default:
        *(struct ge_vec3 *)&wk->pos3d_x = ge_pos_tbl[0];
        break;
    }
    *(struct ge_vec3 *)&wk->rot_x = ge_pos_tbl[1];
    if (wk->unk_022 == ge_gauge[mc_id]) {
        *(struct ge_vec4 *)&wk->alpha = op_argb_tbl[7];
    } else {
        *(struct ge_vec4 *)&wk->alpha = op_argb_tbl[5];
    }
    wk->timer = 0;
    wk->timer2 = 0;
    wk->unk_08F = 0;
    wk->acc_x = 3;
    wk->acc_y = 5;
    t3++;
    k++;
l3_t:
    if (k < 9) goto l3_b;
}

static M2C_UNK gr_menu_set03(void) {
    struct ge_vec3 { f32 x, y, z; };
    struct ge_menu_ent { s32 id; s8 b4; s8 b5; s8 pad[2]; };
    extern struct ge_vec3 ge_pos_tbl[];
    extern struct ge_menu_ent menu_set03_tbl1[];
    extern struct ge_menu_ent menu_set03_tbl2[];
    extern struct ge_menu_ent menu_set03_tbl3[];
    extern f32 menu_set03_y[];
    struct ge_menu_ent *t2;
    struct ge_menu_ent *t3;
    f32 *y;
    PLW *wk;
    u32 i;
    u32 j;
    u32 k;

    i = 0;
    goto l1_t;
l1_b:
    wk = Pull_work(0, 5, 0);
    if (wk == 0) return;
    wk->move = (void (*)(PLW *))gr_edit_move;
    wk->disp_on = 0;
    wk->vel_x = menu_set03_tbl1[i].id;
    wk->model_id = *(s16 *)&wk->vel_x;
    wk->model = model_work + 0x40;
    wk->unk_023 = menu_set03_tbl1[i].b4;
    switch (wk->vel_x) {
    case 1:
        *(struct ge_vec3 *)&wk->pos3d_x = ge_pos_tbl[12];
        break;
    case 15:
        *(struct ge_vec3 *)&wk->pos3d_x = ge_pos_tbl[13];
        break;
    case 23:
        *(struct ge_vec3 *)&wk->pos3d_x = ge_pos_tbl[10];
        break;
    case 26:
        *(struct ge_vec3 *)&wk->pos3d_x = ge_pos_tbl[11];
        break;
    default:
        *(struct ge_vec3 *)&wk->pos3d_x = ge_pos_tbl[0];
        break;
    }
    *(struct ge_vec3 *)&wk->rot_x = ge_pos_tbl[1];
    *(struct ge_vec4 *)&wk->alpha = op_argb_tbl[menu_set03_tbl1[i].b5];
    wk->disp_flags |= 0x401;
    if (wk->alpha != 1.0f) {
        wk->disp_flags |= 0x20;
    }
    wk->timer = 0;
    wk->timer2 = 0;
    wk->unk_08F = 1;
    wk->acc_x = 1;
    wk->acc_y = 5;
    i++;
l1_t:
    if (i < 10) goto l1_b;
    t2 = menu_set03_tbl2;
    j = 0;
    goto l2_t;
l2_b:
    wk = Pull_work(0, 5, 0);
    if (wk == 0) return;
    wk->move = (void (*)(PLW *))gr_edit_move;
    wk->disp_flags = 0x401;
    wk->disp_on = 0;
    wk->vel_x = t2->id;
    wk->unk_022 = t2->b4;
    wk->model_id = *(s16 *)&wk->vel_x;
    wk->model = model_work + 0x40;
    wk->unk_023 = 11;
    *(struct ge_vec3 *)&wk->pos3d_x = ge_pos_tbl[0];
    *(struct ge_vec3 *)&wk->rot_x = ge_pos_tbl[1];
    if (wk->unk_022 == 0) {
        *(struct ge_vec4 *)&wk->alpha = op_argb_tbl[7];
    } else {
        *(struct ge_vec4 *)&wk->alpha = op_argb_tbl[5];
    }
    wk->timer = 0;
    wk->timer2 = 0;
    wk->unk_08F = 1;
    wk->acc_x = 1;
    wk->acc_y = 5;
    t2++;
    j++;
l2_t:
    if (j < 9) goto l2_b;
    t3 = menu_set03_tbl3;
    y = menu_set03_y;
    k = 0;
    goto l3_t;
l3_b:
    wk = Pull_work(0, 5, 0);
    if (wk == 0) return;
    wk->move = (void (*)(PLW *))gr_edit_move;
    wk->disp_flags = 0x401;
    wk->disp_on = 0;
    wk->vel_x = t3->id;
    wk->model_id = *(s16 *)&wk->vel_x;
    wk->model = model_work + 0x40;
    wk->unk_020 = t3->b4;
    wk->unk_022 = t3->b5;
    wk->unk_023 = 12;
    wk->pos3d_x_bits = 0;
    wk->pos3d_y = *y;
    wk->pos3d_z_bits = 0;
    *(struct ge_vec3 *)&wk->rot_x = ge_pos_tbl[1];
    if (wk->unk_022 == 0) {
        *(struct ge_vec4 *)&wk->alpha = op_argb_tbl[7];
    } else {
        *(struct ge_vec4 *)&wk->alpha = op_argb_tbl[5];
    }
    wk->timer = 0;
    wk->timer2 = 0;
    wk->unk_08F = 1;
    wk->acc_x = 1;
    wk->acc_y = 5;
    t3++;
    y++;
    k++;
l3_t:
    if (k < 12) goto l3_b;
}

static M2C_UNK gr_menu_set04(void) {
    struct ge_vec3 { f32 x, y, z; };
    struct ge_menu_ent { s32 id; s8 b4; s8 b5; s8 pad[2]; };
    extern struct ge_vec3 ge_pos_tbl[];
    extern struct ge_menu_ent menu_set04_tbl1[];
    extern struct ge_menu_ent menu_set04_tbl2[];
    extern struct ge_menu_ent menu_set04_tbl3[];
    struct ge_xy { f32 x, y; };
    extern f32 menu_set04_y[];
    extern struct ge_menu_ent menu_set04_tbl4[];
    extern struct ge_xy menu_set04_xy4[];
    struct ge_menu_ent *t2;
    struct ge_menu_ent *t3;
    f32 *y;
    struct ge_menu_ent *t4;
    struct ge_xy *xy;
    PLW *wk;
    u32 i;
    u32 j;
    u32 k;
    u32 m;

    i = 0;
    goto l1_t;
l1_b:
    wk = Pull_work(0, 5, 0);
    if (wk == 0) return;
    wk->move = (void (*)(PLW *))gr_edit_move;
    wk->disp_on = 0;
    wk->vel_x = menu_set04_tbl1[i].id;
    wk->model_id = *(s16 *)&wk->vel_x;
    wk->model = model_work + 0x40;
    wk->unk_023 = menu_set04_tbl1[i].b4;
    switch (wk->vel_x) {
    case 1:
        *(struct ge_vec3 *)&wk->pos3d_x = ge_pos_tbl[12];
        break;
    case 15:
        *(struct ge_vec3 *)&wk->pos3d_x = ge_pos_tbl[13];
        break;
    case 26:
        *(struct ge_vec3 *)&wk->pos3d_x = ge_pos_tbl[11];
        break;
    case 37:
        *(struct ge_vec3 *)&wk->pos3d_x = ge_pos_tbl[14];
        break;
    case 39:
        *(struct ge_vec3 *)&wk->pos3d_x = ge_pos_tbl[2];
        break;
    default:
        *(struct ge_vec3 *)&wk->pos3d_x = ge_pos_tbl[0];
        break;
    }
    *(struct ge_vec3 *)&wk->rot_x = ge_pos_tbl[1];
    *(struct ge_vec4 *)&wk->alpha = op_argb_tbl[menu_set04_tbl1[i].b5];
    wk->disp_flags |= 0x401;
    if (wk->alpha != 1.0f) {
        wk->disp_flags |= 0x20;
    }
    wk->timer = 0;
    wk->timer2 = 0;
    wk->unk_08F = 2;
    wk->acc_x = 1;
    wk->acc_y = 3;
    i++;
l1_t:
    if (i < 11) goto l1_b;
    t2 = menu_set04_tbl2;
    j = 0;
    goto l2_t;
l2_b:
    wk = Pull_work(0, 5, 0);
    if (wk == 0) return;
    wk->move = (void (*)(PLW *))gr_edit_move;
    wk->disp_flags = 0x401;
    wk->disp_on = 0;
    wk->vel_x = t2->id;
    wk->unk_022 = t2->b4;
    wk->model_id = *(s16 *)&wk->vel_x;
    wk->model = model_work + 0x40;
    wk->unk_023 = 11;
    *(struct ge_vec3 *)&wk->pos3d_x = ge_pos_tbl[0];
    *(struct ge_vec3 *)&wk->rot_x = ge_pos_tbl[1];
    if (wk->unk_022 == 0) {
        *(struct ge_vec4 *)&wk->alpha = op_argb_tbl[7];
    } else {
        *(struct ge_vec4 *)&wk->alpha = op_argb_tbl[5];
    }
    wk->timer = 0;
    wk->timer2 = 0;
    wk->unk_08F = 2;
    wk->acc_x = 1;
    wk->acc_y = 3;
    t2++;
    j++;
l2_t:
    if (j < 13) goto l2_b;
    t3 = menu_set04_tbl3;
    y = menu_set04_y;
    k = 0;
    goto l3_t;
l3_b:
    wk = Pull_work(0, 5, 0);
    if (wk == 0) return;
    wk->move = (void (*)(PLW *))gr_edit_move;
    wk->disp_flags = 0x401;
    wk->disp_on = 0;
    wk->vel_x = t3->id;
    wk->model_id = *(s16 *)&wk->vel_x;
    wk->model = model_work + 0x40;
    wk->unk_020 = t3->b4;
    wk->unk_022 = t3->b5;
    wk->unk_023 = 13;
    wk->pos3d_x_bits = 0;
    wk->pos3d_y = *y;
    wk->pos3d_z_bits = 0;
    *(struct ge_vec3 *)&wk->rot_x = ge_pos_tbl[1];
    if (wk->unk_022 == 0) {
        *(struct ge_vec4 *)&wk->alpha = op_argb_tbl[7];
    } else {
        *(struct ge_vec4 *)&wk->alpha = op_argb_tbl[5];
    }
    wk->timer = 0;
    wk->timer2 = 0;
    wk->unk_08F = 2;
    wk->acc_x = 1;
    wk->acc_y = 3;
    t3++;
    y++;
    k++;
l3_t:
    if (k < 20) goto l3_b;
    t4 = menu_set04_tbl4;
    xy = menu_set04_xy4;
    m = 0;
    goto l4_t;
l4_b:
    wk = Pull_work(0, 5, 0);
    if (wk == 0) return;
    wk->move = (void (*)(PLW *))gr_edit_move;
    wk->disp_flags = 0x401;
    wk->disp_on = 0;
    wk->vel_x = t4->id;
    wk->unk_022 = t4->b4;
    wk->model_id = *(s16 *)&wk->vel_x;
    wk->model = model_work + 0x40;
    wk->unk_023 = 14;
    wk->pos3d_x = xy->x;
    wk->pos3d_y = xy->y;
    wk->pos3d_z_bits = 0xC21CF5C3;
    *(struct ge_vec3 *)&wk->rot_x = ge_pos_tbl[1];
    *(struct ge_vec4 *)&wk->alpha = op_argb_tbl[0];
    wk->timer = 0;
    wk->timer2 = 0;
    wk->unk_08F = 2;
    wk->acc_x = 1;
    wk->acc_y = 3;
    t4++;
    xy++;
    m++;
l4_t:
    if (m < 10) goto l4_b;
}
