#include "common.h"
#include "plw.h"
static void gr_col_set33_init();
extern void (*replay_work_move_jp__501[])();
static void replay_work_move();
#include "m2c.h"
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
M2C_UNK yes_no_disp_yu(s8, M2C_UNK);
extern s8 gr_yn_f;
static void yn_disp();
void gr_move0007();
void gr_move0004();
void cs_replay03();

static void gr_mes_disp(void);
extern void (*cs_replay_jmp__57[])();
extern s32 draw_dm23[];
void ReplayModeMain();
void ReplayModeMain(void) {
    cs_replay_jmp__57[Sys->unk_000[3]]();
    Work_move(5);
    Work_move(3);
    gr_mes_disp();
    GameTransSet(draw_dm23);
}

extern s8 gr_mes_on;
static s32 cs_replay00_sub(void) {
    gr_mes_on = 0;
    Palette_Init();
    Texture_Init();
    Work_init_all();
    LoadReqKill();
    camera_init(3);
    bg_set(0);
    fog_init(0);
    light_set(0);
    nfInit(0);
    load(0x2F);
    load(7);
    return load_set(9);
}

static s32 cs_replay00_sub();
extern s8 nt_f;
void cs_replay00();
void cs_replay00(void) {
    if (LoadBusyCheck() == 0) {
        Sys->unk_000[3] = 2;
        Sys->unk_000[4] = 0;
        nt_f = 0;
        cs_replay00_sub();
    }
}

void cs_replay02(void);
void cs_replay01();
void cs_replay01(void) {
    if (LoadBusyCheck() == 0) {
        Sys->unk_000[3] = 2;
        cs_replay00_sub();
        cs_replay02();
    }
}

s32 shot_ng_ck();
s32 shot_ok_ck();
static void replay_set01(s8 arg0);
static void gr_vm_data_set(s32 arg0);
extern void sel_item00_set(void);
static void replay_set00(int arg0);
static s32 vm_left_check(void);
static void left_check(void);
static void replay_set02(void);
static int gr_data_sel(void);
int gr_decision_sub(int arg0);
s32 gr_load_func(void);
extern int screen_fade_ck(void);
extern void GameEntrance(int);
extern signed char gr_dec_timer;
extern signed char gr_mes_no;
extern signed char gr_jump_f;
extern signed char gr_kill_w;
extern int vms_routine;
extern signed char mc_w[4];
void cs_replay02(void)
{
    switch ((*(s8 *)((u8 *)Sys + 4))) {
    case 0:
        (*(s8 *)((u8 *)Sys + 4))++;
        memory_card_move_init();
        nt_f = 0;
        gr_dec_timer = 0;
        gr_mes_no = 0;
        break;

    case 1:
        if (memory_card_move(16)) {
            if (mc_w[3] < 0) {
                gr_jump_f = 1;
                (*(s8 *)((u8 *)Sys + 3)) = 4;
                (*(s16 *)((u8 *)Sys + 8)) = 1;
                (*(s8 *)((u8 *)Sys + 4)) = 0;
                gr_mes_no = 0;
            } else {
                (*(s8 *)((u8 *)Sys + 4))++;
            }
        }
        break;

    case 2:
        if (LoadBusyCheck())
            return;
        (*(s8 *)((u8 *)Sys + 4))++;
        cs_replay00_sub();
        /* fall through */

    case 3:
        (*(s8 *)((u8 *)Sys + 4))++;
        gr_kill_w = 0;
        vms_routine = 0;
        /* fall through */

    case 4:
        (*(s8 *)((u8 *)Sys + 4))++;
        gr_mes_on = 0;
        gr_dec_timer = 0;
        gr_vm_data_set(0);
        sel_item00_set();
        replay_set00(0);
        gr_mes_no = 0;
        (*(s16 *)((u8 *)Sys + 8)) = 32;
        screen_fade_set(-1, 30, 0);
        (*(s8 *)((u8 *)Sys + 6)) = 0;
        (*(s16 *)((u8 *)Sys + 20)) = 0;
        break;

    case 5:
        if ((*(s16 *)((u8 *)Sys + 20)) == 0 && vm_left_check())
            (*(s16 *)((u8 *)Sys + 20)) = 1;
        if (--(*(s16 *)((u8 *)Sys + 8)) <= 0) {
            if ((*(s16 *)((u8 *)Sys + 20)) != 0) {
                (*(s8 *)((u8 *)Sys + 4)) = 13;
                break;
            }
            (*(s8 *)((u8 *)Sys + 4))++;
            (*(s16 *)((u8 *)Sys + 10)) = 0;
            left_check();
            replay_set02();
        } else {
            break;
        }
        /* fall through */

    case 6:
        (*(s8 *)((u8 *)Sys + 4))++;
        gr_mes_on = 1;
        (*(s8 *)((u8 *)Sys + 6)) = 0;
        /* fall through */

    case 7:
        gr_mes_no = 2;
        if (vm_left_check()) {
            (*(s8 *)((u8 *)Sys + 4)) = 13;
        } else if (shot_ng_ck()) {
            (*(s8 *)((u8 *)Sys + 4)) = 13;
        } else if (gr_data_sel()) {
            (*(s8 *)((u8 *)Sys + 4)) = 8;
            (*(s16 *)((u8 *)Sys + 12)) = 0;
            replay_set01(0);
            gr_dec_timer = 20;
        }
        break;

    case 8:
        if (vm_left_check()) {
            (*(s8 *)((u8 *)Sys + 4)) = 13;
            break;
        }
        switch (gr_decision_sub(2)) {
        case 0:
            break;
        case 1:
            (*(s8 *)((u8 *)Sys + 4)) = 9;
            (*(s8 *)((u8 *)Sys + 6)) = 0;
            (*(s16 *)((u8 *)Sys + 12)) = 0;
            break;
        case -1:
            (*(s8 *)((u8 *)Sys + 4)) = 7;
            (*(s16 *)((u8 *)Sys + 10)) = 0;
            break;
        }
        break;

    case 9:
        switch (gr_load_func()) {
        case 0:
            break;
        case 1:
            (*(s8 *)((u8 *)Sys + 4)) = 11;
            (*(s16 *)((u8 *)Sys + 8)) = 180;
            gr_mes_no = 3;
            break;
        case -1:
            (*(s8 *)((u8 *)Sys + 4)) = 10;
            (*(s8 *)((u8 *)Sys + 6)) = 0;
            break;
        }
        break;

    case 10:
        if (shot_ok_ck() || shot_ng_ck()) {
            if (gr_mes_no == 21) {
                gr_mes_no = 22;
            } else {
                (*(s8 *)((u8 *)Sys + 4)) = 7;
                (*(s16 *)((u8 *)Sys + 10)) = 0;
                gr_mes_no = 0;
            }
        }
        break;

    case 11:
        if (--(*(s16 *)((u8 *)Sys + 8)) <= 0 || shot_ok_ck() || shot_ng_ck()) {
            (*(s8 *)((u8 *)Sys + 4)) = 12;
            screen_fade_set(0, 40, 6);
        }
        break;

    case 12:
        if (!screen_fade_ck()) {
            (*(s8 *)((u8 *)Sys + 3)) = 4;
            (*(s8 *)((u8 *)Sys + 63)) = 1;
            (*(s8 *)((u8 *)Sys + 54)) = 1;
            (*(s8 *)((u8 *)Sys + 62)) = 0;
            GameEntrance(3);
        }
        break;

    case 13:
        gr_jump_f = 5;
        (*(s8 *)((u8 *)Sys + 3)) = 4;
        (*(s16 *)((u8 *)Sys + 8)) = 40;
        (*(s8 *)((u8 *)Sys + 4)) = 0;
        gr_mes_no = 0;
        break;
    }

    if (gr_dec_timer)
        gr_dec_timer--;
}

void cs_replay03(void) {

}

