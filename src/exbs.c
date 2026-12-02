#include "common.h"
#include "plw.h"
void exbs_set_move02(PLW *wk); /* D16: a0 accesses fit PLW */
void exbs_set_move03(PLW *wk); /* D16: a0 accesses fit PLW */
PLW *Pull_work(s32 parent, s32 kind, s32 mode); /* D16: object work (handler at PLW.move 0x10); pull.c returns it as void * */
extern void (*exbs_set_move_tbl__348[])();
static void exbs_set_move();
#include "m2c.h"
extern struct { s16 x, y; } dm_mespos_tbl[];
extern u8 ending_code;
extern s16 ending_timer;
extern u8 ending_vol;
extern f32 ending_vol_d;
void ending_sl_vo_work_init();
extern u8 exbs_set04_tbl[];
static void exbs_set04();
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
static s32 ending_set_sub(s32 *arg0_, s32 arg1);
extern M2C_UNK exbs_set01_tbl;
static void exbs_set01();
s32 StaffrollMain();
void ending_stuf();

extern void (*ending_main_jmp__38[])();
void EndingMainMove(void);
void EndingMainMove(void) {
    ending_main_jmp__38[Sys->unk_000[3]]();
}

static void to_staff_init();
void draw_dm23();
extern CS_OPTION_WORK CS_Option_Work;
extern s8 ending_window;
extern s32 ending_mes_no;
void ending_init(void);
void ending_init(void) {
    s8 temp_v1;

    if (LoadBusyCheck() == 0) {
        if (M2C_FIELD(Sys, s8 *, 0x17F) != 0) {
            Sys->unk_000[3] = 2;
            Sys->unk_03B[0xCE] = 0;
            to_staff_init();
            if (CS_Option_Work.unk_40[0xE] == 0) {
                M2C_FIELD(Sys, s8 *, 0x176) = (s8) (M2C_FIELD(Sys, s8 *, 0x176) | 8);
            }
            return;
        }
            Sys->unk_000[3] += 1;
            Sys->unk_000[7] = 0;
            Sys->unk_000[6] = 0;
            Sys->unk_000[5] = 0;
            Sys->unk_000[4] = 0;
            M2C_FIELD(Sys, s16 *, 0x16) = 0;
            M2C_FIELD(Sys, s16 *, 0x14) = 0;
            M2C_FIELD(Sys, s16 *, 0x12) = 0;
            M2C_FIELD(Sys, s16 *, 0x10) = 0;
            M2C_FIELD(Sys, s16 *, 0xE) = 0;
            M2C_FIELD(Sys, s16 *, 0xC) = 0;
            M2C_FIELD(Sys, s16 *, 0xA) = 0;
            M2C_FIELD(Sys, s16 *, 8) = 0;
            Sys->unk_000[0x2E] = 1;
            Sys->unk_03B[0xD7] = 1;
            Palette_Init();
            Texture_Init();
            Work_init_all();
            LoadReqKill();
            camera_init(0);
            bg_set(0);
            fog_init(0);
            light_set(0);
            M2C_FIELD(Sys, s16 *, 0x16) = (s16) ((s8) Sys->unk_03B[0xCE] % 5);
            temp_v1 = Sys->unk_03B[0xCE];
            switch (temp_v1) {
            case 4:
                load(0x1D);
                M2C_FIELD(Sys, s16 *, 0x16) = 4;
                sdDemoVoiceLoadN(3);
                break;
            case 3:
                load(0x1E);
                M2C_FIELD(Sys, s16 *, 0x16) = 3;
                sdDemoVoiceLoadN(2);
                break;
            }
            nfInit(0);
            load_demo_message();
            ending_window = 0;
            Work_move(5);
            Work_move(3);
            Work_move(6);
            GameTransSet((s32 *) draw_dm23);
            ending_timer = 0;
            ending_vol = 0;
            ending_vol_d = 0;
            ending_code = 0;
            ending_mes_no = -1;
    }
}

extern void (*ending_move_jp__60[])();
void ending_move();
void ending_move(void) {
    ending_move_jp__60[M2C_FIELD(Sys, s16 *, 0x16)]();
}

void ending_cut_sub(void);
s32 Dm20_01_set();
s32 Dm21_set();
void nmnm_ending(void);
void nmnm_ending(void) {
    s8 temp_a3;

    if (Start_demo_cut() != 0) {
        ending_cut_sub();
    }
    temp_a3 = Sys->unk_000[4];
    switch (temp_a3) {
    case 0:
        Sys->unk_000[4] = 3;
        break;
    case 1:
        Sys->unk_000[4] = 2;
        M2C_FIELD(Sys, s16 *, 8) = 0x1F;
        screen_fade_set(-1, 0x1E, 1);
        sdStreamFadeOutN(0x1E);
        sdAllSoundOffN();
        break;
    case 2:
        M2C_FIELD(Sys, s16 *, 8) = (s16) (M2C_FIELD(Sys, s16 *, 8) - 1);
        if (M2C_FIELD(Sys, s16 *, 8) <= 0) {
            Sys->unk_000[4] = 5;
            break;
        }
        break;
    case 3:
        if (Dm20_01_set() != 0) {
            Sys->unk_000[4] += 1;
            break;
        }
        break;
    case 4:
        if (Dm21_set() != 0) {
            Sys->unk_000[4] += 1;
            break;
        }
        break;
    case 5:
        Sys->unk_000[3] += 1;
        to_staff_init();
        break;
    }
}

void nmbs_ending(void);
void nmbs_ending(void) {
    s8 temp_a3;

    if (Start_demo_cut() != 0) {
        ending_cut_sub();
    }
    temp_a3 = Sys->unk_000[4];
    switch (temp_a3) {                              /* irregular */
    case 0:
        Sys->unk_000[4] = 3;
        break;
    case 1:
        Sys->unk_000[4] = 2;
        M2C_FIELD(Sys, s16 *, 8) = 0x1F;
        screen_fade_set(-1, 0x1E, 1);
        sdStreamFadeOutN(0x1E);
        sdAllSoundOffN();
        break;
    case 2:
        M2C_FIELD(Sys, s16 *, 8) = (s16) (M2C_FIELD(Sys, s16 *, 8) - 1);
        if (M2C_FIELD(Sys, s16 *, 8) <= 0) {
            Sys->unk_000[4] = 4;
            break;
        }
        break;
    case 3:
        if (Dm23_set() != 0) {
            Sys->unk_000[4] += 1;
            break;
        }
        break;
    case 4:
        Sys->unk_000[3] += 1;
        to_staff_init();
        break;
    }
}

static void ending_camera_shake_set(s16 arg0);
void ending_sl_vo_init(s32 arg0, s32 arg1, s32 arg2);
void ending_sl_vo_move(void);
static void exbs_set00(void);
static void exbs_set03(void);
static void exbs_set07(void);
static void ending_mes_sub(s32 arg0, M2C_UNK arg1, s64 arg2);
extern s8 ending_free;
static void ending_camera_shake(void);
static void exbs_set05(s64 arg0);
s32 second_ending(void);
extern u8 g_mv01_tm[];
void exbs_g_ending(void);
void exbs_g_ending(void) {
    s16 temp_a0;
    s8 *temp_a1;
    s8 temp_v1;

    if (Start_demo_cut() != 0) {
        ending_cut_sub();
    }
    temp_v1 = Sys->unk_000[4];
    temp_a1 = &Sys->unk_000[4];
    switch (temp_v1) {
    case 0:
        Sys->unk_000[4] = 3;
        Sys->unk_000[5] = 0;
        M2C_FIELD(Sys, s16 *, 8) = 0;
        M2C_FIELD(Sys, s16 *, 0xA) = 0;
        M2C_FIELD(Sys, s16 *, 0x14) = 0;
        exbs_set00();
        ending_free = 0;
        CpSnd_stream_play(0x23);
        CpSnd_sl_vo_Req(0, 8, 0);
        screen_fade_set(-0x01000000, 0xA, 0);
        break;
    case 1:
        Sys->unk_000[4] = 2;
        M2C_FIELD(Sys, s16 *, 8) = 0x1F;
        screen_fade_set(-1, 0x1E, 1);
        sdStreamFadeOutN(0x1E);
        sdAllSoundOffN();
        break;
    case 2:
        M2C_FIELD(Sys, s16 *, 8) = (s16) (M2C_FIELD(Sys, s16 *, 8) - 1);
        if (M2C_FIELD(Sys, s16 *, 8) <= 0) {
            Sys->unk_000[3] += 1;
            to_staff_init();
        }
        break;
    case 3:
        M2C_FIELD(Sys, s16 *, 8) = (s16) (M2C_FIELD(Sys, s16 *, 8) + 1);
        temp_a0 = M2C_FIELD(Sys, s16 *, 8);
        if (temp_a0 >= 0x258) {
            Sys->unk_000[4] = 4;
            M2C_FIELD(Sys, s16 *, 0x14) = 0;
            M2C_FIELD(Sys, s16 *, 8) = 0x82;
            ending_free = 1;
            CpSnd_sl_vo_Req(2, 8, 0);
            exbs_set07();
        } else if (temp_a0 >= (((s16 *)g_mv01_tm)[M2C_FIELD(Sys, s16 *, 0x14)])) {
            ending_free ^= 1;
            if (ending_free != 0) {
                CpSnd_sl_vo_Req(2, 8, 0);
                exbs_set05(M2C_FIELD(Sys, s16 *, 0x14));
            } else {
                CpSnd_sl_vo_Req(1, 8, 0);
            }
            M2C_FIELD(Sys, s16 *, 0x14) = (s16) (M2C_FIELD(Sys, s16 *, 0x14) + 1);
        }
        ending_mes_sub(0x15, 0, /* s64+0x0 */ 1);
        break;
    case 4:
        M2C_FIELD(Sys, s16 *, 8) = (s16) (M2C_FIELD(Sys, s16 *, 8) - 1);
        if (M2C_FIELD(Sys, s16 *, 8) <= 0) {
            Sys->unk_000[4] = 5;
            exbs_set01();
            M2C_FIELD(Sys, s16 *, 0xA) = 0;
            ending_free = 0;
        }
        ending_mes_sub(-1, 2, /* s64+0x0 */ 0);
        break;
    case 5:
        if (M2C_FIELD(Sys, s16 *, 0xA) != 0) {
            Sys->unk_000[4] += 1;
            M2C_FIELD(Sys, s16 *, 8) = 1;
            screen_fade_set(-0x01000000, M2C_FIELD(Sys, s16 *, 8), 1);
        }
        break;
    case 6:
        M2C_FIELD(Sys, s16 *, 8) = (s16) (M2C_FIELD(Sys, s16 *, 8) - 1);
        if (M2C_FIELD(Sys, s16 *, 8) <= 0) {
            Sys->unk_000[4] = 8;
            M2C_FIELD(Sys, s16 *, 8) = 0x1E;
            screen_fade_set(-0x01000000, M2C_FIELD(Sys, s16 *, 8), 0);
        }
        break;
    case 8:
        M2C_FIELD(Sys, s16 *, 8) = (s16) (M2C_FIELD(Sys, s16 *, 8) - 1);
        if (M2C_FIELD(Sys, s16 *, 8) <= 0) {
            Sys->unk_000[4] = 9;
            M2C_FIELD(Sys, s16 *, 8) = 0x3C;
        }
        break;
    case 9:
        M2C_FIELD(Sys, s16 *, 8) = (s16) (M2C_FIELD(Sys, s16 *, 8) - 1);
        if (M2C_FIELD(Sys, s16 *, 8) <= 0) {
            Sys->unk_000[4] = 0xA;
            M2C_FIELD(Sys, s16 *, 8) = 0x5A;
            screen_fade_set(-1, M2C_FIELD(Sys, s16 *, 8), 1);
        }
        ending_mes_sub(0x16, 0, /* s64+0x0 */ 1);
        break;
    case 10:
        M2C_FIELD(Sys, s16 *, 8) = (s16) (M2C_FIELD(Sys, s16 *, 8) - 1);
        if (M2C_FIELD(Sys, s16 *, 8) <= 0) {
            Sys->unk_000[4] = 0xB;
            M2C_FIELD(Sys, s16 *, 8) = 0x5A;
            screen_fade_set(-1, M2C_FIELD(Sys, s16 *, 8), 0);
        }
        break;
    case 11:
        M2C_FIELD(Sys, s16 *, 8) = (s16) (M2C_FIELD(Sys, s16 *, 8) - 1);
        if (M2C_FIELD(Sys, s16 *, 8) <= 0) {
            Sys->unk_000[4] = 0xC;
            M2C_FIELD(Sys, s16 *, 8) = 0x5A;
            ending_free = 1;
            CpSnd_sl_vo_Req(2, 8, 0);
            exbs_set05(-1);
        }
        ending_mes_sub(-1, 2, /* s64+0x0 */ 0);
        break;
    case 12:
        M2C_FIELD(Sys, s16 *, 8) = (s16) (M2C_FIELD(Sys, s16 *, 8) - 1);
        if (M2C_FIELD(Sys, s16 *, 8) <= 0) {
            Sys->unk_000[4] = 0xD;
            M2C_FIELD(Sys, s16 *, 8) = 0x12C;
            exbs_set03();
            ending_camera_shake_set(2);
            M2C_FIELD(Sys, s16 *, 0x10) = 2;
            ending_free = 0;
            CpSnd_sl_vo_Req(5, 8, 0);
        }
        ending_mes_sub(-1, 2, /* s64+0x0 */ 0);
        break;
    case 13:
        M2C_FIELD(Sys, s16 *, 8) = (s16) (M2C_FIELD(Sys, s16 *, 8) - 1);
        if (M2C_FIELD(Sys, s16 *, 8) <= 0) {
            Sys->unk_000[4] = 0xE;
            M2C_FIELD(Sys, s16 *, 8) = 0x12C;
            exbs_set04();
            ending_camera_shake_set(1);
        }
        M2C_FIELD(Sys, s16 *, 0x10) = 2;
        ending_mes_sub(0x17, 0, /* s64+0x0 */ 1);
        break;
    case 14:
        M2C_FIELD(Sys, s16 *, 8) = (s16) (M2C_FIELD(Sys, s16 *, 8) - 1);
        if (M2C_FIELD(Sys, s16 *, 8) <= 0) {
            Sys->unk_000[4] = 0xF;
            M2C_FIELD(Sys, s16 *, 8) = 0x168;
            ending_camera_shake_set(2);
        }
        M2C_FIELD(Sys, s16 *, 0x10) = 2;
        ending_mes_sub(0x18, 0, /* s64+0x0 */ 1);
        break;
    case 15:
        M2C_FIELD(Sys, s16 *, 8) = (s16) (M2C_FIELD(Sys, s16 *, 8) - 1);
        if (M2C_FIELD(Sys, s16 *, 8) <= 0) {
            Sys->unk_000[4] = 0x10;
            M2C_FIELD(Sys, s16 *, 8) = 0x5A;
        }
        M2C_FIELD(Sys, s16 *, 0x10) = 2;
        ending_mes_sub(0x19, 0, /* s64+0x0 */ 1);
        break;
    case 16:
        M2C_FIELD(Sys, s16 *, 8) = (s16) (M2C_FIELD(Sys, s16 *, 8) - 1);
        if (M2C_FIELD(Sys, s16 *, 8) <= 0) {
            Sys->unk_000[4] = 0x11;
            M2C_FIELD(Sys, s16 *, 8) = 0x3C;
            screen_fade_set(-1, M2C_FIELD(Sys, s16 *, 8), 1);
        }
        M2C_FIELD(Sys, s16 *, 0x10) = 2;
        ending_mes_sub(0x19, 0, /* s64+0x0 */ 1);
        break;
    case 17:
        M2C_FIELD(Sys, s16 *, 8) = (s16) (M2C_FIELD(Sys, s16 *, 8) - 1);
        if (M2C_FIELD(Sys, s16 *, 8) <= 0) {
            Sys->unk_000[4] = 0x12;
            ending_sl_vo_init(0, 5, 0x78);
            sdStreamFadeOutN(0x3C);
        }
        M2C_FIELD(Sys, s16 *, 0x10) = 2;
        break;
    case 18:
        Sys->unk_000[5] = 1;
        if (second_ending() != 0) {
            Sys->unk_000[3] += 1;
            to_staff_init();
        }
        break;
    }
    ending_camera_shake();
    ending_sl_vo_move();
    Work_move(5);
    Work_move(3);
    Work_move(6);
    GameTransSet((s32 *) draw_dm23);
}

