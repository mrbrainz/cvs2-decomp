#include "common.h"
#include "plw.h"
#include "m2c.h"

extern void (*ad_demo_jmp__39[])();
extern u32 ck_sec;
extern u32 keep_msec;

void AdDemoMain(void);
void AdDemoMain(void) {
    s32 var_v0;

    if (Sys->unk_000[2] >= 3) {
        ck_sec = flMISCGetMicroSecond();
        var_v0 = ck_sec - keep_msec;
        if (var_v0 < 0) {
            var_v0 = -var_v0;
        }
        ck_sec = var_v0;
    }
    ad_demo_jmp__39[Sys->unk_000[2]]();
}

M2C_UNK ad_cam_set(M2C_UNK);
extern u32 ck_sec;
extern s32 keep_ck_sec;
extern s32 keep_sec;
extern s32 keep_usec;
extern s32 now_sec;
extern s32 now_usec;
void ad_demo_init(void);
void ad_demo_init(void) {
    s32 sp18[2];

    flMISCGetTimeOfDay(sp18);
    if (LoadBusyCheck() == 0) {
        Sys->unk_000[7] = 0;
        Sys->unk_000[6] = 0;
        Sys->unk_000[5] = 0;
        Sys->unk_000[4] = 0;
        Sys->unk_000[3] = 0;
        M2C_FIELD(Sys, s16 *, 0xC) = 0;
        screen_init();
        Palette_Init();
        Texture_Init();
        Work_init_all();
        keep_sec = 0;
        keep_usec = 0;
        now_sec = 0;
        now_usec = 0;
        keep_ck_sec = 0;
        ck_sec = 0;
        camera_init(0);
        ad_cam_set(0);
        bg_set(0);
        fog_init(0);
        sdOpenVoiceLoadN();
        Sys->unk_000[2] += 1;
        M2C_FIELD(Sys, s16 *, 0xC) = 0xF0;
    }
}

void ad_demo_init_wait(void);
void ad_demo_init_wait(void) {
    s32 sp18[2];
    s16 temp_v1;

    flMISCGetTimeOfDay(sp18);
    if (M2C_FIELD(Sys, s16 *, 0xC) == 0xF0) {
        load_set(0xC);
    }
    if (M2C_FIELD(Sys, s16 *, 0xC) == 0xEF) {
        CpSnd_stream_play(0xC);
        CpSnd_pause_on();
    }
    temp_v1 = M2C_FIELD(Sys, s16 *, 0xC) - 1;
    M2C_FIELD(Sys, s16 *, 0xC) = temp_v1;
    if ((s16) temp_v1 <= 0) {
        M2C_FIELD(Sys, s16 *, 0xC) = 0;
        Sys->unk_000[2] += 1;
    }
}

M2C_UNK ad_demo_set00();
M2C_UNK ad_demo_set01();
M2C_UNK ad_demo_set02();
M2C_UNK ad_demo_set03();
extern s32 keep_ck_sec;
extern s32 keep_sec;
extern s32 keep_usec;
extern s32 now_sec;
extern s32 now_usec;

void ad_demo_move00(void);
void ad_demo_move00(void) {
    s32 sp18[2];

    flMISCGetTimeOfDay(sp18);
    ad_demo_set00();
    ad_demo_set01();
    ad_demo_set02();
    ad_demo_set03();
    M2C_FIELD(Sys, s16 *, 8) = 0x578;
    CpSnd_pause_off();
    flMISCGetTimeOfDay(sp18);
    keep_sec = sp18[0];
    keep_usec = sp18[1];
    keep_ck_sec = sp18[1] + (sp18[0] * 0xF4240);
    keep_msec = flMISCGetMicroSecond();
    now_sec = 0;
    now_usec = 0;
    Sys->unk_000[2] += 1;
}

