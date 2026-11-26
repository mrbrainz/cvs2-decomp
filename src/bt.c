#include "common.h"
#include "plw.h"
extern void (*bt_mode_move_jp__156[])();
static void bt_mode_move();
#include "m2c.h"
extern union { u16 h[0x14]; s8 b[0x28]; } button_config_buff;

static void restore_button_config(void);
extern CS_OPTION_WORK CS_Option_Work;
void cs_option_init_sub(void);
void load(s32);
s32 LoadBusyCheck(void);
void option_set_common(void);
static void button_set00(void);
void button_conf_pad_check(s32, s16 *);
void button_conf_input_check(s32, s16 *);
void screen_fade_set(s32, s32, s32);
void option_menu_return(void);
void button_config_move(void);
void button_config_move(void) {
    switch (Sys->unk_000[6]) {
    case 0:
        Sys->unk_000[6] += 1;
        button_config_buff.h[0] = CS_Option_Work.unk_20[0x0];
        button_config_buff.h[1] = CS_Option_Work.unk_20[0x1];
        button_config_buff.h[2] = CS_Option_Work.unk_20[0x2];
        button_config_buff.h[3] = CS_Option_Work.unk_20[0x3];
        button_config_buff.h[4] = CS_Option_Work.unk_20[0x4];
        button_config_buff.h[5] = CS_Option_Work.unk_20[0x5];
        button_config_buff.h[8] = CS_Option_Work.unk_00[0x7] & 1;
        button_config_buff.h[6] = CS_Option_Work.unk_20[0x6];
        button_config_buff.h[7] = CS_Option_Work.unk_20[0x7];
        button_config_buff.h[0xB] = CS_Option_Work.unk_20[0x8];
        button_config_buff.h[0xC] = CS_Option_Work.unk_20[0x9];
        button_config_buff.h[0xD] = CS_Option_Work.unk_20[0xA];
        button_config_buff.h[0xE] = CS_Option_Work.unk_20[0xB];
        button_config_buff.h[0xF] = CS_Option_Work.unk_20[0xC];
        button_config_buff.h[0x10] = CS_Option_Work.unk_20[0xD];
        button_config_buff.h[0x13] = CS_Option_Work.unk_00[0x7] >> 1;
        button_config_buff.h[0x11] = CS_Option_Work.unk_20[0xE];
        button_config_buff.h[0x12] = CS_Option_Work.unk_20[0xF];
        cs_option_init_sub();
        load(0x25);
        load(7);
        break;
    case 1:
        if (LoadBusyCheck() == 0) {
            Sys->unk_000[6] += 1;
            M2C_FIELD(Sys, s16 *, 0x10) = 0x14;
            M2C_FIELD(Sys, s16 *, 0xE) = 0;
            option_set_common();
            button_set00();
            M2C_FIELD(Sys, s16 *, 0xC) = 0;
            M2C_FIELD(Sys, s16 *, 0xA) = 0;
            M2C_FIELD(Sys, s16 *, 0x8) = 0;
            M2C_FIELD(Sys, s16 *, 0x14) = 1;
            M2C_FIELD(Sys, s16 *, 0x12) = 1;
            M2C_FIELD(Sys, s16 *, 0x16) = 0;
            button_conf_pad_check(0, &M2C_FIELD(Sys, s16 *, 0x8));
            button_conf_pad_check(1, &M2C_FIELD(Sys, s16 *, 0xA));
            screen_fade_set(-1, M2C_FIELD(Sys, s16 *, 0x10), 0);
        }
        break;
    case 2:
        M2C_FIELD(Sys, s16 *, 0x10) -= 1;
        if (M2C_FIELD(Sys, s16 *, 0x10) <= 0) {
            Sys->unk_000[6] += 1;
        }
        break;
    case 3:
        button_conf_input_check(0, &M2C_FIELD(Sys, s16 *, 0x8));
        button_conf_input_check(1, &M2C_FIELD(Sys, s16 *, 0xA));
        break;
    case 4:
        Sys->unk_000[6] += 1;
        M2C_FIELD(Sys, s16 *, 0x10) = 0x15;
        restore_button_config();
        screen_fade_set(-1, 0x14, 1);
        break;
    case 5:
        M2C_FIELD(Sys, s16 *, 0x10) -= 1;
        if (M2C_FIELD(Sys, s16 *, 0x10) <= 0) {
            option_menu_return();
        }
        break;
    }
}

INCLUDE_ASM("asm/nonmatchings/bt", button_conf_input_check);

INCLUDE_ASM("asm/nonmatchings/bt", button_conf_pad_check);

extern CS_OPTION_WORK CS_Option_Work;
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