static void exbs_set11(void);
static void exbs_set14(void);
static M2C_UNK exbs_set10(void);
void exbs_set12(void);
static void exbs_set13(void);
void exbs_r_ending(M2C_UNK arg3);
void exbs_r_ending(M2C_UNK arg3) {
    s32 uninit_jtbl;
    s32 uninit_a3;
    s32 temp_v0;
    s8 *temp_a1;
    s8 temp_v1;

    temp_v0 = Start_demo_cut();
    if (temp_v0 != 0) {
        ending_cut_sub();
    }
    temp_v1 = Sys->unk_000[4];
    temp_a1 = &Sys->unk_000[4];
    switch (temp_v1) {
    case 0:
        *temp_a1 = 3;
        Sys->unk_000[5] = 0;
        M2C_FIELD(Sys, s16 *, 8) = 0;
        M2C_FIELD(Sys, s16 *, 0x10) = 0;
        exbs_set10();
        CpSnd_sl_vo_Req(0, 8, 0);
        CpSnd_stream_play(0x23);
        screen_fade_set(-0x10000, 0xA, 0);
        break;
    case 1:
        *temp_a1 = 2;
        M2C_FIELD(Sys, s16 *, 8) = 0x1F;
        screen_fade_set(-1, 0x1E, 1);
        sdStreamFadeOutN(0x1E);
        sdAllSoundOffN();
        break;
    case 2:
        M2C_FIELD(Sys, s16 *, 8) = (s16) (M2C_FIELD(Sys, s16 *, 8) - 1);
        if (M2C_FIELD(Sys, s16 *, 8) <= 0) {
            Sys->unk_000[3] += 1;
            to_staff_init();
        }
        break;
    case 3:
        M2C_FIELD(Sys, s16 *, 8) = (s16) (M2C_FIELD(Sys, s16 *, 8) + 1);
        if (M2C_FIELD(Sys, s16 *, 8) >= 0x1E0) {
            Sys->unk_000[4] = 4;
            M2C_FIELD(Sys, s16 *, 8) = 0x258;
            exbs_set11();
            ending_camera_shake_set(3);
            CpSnd_sl_vo_Req(2, 8, 0);
        }
        if (M2C_FIELD(Sys, s16 *, 8) >= 0xF0) {
            ending_mes_sub(0x20, 3, /* s64+0x0 */ 5);
        } else {
            ending_mes_sub(0x1F, 3, /* s64+0x0 */ 5);
        }
        break;
    case 4:
        M2C_FIELD(Sys, s16 *, 8) = (s16) (M2C_FIELD(Sys, s16 *, 8) - 1);
        if (M2C_FIELD(Sys, s16 *, 8) <= 0) {
            Sys->unk_000[4] += 1;
            M2C_FIELD(Sys, s16 *, 8) = 0x3C;
            screen_fade_set(-0x10000, M2C_FIELD(Sys, s16 *, 8), 1);
        }
        M2C_FIELD(Sys, s16 *, 0x10) = 2;
        break;
    case 5:
        M2C_FIELD(Sys, s16 *, 8) = (s16) (M2C_FIELD(Sys, s16 *, 8) - 1);
        if (M2C_FIELD(Sys, s16 *, 8) <= 0) {
            Sys->unk_000[4] += 1;
            M2C_FIELD(Sys, s16 *, 8) = 0x3C;
            exbs_set12();
            screen_fade_set(-0x10000, M2C_FIELD(Sys, s16 *, 8), 0);
            M2C_FIELD(Sys, s16 *, 0x10) = 0;
            CpSnd_sl_vo_Req(4, 8, 0);
        } else {
            M2C_FIELD(Sys, s16 *, 0x10) = 2;
        }
        break;
    case 6:
        M2C_FIELD(Sys, s16 *, 8) = (s16) (M2C_FIELD(Sys, s16 *, 8) - 1);
        if (M2C_FIELD(Sys, s16 *, 8) <= 0) {
            Sys->unk_000[4] = 7;
            M2C_FIELD(Sys, s16 *, 8) = 0xA0;
        }
        break;
    case 7:
        M2C_FIELD(Sys, s16 *, 8) = (s16) (M2C_FIELD(Sys, s16 *, 8) - 1);
        if (M2C_FIELD(Sys, s16 *, 8) <= 0) {
            Sys->unk_000[4] += 1;
            M2C_FIELD(Sys, s16 *, 8) = 1;
        }
        if (M2C_FIELD(Sys, s16 *, 8) == 0x46) {
            screen_fade_set(-0x10000, 0x1E, 1);
        }
        ending_mes_sub(0x24, 5, /* s64+0x0 */ 1);
        break;
    case 8:
        M2C_FIELD(Sys, s16 *, 8) = (s16) (M2C_FIELD(Sys, s16 *, 8) - 1);
        if (M2C_FIELD(Sys, s16 *, 8) <= 0) {
            Sys->unk_000[4] = 9;
            M2C_FIELD(Sys, s16 *, 8) = 0x1E;
            exbs_set13();
            CpSnd_sl_vo_Req(5, 8, 0);
            screen_fade_set(-0x10000, M2C_FIELD(Sys, s16 *, 8), 0);
        }
        break;
    case 9:
        M2C_FIELD(Sys, s16 *, 8) = (s16) (M2C_FIELD(Sys, s16 *, 8) - 1);
        if (M2C_FIELD(Sys, s16 *, 8) <= 0) {
            Sys->unk_000[4] = 0xA;
            M2C_FIELD(Sys, s16 *, 8) = 0x168;
        }
        ending_mes_sub(-1, 2, /* s64+0x0 */ 0);
        break;
    case 10:
        M2C_FIELD(Sys, s16 *, 8) = (s16) (M2C_FIELD(Sys, s16 *, 8) - 1);
        if (M2C_FIELD(Sys, s16 *, 8) <= 0) {
            Sys->unk_000[4] = 0xB;
            M2C_FIELD(Sys, s16 *, 8) = 0x168;
            exbs_set14();
        }
        ending_mes_sub(-1, 2, /* s64+0x0 */ 0);
        break;
    case 11:
        M2C_FIELD(Sys, s16 *, 8) = (s16) (M2C_FIELD(Sys, s16 *, 8) - 1);
        if (M2C_FIELD(Sys, s16 *, 8) <= 0) {
            Sys->unk_000[4] = 0xC;
            M2C_FIELD(Sys, s16 *, 8) = 0x5A;
        }
        ending_mes_sub(0x25, 5, /* s64+0x0 */ 0);
        break;
    case 12:
        M2C_FIELD(Sys, s16 *, 8) = (s16) (M2C_FIELD(Sys, s16 *, 8) - 1);
        if (M2C_FIELD(Sys, s16 *, 8) <= 0) {
            Sys->unk_000[4] = 0xD;
            M2C_FIELD(Sys, s16 *, 8) = 0x3C;
            screen_fade_set(-1, M2C_FIELD(Sys, s16 *, 8), 1);
        }
        ending_mes_sub(0x25, 5, /* s64+0x0 */ 0);
        break;
    case 13:
        M2C_FIELD(Sys, s16 *, 8) = (s16) (M2C_FIELD(Sys, s16 *, 8) - 1);
        if (M2C_FIELD(Sys, s16 *, 8) <= 0) {
            Sys->unk_000[4] = 0xE;
            ending_sl_vo_init(0, 5, 0x78);
            sdStreamFadeOutN(0x3C);
        }
        ending_mes_sub(0x25, 5, /* s64+0x0 */ 0);
        break;
    case 14:
        Sys->unk_000[5] = 1;
        if (second_ending() != 0) {
            Sys->unk_000[3] += 1;
            to_staff_init();
        }
        break;
    }
    ending_camera_shake();
    ending_sl_vo_move();
    Work_move(5);
    Work_move(3);
    Work_move(6);
    GameTransSet((s32 *) draw_dm23);
}

static M2C_UNK bs2_set00(void);
static void ending_mes_sub2(s8 arg0);
s32 second_ending(void) {
    s32 var_s0;

    var_s0 = 0;
    switch (Sys->unk_000[6]) {
    case 0:
        if (LoadBusyCheck() != 0) {
            return 0;
        }
        Sys->unk_000[6] += 1;
        Palette_Init();
        Texture_Init();
        Work_init_all();
        LoadReqKill();
        camera_init(0);
        bg_set(0);
        fog_init(0);
        light_set(0);
        nfInit(0);
        load(0x1F);
        M2C_FIELD(Sys, s16 *, 8) = 0x5A;
        screen_fade_set(-1, M2C_FIELD(Sys, s16 *, 8), 0);
        CpSnd_stream_play(0x21);
        ending_free = 0;
        bs2_set00();
    case 1:
        M2C_FIELD(Sys, s16 *, 8) = (s16) (M2C_FIELD(Sys, s16 *, 8) - 1);
        if (M2C_FIELD(Sys, s16 *, 8) <= 0) {
            Sys->unk_000[6] = 2;
            M2C_FIELD(Sys, s16 *, 8) = 0;
            ending_free = 0;
        }
        break;
    case 2:
    case 3:
    case 4:
        M2C_FIELD(Sys, s16 *, 8) = (s16) (M2C_FIELD(Sys, s16 *, 8) + 1);
        if (M2C_FIELD(Sys, s16 *, 8) >= ((s16 *)(g_mv01_tm + 0xC))[Sys->unk_000[6]]) {
            Sys->unk_000[6] += 1;
            M2C_FIELD(Sys, s16 *, 8) = 0;
            ending_free = 0;
        }
        ending_mes_sub2((s8) (Sys->unk_000[6] - 2));
        break;
    case 5:
        M2C_FIELD(Sys, s16 *, 8) = (s16) (M2C_FIELD(Sys, s16 *, 8) + 1);
        if (M2C_FIELD(Sys, s16 *, 8) >= ((s16 *)(g_mv01_tm + 0xC))[Sys->unk_000[6]]) {
            Sys->unk_000[6] += 1;
            M2C_FIELD(Sys, s16 *, 8) = 0x1F;
            ending_free = 0;
            screen_fade_set(-1, 0x1E, 1);
            sdStreamFadeOutN(0x3C);
        } else {
            ending_mes_sub2((s8) (Sys->unk_000[6] - 2));
        }
        break;
    case 6:
        M2C_FIELD(Sys, s16 *, 8) = (s16) (M2C_FIELD(Sys, s16 *, 8) - 1);
        if (M2C_FIELD(Sys, s16 *, 8) <= 0) {
            Sys->unk_000[6] = 7;
        }
        break;
    case 7:
        var_s0 = 1;
        M2C_FIELD(Sys, s16 *, 0x10) = 0;
        break;
    }
    return var_s0;
}

