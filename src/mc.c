#include "common.h"
#include "plw.h"
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
extern s32 mc_vm_f;
static void vm_disp_ck();
extern void (*mc_card_move__1213[])();
static void mc_card_move();
#include "m2c.h"
s32 auto_save0a();
s32 auto_save09();
s32 auto_save07();
s32 auto_save05();
s32 auto_save04();
s32 auto_save03();
s32 auto_save02();

static void op_bgm_check();
void memory_card_move_init();
extern void cs_option_init_sub(void);
extern int LoadBusyCheck(void);
static void mc_card_set00(void);
extern void screen_fade_set(int, int, int);
extern int shot_ok_ck_no_snd(void);
extern int shot_ng_ck_no_snd(void);
extern void cs_snd_ok(int);
extern void cs_snd_can(int);
extern void cs_snd_cur(int);
extern void cs_snd_cur2(int);
extern unsigned short op_swdata(void);
extern int memory_card_move(int);
extern void op_buff_set(void);
extern void option_menu_return(void);
extern signed char mc_mes_on;
extern signed char mc_as_f;
extern signed char bgm_work;
extern CS_OPTION_WORK CS_Option_Work;
extern signed char mc_w[8];
void memorycard_option_move(void);
void memorycard_option_move(void)
{
    unsigned short sw;

    switch (M2C_FIELD(Sys, s8 *, 6)) {
    case 0:
        M2C_FIELD(Sys, s8 *, 6)++;
        cs_option_init_sub();
        load(0x28);
        load(7);
        M2C_FIELD(Sys, s16 *, 0xC) &= 3;
        break;

    case 1:
        if (!LoadBusyCheck()) {
            M2C_FIELD(Sys, s8 *, 6)++;
            mc_mes_on = 0;
            mc_as_f = CS_Option_Work.unk_00[0x6];
            bgm_work = CS_Option_Work.unk_00[0xB];
            M2C_FIELD(Sys, s16 *, 0xE) = 0;
            mc_card_set00();
            M2C_FIELD(Sys, s16 *, 8) = 20;
            screen_fade_set(-1, M2C_FIELD(Sys, s16 *, 8), 0);
        }
        break;

    case 2:
        if (--M2C_FIELD(Sys, s16 *, 8) <= 0) {
            M2C_FIELD(Sys, s8 *, 6)++;
            M2C_FIELD(Sys, s16 *, 8) = 0;
        }
        break;

    case 3:
        if (shot_ok_ck_no_snd()) {
            switch (M2C_FIELD(Sys, s16 *, 0xC)) {
            case 0:
            case 1:
                cs_snd_ok(0);
                M2C_FIELD(Sys, s8 *, 6) = 4;
                M2C_FIELD(Sys, s16 *, 0xA) = 0;
                memory_card_move_init();
                break;
            case 3:
                cs_snd_ok(0);
                M2C_FIELD(Sys, s8 *, 6) = 7;
                break;
            default:
                goto menu_input;
            }
        } else {
menu_input:
            if (M2C_FIELD(Sys, s16 *, 8) == 0) {
                if (shot_ng_ck_no_snd() && M2C_FIELD(Sys, s16 *, 0xC) != 3) {
                    M2C_FIELD(Sys, s16 *, 8) = 8;
                    cs_snd_can(0);
                    M2C_FIELD(Sys, s16 *, 0xC) = 3;
                } else {
                    sw = op_swdata();
                    if (sw & 3) {
                        M2C_FIELD(Sys, s16 *, 8) = 8;
                        cs_snd_cur(0);
                        if (sw & 1)
                            M2C_FIELD(Sys, s16 *, 0xC)--;
                        if (sw & 2)
                            M2C_FIELD(Sys, s16 *, 0xC)++;
                        M2C_FIELD(Sys, s16 *, 0xC) = (M2C_FIELD(Sys, s16 *, 0xC) + 4) % 4;
                    } else if ((sw & 0xC) && M2C_FIELD(Sys, s16 *, 0xC) == 2) {
                        M2C_FIELD(Sys, s16 *, 8) = 8;
                        cs_snd_cur2(0);
                        CS_Option_Work.unk_00[0x6] ^= 1;
                        mc_as_f = CS_Option_Work.unk_00[0x6];
                        if (mc_as_f) {
                            M2C_FIELD(Sys, s8 *, 6) = 4;
                            M2C_FIELD(Sys, s16 *, 0xA) = 60;
                            M2C_FIELD(Sys, s8 *, 0x42) = 1;
                            memory_card_move_init();
                        }
                    }
                }
            } else {
                M2C_FIELD(Sys, s16 *, 8)--;
            }
        }
        break;

    case 4:
        if (M2C_FIELD(Sys, s16 *, 0xA) > 0) {
            M2C_FIELD(Sys, s16 *, 0xA)--;
        } else {
            M2C_FIELD(Sys, s8 *, 6)++;
            M2C_FIELD(Sys, s16 *, 8) = 21;
            screen_fade_set(-1, 20, 1);
        }
        break;

    case 5:
        M2C_FIELD(Sys, s16 *, 8)--;
        if (M2C_FIELD(Sys, s16 *, 8) == 10)
            M2C_FIELD(Sys, s16 *, 0xE) = 1;
        if (M2C_FIELD(Sys, s16 *, 8) > 0)
            break;
        M2C_FIELD(Sys, s8 *, 6)++;
        /* fall through */

    case 6:
        switch (M2C_FIELD(Sys, s16 *, 0xC)) {
        case 1:
            if (memory_card_move(0)) {
                M2C_FIELD(Sys, s8 *, 6) = 0;
                op_buff_set();
                op_bgm_check();
            }
            break;
        case 0:
            if (memory_card_move(1)) {
                M2C_FIELD(Sys, s8 *, 6) = 0;
                op_buff_set();
                op_bgm_check();
            }
            break;
        case 2:
            if (memory_card_move(1)) {
                M2C_FIELD(Sys, s8 *, 6) = 0;
                op_buff_set();
                op_bgm_check();
                if (mc_w[3] < 0) {
                    CS_Option_Work.unk_00[0x6] = 0;
                    M2C_FIELD(Sys, s8 *, 0x4A) = 3;
                }
                mc_as_f = CS_Option_Work.unk_00[0x6];
            }
            break;
        }
        break;

    case 7:
        M2C_FIELD(Sys, s8 *, 6)++;
        CS_Option_Work.unk_00[0x6] = mc_as_f;
        M2C_FIELD(Sys, s16 *, 8) = 21;
        screen_fade_set(-1, 20, 1);
        break;

    case 8:
        M2C_FIELD(Sys, s16 *, 8)--;
        if (M2C_FIELD(Sys, s16 *, 8) <= 0)
            option_menu_return();
        break;
    }
}

static void memory_card00_sub();
static void memory_card00_sub(void) {
    Palette_Init();
    Texture_Init();
    Work_init_all();
    LoadReqKill();
    camera_init(3);
    bg_set(0);
    fog_init(0);
    light_set(0);
    load(0x2A);
    load(7);
    nfInit(0);
    M2C_FIELD(Sys, s16 *, 0xE) = 0;
}

extern CS_OPTION_WORK CS_Option_Work;
extern s8 bgm_work;
static void op_bgm_check(void) {
    if (bgm_work != CS_Option_Work.unk_00[0xB]) {
        if (CS_Option_Work.unk_00[0xB] != 0) {
            CpSnd_stream_play(0x1D);
            return;
        }
        sdStreamStopN(bgm_work);
    }
}

static void mc_mes_disp(void);
#include "common.h"
#include "plw.h"
#include "m2c.h"
extern s32 vms_routine;
extern s32 mc_vm_f;
extern s8 mc_ng_f;
extern s32 mc_r_no;
extern s8 mc_mes_no;
extern s8 mc_yn_f;
extern s32 vm_date_flag;
static void mc_card_set01(s8 arg0);
static void mc_card_yn_set(s8 arg0);
static void to_vm_select(void);
static void no_vm_err_sub();
static void mc_loading_sub(void);
static void mc_saving_sub(void);
static void vm_port_ck();
static void vm_port_ck2(void);
static s32 vm_ok_ck();
s32 Vms_check_unit();