extern s8 result_flag;
extern s8 gr_jump_f;
extern s8 gr_kill_w;
extern s8 gr_mes_no;
void cs_replay04(void);
void cs_replay04(void) {
    s16 temp_v1;

    if (M2C_FIELD(Sys, s16 *, 8) == 0x1F) {
        screen_fade_set(-1, 0x1E, 1);
        gr_mes_on = 0;
    }
    temp_v1 = M2C_FIELD(Sys, s16 *, 8) - 1;
    M2C_FIELD(Sys, s16 *, 8) = temp_v1;
    if ((s16) temp_v1 == 0) {
        gr_mes_no = 0;
        gr_kill_w = 1;
        switch (gr_jump_f) {
        case 4:
        case 5:
            Sys->unk_000[3] = 2;
            Sys->unk_000[4] = 0;
            return;
        case 3:
            CS_SoftReset(1);
            return;
        case 0:
        case 1:
        case 2:
            if (result_flag != 0) {
                Sys->unk_000[0] = 2;
                Sys->unk_000[1] = 1;
                Sys->unk_000[2] = 2;
                Sys->unk_000[3] = 8;
                Sys->unk_000[4] = 0;
                ToReplayResult(1, 2);
                result_flag = 0;
                Sys->unk_030 = 0x60;
                return;
            }
            demo_exit_sub();
            break;
        case 6:
            break;
        }
    }
}

s32 Vms_drive_check_unit2(s8);
s32 bupLoadReplay(s8, s8);
extern s8 gr_data_cnt;
s32 gr_load_func(void) {
    s32 var_s0;
    s8 slot;

    var_s0 = 0;
    slot = mc_w[1];
    if (slot < 2) {
        gr_mes_no = 0xE;
    } else {
        gr_mes_no = 0x13;
    }
    switch (Sys->unk_000[6]) {
    default:
        Sys->unk_000[6] += 1;
        vms_routine = 0;
    case 1:
        switch (Vms_drive_check_unit2(slot)) {
        case 0:
            Sys->unk_000[4] = 0xD;
            break;
        case 1:
            Sys->unk_000[6] += 1;
            Sys->unk_03B[7] = 1;
            vms_routine = 0;
            break;
        }
        break;
    case 2:
        switch (bupLoadReplay(slot, gr_data_cnt)) {
        case -1:
            break;
        case 0:
            var_s0 = 1;
            Sys->unk_03B[7] = 0;
            break;
        case -0xFF:
            gr_jump_f = 1;
            Sys->unk_000[3] = 4;
            var_s0 = -1;
            M2C_FIELD(Sys, s16 *, 8) = 0x46;
            Sys->unk_000[4] = 0;
            gr_mes_no = 0;
            Sys->unk_03B[7] = 0;
            break;
        case -0xBF:
            gr_mes_no = 0x15;
            var_s0 = -1;
            Sys->unk_03B[7] = 0;
            break;
        default:
            var_s0 = -1;
            gr_mes_no = 0xA;
            Sys->unk_03B[7] = 0;
            break;
        }
        break;
    }
    return var_s0;
}

extern s8 gr_data_ix;
extern u8 ReplayInfo[];
extern s8 gr_data_cnt;
extern s8 gr_data_num;
extern s8 gr_data_ptr;
extern s8 gr_no_data_f;
extern s8 gr_panel_num;
static void gr_vm_data_set(s32 arg0) {
    s32 j;
    s16 i;
    u8 *p;
    u8 *p2;
    s16 i2;
    u8 *p3;
    s16 k;

    p = ReplayInfo;
    gr_data_num = 0;
    gr_data_ptr = 0;
    gr_data_ix = 0;
    gr_data_cnt = 0;
    for (i = 0; i < 10; i++, p += 0x14) {
        if (p[9] == 1) {
            gr_data_num += 1;
        }
    }
    gr_panel_num = 10;
    for (i2 = 9, p2 = ReplayInfo + 0xB4; i2 >= 0; i2--, p2 -= 0x14) {
        if (p2[9] == 1) {
            break;
        }
        gr_panel_num -= 1;
    }
    if (arg0 != 0) {
        if (mc_w[3] == 2) {
            gr_no_data_f = 0;
        } else if (gr_data_num >= 10) {
            gr_no_data_f = 0;
        } else {
            gr_no_data_f = 1;
        }
        if (gr_no_data_f != 0) {
            p3 = ReplayInfo;
            for (k = 0; (j = k) < 10; k++, p3 += 0x14) {
                if (p3[9] == 0) {
                    ReplayInfo[9 + j * 0x14] = 2;
                    break;
                }
            }
            if (j < gr_data_num) {
                gr_no_data_f = 0;
            }
        }
        gr_panel_num += gr_no_data_f;
        return;
    }
    gr_no_data_f = 0;
}

static s32 vm_left_check(void) {
    s8 slot = mc_w[1];

    switch (Sys->unk_000[6]) {
    case 0:
    default:
        Sys->unk_000[6] = 1;
        vms_routine = 0;
    case 1:
        switch (Vms_drive_check_unit2(slot)) {
        case 0:
            return 1;
        case 1:
            vms_routine = 0;
            break;
        }
        break;
    }
    return 0;
}

extern s8 gr_data_ix;
extern u8 ReplayInfo[];
extern s8 gr_data_cnt;
extern s8 gr_data_ptr;
static void left_check(void) {
    s8 i;
    u8 *p;

    for (i = 0, p = ReplayInfo; i < 10; i++, p += 0x14) {
        if (p[9] != 0) {
            break;
        }
    }
    gr_data_cnt = i;
    gr_data_ix = (s8)(i % 3);
    gr_data_ptr = (s8)(i - gr_data_ix);
}

static s32 yn_sub(void);
void gfDisp_yu(f32 x, s32 col, f32 y, void *str);
s32 op_swdata();
static int gr_data_sel(void) {
#pragma divbyzerocheck on
    s8 i;
    s8 cnt;
    s8 ptr;
    s8 n;
    s8 ix;
    u8 *q;
    s8 j;
    u16 sw;

    if (M2C_FIELD(Sys, s16 *, 0xA) == 0) {
        sw = op_swdata() & 0xFFFF;
        if (sw & 3) {
            M2C_FIELD(Sys, s16 *, 0xA) = 8;
            cnt = gr_data_cnt;
            ptr = gr_data_ptr;
            ix = gr_data_ix;
            if (sw & 1) {
                n = gr_panel_num;
                for (i = 0; i < n; i++) {
                    gr_data_ix--;
                    gr_data_cnt--;
                    if (n > 3) {
                        gr_data_cnt = (gr_data_cnt + n) % n;
                    } else if (gr_data_cnt < 0) {
                        for (j = 0; j < 3; j++) {
                            if (ReplayInfo[j * 0x14 + 9] != 0) {
                                break;
                            }
                        }
                        gr_data_cnt = j;
                        gr_data_ix = j;
                    }
                    if (ReplayInfo[gr_data_cnt * 0x14 + 9] != 0) {
                        break;
                    }
                }
            }
            if (gr_data_ix < 0) {
                gr_data_ix = 0;
                gr_data_ptr = (gr_data_cnt + gr_panel_num) % gr_panel_num;
            }
            if (sw & 2) {
                n = gr_panel_num;
                do {
                    gr_data_ix++;
                    gr_data_cnt++;
                    if (n > 3) {
                        gr_data_cnt = (gr_data_cnt + n) % n;
                    } else if (gr_data_cnt >= n) {
                        gr_data_cnt = n - 1;
                        gr_data_ix = n - 1;
                    }
                } while (((u8 *)ReplayInfo)[gr_data_cnt * 0x14 + 9] == 0);
            }
            if (gr_data_ix >= 3) {
                gr_data_ix = 2;
                gr_data_ptr = (gr_data_cnt - 2 + gr_panel_num) % gr_panel_num;
            }
            if (cnt != gr_data_cnt) {
                cs_snd_cur(0);
            } else {
                gr_data_cnt = cnt;
                gr_data_ptr = ptr;
                gr_data_ix = ix;
            }
        } else if (shot_ok_ck() != 0) {
            return 1;
        }
    } else {
        M2C_FIELD(Sys, s16 *, 0xA) -= 1;
    }
    return 0;
}
#pragma divbyzerocheck off

