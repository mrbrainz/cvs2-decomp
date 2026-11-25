#include "common.h"
#include "plw.h"
extern void (*bt_mode_move_jp__156[])();
static void bt_mode_move();
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/bt", button_config_move);

INCLUDE_ASM("asm/nonmatchings/bt", button_conf_input_check);

INCLUDE_ASM("asm/nonmatchings/bt", button_conf_pad_check);

extern CS_OPTION_WORK CS_Option_Work;
extern union { u16 h[0x14]; s8 b[0x28]; } button_config_buff;
static void restore_button_config(void);
static void restore_button_config(void) {
    CS_Option_Work.unk_20[0x0] = button_config_buff.h[0];
    CS_Option_Work.unk_20[0x1] = button_config_buff.h[1];
    CS_Option_Work.unk_20[0x2] = button_config_buff.h[2];
    CS_Option_Work.unk_20[0x3] = button_config_buff.h[3];
    CS_Option_Work.unk_20[0x4] = button_config_buff.h[4];
    CS_Option_Work.unk_20[0x5] = button_config_buff.h[5];
    CS_Option_Work.unk_20[0x6] = button_config_buff.h[6];
    CS_Option_Work.unk_20[0x7] = button_config_buff.h[7];
    CS_Option_Work.unk_20[0x8] = button_config_buff.h[0xB];
    CS_Option_Work.unk_20[0x9] = button_config_buff.h[0xC];
    CS_Option_Work.unk_20[0xA] = button_config_buff.h[0xD];
    CS_Option_Work.unk_20[0xB] = button_config_buff.h[0xE];
    CS_Option_Work.unk_20[0xC] = button_config_buff.h[0xF];
    CS_Option_Work.unk_20[0xD] = button_config_buff.h[0x10];
    CS_Option_Work.unk_20[0xE] = button_config_buff.h[0x11];
    CS_Option_Work.unk_20[0xF] = button_config_buff.h[0x12];
    {
        s32 hi = button_config_buff.b[0x26] & 1;
        s32 lo = button_config_buff.b[0x10] & 1;
        CS_Option_Work.unk_00[0x7] = (hi << 1) | lo;
    }
}

static void bt_mode_move(void *arg0) {
    bt_mode_move_jp__156[M2C_FIELD(arg0, s8 *, 0x23)]();
}

typedef struct { f32 a, b, c, d; } V4f;
extern V4f op_argb_tbl[];
s32 op_dead_check(u8 *w);
void Push_work();

typedef struct { f32 x, y, z; } BtScl;
extern BtScl bt_model_000_scl[];
extern f32 bt_model_000_y[];
void bt_model_000(u8 *w);
void bt_model_000(u8 *w) {
    s16 t;
    s8 st;

    if ((s8)w[0x20] != 0) {
        t = M2C_FIELD(Sys, s16 *, 0xA);
    } else {
        t = M2C_FIELD(Sys, s16 *, 8);
    }
    st = w[4];
    switch (st) {
    case 0:
        w[4] = st + 1;
        w[2] = 1;
        *(V4f *)(w + 0x60) = op_argb_tbl[1];
        *(s32 *)(w + 0x28) |= 0x10;
        *(f32 *)(w + 0x4C) = *(f32 *)(w + 0x50) = 1.0f;
        *(s32 *)(w + 0x38) = 0;
        /* fallthrough */
    case 1:
        if (op_dead_check(w) == 0) {
            w[2] = 1;
            *(BtScl *)(w + 0x48) = bt_model_000_scl[t];
            if (t >= 10) {
                if ((s8)w[0x20] != 0) {
                    *(f32 *)(w + 0x30) = -51.0f;
                } else {
                    *(f32 *)(w + 0x30) = 51.0f;
                }
            } else {
                *(f32 *)(w + 0x30) = 0.0f;
            }
            *(f32 *)(w + 0x34) = bt_model_000_y[t];
        }
        break;
    case 0x63:
        Push_work(w);
        break;
    }
}