int memory_card_move(int arg0) {
    s32 ret;
    s32 vm;
    s32 old;
    s32 p;
    s32 q;
    u16 sw;
    s8 t;

    ret = 0;
    switch (M2C_FIELD(Sys, s16 *, 0x10)) {
    case 0:
        M2C_FIELD(Sys, s16 *, 0x10) += 1;
        mc_as_f = CS_Option_Work.unk_00[0x6];
        memory_card00_sub();
        mc_mes_on = 0;
        if (CS_Option_Work.unk_00[0x6] != 0 && Sys->unk_03B[0xF] < 3) {
            mc_w[1] = Sys->unk_03B[0xF];
        } else {
            mc_w[1] = 0;
        }
        mc_w[2] = arg0;
        mc_w[3] = -1;
        M2C_FIELD(Sys, s16 *, 0xE) = 0;
        if (mc_w[2] & 0xF) {
            mc_card_set01(0);
        } else {
            mc_card_set01(1);
        }
        vms_routine = 0;
        /* fallthrough */
    case 1:
        vm = Vms_check_unit();
        if (vm >= 0) {
            mc_vm_f = vm;
            if (!(vm & (1 << mc_w[1]))) {
                if (vm & 4) {
                    mc_w[1] = 2;
                }
                if (vm & 2) {
                    mc_w[1] = 1;
                }
                if (vm & 1) {
                    mc_w[1] = 0;
                }
            }
            M2C_FIELD(Sys, s16 *, 0x10) += 1;
            mc_ng_f = 0;
            M2C_FIELD(Sys, s16 *, 0x12) = 0x1E;
            screen_fade_set(-1, M2C_FIELD(Sys, s16 *, 0x12), 0);
        }
        break;
    case 2:
        if (M2C_FIELD(Sys, s16 *, 0x12) != 0) {
            M2C_FIELD(Sys, s16 *, 0x12) -= 1;
        }
        mc_mes_on = 1;
        M2C_FIELD(Sys, s16 *, 0x10) += 1;
        if (mc_vm_f == 0) {
            no_vm_err_sub();
            break;
        }
        mc_r_no = 0;
        /* fallthrough */
    case 3:
        old = mc_vm_f;
        vm_port_ck2();
        vm = mc_vm_f;
        if (vm == 0) {
            no_vm_err_sub();
            break;
        }
        if (!(vm & (1 << mc_w[1]))) {
            if (vm & 4) {
                mc_w[1] = 2;
            }
            if (vm & 2) {
                mc_w[1] = 1;
            }
            if (vm & 1) {
                mc_w[1] = 0;
            }
            if (vm != old) {
                M2C_FIELD(Sys, s16 *, 0x14) = 8;
            }
            vm_date_flag = -1;
        }
        switch (mc_w[2] & 0xF) {
        case 0:
            mc_mes_no = 3;
            break;
        default:
            mc_mes_no = 0x10;
            break;
        }
        if (M2C_FIELD(Sys, s16 *, 0x14) != 0) {
            M2C_FIELD(Sys, s16 *, 0x14) -= 1;
            break;
        }
        if (shot_ok_ck() != 0) {
            switch (mc_w[2] & 0xF0) {
            case 0x0:
            case 0x20:
                M2C_FIELD(Sys, s16 *, 0x10) = 4;
                M2C_FIELD(Sys, s16 *, 0x14) = 0;
                mc_r_no = 0;
                if (mc_w[2] & 0xF) {
                    mc_yn_f = 1;
                } else {
                    mc_yn_f = 0;
                }
                mc_card_yn_set(0);
                break;
            case 0x60:
                if (mc_w[2] & 0xF) {
                    M2C_FIELD(Sys, s16 *, 0x10) = 5;
                    M2C_FIELD(Sys, s16 *, 0x16) = 0;
                } else {
                    M2C_FIELD(Sys, s16 *, 0x10) = 4;
                    M2C_FIELD(Sys, s16 *, 0x14) = 0;
                    mc_r_no = 0;
                    mc_yn_f = 0;
                    mc_card_yn_set(0);
                }
                break;
            default:
                M2C_FIELD(Sys, s16 *, 0x10) = 5;
                M2C_FIELD(Sys, s16 *, 0x16) = 0;
                break;
            }
        } else if (shot_ng_ck() != 0) {
            M2C_FIELD(Sys, s16 *, 0x10) = 0xB;
            mc_ng_f = 1;
        } else if (mc_vm_f != 0) {
            sw = op_swdata();
            if (sw & 3) {
                p = mc_w[1];
                old = p;
                if (sw & 2) {
                    do {
                        p++;
                        if (p > 2) {
                            p = 0;
                        }
                    } while (!(mc_vm_f & (1 << p)));
                }
                if (sw & 1) {
                    do {
                        p--;
                        if (p < 0) {
                            p = 2;
                        }
                    } while (!(mc_vm_f & (1 << p)));
                }
                if (p != old) {
                    mc_w[1] = p;
                    M2C_FIELD(Sys, s16 *, 0x14) = 8;
                    cs_snd_cur(0);
                    vm_date_flag = -1;
                }
            }
        }
        break;
    case 4:
        vm_port_ck();
        if (mc_vm_f == 0) {
            no_vm_err_sub();
            break;
        }
        if (vm_ok_ck() == 0) {
            to_vm_select();
            break;
        }
        t = mc_w[2];
        switch (t & 0xF) {
        case 0:
            mc_mes_no = 4;
            break;
        case 1:
        case 2:
            if ((t & 0xF0) == 0x40) {
                mc_mes_no = 0x1B;
            } else {
                mc_mes_no = 7;
            }
            break;
        }
        if (M2C_FIELD(Sys, s16 *, 0x14) != 0) {
            M2C_FIELD(Sys, s16 *, 0x14) -= 1;
            break;
        }
        if (shot_ok_ck() != 0) {
            if (mc_yn_f != 0) {
                to_vm_select();
                break;
            }
            M2C_FIELD(Sys, s16 *, 0x10) = 5;
            M2C_FIELD(Sys, s16 *, 0x16) = 0;
            mc_yn_f = -1;
            break;
        }
        if (shot_ng_ck() != 0) {
            to_vm_select();
            break;
        }
        sw = op_swdata();
        if (sw & 0xC) {
            M2C_FIELD(Sys, s16 *, 0x14) = 8;
            cs_snd_cur2(0);
            if (sw & 4) {
                mc_yn_f -= 1;
            }
            if (sw & 8) {
                mc_yn_f += 1;
            }
            mc_yn_f &= 1;
        }
        break;
    case 5:
        mc_mes_no = 0;
        if (mc_w[2] & 0xF) {
            mc_saving_sub();
        } else {
            mc_loading_sub();
        }
        break;
    case 6:
        if (mc_mes_no == 2) {
            vm_port_ck();
            if (mc_vm_f != 0) {
                to_vm_select();
                break;
            }
            if (shot_ok_ck() != 0 || shot_ng_ck() != 0) {
                switch (mc_w[2] & 0xF) {
                case 0:
                    M2C_FIELD(Sys, s16 *, 0x10) = 0xB;
                    M2C_FIELD(Sys, s16 *, 0x14) = 0;
                    mc_ng_f = 1;
                    break;
                case 1:
                case 2:
                    M2C_FIELD(Sys, s16 *, 0x10) = 7;
                    if ((mc_w[2] & 0xF0) == 0x40) {
                        mc_mes_no = 0x18;
                    } else {
                        mc_mes_no = 0x12;
                    }
                    break;
                }
            }
        } else if (shot_ok_ck() != 0 || shot_ng_ck() != 0) {
            if (mc_mes_no == 0x11) {
                if ((mc_w[2] & 0xF0) == 0x40) {
                    mc_mes_no = 0x18;
                } else {
                    mc_mes_no = 0x12;
                }
            } else if (mc_mes_no == 0x1D) {
                mc_mes_no = 0x1E;
            } else {
                to_vm_select();
            }
        }
        break;
    case 7:
        vm_port_ck();
        if (mc_vm_f != 0) {
            to_vm_select();
            break;
        }
        if (shot_ok_ck() != 0 || shot_ng_ck() != 0) {
            M2C_FIELD(Sys, s16 *, 0x10) = 0xB;
            M2C_FIELD(Sys, s16 *, 0x14) = 0;
            mc_ng_f = 1;
        }
        break;
    case 8:
        t = mc_w[2];
        switch (t & 0xF) {
        case 0:
            if ((t & 0xF0) == 0x40 && (mc_mes_no == 0x1C || mc_mes_no == 0x39 || mc_mes_no == 0x1A)) {
                mc_mes_no = 0x1A;
            } else {
                mc_mes_no = 6;
            }
            break;
        case 1:
        case 2:
            if ((t & 0xF0) == 0x40) {
                mc_mes_no = 0x1A;
            } else {
                mc_mes_no = 9;
            }
            break;
        }
        if (shot_ok_ck() != 0 || shot_ng_ck() != 0) {
            if (Sys->unk_03B[0xB] != 5 && !(mc_w[2] & 0xF0) && CS_Option_Work.unk_00[0x6] != 0) {
                Sys->unk_03B[0x10] = 0;
                if (Sys->unk_03B[0xF] != mc_w[1]) {
                    M2C_FIELD(Sys, s16 *, 0x10) = 9;
                } else {
                    M2C_FIELD(Sys, s16 *, 0x10) = 0xB;
                }
                Sys->unk_03B[0xF] = mc_w[1];
            } else if ((mc_w[2] & 0xF0) == 0x40 && mc_mes_no == 6) {
                M2C_FIELD(Sys, s16 *, 0x10) = 0xA;
            } else {
                M2C_FIELD(Sys, s16 *, 0x10) = 0xB;
            }
            mc_w[3] = 1;
        }
        break;
    case 9:
        if (Sys->unk_03B[0xF] < 2) {
            mc_mes_no = 0x2D;
        } else {
            mc_mes_no = 0x2E;
        }
        if (shot_ok_ck() != 0 || shot_ng_ck() != 0) {
            M2C_FIELD(Sys, s16 *, 0x10) = 0xB;
        }
        break;
    case 10:
        mc_mes_no = 0xA;
        if (shot_ok_ck() != 0 || shot_ng_ck() != 0) {
            M2C_FIELD(Sys, s16 *, 0x10) = 0xB;
        }
        break;
    case 11:
        M2C_FIELD(Sys, s16 *, 0x10) += 1;
        M2C_FIELD(Sys, s16 *, 0x12) = 0x3C;
        Sys->unk_03B[7] = 0;
        /* fallthrough */
    case 12:
        mc_mes_on = 0;
        if (M2C_FIELD(Sys, s16 *, 0x12) == 0x20) {
            screen_fade_set(-1, 0x1E, 1);
        }
        if (--M2C_FIELD(Sys, s16 *, 0x12) == 0) {
            mc_yn_f = -1;
            ret = 1;
            M2C_FIELD(Sys, s16 *, 0x12) = 0;
            M2C_FIELD(Sys, s16 *, 0x14) = 0;
            M2C_FIELD(Sys, s16 *, 0x10) = 0;
            M2C_FIELD(Sys, s16 *, 0x16) = 0;
        }
        break;
    }
    mc_mes_disp();
    return ret;
}


extern s32 as_mode_f;
extern s8 mc_mes_no;
extern s8 mc_ng_f;
extern s32 mc_r_no;
extern s8 mc_yn_f;

static void to_vm_select(void) {
    M2C_FIELD(Sys, s16 *, 0x10) = 3;
    mc_yn_f = -1;
    mc_mes_no = 0;
    mc_ng_f = 0;
    M2C_FIELD(Sys, s16 *, 0x14) = 0;
    Sys->unk_03B[7] = as_mode_f;
    mc_r_no = 0;
}

extern s8 mc_mes_no;
extern s32 mc_r_no;
extern s8 mc_yn_f;
static void no_vm_err_sub();
static void no_vm_err_sub(void) {
    M2C_FIELD(Sys, s16 *, 0x10) = 6;
    mc_mes_no = 2;
    mc_yn_f = -1;
    mc_r_no = 0;
}

s32 Vms_exist_check(M2C_UNK, s32);
extern s8 mc_id;
M2C_UNK data_load_sub(s32 type, s32 port);
M2C_UNK data_load_sub(s32 type, s32 port) {
    s32 r;
    s16 *st;
    s32 kind;

    port = type;
    kind = mc_w[2] & 0xF0;
    switch (kind) {
    case 0x0:
    case 0x20:
    case 0x30:
    case 0x60:
        type = 0;
        break;
    case 0x40:
        type = 1;
        break;
    case 0x70:
        type = 0x1B;
        break;
    }
    st = (s16 *)((u8 *)Sys + 0x16);
    switch (*st) {
    case 0:
        *st += 1;
        vms_routine = 0;
        /* fallthrough */
    case 1:
        if (port < 2) {
            mc_mes_no = 0x2B;
        } else {
            mc_mes_no = 0x36;
        }
        switch (Vms_exist_check(type, port)) {
        case -1:
            break;
        case 0:
            M2C_FIELD(Sys, s16 *, 0x16) += 1;
            vms_routine = 0;
            break;
        case -255:
        e255:
            M2C_FIELD(Sys, s16 *, 0x10) = 6;
            mc_mes_no = 0x3C;
            break;
        case -253:
        e253:
            M2C_FIELD(Sys, s16 *, 0x10) = 6;
            mc_mes_no = 0x2A;
            break;
        case -251:
        case -252:
        e251:
            M2C_FIELD(Sys, s16 *, 0x10) = 6;
            switch (mc_w[2] & 0xF0) {
            case 0x0:
                mc_mes_no = 0xF;
                break;
            case 0x20:
            case 0x30:
                mc_mes_no = 0x15;
                break;
            case 0x40:
                mc_mes_no = 0x17;
                break;
            case 0x60:
                mc_mes_no = 0x20;
                break;
            case 0x70:
                mc_mes_no = 0x26;
                break;
            }
            break;
        case -191:
        e191:
            M2C_FIELD(Sys, s16 *, 0x10) = 6;
            mc_mes_no = 0x1D;
            break;
        default:
        edef:
            M2C_FIELD(Sys, s16 *, 0x10) = 6;
            mc_mes_no = 0xB;
            break;
        }
        break;
    case 2:
        if (port < 2) {
            mc_mes_no = 5;
        } else {
            mc_mes_no = 0x37;
        }
        switch (kind) {
        case 0x0:
            r = bupLoadData(port);
            break;
        case 0x20:
        case 0x30:
            r = bupLoadEditColor(port, mc_id);
            break;
        case 0x40:
            r = bupLoadNetfile(port);
            break;
        case 0x60:
            r = bupLoadEditGroove(port, mc_id);
            break;
        case 0x70:
            r = -100;
            break;
        }
        switch (r) {
        case -1:
            break;
        case 0:
            M2C_FIELD(Sys, s16 *, 0x10) = 8;
            mc_w[3] = 1;
            if (!(mc_w[2] & 0xF0)) {
                CS_ConfigSet();
            }
            break;
        case -255:
            goto e255;
        case -253:
            goto e253;
        case -251:
            goto e251;
        case -191:
            goto e191;
        default:
            goto edef;
        }
        break;
    }
}