void draw_AdDemo();
extern u32 ck_sec;
void ad_demo_move01(void);
void ad_demo_move01(void) {
    s16 temp_v0;
    s8 temp_v1;

    M2C_FIELD(Sys, s16 *, 0xC) = (s16) (M2C_FIELD(Sys, s16 *, 0xC) + 1);
    temp_v1 = Sys->unk_000[6];
    switch (temp_v1) {                              /* irregular */
    case 0:
        if ((u32) ck_sec >= 0x2F0D3AU) {
            CpSnd_sl_vo_Req(0, 8, 0);
            Sys->unk_000[6] += 1;
        }
        break;
    case 1:
        if ((u32) ck_sec >= 0x01298A08U) {
            screen_fade_set(-1, 6, 1);
            Sys->unk_000[6] += 1;
            M2C_FIELD(Sys, s16 *, 8) = 6;
        }
        break;
    case 2:
        temp_v0 = M2C_FIELD(Sys, s16 *, 8) - 1;
        M2C_FIELD(Sys, s16 *, 8) = temp_v0;
        if ((s16) temp_v0 < 0) {
            Sys->unk_000[2] += 1;
        }
        break;
    }
    ad_cam_set(1);
    Work_move(0);
    Work_move(1);
    Work_move(3);
    Work_move(4);
    GameTransSet((s32 *) draw_AdDemo);
}

M2C_UNK ad_demo_set10();
M2C_UNK ad_demo_set11();
void ad_demo_move02(void);
void ad_demo_move02(void) {
    M2C_FIELD(Sys, s16 *, 0xC) = 0;
    Palette_Init();
    Texture_Init();
    Work_init_all();
    camera_init(0);
    ad_cam_set(2);
    bg_set(0);
    fog_init(2);
    load_set(0xD);
    ad_demo_set10();
    ad_demo_set11();
    M2C_FIELD(Sys, s16 *, 8) = 0x2EE;
    Sys->unk_000[2] += 1;
    Sys->unk_000[6] = 0;
    screen_fade_set(-1, 4, 0);
}

void ad_demo_move03(void);
void ad_demo_move03(void);
void ad_demo_move03(void) {
    s16 temp_v0_2;
    s8 temp_v0;

    M2C_FIELD(Sys, s16 *, 0xC) = (s16)(M2C_FIELD(Sys, s16 *, 0xC) + 1);
    temp_v0 = Sys->unk_000[6];
    switch (temp_v0) {
    case 0:
        if ((u32)ck_sec >= 0x0196A6D7U) {
            screen_fade_set(-1, 8, 1);
            Sys->unk_000[6] += 1;
            M2C_FIELD(Sys, s16 *, 8) = 8;
        }
        break;
    case 1:
        temp_v0_2 = M2C_FIELD(Sys, s16 *, 8) - 1;
        M2C_FIELD(Sys, s16 *, 8) = temp_v0_2;
        if ((s16)temp_v0_2 < 0) {
            Sys->unk_000[2] += 1;
        }
        break;
    }
    ad_cam_set(3);
    Work_move(0);
    Work_move(1);
    fog_move();
    GameTransSet((s32 *)draw_AdDemo);
}

M2C_UNK ad_demo_set20();
M2C_UNK ad_demo_set21();
void ad_demo_move04(void);
void ad_demo_move04(void) {
    M2C_FIELD(Sys, s16 *, 0xC) = 0;
    Palette_Init();
    Texture_Init();
    Work_init_all();
    camera_init(0);
    ad_cam_set(4);
    bg_set(0);
    fog_init(2);
    load_set(0xE);
    ad_demo_set20();
    ad_demo_set21();
    M2C_FIELD(Sys, s16 *, 8) = 0x1EA;
    Sys->unk_000[2] += 1;
    Sys->unk_000[7] = 0;
    Sys->unk_000[6] = 0;
    screen_fade_set(-1, 4, 0);
}