extern f32 bt_003_y[];
extern u8 model_work[];
void op_item_flash_sub(u8 *w);
void bt_model_003(u8 *w);
void bt_model_003(u8 *w) {
    s16 t;
    s8 st;
    u16 h;
    s32 idx;
    s32 k;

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
        *(f32 *)(w + 0x30) = (s8)w[0x20] * 0x334;
        *(f32 *)(w + 0x34) = bt_003_y[w[0x21]];
        /* fallthrough */
    case 1:
        if (op_dead_check(w) == 0) {
            h = *(&button_config_buff.h[(s8)w[0x20] * 11] + (idx = w[0x21]));
            if (h == 0xB) {
                *(s16 *)(w + 0x88) = 0x2D;
                *(u8 **)(w + 0x2C) = model_work + 0x40;
            } else if ((u8)idx < 8) {
                *(s16 *)(w + 0x88) = h + 0x19;
                *(u8 **)(w + 0x2C) = model_work + 0x40;
            }
            if (t >= 10) {
                if (w[0x21] == 10) {
                    *(V4f *)(w + 0x60) = op_argb_tbl[7];
                } else {
                    *(V4f *)(w + 0x60) = op_argb_tbl[5];
                }
            } else {
                k = (s8)w[0x22];
                if (k != 0) {
                    if (w[0x21] == t) {
                        if (button_config_buff.h[(s8)w[0x20] * 11 + 8] != 0) {
                            if ((s8)k == 1) {
                                op_item_flash_sub(w);
                            } else {
                                *(V4f *)(w + 0x60) = op_argb_tbl[7];
                            }
                        } else if ((s8)k == 2) {
                            op_item_flash_sub(w);
                        } else {
                            *(V4f *)(w + 0x60) = op_argb_tbl[7];
                        }
                    } else if (button_config_buff.h[(s8)w[0x20] * 11 + 8] != 0) {
                        if ((s8)k == 1) {
                            *(V4f *)(w + 0x60) = op_argb_tbl[8];
                        } else {
                            *(V4f *)(w + 0x60) = op_argb_tbl[5];
                        }
                    } else if ((s8)k == 2) {
                        *(V4f *)(w + 0x60) = op_argb_tbl[8];
                    } else {
                        *(V4f *)(w + 0x60) = op_argb_tbl[5];
                    }
                } else {
                    *(V4f *)(w + 0x60) = op_argb_tbl[7];
                }
            }
        }
        break;
    case 0x63:
        Push_work(w);
        break;
    }
}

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

typedef struct { s8 kind; u8 id; s8 b20; u8 b21; s8 b22; } BtSet00;
extern BtSet00 button_set00_tbl[];
extern u8 model_work[];
extern BtScl op_p3_tbl[];
void option_bg_set(s32 arg0);
static void button_set00(void) {
    PLW *wk;
    s32 i;
    BtSet00 *t;
    s32 j;

    for (i = 0; i < 2; i++) {
        wk = (PLW *)Pull_work(0, 3, 0);
        if (wk == 0) {
            return;
        }
        wk->move = (void (*)(PLW *))bt_mode_move;
        wk->disp_flags = 0x401;
        wk->unk_002 = 0;
        wk->vel_x = i;
        wk->unk_020 = i;
        wk->unk_088 = *(s16 *)&wk->vel_x;
        wk->unk_02C = model_work + 0x40;
        wk->unk_023 = 0;
        *(BtScl *)&wk->unk_030 = op_p3_tbl[0];
        *(BtScl *)((u8 *)wk + 0x7C) = op_p3_tbl[1];
        *(V4f *)((u8 *)wk + 0x60) = op_argb_tbl[1];
        wk->timer = 0;
        wk->timer2 = 0;
    }
    t = button_set00_tbl;
    for (j = 0; (u32)j < 76; j++) {
        wk = (PLW *)Pull_work(0, 3, 0);
        if (wk == 0) {
            return;
        }
        wk->move = (void (*)(PLW *))bt_mode_move;
        wk->disp_flags = 0x401;
        wk->unk_002 = 0;
        wk->vel_x = t->id;
        wk->unk_088 = *(s16 *)&wk->vel_x;
        wk->unk_02C = model_work + 0x40;
        wk->unk_023 = t->kind;
        wk->unk_020 = t->b20;
        wk->unk_021 = t->b21;
        wk->unk_022 = t->b22;
        t++;
        *(BtScl *)&wk->unk_030 = op_p3_tbl[0];
        *(BtScl *)((u8 *)wk + 0x7C) = op_p3_tbl[1];
        *(V4f *)((u8 *)wk + 0x60) = op_argb_tbl[5];
        wk->timer = 0;
        wk->timer2 = 0;
    }
    option_bg_set(0x2C);
}