typedef struct {
    s16 time;
    s16 pad;
    f32 pos[3];
} ENDING_CAM_POS;
typedef struct {
    f32 v[3];
} ENDING_CAM_V3;
extern f32 cam_w[];
extern s16 ending_cam_max[4];
extern ENDING_CAM_POS *ending_cam_pos_adrs[4];
static void ending_camera_shake(void) {
    ENDING_CAM_POS *p;

    if (M2C_FIELD(Sys, s16 *, 0x10) != 0) {
        M2C_FIELD(Sys, s16 *, 0x10) -= 1;
        M2C_FIELD(Sys, s16 *, 0x12) += 1;
        if (M2C_FIELD(Sys, s16 *, 0x12) >= ending_cam_pos_adrs[M2C_FIELD(Sys, s16 *, 0xE)][M2C_FIELD(Sys, s16 *, 0xC)].time) {
            M2C_FIELD(Sys, s16 *, 0x12) = 0;
            M2C_FIELD(Sys, s16 *, 0xC) += 1;
            if (M2C_FIELD(Sys, s16 *, 0xC) >= ending_cam_max[M2C_FIELD(Sys, s16 *, 0xE)]) {
                M2C_FIELD(Sys, s16 *, 0xC) = 0;
            }
        }
        p = (ENDING_CAM_POS *)((s32)ending_cam_pos_adrs[M2C_FIELD(Sys, s16 *, 0xE)] + (M2C_FIELD(Sys, s16 *, 0xC) << 4));
        *(ENDING_CAM_V3 *)&cam_w[3] = *(ENDING_CAM_V3 *)p->pos;
        return;
    }
    cam_w[4] = 0;
    cam_w[3] = 0;
}

static void ending_camera_shake_set(s16 arg0) {
    M2C_FIELD(Sys, s16 *, 0xC) = 0;
    M2C_FIELD(Sys, s16 *, 0xE) = arg0;
    M2C_FIELD(Sys, s16 *, 0x10) = 0;
    M2C_FIELD(Sys, s16 *, 0x12) = 0;
}

void ending_sl_vo_work_init(void) {
    ending_timer = 0;
    ending_vol = 0;
    ending_vol_d = 0;
    ending_code = 0;
}

void ending_sl_vo_init(s32 arg0, s32 arg1, s32 arg2) {
    ending_timer = arg2;
    if (arg0 == 0) {
        ending_vol = 0x7F;
        ending_vol_d = -(127.0f / (f32)arg2);
    } else {
        ending_vol = 0;
        ending_vol_d = 127.0f / (f32)arg2;
    }
    ending_code = arg1;
}

void ending_sl_vo_move(void) {
    s32 v;
    if (ending_timer != 0) {
        ending_timer -= 1;
        if (ending_timer > 0) {
            ending_vol = ending_vol + ending_vol_d;
            v = ending_vol;
            if (((s8)v >= 0) && ((v & 0xFF) < 0x80)) {
                CpSnd_sl_vol_Req(ending_code, v);
            }
        } else {
            ending_timer = 0;
            ending_vol = 0;
            ending_vol_d = 0;
            ending_code = 0;
        }
    }
}

void ending_cut_sub(void) {
    s8 temp_a1;

    if (screen_fade_ck() == 0) {
        temp_a1 = Sys->unk_000[4];
        if ((temp_a1 == 1) || (temp_a1 == 2)) {
            return;
        }
        Sys->unk_000[4] = 1;
    }
}

static void exbs_set_move(void *arg0) {
    exbs_set_move_tbl__348[M2C_FIELD(arg0, s8 *, 0x23)]();
}

static s32 comn_dead_ck();
void end_comm00(s32 a0) {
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
        comn_dead_ck();
        break;
    case 0x63:
        Push_work();
        break;
    }
}

static s32 comn_dead_ck();
static s32 comn_dead_ck();
extern u8 model_work[];
void exbs_set_move01(PLW *wk);
void exbs_set_move01(PLW *wk) {
    f32 t;
    s8 st = wk->routine_0;
    switch (st) {
    case 0:
        wk->routine_0 = st + 1;
        wk->disp_flags = 0x17;
        wk->timer = 0x258;
        wk->unk_054 = 180.0f / (f32)wk->timer;
        wk->unk_058 = 5.0f / (f32)wk->timer;
        wk->unk_05C = -0.3f / (f32)wk->timer;
    case 1:
        if (ending_free == 0) {
            wk->disp_on = 1;
        } else {
            wk->disp_on = 0;
        }
        wk->timer = wk->timer - 1;
        if (wk->timer <= 0) {
            wk->routine_0 = wk->routine_0 + 1;
            break;
        }
        wk->rot_x = wk->rot_x + wk->unk_054;
        wk->pos3d_y = wk->pos3d_y + wk->unk_058;
        t = wk->scale_x + wk->unk_05C;
        wk->scale_x = t;
        wk->scale_z = t;
        wk->scale_y = t;
        break;
    case 2:
        if (ending_free == 0) {
            wk->disp_on = 1;
            if (Sys->unk_000[4] >= 5) {
                wk->routine_0 = wk->routine_0 + 1;
                wk->vel_x = 4;
                wk->model_id = wk->vel_x;
                wk->model = model_work + 0x40;
            }
        } else {
            wk->disp_on = 0;
        }
        break;
    case 3:
        if (Sys->unk_000[4] >= 8) {
            wk->routine_0 = st + 1;
            wk->vel_x = 3;
            wk->model_id = wk->vel_x;
            wk->model = model_work + 0x40;
        }
        break;
    case 4:
        comn_dead_ck();
        break;
    case 0x63:
        Push_work();
        break;
    }
}

static void exbs_set06(void);
void exbs_set_move02(PLW *wk) {
    s8 st = wk->routine_0;
    switch (st) {
    case 0:
        wk->routine_0 = st + 1;
        wk->disp_on = 1;
        wk->disp_flags |= 0x30;
        wk->alpha = 1.0f;
        wk->scale_y = 0.0f;
        wk->timer = 6;
        wk->unk_058 = 1.0f / (f32)wk->timer;
        CpSnd_sl_vo_Req(4, 8, 0);
    case 1:
        wk->timer = wk->timer - 1;
        if (wk->timer <= 0) {
            wk->routine_0 = wk->routine_0 + 1;
            ending_camera_shake_set(0);
            M2C_FIELD(Sys, s16 *, 0x10) = 0x1E;
            M2C_FIELD(Sys, s16 *, 0xA) = 1;
            exbs_set06();
            wk->timer = 3;
            wk->scale_y = 1.0f;
            break;
        }
        wk->scale_y = wk->scale_y + wk->unk_058;
        break;
    case 2:
    case 4:
    case 6:
        wk->timer = wk->timer - 1;
        if (wk->timer <= 0) {
            wk->routine_0 = wk->routine_0 + 1;
            wk->timer = 3;
            wk->scale_y = 0.0f;
            if (wk->routine_0 & 1) {
                wk->vel_x = 10;
            } else {
                wk->vel_x = 8;
            }
            wk->model_id = wk->vel_x;
            wk->model = model_work + 0x40;
            break;
        }
        wk->scale_y = wk->scale_y - wk->unk_058;
        break;
    case 3:
    case 5:
    case 7:
        wk->timer = wk->timer - 1;
        if (wk->timer <= 0) {
            wk->routine_0 = wk->routine_0 + 1;
            wk->timer = 3;
            wk->scale_y = 1.0f;
            break;
        }
        wk->scale_y = wk->scale_y + wk->unk_058;
        break;
    case 8:
        wk->timer = wk->timer - 1;
        if (wk->timer <= 0) {
            wk->routine_0 = 0x63;
            wk->disp_on = 0;
            break;
        }
        wk->scale_y = wk->scale_y - wk->unk_058;
        break;
    case 0x63:
        Push_work(wk);
        break;
    }
}

void exbs_set_move03(PLW *wk) {
    f32 temp_f0;
    f32 temp_f0_2;
    s8 temp_a2;

    temp_a2 = wk->routine_0;
    switch (temp_a2) {                              /* irregular */
    case 0x0:
        wk->routine_0 = temp_a2 + 1;
        wk->disp_on = 1;
        wk->disp_flags = 0x417;
        wk->color_r = 1.0f;
        wk->color_g = 1.0f;
        wk->color_b = 1.0f;
        wk->timer = 0x258;
        wk->timer2 = 0x12C;
        wk->unk_054 = 180.0f / (f32) wk->timer;
        wk->unk_058 = 5.0f / (f32) wk->timer;
        wk->unk_05C = -0.3f / (f32) wk->timer;
        wk->unk_070 = -0.75f / (f32) wk->timer2;
        /* fallthrough */
    case 0x1:
        if (ending_free == 0) {
            wk->disp_on = 1;
        } else {
            wk->disp_on = 0;
        }
        wk->timer -= 1;
        if (wk->timer <= 0) {
            wk->routine_0 += 1;
            break;
        }
        wk->rot_x = wk->rot_x + wk->unk_054;
        wk->pos3d_y = wk->pos3d_y + wk->unk_058;
        temp_f0 = wk->scale_x + wk->unk_05C;
        wk->scale_x = temp_f0;
        wk->scale_z = temp_f0;
        wk->scale_y = temp_f0;
        wk->timer2 -= 1;
        if (wk->timer2 > 0) {
            temp_f0_2 = wk->color_r + wk->unk_070;
            wk->color_r = temp_f0_2;
            wk->color_b = temp_f0_2;
            wk->color_g = temp_f0_2;
            break;
        }
        break;
    case 0x2:
        if (ending_free == 0) {
            wk->disp_on = 1;
        } else {
            wk->disp_on = 0;
        }
        if (M2C_FIELD(Sys, s16 *, 0xA) != 0) {
            wk->routine_0 += 1;
            wk->vel_x = 2;
            wk->model_id = (s16) M2C_FIELD(wk, s32 *, 0x90);
            wk->model = model_work + 0x40;
            break;
        }
        break;
    case 0x3:
        if (ending_free == 0) {
            wk->disp_on = 1;
        } else {
            wk->disp_on = 0;
        }
        if (Sys->unk_000[4] >= 9) {
            wk->routine_0 += 1;
            wk->vel_x = 1;
            wk->model_id = (s16) M2C_FIELD(wk, s32 *, 0x90);
            wk->model = model_work + 0x40;
            wk->timer = 0x5A;
            wk->unk_070 = (1.0f - wk->color_r) / (f32) wk->timer;
            wk->unk_074 = (1.0f - wk->color_g) / (f32) wk->timer;
            wk->unk_078 = (1.0f - wk->color_b) / (f32) wk->timer;
            break;
        }
        break;
    case 0x4:
        wk->timer -= 1;
        if (wk->timer <= 0) {
            wk->routine_0 += 1;
            break;
        }
        wk->color_r = wk->color_r + wk->unk_070;
        wk->color_g = wk->color_g + wk->unk_074;
        wk->color_b = wk->color_b + wk->unk_078;
        break;
    case 0x5:
        comn_dead_ck(wk);
        break;
    case 0x63:
        Push_work(wk);
        break;
    }
}

extern f32 uv004_tbl[];
static void uvset04(void *arg0);
static void uvset04(void *arg0) {
    u8 *p = (u8 *)arg0;
    s8 s = *(s8 *)(p + 5);
    switch (s) {
    case 0:
        *(s8 *)(p + 5) = s + 1;
        *(s8 *)(p + 0x20) = 0;
    case 1:
        *(s8 *)(p + 0x20) = *(s8 *)(p + 0x20) - 1;
        if (*(s8 *)(p + 0x20) <= 0) {
            p[0x21] += 1;
            p[0x21] &= 7;
            *(s8 *)(p + 0x20) = 0x28;
            *(f32 *)(p + 0x70) = (uv004_tbl[p[0x21] * 2] - *(f32 *)(p + 0x100)) / (f32) *(s8 *)(p + 0x20);
            *(f32 *)(p + 0x74) = (uv004_tbl[p[0x21] * 2 + 1] - *(f32 *)(p + 0x104)) / (f32) *(s8 *)(p + 0x20);
        }
        *(f32 *)(p + 0x100) = *(f32 *)(p + 0x100) + *(f32 *)(p + 0x70);
        *(f32 *)(p + 0x104) = *(f32 *)(p + 0x104) + *(f32 *)(p + 0x74);
    }
}