extern s32 vms_routine;
s32 bupLoadReplayInfo(s32, s32);
static void data_load_sub2(s32 unused0, s32 unused1);
static void data_load_sub2(s32 unused0, s32 unused1) {
    s32 port = mc_w[1];
    switch (M2C_FIELD(Sys, s16 *, 0x16)) {
    case 0:
        M2C_FIELD(Sys, s16 *, 0x16) += 1;
        vms_routine = 0;
        M2C_FIELD(Sys, s16 *, 0x14) = 0;
        /* fallthrough */
    case 1:
        if (port < 2) {
            mc_mes_no = 0x2B;
        } else {
            mc_mes_no = 0x36;
        }
        switch (bupLoadReplayInfo(port, M2C_FIELD(Sys, s16 *, 0x14) & 0xF)) {
        case -1:
            break;
        case 0:
            M2C_FIELD(Sys, s16 *, 0x14) |= 0x10;
            /* fallthrough */
        case -251:
            vms_routine = 0;
            if ((++M2C_FIELD(Sys, s16 *, 0x14) & 0xF) >= 0xA) {
                if (M2C_FIELD(Sys, s16 *, 0x14) & 0x10) {
                    M2C_FIELD(Sys, s16 *, 0x10) = 0xB;
                    mc_w[3] = 1;
                } else {
                    M2C_FIELD(Sys, s16 *, 0x10) = 6;
                    mc_mes_no = 0x14;
                }
            }
            break;
        case -255:
            M2C_FIELD(Sys, s16 *, 0x10) = 6;
            mc_mes_no = 0x3C;
            break;
        case -253:
            M2C_FIELD(Sys, s16 *, 0x10) = 6;
            mc_mes_no = 0x2A;
            break;
        case -191:
            M2C_FIELD(Sys, s16 *, 0x10) = 6;
            mc_mes_no = 0x1D;
            break;
        default:
            M2C_FIELD(Sys, s16 *, 0x10) = 6;
            mc_mes_no = 0xB;
            break;
        }
        break;
    }
}

extern s8 mc_w[8];
M2C_UNK data_load_sub(s32 type, s32 port);
static void data_load_sub2(s32 unused0, s32 unused1);
static void mc_loading_sub(void);
static void mc_loading_sub(void) {
    s32 temp_a1;
    s32 port;

    temp_a1 = mc_w[2] & 0xF0;
    port = mc_w[1];
    switch (temp_a1) {                              /* irregular */
    case 0x0:
    case 0x20:
    case 0x30:
    case 0x40:
    case 0x60:
    case 0x70:
        data_load_sub(port, temp_a1);
        break;
    case 0x10:
        data_load_sub2(port, temp_a1);
        break;
    }
}

#include "common.h"
#include "plw.h"
#include "m2c.h"
extern s32 vms_routine;
extern s8 mc_id;
static void vm_port_ck();
static s32 vm_ok_ck();
static void mc_card_yn_set(s8 arg0);
s32 bupSaveData(s32);

M2C_UNK data_save_sub(s32 port, s32 type) {
    s32 unit;
    s32 ret;
    u16 sw;

    type = mc_w[2] & 0xF0;
    switch (type) {
    case 0x0:
    case 0x20:
    case 0x30:
    case 0x60:
        unit = 0;
        break;
    case 0x40:
        unit = 1;
        break;
    case 0x70:
        unit = 0x1B;
        break;
    }
    switch (M2C_FIELD(Sys, s16 *, 0x16)) {
    case 0:
        M2C_FIELD(Sys, s16 *, 0x16) += 1;
        mc_r_no = 0;
        vms_routine = 0;
        /* fallthrough */
    case 1:
        if (port < 2) {
            mc_mes_no = 0x2B;
        } else {
            mc_mes_no = 0x36;
        }
        switch (Vms_exist_check(unit, port)) {
        case -1:
            break;
        case 0:
            M2C_FIELD(Sys, s16 *, 0x16) += 1;
            M2C_FIELD(Sys, s16 *, 0x14) = 0;
            mc_yn_f = 1;
            mc_card_yn_set(2);
            break;
        case -255:
            M2C_FIELD(Sys, s16 *, 0x10) = 6;
            mc_mes_no = 0x3C;
            break;
        case -251:
            switch (mc_w[2] & 0xF0) {
            case 0x20:
            case 0x30:
            case 0x60:
                M2C_FIELD(Sys, s16 *, 0x10) = 6;
                mc_mes_no = 0x1F;
                break;
            default:
            set_next:
                switch (mc_w[2] & 0xF0) {
                case 0x20:
                case 0x30:
                case 0x60:
                    M2C_FIELD(Sys, s16 *, 0x16) = 0x14;
                    break;
                default:
                    M2C_FIELD(Sys, s16 *, 0x16) = 0xA;
                    break;
                }
                Sys->unk_03B[7] = 1;
                break;
            }
            vms_routine = 0;
            break;
        case -252:
            M2C_FIELD(Sys, s16 *, 0x10) = 6;
            mc_mes_no = (port < 2) ? 0x11 : 0x21;
            break;
        case -253:
            switch (mc_w[2] & 0xF0) {
            case 0x20:
            case 0x30:
            case 0x60:
                M2C_FIELD(Sys, s16 *, 0x10) = 6;
                mc_mes_no = 0x1F;
                break;
            default:
                M2C_FIELD(Sys, s16 *, 0x16) = 3;
                M2C_FIELD(Sys, s16 *, 0x14) = 0;
                mc_yn_f = 1;
                mc_card_yn_set(2);
                break;
            }
            break;
        case -191:
            M2C_FIELD(Sys, s16 *, 0x10) = 6;
            mc_mes_no = 0x1D;
            break;
        default:
            M2C_FIELD(Sys, s16 *, 0x10) = 6;
            mc_mes_no = 0xD;
            break;
        }
        break;
    case 2:
        vm_port_ck();
        if (mc_vm_f == 0) {
            no_vm_err_sub();
            break;
        }
        if (vm_ok_ck() == 0) {
            to_vm_select();
            break;
        }
        mc_mes_no = 0x13;
        if (M2C_FIELD(Sys, s16 *, 0x14) != 0) {
            M2C_FIELD(Sys, s16 *, 0x14) -= 1;
            break;
        }
        sw = op_swdata();
        if (shot_ok_ck() != 0) {
            if (mc_yn_f != 0) {
                to_vm_select();
                break;
            }
            mc_yn_f = -1;
            goto set_next;
        }
        if (shot_ng_ck() != 0) {
            to_vm_select();
            break;
        }
        if (sw & 0xC) {
            M2C_FIELD(Sys, s16 *, 0x14) = 8;
            cs_snd_cur2(0);
            if (sw & 4) {
                mc_yn_f -= 1;
            }
            if (sw & 8) {
                mc_yn_f += 1;
            }
            mc_yn_f &= 1;
        }
        break;
    case 3:
        vm_port_ck();
        if (mc_vm_f == 0) {
            no_vm_err_sub();
            break;
        }
        if (vm_ok_ck() == 0) {
            to_vm_select();
            break;
        }
        mc_mes_no = 0x27;
        if (M2C_FIELD(Sys, s16 *, 0x14) != 0) {
            M2C_FIELD(Sys, s16 *, 0x14) -= 1;
            break;
        }
        sw = op_swdata();
        if (shot_ok_ck() != 0) {
            if (mc_yn_f != 0) {
                to_vm_select();
                break;
            }
            M2C_FIELD(Sys, s16 *, 0x16) += 1;
            M2C_FIELD(Sys, s16 *, 0x14) = 0;
            mc_yn_f = -1;
            vms_routine = 0;
            Sys->unk_03B[7] = 1;
            break;
        }
        if (shot_ng_ck() != 0) {
            to_vm_select();
            break;
        }
        if (sw & 0xC) {
            M2C_FIELD(Sys, s16 *, 0x14) = 8;
            cs_snd_cur2(0);
            if (sw & 4) {
                mc_yn_f -= 1;
            }
            if (sw & 8) {
                mc_yn_f += 1;
            }
            mc_yn_f &= 1;
        }
        break;
    case 4:
        mc_mes_no = 0x28;
        switch (Vms_format(port, M2C_FIELD(Sys, s16 *, 0x14))) {
        case -1:
            break;
        case 0:
            M2C_FIELD(Sys, s16 *, 0x16) = 0xA;
            vms_routine = 0;
            break;
        case -255:
            M2C_FIELD(Sys, s16 *, 0x10) = 6;
            mc_mes_no = 0x3C;
            break;
        default:
            M2C_FIELD(Sys, s16 *, 0x10) = 6;
            mc_mes_no = 0x29;
            break;
        }
        break;
    case 10:
        if (port < 2) {
            mc_mes_no = 8;
        } else {
            mc_mes_no = 0x38;
        }
        switch (type) {
        case 0x0:
            ret = bupSaveData(port);
            break;
        case 0x20:
        case 0x30:
            ret = bupSaveEditColor(port, mc_id);
            break;
        case 0x40:
            ret = bupSaveNetfile(port);
            break;
        case 0x60:
            ret = bupSaveEditGroove(port, mc_id);
            break;
        case 0x70:
            ret = -100;
            break;
        }
        switch (ret) {
        case -1:
            break;
        case 0:
            M2C_FIELD(Sys, s16 *, 0x10) = 8;
            mc_w[3] = 1;
            break;
        case -255:
            M2C_FIELD(Sys, s16 *, 0x10) = 6;
            mc_mes_no = 0x3C;
            break;
        case -252:
            M2C_FIELD(Sys, s16 *, 0x10) = 6;
            mc_mes_no = (port < 2) ? 0x11 : 0x21;
            break;
        case -253:
            M2C_FIELD(Sys, s16 *, 0x16) = 3;
            M2C_FIELD(Sys, s16 *, 0x14) = 0;
            mc_yn_f = 1;
            mc_card_yn_set(2);
            break;
        case -191:
            M2C_FIELD(Sys, s16 *, 0x10) = 6;
            mc_mes_no = 0x1D;
            break;
        case 1:
            M2C_FIELD(Sys, s16 *, 0x10) = 6;
            mc_mes_no = 0x3A;
            break;
        case 2:
            M2C_FIELD(Sys, s16 *, 0x10) = 6;
            mc_mes_no = 0x3B;
            break;
        default:
            M2C_FIELD(Sys, s16 *, 0x10) = 6;
            mc_mes_no = 0xD;
            break;
        }
        break;
    case 20:
        if (port < 2) {
            mc_mes_no = 0x2B;
        } else {
            mc_mes_no = 0x36;
        }
        if (type == 0x20) {
            ret = bupLoadEditColorBuff(port, mc_id);
        } else {
            ret = bupLoadEditGrooveBuff(port, mc_id);
        }
        switch (ret) {
        case -1:
            break;
        case 0:
            M2C_FIELD(Sys, s16 *, 0x16) = 0xA;
            vms_routine = 0;
            break;
        case -255:
            M2C_FIELD(Sys, s16 *, 0x10) = 6;
            mc_mes_no = 0x3C;
            break;
        case -253:
            M2C_FIELD(Sys, s16 *, 0x16) = 3;
            M2C_FIELD(Sys, s16 *, 0x14) = 0;
            mc_yn_f = 1;
            mc_card_yn_set(2);
            break;
        case -191:
            M2C_FIELD(Sys, s16 *, 0x10) = 6;
            mc_mes_no = 0x1D;
            break;
        default:
            M2C_FIELD(Sys, s16 *, 0x10) = 6;
            mc_mes_no = 0xD;
            break;
        }
        break;
    }
}


