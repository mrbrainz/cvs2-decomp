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

void ad_cam_set(u32 arg0);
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

void ad_cam_set(u32 arg0);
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

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} VEC3F;
void cam_move_pos_tar_set(f32 *arg0, VEC3F *arg1, VEC3F *arg2, u32 *arg3, s8 arg4);
void cam_move_pos_tar2(f32 *arg0, VEC3F *arg1, VEC3F *arg2, u32 *arg3, s8 arg4);
void cam_move_pos_tar2(f32 *arg0, VEC3F *arg1, VEC3F *arg2, u32 *arg3, s8 arg4);
typedef struct {
    VEC3F eye;    /* 0x00 */
    VEC3F tgt;    /* 0x0C */
    f32 unk18[4]; /* 0x18 */
    f32 rol;      /* 0x28 */
    f32 unk2C;    /* 0x2C */
    f32 fov;      /* 0x30 */
    s32 u34;      /* 0x34 */
    u16 u38;      /* 0x38 */
    s16 u3A;      /* 0x3A */
    s16 u3C;      /* 0x3C */
    s16 u3E;      /* 0x3E */
} TlCam;
s32 fptosi(f32);
f32 flArcTan(f32);
f32 flCos(f32);
f32 flTan(f32);
extern VEC3F ad_cam_pos[];
extern VEC3F ad_cam_tar[];
extern u32 ad_demo_cam_time[];
extern VEC3F ad_cam_pos2[];
extern VEC3F ad_cam_tar2[];
extern u32 ad_demo_cam_time2[];
extern VEC3F ad_cam_pos3[];
extern VEC3F ad_cam_tar3[];
extern u32 ad_demo_cam_time3[];
extern VEC3F ad_cam_pos10[];
extern VEC3F ad_cam_tar10[];
extern f32 ad_cam_rol10[];
extern u32 ad_demo_cam_time10[];
extern VEC3F ad_cam_pos11[];
extern VEC3F ad_cam_tar11[];
extern u32 ad_demo_cam_time11[];
extern VEC3F ad_cam_pos20[];
extern VEC3F ad_cam_tar20[];
extern f32 ad_cam_rol20[];
extern u32 ad_demo_cam_time20[];
extern VEC3F ad_cam_pos21[];
extern VEC3F ad_cam_tar21[];
extern f32 ad_cam_rol21[];
extern u32 ad_demo_cam_time21[];
extern VEC3F ad_cam_pos30[];
extern VEC3F ad_cam_tar30[];
extern u32 ad_demo_cam_time30[];
extern VEC3F ad_cam_pos31[];
extern VEC3F ad_cam_tar31[];
extern f32 ad_cam_rol31[];
extern u32 ad_demo_cam_time31[];
extern VEC3F ad_cam_pos32[];
extern VEC3F ad_cam_tar32[];
extern u32 ad_demo_cam_time32[];
extern VEC3F ad_cam_pos40[];
extern VEC3F ad_cam_tar40[];
extern f32 ad_cam_rol40[];
extern u32 ad_demo_cam_time40[];
extern VEC3F ad_cam_pos50[];
extern VEC3F ad_cam_tar50[];
extern s32 ad_demo_cam_time50[];
extern VEC3F ad_cam_shake_pos50[];
extern s32 ad_demo_cam_shake_time50[];
extern TlCam cam_w[4];
void ad_cam_set(u32 arg0) {
    TlCam *cw1;
    TlCam *cw2;
    s8 idx;
    s32 tmp;

    switch (arg0) {
    case 0:
        cam_w[0].eye = ad_cam_pos[0];
        cam_w[0].tgt = ad_cam_tar[0];
        cam_w[0].fov = 2.0f * ((180.0f * flArcTan(0.75f * flTan(0.52359879f))) / 3.1415927f);
        cam_w[0].u34 = 0;

        cw1 = &cam_w[1];
        cw1->eye = ad_cam_pos[0];
        cw1->tgt = ad_cam_tar[0];
        cw1->fov = 2.0f * ((180.0f * flArcTan(0.75f * flTan(0.52359879f))) / 3.1415927f);
        cw1->u34 = 0;

        cw2 = &cam_w[2];
        cw2->eye = ad_cam_pos3[0];
        cw2->tgt = ad_cam_tar3[0];
        cw2->fov = 2.0f * ((180.0f * flArcTan(0.75f * flTan(0.52359879f))) / 3.1415927f);
        cw2->u34 = 0;

        cw1 = &cam_w[3];
        cw1->eye = ad_cam_pos2[0];
        cw1->tgt = ad_cam_tar2[0];
        cw1->fov = 2.0f * ((180.0f * flArcTan(0.75f * flTan(0.479965538f))) / 3.1415927f);
        cw1->u34 = 0;

        Sys->unk_000[3] = 0;
        Sys->unk_000[4] = 0;
        Sys->unk_000[5] = 0;
        break;

    case 1:
        if ((u32)ck_sec >= ad_demo_cam_time[Sys->unk_000[3]]) {
            cam_move_pos_tar_set((f32 *)&cam_w[0], ad_cam_pos, ad_cam_tar, ad_demo_cam_time, Sys->unk_000[3]);
            Sys->unk_000[3] += 1;
        } else {
            cam_move_pos_tar2((f32 *)&cam_w[0], ad_cam_pos, ad_cam_tar, ad_demo_cam_time, Sys->unk_000[3]);
        }
        cam_w[0].eye.x *= 10.0f;
        cam_w[0].eye.y *= 10.0f;
        cam_w[0].eye.z *= 10.0f;
        cam_w[0].tgt.x *= 10.0f;
        cam_w[0].tgt.y *= 10.0f;
        cam_w[0].tgt.z *= 10.0f;
        cam_w[1].eye = cam_w[0].eye;
        cam_w[1].tgt = cam_w[0].tgt;

        if ((u32)ck_sec >= ad_demo_cam_time2[Sys->unk_000[4]]) {
            cam_move_pos_tar_set((f32 *)&cam_w[3], ad_cam_pos2, ad_cam_tar2, ad_demo_cam_time2, Sys->unk_000[4]);
            Sys->unk_000[4] += 1;
        } else {
            cam_move_pos_tar2((f32 *)&cam_w[3], ad_cam_pos2, ad_cam_tar2, ad_demo_cam_time2, Sys->unk_000[4]);
        }

        if ((u32)ck_sec >= ad_demo_cam_time3[Sys->unk_000[5]]) {
            cam_move_pos_tar_set((f32 *)&cam_w[2], ad_cam_pos3, ad_cam_tar3, ad_demo_cam_time3, Sys->unk_000[5]);
            Sys->unk_000[5] += 1;
        } else {
            cam_move_pos_tar2((f32 *)&cam_w[2], ad_cam_pos3, ad_cam_tar3, ad_demo_cam_time3, Sys->unk_000[5]);
        }
        cam_w[2].eye.x *= 10.0f;
        cam_w[2].eye.y *= 10.0f;
        cam_w[2].eye.z *= 10.0f;
        cam_w[2].tgt.x *= 10.0f;
        cam_w[2].tgt.y *= 10.0f;
        cam_w[2].tgt.z *= 10.0f;
        break;

    case 2:
        cam_w[0].eye = ad_cam_pos10[0];
        cam_w[0].tgt = ad_cam_tar10[0];
        cam_w[0].rol = ad_cam_rol10[0];
        cam_w[0].fov = 2.0f * ((180.0f * flArcTan(0.75f * flTan(0.479965538f))) / 3.1415927f);
        cam_w[0].u34 = 0;

        cw1 = &cam_w[1];
        cw1->eye = ad_cam_pos11[0];
        cw1->tgt = ad_cam_tar11[0];
        cw1->fov = 2.0f * ((180.0f * flArcTan(0.75f * flTan(1.22173059f))) / 3.1415927f);
        cw1->u34 = 0;
        cw1->u38 = 0x71C;

        Sys->unk_000[3] = 0;
        Sys->unk_000[4] = 0;
        break;

    case 3:
        if ((u32)ck_sec >= ad_demo_cam_time10[Sys->unk_000[3]]) {
            cam_move_pos_tar_set((f32 *)&cam_w[0], ad_cam_pos10, ad_cam_tar10, ad_demo_cam_time10, Sys->unk_000[3]);
            cam_w[0].rol = ad_cam_rol10[Sys->unk_000[3]];
            Sys->unk_000[3] += 1;
        } else {
            cam_move_pos_tar2((f32 *)&cam_w[0], ad_cam_pos10, ad_cam_tar10, ad_demo_cam_time10, Sys->unk_000[3]);
            idx = Sys->unk_000[3];
            cam_w[0].rol = ad_cam_rol10[idx - 1] + ((f32)(ck_sec - ad_demo_cam_time10[idx - 1]) * ((ad_cam_rol10[idx] - ad_cam_rol10[idx - 1]) / (f32)(ad_demo_cam_time10[idx] - ad_demo_cam_time10[idx - 1])));
        }
        cam_w[0].u38 = (s16)fptosi(0.5f + ((65536.0f * cam_w[0].rol) / 360.0f));
        cam_w[0].eye.x *= 10.0f;
        cam_w[0].eye.y *= 10.0f;
        cam_w[0].eye.z *= 10.0f;
        cam_w[0].tgt.x *= 10.0f;
        cam_w[0].tgt.y *= 10.0f;
        cam_w[0].tgt.z *= 10.0f;

        if ((u32)ck_sec >= ad_demo_cam_time11[Sys->unk_000[4]]) {
            cam_move_pos_tar_set((f32 *)&cam_w[1], ad_cam_pos11, ad_cam_tar11, ad_demo_cam_time11, Sys->unk_000[4]);
            Sys->unk_000[4] += 1;
        } else {
            cam_move_pos_tar2((f32 *)&cam_w[1], ad_cam_pos11, ad_cam_tar11, ad_demo_cam_time11, Sys->unk_000[4]);
        }
        break;

    case 4:
        cam_w[0].eye = ad_cam_pos20[0];
        cam_w[0].tgt = ad_cam_tar20[0];
        cam_w[0].rol = ad_cam_rol20[0];
        cam_w[0].fov = 2.0f * ((180.0f * flArcTan(0.75f * flTan(0.479965538f))) / 3.1415927f);
        cam_w[0].u34 = 0;

        cw1 = &cam_w[1];
        cw1->eye = ad_cam_pos21[0];
        cw1->tgt = ad_cam_tar21[0];
        cw1->rol = ad_cam_rol21[0];
        cw1->fov = 2.0f * ((180.0f * flArcTan(0.75f * flTan(0.479965538f))) / 3.1415927f);
        cw1->u34 = 0;

        Sys->unk_000[3] = 0;
        Sys->unk_000[4] = 0;
        break;

    case 5:
        if ((u32)ck_sec >= ad_demo_cam_time20[Sys->unk_000[3]]) {
            cam_move_pos_tar_set((f32 *)&cam_w[0], ad_cam_pos20, ad_cam_tar20, ad_demo_cam_time20, Sys->unk_000[3]);
            cam_w[0].rol = ad_cam_rol20[Sys->unk_000[3]];
            Sys->unk_000[3] += 1;
        } else {
            cam_move_pos_tar2((f32 *)&cam_w[0], ad_cam_pos20, ad_cam_tar20, ad_demo_cam_time20, Sys->unk_000[3]);
            idx = Sys->unk_000[3];
            cam_w[0].rol = ad_cam_rol20[idx - 1] + ((f32)(ck_sec - ad_demo_cam_time20[idx - 1]) * ((ad_cam_rol20[idx] - ad_cam_rol20[idx - 1]) / (f32)(ad_demo_cam_time20[idx] - ad_demo_cam_time20[idx - 1])));
        }
        tmp = (u16)fptosi(0.5f + ((65536.0f * cam_w[0].rol) / 360.0f)) & 0xFFFF;
        cam_w[0].u38 = (u16)tmp & 0xFFFF;
        cam_w[0].eye.x *= 10.0f;
        cam_w[0].eye.y *= 10.0f;
        cam_w[0].eye.z *= 10.0f;
        cam_w[0].tgt.x *= 10.0f;
        cam_w[0].tgt.y *= 10.0f;
        cam_w[0].tgt.z *= 10.0f;

        if ((u32)ck_sec >= ad_demo_cam_time21[Sys->unk_000[4]]) {
            cam_move_pos_tar_set((f32 *)&cam_w[1], ad_cam_pos21, ad_cam_tar21, ad_demo_cam_time21, Sys->unk_000[4]);
            cam_w[1].rol = ad_cam_rol21[Sys->unk_000[4]];
            Sys->unk_000[4] += 1;
        } else {
            cam_move_pos_tar2((f32 *)&cam_w[1], ad_cam_pos21, ad_cam_tar21, ad_demo_cam_time21, Sys->unk_000[4]);
            idx = Sys->unk_000[4];
            cam_w[1].rol = ad_cam_rol21[idx - 1] + ((f32)(ck_sec - ad_demo_cam_time21[idx - 1]) * ((ad_cam_rol21[idx] - ad_cam_rol21[idx - 1]) / (f32)(ad_demo_cam_time21[idx] - ad_demo_cam_time21[idx - 1])));
        }
        cam_w[1].u38 = (s16)fptosi(0.5f + ((65536.0f * cam_w[1].rol) / 360.0f));
        break;

    case 6:
        cam_w[0].eye = ad_cam_pos30[0];
        cam_w[0].tgt = ad_cam_tar30[0];
        cam_w[0].eye.x *= 10.0f;
        cam_w[0].eye.y *= 10.0f;
        cam_w[0].eye.z *= 10.0f;
        cam_w[0].tgt.x *= 10.0f;
        cam_w[0].tgt.y *= 10.0f;
        cam_w[0].tgt.z *= 10.0f;
        cam_w[0].fov = 2.0f * ((180.0f * flArcTan(0.75f * flTan(0.479965538f))) / 3.1415927f);
        cam_w[0].u34 = 0;

        cw2 = &cam_w[1];
        cw2->eye = ad_cam_pos31[0];
        cw2->tgt = ad_cam_tar31[0];
        cw2->rol = ad_cam_rol31[0];
        cw2->fov = 2.0f * ((180.0f * flArcTan(0.75f * flTan(0.479965538f))) / 3.1415927f);
        cw2->u34 = 0;

        cw1 = &cam_w[2];
        cw1->eye = ad_cam_pos32[0];
        cw1->tgt = ad_cam_tar32[0];
        cw1->fov = 2.0f * ((180.0f * flArcTan(0.75f * flTan(0.479965538f))) / 3.1415927f);
        cw1->u34 = 0;

        Sys->unk_000[3] = 0;
        Sys->unk_000[4] = 0;
        Sys->unk_000[5] = 0;
        break;

    case 7:
        if ((u32)ck_sec >= ad_demo_cam_time30[Sys->unk_000[3]]) {
            do {
                cam_move_pos_tar_set(&cam_w[0].eye.x, ad_cam_pos30, ad_cam_tar30, ad_demo_cam_time30, Sys->unk_000[3]);
                Sys->unk_000[3] += 1;
            } while ((u32)ck_sec >= ad_demo_cam_time30[Sys->unk_000[3]]);
        } else {
            cam_move_pos_tar2((f32 *)&cam_w[0], ad_cam_pos30, ad_cam_tar30, ad_demo_cam_time30, Sys->unk_000[3]);
        }
        cam_w[0].eye.x *= 10.0f;
        cam_w[0].eye.y *= 10.0f;
        cam_w[0].eye.z *= 10.0f;
        cam_w[0].tgt.x *= 10.0f;
        cam_w[0].tgt.y *= 10.0f;
        cam_w[0].tgt.z *= 10.0f;

        if ((u32)ck_sec >= ad_demo_cam_time31[Sys->unk_000[4]]) {
            do {
                cam_move_pos_tar_set(&cam_w[1].eye.x, ad_cam_pos31, ad_cam_tar31, ad_demo_cam_time31, Sys->unk_000[4]);
                cam_w[1].rol = ad_cam_rol31[Sys->unk_000[4]];
                Sys->unk_000[4] += 1;
            } while ((u32)ck_sec >= ad_demo_cam_time31[Sys->unk_000[4]]);
        } else {
            cam_move_pos_tar2((f32 *)&cam_w[1], ad_cam_pos31, ad_cam_tar31, ad_demo_cam_time31, Sys->unk_000[4]);
            idx = Sys->unk_000[4];
            cam_w[1].rol = ad_cam_rol31[idx - 1] + ((f32)(ck_sec - ad_demo_cam_time31[idx - 1]) * ((ad_cam_rol31[idx] - ad_cam_rol31[idx - 1]) / (f32)(ad_demo_cam_time31[idx] - ad_demo_cam_time31[idx - 1])));
        }
        cam_w[1].u38 = (s16)fptosi(0.5f + ((65536.0f * cam_w[1].rol) / 360.0f));

        if ((u32)ck_sec >= ad_demo_cam_time32[Sys->unk_000[5]]) {
            do {
                cam_move_pos_tar_set(&cam_w[2].eye.x, ad_cam_pos32, ad_cam_tar32, ad_demo_cam_time32, Sys->unk_000[5]);
                Sys->unk_000[5] += 1;
            } while ((u32)ck_sec >= ad_demo_cam_time32[Sys->unk_000[5]]);
        } else {
            cam_move_pos_tar2((f32 *)&cam_w[2], ad_cam_pos32, ad_cam_tar32, ad_demo_cam_time32, Sys->unk_000[5]);
        }
        break;

    case 8:
        cam_w[0].eye = ad_cam_pos40[0];
        cam_w[0].tgt = ad_cam_tar40[0];
        cam_w[0].rol = ad_cam_rol20[0];
        cam_w[0].fov = 2.0f * ((180.0f * flArcTan(0.75f * flTan(0.479965538f))) / 3.1415927f);
        cam_w[0].u34 = 0;

        cw1 = &cam_w[1];
        cw1->eye = ad_cam_pos40[0];
        cw1->tgt = ad_cam_tar40[0];
        cw1->rol = ad_cam_rol20[0];
        cw1->fov = 2.0f * ((180.0f * flArcTan(0.75f * flTan(0.479965538f))) / 3.1415927f);
        cw1->u34 = 0;

        Sys->unk_000[3] = 0;
        Sys->unk_000[4] = 0;
        break;

    case 9:
        if ((u32)ck_sec >= ad_demo_cam_time40[Sys->unk_000[3]]) {
            cam_move_pos_tar_set((f32 *)&cam_w[0], ad_cam_pos40, ad_cam_tar40, ad_demo_cam_time40, Sys->unk_000[3]);
            cam_w[0].rol = ad_cam_rol40[Sys->unk_000[3]];
            Sys->unk_000[3] += 1;
        } else {
            cam_move_pos_tar2((f32 *)&cam_w[0], ad_cam_pos40, ad_cam_tar40, ad_demo_cam_time40, Sys->unk_000[3]);
            idx = Sys->unk_000[3];
            cam_w[0].rol = ad_cam_rol40[idx - 1] + ((f32)(ck_sec - ad_demo_cam_time40[idx - 1]) * ((ad_cam_rol40[idx] - ad_cam_rol40[idx - 1]) / (f32)(ad_demo_cam_time40[idx] - ad_demo_cam_time40[idx - 1])));
        }
        cam_w[0].u38 = (s16)fptosi(0.5f + ((65536.0f * cam_w[0].rol) / 360.0f));
        cam_w[0].eye.x *= 10.0f;
        cam_w[0].eye.y *= 10.0f;
        cam_w[0].eye.z *= 10.0f;
        cam_w[0].tgt.x *= 10.0f;
        cam_w[0].tgt.y *= 10.0f;
        cam_w[0].tgt.z *= 10.0f;
        cam_w[1].eye.x = cam_w[0].eye.x;
        cam_w[1].eye.y = cam_w[0].eye.y;
        cam_w[1].eye.z = cam_w[0].eye.z;
        cam_w[1].tgt.x = cam_w[0].tgt.x;
        cam_w[1].tgt.y = cam_w[0].tgt.y;
        cam_w[1].tgt.z = cam_w[0].tgt.z;
        cam_w[1].u38 = (u16)cam_w[0].u38;
        break;

    case 10:
        cam_w[0].eye = ad_cam_pos50[0];
        cam_w[0].tgt = ad_cam_tar50[0];
        cam_w[0].fov = 2.0f * ((180.0f * flArcTan(0.75f * flTan(0.479965538f))) / 3.1415927f);
        cam_w[0].u34 = 0;

        cam_w[1].eye.x = 0.0f;
        cam_w[1].eye.y = 0.0f;
        cam_w[1].eye.z = 1.0f;
        cam_w[1].tgt.x = 0.0f;
        cam_w[1].tgt.y = 0.0f;
        cam_w[1].tgt.z = 0.0f;
        cam_w[1].unk18[1] = ad_cam_shake_pos50[0].y;
        cam_w[1].fov = 2.0f * ((180.0f * flArcTan(0.75f * flTan(0.785398185f))) / 3.1415927f);
        cam_w[1].u34 = 0;

        Sys->unk_000[3] = 0;
        Sys->unk_000[4] = 0;
        cam_w[0].u3C = 0;
        cam_w[0].eye.x *= 10.0f;
        cam_w[0].eye.y *= 10.0f;
        cam_w[0].eye.z *= 10.0f;
        cam_w[0].tgt.x *= 10.0f;
        cam_w[0].tgt.y *= 10.0f;
        cam_w[0].tgt.z *= 10.0f;
        break;

    case 11:
        cam_w[0].unk18[0] += 0.6f;
        if (cam_w[0].unk18[0] >= 360.0f) {
            cam_w[0].unk18[0] -= 360.0f;
        }
        cam_w[0].eye.y = 860.0f + (250.0f * flCos((3.1415927f * cam_w[0].unk18[0]) / 180.0f));
        cam_w[0].eye.y *= 10.0f;

        {
            s16 tmp_u3C = cam_w[0].u3C + 1;
            cam_w[0].u3C = tmp_u3C;
            if (tmp_u3C >= ad_demo_cam_time50[Sys->unk_000[3]]) {
                Sys->unk_000[3] += 1;
                if (ad_demo_cam_time50[Sys->unk_000[3]] == 0x270F) {
                    cam_w[0].u3C = 1;
                    Sys->unk_000[3] = 1;
                }
            }
        }
        tmp = ad_demo_cam_shake_time50[Sys->unk_000[4]];
        if (tmp != 0x270F) {
            if (cam_w[0].u3C >= tmp) {
                Sys->unk_000[4] += 1;
            }
            idx = Sys->unk_000[4];
            cam_w[1].unk18[1] = ad_cam_shake_pos50[idx - 1].y + ((f32)(cam_w[0].u3C - ad_demo_cam_shake_time50[idx - 1]) * ((ad_cam_shake_pos50[idx].y - ad_cam_shake_pos50[idx - 1].y) / (f32)(ad_demo_cam_shake_time50[idx] - ad_demo_cam_shake_time50[idx - 1])));
            cam_w[1].eye.y += cam_w[1].unk18[1];
            cam_w[1].tgt.y += cam_w[1].unk18[1];
        }
        break;
    }
}