void exbs_set_move04(PLW *wk);
void exbs_set_move04(PLW *wk) {
    s8 st = wk->routine_0;
    switch (st) {
    case 0:
        wk->routine_0 = st + 1;
        wk->disp_on = 1;
        wk->disp_flags = 0x4037;
        wk->alpha_bits = 0;
        wk->timer = 0x258;
        wk->timer2 = 0x96;
        wk->unk_054 = 360.0f / (f32)wk->timer;
        wk->unk_05C = 0.5f / (f32)wk->timer;
        wk->unk_078 = 1.0f / (f32)wk->timer2;
        M2C_FIELD(wk, s32 *, 0x104) = 0;
        M2C_FIELD(wk, s32 *, 0x100) = 0;
        wk->routine_1 = 0;
        wk->unk_020 = 0;
        wk->unk_021 = 0;
    case 1:
        if (ending_free == 0) {
            wk->disp_on = 1;
            if (M2C_FIELD(Sys, s16 *, 0xA) != 0) {
                wk->disp_on = 0;
            } else {
                wk->disp_on = 1;
            }
        } else {
            wk->disp_on = 0;
        }
        uvset04(wk);
        if (wk->timer2 != 0) {
            wk->timer2 = wk->timer2 - 1;
            wk->alpha = wk->alpha + wk->unk_078;
        }
        wk->timer = wk->timer - 1;
        if (wk->timer <= 0) {
            wk->routine_0 = wk->routine_0 + 1;
        } else {
            f32 t;
            wk->rot_x = wk->rot_x - wk->unk_054;
            t = wk->scale_x + wk->unk_05C;
            wk->scale_x = t;
            wk->scale_z = t;
            wk->scale_y = t;
        }
        break;
    case 2:
        if (ending_free == 0) {
            uvset04(wk);
            if (M2C_FIELD(Sys, s16 *, 0xA) != 0) {
                wk->disp_on = 0;
            } else {
                wk->disp_on = 1;
            }
            if (Sys->unk_000[4] >= 9) {
                wk->routine_0 = wk->routine_0 + 1;
                wk->timer = 0x3C;
                { f32 a = wk->scale_x; wk->unk_05C = a / (f32)wk->timer; }
                wk->unk_054 = (540.0f - wk->rot_x) / (f32)wk->timer;
            }
        } else {
            wk->disp_on = 0;
        }
        break;
    case 3:
        uvset04(wk);
        wk->timer = wk->timer - 1;
        if (wk->timer <= 0) {
            wk->routine_0 = wk->routine_0 + 1;
        } else {
            f32 t;
            wk->rot_x = wk->rot_x - wk->unk_054;
            t = wk->scale_x - wk->unk_05C;
            wk->scale_x = t;
            wk->scale_z = t;
            wk->scale_y = t;
        }
        break;
    case 4:
        uvset04(wk);
        comn_dead_ck();
        break;
    case 0x63:
        Push_work();
        break;
    }
}

extern s8 ending_free;
void exbs_set_move05();
void exbs_set_move05(void *arg0) {
    struct { s8 p[0x22]; s8 v; } *fa_arg0_22;
    struct { s8 p[0x2]; s8 v; } *fa_arg0_2;
    struct { s8 p[0x4]; s8 v; } *fa_arg0_4;
    s8 temp_a2;

    fa_arg0_4 = (void *)arg0;
    fa_arg0_2 = (void *)arg0;
    fa_arg0_22 = (void *)arg0;
    temp_a2 = fa_arg0_4->v;
    switch (temp_a2) {                              /* irregular */
    case 0:
        fa_arg0_4->v = (s8) (temp_a2 + 1);
        fa_arg0_2->v = 1;
        fa_arg0_22->v = (s8) ((s8) fa_arg0_22->v % 3);
        /* fallthrough */
    case 1:
        if (ending_free == 0) {
            fa_arg0_4->v = (s8) (fa_arg0_4->v + 1);
            fa_arg0_2->v = 0;
            break;
        }
        break;
    case 2:
        Push_work();
        break;
    }
}

void exbs_set_move06(PLW *wk);
void exbs_set_move06(PLW *wk) {
    s8 st = wk->routine_0;
    switch (st) {
    case 0:
        wk->routine_0 = st + 1;
        wk->disp_on = 1;
        wk->timer = 0x258;
        wk->pos3d_y = 75.0f;
        wk->unk_058 = -wk->pos3d_y / (f32)wk->timer;
    case 1:
        wk->timer = wk->timer - 1;
        if (Sys->unk_000[4] >= 0xE) {
            wk->routine_0 = wk->routine_0 + 1;
        } else {
            wk->pos3d_y = wk->pos3d_y + wk->unk_058;
        }
        break;
    case 2:
        wk->disp_on = 0;
        if (Sys->unk_000[4] > (0xF - 1)) {
            wk->routine_0 = wk->routine_0 + 1;
        }
        break;
    case 3:
        wk->disp_on = 1;
        wk->timer = wk->timer - 1;
        if (wk->timer <= 0) {
            wk->routine_0 = wk->routine_0 + 1;
        } else {
            wk->pos3d_y = wk->pos3d_y + wk->unk_058;
        }
        break;
    case 4:
        comn_dead_ck();
        break;
    case 0x63:
        Push_work();
        break;
    }
}

void exbs_set_move07(a0, a1)
s32 a0;
s32 a1;
{
    struct { s8 p[0x1c]; s16 v; } *fa_a0_1C;
    struct { s8 p[0x1e]; s16 v; } *fa_a0_1E;
    struct { s8 p[0x30]; f32 v; } *fa_a0_30;
    struct { s8 p[0x34]; f32 v; } *fa_a0_34;
    struct { s8 p[0x38]; f32 v; } *fa_a0_38;
    struct { s8 p[0x54]; f32 v; } *fa_a0_54;
    struct { s8 p[0x58]; f32 v; } *fa_a0_58;
    struct { s8 p[0x5c]; f32 v; } *fa_a0_5C;
    struct { s8 p[0x2]; s8 v; } *fa_a0_2;
    struct { s8 p[0x4]; s8 v; } *fa_a0_4;
    s8 temp_a2;

    fa_a0_4 = (void *)a0;
    fa_a0_2 = (void *)a0;
    fa_a0_5C = (void *)a0;
    fa_a0_58 = (void *)a0;
    fa_a0_54 = (void *)a0;
    fa_a0_38 = (void *)a0;
    fa_a0_34 = (void *)a0;
    fa_a0_30 = (void *)a0;
    fa_a0_1E = (void *)a0;
    fa_a0_1C = (void *)a0;
    temp_a2 = fa_a0_4->v;
    switch (temp_a2) {                              /* irregular */
    case 0x0:
        fa_a0_1E->v = (s16) (fa_a0_1E->v - 1);
        if (fa_a0_1E->v <= 0) {
            fa_a0_4->v = (s8) (fa_a0_4->v + 1);
            fa_a0_2->v = 1;
            fa_a0_54->v = (f32) ((M2C_FIELD(a0, f32 *, 0x70) - fa_a0_30->v) / (f32) fa_a0_1C->v);
            fa_a0_58->v = (f32) ((M2C_FIELD(a0, f32 *, 0x74) - fa_a0_34->v) / (f32) fa_a0_1C->v);
            fa_a0_5C->v = (f32) ((M2C_FIELD(a0, f32 *, 0x78) - fa_a0_38->v) / (f32) fa_a0_1C->v);
        case 0x1:
            fa_a0_1C->v = (s16) (fa_a0_1C->v - 1);
            if (fa_a0_1C->v <= 0) {
                fa_a0_4->v = (s8) (fa_a0_4->v + 1);
                break;
            }
            fa_a0_30->v = (f32) (fa_a0_30->v + fa_a0_54->v);
            fa_a0_34->v = (f32) (fa_a0_34->v + fa_a0_58->v);
            fa_a0_38->v = (f32) (fa_a0_38->v + fa_a0_5C->v);
            break;
        }
        break;
    case 0x2:
        comn_dead_ck();
        break;
    case 0x63:
        Push_work();
        break;
    }
}

extern u8 model_work[];
s16 stg_mdlmove_calc(s32, s32, s32, s32);
extern u8 exbs_mv08_chr[];
void exbs_set_move08(PLW *wk);
void exbs_set_move08(PLW *wk) {
    s16 ret;
    s16 temp_v0;
    s8 temp_a1;

    temp_a1 = wk->routine_0;
    switch (temp_a1) {
    case 0x0:
        wk->routine_0 = temp_a1 + 1;
        wk->disp_on = 1;
        wk->timer2 = *(u8 *)&wk->unk_021 * wk->unk_020;
        wk->timer = 0;
    case 0x1:
        if (comn_dead_ck(wk) == 0) {
            temp_v0 = wk->timer + 1;
            wk->timer = temp_v0;
            if (temp_v0 >= wk->timer2) {
                wk->timer = 0;
            }
            ret = stg_mdlmove_calc((s32)exbs_mv08_chr, wk->timer2, wk->timer, wk->unk_020);
            wk->model_id = ret + M2C_FIELD(wk, s16 *, 0x90);
            wk->model = model_work + 0x40;
        }
        break;
    case 0x63:
        Push_work(wk);
        break;
    }
}

void exbs_set_move09(PLW *wk);
void exbs_set_move09(PLW *wk) {
    s16 t;
    u8 v;
    s8 st;
    s32 p1;

    wk->timer2 = wk->timer2 + 1;
    t = wk->timer2;
    if (t >= 0x12C) {
        ending_mes_sub(0x23, 5, 1);
    } else if (t >= 0xB4) {
        ending_mes_sub(0x22, 3, 5);
    } else {
        ending_mes_sub(0x21, 5, 1);
    }
    st = wk->routine_0;
    switch (st) {
    case 0:
        wk->routine_0 = st + 1;
        wk->disp_on = 1;
        wk->timer = 0;
        *(u8 *)&wk->unk_08F = 0x1E;
        wk->routine_1 = 0;
        wk->routine_2 = 0;
        wk->acc_x = 8;
        wk->acc_y = 0;
        break;
    case 1:
        if (comn_dead_ck(wk) == 0) {
            wk->timer = wk->timer + 1;
            if (wk->timer >= (s16)*(u8 *)&wk->unk_08F) {
                wk->timer = 0;
                wk->acc_y = 0;
                wk->routine_2 = 0;
                wk->routine_1 = wk->routine_1 ^ 1;
                v = *(u8 *)&wk->unk_08F;
                if (v > 3) {
                    *(u8 *)&wk->unk_08F = v - 1;
                    if (wk->routine_1 != 0) {
                        s32 a = wk->acc_x;
                        if (a > 3) {
                            wk->acc_x = a - 1;
                        }
                    }
                } else {
                    wk->routine_0 = wk->routine_0 + 1;
                }
            }
            if (wk->routine_1 != 0) {
                wk->acc_y = wk->acc_y + 1;
                if (wk->acc_y >= wk->acc_x) {
                    wk->acc_y = 0;
                    wk->routine_2 = wk->routine_2 ^ 1;
                }
            } else {
                wk->routine_2 = wk->routine_1;
            }
            p1 = wk->routine_2;
            p1 = M2C_FIELD(wk, s16 *, 0x90) + p1;
            wk->model_id = p1;
            wk->model = model_work + 0x40;
        }
        break;
    case 2:
        if (comn_dead_ck(wk) == 0) {
            wk->timer = wk->timer + 1;
            if (wk->timer >= (s16)*(u8 *)&wk->unk_08F) {
                wk->timer = 0;
                wk->routine_1 = wk->routine_1 ^ 1;
            }
            p1 = wk->routine_1;
            p1 = M2C_FIELD(wk, s16 *, 0x90) + p1;
            wk->model_id = p1;
            wk->model = model_work + 0x40;
        }
        break;
    case 0x63:
        Push_work(wk);
        break;
    }
}

void exbs_set_move07();
void exbs_set_move0a();
void exbs_set_move0a(void *arg0) {
    struct { s8 p[0x1e]; s16 v; } *fa_arg0_1E;
    struct { s8 p[0x54]; f32 v; } *fa_arg0_54;
    struct { s8 p[0x58]; f32 v; } *fa_arg0_58;
    struct { s8 p[0x5c]; f32 v; } *fa_arg0_5C;
    struct { s8 p[0x2]; s8 v; } *fa_arg0_2;
    struct { s8 p[0x4]; s8 v; } *fa_arg0_4;
    fa_arg0_4 = (void *)arg0;
    fa_arg0_2 = (void *)arg0;
    fa_arg0_5C = (void *)arg0;
    fa_arg0_58 = (void *)arg0;
    fa_arg0_54 = (void *)arg0;
    fa_arg0_1E = (void *)arg0;
    if (fa_arg0_4->v == 0) {
        fa_arg0_2->v = 1;
        fa_arg0_1E->v = (s16) (fa_arg0_1E->v - 1);
        if (fa_arg0_1E->v <= 0) {
            fa_arg0_4->v = (s8) (fa_arg0_4->v + 1);
            fa_arg0_54->v = (f32) ((M2C_FIELD(arg0, f32 *, 0x70) - M2C_FIELD(arg0, f32 *, 0x30)) / (f32) M2C_FIELD(arg0, s16 *, 0x1C));
            fa_arg0_58->v = (f32) ((M2C_FIELD(arg0, f32 *, 0x74) - M2C_FIELD(arg0, f32 *, 0x34)) / (f32) M2C_FIELD(arg0, s16 *, 0x1C));
            fa_arg0_5C->v = (f32) ((M2C_FIELD(arg0, f32 *, 0x78) - M2C_FIELD(arg0, f32 *, 0x38)) / (f32) M2C_FIELD(arg0, s16 *, 0x1C));
        }
    } else if (comn_dead_ck() == 0) {
        exbs_set_move07(arg0);
    }
}