static void vm_port_ck();
static s32 vm_ok_ck();
s32 Vms_format(s32, s32);
static void mc_card_yn_set(s8 arg0);
M2C_UNK data_save_sub2(s32 port, s32 unused);
M2C_UNK data_save_sub2(s32 port, s32 unused) {
    u16 sw;

    switch (M2C_FIELD(Sys, s16 *, 0x16)) {
    case 0:
        M2C_FIELD(Sys, s16 *, 0x16) += 1;
        vms_routine = 0;
        M2C_FIELD(Sys, s16 *, 0x14) = 0;
        M2C_FIELD(Sys, s8 *, 0x42) = 1;
        /* fallthrough */
    case 1:
        if (port < 2) {
            mc_mes_no = 0x2B;
        } else {
            mc_mes_no = 0x36;
        }
        switch (bupLoadReplayInfo(port, M2C_FIELD(Sys, s16 *, 0x14) & 0xF)) {
        case -1:
            break;
        case 0:
            M2C_FIELD(Sys, s16 *, 0x14) |= 0x10;
            /* fallthrough */
        case -251:
            if ((++M2C_FIELD(Sys, s16 *, 0x14) & 0xF) >= 0xA) {
                M2C_FIELD(Sys, s16 *, 0x16) += 1;
            }
            vms_routine = 0;
            break;
        case -255:
        err_ff:
            M2C_FIELD(Sys, s16 *, 0x10) = 6;
            mc_mes_no = 0x3C;
            break;
        case -253:
        err_fd:
            M2C_FIELD(Sys, s16 *, 0x16) = 3;
            M2C_FIELD(Sys, s16 *, 0x14) = 0;
            mc_yn_f = 1;
            mc_card_yn_set(2);
            break;
        case -191:
        err_bf:
            M2C_FIELD(Sys, s16 *, 0x10) = 6;
            mc_mes_no = 0x1D;
            break;
        default:
        err_def:
            M2C_FIELD(Sys, s16 *, 0x10) = 6;
            mc_mes_no = 0x2C;
            break;
        }
        break;
    case 2:
        switch (bupCheckFreeReplay2()) {
        case -1:
            break;
        case 0:
            M2C_FIELD(Sys, s16 *, 0x10) = 0xB;
            mc_w[3] = 1;
            break;
        case -252:
            if (M2C_FIELD(Sys, s16 *, 0x14) & 0x10) {
                M2C_FIELD(Sys, s16 *, 0x10) = 0xB;
                mc_w[3] = 2;
                break;
            }
            M2C_FIELD(Sys, s16 *, 0x10) = 6;
            mc_mes_no = (port < 2) ? 0x11 : 0x21;
            break;
        case -253:
            goto err_fd;
        case -255:
            goto err_ff;
        case -191:
            goto err_bf;
        default:
            goto err_def;
        }
        break;
    case 3:
        vm_port_ck();
        if (mc_vm_f == 0) {
            no_vm_err_sub();
            break;
        }
        if (vm_ok_ck() == 0) {
            to_vm_select();
            break;
        }
        mc_mes_no = 0x27;
        if (M2C_FIELD(Sys, s16 *, 0x14) != 0) {
            M2C_FIELD(Sys, s16 *, 0x14) -= 1;
            break;
        }
        sw = op_swdata();
        if (shot_ok_ck()) {
            if (mc_yn_f != 0) {
                to_vm_select();
                break;
            }
            M2C_FIELD(Sys, s16 *, 0x16) += 1;
            M2C_FIELD(Sys, s16 *, 0x14) = 0;
            mc_yn_f = -1;
            vms_routine = 0;
            break;
        }
        if (shot_ng_ck()) {
            to_vm_select();
            break;
        }
        if (sw & 0xC) {
            M2C_FIELD(Sys, s16 *, 0x14) = 8;
            cs_snd_cur2(0);
            if (sw & 4) {
                mc_yn_f -= 1;
            }
            if (sw & 8) {
                mc_yn_f += 1;
            }
            mc_yn_f &= 1;
        }
        break;
    case 4:
        mc_mes_no = 0x28;
        switch (Vms_format(port, M2C_FIELD(Sys, s16 *, 0x14))) {
        case -1:
            break;
        case 0:
            M2C_FIELD(Sys, s16 *, 0x10) = 0xB;
            mc_w[3] = 1;
            break;
        case -255:
            goto err_ff;
        default:
            M2C_FIELD(Sys, s16 *, 0x10) = 6;
            mc_mes_no = 0x29;
            break;
        }
        break;
    }
}

M2C_UNK data_save_sub(s32, s32);
M2C_UNK data_save_sub2(s32 port, s32 unused);
static void mc_saving_sub(void);
static void mc_saving_sub(void) {
    s32 temp_a1;
    s32 port;

    temp_a1 = mc_w[2] & 0xF0;
    port = mc_w[1];
    switch (temp_a1) {                              /* irregular */
    case 0x0:
    case 0x20:
    case 0x30:
    case 0x40:
    case 0x60:
    case 0x70:
        data_save_sub(port, temp_a1);
        break;
    case 0x10:
        data_save_sub2(port, temp_a1);
        break;
    }
}

extern s32 vms_routine;
s32 Vms_check_unit();
extern s32 mc_ctr;
static void vm_port_ck(void) {
    s32 temp_v0;
    s32 temp_v1;

    switch (mc_r_no) {                              /* irregular */
    case 0:
        mc_ctr = 1;
        mc_r_no += 1;
        /* fallthrough */
    case 1:
        temp_v1 = mc_ctr - 1;
        mc_ctr = temp_v1;
        if (temp_v1 == 0) {
            vms_routine = 0;
            mc_r_no += 1;
        case 2:
            temp_v0 = Vms_check_unit();
            if (temp_v0 >= 0) {
                mc_vm_f = temp_v0;
                mc_r_no = 0;
            }
        }
        break;
    }
}

s32 bupGetTimestamp2(s32, s32, void *);
extern s32 vm_date_flag;
extern s32 vm_date_port;
extern struct { u16 unk_0; u8 unk_2[6]; } vm_date_w;
static void vm_port_ck2(void);
static void vm_port_ck2(void) {
    s32 unit;
    s32 res;

    switch (mc_r_no) {
    case 0:
        mc_ctr = 1;
        mc_r_no += 1;
        vm_date_flag = -1;
        /* fallthrough */
    case 1:
        if (--mc_ctr == 0) {
            vms_routine = 0;
            mc_r_no += 1;
        case 2:
            res = Vms_check_unit();
            if (res >= 0) {
                mc_vm_f = res;
                vms_routine = 0;
                mc_r_no += 1;
                vm_date_port = mc_w[1];
            case 3:
                if (vm_date_port != mc_w[1]) {
                    vm_date_flag = -1;
                    goto reset;
                } else {
                    switch (mc_w[2] & 0xF0) {
                    case 0x0:
                    case 0x20:
                    case 0x30:
                    case 0x60:
                        unit = 0;
                        goto call_bup;
                    case 0x40:
                        unit = 1;
                    default:
                    call_bup:
                        res = bupGetTimestamp2(unit, vm_date_port, &vm_date_w);
                        if (res != -1) {
                            if (res == 0) {
                                vm_date_flag = mc_w[1];
                            }
                    case 0x10:
                    case 0x70:
                        reset:
                            mc_r_no = 1;
                            mc_ctr = 1;
                        }
                        break;
                    }
                }
            }
        }
        break;
    }
}

static void vm_disp_ck(void *arg0) {
    M2C_FIELD(arg0, s8 *, 2) = (s8) (!(mc_vm_f & (1 << M2C_FIELD(arg0, u8 *, 0x21))) ? 0 : 1);
}

extern s8 mc_w[8];
static s32 vm_ok_ck(void) {
    return !(mc_vm_f & (1 << mc_w[1])) ? 0 : 1;
}

extern char **menu_mes_tbl_003BA4A0[];
extern char anon_975[];
extern char anon_976[];
extern char anon_977[];
extern char anon_978[];
extern char anon_979[];
void gfDisp_yu(f32 x, s32 col, f32 y, char *str);
static void mc_mes_disp(void);
static void mc_mes_disp(void) {
    char buf[80];
    char **m;
    f32 x;

    if (mc_mes_on != 0) {
        m = menu_mes_tbl_003BA4A0[mc_mes_no];
        strcpy(buf, m[0]);
        switch (mc_mes_no) {
        case 0x3:
        case 0x10:
        case 0x16:
        case 0x22:
            gfDisp_yu((f32)((u32)(0x280 - strlen(buf) * 10) / 2), 0, 355.0f, buf);
            if (vm_date_flag == mc_w[1]) {
                sprintf(buf, anon_975, vm_date_w.unk_0, vm_date_w.unk_2[0], vm_date_w.unk_2[1],
                        vm_date_w.unk_2[2], vm_date_w.unk_2[3], vm_date_w.unk_2[4]);
                gfDisp_yu((f32)((u32)(0x280 - strlen(buf) * 10) / 2), 0, 383.0f, buf);
            }
            break;
        case 0x12:
        case 0x18:
        case 0x24:
            x = (f32)((u32)(0x280 - strlen(buf) * 10) / 2);
            gfDisp_yu(x, 0, 355.0f, buf);
            switch (mc_w[2] & 0xF0) {
            case 0x0:
            case 0x20:
            case 0x30:
            case 0x50:
            case 0x60:
                sprintf(buf, anon_976, 0x6E);
                break;
            case 0x10:
                sprintf(buf, anon_976, 0xA6);
                break;
            case 0x40:
                sprintf(buf, anon_976, 0x77);
                break;
            case 0x70:
                sprintf(buf, anon_976, 0x3E7);
                break;
            }
            gfDisp_yu((180.0f + x) - 1.0f, 4, 355.0f, buf);
            strcpy(buf, m[1]);
            gfDisp_yu((f32)((u32)(0x280 - strlen(buf) * 10) / 2), 0, 383.0f, buf);
            break;
        case 0x2F:
        case 0x35:
            gfDisp_yu((f32)((u32)(0x280 - strlen(buf) * 10) / 2), 0, 300.0f, buf);
            strcpy(buf, m[1]);
            gfDisp_yu((f32)((u32)(0x280 - strlen(buf) * 10) / 2), 0, 328.0f, buf);
            strcpy(buf, m[2]);
            gfDisp_yu((f32)((u32)(0x280 - strlen(buf) * 10) / 2), 0, 356.0f, buf);
            strcpy(buf, m[3]);
            gfDisp_yu((f32)((u32)(0x280 - strlen(buf) * 10) / 2), 0, 384.0f, buf);
            break;
        case 0x30:
        case 0x31:
            gfDisp_yu((f32)((u32)(0x280 - strlen(buf) * 10) / 2), 0, 328.0f, buf);
            strcpy(buf, m[1]);
            gfDisp_yu((f32)((u32)(0x280 - strlen(buf) * 10) / 2), 0, 356.0f, buf);
            break;
        case 0x32:
        case 0x33:
        case 0x34:
            gfDisp_yu((f32)((u32)(0x280 - strlen(buf) * 10) / 2), 0, 314.0f, buf);
            strcpy(buf, m[1]);
            gfDisp_yu((f32)((u32)(0x280 - strlen(buf) * 10) / 2), 0, 342.0f, buf);
            strcpy(buf, m[2]);
            gfDisp_yu((f32)((u32)(0x280 - strlen(buf) * 10) / 2), 0, 370.0f, buf);
            break;
        default:
            gfDisp_yu((f32)((u32)(0x280 - strlen(buf) * 10) / 2), 0, 355.0f, buf);
            strcpy(buf, m[1]);
            gfDisp_yu((f32)((u32)(0x280 - strlen(buf) * 10) / 2), 0, 383.0f, buf);
            break;
        }
        switch (mc_mes_no) {
        case 0x2D:
            strcpy(buf, m[0]);
            gfDisp_yu((f32)((u32)(0x280 - strlen(buf) * 10) / 2 + 0x17C), 4, 383.0f, mc_w[1] == 0 ? anon_977 : anon_978);
            break;
        case 0x33:
            strcpy(buf, m[1]);
            gfDisp_yu((f32)((u32)(0x280 - strlen(buf) * 10) / 2 + 0x10E), 4, 342.0f, anon_979);
            break;
        }
    }
}

extern s32 as_mode_f;
void memory_card_move_init(void) {
    M2C_FIELD(Sys, s16 *, 0x10) = 0;
    M2C_FIELD(Sys, s16 *, 0x12) = 0;
    M2C_FIELD(Sys, s16 *, 0x14) = 0;
    M2C_FIELD(Sys, s16 *, 0x16) = 0;
    as_mode_f = (s32) Sys->unk_03B[7];
}

extern s32 vms_routine;
void netfile_save_sub_init();
void netfile_save_sub_init(void) {
    M2C_FIELD(Sys, s16 *, 0x10) = 0;
    M2C_FIELD(Sys, s16 *, 0x12) = 0;
    M2C_FIELD(Sys, s16 *, 0x14) = 0;
    M2C_FIELD(Sys, s16 *, 0x16) = 0;
    mc_mes_no = 0;
    Sys->unk_03B[7] = 1;
    vms_routine = 0;
}

static s32 netfile_save_common(s32 arg0, s32 arg1);
s32 netfile_save_sub(s32 unused, s8 arg1);
s32 netfile_save_sub(s32 unused, s8 arg1) {
    mc_w[2] = 0x41;
    return netfile_save_common((s32) arg1, 0);
}