static s32 yn_sub(void);
void gfDisp_yu(f32 x, s32 col, f32 y, void *str);
extern char **menu_dec_tbl[];
int gr_decision_sub(int arg0) {
    char buf[80];
    s32 ret;
    s8 f;

    f = 1;
    switch (M2C_FIELD(Sys, s16 *, 0xC)) {
    case 0:
        M2C_FIELD(Sys, s16 *, 0xC) += 1;
        if ((s8)arg0 == 2) {
            f = 0;
        }
        gr_yn_f = f;
        M2C_FIELD(Sys, s16 *, 0xA) = 0;
        gr_mes_no = 0;
        /* fallthrough */
    case 1:
        ret = yn_sub();
        break;
    }
    yn_disp();
    strcpy(buf, menu_dec_tbl[(s8)arg0][0]);
    gfDisp_yu((f32)(u32)(0x140 - ((u32)strlen(buf) >> 1) * 10), 0, 366.0f, buf);
    return ret;
}

static s32 yn_sub(void) {
    s32 var_s0;
    s32 temp_s1;

    var_s0 = 0;
    if (M2C_FIELD(Sys, s16 *, 0xA) == 0) {
        temp_s1 = op_swdata() & 0xFFFF;
        if (temp_s1 & 0xC) {
            cs_snd_cur2(0);
            M2C_FIELD(Sys, s16 *, 0xA) = 8;
            if (temp_s1 & 4) {
                gr_yn_f -= 1;
            }
            if (temp_s1 & 8) {
                gr_yn_f += 1;
            }
            gr_yn_f &= 1;
        } else if (shot_ok_ck() != 0) {
            if (gr_yn_f != 0) {
                var_s0 = -1;
            } else {
                var_s0 = 1;
            }
        } else if (shot_ng_ck() != 0) {
            var_s0 = -1;
        }
    } else {
        M2C_FIELD(Sys, s16 *, 0xA) -= 1;
    }
    return var_s0;
}

static void yn_disp(void) {
    yes_no_disp_yu(gr_yn_f, 0x18A);
}

s32 gr_save_func(s8 *arg0, SYS *arg1);
extern s8 gr_not_found;
extern s8 read_rno;
s32 replay_save_move(s32 arg0);
s32 replay_save_move(s32 arg0) {
    s32 var_s0;
    s8 *temp_a0;
    s8 temp_v0;
    SYS *s;

    var_s0 = 0;
    s = Sys;
    temp_v0 = s->unk_000[5];
    temp_a0 = &s->unk_000[5];
    switch (temp_v0) {
    case 0:
        Sys->unk_000[5] += 1;
        gr_dec_timer = 0;
        gr_mes_on = 0;
        gr_mes_no = 0;
        memory_card_move_init(temp_a0, s);
    case 1:
        if (memory_card_move(0x11) != 0) {
            if (mc_w[3] < 0) {
                Sys->unk_000[5] = 0xE;
                M2C_FIELD(Sys, s16 *, 8) = 1;
                gr_jump_f = 2;
            } else {
                Sys->unk_000[5] += 1;
            }
        }
        break;
    case 2:
        if (LoadBusyCheck(temp_a0, Sys) != 0) {
            return 0;
        }
        cs_replay00_sub();
        Sys->unk_000[5] += 1;
        gr_kill_w = 0;
        gr_mes_on = 0;
        read_rno = 0;
        gr_not_found = 0;
        vms_routine = 0;
    case 3:
        Sys->unk_000[5] += 1;
        gr_vm_data_set(1);
        sel_item00_set();
        replay_set00(1);
        gr_mes_no = 0;
        M2C_FIELD(Sys, s16 *, 8) = 0x20;
        screen_fade_set(-1, 0x1E, 0);
        break;
    case 4:
        M2C_FIELD(Sys, s16 *, 8) = (s16) (M2C_FIELD(Sys, s16 *, 8) - 1);
        if (M2C_FIELD(Sys, s16 *, 8) <= 0) {
            Sys->unk_000[5] += 1;
            M2C_FIELD(Sys, s16 *, 0xA) = 0;
            left_check();
            replay_set02();
            vms_routine = 0;
    case 5:
            switch (Vms_drive_check_unit2(mc_w[1])) {
            case 0:
                Sys->unk_000[5] = 0xD;
                gr_jump_f = 0;
                gr_mes_no = 0;
                break;
            case 1:
                Sys->unk_000[5] += 1;
                Sys->unk_000[6] = 0;
                gr_mes_on = 1;
                break;
            }
        }
        break;
    case 6:
        gr_mes_no = 1;
        if ((vm_left_check() != 0) || (shot_ng_ck() != 0)) {
            Sys->unk_000[5] = 0xD;
            gr_jump_f = 0;
            gr_mes_no = 0;
            break;
        }
        if (gr_data_sel() != 0) {
            Sys->unk_000[5] = 7;
            M2C_FIELD(Sys, s16 *, 0xC) = 0;
            if (*((u8 *)(ReplayInfo + 9) + (gr_data_cnt * 0x14)) != 2) {
                replay_set01(1);
            }
            gr_dec_timer = 0x14;
        }
        break;
    case 7:
        if (vm_left_check() != 0) {
            Sys->unk_000[5] = 0xD;
            gr_jump_f = 0;
            gr_mes_no = 0;
            break;
        }
        switch (gr_decision_sub(0)) {
        case 0:
            break;
        case 1:
            if (mc_w[3] == 2) {
                Sys->unk_000[5] = 8;
                M2C_FIELD(Sys, s16 *, 0xC) = 0;
            } else if (*((u8 *)(ReplayInfo + 9) + (gr_data_cnt * 0x14)) == 2) {
                Sys->unk_000[5] = 9;
                Sys->unk_000[6] = 0;
            } else {
                Sys->unk_000[5] = 8;
                M2C_FIELD(Sys, s16 *, 0xC) = 0;
            }
            break;
        case -1:
            Sys->unk_000[5] = 6;
            M2C_FIELD(Sys, s16 *, 0xA) = 0;
            break;
        }
        break;
    case 8:
        if (vm_left_check() != 0) {
            Sys->unk_000[5] = 0xD;
            gr_jump_f = 0;
            gr_mes_no = 0;
            break;
        }
        switch (gr_decision_sub(1)) {
        case 0:
            break;
        case 1:
            Sys->unk_000[5] = 9;
            Sys->unk_000[6] = 0;
            break;
        case -1:
            Sys->unk_000[5] = 6;
            M2C_FIELD(Sys, s16 *, 0xA) = 0;
            break;
        }
        break;
    case 9:
        switch (gr_save_func(temp_a0, Sys)) {
        case 0:
            break;
        case 1:
            Sys->unk_000[5] = 0xB;
            gr_mes_no = 9;
            break;
        case -1:
            Sys->unk_000[5] = 0xA;
            Sys->unk_000[6] = 0;
            break;
        }
        break;
    case 10:
        if ((shot_ok_ck(temp_a0, Sys) != 0) || (shot_ng_ck() != 0)) {
            if (gr_mes_no == 0x15) {
                gr_mes_no = 0x16;
            } else {
                Sys->unk_000[5] = 6;
                M2C_FIELD(Sys, s16 *, 0xA) = 0;
                gr_mes_no = 0;
            }
        }
        break;
    case 11:
        if ((shot_ok_ck(temp_a0, Sys) != 0) || (shot_ng_ck() != 0)) {
            Sys->unk_000[5] = 0xD;
            gr_jump_f = 1;
        }
        break;
    case 12:
        Sys->unk_000[5] = 0xD;
        gr_mes_no = 0;
        gr_jump_f = -1;
        break;
    case 13:
        Sys->unk_000[5] = 0xE;
        M2C_FIELD(Sys, s16 *, 8) = 0x1F;
        screen_fade_set(-1, 0x1E, 1);
        break;
    case 14:
        M2C_FIELD(Sys, s16 *, 8) = (s16) (M2C_FIELD(Sys, s16 *, 8) - 1);
        if (M2C_FIELD(Sys, s16 *, 8) < 0) {
            Sys->unk_000[5] = 0;
            M2C_FIELD(Sys, s16 *, 8) = 0;
            M2C_FIELD(Sys, s16 *, 0xA) = 0;
            M2C_FIELD(Sys, s16 *, 0xC) = 0;
            M2C_FIELD(Sys, s16 *, 0xE) = 0;
            M2C_FIELD(Sys, s16 *, 0x10) = 0;
            M2C_FIELD(Sys, s16 *, 0x12) = 0;
            M2C_FIELD(Sys, s16 *, 0x14) = 0;
            var_s0 = gr_jump_f;
            gr_kill_w = 0;
            gr_mes_on = 0;
            gr_mes_no = 0;
        }
        break;
    }
    if (gr_dec_timer != 0) {
        gr_dec_timer -= 1;
    }
    Work_move(5);
    Work_move(3);
    gr_mes_disp();
    GameTransSet((s32 *) draw_dm23);
    return var_s0;
}

