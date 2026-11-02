#include "common.h"
#include "plw.h"
extern void (*net_menu_jmp__200[])();
void net_menu_mv();
#include "m2c.h"

void draw_net_mode();
extern u8 net_draw_skip;
extern u8 net_move_skip;
extern void (*network_mode_jmp__52[])();
void NetworkModeMain();
void NetworkModeMain(void) {
    net_draw_skip = 0;
    net_move_skip = 0;
    network_mode_jmp__52[Sys->unk_000[3]]();
    if (net_move_skip == 0) {
        Work_move(5);
        Work_move(3);
    }
    if (net_draw_skip == 0) {
        GameTransSet((s32 *) draw_net_mode);
    }
}

void menu_model_set(void);
M2C_UNK net_char_load(M2C_UNK);
extern s8 tmp_buff[8];
void network_mode00();
void network_mode00(void) {
    Sys->unk_000[3] += 1;
    Sys->unk_000[4] = 0;
    Sys->unk_000[5] = 0;
    M2C_FIELD(Sys, s16 *, 8) = 0;
    M2C_FIELD(Sys, s16 *, 0xA) = 0;
    Sys->unk_000[7] = 0;
    tmp_buff[0] = 0;
    tmp_buff[1] = 0;
    tmp_buff[2] = 0;
    tmp_buff[3] = 0;
    Work_init_all();
    net_char_load(5);
    menu_model_set();
    sel_item00_set();
}

INCLUDE_ASM("asm/nonmatchings/net_15BA10", network_mode01);

INCLUDE_ASM("asm/nonmatchings/net_15BA10", network_mode02);

M2C_UNK demo_exit_sub();
void network_mode03();
void network_mode03(void) {
    if (screen_fade_ck() == 0) {
        demo_exit_sub();
    }
}

INCLUDE_ASM("asm/nonmatchings/net_15BA10", network_mode04);

INCLUDE_ASM("asm/nonmatchings/net_15BA10", modem_setting);

INCLUDE_ASM("asm/nonmatchings/net_15BA10", menu_sw_get);

void net_menu_mv(void *arg0) {
    net_menu_jmp__200[M2C_FIELD(arg0, s8 *, 0x23)]();
}

INCLUDE_ASM("asm/nonmatchings/net_15BA10", net_menu_mv00);

void mdl_blink_init();
void mdl_blink_init(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0x1E) = 0x1E;
    M2C_FIELD(arg0, s32 *, 0x6C) = 0;
    M2C_FIELD(arg0, s32 *, 0x68) = 0;
    M2C_FIELD(arg0, s32 *, 0x64) = 0;
    M2C_FIELD(arg0, s32 *, 0x50) = 0x3F800000;
    M2C_FIELD(arg0, s32 *, 0x4C) = 0x3F800000;
    M2C_FIELD(arg0, s32 *, 0x48) = 0x3F800000;
    M2C_FIELD(arg0, f32 *, 0x54) = (f32) (0.15f / (f32) M2C_FIELD(arg0, s16 *, 0x1E));
    M2C_FIELD(arg0, f32 *, 0x5C) = (f32) (1.0f / (f32) M2C_FIELD(arg0, s16 *, 0x1E));
}

INCLUDE_ASM("asm/nonmatchings/net_15BA10", mdl_blink_sub);

INCLUDE_ASM("asm/nonmatchings/net_15BA10", net_menu_mv01);

INCLUDE_ASM("asm/nonmatchings/net_15BA10", net_menu_mv02);

INCLUDE_ASM("asm/nonmatchings/net_15BA10", net_menu_mv03);

INCLUDE_ASM("asm/nonmatchings/net_15BA10", net_menu_mv04);

INCLUDE_ASM("asm/nonmatchings/net_15BA10", net_menu_mv05);

void menu_model_set(void) {
    s32 i;
    u8 *w;

    w = (u8 *) Pull_work(0, 3, 0);
    if (w == 0) {
        return;
    }
    *(void **)(w + 0x10) = net_menu_mv;
    w[0x23] = 0;
    w[0x20] = 0;

    i = 0;
    do {
        w = (u8 *) Pull_work(0, 3, 0);
        if (w == 0) {
            return;
        }
        *(void **)(w + 0x10) = net_menu_mv;
        w[0x23] = 1;
        w[0x20] = i;
        i++;
    } while (i < 4);

    i = 0;
    do {
        w = (u8 *) Pull_work(0, 3, 0);
        if (w == 0) {
            return;
        }
        *(void **)(w + 0x10) = net_menu_mv;
        w[0x23] = 2;
        w[0x20] = i;
        i++;
    } while (i < 3);

    i = 0;
    do {
        w = (u8 *) Pull_work(0, 3, 0);
        if (w == 0) {
            return;
        }
        *(void **)(w + 0x10) = net_menu_mv;
        w[0x23] = 3;
        w[0x20] = i;
        i++;
    } while (i < 3);
}

INCLUDE_ASM("asm/nonmatchings/net_15BA10", message_disp);

INCLUDE_ASM("asm/nonmatchings/net_15BA10", netfile_load_move);
