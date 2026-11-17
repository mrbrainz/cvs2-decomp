void demo_insert_disp(void);
#include "common.h"
#include "plw.h"
#include "m2c.h"
void ngp_check();
void demo_pal();
void demo_flush();
void demo_acc();
static void demo_spr_work_move();
s32 AdDemoMain();
void demo_demo();
void demo_credit_disp();
s32 auto_load();
void demo_auto();
void battle_type_disp();

s32 CS_SoftResetCheck(M2C_UNK);
extern u16 Psw[];
extern void (*main_demo_jmp__38[])();
void MainDemo();
void MainDemo(void) {
    s8 temp_a1;

    main_demo_jmp__38[Sys->unk_000[1]]();
    Rnd();
    if ((CS_SoftResetCheck(0) == 0) && (Sys->unk_030 == 0x40)) {
        if (!(Psw[2] & 0x8000)) {
            if (Psw[12] & 0x8000) {
                goto block_5;
            }
        } else {
block_5:
            temp_a1 = Sys->unk_000[1];
            if ((temp_a1 != 6) && (temp_a1 != 7) && (temp_a1 != 8) && (temp_a1 != 9) && (temp_a1 != 0xA) && (temp_a1 != 5) && (temp_a1 != 0xB)) {
                Sys->unk_000[1] = 5;
                Sys->unk_000[2] = 0;
            }
        }
    }
}

extern SYS SystemWork;
extern s32 CS_ResetStop;
extern s8 dm_insert_flag;
extern s8 dm_insert_timer;
void demo_init();
void demo_init(void) {
    s8 temp_v0;

    Sys->unk_000[1] += 1;
    Sys->unk_000[2] = 0;
    Sys->unk_000[3] = 0;
    Sys->unk_000[4] = 0;
    Sys->unk_000[5] = 0;
    Sys->unk_000[6] = 0;
    Sys->unk_000[7] = 0;
    Sys->unk_030 = 0x40;
    Sys->unk_03B[0xE9] = 0;
    Sys->unk_000[0x2E] = 0;
    Sys->unk_03B[0xB] = 0;
    if (Sys->unk_03B[0x1A] == 0) {
        Sys->unk_03B[0x1A] = 1;
        load_sub(0xA);
        load_sub(0x11);
    }
    temp_v0 = Sys->unk_000[0x27];
    if (temp_v0 != 0) {
        Sys->unk_000[1] = temp_v0;
        Sys->unk_000[0x27] = 0;
    }
    memset((s32) &SystemWork.unk_03B[0xC5], 0, 0x100);
    Work_init_all();
    CS_ResetStop = 0;
    CS_ConfigSet();
    dm_insert_flag = 1;
    dm_insert_timer = 0x14;
    camera_init(0);
    bg_set(0);
    light_set(0);
    fog_init(0);
    Palette_Init();
    Texture_Init();
    screen_init();
    LoadReqKill();
}

void demo_demo(void) {
    AdDemoMain();
}

extern void (*demo_play_jmp__77[2])();
void demo_play();
void demo_play(void) {
    demo_play_jmp__77[Sys->unk_000[2]]();
}

INCLUDE_ASM("asm/nonmatchings/demo", demo_play00);

extern u8 draw_dm00[];
M2C_UNK sdAllSeOffN();
void demo_play01();
void demo_play01(void) {
    s16 temp_v1;

    demo_insert_disp();
    demo_credit_disp();
    PlDemoMove();
    SysTransSet((s32 *) draw_dm00);
    GameTransSet((s32 *) battle_type_disp);
    temp_v1 = M2C_FIELD(Sys, s16 *, 8) - 1;
    M2C_FIELD(Sys, s16 *, 8) = temp_v1;
    if ((s16) temp_v1 == 0) {
        Sys->unk_000[7] = 0;
        Sys->unk_000[6] = 0;
        Sys->unk_000[5] = 0;
        Sys->unk_000[4] = 0;
        Sys->unk_000[3] = 0;
        Sys->unk_000[2] = 0;
        Sys->unk_000[1] = 0;
        sdStreamStopN();
        sdAllSeOffN();
    }
}

M2C_UNK Ranking_demo();
void demo_insert_disp(void);
void demo_rank();
void demo_rank(void) {
    demo_insert_disp();
    demo_credit_disp();
    Ranking_demo();
}

void demo_auto(void) {
    auto_load();
}

void ngp_check(void) {
    Sys->unk_000[1] = 7;
    Sys->unk_000[2] = 0;
}

void demo_flush(void) {
    Sys->unk_000[1] = 8;
    Sys->unk_000[2] = 0;
}

void demo_acc(void) {
    Sys->unk_000[1] = 9;
    Sys->unk_000[2] = 0;
}

