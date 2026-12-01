#include "common.h"
#include "plw.h"
#include "m2c.h"

extern s8 reload_flag;
extern void (*here_demo_jmp__38[])();

void HereDemoMain(void);
void HereDemoMain(void) {
    reload_flag = 0;
    here_demo_jmp__38[Sys->unk_033[0]]();
}

void here_display_control_set(void);
void here_demo00(void);
void here_demo00(void) {
    Sys->unk_033[0] += 1;
    Sys->unk_03B[0xE9] = 1;
    M2C_FIELD(Sys, s16 *, 0x48) = 0x3C;
    sdAllSoundOffN();
    LoadReqKill();
    CpSnd_stream_play(0x1A);
    here_display_control_set();
}

void here_demo01(void);
void here_demo01(void) {
    s16 temp_v1;

    temp_v1 = M2C_FIELD(Sys, s16 *, 0x48) - 1;
    M2C_FIELD(Sys, s16 *, 0x48) = temp_v1;
    if ((s16) temp_v1 == 0) {
        Sys->unk_033[0] += 1;
        M2C_FIELD(Sys, s16 *, 0x48) = 0x3E;
        bg_set(0);
        Work_chain_init(0);
        Work_chain_init(1);
        Work_chain_init(2);
        Work_chain_init(3);
        Work_chain_init(4);
        Work_chain_init(5);
        Work_chain_init(6);
        Work_chain_init(7);
        Hitck_init();
        Player_work_init(0);
        Player_work_init(1);
        WorkStackClear();
    }
}

void here_demo02(void);
void here_demo02(void) {
    s16 temp_v1;

    temp_v1 = M2C_FIELD(Sys, s16 *, 0x48) - 1;
    M2C_FIELD(Sys, s16 *, 0x48) = temp_v1;
    if ((s16) temp_v1 == 0) {
        Sys->unk_033[0] += 1;
        M2C_FIELD(Sys, s16 *, 0x48) = 0xA;
    }
}

void here_demo03(void);
void here_demo03(void) {
    s16 temp_v1;

    temp_v1 = M2C_FIELD(Sys, s16 *, 0x48) - 1;
    M2C_FIELD(Sys, s16 *, 0x48) = temp_v1;
    if ((s16) temp_v1 == 0) {
        Sys->unk_033[0] = 4;
        M2C_FIELD(Sys, s16 *, 0x48) = 0xB4;
    }
}

void here_demo05(void);
void here_demo05(void) {
    s16 temp_v1;

    temp_v1 = M2C_FIELD(Sys, s16 *, 0x48) - 1;
    M2C_FIELD(Sys, s16 *, 0x48) = temp_v1;
    if ((s16) temp_v1 == 0) {
        Sys->unk_000[2] = 0;
        Sys->unk_000[3] = 0;
        Sys->unk_000[4] = 0;
        Sys->unk_000[5] = 0;
        Sys->unk_000[6] = 0;
        Sys->unk_000[7] = 0;
        Sys->unk_033[0] = 0;
        Sys->unk_032 = 0;
        Sys->unk_03B[0xE9] = 0;
        Sys->unk_000[0x2E] = 1;
        screen_init();
    }
}

extern s8 reload_flag;
extern char draw_here[];
extern void (*here_demo_jmp__71[])();
s32 CpuHereMain(void);
s32 CpuHereMain(void) {
    reload_flag = 0;
    here_demo_jmp__71[Sys->unk_033[0]]();
    Work_move(8);
    return GameTransSet((s32 *) draw_here);
}

void cpu_here00(void);
void cpu_here00(void) {
    Sys->unk_033[0] += 1;
    Sys->unk_03B[0xE9] = 1;
    M2C_FIELD(Sys, s16 *, 0x48) = 0x3C;
    sdAllSoundOffN();
    CpSnd_stream_play(0x1B);
    here_display_control_set();
}

void cpu_here05(void);
void cpu_here05(void) {
    s16 temp_v1;

    temp_v1 = M2C_FIELD(Sys, s16 *, 0x48) - 1;
    M2C_FIELD(Sys, s16 *, 0x48) = temp_v1;
    if ((s16) temp_v1 == 0) {
        Sys->unk_000[4] = 4;
        Sys->unk_033[0] = 0;
        Sys->unk_032 = 0;
        Sys->unk_03B[0xE9] = 0;
        Sys->unk_000[0x2E] = 1;
        Work_init_all(4);
        screen_init();
    }
}

extern void (*here_work_move_jp__86[])();
static void here_work_move(void *item);
static void here_work_move(void *item) {
    here_work_move_jp__86[*(signed char *)((char *)item + 0x23)]();
}

INCLUDE_ASM("asm/nonmatchings/here", here_work_0000);

INCLUDE_ASM("asm/nonmatchings/here", here_work_0001);

INCLUDE_ASM("asm/nonmatchings/here", here_col_chg);

void here_work_0002(PLW *arg0);
void here_work_0002(PLW *arg0) {
    PLW *temp_a3;

    temp_a3 = arg0->owner;
    switch (arg0->unk_004) {
    case 0:
        arg0->unk_004 += 1;
        arg0->unk_002 = 1;
        arg0->disp_flags |= 0x20;
        arg0->alpha = 0.0f;
        arg0->timer = 2;
        arg0->unk_070 = 1.0f / (f32) arg0->timer;
        break;
    case 1:
        arg0->timer -= 1;
        if (arg0->timer <= 0) {
            arg0->unk_004 += 1;
            arg0->alpha = 1.0f;
        } else {
            f32 tmp = arg0->alpha;
            arg0->alpha = tmp + arg0->unk_070;
        }
        arg0->unk_038 = temp_a3->unk_038;
        break;
    case 2:
        arg0->unk_038 = temp_a3->unk_038;
        arg0->unk_002 = temp_a3->unk_002;
        break;
    }
}

PLW *Pull_work(s32, s32, s32);
M2C_UNK here_come_set(PLW *);
void here_display_control_set(void) {
    PLW *temp_v0;

    if ((temp_v0 = Pull_work(0, 8, 1)) != 0) {
        temp_v0->move = (void (*)(PLW *)) here_work_move;
        temp_v0->unk_023 = 0;
        temp_v0->unk_002 = 0;
        temp_v0->disp_flags = 0x40421;
        temp_v0->unk_038 = -2.0f;
        temp_v0->alpha = 0.0f;
        temp_v0->scale_x = 0.0f;
        temp_v0->scale_y = 0.0f;
        temp_v0->scale_z = 0.0f;
        here_come_set(temp_v0);
    }
}

INCLUDE_ASM("asm/nonmatchings/here", here_come_set);

void here_work_move();
extern u8 model_work[];
typedef struct {
    f32 r, g, b, a;
} Color4f_here;
extern Color4f_here here_rgb_tbl;

void here_flash_set(PLW *arg0);
void here_flash_set(PLW *arg0) {
    PLW *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 8, 1));
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *)) here_work_move;
        temp_v0->unk_002 = 0;
        temp_v0->unk_020 = 0;
        temp_v0->unk_023 = 2;
        temp_v0->unk_022 = 0;
        temp_v0->disp_flags = 0x401;
        temp_v0->vel_x = 7;
        temp_v0->unk_088 = (s16) M2C_FIELD(temp_v0, s32 *, 0x90);
        temp_v0->unk_02C = model_work + 0x80;
        temp_v0->unk_030 = 0.0f;
        temp_v0->unk_034 = 0.0f;
        temp_v0->unk_038 = 0.0f;
        *(Color4f_here *)&temp_v0->alpha = here_rgb_tbl;
        temp_v0->owner = arg0;
    }
}