extern u8 model_work[];
void exbs_set_move0b(void *arg0);
void exbs_set_move0b(void *arg0) {
    s8 temp_a1;
    struct { s8 pad[4]; s8 value; } *p;
    p = arg0;

    temp_a1 = p->value;
    switch (temp_a1) {                              /* irregular */
    case 0x0:
    case 0x1:
        exbs_set_move07(arg0);
        return;
    case 0x2:
        if (Sys->unk_000[4] >= 0xB) {
            p->value = (s8) (temp_a1 + 1);
            M2C_FIELD(arg0, s32 *, 0x90) = 0;
            M2C_FIELD(arg0, s16 *, 0x88) = (s16) M2C_FIELD(arg0, s32 *, 0x90);
            M2C_FIELD(arg0, u8 **, 0x2C) = (u8 *) (model_work + 0x40);
            M2C_FIELD(arg0, s32 *, 0x34) = 0;
        case 0x3:
            comn_dead_ck();
            return;
        }
        break;
    case 0x63:
        Push_work();
        break;
    }
}

void exbs_set_move0c(PLW *wk);
void exbs_set_move0c(PLW *wk) {
    f32 temp_f0;
    s8 temp_a2;

    temp_a2 = wk->routine_0;
    switch (temp_a2) {
    case 0:
        wk->routine_0 = temp_a2 + 1;
        wk->disp_on = 1;
        wk->timer = 0x1E;
        wk->disp_flags = wk->disp_flags | 0x14;
        wk->scale_z = 1.0f;
        wk->scale_y = 1.0f;
        wk->scale_x = 1.0f;
        wk->rot_y_bits = 0x42B40000;
        wk->pos3d_z_bits = 0xC21C0000;
        wk->unk_058 = 15.0f / (f32) wk->timer;
    case 1:
        wk->timer = wk->timer - 1;
        if (wk->timer < 0) {
            wk->routine_0 = wk->routine_0 + 1;
            wk->timer = 0x1E;
            wk->disp_flags = wk->disp_flags | 0x20;
            wk->alpha = 1.0f;
            wk->unk_058 = 1.0f / (f32) wk->timer;
            M2C_FIELD(Sys, s16 *, 0xA) = 0;
        } else {
            temp_f0 = wk->scale_x + wk->unk_058;
            wk->scale_x = temp_f0;
            wk->scale_z = temp_f0;
            wk->scale_y = temp_f0;
        }
        break;
    case 2:
        wk->timer = wk->timer - 1;
        if (wk->timer <= 0) {
            wk->routine_0 = wk->routine_0 + 1;
            wk->disp_on = 0;
        } else {
            temp_f0 = wk->alpha;
            wk->alpha = temp_f0 - wk->unk_058;
        }
        break;
    case 3:
        Push_work(wk);
        break;
    }
}

void exbs_set_move0d(void *arg0) {
    struct { s8 p[0x1c]; s16 v; } *fa_arg0_1C;
    struct { s8 p[0x30]; f32 v; } *fa_arg0_30;
    struct { s8 p[0x54]; f32 v; } *fa_arg0_54;
    struct { s8 p[0x2]; s8 v; } *fa_arg0_2;
    struct { s8 p[0x4]; s8 v; } *fa_arg0_4;
    s8 temp_a2;

    fa_arg0_4 = (void *)arg0;
    fa_arg0_2 = (void *)arg0;
    fa_arg0_54 = (void *)arg0;
    fa_arg0_30 = (void *)arg0;
    fa_arg0_1C = (void *)arg0;
    temp_a2 = fa_arg0_4->v;
    switch (temp_a2) {
    case 0x0:
        fa_arg0_4->v = (s8)(temp_a2 + 1);
        fa_arg0_2->v = 1;
        fa_arg0_1C->v = 0x78;
        fa_arg0_54->v = (f32)(55.0f / (f32)fa_arg0_1C->v);
        /* fallthrough */
    case 0x1:
        fa_arg0_1C->v = (s16)(fa_arg0_1C->v - 1);
        if (fa_arg0_1C->v < 0) {
            fa_arg0_4->v = (s8)(fa_arg0_4->v + 1);
            return;
        }
        fa_arg0_30->v = (f32)(fa_arg0_30->v + fa_arg0_54->v);
        return;
    case 0x2:
        comn_dead_ck(arg0);
        return;
    case 0x63:
        Push_work(arg0);
    }
}


extern u8 move0e_snd[8];
extern s16 move0e_tm[];
void exbs_set_move0e(void *arg0);
void exbs_set_move0e(void *arg0) {
    struct { s8 p[0x2]; s8 v; } *fa_arg0_2;
    struct { s8 p[0x4]; s8 v; } *fa_arg0_4;
    struct { s8 p[0x1c]; s16 v; } *fa_arg0_1C;
    struct { s8 p[0x1e]; s16 v; } *fa_arg0_1E;
    struct { s8 p[0x22]; s8 v; } *fa_arg0_22;
    struct { s8 p[0x30]; f32 v; } *fa_arg0_30;
    struct { s8 p[0x54]; f32 v; } *fa_arg0_54;
    s8 temp_a2;

    fa_arg0_4 = (void *)arg0;
    fa_arg0_2 = (void *)arg0;
    fa_arg0_54 = (void *)arg0;
    fa_arg0_30 = (void *)arg0;
    fa_arg0_22 = (void *)arg0;
    fa_arg0_1E = (void *)arg0;
    fa_arg0_1C = (void *)arg0;
    temp_a2 = fa_arg0_4->v;
    switch (temp_a2) {
    case 0:
        fa_arg0_4->v = (s8) (temp_a2 + 1);
        fa_arg0_2->v = 1;
        fa_arg0_22->v = (s8) (fa_arg0_22->v % 4);
        fa_arg0_1C->v = move0e_tm[fa_arg0_22->v * 2];
        fa_arg0_1E->v = move0e_tm[fa_arg0_22->v * 2 + 1];
        fa_arg0_54->v = (f32) (45.0f / (f32) fa_arg0_1C->v);
        /* fallthrough */
    case 1:
        fa_arg0_1C->v = (s16) (fa_arg0_1C->v - 1);
        if (fa_arg0_1C->v < 0) {
            fa_arg0_4->v = (s8) (fa_arg0_4->v + 1);
            fa_arg0_2->v = 0;
        } else {
            fa_arg0_30->v = (f32) (fa_arg0_30->v + fa_arg0_54->v);
        }
        if (fa_arg0_1E->v == fa_arg0_1C->v) {
            CpSnd_sl_vo_Req(move0e_snd[fa_arg0_22->v], 8, 0);
            return;
        }
        break;
    case 2:
        Push_work(arg0);
        break;
    }
}

void exbs_set_move0f(PLW *wk);
void exbs_set_move0f(PLW *wk) {
    f32 temp_f0;
    s8 temp_a1;

    temp_a1 = wk->routine_0;
    switch (temp_a1) {
    case 0x0:
        wk->routine_0 = temp_a1 + 1;
        wk->disp_on = 1;
        wk->disp_flags = wk->disp_flags | 0x400;
        wk->color_b = 0.0f;
        wk->color_g = 0.0f;
        wk->color_r = 0.0f;
        wk->timer = 0x3C;
    case 0x1:
        if (comn_dead_ck(wk) == 0) {
            wk->timer = wk->timer - 1;
            if (wk->timer < 0) {
                wk->routine_0 = wk->routine_0 + 1;
                wk->timer = 0x3C;
                wk->unk_054 = 1.0f / (f32) wk->timer;
                CpSnd_sl_vo_Req(7, 8, 0);
            }
        }
        break;
    case 0x2:
        if (comn_dead_ck(wk) == 0) {
            wk->timer = wk->timer - 1;
            if (wk->timer <= 0) {
                wk->routine_0 = wk->routine_0 + 1;
                wk->color_b = 1.0f;
                wk->color_g = 1.0f;
                wk->color_r = 1.0f;
            } else {
                temp_f0 = wk->color_r + wk->unk_054;
                wk->color_r = temp_f0;
                wk->color_b = temp_f0;
                wk->color_g = temp_f0;
            }
        }
        break;
    case 0x3:
        comn_dead_ck(wk);
        break;
    case 0x63:
        Push_work(wk);
        break;
    }
}

void exbs_set_move10(void *arg0, M2C_UNK arg2);
void exbs_set_move10(void *arg0, M2C_UNK arg2) {
    char *p = (char *)arg0;
    f32 temp_f0;
    f32 temp_f1;
    s8 temp_a3;

    temp_a3 = *(s8 *)(p + 4);
    if ((temp_a3 != 0x63) && (temp_a3 != 2)) {
        switch (temp_a3) {
        case 0:
            *(s8 *)(p + 4) = (s8)(temp_a3 + 1);
            *(s8 *)(p + 2) = 1;
            *(s32 *)(p + 0x60) = 0x3F666666;
            *(f32 *)(p + 0x64) = 0.0f;
            *(f32 *)(p + 0x68) = 0.0f;
            *(f32 *)(p + 0x6C) = 0.0f;
            *(s16 *)(p + 0x1C) = 0;
            *(s16 *)(p + 0x1E) = 2;
            *(s8 *)(p + 0x22) = 2;
            /* fallthrough */
        case 1:
            *(s16 *)(p + 0x1C) = (s16)(*(s16 *)(p + 0x1C) + 1);
            if (*(s16 *)(p + 0x1C) >= *(s16 *)(p + 0x1E)) {
                *(s8 *)(p + 0x22) = (s8)(*(s8 *)(p + 0x22) - 1);
                if (*(s8 *)(p + 0x22) < 0) {
                    *(s8 *)(p + 4) = (s8)(*(s8 *)(p + 4) + 1);
                    *(s8 *)(p + 2) = 0;
                    return;
                }
                *(s16 *)(p + 0x1C) = 0;
                temp_f1 = *(f32 *)(p + 0x64) - 1.0f;
                *(f32 *)(p + 0x64) = temp_f1;
                if (temp_f1 < 0.0f) {
                    *(f32 *)(p + 0x64) = 1.0f;
                }
                temp_f0 = *(f32 *)(p + 0x64);
                *(f32 *)(p + 0x6C) = temp_f0;
                *(f32 *)(p + 0x68) = temp_f0;
                return;
            }
            break;
        }
    } else {
        Push_work();
    }
}

extern s32 ending_mes_no;
extern s8 ending_window;
void exbs_set_move11(PLW *arg0);
void exbs_set_move11(PLW *arg0) {
    s8 temp_a1;

    temp_a1 = arg0->routine_0;
    switch (temp_a1) {                              /* irregular */
    case 0x0:
        arg0->routine_0 = (s8) (temp_a1 + 1);
        arg0->disp_on = 1;
        /* fallthrough */
    case 0x1:
        comn_dead_ck(arg0, temp_a1);
        if (ending_window != 0) {
            if (M2C_FIELD(Sys, s16 *, 0x16) == 4) {
                arg0->model_id = 0x12;
                M2C_FIELD(arg0, u8 **, 0x2C) = model_work + 0x40;
                goto block_10;
            }
        } else if (M2C_FIELD(Sys, s16 *, 0x16) == 4) {
            arg0->model_id = 0x11;
            M2C_FIELD(arg0, u8 **, 0x2C) = model_work + 0x40;
block_10:;
        }
        if (ending_mes_no < 0) {
            arg0->disp_on = 0;
            break;
        }
        arg0->disp_on = 1;
        break;
    case 0x63:
        Push_work();
        break;
    }
}

