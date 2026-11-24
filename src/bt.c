#include "common.h"
#include "plw.h"
extern void (*bt_mode_move_jp__156[])();
static void bt_mode_move();
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/bt", button_config_move);

INCLUDE_ASM("asm/nonmatchings/bt", button_conf_input_check);

INCLUDE_ASM("asm/nonmatchings/bt", button_conf_pad_check);

extern union { u16 h[0x40]; s8 b[0x80]; } CS_Option_Work;
extern union { u16 h[0x14]; s8 b[0x28]; } button_config_buff;
static void restore_button_config(void);
static void restore_button_config(void) {
    CS_Option_Work.h[0x10] = button_config_buff.h[0];
    CS_Option_Work.h[0x11] = button_config_buff.h[1];
    CS_Option_Work.h[0x12] = button_config_buff.h[2];
    CS_Option_Work.h[0x13] = button_config_buff.h[3];
    CS_Option_Work.h[0x14] = button_config_buff.h[4];
    CS_Option_Work.h[0x15] = button_config_buff.h[5];
    CS_Option_Work.h[0x16] = button_config_buff.h[6];
    CS_Option_Work.h[0x17] = button_config_buff.h[7];
    CS_Option_Work.h[0x18] = button_config_buff.h[0xB];
    CS_Option_Work.h[0x19] = button_config_buff.h[0xC];
    CS_Option_Work.h[0x1A] = button_config_buff.h[0xD];
    CS_Option_Work.h[0x1B] = button_config_buff.h[0xE];
    CS_Option_Work.h[0x1C] = button_config_buff.h[0xF];
    CS_Option_Work.h[0x1D] = button_config_buff.h[0x10];
    CS_Option_Work.h[0x1E] = button_config_buff.h[0x11];
    CS_Option_Work.h[0x1F] = button_config_buff.h[0x12];
    {
        s32 hi = button_config_buff.b[0x26] & 1;
        s32 lo = button_config_buff.b[0x10] & 1;
        CS_Option_Work.b[7] = (hi << 1) | lo;
    }
}

static void bt_mode_move(void *arg0) {
    bt_mode_move_jp__156[M2C_FIELD(arg0, s8 *, 0x23)]();
}

typedef struct { f32 a, b, c, d; } V4f;
extern V4f op_argb_tbl[];
s32 op_dead_check(u8 *w);
void Push_work();

INCLUDE_ASM("asm/nonmatchings/bt", bt_model_000);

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

INCLUDE_ASM("asm/nonmatchings/bt", bt_model_002);

INCLUDE_ASM("asm/nonmatchings/bt", bt_model_003);

INCLUDE_ASM("asm/nonmatchings/bt", bt_model_004);

INCLUDE_ASM("asm/nonmatchings/bt", button_set00);