extern void (*demo_adx_jmp__124[2])();
void demo_adx();
void demo_adx(void) {
    demo_adx_jmp__124[Sys->unk_000[2]]();
}

static void demo_spr_work_pull(s16 arg0);
void demo_adx00();
void demo_adx00(void) {
    Sys->unk_000[2] += 1;
    Sys->unk_000[7] = 0;
    Sys->unk_000[6] = 0;
    Sys->unk_000[5] = 0;
    Sys->unk_000[4] = 0;
    Sys->unk_000[3] = 0;
    M2C_FIELD(Sys, s16 *, 8) = 0x12C;
    Palette_Init();
    Texture_Init();
    Work_init_all();
    bg_set(0);
    screen_init();
    screen_fade_set(-0x01000000, 0x1E, 0);
    load(64);
    demo_spr_work_pull(3);
}

extern u8 draw_dm00[];
void demo_adx01();
void demo_adx01(void) {
    s16 temp_v1;

    Work_move(5);
    GameTransSet((s32 *) draw_dm00);
    if (M2C_FIELD(Sys, s16 *, 8) == 0x28) {
        screen_fade_set(-0x01000000, 0x1E, 1);
    }
    temp_v1 = M2C_FIELD(Sys, s16 *, 8) - 1;
    M2C_FIELD(Sys, s16 *, 8) = temp_v1;
    if ((s16) temp_v1 == 0) {
        Sys->unk_000[1] = 0;
        Sys->unk_000[7] = 0;
        Sys->unk_000[6] = 0;
        Sys->unk_000[5] = 0;
        Sys->unk_000[4] = 0;
        Sys->unk_000[3] = 0;
        Sys->unk_000[2] = 0;
        bg_set(0);
    }
}

void demo_pal(void) {
    Sys->unk_000[1] = 6;
    Sys->unk_000[2] = 0;
}

void patch_version_disp(void);
extern void (*demo_wait_jmp__145[])();
void demo_wait();
void demo_wait(void) {
    demo_wait_jmp__145[Sys->unk_000[2]]();
    demo_insert_disp();
    demo_credit_disp();
    patch_version_disp();
}

M2C_UNK TitleLogoDispInit();
M2C_UNK sdAllSeOffN();
M2C_UNK sdOpenVoiceLoadN();
void demo_wait00();
void demo_wait00(void) {
    Sys->unk_000[2] += 1;
    M2C_FIELD(Sys, s16 *, 8) = 0x708;
    Sys->unk_03B[0xB] = 0;
    CS_ResetStop = 0;
    LoadReqKill();
    sdStreamStopN();
    sdAllSeOffN();
    sdOpenVoiceLoadN();
    TitleLogoDispInit();
    screen_fade_set(-1, 0x28, 0);
}

void draw_AdDemo();
M2C_UNK CreditSd(M2C_UNK);
M2C_UNK TitleLogoCamMove();
s32 copyright_disp(void);
void demo_wait01();
void demo_wait01(void) {
    s16 temp_v0;

    temp_v0 = M2C_FIELD(Sys, s16 *, 8) - 1;
    M2C_FIELD(Sys, s16 *, 8) = temp_v0;
    if ((s16) temp_v0 < 0) {
        Sys->unk_000[7] = 0;
        Sys->unk_000[6] = 0;
        Sys->unk_000[5] = 0;
        Sys->unk_000[4] = 0;
        Sys->unk_000[3] = 0;
        Sys->unk_000[2] = 0;
        Sys->unk_000[1] = 0;
        Sys->unk_000[0x26] = 0;
        Sys->unk_03B[0x1D] = 0;
        Sys->unk_03B[0x1F] = 0;
        Work_init_all();
        return;
    }
    if ((Psw[0x2] | Psw[0xc]) & 0x8000) {
        Sys->unk_000[2] += 1;
        M2C_FIELD(Sys, s16 *, 8) = 0xA;
        sdStreamStopN();
        sdAllSeOffN();
        CreditSd(1);
        screen_fade_set(-1, 0xA, 1);
    }
    TitleLogoCamMove();
    Work_move(0);
    Work_move(1);
    GameTransSet((s32 *) draw_AdDemo);
    copyright_disp();
}

void demo_wait02(void);
void demo_wait02(void) {
    s16 temp_v0;

    temp_v0 = M2C_FIELD(Sys, s16 *, 8) - 1;
    M2C_FIELD(Sys, s16 *, 8) = temp_v0;
    if ((s16) temp_v0 < 0) {
        Sys->unk_030 = -0x80;
        Sys->unk_000[0] = 3;
        Sys->unk_000[1] = Sys->unk_000[2] = Sys->unk_000[3] = Sys->unk_000[4] = Sys->unk_000[5] = Sys->unk_000[6] = Sys->unk_000[7] = M2C_FIELD(Sys, s16 *, 8) = M2C_FIELD(Sys, s16 *, 0xA) = M2C_FIELD(Sys, s16 *, 0xC) = M2C_FIELD(Sys, s16 *, 0xE) = 0;
    }
    Work_move(0);
    Work_move(1);
    GameTransSet((s32 *) draw_AdDemo);
    copyright_disp();
}