void exbs_set_move12(void *arg0);
void exbs_set_move12(void *arg0) {
    struct { s8 p[0x1c]; s16 v; } *fa_arg0_1C;
    struct { s8 p[0x1e]; s16 v; } *fa_arg0_1E;
    struct { s8 p[0x34]; f32 v; } *fa_arg0_34;
    struct { s8 p[0x58]; f32 v; } *fa_arg0_58;
    struct { s8 p[0x2]; s8 v; } *fa_arg0_2;
    struct { s8 p[0x4]; s8 v; } *fa_arg0_4;
    s8 temp_a2;

    fa_arg0_4 = (void *)arg0;
    fa_arg0_2 = (void *)arg0;
    fa_arg0_58 = (void *)arg0;
    fa_arg0_34 = (void *)arg0;
    fa_arg0_1E = (void *)arg0;
    fa_arg0_1C = (void *)arg0;
    temp_a2 = fa_arg0_4->v;
    switch (temp_a2) {
    case 0x0:
        fa_arg0_1E->v = (s16) (fa_arg0_1E->v - 1);
        if (fa_arg0_1E->v <= 0) {
            fa_arg0_4->v = (s8) (fa_arg0_4->v + 1);
            fa_arg0_2->v = 1;
            fa_arg0_58->v = (f32) ((M2C_FIELD(arg0, f32 *, 0x74) - fa_arg0_34->v) / (f32) fa_arg0_1C->v);
        case 0x1:
            fa_arg0_1C->v = (s16) (fa_arg0_1C->v - 1);
            if (fa_arg0_1C->v <= 0) {
                fa_arg0_4->v = (s8) (fa_arg0_4->v + 1);
                return;
            }
            fa_arg0_34->v = (f32) (fa_arg0_34->v + fa_arg0_58->v);
            return;
        }
        goto end;
    case 0x2:
        if (Sys->unk_000[6] >= M2C_FIELD(arg0, s8 *, 7)) {
            fa_arg0_4->v = (s8) (temp_a2 + 1);
            fa_arg0_1C->v = 0x55;
            return;
        }
        break;
    case 0x3:
        fa_arg0_1C->v = (s16) (fa_arg0_1C->v - 1);
        if (fa_arg0_1C->v <= 0) {
            fa_arg0_4->v = (s8) (fa_arg0_4->v + 1);
            fa_arg0_1C->v = 0xB4;
            fa_arg0_58->v = (f32) (45.0f / (f32) fa_arg0_1C->v);
            return;
        }
        break;
    case 0x4:
        fa_arg0_1C->v = (s16) (fa_arg0_1C->v - 1);
        if (fa_arg0_1C->v <= 0) {
            fa_arg0_4->v = (s8) (fa_arg0_4->v + 1);
            fa_arg0_2->v = 0;
            return;
        }
        fa_arg0_34->v = (f32) (fa_arg0_34->v + fa_arg0_58->v);
        return;
    case 0x63:
        Push_work(arg0);
        break;
    }
end:
    return;
}

static void exbs_set_move13_sub(PLW *arg0);
static void exbs_set_move13_sub(PLW *arg0);
void exbs_set_move13(void *arg0);
void exbs_set_move13(void *arg0);
void exbs_set_move13(void *arg0) {
    s8 st = ((PLW *)arg0)->routine_0;
    PLW *wk = (PLW *)arg0;

    switch (st) {
    case 0:
        wk->routine_0 = st + 1;
        wk->disp_on = 1;
        wk->timer2 = 0;
        wk->disp_flags = 0x407;
        wk->color_r = wk->color_g = wk->color_b = 0.0f;
        wk->unk_058 = (wk->unk_074 - wk->pos3d_y) / (f32)wk->timer;
        wk->unk_070 = (1.0f - wk->scale_x) / (f32)wk->timer;
        wk->unk_074 = (1.0f - wk->scale_y) / (f32)wk->timer;
    case 1:
        wk->timer = wk->timer - 1;
        if (wk->timer <= 0) {
            wk->routine_0 = wk->routine_0 + 1;
        } else {
            wk->pos3d_y = wk->pos3d_y + wk->unk_058;
        }
        exbs_set_move13_sub(wk);
        break;
    case 2:
        if (comn_dead_ck() == 0) {
            exbs_set_move13_sub(wk);
        }
        break;
    case 0x63:
        Push_work();
        break;
    }
}

f32 flSin(f32);
static void exbs_set_move13_sub(PLW *arg0) {
    u8 *p = (u8 *)arg0;
    *(f32 *)(p + 0x7C) = *(f32 *)(p + 0x7C) + *(f32 *)(p + 0x78);
    *(s16 *)(p + 0x1E) += 1;
    if (*(s16 *)(p + 0x1E) >= (s16)*(u8 *)(p + 0x8F)) {
        *(s16 *)(p + 0x1E) = 0;
    }
    *(f32 *)(p + 0x64) = 0.5f * flSin((3.1415927f * ((180.0f / (f32)*(u8 *)(p + 0x8F)) * (f32)*(s16 *)(p + 0x1E))) / 180.0f);
    *(f32 *)(p + 0x68) = 0.5f * flSin((3.1415927f * ((180.0f / (f32)*(u8 *)(p + 0x8F)) * (f32)*(s16 *)(p + 0x1E))) / 180.0f);
    *(f32 *)(p + 0x6C) = 0.5f * flSin((3.1415927f * ((180.0f / (f32)*(u8 *)(p + 0x8F)) * (f32)*(s16 *)(p + 0x1E))) / 180.0f);
}

void exbs_set_move14(PLW *wk);
void exbs_set_move14(PLW *wk) {
    s8 temp_a1;

    temp_a1 = wk->routine_0;
    switch (temp_a1) {
    case 0:
        wk->routine_0 = temp_a1 + 1;
    case 1:
        if (comn_dead_ck(wk) == 0) {
            switch (Sys->unk_000[4]) {
            case 3:
                wk->disp_on = 1;
                wk->model_id = 0x10;
                wk->model = model_work + 0x40;
                return;
            case 4:
            case 5:
                wk->disp_on = 1;
                switch (ending_mes_no) {
                case 33:
                case 35:
                    wk->disp_on = 0;
                    return;
                case 34:
                    wk->disp_on = 1;
                    wk->model_id = 0x10;
                    wk->model = model_work + 0x40;
                    return;
                }
                break;
            default:
                wk->disp_on = 0;
                return;
            }
        }
        break;
    case 0x63:
        Push_work(wk);
        break;
    }
}

static s32 comn_dead_ck(arg0)
void *arg0;
{
    s32 var_v0;
    s64 var_v0_2;

    if (Sys->unk_000[5] != 0) {
        var_v0_2 = (s64)(s8)Sys->unk_000[6];
    } else {
        var_v0_2 = (s64)(s8)Sys->unk_000[4];
    }
    if ((s8) var_v0_2 >= M2C_FIELD(arg0, s8 *, 7)) {
        M2C_FIELD(arg0, s8 *, 4) = 0x63;
        M2C_FIELD(arg0, s8 *, 2) = 0;
        return 1;
    }
    return 0;
}

extern f32 end_ang_tbl[2][3];
extern f32 end_pos_tbl[11][3];
extern f32 end_scl_tbl[1][3];
static s32 ending_set_sub(s32 *arg0_, s32 arg1) {
    typedef struct { f32 x, y, z; } V3x;

    s32 i;
    u8 *e;
    f32 zero = 0.0f;

    for (i = 0; i < arg1; i++) {
        e = (u8 *)Pull_work(0, 3, 0);
        if (e == 0) {
            return;
        }
        *(void **)(e + 0x10) = exbs_set_move;
        *(s8 *)(e + 2) = 0;
        *(s8 *)(e + 0x22) = i;
        *(s8 *)(e + 0x23) = ((s8 *)arg0_)[0];
        *(s8 *)(e + 7) = ((s8 *)arg0_)[1];
        *(V3x *)(e + 0x30) = ((V3x *)&end_pos_tbl)[((s8 *)arg0_)[2]];
        *(V3x *)(e + 0x7C) = ((V3x *)&end_ang_tbl)[((s8 *)arg0_)[3]];
        *(V3x *)(e + 0x48) = ((V3x *)&end_scl_tbl)[((s8 *)arg0_)[4]];
        *(s32 *)(e + 0x90) = ((s8 *)arg0_)[5];
        *(s16 *)(e + 0x88) = *(s16 *)(e + 0x90);
        *(u8 **)(e + 0x2C) = model_work + 0x40;
        *(s16 *)(e + 0x1C) = 0;
        *(s16 *)(e + 0x1E) = 0;
        *(s8 *)(e + 0x8F) = 0;
        *(s32 *)(e + 0x28) = 1;
        arg0_ = (s32 *)((s8 *)arg0_ + 6);
        if (*(f32 *)(e + 0x7C) != zero) {
            *(s32 *)(e + 0x28) |= 2;
        }
        if (*(f32 *)(e + 0x80) != zero) {
            *(s32 *)(e + 0x28) |= 4;
        }
        if (*(f32 *)(e + 0x84) != zero) {
            *(s32 *)(e + 0x28) |= 8;
        }
    }
}

typedef struct { f32 x, y, z; } EV3;
extern f32 end_ang_tbl[2][3];
extern f32 end_pos_tbl[11][3];
extern f32 end_scl_tbl[1][3];
void ending_set_sub2(s8 *arg0, s32 arg1);
void ending_set_sub2(s8 *arg0, s32 arg1) {
    s32 i;
    u8 *e;
    f32 zero = 0.0f;

    for (i = 0; i < arg1; i++) {
        e = (u8 *)Pull_work(0, 5, 0);
        if (e == 0) {
            return;
        }
        *(void **)(e + 0x10) = exbs_set_move;
        *(s8 *)(e + 2) = 0;
        *(s8 *)(e + 0x22) = i;
        *(s8 *)(e + 0x23) = arg0[0];
        *(s8 *)(e + 7) = arg0[1];
        *(EV3 *)(e + 0x30) = ((EV3 *)&end_pos_tbl)[arg0[2]];
        *(EV3 *)(e + 0x7C) = ((EV3 *)&end_ang_tbl)[arg0[3]];
        *(EV3 *)(e + 0x48) = ((EV3 *)&end_scl_tbl)[arg0[4]];
        *(s32 *)(e + 0x90) = arg0[5];
        *(s16 *)(e + 0x88) = *(s16 *)(e + 0x90);
        *(u8 **)(e + 0x2C) = model_work + 0x40;
        *(s16 *)(e + 0x1C) = 0;
        *(s16 *)(e + 0x1E) = 0;
        *(s8 *)(e + 0x8F) = 0;
        *(s32 *)(e + 0x28) = 1;
        arg0 += 6;
        if (*(f32 *)(e + 0x7C) != zero) {
            *(s32 *)(e + 0x28) |= 2;
        }
        if (*(f32 *)(e + 0x80) != zero) {
            *(s32 *)(e + 0x28) |= 4;
        }
        if (*(f32 *)(e + 0x84) != zero) {
            *(s32 *)(e + 0x28) |= 8;
        }
    }
}

static s32 ending_set_sub3(s32 *arg0_, s32 arg1);
static s32 ending_set_sub3(s32 *arg0_, s32 arg1) {
    typedef struct { f32 x, y, z; } V3x;

    s32 i;
    u8 *e;
    f32 zero = 0.0f;

    for (i = 0; i < arg1; i++) {
        e = (u8 *)Pull_work(0, 6, 0);
        if (e == 0) {
            return;
        }
        *(void **)(e + 0x10) = exbs_set_move;
        *(s8 *)(e + 2) = 0;
        *(s8 *)(e + 0x22) = i;
        *(s8 *)(e + 0x23) = ((s8 *)arg0_)[0];
        *(s8 *)(e + 7) = ((s8 *)arg0_)[1];
        *(V3x *)(e + 0x30) = ((V3x *)&end_pos_tbl)[((s8 *)arg0_)[2]];
        *(V3x *)(e + 0x7C) = ((V3x *)&end_ang_tbl)[((s8 *)arg0_)[3]];
        *(V3x *)(e + 0x48) = ((V3x *)&end_scl_tbl)[((s8 *)arg0_)[4]];
        *(s32 *)(e + 0x90) = ((s8 *)arg0_)[5];
        *(s16 *)(e + 0x88) = *(s16 *)(e + 0x90);
        *(u8 **)(e + 0x2C) = model_work + 0x40;
        *(s16 *)(e + 0x1C) = 0;
        *(s16 *)(e + 0x1E) = 0;
        *(s8 *)(e + 0x8F) = 0;
        *(s32 *)(e + 0x28) = 1;
        arg0_ = (s32 *)((s8 *)arg0_ + 6);
        if (*(f32 *)(e + 0x7C) != zero) {
            *(s32 *)(e + 0x28) |= 2;
        }
        if (*(f32 *)(e + 0x80) != zero) {
            *(s32 *)(e + 0x28) |= 4;
        }
        if (*(f32 *)(e + 0x84) != zero) {
            *(s32 *)(e + 0x28) |= 8;
        }
    }
}

static s32 ending_set_sub3(s32 *arg0_, s32 arg1);
extern s32 exbs_set00_tbl[];
extern M2C_UNK exbs_set00_tbl1;
static void exbs_set00(void) {
    ending_set_sub(exbs_set00_tbl, 3);
    ending_set_sub3(&exbs_set00_tbl1, 1);
}

static void exbs_set01(void) {
    ending_set_sub(&exbs_set01_tbl, 1);
}

extern s32 exbs_set03_tbl;
static void exbs_set03(void) {
    ending_set_sub(&exbs_set03_tbl, 1);
}

static void exbs_set04(void) {
    ending_set_sub((void *)exbs_set04_tbl, 2);
}

