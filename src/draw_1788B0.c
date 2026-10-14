#include "common.h"
#include "plw.h"
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/draw_1788B0", draw_game);

INCLUDE_ASM("asm/nonmatchings/draw_1788B0", draw_initialize);

M2C_UNK camera_set_on_cockpit_grid();
M2C_UNK draw_initialize();
M2C_UNK draw_work_model(M2C_UNK);
M2C_UNK flClear(M2C_UNK, M2C_UNK);
void draw_here();
void draw_here(void) {
    draw_initialize();
    flClear(0, 0);
    camera_set_on_cockpit_grid();
    draw_work_model(8);
}

M2C_UNK camera_set_on_cockpit2_grid();
M2C_UNK draw_initialize();
M2C_UNK draw_work_model(M2C_UNK);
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

M2C_UNK draw_work_model2(M2C_UNK);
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

INCLUDE_ASM("asm/nonmatchings/draw_1788B0", draw_stage);

M2C_UNK camera_set_on_gauge_grid();
void draw_cockpit_front();
void draw_cockpit_front(void) {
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
void draw_cockpit_back();
void draw_cockpit_back(void) {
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

INCLUDE_ASM("asm/nonmatchings/draw_1788B0", draw_work_model);

INCLUDE_ASM("asm/nonmatchings/draw_1788B0", draw_work_model2);

INCLUDE_ASM("asm/nonmatchings/draw_1788B0", draw_work_stack);

INCLUDE_ASM("asm/nonmatchings/draw_1788B0", draw_playe_name);

INCLUDE_ASM("asm/nonmatchings/draw_1788B0", draw_screen);

void draw_wipe();
void draw_wipe(void) {
    draw_initialize();
    flClear(0, 0);
    camera_set_on_cockpit_grid();
    draw_work_model(9);
}