static void demo_spr_work_pull(s16 arg0) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 5, 1));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(), 0x10) = demo_spr_work_move;
        M2C_FIELD(temp_v0, s8 *, 2) = 1;
        M2C_FIELD(temp_v0, s32 *, 0x28) = 0x8000;
        M2C_FIELD(temp_v0, s16 *, 0x88) = arg0;
        M2C_FIELD(temp_v0, s32 *, 0x34) = 0;
        M2C_FIELD(temp_v0, s32 *, 0x30) = 0;
        M2C_FIELD(temp_v0, s32 *, 0x38) = 0x41100000;
    }
}

static void demo_spr_work_move(void) {

}

s32 GTrPrint(s32, s32, s32, const char *, ...);
extern char anon_183_003D27F0[];
extern char anon_184_003D2810[];
extern char anon_185_003D2840[];
extern char anon_186_003D2850[];
s32 copyright_disp(void) {
    if (Sys->unk_000[0x2F] == 1) {
        GTrPrint(8, 0x180, 9, anon_183_003D27F0);
        GTrPrint(8, 0x190, 9, anon_184_003D2810);
        return GTrPrint(8, 0x1A0, 9, anon_185_003D2840);
    }
    GTrPrint(0x18, 0x190, 9, anon_186_003D2850);
    return GTrPrint(0x18, 0x1A0, 9, anon_185_003D2840);
}

void battle_type_disp(void) {

}

M2C_UNK Player_work_init_sys(s32);
void GameEntrance(s8 arg0);
void GameEntrance(s8 arg0) {
    s32 var_s0;
    s64 temp_a0;
    s8 var_a0;

    if (Sys->unk_033[3] != 0) {
        var_a0 = 3;
    } else {
        var_a0 = arg0;
    }
    Sys->unk_000[0x2C] = var_a0;
    var_s0 = 0;
    Sys->unk_03B[0xC9] = var_a0;
    Sys->unk_030 = 0x60;
    do {
        Player_work_init_sys(var_s0);
        var_s0 += 1;
    } while (var_s0 < 2);
    if (Sys->unk_000[0x2C] & 1) {
        player_work->unk_4B3[0x19] = 1;
    }
    if (Sys->unk_000[0x2C] & 2) {
        player_work[1].unk_4B3[0x19] = 1;
    }
    player_work->unk_4B3[0x25] = 1;
    player_work[1].unk_4B3[0x25] = 2;
    Sys->unk_000[0] = 2;
    Sys->unk_000[1] = Sys->unk_000[2] = Sys->unk_000[3] = Sys->unk_000[4] =
        Sys->unk_000[5] = Sys->unk_000[6] = Sys->unk_000[7] =
        M2C_FIELD(Sys, s16 *, 8) = M2C_FIELD(Sys, s16 *, 0xA) =
        M2C_FIELD(Sys, s16 *, 0xC) = M2C_FIELD(Sys, s16 *, 0xE) = 0;
}

extern char anon_229_003D2880[];
void patch_version_disp(void) {
    if (Sys->unk_030 == 0x40) {
        u8 v = Sys->unk_03B[0x21];
        if (v != 0) {
            GTrPrint(0x1EA, 0x3C, 9, anon_229_003D2880, (u8) v, (u8) Sys->unk_03B[0x22]);
        }
    } else {
        u8 v = M2C_FIELD(Sys, u8 *, 0x1E4);
        if (v != 0) {
            GTrPrint(0x1EA, 0x6E, 9, anon_229_003D2880, (u8) v, (u8) M2C_FIELD(Sys, u8 *, 0x1E5));
        }
    }
}

void demo_credit_disp(void) {

}

extern char anon_245_003D2890[];
void demo_insert_disp(void) {
    dm_insert_timer -= 1;
    if (dm_insert_timer == 0) {
        dm_insert_flag = 1 - dm_insert_flag;
        if (dm_insert_flag == 0) {
            dm_insert_timer = 0xF;
        } else {
            dm_insert_timer = 0x14;
        }
    }
    if (dm_insert_flag == 1) {
        GTrPrint(0xC2, 0x160, 9, anon_245_003D2890);
    }
}

INCLUDE_ASM("asm/nonmatchings/demo", play_demo_work_set);