extern f32 end_ang_tbl[2][3];
extern f32 end_pos_tbl[11][3];
extern f32 end_scl_tbl[1][3];
static void exbs_set05(s64 arg0) {
    typedef struct { f32 x, y, z; } V3l;
    struct { s8 p[0x1c]; s16 v; } *fa_temp_v0_1C;
    struct { s8 p[0x1e]; s16 v; } *fa_temp_v0_1E;
    struct { s8 p[0x22]; s8 v; } *fa_temp_v0_22;
    struct { s8 p[0x23]; s8 v; } *fa_temp_v0_23;
    struct { s8 p[0x28]; s32 v; } *fa_temp_v0_28;
    struct { s8 p[0x88]; s16 v; } *fa_temp_v0_88;
    struct { s8 p[0x90]; s32 v; } *fa_temp_v0_90;
    struct { s8 p[0x2]; s8 v; } *fa_temp_v0_2;
    struct { s8 p[0x7]; s8 v; } *fa_temp_v0_7;
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 5, 0));
    fa_temp_v0_7 = (void *)temp_v0;
    fa_temp_v0_2 = (void *)temp_v0;
    fa_temp_v0_90 = (void *)temp_v0;
    fa_temp_v0_88 = (void *)temp_v0;
    fa_temp_v0_28 = (void *)temp_v0;
    fa_temp_v0_23 = (void *)temp_v0;
    fa_temp_v0_22 = (void *)temp_v0;
    fa_temp_v0_1E = (void *)temp_v0;
    fa_temp_v0_1C = (void *)temp_v0;
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(), 0x10) = exbs_set_move;
        fa_temp_v0_2->v = 0;
        if (fa_temp_v0_22->v < 0) {
            fa_temp_v0_22->v = (s8) arg0;
        } else {
            fa_temp_v0_22->v = (s16) arg0 / 2;
        }
        fa_temp_v0_23->v = 0xE;
        fa_temp_v0_7->v = 0xD;
        *(V3l *)((u8 *)temp_v0 + 0x30) = *(V3l *)end_pos_tbl;
        *(V3l *)((u8 *)temp_v0 + 0x7C) = *(V3l *)end_ang_tbl;
        *(V3l *)((u8 *)temp_v0 + 0x48) = *(V3l *)end_scl_tbl;
        fa_temp_v0_90->v = 0xF;
        fa_temp_v0_88->v = (s16) fa_temp_v0_90->v;
        M2C_FIELD(temp_v0, u8 **, 0x2C) = (u8 *) (model_work + 0x40);
        fa_temp_v0_1C->v = 0;
        fa_temp_v0_1E->v = 0;
        fa_temp_v0_28->v = 1;
        temp_v0 = (void *) (Pull_work(0, 5, 0));
        fa_temp_v0_7 = (void *)temp_v0;
        fa_temp_v0_2 = (void *)temp_v0;
        fa_temp_v0_90 = (void *)temp_v0;
        fa_temp_v0_88 = (void *)temp_v0;
        fa_temp_v0_28 = (void *)temp_v0;
        fa_temp_v0_23 = (void *)temp_v0;
        fa_temp_v0_22 = (void *)temp_v0;
        fa_temp_v0_1E = (void *)temp_v0;
        fa_temp_v0_1C = (void *)temp_v0;
        if (temp_v0 != 0) {
            M2C_FIELD(temp_v0, void (**)(), 0x10) = exbs_set_move;
            fa_temp_v0_2->v = 0;
            fa_temp_v0_22->v = (s8) arg0;
            fa_temp_v0_23->v = 5;
            fa_temp_v0_7->v = 0xD;
            *(V3l *)((u8 *)temp_v0 + 0x30) = *(V3l *)end_pos_tbl[10];
            *(V3l *)((u8 *)temp_v0 + 0x7C) = *(V3l *)end_ang_tbl;
            *(V3l *)((u8 *)temp_v0 + 0x48) = *(V3l *)end_scl_tbl;
            if (fa_temp_v0_22->v < 0) {
                fa_temp_v0_90->v = 0xC;
            } else {
                fa_temp_v0_90->v = (s16) arg0 / 2 + 0xC;
            }
            fa_temp_v0_88->v = (s16) fa_temp_v0_90->v;
            M2C_FIELD(temp_v0, u8 **, 0x2C) = (u8 *) (model_work + 0x40);
            fa_temp_v0_1C->v = 0;
            fa_temp_v0_1E->v = 0;
            fa_temp_v0_28->v = 1;
        }
    }
}

extern s32 exbs_set06_tbl;
static void exbs_set06(void) {
    typedef struct { f32 x, y, z; } V3f;
    PLW *wk;

    ending_set_sub(&exbs_set06_tbl, 1);
    wk = (PLW *)Pull_work(0, 5, 0);
    if (wk != 0) {
        wk->move = (void (*)(PLW *))exbs_set_move;
        wk->disp_on = 0;
        wk->unk_023 = 0x10;
        wk->step = 9;
        wk->pos3d_x_bits = 0;
        wk->pos3d_y_bits = 0;
        wk->pos3d_z_bits = 0x41A00000;
        *(V3f *)&wk->rot_x = *(V3f *)end_ang_tbl;
        *(V3f *)&wk->scale_x = *(V3f *)end_scl_tbl;
        wk->timer = 0;
        wk->timer2 = 0;
        wk->disp_flags = 0x10420;
        wk->alpha_bits = 0;
        wk->color_r_bits = 0x3F800000;
        wk->color_g_bits = 0x3F800000;
        wk->color_b_bits = 0x3F800000;
    }
}

extern s32 exbs_set07_tbl;
static void exbs_set07(void) {
    ending_set_sub(&exbs_set07_tbl, 1);
}

extern s8 bs2_set00_tbl[6];
extern s8 bs2_back_dead[4];
static M2C_UNK bs2_set00(void) {
    s8 i;
    s8 *p;
    s32 t2;
    PLW *wk;

    ending_set_sub3((s32 *)bs2_set00_tbl, 1);
    p = bs2_back_dead;
    t2 = 0x5A;
    for (i = 0; i < 4; i++) {
        wk = Pull_work(0, 5, 0);
        if (wk == 0) {
            return;
        }
        wk->move = (void (*)(PLW *))exbs_set_move;
        wk->disp_on = 0;
        wk->unk_022 = i;
        wk->unk_023 = 0x12;
        wk->step = *p++;
        *(EV3 *)&wk->pos3d_x = *(EV3 *)end_pos_tbl[0];
        *(EV3 *)&wk->rot_x = *(EV3 *)end_ang_tbl[0];
        *(EV3 *)&wk->scale_x = *(EV3 *)end_scl_tbl[0];
        *(EV3 *)&wk->unk_070 = *(EV3 *)&wk->pos3d_x;
        wk->unk_074_bits = 0x41C00000;
        wk->vel_x = i + 1;
        wk->model_id = wk->vel_x;
        wk->model = model_work + 0x40;
        wk->timer = 0x5A;
        wk->timer2 = t2;
        t2 += 0x1E0;
        wk->disp_flags = 1;
    }
    wk = Pull_work(0, 3, 0);
    if (wk == 0) {
        return;
    }
    wk->move = (void (*)(PLW *))exbs_set_move;
    wk->disp_on = 0;
    wk->unk_022 = 0;
    wk->unk_023 = 0;
    wk->step = 7;
    *(EV3 *)&wk->pos3d_x = *(EV3 *)end_pos_tbl[0];
    *(EV3 *)&wk->rot_x = *(EV3 *)end_ang_tbl[0];
    *(EV3 *)&wk->scale_x = *(EV3 *)end_scl_tbl[0];
    if (Sys->unk_03B[0xCE] == 3) {
        wk->vel_x = 5;
    } else {
        wk->vel_x = 6;
    }
    wk->model_id = wk->vel_x;
    wk->model = model_work + 0x40;
    wk->timer = 0;
    wk->timer2 = 0;
    wk->unk_08F = 0;
    wk->color_r_bits = wk->color_g_bits = wk->color_b_bits = 0x3F19999A;
    wk->disp_flags = 0x401;
}

extern s8 exbs_set10_tbl[];
extern f32 exbs_set10_posy[];
static M2C_UNK exbs_set10(void) {
    s32 i;
    PLW *wk;

    ending_set_sub3((s32 *)exbs_set10_tbl, 1);
    ending_set_sub2(exbs_set10_tbl + 6, 1);
    for (i = 0; i < 4; i++) {
        wk = Pull_work(0, 3, 0);
        if (wk == 0) {
            return;
        }
        wk->move = (void (*)(PLW *))exbs_set_move;
        wk->disp_on = 0;
        wk->unk_022 = i;
        wk->step = 4;
        *(EV3 *)&wk->scale_x = *(EV3 *)end_scl_tbl[0];
        wk->timer2 = 0;
        switch (i) {
        case 0:
        case 1:
            wk->vel_x = i + 9;
            wk->unk_023 = 7;
            *(EV3 *)&wk->rot_x = *(EV3 *)end_ang_tbl[0];
            *(EV3 *)&wk->pos3d_x = *(EV3 *)end_pos_tbl[0];
            if (i == 0) {
                wk->pos3d_z_bits = 0xC0B00000;
            } else {
                wk->pos3d_z_bits = 0xC0AE6666;
            }
            wk->unk_078 = wk->pos3d_z;
            break;
        case 2:
            wk->vel_x = 0x1F;
            wk->unk_023 = 0x13;
            *(EV3 *)&wk->rot_x = *(EV3 *)end_ang_tbl[1];
            *(EV3 *)&wk->pos3d_x = *(EV3 *)end_pos_tbl[5];
            wk->unk_078_bits = 0x3F800000;
            wk->unk_08F = 0x1E;
            break;
        case 3:
            wk->vel_x = 0x1F;
            wk->unk_023 = 0x13;
            *(EV3 *)&wk->rot_x = *(EV3 *)end_ang_tbl[1];
            *(EV3 *)&wk->pos3d_x = *(EV3 *)end_pos_tbl[6];
            wk->unk_078_bits = 0x3F000000;
            wk->unk_08F = 0x3C;
            break;
        }
        wk->unk_070 = wk->pos3d_x;
        wk->unk_074 = exbs_set10_posy[i];
        wk->model_id = wk->vel_x;
        wk->model = model_work + 0x40;
        wk->timer = 0xF0;
        wk->disp_flags = 1;
    }
}

extern s32 exbs_set11_tbl;
static void exbs_set11(void) {
    ending_set_sub(&exbs_set11_tbl, 1);
}

typedef struct { f32 x, y, z; } V3x;
extern f32 end_ang_tbl[2][3];
extern f32 end_pos_tbl[11][3];
extern f32 end_scl_tbl[1][3];
void exbs_set12(void) {
    struct { s8 p[0x1c]; s16 v; } *fa_temp_v0_1C;
    struct { s8 p[0x1e]; s16 v; } *fa_temp_v0_1E;
    struct { s8 p[0x23]; s8 v; } *fa_temp_v0_23;
    struct { s8 p[0x28]; s32 v; } *fa_temp_v0_28;
    struct { s8 p[0x74]; s32 v; } *fa_temp_v0_74;
    struct { s8 p[0x88]; s16 v; } *fa_temp_v0_88;
    struct { s8 p[0x90]; s32 v; } *fa_temp_v0_90;
    struct { s8 p[0x2]; s8 v; } *fa_temp_v0_2;
    struct { s8 p[0x7]; s8 v; } *fa_temp_v0_7;
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 3, 0));
    fa_temp_v0_7 = (void *)temp_v0;
    fa_temp_v0_2 = (void *)temp_v0;
    fa_temp_v0_90 = (void *)temp_v0;
    fa_temp_v0_88 = (void *)temp_v0;
    fa_temp_v0_74 = (void *)temp_v0;
    fa_temp_v0_28 = (void *)temp_v0;
    fa_temp_v0_23 = (void *)temp_v0;
    fa_temp_v0_1E = (void *)temp_v0;
    fa_temp_v0_1C = (void *)temp_v0;
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(), 0x10) = exbs_set_move;
        fa_temp_v0_2->v = 0;
        fa_temp_v0_23->v = 0xA;
        fa_temp_v0_7->v = 9;
        *(V3x *)((u8 *)temp_v0 + 0x30) = *(V3x *)end_pos_tbl;
        *(V3x *)((u8 *)temp_v0 + 0x7C) = *(V3x *)end_ang_tbl;
        *(V3x *)((u8 *)temp_v0 + 0x48) = *(V3x *)end_scl_tbl;
        *(V3x *)((u8 *)temp_v0 + 0x70) = *(V3x *)((u8 *)temp_v0 + 0x30);
        fa_temp_v0_74->v = 0xC12E3D71;
        fa_temp_v0_90->v = 0xD;
        fa_temp_v0_88->v = (s16) fa_temp_v0_90->v;
        M2C_FIELD(temp_v0, u8 **, 0x2C) = (u8 *) (model_work + 0x40);
        fa_temp_v0_1C->v = 0x78;
        fa_temp_v0_1E->v = 0x28;
        fa_temp_v0_28->v = 1;
    }
}