s32 bupSaveData(s32);
extern s8 dialog_signal;
void tk_disp_dialog(u8);
void tk_erase_dialog(u8);
void tk_disp_dialog2(u8, s8 *, s32);
s32 Vms_drive_check_unit(s32);
s32 bupCheckDatafile2(s32);
s32 bupCheckNetfile2(s32);
s32 bupCheckFreeData2(s32);
s32 bupCheckFreeNetfile2(s32);
s32 bupSaveNetfile(s32);
static s32 netfile_save_common(s32 arg0, s32 arg1) {
    s32 ret;
    s32 r;
    u16 sw;

    ret = 0;
    switch (M2C_FIELD(Sys, s16 *, 0x10)) {
    case 0:
        if (arg1 != 0) {
            r = bupCheckDatafile2(arg0);
        } else {
            r = bupCheckNetfile2(arg0);
        }
        switch (r) {
        case -1:
            break;
        case 0:
        res_zero:
            if ((s8)arg1 == 0) {
                mc_mes_no = 0x80;
                tk_disp_dialog(mc_mes_no);
                M2C_FIELD(Sys, s16 *, 0x10) = 0x19;
                M2C_FIELD(Sys, s16 *, 0x14) = 0x78;
                mc_vm_f = 1;
                mc_r_no = 0;
            } else {
                M2C_FIELD(Sys, s16 *, 0x10) += 1;
                vms_routine = 0;
            }
            break;
        case 1:
        res_one:
            M2C_FIELD(Sys, s16 *, 0x10) = 0x14;
            M2C_FIELD(Sys, s16 *, 0x14) = 0x20;
            if (arg1 != 0) {
                mc_mes_no = 0x22;
            } else if (arg0 < 2) {
                mc_mes_no = 0x31;
            } else {
                mc_mes_no = 0x7D;
            }
            tk_disp_dialog(mc_mes_no);
            break;
        case -255:
        res_255:
            if (arg1 != 0) {
                mc_mes_no = 0x79;
            } else {
                mc_mes_no = 0x2C;
            }
            tk_disp_dialog(mc_mes_no);
            M2C_FIELD(Sys, s16 *, 0x10) = 0x19;
            M2C_FIELD(Sys, s16 *, 0x14) = 0x78;
            mc_r_no = 0;
            mc_vm_f = 0;
            break;
        case -253:
        res_253:
            if ((s8)arg1 != 0) {
                M2C_FIELD(Sys, s16 *, 0x10) = 0xA;
                M2C_FIELD(Sys, s16 *, 0x14) = 0x20;
                mc_mes_no = 0x74;
                mc_yn_f = 1;
                tk_disp_dialog2(mc_mes_no, &mc_yn_f, 0x20);
                mc_r_no = 0;
            } else {
                goto res_zero;
            }
            break;
        case -191:
        res_191:
            M2C_FIELD(Sys, s16 *, 0x10) = 0x1E;
            mc_mes_no = 0x77;
            tk_disp_dialog(mc_mes_no);
            break;
        default:
        res_default:
            if (arg0 < 2) {
                mc_mes_no = 0x23;
            } else {
                mc_mes_no = 0x7F;
            }
            tk_disp_dialog(mc_mes_no);
            M2C_FIELD(Sys, s16 *, 0x10) = 0x19;
            M2C_FIELD(Sys, s16 *, 0x14) = 0x78;
            mc_vm_f = 1;
            mc_r_no = 0;
            break;
        }
        break;
    case 1:
        if (arg1 != 0) {
            r = bupCheckFreeData2(arg0);
        } else {
            r = bupCheckFreeNetfile2(arg0);
        }
        switch (r) {
        case -1:
            break;
        case 0:
            goto res_one;
        case -255:
            goto res_255;
        case -253:
            goto res_253;
        case -252:
            if (arg1 != 0) {
                mc_mes_no = 0x78;
            } else {
                mc_mes_no = 0x2D;
            }
            tk_disp_dialog(mc_mes_no);
            M2C_FIELD(Sys, s16 *, 0x10) = 0x19;
            M2C_FIELD(Sys, s16 *, 0x14) = 0x78;
            mc_vm_f = 1;
            mc_r_no = 0;
            break;
        case -191:
            goto res_191;
        default:
            goto res_default;
        }
        break;
    case 10:
        if (M2C_FIELD(Sys, s16 *, 0x14) > 0) {
            M2C_FIELD(Sys, s16 *, 0x14) -= 1;
        } else if (shot_ok_ck() != 0) {
            if (mc_yn_f != 0) {
                M2C_FIELD(Sys, s16 *, 0x10) = 0x29;
                M2C_FIELD(Sys, s16 *, 0x14) = 0x10;
            } else {
                M2C_FIELD(Sys, s16 *, 0x10) = 0xB;
                M2C_FIELD(Sys, s16 *, 0x14) = 0x10;
            }
            dialog_signal = 1;
        } else {
            sw = op_swdata();
            if (sw & 1) {
                mc_yn_f -= 1;
            }
            if (sw & 2) {
                mc_yn_f += 1;
            }
            mc_yn_f &= 1;
        }
        break;
    case 11:
        if (--M2C_FIELD(Sys, s16 *, 0x14) < 0) {
            M2C_FIELD(Sys, s16 *, 0x10) = 0xC;
            M2C_FIELD(Sys, s16 *, 0x14) = 0xC;
            tk_erase_dialog(mc_mes_no);
        }
        break;
    case 12:
        if (--M2C_FIELD(Sys, s16 *, 0x14) < 0) {
            M2C_FIELD(Sys, s16 *, 0x10) = 0xD;
            M2C_FIELD(Sys, s16 *, 0x14) = 0x20;
            mc_mes_no = 0x75;
            tk_disp_dialog(mc_mes_no);
            vms_routine = 0;
        }
        break;
    case 13:
        if (M2C_FIELD(Sys, s16 *, 0x14) > 0) {
            M2C_FIELD(Sys, s16 *, 0x14) -= 1;
        } else {
            switch (Vms_format(arg0, 0)) {
            case -1:
                break;
            case 0:
                M2C_FIELD(Sys, s16 *, 0x10) = 0xE;
                M2C_FIELD(Sys, s16 *, 0x14) = 0xC;
                tk_erase_dialog(mc_mes_no);
                break;
            case -255:
                goto res_255;
            default:
                M2C_FIELD(Sys, s16 *, 0x10) = 0x15;
                M2C_FIELD(Sys, s16 *, 0x14) = 0xC;
                tk_erase_dialog(mc_mes_no);
                mc_mes_no = 0x76;
                break;
            }
        }
        break;
    case 14:
        if (--M2C_FIELD(Sys, s16 *, 0x14) <= 0) {
            goto res_one;
        }
        break;
    case 20:
        if (M2C_FIELD(Sys, s16 *, 0x14) > 0) {
            M2C_FIELD(Sys, s16 *, 0x14) -= 1;
        } else {
            if ((s8)arg1 != 0) {
                r = bupSaveData(arg0);
            } else {
                r = bupSaveNetfile(arg0);
            }
            if (r != -1) {
                M2C_FIELD(Sys, s16 *, 0x10) = 0x15;
                M2C_FIELD(Sys, s16 *, 0x14) = 0xC;
                tk_erase_dialog(mc_mes_no);
                if (r == 0) {
                    if (arg0 < 2) {
                        mc_mes_no = 0x32;
                    } else {
                        mc_mes_no = 0x7E;
                    }
                } else if (arg0 < 2) {
                    mc_mes_no = 0x23;
                } else {
                    mc_mes_no = 0x7F;
                }
            }
        }
        break;
    case 21:
        if (--M2C_FIELD(Sys, s16 *, 0x14) < 0) {
            switch (mc_mes_no) {
            case 0x32:
            case 0x7E:
                M2C_FIELD(Sys, s16 *, 0x10) = 0x28;
                M2C_FIELD(Sys, s16 *, 0x12) = 0;
                break;
            default:
                M2C_FIELD(Sys, s16 *, 0x10) = 0x19;
                M2C_FIELD(Sys, s16 *, 0x14) = 0x78;
                mc_vm_f = 1;
                mc_r_no = 0;
                break;
            }
            tk_disp_dialog(mc_mes_no);
        }
        break;
    case 25:
        if (M2C_FIELD(Sys, s16 *, 0x14) > 0) {
            M2C_FIELD(Sys, s16 *, 0x14) -= 1;
        } else {
            switch (mc_r_no) {
            case 0:
                mc_r_no += 1;
                vms_routine = 0;
                /* fallthrough */
            case 1:
                switch (Vms_drive_check_unit(arg0)) {
                case 0:
                    vms_routine = 0;
                    if (mc_vm_f != 0) {
                        M2C_FIELD(Sys, s16 *, 0x10) += 1;
                        goto erase;
                    }
                    break;
                case 1:
                    vms_routine = 0;
                    if (mc_vm_f == 0) {
                        M2C_FIELD(Sys, s16 *, 0x10) += 1;
                        goto erase;
                    }
                    break;
                }
                break;
            }
            if (shot_ok_ck() != 0) {
                M2C_FIELD(Sys, s16 *, 0x10) = 0x2A;
            erase:
                M2C_FIELD(Sys, s16 *, 0x14) = 0xC;
                tk_erase_dialog(mc_mes_no);
            }
        }
        break;
    case 26:
        if (--M2C_FIELD(Sys, s16 *, 0x14) < 0) {
            M2C_FIELD(Sys, s16 *, 0x10) = 0;
            vms_routine = 0;
        }
        break;
    case 30:
        if (shot_ok_ck() != 0) {
            M2C_FIELD(Sys, s16 *, 0x10) = 0x29;
            M2C_FIELD(Sys, s16 *, 0x14) = 0;
        }
        break;
    case 40:
        if (++M2C_FIELD(Sys, s16 *, 0x12) > 0x78) {
            M2C_FIELD(Sys, s16 *, 0x10) = 0x29;
            M2C_FIELD(Sys, s16 *, 0x14) = 0;
        }
        break;
    case 41:
        if (--M2C_FIELD(Sys, s16 *, 0x14) < 0) {
            M2C_FIELD(Sys, s16 *, 0x10) = 0x2A;
            M2C_FIELD(Sys, s16 *, 0x14) = 0xC;
            tk_erase_dialog(mc_mes_no);
        }
        break;
    case 42:
        if (--M2C_FIELD(Sys, s16 *, 0x14) <= 0) {
            switch (mc_mes_no) {
            case 0x2C:
            case 0x79:
                ret = -1;
                break;
            case 0x32:
            case 0x7E:
                ret = 1;
                break;
            default:
                ret = -2;
                break;
            }
            netfile_save_sub_init();
            Sys->unk_03B[7] = 0;
        }
        break;
    }
    return ret;
}

static void mc_card_move(void *arg0) {
    mc_card_move__1213[M2C_FIELD(arg0, s8 *, 0x23)]();
}

s32 op_dead_check();
static s32 vm_col_set(void *arg0);

void mc_card_move_0000(void *arg0) {
    struct { s8 p[0x2]; s8 v; } *fa_arg0_2;
    struct { s8 p[0x4]; s8 v; } *fa_arg0_4;
    s8 temp_a1;

    fa_arg0_4 = (void *)arg0;
    fa_arg0_2 = (void *)arg0;
    vm_disp_ck(arg0);
    temp_a1 = fa_arg0_4->v;
    switch (temp_a1) {                              /* irregular */
    case 0x0:
        fa_arg0_4->v = (s8) (temp_a1 + 1);
        fa_arg0_2->v = 1;
        /* fallthrough */
    case 0x1:
        if (op_dead_check(arg0, temp_a1) == 0) {
            vm_col_set(arg0);
            break;
        }
        break;
    case 0x63:
        Push_work();
        break;
    }
}

typedef struct { f32 a,b,c,d; } MCColor;
extern MCColor op_argb_tbl[];