void bt_model_001(u8 *w);
void bt_model_001(u8 *w) {
    s16 t;
    s8 st;

    if ((s8)w[0x20] != 0) {
        t = M2C_FIELD(Sys, s16 *, 0xA);
    } else {
        t = M2C_FIELD(Sys, s16 *, 8);
    }
    st = w[4];
    switch (st) {
    case 0:
        w[4] = st + 1;
        *(s32 *)(w + 0x28) |= 0x400;
        *(f32 *)(w + 0x30) = (s8)w[0x20] * 0x334;
        *(f32 *)(w + 0x34) = w[0x21] * -90;
        *(s32 *)(w + 0x38) = 0;
        w[2] = 1;
        /* fallthrough */
    case 1:
        if (op_dead_check(w) == 0) {
            if (t >= 10) {
                *(V4f *)(w + 0x60) = op_argb_tbl[5];
            } else {
                *(V4f *)(w + 0x60) = op_argb_tbl[0];
            }
        }
        break;
    case 0x63:
        Push_work(w);
        break;
    }
}

void bt_model_002(u8 *w);
void bt_model_002(u8 *w) {
    s16 t;
    s8 st;

    if ((s8)w[0x20] != 0) {
        t = M2C_FIELD(Sys, s16 *, 0xA);
    } else {
        t = M2C_FIELD(Sys, s16 *, 8);
    }
    st = w[4];
    switch (st) {
    case 0:
        w[4] = st + 1;
        w[2] = 1;
        *(s32 *)(w + 0x38) = 0;
        /* fallthrough */
    case 1:
        if (op_dead_check(w) == 0) {
            if (t >= 10) {
                *(V4f *)(w + 0x60) = op_argb_tbl[5];
            } else {
                *(V4f *)(w + 0x60) = op_argb_tbl[0];
            }
        }
        break;
    case 0x63:
        Push_work(w);
        break;
    }
}

INCLUDE_ASM("asm/nonmatchings/bt", bt_model_003);

extern f32 bt_003_y[];
void bt_model_004(u8 *w);
void bt_model_004(u8 *w) {
    s16 t;
    s8 st;

    if ((s8)w[0x20] != 0) {
        t = M2C_FIELD(Sys, s16 *, 0xA);
    } else {
        t = M2C_FIELD(Sys, s16 *, 8);
    }
    st = w[4];
    switch (st) {
    case 0:
        w[4] = st + 1;
        *(f32 *)(w + 0x30) = (s8)w[0x20] * 0x334;
        *(f32 *)(w + 0x34) = bt_003_y[w[0x21]];
        *(s16 *)(w + 0x1C) = 0;
        /* fallthrough */
    case 1:
        if (op_dead_check(w) == 0) {
            w[2] = 0;
            if (t >= 10) {
                *(V4f *)(w + 0x60) = op_argb_tbl[5];
            } else if (w[0x21] == (u8)t) {
                w[2] = 1;
                if ((s8)w[0x22] != 0) {
                    if (M2C_FIELD(Sys, s16 *, 0x16) & (s16)(2 << ((s8)w[0x20] * 4))) {
                        *(s16 *)(w + 0x1C) = 6;
                    }
                } else if (M2C_FIELD(Sys, s16 *, 0x16) & (s16)(1 << ((s8)w[0x20] * 4))) {
                    *(s16 *)(w + 0x1C) = 6;
                }
                if (*(s16 *)(w + 0x1C) != 0) {
                    *(s16 *)(w + 0x1C) -= 1;
                    *(V4f *)(w + 0x60) = op_argb_tbl[6];
                } else {
                    *(V4f *)(w + 0x60) = op_argb_tbl[10];
                }
            } else {
                *(V4f *)(w + 0x60) = op_argb_tbl[5];
            }
        }
        break;
    case 0x63:
        Push_work(w);
        break;
    }
}

INCLUDE_ASM("asm/nonmatchings/bt", button_set00);