M2C_UNK ad_cam_set(M2C_UNK);
void draw_AdDemo00(void);
void draw_AdDemo01(void);
void ad_demo_move05(void);
void ad_demo_move05(void) {
    s16 temp_v0_2;
    s8 temp_v0;

    M2C_FIELD(Sys, s16 *, 0xC) = (s16)(M2C_FIELD(Sys, s16 *, 0xC) + 1);
    temp_v0 = Sys->unk_000[6];
    switch (temp_v0) {
    case 0:
        if ((u32)ck_sec >= 0x0210B88FU) {
            screen_fade_set(-1, 6, 1);
            Sys->unk_000[6] += 1;
            M2C_FIELD(Sys, s16 *, 8) = 6;
        }
        break;
    case 1:
        temp_v0_2 = M2C_FIELD(Sys, s16 *, 8) - 1;
        M2C_FIELD(Sys, s16 *, 8) = temp_v0_2;
        if ((s16)temp_v0_2 < 0) {
            Sys->unk_000[2] += 1;
        }
        break;
    }
    ad_cam_set(5);
    Work_move(0);
    Work_move(1);
    Work_move(4);
    fog_move();
    switch (Sys->unk_000[7]) {
    case 0:
        if ((u32)ck_sec >= 0x01A68E1CU) {
            Sys->unk_000[7] += 1;
        }
        GameTransSet((s32 *)draw_AdDemo00);
        break;
    case 1:
        if ((u32)ck_sec >= 0x01AD3C38U) {
            Sys->unk_000[7] += 1;
        }
        GameTransSet((s32 *)draw_AdDemo01);
        break;
    case 2:
        if ((u32)ck_sec >= 0x01BA9872U) {
            Sys->unk_000[7] += 1;
        }
        GameTransSet((s32 *)draw_AdDemo00);
        break;
    case 3:
        if ((u32)ck_sec >= 0x01C1468EU) {
            Sys->unk_000[7] += 1;
        }
        GameTransSet((s32 *)draw_AdDemo01);
        break;
    case 4:
        if ((u32)ck_sec >= 0x01C7F4AAU) {
            Sys->unk_000[7] += 1;
        }
        GameTransSet((s32 *)draw_AdDemo00);
        break;
    case 5:
        if ((u32)ck_sec >= 0x01CEA2C6U) {
            Sys->unk_000[7] += 1;
        }
        GameTransSet((s32 *)draw_AdDemo01);
        break;
    case 6:
        if ((u32)ck_sec >= 0x01DC5C8AU) {
            Sys->unk_000[7] += 1;
        }
        GameTransSet((s32 *)draw_AdDemo00);
        break;
    case 7:
        if ((u32)ck_sec >= 0x01E3396BU) {
            Sys->unk_000[7] += 1;
        }
        GameTransSet((s32 *)draw_AdDemo01);
        break;
    case 8:
        if ((u32)ck_sec >= 0x01EA164CU) {
            Sys->unk_000[7] += 1;
        }
        GameTransSet((s32 *)draw_AdDemo00);
        break;
    case 9:
        if ((u32)ck_sec >= 0x01F0F32DU) {
            Sys->unk_000[7] += 1;
        }
        GameTransSet((s32 *)draw_AdDemo01);
        break;
    case 10:
        if ((u32)ck_sec >= 0x01FEACF1U) {
            Sys->unk_000[7] += 1;
        }
        GameTransSet((s32 *)draw_AdDemo00);
        break;
    case 11:
        GameTransSet((s32 *)draw_AdDemo01);
        break;
    }
}

M2C_UNK ad_demo_set30();
M2C_UNK ad_demo_set31();
M2C_UNK ad_demo_set32();
void ad_demo_move06(void);
void ad_demo_move06(void) {
    M2C_FIELD(Sys, s16 *, 0xC) = 0;
    Palette_Init();
    Texture_Init();
    Work_init_all();
    camera_init(0);
    ad_cam_set(6);
    bg_set(0);
    fog_init(2);
    load_set(0xF);
    ad_demo_set30();
    ad_demo_set31();
    ad_demo_set32();
    M2C_FIELD(Sys, s16 *, 8) = 0xBE;
    Sys->unk_000[2] += 1;
    Sys->unk_000[6] = 0;
    screen_fade_set(-1, 4, 0);
}

void draw_AdDemo3();
void ad_demo_move07(void);
void ad_demo_move07(void);
void ad_demo_move07(void) {
    s16 temp_v0_2;
    s8 temp_v0;

    M2C_FIELD(Sys, s16 *, 0xC) = (s16)(M2C_FIELD(Sys, s16 *, 0xC) + 1);
    temp_v0 = Sys->unk_000[6];
    switch (temp_v0) {
    case 0:
        if ((u32)ck_sec >= 0x0255C6F9U) {
            screen_fade_set(-1, 6, 1);
            Sys->unk_000[6] += 1;
            M2C_FIELD(Sys, s16 *, 8) = 6;
        }
        break;
    case 1:
        temp_v0_2 = M2C_FIELD(Sys, s16 *, 8) - 1;
        M2C_FIELD(Sys, s16 *, 8) = temp_v0_2;
        if ((s16)temp_v0_2 < 0) {
            Sys->unk_000[2] += 1;
        }
        break;
    }
    ad_cam_set(7);
    Work_move(0);
    Work_move(1);
    Work_move(3);
    fog_move();
    GameTransSet((s32 *)draw_AdDemo3);
}