extern s8 gr_dec_timer;
extern s8 mc_w[4];
s32 replay_save_move(s32 arg0);
extern s8 gr_jump_f;
s64 replay_copy_move(void);
s64 replay_copy_move(void) {
    s64 var_s0;
    s8 *temp_a0;
    s8 temp_v1;

    temp_a0 = &Sys->unk_000[5];
    temp_v1 = Sys->unk_000[5];
    var_s0 = 0;
    switch (temp_v1) {
    case 0:
        Sys->unk_000[5] += 1;
        gr_dec_timer = 0;
        memory_card_move_init(temp_a0);
        /* fallthrough */
    case 1:
        if (memory_card_move(0x12) != 0) {
            if (mc_w[3] < 0) {
                Sys->unk_000[5] = 0xE;
                gr_jump_f = 2;
            } else {
                Sys->unk_000[5] += 1;
            }
        }
        Work_move(5);
        Work_move(3);
        GameTransSet((s32 *) draw_dm23);
        break;
    default:
        var_s0 = (s8) replay_save_move((s32) temp_a0);
        break;
    }
    return var_s0;
}

typedef struct { s16 d[10]; } R20;
extern R20 ReplayWork;
s32 gr_save_func(s8 *arg0, SYS *arg1) {
    s32 var_s0;
    s8 slot;

    var_s0 = 0;
    slot = mc_w[1];
    if (slot < 2) {
        gr_mes_no = 8;
    } else {
        gr_mes_no = 0x14;
    }
    switch (Sys->unk_000[6]) {
    default:
        Sys->unk_000[6] += 1;
        vms_routine = 0;
    case 1:
        switch (Vms_drive_check_unit2(slot)) {
        case 0:
            Sys->unk_000[5] = 0xC;
            break;
        case 1:
            Sys->unk_000[6] += 1;
            Sys->unk_03B[7] = 1;
            vms_routine = 0;
            break;
        }
        break;
    case 2:
        switch (bupSaveReplay(slot, gr_data_cnt)) {
        case -1:
            break;
        case 0:
            var_s0 = 1;
            *(R20 *)(ReplayInfo + gr_data_cnt * 0x14) = ReplayWork;
            Sys->unk_03B[7] = 0;
            break;
        case -0xFF:
            var_s0 = -1;
            Sys->unk_000[5] = 0;
            Sys->unk_03B[7] = 0;
            break;
        case -0xBF:
            gr_mes_no = 0x15;
            var_s0 = -1;
            Sys->unk_03B[7] = 0;
            break;
        case 1:
            gr_mes_no = 0x17;
            var_s0 = -1;
            Sys->unk_03B[7] = 0;
            break;
        case 2:
            gr_mes_no = 0x18;
            var_s0 = -1;
            Sys->unk_03B[7] = 0;
            break;
        default:
            var_s0 = -1;
            gr_mes_no = 0xC;
            Sys->unk_03B[7] = 0;
            break;
        }
        break;
    }
    return var_s0;
}

static void replay_work_move(void *arg0) {
    replay_work_move_jp__501[M2C_FIELD(arg0, s8 *, 0x20)]();
}

extern s8 gr_kill_w;
static s32 gr_dead_check(s32 a0);
static s32 gr_dead_check(s32 a0) {
    if (gr_kill_w != 0) {
        ((PLW *)a0)->unk_004 = 0x63;
        ((PLW *)a0)->unk_002 = 0;
        return 1;
    }
    return 0;
}


void gr_move0000();
void gr_move0000(s32 a0, s32 a1) {
    struct { s8 p[0x2]; s8 v; } *fa_a0_2;
    struct { s8 p[0x4]; s8 v; } *fa_a0_4;
    s8 temp_a2;

    fa_a0_4 = (void *)a0;
    fa_a0_2 = (void *)a0;
    temp_a2 = fa_a0_4->v;
    switch (temp_a2) {                              /* irregular */
    case 0x0:
        fa_a0_4->v = (s8) (temp_a2 + 1);
        fa_a0_2->v = 1;
        break;
    case 0x1:
        gr_dead_check(a0);
        break;
    case 0x63:
        Push_work();
        break;
    }
}

void gr_move0001(PLW *arg0);
void gr_move0001(PLW *arg0) {
    s8 temp_a2;

    temp_a2 = arg0->unk_004;
    switch (temp_a2) {
    case 0:
        arg0->unk_004 = temp_a2 + 1;
        arg0->disp_flags |= 0x400;
        arg0->unk_002 = 1;
        *(s32 *)&arg0->unk_030 = 0x3EC28F5C;
        /* fallthrough */
    case 1:
        if (gr_dead_check((s32) arg0) == 0) {
            arg0->unk_034 = (f32) (gr_data_ix * -0x15);
            if (gr_dec_timer != 0) {
                arg0->scale_x_bits = 0x3F800000;
                arg0->scale_y_bits = 0x3F800000;
                arg0->scale_z_bits = 0x3F800000;
                break;
            }
            arg0->scale_x_bits = 0x3F800000;
            arg0->scale_y_bits = 0x3F48B439;
            arg0->scale_z_bits = 0;
        }
        break;
    case 0x63:
        Push_work(arg0);
        break;
    }
}

extern s8 gr_panel_num;
extern s8 gr_data_ptr;
extern u8 ReplayInfo[];
extern s8 order_tbl[4];
void gr_move0002(PLW *wk);
void gr_move0002(PLW *wk) {
#pragma divbyzerocheck on
    s8 *p;
    s8 st;

    p = (s8 *)wk + 0xA0;
    st = wk->unk_004;
    switch (st) {
    case 0:
        wk->unk_004 = st + 1;
        wk->unk_002 = 1;
        break;
    case 1:
        if (gr_dead_check((s32)wk) == 0) {
            p[2] = p[1];
            if (gr_panel_num > 3) {
                p[1] = (gr_data_ptr + M2C_FIELD(wk, u8 *, 0x21)) % gr_panel_num;
            } else {
                p[1] = gr_data_ptr + wk->unk_021;
            }
            p[0] = order_tbl[ReplayInfo[9 + p[1] * 0x14]];
        }
        break;
    case 0x63:
        break;
    }
}
#pragma divbyzerocheck off

