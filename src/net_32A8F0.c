#include "common.h"
#include "plw.h"
#include "m2c.h"
s32 Dcon_Work_Init();
void net_vs_room_obj_init();

void net_vs_room_obj_init(void) {
    Dcon_Work_Init();
}

void tk_eff_dummy();
static void net_vs_room_obj01_mv(u8 *w);
static void net_vs_room_obj02_mv(u8 *w);
extern s32 net_vs_room_obj03_mv[];
static void net_vs_room_obj04_mv(u8 *w);
static void net_vs_room_obj05_mv(u8 *w);
void net_vs_room_obj(void);
void net_vs_room_obj(void) {
    s32 var_s0;

    tk_bg_set();
    tk_eff_set(1, 0x10, (void *)net_vs_room_obj03_mv);
    tk_eff_set(1, 0xA0, (s32 *) tk_eff_dummy);
    tk_eff_set(1, 0x1A, (void *)net_vs_room_obj01_mv);
    tk_eff_set(1, 0x38, (void *)net_vs_room_obj02_mv);
    tk_eff_set(1, 0x3D, (void *)net_vs_room_obj04_mv);
    var_s0 = 0;
    do {
        M2C_FIELD(tk_eff_set(1, 0x3C, (void *)net_vs_room_obj05_mv), s8 *, 0x8C) = var_s0;
        var_s0 += 1;
    } while (var_s0 < 5);
    net_time_disp();
}

extern s8 Cursor_ptr;
extern u8 COM_R_No_2;
extern u8 RoomInfo[];
extern f32 floor_cursor_tbl[];
static void net_vs_room_obj01_mv(u8 *w) {
    s8 st;

    st = w[4];
    switch (st) {
    case 0:
        w[4] = st + 1;
        *(s32 *) (w + 0x28) |= 0x10;
        *(s32 *) (w + 0x48) = 0x3F4CCCCD;
        *(s32 *) (w + 0x4C) = 0x3F800000;
        *(s32 *) (w + 0x50) = 0x3F800000;
        *(f32 *) (w + 0x30) = floor_cursor_tbl[0];
        *(f32 *) (w + 0x34) = floor_cursor_tbl[1];
        netInit_Cursor(w);
        /* fallthrough */
    case 1:
        if ((RoomInfo[4 + Cursor_ptr * 0x48] == 3) && (COM_R_No_2 == 3)) {
            w[2] = 1;
        } else {
            w[2] = 0;
        }
        tk_bright_sub(w);
        break;
    }
}

extern u8 COM_R_No_2;
extern s8 Cursor_ptr;
extern s8 Shot_ptr;
extern u8 room_cursor_tbl[];
static void net_vs_room_obj02_mv(u8 *w) {
    s8 st;

    st = w[4];
    switch (st) {
    case 0:
        w[4] = st + 1;
        *(s32 *) (w + 0x28) |= 0x10;
        *(s32 *) (w + 0x48) = 0x3F83D70A;
        *(s32 *) (w + 0x4C) = 0x3F800000;
        *(s32 *) (w + 0x50) = 0x3F800000;
        w[2] = 1;
        netInit_Cursor(w);
        /* fallthrough */
    case 1:
        tk_bright_sub(w);
        if ((COM_R_No_2 >= 3) && (COM_R_No_2 < 7)) {
            w[2] = 1;
        } else {
            w[2] = 0;
        }
        *(f32 *) (w + 0x30) = *(f32 *) (room_cursor_tbl + (Cursor_ptr * 0xC));
        *(f32 *) (w + 0x34) = *(f32 *) ((u8 *) (room_cursor_tbl + 4) + (Cursor_ptr * 0xC));
        if (Shot_ptr != 0) {
            w[4] = 2;
            netInit_Cursor(w);
        }
        break;
    case 2:
        if (Shot_ptr == 0) {
            w[4] = 0;
        } else {
            tk_kettei_sub(w);
        }
        break;
    }
}

INCLUDE_ASM("asm/nonmatchings/net_32A8F0", net_vs_room_obj03_mv);

extern s8 RoomPageNo;
extern u8 room_page_pos_tbl[];
static void net_vs_room_obj04_mv(u8 *w) {
    s8 st;

    st = w[4];
    switch (st) {
    case 0:
        w[4] = st + 1;
        *(s32 *) (w + 0x48) = 0x3F800000;
        *(s32 *) (w + 0x4C) = 0x3F800000;
        *(s32 *) (w + 0x34) = 0x42480000;
        netInit_Cursor(w);
        /* fallthrough */
    case 1:
        if (COM_R_No_2 == 3) {
            w[2] = 1;
        } else {
            w[2] = 0;
        }
        *(f32 *) (w + 0x30) = *(f32 *) (room_page_pos_tbl + (RoomPageNo * 4));
        tk_bright_sub(w);
        break;
    }
}

extern s8 RoomPageMax;
extern u8 room_page_pos_tbl2[];
static void net_vs_room_obj05_mv(u8 *w) {
    s8 st;

    st = w[4];
    switch (st) {
    case 0:
        w[4] = st + 1;
        *(s32 *) (w + 0x48) = 0x3F800000;
        *(s32 *) (w + 0x4C) = 0x3F800000;
        *(f32 *) (w + 0x30) = *(f32 *) (room_page_pos_tbl2 + ((s8)w[0x8C] * 4));
        *(s32 *) (w + 0x34) = 0x41C80000;
        netInit_Cursor(w);
        /* fallthrough */
    case 1:
        if ((s8)w[0x8C] <= RoomPageMax && COM_R_No_2 == 3) {
            w[2] = 0;
        } else {
            w[2] = 1;
        }
        break;
    }
}