static void exbs_set13(void) {
    typedef struct { f32 x, y, z; } V3l;
    struct { s8 p[0x1c]; s16 v; } *fa_temp_v0_1C;
    struct { s8 p[0x1e]; s16 v; } *fa_temp_v0_1E;
    struct { s8 p[0x20]; s8 v; } *fa_temp_v0_20;
    struct { s8 p[0x21]; s8 v; } *fa_temp_v0_21;
    struct { s8 p[0x23]; s8 v; } *fa_temp_v0_23;
    struct { s8 p[0x28]; s32 v; } *fa_temp_v0_28;
    struct { s8 p[0x74]; s32 v; } *fa_temp_v0_74;
    struct { s8 p[0x88]; s16 v; } *fa_temp_v0_88;
    struct { s8 p[0x90]; s32 v; } *fa_temp_v0_90;
    struct { s8 p[0x2]; s8 v; } *fa_temp_v0_2;
    struct { s8 p[0x7]; s8 v; } *fa_temp_v0_7;
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 3, 0));
    fa_temp_v0_7 = (void *)temp_v0;
    fa_temp_v0_2 = (void *)temp_v0;
    fa_temp_v0_90 = (void *)temp_v0;
    fa_temp_v0_88 = (void *)temp_v0;
    fa_temp_v0_74 = (void *)temp_v0;
    fa_temp_v0_28 = (void *)temp_v0;
    fa_temp_v0_23 = (void *)temp_v0;
    fa_temp_v0_1E = (void *)temp_v0;
    fa_temp_v0_1C = (void *)temp_v0;
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(), 0x10) = exbs_set_move;
        fa_temp_v0_2->v = 0;
        fa_temp_v0_23->v = 0xB;
        fa_temp_v0_7->v = 0xE;
        *(V3l *)((u8 *)temp_v0 + 0x30) = *(V3l *)end_pos_tbl;
        *(V3l *)((u8 *)temp_v0 + 0x7C) = *(V3l *)end_ang_tbl;
        *(V3l *)((u8 *)temp_v0 + 0x48) = *(V3l *)end_scl_tbl;
        *(V3l *)((u8 *)temp_v0 + 0x70) = *(V3l *)((u8 *)temp_v0 + 0x30);
        fa_temp_v0_74->v = 0xC0F00000;
        fa_temp_v0_90->v = 0xE;
        fa_temp_v0_88->v = (s16) fa_temp_v0_90->v;
        M2C_FIELD(temp_v0, u8 **, 0x2C) = (u8 *) (model_work + 0x40);
        fa_temp_v0_1C->v = 0x12C;
        fa_temp_v0_1E->v = 0;
        fa_temp_v0_28->v = 1;
        temp_v0 = (void *) (Pull_work(0, 3, 0));
        fa_temp_v0_7 = (void *)temp_v0;
        fa_temp_v0_2 = (void *)temp_v0;
        fa_temp_v0_90 = (void *)temp_v0;
        fa_temp_v0_88 = (void *)temp_v0;
        fa_temp_v0_28 = (void *)temp_v0;
        fa_temp_v0_23 = (void *)temp_v0;
        fa_temp_v0_21 = (void *)temp_v0;
        fa_temp_v0_20 = (void *)temp_v0;
        fa_temp_v0_1E = (void *)temp_v0;
        fa_temp_v0_1C = (void *)temp_v0;
        if (temp_v0 != 0) {
            M2C_FIELD(temp_v0, void (**)(), 0x10) = exbs_set_move;
            fa_temp_v0_2->v = 0;
            fa_temp_v0_23->v = 8;
            fa_temp_v0_7->v = 0xB;
            *(V3l *)((u8 *)temp_v0 + 0x30) = *(V3l *)end_pos_tbl;
            *(V3l *)((u8 *)temp_v0 + 0x7C) = *(V3l *)end_ang_tbl;
            *(V3l *)((u8 *)temp_v0 + 0x48) = *(V3l *)end_scl_tbl;
            fa_temp_v0_90->v = 0x13;
            fa_temp_v0_88->v = (s16) fa_temp_v0_90->v;
            M2C_FIELD(temp_v0, u8 **, 0x2C) = (u8 *) (model_work + 0x40);
            fa_temp_v0_20->v = 8;
            fa_temp_v0_21->v = 6;
            fa_temp_v0_1C->v = 0;
            fa_temp_v0_1E->v = 0;
            fa_temp_v0_28->v = 1;
        }
    }
}

typedef struct { f32 x, y, z; } Vec3;
extern f32 end_ang_tbl[2][3];
extern f32 end_pos_tbl[11][3];
extern f32 end_scl_tbl[1][3];
static void exbs_set14(void) {
    struct { s8 p[0x1c]; s16 v; } *fa_temp_v0_1C;
    struct { s8 p[0x1e]; s16 v; } *fa_temp_v0_1E;
    struct { s8 p[0x20]; s8 v; } *fa_temp_v0_20;
    struct { s8 p[0x21]; s8 v; } *fa_temp_v0_21;
    struct { s8 p[0x23]; s8 v; } *fa_temp_v0_23;
    struct { s8 p[0x28]; s32 v; } *fa_temp_v0_28;
    struct { s8 p[0x88]; s16 v; } *fa_temp_v0_88;
    struct { s8 p[0x90]; s32 v; } *fa_temp_v0_90;
    struct { s8 p[0x2]; s8 v; } *fa_temp_v0_2;
    struct { s8 p[0x7]; s8 v; } *fa_temp_v0_7;
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 3, 0));
    fa_temp_v0_7 = (void *)temp_v0;
    fa_temp_v0_2 = (void *)temp_v0;
    fa_temp_v0_90 = (void *)temp_v0;
    fa_temp_v0_88 = (void *)temp_v0;
    fa_temp_v0_28 = (void *)temp_v0;
    fa_temp_v0_23 = (void *)temp_v0;
    fa_temp_v0_21 = (void *)temp_v0;
    fa_temp_v0_20 = (void *)temp_v0;
    fa_temp_v0_1E = (void *)temp_v0;
    fa_temp_v0_1C = (void *)temp_v0;
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(), 0x10) = exbs_set_move;
        fa_temp_v0_2->v = 0;
        fa_temp_v0_23->v = 8;
        fa_temp_v0_7->v = 0xE;
        *(Vec3 *)((u8 *)temp_v0 + 0x30) = *(Vec3 *)end_pos_tbl;
        *(Vec3 *)((u8 *)temp_v0 + 0x7C) = *(Vec3 *)end_ang_tbl;
        *(Vec3 *)((u8 *)temp_v0 + 0x48) = *(Vec3 *)end_scl_tbl;
        fa_temp_v0_90->v = 1;
        fa_temp_v0_88->v = (s16) fa_temp_v0_90->v;
        M2C_FIELD(temp_v0, u8 **, 0x2C) = (u8 *) (model_work + 0x40);
        fa_temp_v0_20->v = 8;
        fa_temp_v0_21->v = 6;
        fa_temp_v0_1C->v = 0;
        fa_temp_v0_1E->v = 0;
        fa_temp_v0_28->v = 1;
    }
}

static void to_staff_init(void) {
    Sys->unk_000[4] = 0;
    Sys->unk_000[5] = 0;
    Sys->unk_000[6] = 0;
    Sys->unk_000[7] = 0;
    M2C_FIELD(Sys, s16 *, 8) = 0;
    M2C_FIELD(Sys, s16 *, 0xA) = 0;
    M2C_FIELD(Sys, s16 *, 0xC) = 0;
    M2C_FIELD(Sys, s16 *, 0xE) = 0;
    M2C_FIELD(Sys, s16 *, 0x10) = 0;
    M2C_FIELD(Sys, s16 *, 0x12) = 0;
    M2C_FIELD(Sys, s16 *, 0x14) = 0;
}

void ending_stuf(void) {
    StaffrollMain();
}

void ending_exit();
void ending_exit(void) {
    Sys->unk_000[2] = 5;
    Sys->unk_000[3] = 0;
    Sys->unk_000[4] = 0;
    Sys->unk_000[5] = 0;
    Sys->unk_000[6] = 0;
    Sys->unk_000[7] = 0;
    Sys->unk_03B[0xC8] = 0;
}

M2C_UNK dm_mes_put00(s32 a0, s64 a1, M2C_UNK a2);
extern s32 ending_mes_no;
extern s8 ending_window;
static void ending_mes_sub(s32 arg0, M2C_UNK arg1, s64 arg2) {
    ending_mes_no = arg0;
    if (arg0 >= 0) {
        if (arg2 != 0) {
            ending_window = 0;
        } else {
            ending_window = 1;
        }
        dm_mes_put00(arg0, (s8) arg2, arg1);
    }
}

typedef struct {
    s8 a;
    s8 b;
    s16 t;
    s32 c;
} MES_SUB2;
extern MES_SUB2 *mes_sub2_adrs[];
extern s8 mes_sub2_max[4];
static void ending_mes_sub2(s8 arg0) {
    MES_SUB2 *p;

    p = mes_sub2_adrs[arg0];
    p += ending_free;
    ending_window = 0;
    if (M2C_FIELD(Sys, s16 *, 8) >= p->t) {
        ending_free += 1;
        if (ending_free > mes_sub2_max[arg0]) {
            ending_free = mes_sub2_max[arg0];
        }
    }
    dm_mes_put00(p->a, 1, p->c);
}

extern void nfDisp(char *, f32, f32, f32);
static void dm_mes_choi_ck(s16 arg0, s16 arg1);
void dm_mes_name_set(char *str, s32 x, s32 y);
void dm_mes_put(s32 a0, s32 a1, f32 *a2);
void dm_mes_put(s32 a0, s32 a1, f32 *a2) {
    extern u8 * RAM_FREE_WORK_START;
    char buf[0x50];
    s32 *p;
    s32 t;
    s16 cnt;
    s16 x;
    s16 y;
    s16 i;
    t = *(s32 *)(RAM_FREE_WORK_START + 0x4A9004);
    cnt = *(s8 *)((u8 *)((s32)(RAM_FREE_WORK_START + t) + 0x4A9000) + a0);
    p = (s32 *)*(s32 *)(RAM_FREE_WORK_START + 0x4A9000);
    p = (s32 *)(RAM_FREE_WORK_START + ((s32 *)(RAM_FREE_WORK_START + (s32)p + 0x4A9000))[a0] + 0x4A9000);
    nfSetColor(a1);
    x = a2[0];
    y = a2[1];
    for (i = 0; i < cnt; i++) {
        strcpy(buf, (char *)(RAM_FREE_WORK_START + *p + 0x4A9000));
        dm_mes_name_set(buf, x, y);
        dm_mes_choi_ck(a0, i);
        nfDisp(buf, x, y, a2[2]);
        y += 0x18;
        p++;
    }
}

void dm_mes_put(s32 a0, s32 a1, f32 *a2);
M2C_UNK dm_mes_put00(s32 a0, s64 a1, M2C_UNK a2) {
    f32 sp10[3];

    sp10[0] = (f32) dm_mespos_tbl[a1].x;
    sp10[1] = (f32) dm_mespos_tbl[a1].y;
    sp10[2] = 2.0f;
    dm_mes_put(a0, a2, sp10);
}

extern s8 dm_mes_work[8];
void dm_mes_ini();
void dm_mes_ini(void) {
    dm_mes_work[0] = 0;
    dm_mes_work[1] = 0;
    dm_mes_work[2] = 0;
    dm_mes_work[3] = 0;
}

void dm_mes_put01(s8 arg0, s8 arg1, s8 arg2);
void dm_mes_put01(s8 arg0, s8 arg1, s8 arg2) {
    dm_mes_work[0] = arg0;
    dm_mes_work[1] = arg1;
    dm_mes_work[2] = arg2;
    dm_mes_work[3] = 1;
}

void draw_dm_mes(void);
void draw_dm_mes(void) {
    f32 sp10[3];

    if (dm_mes_work[3] != 0) {
        sp10[0] = (f32) dm_mespos_tbl[dm_mes_work[1]].x;
        sp10[1] = (f32) dm_mespos_tbl[dm_mes_work[1]].y;
        sp10[2] = 2.0f;
        dm_mes_put((u8) dm_mes_work[0], dm_mes_work[2], sp10);
        dm_mes_work[3] = 0;
    }
}

extern s32 no2code2(void *, char *);
extern u8 PlayerName[];
extern char anon_1088[];
extern char anon_1089[];
extern char anon_1090[];
extern char anon_1091[];
extern u8 pl_sex_tbl[];
extern u8 player_name_init_tbl[];

void dm_mes_name_set(char *str, s32 x, s32 y) {
    char buf[28];
    s8 col[2] = {6, 8};
    s32 len;
    s8 i;
    s8 kind;
    s16 k;
    char *b;

    s8 pl;
    s32 n;


    len = strlen(str);
    kind = -1;
    for (i = 0; i < len; i++) {
        if (strncmp(str + i, anon_1088, 2) == 0) {
            kind = 0;
            break;
        }
        if (strncmp(str + i, anon_1089, 2) == 0) {
            kind = 1;
            break;
        }
        if (strncmp(str + i, anon_1090, 2) == 0) {
            kind = 2;
            break;
        }
    }
    if (kind >= 0) {
        k = i;
        b = buf;
        n = Sys->unk_03B[0xD6] * 0x5D0;
        pl = *(kind + (&player_work->unk_518[4] + n));
        if (*(kind + (&player_work->unk_518[8] + n)) > 7) {
            n = no2code2(PlayerName + pl * 8, b);
            b[n] = 0;
        } else {
            n = no2code2(player_name_init_tbl + pl * 8, b);
            b[n] = 0;
        }
        str[k] = 0;
        strcat(str, b);
        strcat(str, anon_1091);
        strlen(str);
        nfSetColor(col[pl_sex_tbl[pl]]);
        nfDisp(b, (f32)(x + k * 10), (f32)y, 1.0f);
        nfSetColor(0);
    }
}

static void dm_mes_choi_ck(s16 arg0, s16 arg1) {
    if ((arg0 == 0xE7) && (arg1 == 1)) {
        nfSetColor(0xA);
    }
}