extern u8 model_work[];
extern s8 gr_data_ix;
extern s8 gr_dec_timer;
extern u8 ReplayInfo[];
static s32 gr_dead_check(s32 a0);
static void gr_col_set3(PLW *wk);
static void gr_col_set33(PLW *wk);
static void num_char_col_chk();
void gr_move0003(PLW *wk) {
    s8 *p;
    s8 st;
    u8 n;

    p = (s8 *)wk->owner + 0xA0;
    st = wk->unk_004;
    switch (st) {
    case 0:
        wk->unk_004 = st + 1;
        wk->unk_002 = 1;
        switch (wk->unk_023) {
        case 0:
        case 1:
            wk->disp_flags |= 0x10;
            wk->unk_048 = 1.5f;
            wk->unk_04C = 1.5f;
            wk->unk_050 = 1.0f;
            break;
        case 0x13:
            wk->disp_flags |= 0x420;
            gr_col_set33_init(wk);
            break;
        }
        wk->timer = 0;
        wk->timer2 = 0;
        break;
    case 1:
        if (gr_dead_check((s32)wk) != 0) {
            break;
        }
        if (wk->unk_023 == 0x18 || wk->unk_023 == 0x19) {
            gr_col_set33(wk);
        } else {
            gr_col_set3(wk);
        }
        switch (p[0]) {
        case 0:
            wk->unk_002 = 0;
            break;
        case 1:
            wk->unk_002 = 1;
            switch (wk->unk_023) {
            case 0:
                wk->unk_088 = *(s16 *)((u8 *)wk + 0x90) + (u8)((p[1] + 1) / 10);
                wk->unk_02C = model_work + 0x40;
                num_char_col_chk(wk);
                break;
            case 1:
                wk->unk_088 = *(s16 *)((u8 *)wk + 0x90) + (u8)((p[1] + 1) % 10);
                wk->unk_02C = model_work + 0x40;
                num_char_col_chk(wk);
                break;
            case 2:
                wk->unk_034 = -21.0f * (u8)wk->unk_021;
                break;
            case 3:
                wk->unk_002 = 0;
                break;
            case 4:
                wk->unk_088 = *(s16 *)((u8 *)wk + 0x90) + (s16)(u16)(*(u16 *)(ReplayInfo + p[1] * 0x14) / 1000);
                wk->unk_02C = model_work + 0x40;
                num_char_col_chk(wk);
                break;
            case 5:
                wk->unk_088 = *(s16 *)((u8 *)wk + 0x90) + (s16)(u16)((u16)(*(u16 *)(ReplayInfo + p[1] * 0x14) / 100) % 10);
                wk->unk_02C = model_work + 0x40;
                num_char_col_chk(wk);
                break;
            case 6:
                wk->unk_088 = *(s16 *)((u8 *)wk + 0x90) + (s16)(u16)((u16)(*(u16 *)(ReplayInfo + p[1] * 0x14) / 10) % 10);
                wk->unk_02C = model_work + 0x40;
                num_char_col_chk(wk);
                break;
            case 7:
                wk->unk_088 = *(s16 *)((u8 *)wk + 0x90) + (s16)(u16)(*(u16 *)(ReplayInfo + p[1] * 0x14) % 10);
                wk->unk_02C = model_work + 0x40;
                num_char_col_chk(wk);
                break;
            case 8:
                wk->unk_088 = *(s16 *)((u8 *)wk + 0x90) + (u8)(ReplayInfo[2 + p[1] * 0x14] / 10);
                wk->unk_02C = model_work + 0x40;
                num_char_col_chk(wk);
                break;
            case 9:
                wk->unk_088 = *(s16 *)((u8 *)wk + 0x90) + (u8)(ReplayInfo[2 + p[1] * 0x14] % 10);
                wk->unk_02C = model_work + 0x40;
                num_char_col_chk(wk);
                break;
            case 10:
                wk->unk_088 = *(s16 *)((u8 *)wk + 0x90) + (u8)(ReplayInfo[3 + p[1] * 0x14] / 10);
                wk->unk_02C = model_work + 0x40;
                num_char_col_chk(wk);
                break;
            case 11:
                wk->unk_088 = *(s16 *)((u8 *)wk + 0x90) + (u8)(ReplayInfo[3 + p[1] * 0x14] % 10);
                wk->unk_02C = model_work + 0x40;
                num_char_col_chk(wk);
                break;
            case 12:
                wk->unk_088 = *(s16 *)((u8 *)wk + 0x90) + (u8)(ReplayInfo[4 + p[1] * 0x14] / 10);
                wk->unk_02C = model_work + 0x40;
                num_char_col_chk(wk);
                break;
            case 13:
                wk->unk_088 = *(s16 *)((u8 *)wk + 0x90) + (u8)(ReplayInfo[4 + p[1] * 0x14] % 10);
                wk->unk_02C = model_work + 0x40;
                num_char_col_chk(wk);
                break;
            case 14:
                wk->unk_088 = *(s16 *)((u8 *)wk + 0x90) + (u8)(ReplayInfo[5 + p[1] * 0x14] / 10);
                wk->unk_02C = model_work + 0x40;
                num_char_col_chk(wk);
                break;
            case 15:
                wk->unk_088 = *(s16 *)((u8 *)wk + 0x90) + (u8)(ReplayInfo[5 + p[1] * 0x14] % 10);
                wk->unk_02C = model_work + 0x40;
                num_char_col_chk(wk);
                break;
            case 16:
            case 20:
                wk->unk_034 = -21.0f * (u8)wk->unk_021;
                num_char_col_chk(wk);
                break;
            case 17:
                wk->unk_034 = -21.0f * (u8)wk->unk_021;
                break;
            case 18:
                wk->unk_088 = (u8)(2 - (ReplayInfo[8 + p[1] * 0x14] & 0xF)) + 4;
                wk->unk_02C = model_work + 0x40;
                wk->unk_034 = -21.0f * (u8)wk->unk_021;
                num_char_col_chk(wk);
                break;
            case 19:
                wk->unk_034 = -21.0f * (u8)wk->unk_021;
                wk->unk_088 = (u8)(2 - (ReplayInfo[8 + p[1] * 0x14] & 0xF)) + 0x3B;
                wk->unk_02C = model_work + 0x40;
                break;
            case 21:
            case 22:
                wk->unk_034 = -21.0f * (u8)wk->unk_021;
                if ((ReplayInfo[8 + p[1] * 0x14] & 0xF) == 1) {
                    wk->unk_030 = 38.01f * (f32)(wk->unk_023 - 0x15);
                    wk->unk_088 = 0xC;
                    wk->unk_02C = model_work + 0x40;
                } else {
                    wk->unk_030 = (wk->unk_023 - 0x15) * 38;
                    wk->unk_088 = 0xB;
                    wk->unk_02C = model_work + 0x40;
                }
                break;
            case 23:
                wk->unk_034 = -21.0f * (u8)wk->unk_021;
                switch (ReplayInfo[8 + p[1] * 0x14] & 0xF0) {
                case 0:
                    wk->unk_088 = 0x45;
                    wk->unk_02C = model_work + 0x40;
                    break;
                case 0x10:
                    wk->unk_088 = 0x44;
                    wk->unk_02C = model_work + 0x40;
                    break;
                case 0x20:
                    wk->unk_088 = 0x43;
                    wk->unk_02C = model_work + 0x40;
                    break;
                }
                break;
            case 24:
                wk->unk_034 = -21.0f * (u8)wk->unk_021;
                if ((s8)ReplayInfo[0x12 + p[1] * 0x14] < 0) {
                    wk->unk_002 = 0;
                    break;
                }
                wk->disp_flags |= 0x20;
                if ((ReplayInfo[8 + p[1] * 0x14] & 0xF) == 1) {
                    if ((s8)ReplayInfo[0x12 + p[1] * 0x14] == 0) {
                        wk->unk_038 = -89.995f;
                        if ((u8)wk->unk_021 != gr_data_ix) {
                            wk->unk_002 = 0;
                            break;
                        }
                        wk->unk_088 = 0xE;
                        wk->unk_02C = model_work + 0x40;
                    } else {
                        wk->unk_038 = -89.99f;
                        wk->unk_088 = 0x47;
                        wk->unk_02C = model_work + 0x40;
                        if ((u8)wk->unk_021 == gr_data_ix) {
                            if (gr_dec_timer != 0) {
                                wk->alpha = 0.0f;
                            } else {
                                wk->alpha = 1.0f;
                            }
                        }
                    }
                } else {
                    if ((s8)ReplayInfo[0x12 + p[1] * 0x14] == 0) {
                        wk->unk_038 = -89.995f;
                        if ((u8)wk->unk_021 != gr_data_ix) {
                            wk->unk_002 = 0;
                            break;
                        }
                        wk->unk_088 = 0xD;
                        wk->unk_02C = model_work + 0x40;
                    } else {
                        wk->unk_038 = -89.99f;
                        wk->unk_088 = 0x46;
                        wk->unk_02C = model_work + 0x40;
                        if (gr_dec_timer != 0 && (u8)wk->unk_021 == gr_data_ix) {
                            wk->alpha = 0.0f;
                        } else {
                            wk->alpha = 1.0f;
                        }
                    }
                }
                break;
            case 25:
                wk->unk_034 = -21.0f * (u8)wk->unk_021;
                if ((s8)ReplayInfo[0x12 + p[1] * 0x14] < 0) {
                    wk->unk_002 = 0;
                    break;
                }
                wk->disp_flags |= 0x20;
                if ((ReplayInfo[8 + p[1] * 0x14] & 0xF) == 1) {
                    wk->unk_030 = 38.01f;
                    if ((s8)ReplayInfo[0x12 + p[1] * 0x14] != 0) {
                        wk->unk_038 = -89.995f;
                        if ((u8)wk->unk_021 != gr_data_ix) {
                            wk->unk_002 = 0;
                            break;
                        }
                        wk->unk_088 = 0xE;
                        wk->unk_02C = model_work + 0x40;
                    } else {
                        wk->unk_038 = -89.99f;
                        wk->unk_088 = 0x47;
                        wk->unk_02C = model_work + 0x40;
                        if (gr_dec_timer != 0 && (u8)wk->unk_021 == gr_data_ix) {
                            wk->alpha = 0.0f;
                        } else {
                            wk->alpha = 1.0f;
                        }
                    }
                } else {
                    wk->unk_030 = 38.0f;
                    if ((s8)ReplayInfo[0x12 + p[1] * 0x14] != 0) {
                        wk->unk_038 = -89.995f;
                        if ((u8)wk->unk_021 != gr_data_ix) {
                            wk->unk_002 = 0;
                            break;
                        }
                        wk->unk_088 = 0xD;
                        wk->unk_02C = model_work + 0x40;
                    } else {
                        wk->unk_038 = -89.99f;
                        if (wk->unk_023 == 0x19) {
                            wk->unk_088 = 0x46;
                            wk->unk_02C = model_work + 0x40;
                        }
                        if (gr_dec_timer != 0 && (u8)wk->unk_021 == gr_data_ix) {
                            wk->alpha = 0.0f;
                        } else {
                            wk->alpha = 1.0f;
                        }
                    }
                }
                break;
            case 26:
                wk->unk_034 = -21.0f * (u8)wk->unk_021;
                if ((s8)ReplayInfo[0x12 + p[1] * 0x14] < 0) {
                    wk->unk_002 = 0;
                    break;
                }
                if ((ReplayInfo[8 + p[1] * 0x14] & 0xF) == 1) {
                    if ((s8)ReplayInfo[0x12 + p[1] * 0x14] == 0) {
                        if ((u8)wk->unk_021 == gr_data_ix) {
                            wk->unk_002 = 0;
                        } else {
                            wk->disp_flags &= ~0x20;
                        }
                    } else {
                        wk->disp_flags |= 0x20;
                        if ((u8)wk->unk_021 == gr_data_ix) {
                            if (gr_dec_timer != 0) {
                                wk->alpha = 0.0f;
                            } else {
                                wk->alpha = 1.0f;
                            }
                        }
                    }
                } else {
                    if ((s8)ReplayInfo[0x12 + p[1] * 0x14] == 0) {
                        if ((u8)wk->unk_021 == gr_data_ix) {
                            wk->unk_002 = 0;
                        } else {
                            wk->disp_flags &= ~0x20;
                        }
                    } else {
                        wk->disp_flags |= 0x20;
                        if (gr_dec_timer != 0 && (u8)wk->unk_021 == gr_data_ix) {
                            wk->alpha = 0.0f;
                        } else {
                            wk->alpha = 1.0f;
                        }
                    }
                }
                break;
            case 27:
                wk->unk_034 = -21.0f * (u8)wk->unk_021;
                if ((s8)ReplayInfo[0x12 + p[1] * 0x14] < 0) {
                    wk->unk_002 = 0;
                    break;
                }
                if ((ReplayInfo[8 + p[1] * 0x14] & 0xF) == 1) {
                    wk->unk_030 = 38.01f;
                    if ((s8)ReplayInfo[0x12 + p[1] * 0x14] != 0) {
                        if ((u8)wk->unk_021 == gr_data_ix) {
                            wk->unk_002 = 0;
                        } else {
                            wk->disp_flags &= ~0x20;
                        }
                    } else {
                        wk->disp_flags |= 0x20;
                        if (gr_dec_timer != 0 && (u8)wk->unk_021 == gr_data_ix) {
                            wk->alpha = 0.0f;
                        } else {
                            wk->alpha = 1.0f;
                        }
                    }
                } else {
                    wk->unk_030 = 38.0f;
                    if ((s8)ReplayInfo[0x12 + p[1] * 0x14] != 0) {
                        if ((u8)wk->unk_021 == gr_data_ix) {
                            wk->unk_002 = 0;
                        } else {
                            wk->disp_flags &= ~0x20;
                        }
                    } else {
                        wk->disp_flags |= 0x20;
                        if (gr_dec_timer != 0 && (u8)wk->unk_021 == gr_data_ix) {
                            wk->alpha = 0.0f;
                        } else {
                            wk->alpha = 1.0f;
                        }
                    }
                }
                break;
            case 28:
                wk->unk_034 = -21.0f * (u8)wk->unk_021;
                n = ReplayInfo[0x13 + p[1] * 0x14] & 0xF;
                if (n > 6) {
                    n = 6;
                }
                wk->unk_088 = n + 0x49;
                wk->unk_02C = model_work + 0x40;
                break;
            case 29:
                wk->unk_034 = -21.0f * (u8)wk->unk_021;
                n = (ReplayInfo[0x13 + p[1] * 0x14] & 0xF0) / 16;
                if (n > 6) {
                    n = 6;
                }
                if ((ReplayInfo[8 + p[1] * 0x14] & 0xF) == 1) {
                    wk->unk_030 = 38.01f;
                } else {
                    wk->unk_030 = 38.0f;
                }
                wk->unk_088 = n + 0x49;
                wk->unk_02C = model_work + 0x40;
                break;
            }
            break;
        case 2:
            switch (wk->unk_023) {
            case 0:
                wk->unk_002 = 1;
                wk->unk_088 = *(s16 *)((u8 *)wk + 0x90) + (u8)((p[1] + 1) / 10);
                wk->unk_02C = model_work + 0x40;
                break;
            case 1:
                wk->unk_002 = 1;
                wk->unk_088 = *(s16 *)((u8 *)wk + 0x90) + (u8)((p[1] + 1) % 10);
                wk->unk_02C = model_work + 0x40;
                break;
            case 3:
            case 0x14:
                wk->unk_002 = 1;
                wk->unk_034 = -21.0f * (u8)wk->unk_021;
                break;
            default:
                wk->unk_002 = 0;
                break;
            }
            break;
        }
        break;
    case 0x63:
        Push_work(wk);
        break;
    }
}