static s32 vm_col_set(void *arg0) {
    u8 temp_v1;
    s8 var_v0_2;
    s32 var_v0;

    temp_v1 = M2C_FIELD(arg0, u8 *, 0x21);
    if (temp_v1 == 0xFF) {
        return 0;
    }
    if (mc_ng_f != 0) {
        var_v0_2 = 0x63;
    } else {
        var_v0_2 = mc_w[1];
    }
    if (temp_v1 == (s8) var_v0_2) {
        *(MCColor *)((u8 *)arg0 + 0x60) = op_argb_tbl[0];
        var_v0 = 1;
    } else {
        *(MCColor *)((u8 *)arg0 + 0x60) = op_argb_tbl[5];
        var_v0 = 0;
    }
    return var_v0;
}

s32 op_dead_check();
void mc_card_move_0001();
void mc_card_move_0001(s32 a0) {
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

void mc_card_move_0002(PLW *arg0);
void mc_card_move_0002(PLW *arg0) {
    switch (arg0->unk_004) {
    case 0:
        arg0->unk_004 += 1;
        arg0->unk_002 = 1;
        arg0->disp_flags |= 0x400;
        /* fallthrough */
    case 1:
        if (op_dead_check((s32)arg0) == 0) {
            if ((u8)arg0->unk_021 == mc_w[1]) {
                *(MCColor *)&arg0->alpha = op_argb_tbl[0];
            } else {
                *(MCColor *)&arg0->alpha = op_argb_tbl[5];
            }
        }
        break;
    case 0x63:
        Push_work(arg0);
        break;
    }
}

void mc_card_move_0003(PLW *wk); /* D16: PLW like the matched siblings; a2/a3 are written before use */
void mc_card_move_0003(PLW *arg0) {
    switch (arg0->unk_004) {
    case 0:
        arg0->unk_004 += 1;
        arg0->unk_002 = 1;
        arg0->unk_020 = M2C_FIELD(Sys, s16 *, 0xC);
        if ((u8)arg0->unk_021 == M2C_FIELD(Sys, s16 *, 0xC)) {
            *(MCColor *)&arg0->alpha = op_argb_tbl[7];
        } else {
            *(MCColor *)&arg0->alpha = op_argb_tbl[5];
        }
        /* fallthrough */
    case 1:
        if (op_dead_check((s32)arg0) == 0) {
            if (arg0->unk_020 != M2C_FIELD(Sys, s16 *, 0xC)) {
                arg0->unk_004 += 1;
                arg0->timer = 6;
                arg0->unk_020 = M2C_FIELD(Sys, s16 *, 0xC);
            }
        }
        break;
    case 2:
        if (op_dead_check((s32)arg0) == 0) {
            arg0->timer -= 1;
            if (arg0->timer <= 0) {
                arg0->unk_004 = 1;
                if ((u8)arg0->unk_021 == M2C_FIELD(Sys, s16 *, 0xC)) {
                    *(MCColor *)&arg0->alpha = op_argb_tbl[7];
                } else {
                    *(MCColor *)&arg0->alpha = op_argb_tbl[5];
                }
            }
        }
        break;
    case 0x63:
        Push_work(arg0);
        break;
    }
}

extern s8 mc_as_f;
void op_item_flash_sub();
static void mc_card_move_0004_sub(void *arg0);
static void mc_card_move_0004_sub(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0x21) == M2C_FIELD(Sys, s16 *, 0xc)) {
        if (M2C_FIELD(arg0, s8 *, 0x22) == mc_as_f) {
            op_item_flash_sub(arg0);
            return;
        }
        *(MCColor *)((u8 *)arg0 + 0x60) = op_argb_tbl[10];
    } else if (M2C_FIELD(arg0, s8 *, 0x22) == mc_as_f) {
        *(MCColor *)((u8 *)arg0 + 0x60) = op_argb_tbl[8];
    } else {
        *(MCColor *)((u8 *)arg0 + 0x60) = op_argb_tbl[5];
    }
}

void mc_card_move_0004(PLW *arg0);
void mc_card_move_0004(PLW *arg0) {
    switch (arg0->unk_004) {
    case 0:
        arg0->unk_004 += 1;
        arg0->unk_002 = 1;
        arg0->unk_020 = M2C_FIELD(Sys, s16 *, 0xC);
        arg0->unk_005 = 0;
        /* fallthrough */
    case 1:
        if (op_dead_check((s32)arg0) == 0) {
            if (arg0->unk_020 != M2C_FIELD(Sys, s16 *, 0xC)) {
                arg0->unk_004 += 1;
                arg0->timer = 6;
                arg0->unk_020 = M2C_FIELD(Sys, s16 *, 0xC);
            } else {
                mc_card_move_0004_sub(arg0);
            }
        }
        break;
    case 2:
        if (op_dead_check((s32)arg0) == 0) {
            arg0->timer -= 1;
            if (arg0->timer <= 0) {
                arg0->unk_004 = 1;
                mc_card_move_0004_sub(arg0);
            }
        }
        break;
    case 0x63:
        Push_work();
        break;
    }
}

void mc_card_move_0005(PLW *arg0);
void mc_card_move_0005(PLW *arg0) {
    switch (arg0->unk_004) {
    case 0:
        arg0->unk_004 += 1;
        arg0->unk_002 = 1;
        arg0->disp_flags |= 0x400;
        *(MCColor *)&arg0->alpha = op_argb_tbl[1];
        arg0->unk_020 = M2C_FIELD(Sys, s16 *, 0xC);
        arg0->unk_034 = M2C_FIELD(Sys, s16 *, 0xC) * -0xFA;
        /* fallthrough */
    case 1:
        if ((op_dead_check((s32)arg0) == 0) && (arg0->unk_020 != M2C_FIELD(Sys, s16 *, 0xC))) {
            arg0->unk_004 += 1;
            arg0->timer = 6;
            arg0->unk_020 = M2C_FIELD(Sys, s16 *, 0xC);
        }
        break;
    case 2:
        if (op_dead_check((s32)arg0) == 0) {
            arg0->timer -= 1;
            if (arg0->timer <= 0) {
                arg0->unk_004 = 1;
                arg0->unk_034 = M2C_FIELD(Sys, s16 *, 0xC) * -0xFA;
            }
        }
        break;
    case 0x63:
        Push_work();
        break;
    }
}

void mc_card_move_0006(PLW *wk); /* D16: PLW like the matched siblings; a2/a3 are written before use */
extern f32 card_move_0006_pos[][2];
void mc_card_move_0006(PLW *wk) {
    s8 st = wk->unk_004;
    f32 f;
    switch (st) {
    case 0:
        wk->unk_004 = st + 1;
        wk->unk_002 = 1;
        wk->disp_flags |= 0x406;
        *(MCColor *)((u8 *)wk + 0x60) = op_argb_tbl[2];
        wk->unk_07C = 360.0f;
        wk->unk_080 = 360.0f;
        wk->timer = 10;
        f = wk->unk_07C;
        wk->unk_070 = f / (f32)wk->timer;
        f = wk->unk_080;
        wk->unk_074 = f / (f32)wk->timer;
        wk->unk_030 = 50.0f;
        wk->unk_034 = 30.0f;
        wk->unk_038 = 150.0f;
        wk->unk_054 = card_move_0006_pos[*(s16 *)((u8 *)Sys + 0xC)][0];
        wk->unk_058 = card_move_0006_pos[*(s16 *)((u8 *)Sys + 0xC)][1];
        wk->unk_05C = -880.0f;
        wk->unk_054 = (wk->unk_054 - wk->unk_030) / (f32)wk->timer;
        wk->unk_058 = (wk->unk_058 - wk->unk_034) / (f32)wk->timer;
        wk->unk_05C = (wk->unk_05C - wk->unk_038) / (f32)wk->timer;
    case 1:
        if (op_dead_check(wk) == 0) {
            wk->timer--;
            if (wk->timer <= 0) {
                wk->unk_004++;
                wk->unk_080 = 0.0f;
                wk->unk_07C = 0.0f;
                wk->timer2 = 0;
                wk->unk_038 = -880.0f;
            } else {
                wk->unk_07C = wk->unk_07C - wk->unk_070;
                wk->unk_080 = wk->unk_080 - wk->unk_074;
                wk->unk_030 = wk->unk_030 + wk->unk_054;
                wk->unk_034 = wk->unk_034 + wk->unk_058;
                wk->unk_038 = wk->unk_038 + wk->unk_05C;
            }
        }
        break;
    case 2:
        if (op_dead_check(wk) == 0) {
            wk->timer2 += 4;
            if (wk->timer2 > 0x168) {
                wk->timer2 = 0;
            }
            wk->unk_07C = wk->timer2 * 2;
            wk->unk_080 = wk->timer2;
            wk->unk_030 = card_move_0006_pos[*(s16 *)((u8 *)Sys + 0xC)][0];
            wk->unk_034 = card_move_0006_pos[*(s16 *)((u8 *)Sys + 0xC)][1];
        }
        break;
    case 0x63:
        Push_work(wk);
        break;
    }
}

M2C_UNK yes_no_disp_yu2(s8, M2C_UNK, M2C_UNK);
void mc_card_move_0007(void *arg0);
void mc_card_move_0007(void *arg0) {
    switch (M2C_FIELD(arg0, s8 *, 4)) {
    case 0:
        if (op_dead_check((s32) arg0) != 0) {
            return;
        }
        if (mc_yn_f < 0) {
            M2C_FIELD(arg0, s8 *, 2) = 0;
            Push_work(arg0);
            return;
        }
        if (M2C_FIELD(arg0, u8 *, 0x21) != 2) {
            yes_no_disp_yu(mc_yn_f, 0x17F);
            return;
        }
        yes_no_disp_yu2(mc_yn_f, 0x18D, 0x183);
        break;
    case 0x63:
        Push_work();
        break;
    }
}

void mc_card_move_0008(PLW *arg0);
void mc_card_move_0008(PLW *arg0) {
    switch (arg0->unk_004) {
    case 0:
        arg0->unk_004 += 1;
        arg0->unk_002 = 1;
        arg0->unk_020 = mc_w[1];
        /* fallthrough */
    case 1:
        if (op_dead_check((s32)arg0) == 0) {
            if (arg0->unk_020 != mc_w[1]) {
                arg0->unk_004 += 1;
                arg0->timer = 6;
                arg0->unk_020 = mc_w[1];
            } else if ((u8)arg0->unk_021 == mc_w[1]) {
                *(MCColor *)&arg0->alpha = op_argb_tbl[7];
            } else if (mc_vm_f & (1 << (u8)arg0->unk_021)) {
                *(MCColor *)&arg0->alpha = op_argb_tbl[13];
            } else {
                *(MCColor *)&arg0->alpha = op_argb_tbl[5];
            }
        }
        break;
    case 2:
        if (op_dead_check((s32)arg0) == 0) {
            arg0->timer -= 1;
            if (arg0->timer <= 0) {
                arg0->unk_004 = 1;
            }
        }
        break;
    case 0x63:
        Push_work();
        break;
    }
}

void mc_card_move_0009(PLW *arg0);
void mc_card_move_0009(PLW *arg0) {
    switch (arg0->unk_004) {
    case 0:
        arg0->unk_004 += 1;
        arg0->unk_002 = 1;
        arg0->disp_flags |= 0x400;
        *(MCColor *)&arg0->alpha = op_argb_tbl[1];
        arg0->unk_020 = mc_w[1];
        arg0->unk_034 = mc_w[1] * -0xC8;
        /* fallthrough */
    case 1:
        if ((op_dead_check((s32)arg0) == 0) && (arg0->unk_020 != mc_w[1])) {
            arg0->unk_004 += 1;
            arg0->timer = 6;
            arg0->unk_020 = mc_w[1];
        }
        break;
    case 2:
        if (op_dead_check((s32)arg0) == 0) {
            arg0->timer -= 1;
            if (arg0->timer <= 0) {
                arg0->unk_004 = 1;
                arg0->unk_034 = mc_w[1] * -0xC8;
            }
        }
        break;
    case 0x63:
        Push_work();
        break;
    }
}

