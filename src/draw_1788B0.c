#include "common.h"
#include "plw.h"
#include "m2c.h"

void draw_ambience_set(float);
static void draw_stage();
static void draw_cockpit_front();
static void draw_cockpit_back();
extern void draw_playe_name(void);
extern void SerifuDraw(void);
extern void draw_work_stack(void);
extern s32 flMeltTransUpdate(void *);
extern u8 pl_mt[];
void draw_game(void);
void draw_game(void) {
    draw_ambience_set(1.0f);
    draw_stage();
    draw_cockpit_back();
    draw_bilinear_set(0);
    draw_playe_name();
    SerifuDraw();
    draw_work_stack();
    draw_bilinear_set(1);
    draw_cockpit_front();
    flMeltTransUpdate(pl_mt);
    flMeltTransUpdate(pl_mt + 0x14);
}

static s32 draw_initialize(void) {
    draw_ambience_set(1.0f);
    draw_bilinear_set(1);
    return cpSetTrnslMode(4, 5);
}

M2C_UNK camera_set_on_cockpit_grid();
static M2C_UNK draw_initialize();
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
static M2C_UNK draw_initialize();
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

M2C_UNK draw_reverse_screen();
static void draw_stage(void) {
    s32 var_s0;

    if (M2C_FIELD(Sys, s16 *, 0x11C) == 0) {
        var_s0 = 0;
        if (Sys->unk_03B[0xE0] == 0) {
            if ((u8) player_work->unk_1A4 != 0) {
                if (player_work->unk_518[0x25] == 0) {
                    var_s0 = 1;
                    goto block_5;
                }
            } else {
block_5:
                if ((u8) player_work[1].unk_1A4 != 0) {
                    if (player_work[1].unk_518[0x25] == 0) {
                        var_s0 = 1;
                        goto block_8;
                    }
                } else {
                    goto block_9;
                }
            }
        } else {
block_8:
block_9:
            camera_set_on_stage_grid(0);
            draw_work_model(7);
            if (var_s0 != 0) {
                flClear(0, 0);
                if (Sys->unk_032 == 0) {
                    draw_reverse_screen();
                }
            }
        }
    }
}

M2C_UNK camera_set_on_gauge_grid();
static void draw_cockpit_front(void) {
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
static void draw_cockpit_back(void) {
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

extern s32 ScreenWork[];
M2C_UNK draw_fade_screen(s32);
void draw_screen();
void draw_screen(void) {
    draw_initialize();
    camera_set_on_cockpit_grid();
    draw_fade_screen(ScreenWork[0x2]);
}

void draw_wipe();
void draw_wipe(void) {
    draw_initialize();
    flClear(0, 0);
    camera_set_on_cockpit_grid();
    draw_work_model(9);
}