extern s8 gr_panel_num;
extern s8 gr_data_ptr;
extern u8 ReplayInfo[];
extern s8 gr_data_ix;
static void gr_col_set3(PLW *wk);
static void gr_col_set3(PLW *wk) {
#pragma divbyzerocheck on
    u8 temp_a3;
    s8 idx;

    temp_a3 = wk->unk_021;
    idx = (temp_a3 + gr_data_ptr) % gr_panel_num;
    if (ReplayInfo[9 + idx * 0x14] != 0) {
        if (temp_a3 == gr_data_ix) {
            wk->scale_x_bits = 0x3F800000;
            wk->scale_y_bits = 0x3F800000;
            wk->scale_z_bits = 0x3F800000;
        } else {
            wk->scale_x_bits = 0x3F19999A;
            wk->scale_y_bits = 0x3F19999A;
            wk->scale_z_bits = 0x3F19999A;
        }
    } else {
        wk->scale_x_bits = 0x3F19999A;
        wk->scale_y_bits = 0x3F19999A;
        wk->scale_z_bits = 0x3F19999A;
    }
}
#pragma divbyzerocheck off

static void gr_col_set33_init2();
extern s8 gr_panel_num;
extern s8 gr_data_ptr;
f32 flSin(f32);
extern u8 ReplayInfo[];
extern s8 gr_data_ix;
static void gr_col_set33(PLW *wk);
static void gr_col_set33(PLW *wk) {
#pragma divbyzerocheck on
    u8 temp_a2;
    s8 idx;

    temp_a2 = wk->unk_021;
    idx = (temp_a2 + gr_data_ptr) % gr_panel_num;
    if (ReplayInfo[9 + idx * 0x14] != 0) {
        if (temp_a2 == gr_data_ix) {
            if (wk->timer2 != 0) {
                gr_col_set33_init(wk);
            }
            wk->timer += 1;
            if (wk->timer > 0x1E) {
                wk->timer = 0;
            } else {
                wk->alpha = flSin(3.1415927f * (6.0f * (f32)wk->timer) / 180.0f);
            }
        } else {
            gr_col_set33_init2(wk);
        }
    } else {
        gr_col_set33_init2(wk);
    }
}
#pragma divbyzerocheck off