void mc_card_move_0010(PLW *wk); /* D16: PLW like the matched siblings; a2/a3 are written before use */
extern f32 card_move_0010_pos[][2];
void mc_card_move_0010(PLW *wk) {
    s8 st = wk->unk_004;
    f32 f;
    switch (st) {
    case 0:
        wk->unk_004 = st + 1;
        wk->unk_002 = 1;
        wk->disp_flags |= 0x406;
        *(MCColor *)((u8 *)wk + 0x60) = op_argb_tbl[2];
        wk->unk_07C = 360.0f;
        wk->unk_080 = 360.0f;
        wk->timer = 10;
        f = wk->unk_07C;
        wk->unk_070 = f / (f32)wk->timer;
        f = wk->unk_080;
        wk->unk_074 = f / (f32)wk->timer;
        wk->unk_030 = 50.0f;
        wk->unk_034 = 30.0f;
        wk->unk_038 = 150.0f;
        wk->unk_054 = card_move_0010_pos[mc_w[1]][0];
        wk->unk_058 = card_move_0010_pos[mc_w[1]][1];
        wk->unk_05C = -880.0f;
        wk->unk_054 = (wk->unk_054 - wk->unk_030) / (f32)wk->timer;
        wk->unk_058 = (wk->unk_058 - wk->unk_034) / (f32)wk->timer;
        wk->unk_05C = (wk->unk_05C - wk->unk_038) / (f32)wk->timer;
    case 1:
        if (op_dead_check(wk) == 0) {
            wk->timer--;
            if (wk->timer <= 0) {
                wk->unk_004++;
                wk->unk_080 = 0.0f;
                wk->unk_07C = 0.0f;
                wk->timer2 = 0;
                wk->unk_038 = -880.0f;
            } else {
                wk->unk_07C = wk->unk_07C - wk->unk_070;
                wk->unk_080 = wk->unk_080 - wk->unk_074;
                wk->unk_030 = wk->unk_030 + wk->unk_054;
                wk->unk_034 = wk->unk_034 + wk->unk_058;
                wk->unk_038 = wk->unk_038 + wk->unk_05C;
            }
        }
        break;
    case 2:
        if (op_dead_check(wk) == 0) {
            wk->timer2 += 4;
            if (wk->timer2 > 0x168) {
                wk->timer2 = 0;
            }
            wk->unk_07C = wk->timer2 * 2;
            wk->unk_080 = wk->timer2;
            wk->unk_030 = card_move_0010_pos[mc_w[1]][0];
            wk->unk_034 = card_move_0010_pos[mc_w[1]][1];
        }
        break;
    case 0x63:
        Push_work(wk);
        break;
    }
}

void mc_card_move_0011(PLW *wk); /* D16: PLW like the matched siblings; a2/a3 are written before use */
void mc_card_move_0011(PLW *wk) {
    switch (wk->unk_004) {
    case 0:
        if (op_dead_check((s32)wk) == 0 && Sys->unk_000[6] == 6) {
            wk->unk_004 += 1;
            wk->unk_002 = 1;
            wk->disp_flags |= 0x406;
            *(MCColor *)&wk->alpha = op_argb_tbl[2];
            wk->unk_07C = 360.0f;
            wk->unk_080 = 360.0f;
            wk->timer = 10;
            { f32 f = wk->unk_07C; wk->unk_070 = f / (f32)wk->timer; }
            { f32 g = wk->unk_080; wk->unk_074 = g / (f32)wk->timer; }
            wk->unk_030 = 50.0f;
            wk->unk_034 = 30.0f;
            wk->unk_038 = 150.0f;
            wk->unk_054 = -300.0f;
            wk->unk_058 = 90.0f;
            wk->unk_05C = -880.0f;
            wk->unk_054 = (wk->unk_054 - wk->unk_030) / (f32)wk->timer;
            wk->unk_058 = (wk->unk_058 - wk->unk_034) / (f32)wk->timer;
            wk->unk_05C = (wk->unk_05C - wk->unk_038) / (f32)wk->timer;
        } else {
            break;
        }
        /* fallthrough */
    case 1:
        if (op_dead_check((s32)wk) == 0) {
            wk->timer -= 1;
            if (wk->timer <= 0) {
                wk->unk_004 += 1;
                wk->unk_080 = 0.0f;
                wk->unk_07C = 0.0f;
                wk->timer2 = 0;
                wk->unk_030 = -300.0f;
                wk->unk_034 = 90.0f;
                wk->unk_038 = -880.0f;
            } else {
                wk->unk_07C = wk->unk_07C - wk->unk_070;
                wk->unk_080 = wk->unk_080 - wk->unk_074;
                wk->unk_030 = wk->unk_030 + wk->unk_054;
                wk->unk_034 = wk->unk_034 + wk->unk_058;
                wk->unk_038 = wk->unk_038 + wk->unk_05C;
            }
        }
        break;
    case 2:
        if (op_dead_check((s32)wk) == 0) {
            if (M2C_FIELD(Sys, s16 *, 0xA) >= 100) {
                wk->unk_002 = 0;
                wk->unk_004 = 0x63;
            } else {
                wk->timer2 += 4;
                if (wk->timer2 > 360) {
                    wk->timer2 = 0;
                }
                wk->unk_07C = (f32)(wk->timer2 * 2);
                wk->unk_080 = (f32)wk->timer2;
            }
        }
        break;
    case 0x63:
        Push_work(wk);
        break;
    }
}

typedef struct { f32 x, y, z; } MCPos3;
extern MCPos3 op_p3_tbl[];
void mc_card_move_0012(PLW *arg0);
void mc_card_move_0012(PLW *arg0) {
    switch (arg0->unk_004) {
    case 0:
        arg0->unk_004 += 1;
        arg0->unk_002 = 1;
        arg0->disp_flags |= 0x410;
        *(MCColor *)&arg0->alpha = op_argb_tbl[1];
        *(MCPos3 *)&arg0->unk_048 = op_p3_tbl[1];
        arg0->unk_048 = M2C_FIELD(Sys, s16 *, 0xA) / 100.0f;
        break;
    case 1:
        if (op_dead_check((s32)arg0) == 0) {
            arg0->unk_048 = M2C_FIELD(Sys, s16 *, 0xA) / 100.0f;
        }
        break;
    case 0x63:
        Push_work();
        break;
    }
}

extern u8 model_work[];
void mc_card_move_0013(PLW *arg0);
void mc_card_move_0013(PLW *arg0) {
    switch (arg0->unk_004) {
    case 0:
        arg0->unk_004 += 1;
        arg0->unk_002 = 0;
        arg0->unk_030 = (u8)arg0->unk_021 * -0x64;
        /* fallthrough */
    case 1:
        if (op_dead_check((s32)arg0) == 0) {
            s32 base = 8;
            switch ((u8)arg0->unk_021) {
            case 0:
                arg0->unk_002 = 1;
                base += (s16)(M2C_FIELD(Sys, s16 *, 0xA) % 10);
                arg0->unk_088 = base;
                arg0->unk_02C = model_work + 0x40;
                break;
            case 1:
                if (M2C_FIELD(Sys, s16 *, 0xA) < 0xA) {
                    arg0->unk_002 = 0;
                } else {
                    arg0->unk_002 = 1;
                    base += (s16)((M2C_FIELD(Sys, s16 *, 0xA) / 10) % 10);
                    arg0->unk_088 = base;
                    arg0->unk_02C = model_work + 0x40;
                }
                break;
            case 2:
                if (M2C_FIELD(Sys, s16 *, 0xA) / 100 != 0) {
                    arg0->unk_002 = 1;
                    arg0->unk_088 = 9;
                    arg0->unk_02C = model_work + 0x40;
                }
                break;
            }
        }
        break;
    case 0x63:
        Push_work(arg0);
        break;
    }
}

extern void (*auto_save_jmp__1583[])();
extern struct { s8 a; s8 b; u8 c; s8 d; } mc_card_set00_tbl[];
static void mc_card_set00(void) {
    s8 i;
    PLW *p;
    struct { s8 a; s8 b; u8 c; s8 d; } *t;

    sel_item00_set();
    t = (void *)mc_card_set00_tbl;
    for (i = 0; i < 11U; i++) {
        p = (PLW *)Pull_work(0, 3, 0);
        if (p == 0) {
            return;
        }
        p->move = (void *)mc_card_move;
        p->disp_flags = 0x401;
        p->unk_002 = 0;
        p->vel_x = t->a;
        p->unk_023 = t->b;
        p->unk_088 = *(s16 *)&p->vel_x;
        p->unk_02C = model_work + 0x40;
        p->unk_021 = t->c;
        p->unk_022 = t->d;
        if (p->vel_x == 3) {
            *(MCColor *)&p->alpha = op_argb_tbl[4];
        } else {
            *(MCColor *)&p->alpha = op_argb_tbl[0];
        }
        *(MCPos3 *)&p->unk_030 = op_p3_tbl[0];
        *(MCPos3 *)&p->unk_07C = op_p3_tbl[1];
        p->timer = 0;
        p->timer2 = 0;
        t++;
    }
    option_bg_set(0xC);
}

typedef struct { s8 a; s8 b; u8 c; u8 d; } MCSet01;
extern MCSet01 mc_card_set01_tbl[6];
extern MCSet01 mc_card_set01_tbl1[2];
static void mc_card_set01(s8 arg0);
static void mc_card_set01(s8 arg0) {
    s32 i;
    PLW *p;
    MCSet01 *t;

    t = mc_card_set01_tbl;
    for (i = 0; (s8)i < 6U; i = (s8)(i + 1)) {
        p = (PLW *)Pull_work(0, 3, 0);
        if (p == 0) {
            return;
        }
        p->move = (void *)mc_card_move;
        p->disp_flags = 0x401;
        p->unk_002 = 0;
        p->vel_x = t->a;
        p->unk_023 = t->b;
        p->unk_088 = *(s16 *)&p->vel_x;
        p->unk_02C = model_work + 0x40;
        p->unk_021 = t->c;
        p->unk_022 = t->d;
        *(MCColor *)&p->alpha = op_argb_tbl[0];
        *(MCPos3 *)&p->unk_030 = op_p3_tbl[0];
        *(MCPos3 *)&p->unk_07C = op_p3_tbl[1];
        p->timer = 0;
        p->timer2 = 0;
        t++;
    }
    p = (PLW *)Pull_work(0, 3, 0);
    if (p == 0) {
        return;
    }
    p->move = (void *)mc_card_move;
    p->disp_flags = 0x401;
    p->unk_002 = 0;
    p->vel_x = 0;
    p->unk_023 = 1;
    p->unk_088 = *(s16 *)&p->vel_x;
    p->unk_02C = model_work + 0x40;
    p->unk_021 = 0;
    if (i != 0) {
        *(MCColor *)&p->alpha = op_argb_tbl[7];
    } else {
        *(MCColor *)&p->alpha = op_argb_tbl[9];
        p->disp_flags |= 0x20;
    }
    *(MCPos3 *)&p->unk_030 = op_p3_tbl[0];
    *(MCPos3 *)&p->unk_07C = op_p3_tbl[1];
    p->timer = 0;
    p->timer2 = 0;
    p = (PLW *)Pull_work(0, 3, 0);
    if (p == 0) {
        return;
    }
    p->move = (void *)mc_card_move;
    p->disp_flags = 0x401;
    p->unk_002 = 0;
    p->unk_023 = 1;
    p->vel_x = 3;
    p->unk_088 = *(s16 *)&p->vel_x;
    p->unk_02C = model_work + 0x40;
    *(MCColor *)&p->alpha = op_argb_tbl[4];
    *(MCPos3 *)&p->unk_030 = op_p3_tbl[0];
    p = (PLW *)Pull_work(0, 3, 0);
    if (p == 0) {
        return;
    }
    p->move = (void *)mc_card_move;
    p->disp_flags = 0x401;
    p->unk_002 = 0;
    p->vel_x = mc_card_set01_tbl1[arg0].a;
    p->unk_023 = mc_card_set01_tbl1[arg0].b;
    p->unk_088 = *(s16 *)&p->vel_x;
    p->unk_02C = model_work + 0x40;
    p->unk_021 = mc_card_set01_tbl1[arg0].c;
    *(MCColor *)&p->alpha = op_argb_tbl[0];
    *(MCPos3 *)&p->unk_030 = op_p3_tbl[0];
    *(MCPos3 *)&p->unk_07C = op_p3_tbl[1];
    p->timer = 0;
    p->timer2 = 0;
    sel_item00_set();
    option_bg_set(0x11);
}