M2C_UNK ad_demo_set40();
M2C_UNK ad_demo_set41();
void ad_demo_move08(void);
void ad_demo_move08(void) {
    M2C_FIELD(Sys, s16 *, 0xC) = 0;
    Palette_Init();
    Texture_Init();
    Work_init_all();
    camera_init(0);
    ad_cam_set(8);
    bg_set(0);
    fog_init(1);
    load_set(0x10);
    ad_demo_set40();
    ad_demo_set41();
    M2C_FIELD(Sys, s16 *, 8) = 0xDC;
    Sys->unk_000[2] += 1;
    Sys->unk_000[6] = 0;
    screen_fade_set(-1, 4, 0);
}

void draw_AdDemo2();
void ad_demo_move09(void);
void ad_demo_move09(void);
void ad_demo_move09(void) {
    s16 temp_v0_2;
    s8 temp_v0;

    M2C_FIELD(Sys, s16 *, 0xC) = (s16)(M2C_FIELD(Sys, s16 *, 0xC) + 1);
    temp_v0 = Sys->unk_000[6];
    switch (temp_v0) {
    case 0:
        if ((u32)ck_sec >= 0x027E78F1U) {
            screen_fade_set(-1, 6, 1);
            Sys->unk_000[6] += 1;
            M2C_FIELD(Sys, s16 *, 8) = 6;
        }
        break;
    case 1:
        temp_v0_2 = M2C_FIELD(Sys, s16 *, 8) - 1;
        M2C_FIELD(Sys, s16 *, 8) = temp_v0_2;
        if ((s16)temp_v0_2 < 0) {
            Sys->unk_000[2] += 1;
        }
        break;
    }
    ad_cam_set(9);
    Work_move(0);
    Work_move(1);
    fog_move();
    GameTransSet((s32 *)draw_AdDemo2);
}

M2C_UNK ad_demo_set50();
M2C_UNK ad_demo_set51();
void ad_demo_move0a(void);
void ad_demo_move0a(void) {
    M2C_FIELD(Sys, s16 *, 0xC) = 0;
    Palette_Init();
    Texture_Init();
    Work_init_all();
    camera_init(0);
    ad_cam_set(0xA);
    bg_set(0);
    fog_init(1);
    load_set(0x11);
    ad_demo_set50();
    ad_demo_set51();
    M2C_FIELD(Sys, s16 *, 8) = 0x24E;
    Sys->unk_000[2] += 1;
    Sys->unk_000[6] = 0;
    screen_fade_set(-1, 8, 0);
}

void draw_AdDemo();
void battle_type_disp();

void ad_demo_move0b(void);
void ad_demo_move0b(void) {
    s16 temp_v0;
    s16 temp_v0_3;
    s16 temp_v0_4;
    s8 temp_v0_2;

    temp_v0 = M2C_FIELD(Sys, s16 *, 0xC) + 1;
    M2C_FIELD(Sys, s16 *, 0xC) = temp_v0;
    if ((s16) temp_v0 > 0x3C) {
        copyright_disp();
        GameTransSet((s32 *) battle_type_disp);
        demo_insert_disp();
        demo_credit_disp();
    }
    temp_v0_2 = Sys->unk_000[6];
    switch (temp_v0_2) {
    case 0:
        if ((u32) ck_sec >= 0x02887FA0U) {
            CpSnd_sl_vo_Req(4, 8, 0);
            Sys->unk_000[6] += 1;
        }
        break;
    case 1:
        if ((u32) ck_sec >= 0x02BE299BU) {
            CpSnd_sl_vo_Req(1, 8, 0);
            Sys->unk_000[6] += 1;
        }
        break;
    case 2:
        if ((u32) ck_sec >= 0x02F34F60U) {
            if (Sys->unk_000[0x2F] == 0) {
                CpSnd_sl_vo_Req(2, 8, 0);
            } else {
                CpSnd_sl_vo_Req(3, 8, 0);
            }
            Sys->unk_000[6] += 1;
        }
        break;
    case 3:
        temp_v0_3 = M2C_FIELD(Sys, s16 *, 8) - 1;
        M2C_FIELD(Sys, s16 *, 8) = temp_v0_3;
        if ((s16) temp_v0_3 < 0) {
            screen_fade_set(-1, 8, 1);
            Sys->unk_000[6] += 1;
            M2C_FIELD(Sys, s16 *, 8) = 8;
        }
        break;
    case 4:
        temp_v0_4 = M2C_FIELD(Sys, s16 *, 8) - 1;
        M2C_FIELD(Sys, s16 *, 8) = temp_v0_4;
        if ((s16) temp_v0_4 < 0) {
            Sys->unk_000[2] += 1;
        }
        break;
    }
    ad_cam_set(0xB);
    Work_move(0);
    Work_move(1);
    Work_move(5);
    fog_move();
    GameTransSet((s32 *) draw_AdDemo);
}