static void gr_col_set33_init(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0x1C) = 0;
    M2C_FIELD(arg0, s16 *, 0x1E) = 0;
    M2C_FIELD(arg0, s32 *, 0x60) = 0x3F800000;
    M2C_FIELD(arg0, s32 *, 0x64) = 0x3F800000;
    M2C_FIELD(arg0, s32 *, 0x68) = 0x3F800000;
    M2C_FIELD(arg0, s32 *, 0x6C) = 0x3F800000;
}

static void gr_col_set33_init2(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0x1C) = 0;
    M2C_FIELD(arg0, s16 *, 0x1E) = 1;
    M2C_FIELD(arg0, s32 *, 0x60) = 0x3F800000;
    M2C_FIELD(arg0, s32 *, 0x64) = 0x3F19999A;
    M2C_FIELD(arg0, s32 *, 0x68) = 0x3F19999A;
    M2C_FIELD(arg0, s32 *, 0x6C) = 0x3F19999A;
}

extern s8 gr_data_ix;
extern s8 gr_dec_timer;
static void num_char_col_chk();
static void num_char_col_chk(void *arg0) {
    if ((gr_dec_timer != 0) && (M2C_FIELD(arg0, u8 *, 0x21) == gr_data_ix)) {
        M2C_FIELD(arg0, s32 *, 0x64) = 0x3F000000;
        M2C_FIELD(arg0, s32 *, 0x68) = 0x3F000000;
        M2C_FIELD(arg0, s32 *, 0x6C) = 0x3F000000;
    }
}

void gr_move0004(void) {

}

void gr_move0005(PLW *wk);
void gr_move0005(PLW *wk) {
    struct vec3 { f32 x, y, z; };
    s8 temp_a2;
    u8 temp_a0;

    temp_a2 = wk->unk_004;
    switch (temp_a2) {
    case 0:
        wk->unk_004 = temp_a2 + 1;
        *(struct vec3 *)((u8 *)wk + 0x54) = *(struct vec3 *)((u8 *)wk + 0x30);
        /* fallthrough */
    case 1:
        if (gr_dead_check((s32) wk) == 0) {
            temp_a0 = *(u8 *)((u8 *)wk + 0x21);
            switch (temp_a0) {
            case 0:
            case 2:
                break;
            case 1:
                if (gr_panel_num > 3) {
                    if (gr_data_ix == 0) {
                        wk->step = 0;
                    } else {
                        goto block_15;
                    }
                } else {
block_15:
                    wk->step = 1;
                }
                arrow_flash_move(wk, 0);
                break;
            case 3:
                if (gr_panel_num > 3) {
                    if (gr_data_ix == 2) {
                        wk->step = 0;
                    } else {
                        goto block_21;
                    }
                } else {
block_21:
                    wk->step = 1;
                }
                arrow_flash_move(wk, 1);
                break;
            }
            if (gr_panel_num > 3) {
                wk->unk_002 = 1;
                return;
            }
            wk->unk_002 = 0;
            return;
        }
        break;
    case 0x63:
        Push_work(wk);
        break;
    }
}

static void gr_face_rewrite(PLW *wk, u8 arg1);
static void gr_face_hide();
extern f32 replay_face_pos[][3];
void gr_move0006(PLW *wk);
void gr_move0006(PLW *wk) {
    struct vec3 { f32 x, y, z; };
    s8 *p;
    s8 r;
    u8 face;

    p = (s8 *)wk->owner + 0xA0;
    r = wk->unk_004;
    switch (r) {
    case 0:
        wk->unk_004 = r + 1;
        wk->unk_002 = 1;
        *(struct vec3 *)&wk->unk_030 = *(struct vec3 *)replay_face_pos[*((u8 *)wk + 0xA8)];
        break;
    case 1:
        if (gr_dead_check((s32)wk) != 0) {
            break;
        }
        gr_col_set3(wk);
        switch (p[0]) {
        case 0:
        case 2:
            wk->unk_002 = 0;
            break;
        case 1:
            face = *(ReplayInfo + 0xC + p[1] * 0x14 + wk->unk_08C * 3 + (u8)wk->unk_08F);
            *(struct vec3 *)&wk->unk_030 = *(struct vec3 *)replay_face_pos[*((u8 *)wk + 0xA8)];
            switch (*(ReplayInfo + 8 + p[1] * 0x14) & 0xF) {
            case 0:
                switch (*(ReplayInfo + 0xA + p[1] * 0x14 + wk->unk_08C)) {
                case 1:
                    switch ((u8)wk->unk_08F) {
                    case 0:
                        gr_face_hide(wk, 0);
                        break;
                    case 1:
                        gr_face_rewrite(wk, *(ReplayInfo + 0xC + p[1] * 0x14 + wk->unk_08C * 3));
                        break;
                    case 2:
                        gr_face_hide(wk, 1);
                        break;
                    }
                    break;
                case 2:
                    switch ((u8)wk->unk_08F) {
                    case 0:
                        gr_face_hide(wk, 0);
                        break;
                    case 1:
                        gr_face_rewrite(wk, *(ReplayInfo + 0xC + p[1] * 0x14 + wk->unk_08C * 3));
                        break;
                    case 2:
                        gr_face_rewrite(wk, *(ReplayInfo + 0xD + p[1] * 0x14 + wk->unk_08C * 3));
                        break;
                    }
                    break;
                case 3:
                    gr_face_rewrite(wk, face);
                    break;
                }
                break;
            case 1:
                if ((u8)wk->unk_08F != 1) {
                    wk->unk_002 = 0;
                    break;
                }
                *(struct vec3 *)&wk->unk_030 = *(struct vec3 *)replay_face_pos[3];
                gr_face_rewrite(wk, *(ReplayInfo + 0xC + p[1] * 0x14 + wk->unk_08C * 3));
                break;
            case 2:
                gr_face_rewrite(wk, face);
                break;
            }
            break;
        }
        break;
    case 0x63:
        Push_work(wk);
        break;
    }
}

void gr_move0007(void) {

}

void gr_move0008(PLW *arg0);
void gr_move0008(PLW *arg0) {
    s32 temp_v0;
    s8 temp_a1;

    temp_a1 = arg0->unk_004;
    switch (temp_a1) {                              /* irregular */
    case 0x0:
        arg0->unk_004 = (s8) (temp_a1 + 1);
        arg0->unk_002 = 1;
        /* fallthrough */
    case 0x1:
        temp_v0 = gr_dead_check((s32) arg0);
        if ((temp_v0 == 0) && (gr_dec_timer == 0)) {
            arg0->unk_004 = 0x63;
            arg0->unk_002 = 0;
            break;
        }
        break;
    case 0x63:
        Push_work();
        break;
    }
}

extern u8 model_work[];
static void gr_face_rewrite(PLW *wk, u8 arg1) {
    s8 lo;

    wk->unk_002 = 1;
    wk->vel_x = (u8)wk->unk_021 * 6 + 0x28 + wk->unk_08C * 3;
    lo = arg1 % 16;
    wk->disp_flags |= 0x4000;
    M2C_FIELD(wk, f32 *, 0x100) = 64.0f * (lo % 4) / 256.0f;
    M2C_FIELD(wk, f32 *, 0x104) = 64.0f * (lo / 4) / 256.0f;
    wk->unk_088 = wk->vel_x + (s8)(arg1 / 16);
    wk->unk_02C = model_work + 0x40;
    wk->unk_001 = arg1;
}

extern u8 face_hide_x[];
extern u8 model_work[];
static void gr_face_hide(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s8 *, 2) = 1;
    M2C_FIELD(arg0, s16 *, 0x88) = 0x3A;
    M2C_FIELD(arg0, void **, 0x2C) = (void *) (model_work + 0x40);
    M2C_FIELD(arg0, s32 *, 0x28) = (s32) (M2C_FIELD(arg0, s32 *, 0x28) & ~0x4000);
    M2C_FIELD(arg0, f32 *, 0x30) = *(f32 *)(face_hide_x + (((arg1 & 0xFF) + (M2C_FIELD(arg0, s8 *, 0x8C) * 2)) * 4));
    M2C_FIELD(arg0, f32 *, 0x34) = (f32) (M2C_FIELD(arg0, u8 *, 0x21) * -0x15);
}