static void mc_card_yn_set(s8 arg0) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 3, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(), 0x10) = mc_card_move;
        M2C_FIELD(temp_v0, s32 *, 0x28) = 0x401;
        M2C_FIELD(temp_v0, s8 *, 2) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x23) = 7;
        M2C_FIELD(temp_v0, s16 *, 0x1C) = 0;
        M2C_FIELD(temp_v0, s16 *, 0x1E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x21) = arg0;
    }
}

static void auto_save_window(void);
s32 AutoSave(void);
s32 AutoSave(void) {
    s32 temp_s0;

    temp_s0 = ((s32 (*)())auto_save_jmp__1583[Sys->unk_000[6]])();
    if (Sys->unk_000[6] != 0) {
        auto_save_window();
    }
    return temp_s0;
}

M2C_UNK auto_mes_disp(M2C_UNK arg0);
extern s8 secret_no;
s32 auto_save10(void);
s32 auto_save10(void) {
    s32 i;

    auto_mes_disp((u8)(secret_no + 0xE));
    if (M2C_FIELD(Sys, s16 *, 8) == 0) {
        if (Sys->unk_158[0x1E] != 0) {
            M2C_FIELD(Sys, s16 *, 8) = 0x258;
            for (i = 0; i < 5; i++) {
                if (Sys->unk_158[0x1E] & (1 << i)) {
                    secret_no = i;
                    Sys->unk_158[0x1E] &= ~(1 << i);
                    break;
                }
            }
        } else {
            if (CS_Option_Work.unk_00[0x6] == 0) {
                Sys->unk_03B[7] = 0;
                return 0;
            }
            Sys->unk_000[6] = 1;
            M2C_FIELD(Sys, s16 *, 8) = 0x3C;
            vms_routine = 0;
        }
    } else {
        if (joy_ok_ck() != 0 || joy_cancel_ck() != 0) {
            M2C_FIELD(Sys, s16 *, 8) = 0;
        } else {
            M2C_FIELD(Sys, s16 *, 8) -= 1;
        }
    }
    return 1;
}

extern s32 UsePlayer[2];
s32 auto_save00(void);
s32 auto_save00(void) {
    extern s32 msg_no;
    s32 i;

    Sys->unk_03B[7] = 1;
    if (Sys->unk_158[0x1E] != 0) {
        Sys->unk_000[6] = 0xC;
        M2C_FIELD(Sys, s16 *, 8) = 0x12C;
        secret_no = 0;
        if (Sys->unk_158[0x1E] & 1) {
            CS_Option_Work.unk_00[0xD] = 1;
            CS_Option_Work.unk_1F |= 1;
            CS_Option_Work.unk_00[0xA] = 1;
        }
        if (Sys->unk_158[0x1E] & 2) {
            UsePlayer[1] |= 1 << (Sys->unk_13F[8] - 0x20);
            CS_Option_Work.unk_1F |= 2;
        }
        if (Sys->unk_158[0x1E] & 4) {
            CS_Option_Work.unk_40[0x10] = 1;
        }
        if (Sys->unk_158[0x1E] & 8) {
            CS_Option_Work.unk_40[0xE] = 1;
        }
        if (Sys->unk_158[0x1E] & 0x10) {
            CS_Option_Work.unk_40[0xF] = 1;
        }
        for (i = 0; i < 5; i++) {
            if (Sys->unk_158[0x1E] & (1 << i)) {
                secret_no = i;
                Sys->unk_158[0x1E] &= ~(1 << i);
                break;
            }
        }
    } else {
        if (CS_Option_Work.unk_00[0x6] == 0) {
            Sys->unk_03B[7] = 0;
            return 0;
        }
        Sys->unk_000[6] = 1;
        M2C_FIELD(Sys, s16 *, 8) = 0x3C;
        vms_routine = 0;
    }
    nfInit(0);
    msg_no = 0;
    return 1;
}

s32 auto_save01(void);
s32 auto_save01(void) {
    extern s32 msg_no;
    s32 temp_v0;

    if (Sys->unk_03B[0x10] != 0) {
        msg_no = 5;
        Sys->unk_000[6] = 8;
        return 1;
    }
    auto_mes_disp(0xB);
    if (M2C_FIELD(Sys, s16 *, 8) > 0) {
        M2C_FIELD(Sys, s16 *, 8) -= 1;
        return 1;
    }
    temp_v0 = Vms_exist_check(0, Sys->unk_03B[0xF]);
    switch (temp_v0) {                              /* irregular */
    case -1:
        break;
    case 0:
        Sys->unk_000[6] = 6;
        vms_routine = 0;
        break;
    case -255:
        msg_no = 7;
        Sys->unk_000[6] = 8;
block_18:;
        break;
    case -251:
        msg_no = 2;
        Sys->unk_000[6] = 8;
        goto block_18;
    case -253:
        msg_no = 9;
        Sys->unk_000[6] = 8;
        goto block_18;
    case -191:
        msg_no = 6;
        Sys->unk_000[6] = 8;
        goto block_18;
    default:
        msg_no = 4;
        Sys->unk_000[6] = 8;
        goto block_18;
    }
    return 1;
}

s32 auto_save02(void) {
    return 1;
}

s32 auto_save03(void) {
    return 1;
}

s32 auto_save04(void) {
    return 1;
}

s32 auto_save05(void) {
    return 1;
}

s32 auto_save06(void);
s32 auto_save06(void) {
    extern s32 msg_no;

    auto_mes_disp(0);
    switch (bupSaveData(Sys->unk_03B[0xF])) {
    case -1:
        break;
    case 0:
        Sys->unk_000[6] = 0xB;
        M2C_FIELD(Sys, s16 *, 8) = 0x3C;
        break;
    case -255:
        msg_no = 7;
        Sys->unk_000[6] = 8;
        break;
    case -253:
        msg_no = 9;
        Sys->unk_000[6] = 8;
        break;
    case -191:
        msg_no = 6;
        Sys->unk_000[6] = 8;
        break;
    default:
        msg_no = (Sys->unk_03B[0xF] < 2) ? 4 : 10;
        Sys->unk_000[6] = 8;
        break;
    }
    return 1;
}

s32 auto_save07(void) {
    return 1;
}

extern u8 msg_no;
s32 auto_save08(void);
s32 auto_save08(void) {
    auto_mes_disp(msg_no);
    if ((joy_ok_ck() != 0) || (joy_cancel_ck() != 0)) {
        CS_Option_Work.unk_00[0x6] = 0;
        Sys->unk_03B[0xF] = 3;
        Sys->unk_03B[7] = 0;
        return 0;
    }
    return 1;
}

s32 auto_save09(void) {
    return 1;
}

s32 auto_save0a(void) {
    return 1;
}

s32 auto_save0b(void);
s32 auto_save0b(void) {
    s16 temp_v0;

    auto_mes_disp(0xC);
    temp_v0 = M2C_FIELD(Sys, s16 *, 8) - 1;
    M2C_FIELD(Sys, s16 *, 8) = temp_v0;
    if (temp_v0 == 0 || joy_ok_ck() != 0 || joy_cancel_ck() != 0) {
        Sys->unk_03B[0x11] = 1;
        Sys->unk_03B[7] = 0;
        return 0;
    }
    return 1;
}

void nfDisp(char *, f32, f32, f32);
extern char **auto_mes_tbl[];
extern s8 auto_mes_cnt[];
extern char anon_1818[];
extern char anon_1819[];
extern char anon_1820[];
extern char anon_1821[];
extern char anon_1822[];
extern char anon_1823[];
extern char anon_1824[];
extern char anon_1825[];
M2C_UNK auto_mes_disp(M2C_UNK arg0) {
    char buf[32];
    char **tbl;
    s32 i;
    s32 cnt;
    s32 y;
    s32 y0;
    u32 x;
    u8 n;
    char *s;

    nfSetColor(0);
    switch ((u8)arg0) {
    case 0:
    case 2:
    case 7:
    case 9:
    case 12:
        if (Sys->unk_03B[0xF] == 2) {
            arg0 = (u8)(arg0 + 1);
        }
        break;
    }
    tbl = auto_mes_tbl[(u8)arg0];
    cnt = auto_mes_cnt[(u8)arg0];
    y0 = (0x1E0 - cnt * 25) / 2;
    y = y0;
    for (i = 0; i < cnt; i++) {
        s = tbl[i];
        nfDisp(s, (s32)((u32)(0x280 - strlen(s) * 10) / 2), y, 11.91f);
        y += 25;
    }
    nfSetColor(4);
    n = arg0;
    switch (n) {
    case 2:
        y = 4;
        x = 10;
        goto disp1;
    case 3:
        y = 3;
        x = 10;
        goto disp1;
    case 9:
        y = 5;
        x = 15;
    disp1:
        i = (u32)(0x280 - strlen(tbl[y]) * 10) / 2;
        sprintf(buf, anon_1818, 0x6E);
        nfDisp(buf, (s32)(i + x * 10), y0 + y * 25, 11.91f);
        break;
    }
    switch (n) {
    case 0:
        y = 2;
        x = 20;
        goto disp2;
    case 2:
        y = 2;
        x = 20;
        goto disp2;
    case 4:
        y = 2;
        x = 20;
        goto disp2;
    case 5:
        y = 2;
        x = 10;
        goto disp2;
    case 7:
        y = 2;
        x = 20;
        goto disp2;
    case 9:
        y = 2;
        x = 10;
        goto disp2;
    case 12:
        y = 3;
        x = 20;
    disp2:
        i = (u32)(0x280 - strlen(tbl[y]) * 10) / 2;
        sprintf(buf, anon_1819, Sys->unk_03B[0xF] == 0 ? 0x31 : 0x32);
        nfDisp(buf, (s32)(i + x * 10), y0 + y * 25, 11.91f);
        break;
    }
    nfSetColor(2);
    switch (n) {
    case 14:
        nfDisp(anon_1820, (s32)((u32)(0x280 - strlen(tbl[i = 0]) * 10) / 2), y0, 11.91f);
        nfDisp(anon_1821, (s32)((u32)(0x280 - strlen(tbl[i = 2]) * 10) / 2 + 190), y0 + 50, 11.91f);
        break;
    case 15:
        nfDisp(Sys->unk_13F[8] == 0x2D ? anon_1822 : anon_1823, (s32)((u32)(0x280 - strlen(tbl[i = 0]) * 10) / 2), y0, 11.91f);
        break;
    case 16:
        nfDisp(anon_1824, (s32)((u32)(0x280 - strlen(tbl[i = 0]) * 10) / 2), y0, 11.91f);
        break;
    case 17:
        nfDisp(anon_1825, (s32)((u32)(0x280 - strlen(tbl[i = 0]) * 10) / 2), y0, 11.91f);
        break;
    case 18:
        nfDisp(anon_1820, (s32)((u32)(0x280 - strlen(tbl[i = 1]) * 10) / 2 + 200), y0 + 25, 11.91f);
        break;
    }
}

M2C_UNK cpBeta(f32 *);
static void auto_save_window(void) {
    union {
        f32 f[12];
        s32 i[12];
    } u;

    u.f[0] = 64.0f;
    u.f[1] = 96.0f;
    u.f[6] = 576.0f;
    u.f[7] = 384.0f;
    u.f[8] = 11.92f;
    u.f[2] = 11.92f;
    u.i[11] = 0xFF000000;
    u.i[5] = 0xFF000000;
    cpBeta(u.f);

    u.f[0] = 62.0f;
    u.f[1] = 94.0f;
    u.f[6] = 578.0f;
    u.f[7] = 386.0f;
    u.f[8] = 11.93f;
    u.f[2] = 11.93f;
    u.i[11] = -1;
    u.i[5] = -1;
    cpBeta(u.f);
}
