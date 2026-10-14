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

INCLUDE_ASM("asm/nonmatchings/draw_1788B0", draw_dm23);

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

INCLUDE_ASM("asm/nonmatchings/draw_1788B0", draw_AdDemo);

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

INCLUDE_ASM("asm/nonmatchings/draw_1788B0", draw_AdDemo3);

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

INCLUDE_ASM("asm/nonmatchings/draw_1788B0", draw_cockpit_front);

INCLUDE_ASM("asm/nonmatchings/draw_1788B0", draw_cockpit_back);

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