extern s8 dc11_model_tbl0[];
extern s8 dc11_model_tbl1[];
extern s8 dc11_model_tbl2[];
extern f32 replay_model_pos[];
static void replay_set00(int arg0) {
    struct vec3 { f32 x, y, z; };
    s32 i;
    s32 j;
    PLW *parent;
    s8 *t;
    s8 *t0;
    s8 *t1;
    s8 *t2;
    s32 k;
    PLW *wk;

    t0 = dc11_model_tbl0;
    for (i = 0; (u32)i < 10; i++) {
        wk = (PLW *)Pull_work(0, 5, 0);
        if (wk == 0) {
            return;
        }
        wk->unk_002 = 1;
        wk->move = (void (*)(PLW *))replay_work_move;
        wk->unk_023 = i;
        wk->unk_022 = arg0;
        wk->unk_020 = t0[1];
        wk->vel_x = (u8)t0[0];
        wk->unk_088 = wk->vel_x;
        wk->unk_02C = model_work + 0x40;
        *(struct vec3 *)&wk->unk_030 = ((struct vec3 *)replay_model_pos)[t0[2]];
        wk->unk_048_bits = 0x3F800000;
        wk->unk_04C_bits = 0x3F800000;
        wk->unk_050_bits = 0x3F800000;
        wk->unk_021 = t0[3];
        wk->disp_flags = 1;
        wk->alpha_bits = 0x3F800000;
        wk->scale_x_bits = 0x3F800000;
        wk->scale_y_bits = 0x3F800000;
        t0 += 4;
        wk->scale_z_bits = 0x3F800000;
    }
    t1 = dc11_model_tbl1;
    t2 = dc11_model_tbl2;
    for (j = 0; j < 3; j++) {
        t = t1;
        if ((parent = (PLW *)Pull_work(0, 5, 0)) == 0) {
            return;
        }
        parent->unk_002 = 0;
        parent->move = (void (*)(PLW *))replay_work_move;
        parent->unk_023 = j;
        parent->unk_022 = arg0;
        parent->unk_020 = 2;
        parent->unk_021 = j;
        *((s8 *)parent + 0xA1) = -1;
        *((s8 *)parent + 0xA2) = -1;
        for (k = 0; k < 30; k++) {
            wk = (PLW *)Pull_work(0, 5, 0);
            if (wk == 0) {
                return;
            }
            wk->unk_002 = 1;
            wk->move = (void (*)(PLW *))replay_work_move;
            wk->owner = parent;
            wk->unk_023 = k;
            wk->unk_022 = arg0;
            wk->unk_020 = t[1];
            wk->vel_x = (u8)t[0];
            wk->unk_088 = wk->vel_x;
            wk->unk_02C = model_work + 0x40;
            *(struct vec3 *)&wk->unk_030 = ((struct vec3 *)replay_model_pos)[t[2]];
            wk->unk_021 = t[3];
            wk->disp_flags = 0x401;
            wk->alpha_bits = 0x3F800000;
            wk->scale_x_bits = 0x3F800000;
            wk->scale_y_bits = 0x3F800000;
            t += 4;
            wk->scale_z_bits = 0x3F800000;
        }
        t = t2;
        for (k = 0; k < 6; k++) {
            wk = (PLW *)Pull_work(0, 5, 0);
            if (wk == 0) {
                return;
            }
            wk->unk_002 = 1;
            wk->move = (void (*)(PLW *))replay_work_move;
            wk->owner = parent;
            wk->unk_023 = k;
            wk->unk_022 = arg0;
            wk->unk_020 = t[1];
            wk->vel_x = (u8)t[0];
            wk->unk_088 = wk->vel_x;
            wk->unk_02C = model_work + 0x40;
            *((s8 *)wk + 0xA8) = t[2];
            *(struct vec3 *)&wk->unk_030 = *(struct vec3 *)replay_face_pos[t[2]];
            wk->unk_021 = t[3];
            wk->disp_flags = 0x401;
            wk->alpha_bits = 0x3F800000;
            wk->scale_x_bits = 0x3F800000;
            wk->scale_y_bits = 0x3F800000;
            wk->scale_z_bits = 0x3F800000;
            wk->unk_08C = k / 3;
            wk->unk_08F = k % 3;
            t += 4;
        }
        t1 += 0x78;
        t2 += 0x18;
    }
}

extern u8 ReplayInfo[];
extern s8 gr_data_cnt;
static void replay_set01(s8 arg0) {
    s32 var_s0;
    s32 var_s1;
    void *temp_v0;

    var_s0 = 0;
    var_s1 = 0;
loop_1:
    temp_v0 = (void *) (Pull_work(0, 5, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, s8 *, 2) = 1;
        M2C_FIELD(temp_v0, void (**)(), 0x10) = replay_work_move;
        M2C_FIELD(temp_v0, s8 *, 0x23) = var_s0;
        M2C_FIELD(temp_v0, s8 *, 0x22) = arg0;
        M2C_FIELD(temp_v0, s8 *, 0x20) = 8;
        if ((M2C_FIELD(((u8 *)ReplayInfo + (gr_data_cnt * 0x14)), u8 *, 8) & 0xF) == 1) {
            M2C_FIELD(temp_v0, s32 *, 0x90) = 0xE;
            M2C_FIELD(temp_v0, f32 *, 0x30) = 38.01f * (f32) var_s0;
        } else {
            M2C_FIELD(temp_v0, s32 *, 0x90) = 0xD;
            M2C_FIELD(temp_v0, f32 *, 0x30) = (f32) var_s1;
        }
        var_s0 += 1;
        var_s1 += 0x26;
        M2C_FIELD(temp_v0, f32 *, 0x34) = (f32) (gr_data_ix * -0x15);
        M2C_FIELD(temp_v0, s32 *, 0x38) = 0xC2B3FD71;
        M2C_FIELD(temp_v0, s16 *, 0x88) = (s16) M2C_FIELD(temp_v0, s32 *, 0x90);
        M2C_FIELD(temp_v0, u8 **, 0x2C) = (u8 *) (model_work + 0x40);
        M2C_FIELD(temp_v0, s32 *, 0x28) = 1;
        if (var_s0 < 2) {
            goto loop_1;
        }
    }
}

extern f32 replay_model_pos[];
static void replay_set02(void) {
    struct pos3 { f32 x, y, z; };
    PLW *temp_v0;

    temp_v0 = (PLW *)Pull_work(0, 5, 0);
    if (temp_v0 != 0) {
        temp_v0->unk_002 = 1;
        M2C_FIELD(temp_v0, void (**)(), 0x10) = replay_work_move;
        temp_v0->unk_023 = 0;
        temp_v0->unk_022 = 0;
        temp_v0->unk_020 = 1;
        temp_v0->vel_x = 0xF;
        temp_v0->unk_088 = temp_v0->vel_x;
        temp_v0->unk_02C = model_work + 0x40;
        *(struct pos3 *)&temp_v0->unk_030 = *(struct pos3 *)replay_model_pos;
        temp_v0->unk_038 = -93.0f;
        temp_v0->unk_021 = 0;
        temp_v0->disp_flags = 1;
        temp_v0->alpha = 1.0f;
        temp_v0->scale_x_bits = 0x3F800000;
        temp_v0->scale_y_bits = 0x3F800000;
        temp_v0->scale_z_bits = 0x3F800000;
    }
}

extern char **menu_mes_tbl_003BB980[];
static void gr_mes_disp(void) {
    char buf[80];
    char **m;

    if (gr_mes_on != 0) {
        m = menu_mes_tbl_003BB980[gr_mes_no];
        strcpy(buf, m[0]);
        gfDisp_yu((f32)(u32)(0x280 - strlen(buf) * 10) / 2.0f, 0, 366.0f, buf);
        strcpy(buf, m[1]);
        gfDisp_yu((f32)(u32)(0x280 - strlen(buf) * 10) / 2.0f, 0, 394.0f, buf);
    }
}