void ad_demo_exit(void);
void ad_demo_exit(void) {
    Sys->unk_000[1] += 1;
    Sys->unk_000[7] = 0;
    Sys->unk_000[6] = 0;
    Sys->unk_000[5] = 0;
    Sys->unk_000[4] = 0;
    Sys->unk_000[3] = 0;
    Sys->unk_000[2] = 0;
    screen_init();
}

INCLUDE_ASM("asm/nonmatchings/ad_3675B0", ad_cam_set);

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} VEC3F;
void cam_move_pos_tar_set(f32 *arg0, VEC3F *arg1, VEC3F *arg2, void *arg3, s8 arg4);
void cam_move_pos_tar_set(f32 *arg0, VEC3F *arg1, VEC3F *arg2, void *arg3, s8 arg4) {
    arg0[0] = arg1[arg4].x;
    arg0[1] = arg1[arg4].y;
    arg0[2] = arg1[arg4].z;
    arg0[3] = arg2[arg4].x;
    arg0[4] = arg2[arg4].y;
    arg0[5] = arg2[arg4].z;
}

void cam_move_pos_tar2(f32 *arg0, VEC3F *arg1, VEC3F *arg2, u32 *arg3, s8 arg4);
void cam_move_pos_tar2(f32 *arg0, VEC3F *arg1, VEC3F *arg2, u32 *arg3, s8 arg4);
void cam_move_pos_tar2(f32 *arg0, VEC3F *arg1, VEC3F *arg2, u32 *arg3, s8 arg4) {
    arg0[0] = arg1[arg4 - 1].x + (((f32)(ck_sec - arg3[arg4 - 1]) * (arg1[arg4].x - arg1[arg4 - 1].x)) / (f32)(arg3[arg4] - arg3[arg4 - 1]));
    arg0[1] = arg1[arg4 - 1].y + (((f32)(ck_sec - arg3[arg4 - 1]) * (arg1[arg4].y - arg1[arg4 - 1].y)) / (f32)(arg3[arg4] - arg3[arg4 - 1]));
    arg0[2] = arg1[arg4 - 1].z + (((f32)(ck_sec - arg3[arg4 - 1]) * (arg1[arg4].z - arg1[arg4 - 1].z)) / (f32)(arg3[arg4] - arg3[arg4 - 1]));
    arg0[3] = arg2[arg4 - 1].x + (((f32)(ck_sec - arg3[arg4 - 1]) * (arg2[arg4].x - arg2[arg4 - 1].x)) / (f32)(arg3[arg4] - arg3[arg4 - 1]));
    arg0[4] = arg2[arg4 - 1].y + (((f32)(ck_sec - arg3[arg4 - 1]) * (arg2[arg4].y - arg2[arg4 - 1].y)) / (f32)(arg3[arg4] - arg3[arg4 - 1]));
    arg0[5] = arg2[arg4 - 1].z + (((f32)(ck_sec - arg3[arg4 - 1]) * (arg2[arg4].z - arg2[arg4 - 1].z)) / (f32)(arg3[arg4] - arg3[arg4 - 1]));
}