void cam_move_pos_tar_set(f32 *arg0, VEC3F *arg1, VEC3F *arg2, u32 *arg3, s8 arg4) {
    arg0[0] = arg1[arg4].x;
    arg0[1] = arg1[arg4].y;
    arg0[2] = arg1[arg4].z;
    arg0[3] = arg2[arg4].x;
    arg0[4] = arg2[arg4].y;
    arg0[5] = arg2[arg4].z;
}

void cam_move_pos_tar2(f32 *arg0, VEC3F *arg1, VEC3F *arg2, u32 *arg3, s8 arg4) {
    arg0[0] = arg1[arg4 - 1].x + (((f32)(ck_sec - arg3[arg4 - 1]) * (arg1[arg4].x - arg1[arg4 - 1].x)) / (f32)(arg3[arg4] - arg3[arg4 - 1]));
    arg0[1] = arg1[arg4 - 1].y + (((f32)(ck_sec - arg3[arg4 - 1]) * (arg1[arg4].y - arg1[arg4 - 1].y)) / (f32)(arg3[arg4] - arg3[arg4 - 1]));
    arg0[2] = arg1[arg4 - 1].z + (((f32)(ck_sec - arg3[arg4 - 1]) * (arg1[arg4].z - arg1[arg4 - 1].z)) / (f32)(arg3[arg4] - arg3[arg4 - 1]));
    arg0[3] = arg2[arg4 - 1].x + (((f32)(ck_sec - arg3[arg4 - 1]) * (arg2[arg4].x - arg2[arg4 - 1].x)) / (f32)(arg3[arg4] - arg3[arg4 - 1]));
    arg0[4] = arg2[arg4 - 1].y + (((f32)(ck_sec - arg3[arg4 - 1]) * (arg2[arg4].y - arg2[arg4 - 1].y)) / (f32)(arg3[arg4] - arg3[arg4 - 1]));
    arg0[5] = arg2[arg4 - 1].z + (((f32)(ck_sec - arg3[arg4 - 1]) * (arg2[arg4].z - arg2[arg4 - 1].z)) / (f32)(arg3[arg4] - arg3[arg4 - 1]));
}
