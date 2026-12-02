#include "common.h"
static void cs_c_edit_plt_makage();
#include "plw.h"
extern void (*ce_work_mov08_01_jmp__808[])();
void ce_work_mov08_01();
#include "m2c.h"
static void set_col_flag(void);
extern struct { f32 x, y, z; } dc09_pos_xx[];
static void cs_c_edit_save_name(void);
static void ck_col_flag(void);
static void cs_c_edit_plt_save(void);
extern union { s8 bytes[0x20]; struct { s8 unk0[0x1c]; s16 unk1c; } fields; } color_edit_work;
void omake_set00ini();
void omake_setxxini();
void omake_sub_messxx();
s32 nfInit(s32);
static void mes_window_ini();
void ce_work_mov00();

static M2C_UNK color_edit_mode_main(s8 *arg0);
void ColorEditModeMain(void);
void ColorEditModeMain(void) {
    if (M2C_FIELD(Sys, s16 *, 0xC) == 0) {
        M2C_FIELD(Sys, s16 *, 0xC) += 1;
        color_edit_work.bytes[10] = 0;
        return;
    }
    color_edit_mode_main(&Sys->unk_000[0xC]);
}

void draw_dm23();
extern u8 draw_dm00[];
static M2C_UNK cs_c_edit_draw_name(s8 arg0);
extern void (*cs_c_edit_main_jmp__46[])();
static M2C_UNK color_edit_mode_main(s8 *arg0) {
    cs_c_edit_main_jmp__46[Sys->unk_000[4]]();
    if (Sys->unk_000[4] != 0) {
        Work_move(5);
        if (color_edit_work.bytes[0xe] == 1) {
            Work_move(3);
            GameTransSet((s32 *) draw_dm23);
        } else if (color_edit_work.bytes[0xe] == 0) {
            cs_c_edit_draw_name(color_edit_work.bytes[0xe]);
            GameTransSet((s32 *) draw_dm00);
        }
    }
}

static void cs_c_edit_plt_init(void);
static void cs_c_edit_init_name(void);
static void cs_c_edit_00_sub(void);
static void cs_c_edit_00_sub(void) {
    s8 temp_v1;

    color_edit_work.bytes[0x0] = 0;
    color_edit_work.bytes[0x1] = 1;
    color_edit_work.bytes[0x2] = 2;
    color_edit_work.bytes[0x3] = 0;
    color_edit_work.bytes[0x4] = 1;
    color_edit_work.bytes[0x5] = 0;
    color_edit_work.bytes[0x6] = 0;
    color_edit_work.bytes[0x7] = 0;
    color_edit_work.bytes[0x8] = 0;
    color_edit_work.bytes[0x9] = 0;
    color_edit_work.bytes[0xB] = 0;
    color_edit_work.bytes[0xE] = 0;
    color_edit_work.bytes[0xF] = 0;
    cs_c_edit_plt_init();
    cs_c_edit_init_name();
    color_edit_work.bytes[0x18] = 0;
    color_edit_work.fields.unk1c = 0;
    temp_v1 = *(&player_work->pal_id + color_edit_work.bytes[0xC] * 0x5D0);
    if (temp_v1 < 8) {
        color_edit_work.bytes[0x5] = temp_v1;
    }
}

void cs_c_edit_00();
void cs_c_edit_00(void) {
    if (LoadBusyCheck() == 0) {
        Sys->unk_000[4] += 1;
        Sys->unk_000[5] = 0;
        Sys->unk_000[6] = 0;
        M2C_FIELD(Sys, s16 *, 8) = 0;
        M2C_FIELD(Sys, s16 *, 0xA) = 0;
        Palette_Init();
        Texture_Init();
        Work_init_all();
        LoadReqKill();
        camera_init(0);
        bg_set(0);
        fog_init(0);
        light_set(0);
        load(0x2D);
        load(7);
    }
}

M2C_UNK screen_fade_set(M2C_UNK, s16, M2C_UNK);
static void cs_c_edit_00_sub(void);

void cs_c_edit_01(void) {
    if (LoadBusyCheck() == 0) {
        Sys->unk_000[4] += 1;
        M2C_FIELD(Sys, s16 *, 8) = 0x20;
        mes_window_ini();
        cs_c_edit_00_sub();
        sel_item00_set();
        ce_work_set();
        cs_c_edit_plt_kage();
        cs_c_edit_plt_makage();
        screen_fade_set(-1, M2C_FIELD(Sys, s16 *, 8), 0);
    }
}

void cs_c_edit_02();
void cs_c_edit_02(void) {
    s16 temp_v1;

    temp_v1 = M2C_FIELD(Sys, s16 *, 8) - 1;
    M2C_FIELD(Sys, s16 *, 8) = temp_v1;
    if ((s16) temp_v1 <= 0) {
        Sys->unk_000[4] += 1;
        M2C_FIELD(Sys, s16 *, 8) = 0;
    }
}

extern void (*cedit_main_jmp__84[])();
void cs_c_edit_03();
void cs_c_edit_03(void) {
    cedit_main_jmp__84[Sys->unk_000[5]]();
}

void mes_window(s8 arg0, s32 arg1);
M2C_UNK screen_fade_set(M2C_UNK, s16, M2C_UNK);
void cs_c_edit_04(void);
void cs_c_edit_04(void) {
    s16 temp_v1;
    s8 temp_a0;

    if (color_edit_work.bytes[0xa] != 0) {
        mes_window(3, 0);
        temp_a0 = Sys->unk_000[6];
        switch (temp_a0) {
        case 0:
            Sys->unk_000[6] += 1;
            M2C_FIELD(Sys, s16 *, 8) = 0x78;
            return;
        case 1:
            if ((joy_ok_ck_each((s32) color_edit_work.bytes[0xc]) != 0) ||
                (joy_cancel_ck_each((s32) color_edit_work.bytes[0xc]) != 0)) {
                M2C_FIELD(Sys, s16 *, 8) = 1;
            }
            temp_v1 = M2C_FIELD(Sys, s16 *, 8) - 1;
            M2C_FIELD(Sys, s16 *, 8) = temp_v1;
            if ((s16) temp_v1 <= 0) {
                Sys->unk_000[6] = 0;
                goto block_10;
            }
            break;
        default:
            goto block_10;
        }
    } else {
block_10:
        Sys->unk_000[4] += 1;
        M2C_FIELD(Sys, s16 *, 8) = 0x20;
        screen_fade_set(-1, M2C_FIELD(Sys, s16 *, 8), 1);
    }
}

void cs_c_edit_05();
void cs_c_edit_05(void) {
    if (color_edit_work.bytes[0xa] != 0) {
        mes_window(3, 0);
    }
    if (screen_fade_ck() == 0) {
        Work_chain_init(5);
        Sys->unk_000[1] = 0;
        M2C_FIELD(Sys, s16 *, 0xC) = 0;
        Sys->unk_000[4] = 0;
        Sys->unk_000[5] = 0;
        Sys->unk_000[6] = 0;
        M2C_FIELD(Sys, s16 *, 8) = 0;
        M2C_FIELD(Sys, s16 *, 0xA) = 0;
        demo_exit_sub();
    }
}

void cs_c_edit_06();
void cs_c_edit_06(void) {
    Sys->unk_000[4] += 1;
    M2C_FIELD(Sys, s16 *, 8) = 0x20;
    screen_fade_set(-1, M2C_FIELD(Sys, s16 *, 8), 1);
}

void cs_c_edit_07();
void cs_c_edit_07(void) {
    if (screen_fade_ck() == 0) {
        Work_chain_init(5);
        Sys->unk_000[4] = 0;
        Sys->unk_000[5] = 0;
        Sys->unk_000[6] = 0;
        M2C_FIELD(Sys, s16 *, 8) = 0;
        M2C_FIELD(Sys, s16 *, 0xA) = 0;
    }
}

extern s8 mc_id;
void cs_c_edit_xx();
void cs_c_edit_xx(void) {
    s8 temp_a0;
    s8 temp_v1;

    if (EasySelectMainMove() != 0) {
        Sys->unk_000[4] += 1;
        temp_a0 = Sys->unk_000[0x2D];
        if (temp_a0 & 1) {
            color_edit_work.bytes[0xc] = 0;
        } else if (temp_a0 & 2) {
            color_edit_work.bytes[0xc] = 1;
        }
        M2C_FIELD(Sys, s8 *, 0x162) = (s8) *(&player_work->char_id + (color_edit_work.bytes[0xc] * 0x5D0));
        temp_v1 = *(&player_work->char_id + (color_edit_work.bytes[0xc] * 0x5D0));
        color_edit_work.bytes[0xd] = temp_v1;
        mc_id = temp_v1;
    }
}

extern s8 edit_menu_tbl__135[4][3];
extern s8 emanu_xn__136[4];
void ce_menu(void);
void ce_menu(void) {
#pragma divbyzerocheck on
    s8 old;
    s32 swr;
    s32 sw;

    swr = (u16)op_swdata();
    if (swr != 0) {
        sw = swr & 0xFFFF;
        old = edit_menu_tbl__135[color_edit_work.bytes[1]][color_edit_work.bytes[0]];
        if (sw & 4) {
            color_edit_work.bytes[0] = (color_edit_work.bytes[0] + emanu_xn__136[color_edit_work.bytes[1]] - 1) % emanu_xn__136[color_edit_work.bytes[1]];
        } else if (sw & 8) {
            color_edit_work.bytes[0] = (color_edit_work.bytes[0] + 1) % emanu_xn__136[color_edit_work.bytes[1]];
        }
        if (sw & 1) {
            color_edit_work.bytes[1] = (color_edit_work.bytes[1] + 3) % 4;
        } else if (sw & 2) {
            color_edit_work.bytes[1] = (color_edit_work.bytes[1] + 1) % 4;
        }
        color_edit_work.bytes[2] = edit_menu_tbl__135[color_edit_work.bytes[1]][color_edit_work.bytes[0]];
        if (color_edit_work.bytes[2] != old) {
            cs_snd_cur(0);
        }
        if (joy_cancel_ck_each(color_edit_work.bytes[0xC]) != 0) {
            color_edit_work.bytes[0] = 0;
            color_edit_work.bytes[1] = 3;
            color_edit_work.bytes[2] = edit_menu_tbl__135[color_edit_work.bytes[1]][color_edit_work.bytes[0]];
            if (old != color_edit_work.bytes[2]) {
                cs_snd_can(0);
            }
        } else if (joy_ok_ck_each(color_edit_work.bytes[0xC]) != 0) {
            cs_snd_ok(0);
            color_edit_work.bytes[0xF] = 0;
            Sys->unk_000[5] = color_edit_work.bytes[2];
        }
    }
}
#pragma divbyzerocheck off

static void ce_name_02(void);
static void cs_c_edit_loadinit_name(void);
void EditNameSlangCheck(void *, s32);
static void ce_name_00(void);
static void ce_name_01(void);
void ce_name(void);
void ce_name(void) {
    u16 sw;

    sw = op_swdata();
    switch (Sys->unk_000[6]) {
    case 0:
        cs_c_edit_save_name();
        Sys->unk_000[6] += 1;
    case 1:
        if (joy_cancel_ck_each(color_edit_work.bytes[0xC]) != 0) {
            cs_snd_can(0);
            cs_c_edit_loadinit_name();
            Sys->unk_000[5] = 0;
            Sys->unk_000[6] = 0;
        } else if (joy_ok_ck_each(color_edit_work.bytes[0xC]) != 0) {
            cs_snd_ok(0);
            color_edit_work.bytes[9] |= 2;
            EditNameSlangCheck(&color_edit_work.bytes[0x10], color_edit_work.bytes[0xD]);
            Sys->unk_000[5] = 0;
            Sys->unk_000[6] = 0;
        } else if (sw & 0x100) {
            cs_snd_ok(0);
            Sys->unk_000[6] += 1;
            color_edit_work.bytes[0xF] = 0;
        } else {
            ce_name_00();
            ce_name_02();
        }
        break;
    case 2:
        ce_name_01();
        break;
    }
}

s64 SelCharcode(M2C_UNK, s8);
static void ce_name_00(void) {
    s32 sw;
    s8 c;

    sw = op_swdata() & 0xFFFF;
    if (sw & 4) {
        cs_snd_cur(0);
        color_edit_work.bytes[3] = (color_edit_work.bytes[3] + 7) % 8;
    } else if (sw & 8) {
        cs_snd_cur(0);
        color_edit_work.bytes[3] = (color_edit_work.bytes[3] + 1) % 8;
    }
    c = color_edit_work.bytes[0x10 + color_edit_work.bytes[3]];
    if (sw == 1) {
        cs_snd_cur2(0);
        c = SelCharcode(1, c);
    } else if (sw == 2) {
        cs_snd_cur2(0);
        c = SelCharcode(0, c);
    }
    color_edit_work.bytes[0x10 + color_edit_work.bytes[3]] = c;
}

static void cs_c_edit_def_name(void);
static void ce_name_01(void) {
    u16 sw;
    s8 old;
    s8 n;

    mes_window(2, 1);
    sw = (u16)((s16)op_swdata() & 0xC);
    old = color_edit_work.bytes[0xF];
    if ((sw & 4) == 4) {
        n = (old + 1) % 2;
        color_edit_work.bytes[0xF] = n;
    } else if ((sw & 8) == 8) {
        n = (old + 1) % 2;
        color_edit_work.bytes[0xF] = n;
    }
    if (old != color_edit_work.bytes[0xF]) {
        cs_snd_cur2(0);
    }
    if (joy_cancel_ck_each(color_edit_work.bytes[0xC]) != 0) {
        Sys->unk_000[6] -= 1;
        cs_snd_can(0);
        return;
    }
    if (joy_ok_ck_each(color_edit_work.bytes[0xC]) != 0) {
        Sys->unk_000[6] -= 1;
        cs_snd_ok(0);
        if (color_edit_work.bytes[0xF] != 0) {
            color_edit_work.bytes[9] |= 2;
            cs_c_edit_def_name();
            cs_c_edit_save_name();
        }
    }
}

static void ce_name_02(void) {
    s8 *temp_a1;
    s8 *base;
    s8 temp_a0;
    s32 v;

    if ((u16)((s16)op_swdata() & 0x200)) {
        cs_snd_cur2(0);
        base = &color_edit_work.bytes[0x10];
        temp_a1 = &base[color_edit_work.bytes[3]];
        temp_a0 = *temp_a1;
        v = temp_a0 >= 0x41 ? 0 : temp_a0 >= 0x21 ? 0x41 : temp_a0 >= 0x10 ? 0x21 : 0x10;
        *temp_a1 = v;
    }
}

extern void (*ce_pcng_jmp__242[])();
void ce_pcng();
void ce_pcng(void) {
    ce_pcng_jmp__242[Sys->unk_000[6]]();
}

static M2C_UNK cs_c_edit_plt_kage(void);
static void cs_c_edit_plt_backup();
static void omake_init(void);
extern u8 ColorRam[];
void ce_pcng_00(void);
void ce_pcng_00(void) {
    s32 sw;
    s32 sw2;
    s32 a;
    s32 v;
    s8 old;
    u16 *tv;

    sw = (u16)op_swdata();
    if (sw != 0) {
        if (joy_cancel_ck_each(color_edit_work.bytes[12]) != 0) {
            cs_snd_can(0);
            Sys->unk_000[5] = 0;
            Sys->unk_000[6] = 0;
            color_edit_work.bytes[7] = 0;
            color_edit_work.bytes[8] = 0;
            return;
        }
        if (joy_ok_ck_each(color_edit_work.bytes[12]) != 0) {
            cs_c_edit_plt_backup();
            cs_snd_ok(0);
            Sys->unk_000[6] += 1;
            color_edit_work.bytes[8] = 0;
        }
        sw2 = sw & 0xFFFF;
        if (sw2 & 0x8000) {
            cs_snd_ok(0);
            Sys->unk_000[6] = 2;
            cs_c_edit_plt_backup();
            omake_init();
            return;
        }
        old = color_edit_work.bytes[4];
        a = old - 1;
        if (sw2 & 4) {
            a = (a + 0xE) % 15;
        } else if (sw2 & 8) {
            a = (a + 1) % 15;
        }
        color_edit_work.bytes[4] = a + 1;
        if (color_edit_work.bytes[4] != old) {
            cs_snd_cur2(0);
            cs_c_edit_plt_kage();
        }
        if (sw2 & 0x200) {
            if (color_edit_work.bytes[8] == color_edit_work.bytes[4]) {
                cs_snd_can(0);
                color_edit_work.bytes[8] = 0;
                return;
            }
            if (color_edit_work.bytes[8] != 0) {
                cs_snd_ok(0);
                tv = (u16 *)(ColorRam + 0x10);
                ColorRam[8] = 1;
                tv[color_edit_work.bytes[4]] = tv[color_edit_work.bytes[8]];
                color_edit_work.bytes[9] |= 1;
            }
        } else if (sw2 & 0x100) {
            cs_snd_ok(0);
            color_edit_work.bytes[8] = color_edit_work.bytes[4];
        }
    }
}

static void cs_c_edit_plt_defcol(void);
static void cs_c_edit_plt_undo(void);
extern u8 shift_tbl[4];
static void cs_c_edit_plt_undo(void);
extern u16 Csw[];
void ce_pcng_01(void);
void ce_pcng_01(void) {
    u16 v;
    s32 c;
    u8 sh;
    s16 d;
    s32 sw;
    s32 b;
    u16 *tv;
    u16 *p;
    u16 old;
    u16 nw;
    s32 i;
    u16 w;

    if (Csw[Sys->unk_000[0x2D] * 10 + 30] & 0x300) {
        color_edit_work.bytes[7] = 2;
    } else {
        color_edit_work.bytes[7] = 1;
    }
    sw = (u16)op_swdata();
    if (sw == 0) {
        return;
    }
    if (joy_cancel_ck_each(color_edit_work.bytes[0xC]) != 0) {
        cs_c_edit_plt_undo();
        cs_snd_can(0);
        Sys->unk_000[6] = 0;
        color_edit_work.bytes[7] = 0;
        return;
    }
    if (joy_ok_ck_each(color_edit_work.bytes[0xC]) != 0) {
        cs_c_edit_plt_backup();
        cs_snd_ok(0);
        Sys->unk_000[6] = 0;
        color_edit_work.bytes[9] |= 1;
        color_edit_work.bytes[7] = 0;
        return;
    }
    b = sw & 0xFFFF;
    if (b & 4) {
        cs_snd_cur(0);
        color_edit_work.bytes[6] = (color_edit_work.bytes[6] + 2) % 3;
        return;
    }
    if (b & 8) {
        cs_snd_cur(0);
        color_edit_work.bytes[6] = (color_edit_work.bytes[6] + 1) % 3;
        return;
    }
    tv = (u16 *)(ColorRam + 0x10);
    p = &tv[color_edit_work.bytes[4]];
    old = *p;
    nw = old;
    if (b & 1) {
        c = old;
        sh = shift_tbl[color_edit_work.bytes[6]];
        v = (c >> sh) & 0x1F;
        if (v < 31) {
            nw = c ^ (v << sh);
            d = v + 1;
            nw |= (u16)(d << sh);
        }
    } else if (b & 2) {
        c = old;
        sh = shift_tbl[color_edit_work.bytes[6]];
        v = (c >> sh) & 0x1F;
        if (v > 0) {
            nw = c ^ (v << sh);
            d = v - 1;
            nw |= (u16)(d << sh);
        }
    } else if (b & 0x200) {
        nw = 0x8000;
        for (i = 0; i < 3; i++) {
            w = (tv[color_edit_work.bytes[4]] >> shift_tbl[i]) & 0x1F;
            if (w < 31) {
                w = w + 1;
            }
            nw |= (u16)((s16)w << shift_tbl[i]);
        }
    } else if (b & 0x100) {
        nw = 0x8000;
        for (i = 0; i < 3; i++) {
            w = (tv[color_edit_work.bytes[4]] >> shift_tbl[i]) & 0x1F;
            if (w > 0) {
                w = w - 1;
            }
            nw |= (u16)((s16)w << shift_tbl[i]);
        }
    }
    if (nw != old) {
        cs_snd_cur2(0);
        ColorRam[8] = 1;
        tv[color_edit_work.bytes[4]] = nw;
    }
}

static void cs_c_edit_plt_defcol(void);
void ce_dcol(void);
void ce_dcol(void) {
    s32 swr;
    s32 sw;
    s16 old;
    s8 *p;

    p = &Sys->unk_000[6];
    switch (*p) {
    case 0:
        *p += 1;
        cs_c_edit_plt_backup();
        cs_c_edit_plt_defcol();
    case 1:
        swr = (u16)op_swdata();
        if (swr != 0) {
            sw = swr & 0xFFFF;
            old = color_edit_work.bytes[5];
            if (sw & 4) {
                color_edit_work.bytes[5] = ((s8)old + 7) % 8;
            } else if (sw & 8) {
                color_edit_work.bytes[5] = ((s8)old + 1) % 8;
            }
            if (old != color_edit_work.bytes[5]) {
                cs_snd_cur2(0);
                cs_c_edit_plt_defcol();
            }
            if (joy_cancel_ck_each(color_edit_work.bytes[0xC]) != 0) {
                cs_snd_can(0);
                cs_c_edit_plt_undo();
                Sys->unk_000[6] = 0;
                Sys->unk_000[5] = 0;
            } else if (joy_ok_ck_each(color_edit_work.bytes[0xC]) != 0) {
                cs_snd_ok(0);
                if (color_edit_work.bytes[9] & 1) {
                    Sys->unk_000[6] += 1;
                    color_edit_work.bytes[0xF] = 0;
                } else {
                    Sys->unk_000[6] = 0;
                    Sys->unk_000[5] = 0;
                    player_work[color_edit_work.bytes[0xC]].pal_id = color_edit_work.bytes[5];
                    cs_c_edit_plt_init();
                }
                return;
            }
        }
        break;
    case 2:
        mes_window(4, 1);
        swr = (u16)op_swdata();
        old = color_edit_work.bytes[0xF];
        if (swr != 0) {
            sw = swr & 0xFFFF;
            if (sw & 4) {
                color_edit_work.bytes[0xF] = ((s8)old + 1) % 2;
            } else if (sw & 8) {
                color_edit_work.bytes[0xF] = ((s8)old + 1) % 2;
            }
            if (old != color_edit_work.bytes[0xF]) {
                cs_snd_cur2(0);
            }
            if (joy_cancel_ck_each(color_edit_work.bytes[0xC]) != 0) {
                cs_snd_can(0);
                Sys->unk_000[6] -= 1;
            } else if (joy_ok_ck_each(color_edit_work.bytes[0xC]) != 0) {
                cs_snd_ok(0);
                if (color_edit_work.bytes[0xF] == 0) {
                    Sys->unk_000[6] -= 1;
                } else {
                    color_edit_work.bytes[9] |= 1;
                    Sys->unk_000[6] = 0;
                    Sys->unk_000[5] = 0;
                    player_work[color_edit_work.bytes[0xC]].pal_id = color_edit_work.bytes[5];
                    cs_c_edit_plt_init();
                }
            }
        }
        break;
    }
}

static s32 ce_work_set(void);
static void cs_c_edit_plt_editinit(void);
static void cs_c_edit_plt_makage();
static void ce_reset_work();
static void ce_reset_work(void) {
    Work_init_all();
    Texture_Init();
    load(0x2D);
    load(7);
    cs_c_edit_plt_editinit();
    cs_c_edit_loadinit_name();
    sel_item00_set();
    ce_work_set();
    cs_c_edit_plt_kage();
    cs_c_edit_plt_makage();
}

extern s8 mc_w[8];
void ce_save(void);
void ce_save(void) {
    s8 *temp_a0;
    s8 temp_v1;

    temp_a0 = &Sys->unk_000[6];
    temp_v1 = Sys->unk_000[6];
    switch (temp_v1) {
    case 0:
        Sys->unk_000[6] += 1;
        cs_c_edit_save_name();
        cs_c_edit_plt_save();
        memory_card_move_init();
        M2C_FIELD(Sys, s16 *, 8) = 0x20;
        screen_fade_set(-1, M2C_FIELD(Sys, s16 *, 8), 1);
        return;
    case 1:
        if (screen_fade_ck(temp_a0) == 0) {
            Sys->unk_000[6] += 1;
            color_edit_work.bytes[0xe] = 1;
            set_col_flag();
            return;
        }
        break;
    case 2:
        if (memory_card_move(0x21) != 0) {
            Sys->unk_000[6] += 1;
            M2C_FIELD(Sys, s16 *, 8) = 0x20;
            ce_reset_work();
            color_edit_work.bytes[0xe] = 0;
            if (mc_w[3] > 0) {
                color_edit_work.bytes[0xb] = 0;
                color_edit_work.bytes[0x9] = 0;
                color_edit_work.bytes[0xa] = 1;
            } else {
                ck_col_flag();
            }
            screen_fade_set(-1, M2C_FIELD(Sys, s16 *, 8), 0);
            return;
        }
        break;
    default:
        if (screen_fade_ck(temp_a0) == 0) {
            Sys->unk_000[6] = 0;
            Sys->unk_000[5] = 0;
            mes_window_ini();
        }
        break;
    }
}

extern s8 mc_w[8];
void ce_load(void);
void ce_load(void) {
    s8 *temp_a0;
    s8 temp_v1;

    temp_a0 = &Sys->unk_000[6];
    temp_v1 = Sys->unk_000[6];
    switch (temp_v1) {
    case 0:
        Sys->unk_000[6] += 1;
        memory_card_move_init(temp_a0);
        cs_c_edit_save_name();
        cs_c_edit_plt_save();
        M2C_FIELD(Sys, s16 *, 8) = 0x20;
        screen_fade_set(-1, M2C_FIELD(Sys, s16 *, 8), 1);
        return;
    case 1:
        if (screen_fade_ck(temp_a0) == 0) {
            Sys->unk_000[6] += 1;
            color_edit_work.bytes[0xe] = 1;
        }
        break;
    case 2:
        if (memory_card_move(0x20) != 0) {
            Sys->unk_000[6] += 1;
            color_edit_work.bytes[0xe] = 0;
            if (mc_w[3] > 0) {
                color_edit_work.bytes[0x9] = 0;
            }
            M2C_FIELD(Sys, s16 *, 8) = 0x20;
            ce_reset_work();
            screen_fade_set(-1, M2C_FIELD(Sys, s16 *, 8), 0);
            return;
        }
        break;
    default:
        if (screen_fade_ck(temp_a0) == 0) {
            Sys->unk_000[6] = 0;
            Sys->unk_000[5] = 0;
            mes_window_ini();
        }
        break;
    }
}

void ce_ccng(void);
void ce_ccng(void) {
    s32 s0;
    s32 sw;
    if (color_edit_work.bytes[9] == 0) {
        Sys->unk_000[4] = 7;
    } else {
        mes_window(0, 1);
        s0 = (u16)op_swdata();
        if (s0 != 0) {
            sw = s0 & 0xFFFF;
            if ((sw & 4) == 4) {
                color_edit_work.bytes[0xF] = (color_edit_work.bytes[0xF] + 1) % 2;
                cs_snd_cur2(0);
                return;
            } else if ((sw & 8) == 8) {
                color_edit_work.bytes[0xF] = (color_edit_work.bytes[0xF] + 1) % 2;
                cs_snd_cur2(0);
            } else if (joy_ok_ck_each(color_edit_work.bytes[0xC]) != 0) {
                cs_snd_ok(0);
                if (color_edit_work.bytes[0xF] == 1) {
                    Sys->unk_000[4] = 7;
                } else {
                    Sys->unk_000[5] = 0;
                }
                return;
            } else if (joy_cancel_ck_each(color_edit_work.bytes[0xC]) != 0) {
                cs_snd_can(0);
                Sys->unk_000[5] = 0;
                return;
            }
        }
    }
}

void ce_exit(void);
void ce_exit(void) {
    s8 old;
    s32 s0;
    s32 sw;
    s8 n;

    if (color_edit_work.bytes[9] == 0) {
        Sys->unk_000[4] += 1;
        Sys->unk_000[5] = 0;
        Sys->unk_000[6] = 0;
        return;
    }
    s0 = (u16)op_swdata();
    mes_window(1, 1);
    if (s0 != 0) {
        sw = s0 & 0xFFFF;
        old = color_edit_work.bytes[0xF];
        if ((sw & 4) == 4) {
            n = (old + 1) % 2;
            color_edit_work.bytes[0xF] = n;
        } else if ((sw & 8) == 8) {
            n = (old + 1) % 2;
            color_edit_work.bytes[0xF] = n;
        }
        if (old != color_edit_work.bytes[0xF]) {
            cs_snd_cur2(0);
            return;
        }
        if (joy_cancel_ck_each(color_edit_work.bytes[0xC]) != 0) {
            cs_snd_can(0);
            Sys->unk_000[5] = 0;
            return;
        }
        if (joy_ok_ck_each(color_edit_work.bytes[0xC]) != 0) {
            cs_snd_ok(0);
            if (color_edit_work.bytes[0xF] == 1) {
                Sys->unk_000[4] += 1;
                Sys->unk_000[5] = 0;
                Sys->unk_000[6] = 0;
                return;
            }
            Sys->unk_000[5] = 0;
        }
    }
}

extern u8 ColorRam[];
extern s32 RAM_FREE_WORK_START;
M2C_UNK cpsprpltset(s32, M2C_UNK, M2C_UNK);
extern u8 EditColor[];
static void cs_c_edit_plt_init(void) {
    struct { s8 p[0x8]; s8 v; } *fa_ColorRam_8;
    s32 temp_a0;
    s32 temp_s1;
    s8 var_a0;
    s8 temp_s2;
    s8 character;
    u8 *temp_v0;
    u16 *var_a1;

    temp_v0 = ColorRam + 0x10;
    ColorRam[8] = 1;
    temp_a0 = color_edit_work.bytes[0xc] * 0x5D0;
    character = *(&player_work->char_id + temp_a0);
    temp_s2 = *(&player_work->pal_id + temp_a0);
    if (temp_s2 < 8) {
        temp_s1 = (s32)((u8 *)RAM_FREE_WORK_START + 0x700000);
        cpsprpltset(temp_s1 + *(s32 *)temp_s1, 0, 2);
        cpsprpltset((s32)((u8 *)temp_s1 + *(s32 *)temp_s1 + (temp_s2 << 6)), 0, 1);
    } else {
        memcpy((s32 *) temp_v0, (u8 *)EditColor + ((s32)character << 5), 0x20);
    }
    var_a1 = (u16 *)(temp_v0 + 2);
    var_a0 = 1;
    while ((u32)var_a0 < 0x10U) {
        *var_a1 |= 0x8000;
        var_a0++;
        var_a1++;
    }
    cs_c_edit_plt_kage();
    cs_c_edit_plt_backup();
}

extern u8 ColorRam[];
extern u8 EditColor[];
static void cs_c_edit_plt_save(void) {
    s32 *temp_s0;

    memcpy((s32 *) (ColorRam + 0x100), temp_s0 = (void *) ((*(&player_work->char_id + (color_edit_work.bytes[0xc] * 0x5D0)) << 5) + (u8 *)EditColor), 0x20);
    memcpy(temp_s0, (s32 *) (ColorRam + 0x10), 0x20);
    cs_c_edit_plt_backup();
}

static void cs_c_edit_plt_editinit(void) {
    s32 temp_s0;
    s8 var_a0;
    s8 temp_s1;
    s8 temp_s3;
    u8 *temp_v1;
    u16 *var_a1;

    temp_s1 = player_work[color_edit_work.bytes[0xc]].char_id;
    temp_v1 = ColorRam + 0x10;
    temp_s0 = (s32)((u8 *)RAM_FREE_WORK_START + 0x700000);
    ColorRam[8] = 1;
    temp_s3 = player_work[color_edit_work.bytes[0xc]].pal_id;
    cpsprpltset(temp_s0 + *(s32 *)temp_s0, 0, 2);
    cpsprpltset((s32)((u8 *)temp_s0 + *(s32 *)temp_s0 + ((s8) temp_s3 << 6)), 0, 1);
    memcpy((s32 *) temp_v1, (u8 *)EditColor + ((s8) temp_s1 << 5), 0x20);
    var_a1 = (u16 *)(temp_v1 + 2);
    var_a0 = 1;
    while ((u32)var_a0 < 0x10U) {
        *var_a1 |= 0x8000;
        var_a0++;
        var_a1++;
    }
    cs_c_edit_plt_backup();
}

static M2C_UNK cs_c_edit_plt_kage(void) {
    s32 i;
    u16 *p;
    u32 c1;
    u32 c0;

    i = 1;
    ColorRam[0x68] = i;
    p = (u16 *)(ColorRam + 0x70) + 1;
    c1 = 0xFFFF;
    c0 = 0x8000;

    do {
        if (color_edit_work.bytes[4] == i) {
            *p = c1;
        } else {
            *p = c0;
        }
        i++;
        p++;
    } while (i < 16);
}

static void cs_c_edit_plt_defcol(void) {
    u8 *b; ColorRam[8] = 1; b = (u8 *)RAM_FREE_WORK_START + 0x700000; cpsprpltset((s32)(b + *(s32 *)b + (color_edit_work.bytes[5] << 6)), 0, 1);
}

extern u8 ColorRam[];
static void cs_c_edit_plt_makage(void);
static void cs_c_edit_plt_makage(void) {
    u16 *var_a1;
    s32 var_a2;
    u16 *temp_v1;
    u16 *var_a3;

    temp_v1 = (u16 *)(ColorRam + 0xA0);
    var_a2 = 1;
    var_a3 = temp_v1 + 1;
    ColorRam[0x98] = (u8)var_a2;
    do {
        var_a2 += 2;
        var_a3[0] = 0x8000U;
        var_a3[1] = 0x8000U;
        var_a3 += 2;
    } while (var_a2 < 0xE);
    if (var_a2 < 0x10) {
        var_a1 = temp_v1 + var_a2;
        do {
            var_a2 += 1;
            *var_a1 = 0x8000U;
            var_a1 += 1;
        } while (var_a2 < 0x10);
    }
}


extern u8 ColorRam[];
static void cs_c_edit_plt_backup(void) {
    memcpy(ColorRam + 0xD0, ColorRam + 0x10, 0x20);
}

static void cs_c_edit_plt_undo(void) {
    ColorRam[8] = 1;
    memcpy(ColorRam + 0x10, ColorRam + 0xD0, 0x20);
}

extern void (*cedit_work_jmp__611[])();
static void ce_work_move();
extern void (*ce_work_mov02_jmp__633[2])();
extern void (*ce_work_mov03_jmp__665[2])();
extern void (*ce_work_mov04_jmp__712[2])();
extern void (*ce_work_mov05_jmp__733[2])();
extern void (*ce_work_mov06_jmp__755[2])();
extern void (*ce_work_mov08_jmp__796[2])();
extern void (*ce_work_mov09_jmp__839[2])();
extern void (*omakeini_jmp_tbl__1177[])();
extern void (*omake_jmp_tbl__1194[])();
extern void (*omake_sub_mess_jmp_tbl__1545[])();
extern u8 model_work[];
extern u8 dc09_tbl_00[];
static void edit_player(void *arg0);
static s32 ce_work_set(void) {
    void ce_work_move();
    u8 *var_s0;
    void *var_v0;

    var_s0 = dc09_tbl_00;
loop_1:
    if (M2C_FIELD(var_s0, s16 *, 0) >= 0) {
        var_v0 = (void *) (Pull_work(0, 5, 0));
        if (var_v0 != 0) {
            M2C_FIELD(var_v0, void (**)(), 0x10) = ce_work_move;
            M2C_FIELD(var_v0, s8 *, 0x23) = (s8) M2C_FIELD(var_s0, s8 *, 2);
            M2C_FIELD(var_v0, s8 *, 0x20) = (s8) M2C_FIELD(var_s0, s8 *, 3);
            M2C_FIELD(var_v0, s32 *, 0x90) = (s32) M2C_FIELD(var_s0, s16 *, 0);
            M2C_FIELD(var_v0, s16 *, 0x88) = (s16) M2C_FIELD(var_s0, s16 *, 0);
            M2C_FIELD(var_v0, u8 **, 0x2C) = (u8 *) (model_work + 0x40);
            var_s0 += 4;
            M2C_FIELD(var_v0, s8 *, 2) = 1;
            goto loop_1;
        }
    } else {
        var_v0 = (void *) (Pull_work(0, 5, 1));
        if (var_v0 != 0) {
            M2C_FIELD(var_v0, M2C_UNK **, 0x10) = (void *)edit_player;
            M2C_FIELD(var_v0, s8 *, 0x20) = (s8) *(&player_work->char_id + (color_edit_work.bytes[0xc] * 0x5D0));
        }
    }
    return (s32) var_v0;
}

static void ce_work_move(void *arg0) {
    cedit_work_jmp__611[M2C_FIELD(arg0, s8 *, 0x20)]();
}

void ce_work_mov00(void) {

}

extern u8 shift_tbl[4];
void ce_work_mov01(void *arg0);
void ce_work_mov01(void *arg0) {
    u32 r, g, b;
    u16 c;

    M2C_FIELD(arg0, s32 *, 0x28) = 0x400;
    c = ((u16 *)(ColorRam + 0x10))[M2C_FIELD(arg0, s8 *, 0x23)];
    r = (c >> shift_tbl[0]) & 0x1F;
    g = (c >> shift_tbl[1]) & 0x1F;
    b = (c >> shift_tbl[2]) & 0x1F;
    M2C_FIELD(arg0, f32 *, 0x64) = 0.032258064f * (f32)r;
    M2C_FIELD(arg0, f32 *, 0x68) = 0.032258064f * (f32)g;
    M2C_FIELD(arg0, f32 *, 0x6C) = 0.032258064f * (f32)b;
}

void ce_work_mov02();
void ce_work_mov02(void *arg0) {
    ce_work_mov02_jmp__633[M2C_FIELD(arg0, s8 *, 4)]();
}

typedef struct { f32 x, y, z; } V3f_;
extern u8 shift_tbl[4];
extern V3f_ dc09_pos_01[];
void ce_work_mov02_00(PLW *w);
void ce_work_mov02_00(PLW *w) {
    void *arg0 = w;
    u32 v;
    s32 m;
    s32 r;

    M2C_FIELD(arg0, s8 *, 4) += 1;
    M2C_FIELD(arg0, s32 *, 0x28) = 0x401;
    *(V3f_ *)((u8 *)arg0 + 0x30) = dc09_pos_01[w->unk_023];
    M2C_FIELD(arg0, u8 *, 0x21) = w->unk_023 / 2;
    M2C_FIELD(arg0, f32 *, 0x6C) = 0.5f;
    M2C_FIELD(arg0, f32 *, 0x68) = 0.5f;
    M2C_FIELD(arg0, f32 *, 0x64) = 0.5f;
    v = (((u16 *)(ColorRam + 0x10))[color_edit_work.bytes[4]] >> shift_tbl[M2C_FIELD(arg0, u8 *, 0x21)]) & 0x1F;
    m = w->unk_023 % 2;
    if (m != 0) {
        r = (u16)v % 10;
    } else {
        r = (u16)v / 10;
    }
    M2C_FIELD(arg0, s16 *, 0x88) = M2C_FIELD(arg0, s32 *, 0x90) + r;
    M2C_FIELD(arg0, u8 **, 0x2C) = model_work + 0x40;
}

void ce_work_mov02_01(void *arg0);
void ce_work_mov02_01(void *arg0) {
    u32 v;
    s32 m;
    s32 r;

    if (Sys->unk_000[5] != 2) {
        M2C_FIELD(arg0, f32 *, 0x6C) = 0.5f;
        M2C_FIELD(arg0, f32 *, 0x68) = 0.5f;
        M2C_FIELD(arg0, f32 *, 0x64) = 0.5f;
        return;
    }
    M2C_FIELD(arg0, f32 *, 0x6C) = 1.0f;
    M2C_FIELD(arg0, f32 *, 0x68) = 1.0f;
    M2C_FIELD(arg0, f32 *, 0x64) = 1.0f;
    v = (((u16 *)(ColorRam + 0x10))[color_edit_work.bytes[4]] >> shift_tbl[M2C_FIELD(arg0, u8 *, 0x21)]) & 0x1F;
    m = M2C_FIELD(arg0, s8 *, 0x23) % 2;
    if (m != 0) {
        r = (u16)v % 10;
    } else {
        r = (u16)v / 10;
    }
    M2C_FIELD(arg0, s16 *, 0x88) = M2C_FIELD(arg0, s32 *, 0x90) + r;
    M2C_FIELD(arg0, u8 **, 0x2C) = model_work + 0x40;
}

void ce_work_mov03(void *arg0);
void ce_work_mov03(void *arg0) {
    ce_work_mov03_jmp__665[M2C_FIELD(arg0, s8 *, 0x23) / 16]();
}

void ce_work_mov03_00(PLW *arg0);
void ce_work_mov03_00(PLW *arg0) {
    struct pos3 { f32 x, y, z; };
    s32 idx;
    s8 st;
    s32 v;

    idx = arg0->unk_023 % 16;
    st = arg0->routine_0;
    switch (st) {
    case 0:
        arg0->routine_0 = st + 1;
        arg0->disp_flags |= 0x401;
        *(struct pos3 *)&arg0->pos3d_x = *(struct pos3 *)&dc09_pos_xx[1];
        /* fallthrough */
    case 1:
        if (color_edit_work.bytes[2] == idx) {
            v = 0x3F800000;
            arg0->color_b_bits = v;
            arg0->color_g_bits = v;
            arg0->color_r_bits = v;
        } else {
            v = 0x3F000000;
            arg0->color_b_bits = v;
            arg0->color_g_bits = v;
            arg0->color_r_bits = v;
        }
        break;
    }
}

void ce_work_mov03_01(PLW *arg0);
void ce_work_mov03_01(PLW *arg0) {
    struct col4 { f32 r, g, b, a; };
    struct pos3 { f32 x, y, z; };
    struct col4 col = { 1.0f, 1.0f, 0.19f, 0.0f };
    s32 idx;
    s8 st;

    idx = arg0->unk_023 % 16;
    st = arg0->routine_0;
    switch (st) {
    case 0:
        arg0->routine_0 = st + 1;
        arg0->disp_flags |= 0x421;
        *(struct col4 *)&arg0->alpha = col;
        *(struct pos3 *)&arg0->pos3d_x = *(struct pos3 *)&dc09_pos_xx[2];
        arg0->timer = 16;
        arg0->unk_070 = 1.0f / -arg0->timer;
        /* fallthrough */
    case 1:
        if (Sys->unk_000[5] == idx) {
            arg0->routine_0++;
            arg0->alpha = 1.0f;
            arg0->timer = 16;
            arg0->timer2 = 16;
            arg0->unk_070 = 1.0f / -arg0->timer;
        } else {
            if (--arg0->timer <= 0) {
                arg0->timer = 16;
                arg0->unk_070 = -1.0f * (f32)arg0->unk_070;
            }
            arg0->alpha = arg0->alpha + arg0->unk_070;
            if (color_edit_work.bytes[2] == idx) {
                arg0->disp_on = 1;
            } else {
                arg0->disp_on = 0;
            }
        }
        break;
    case 2:
        if (--arg0->timer2 <= 0) {
            arg0->routine_0++;
            arg0->disp_on = 1;
        } else if (Sys->unk_000[5] != idx) {
            arg0->routine_0--;
            arg0->disp_on = 1;
        } else {
            arg0->disp_on = (arg0->timer2 / 2) % 2;
        }
        break;
    case 3:
        if (Sys->unk_000[5] != idx) {
            arg0->routine_0 = 1;
        }
        break;
    }
}

void ce_work_mov04();
void ce_work_mov04(void *arg0) {
    ce_work_mov04_jmp__712[M2C_FIELD(arg0, s8 *, 4)]();
}

void ce_work_mov04_01(PLW *arg0);
extern struct { f32 x, y, z; } dc09_pos_02[];
extern struct { f32 x, y, z; } dc09_scl_02[];
void ce_work_mov04_00(PLW *arg0);
void ce_work_mov04_00(PLW *arg0) {
    struct pos3 { f32 x, y, z; };
    arg0->routine_0 += 1;
    arg0->disp_flags = 0x411;
    *(struct pos3 *)&arg0->pos3d_x = *(struct pos3 *)&dc09_pos_02[arg0->unk_023];
    *(struct pos3 *)&arg0->scale_x = *(struct pos3 *)&dc09_scl_02[0];
    ce_work_mov04_01(arg0);
}

void ce_work_mov04_01(PLW *arg0) {
    s8 v = color_edit_work.bytes[7];
    u32 c;

    if ((v == 1 && arg0->unk_023 == color_edit_work.bytes[6]) || v == 2) {
        arg0->color_b = 1.0f;
        arg0->color_g = 1.0f;
        arg0->color_r = 1.0f;
    } else {
        arg0->color_b = 0.5f;
        arg0->color_g = 0.5f;
        arg0->color_r = 0.5f;
    }
    c = (((u16 *)(ColorRam + 0x10))[color_edit_work.bytes[4]] >> shift_tbl[arg0->unk_023]) & 0x1F;
    arg0->scale_y = dc09_scl_02[1].y * (f32)c;
}

void ce_work_mov05();
void ce_work_mov05(void *arg0) {
    ce_work_mov05_jmp__733[M2C_FIELD(arg0, s8 *, 4)]();
}

void ce_work_mov05_00();
void ce_work_mov05_00(void *arg0) {
    M2C_FIELD(arg0, s8 *, 4) = (s8) (M2C_FIELD(arg0, s8 *, 4) + 1);
    M2C_FIELD(arg0, s32 *, 0x28) = 0x400;
    M2C_FIELD(arg0, s32 *, 0x6C) = 0x3F000000;
    M2C_FIELD(arg0, s32 *, 0x68) = 0x3F000000;
    M2C_FIELD(arg0, s32 *, 0x64) = 0x3F000000;
}

void ce_work_mov05_01(void *arg0);
void ce_work_mov05_01(void *arg0) {
    s32 v = color_edit_work.bytes[7];

    if (v == 0) {
        M2C_FIELD(arg0, s32 *, 0x6C) = 0x3F000000;
        M2C_FIELD(arg0, s32 *, 0x68) = 0x3F000000;
        M2C_FIELD(arg0, s32 *, 0x64) = 0x3F000000;
    } else if (((s8) v == 1 && M2C_FIELD(arg0, s8 *, 0x23) == color_edit_work.bytes[6]) || (s8) v == 2) {
        M2C_FIELD(arg0, s32 *, 0x6C) = 0x3F800000;
        M2C_FIELD(arg0, s32 *, 0x68) = 0x3F800000;
        M2C_FIELD(arg0, s32 *, 0x64) = 0x3F800000;
    } else {
        M2C_FIELD(arg0, s32 *, 0x6C) = 0x3F000000;
        M2C_FIELD(arg0, s32 *, 0x68) = 0x3F000000;
        M2C_FIELD(arg0, s32 *, 0x64) = 0x3F000000;
    }
}

void ce_work_mov06();
void ce_work_mov06(void *arg0) {
    ce_work_mov06_jmp__755[M2C_FIELD(arg0, s8 *, 4)]();
}

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f_ce;
struct sample_vec3 { f32 x,y,z; };
extern u8 dc09_pos_00[];
void ce_work_mov06_00(void *arg0);
void ce_work_mov06_00(void *arg0) {
    s8 *p = (s8 *)arg0;
    Vec3f_ce *src;

    p[4] = (s8)(p[4] + 1);
    *(s32 *)(p + 0x28) = 1;
    src = (Vec3f_ce *)(dc09_pos_00 + color_edit_work.bytes[4] * 0xC);
    *(Vec3f_ce *)(p + 0x30) = *src;
    p[2] = 0;
    if (p[0x23] != 0) {
        *(s32 *)(p + 0x28) = *(s32 *)(p + 0x28) | 0x400;
        *(s32 *)(p + 0x64) = 0;
        *(s32 *)(p + 0x68) = 0;
        *(s32 *)(p + 0x6C) = 0x3F800000;
    }
}

void ce_work_mov06_01(void *arg0);
void ce_work_mov06_01(void *arg0) {
    s8 *p = (s8 *)arg0;

    if (Sys->unk_000[5] != 2) {
        p[2] = 0;
        return;
    }
    if (p[0x23] == 0) {
        p[2] = 1;
        *(Vec3f_ce *)(p + 0x30) = *(Vec3f_ce *)(dc09_pos_00 + color_edit_work.bytes[4] * 0xC);
        return;
    }
    if (color_edit_work.bytes[8] != 0) {
        *(Vec3f_ce *)(p + 0x30) = *(Vec3f_ce *)(dc09_pos_00 + color_edit_work.bytes[8] * 0xC);
        ((Vec3f_ce *)(p + 0x30))->z = ((Vec3f_ce *)(p + 0x30))->z - 0.2f;
        *(s16 *)(p + 0x1C) += 1;
        p[2] = 1;
        if ((*(s16 *)(p + 0x1C) / 30) % 2 != 0) {
            *(s32 *)(p + 0x64) = 0x3F4CCCCD;
            *(s32 *)(p + 0x68) = 0x3F4CCCCD;
            return;
        } else {
            *(s32 *)(p + 0x64) = 0x3F000000;
            *(s32 *)(p + 0x68) = 0x3F000000;
            return;
        }
    }
    *(s16 *)(p + 0x1C) = 0;
    p[2] = 0;
}

void ce_work_mov07(void *arg0);
void ce_work_mov07(void *arg0) {

    M2C_FIELD(arg0, s32 *, 0x28) = 0x400;
    if (Sys->unk_000[5] == 2) {
        M2C_FIELD(arg0, s32 *, 0x6C) = 0x3F800000;
        M2C_FIELD(arg0, s32 *, 0x68) = 0x3F800000;
        M2C_FIELD(arg0, s32 *, 0x64) = 0x3F800000;
    } else {
        M2C_FIELD(arg0, s32 *, 0x6C) = 0x3F000000;
        M2C_FIELD(arg0, s32 *, 0x68) = 0x3F000000;
        M2C_FIELD(arg0, s32 *, 0x64) = 0x3F000000;
    }
}

void ce_work_mov08();
void ce_work_mov08(void *arg0) {
    ce_work_mov08_jmp__796[M2C_FIELD(arg0, s8 *, 4)]();
}

struct batch_v3 { f32 x,y,z; };
extern u8 dc09_pos_03[];
void ce_work_mov08_00(void *arg0);
void ce_work_mov08_00(void *arg0) {
    f32 *temp_a1;
    f32 *temp_a1_2;
    s8 *b = (s8 *)arg0;

    b[4] = (s8) (b[4] + 1);
    if (b[0x23] == 0) {
        *(s32 *)(b + 0x28) = 0x401;
        temp_a1 = (f32 *)((u8 *)dc09_pos_03 + (color_edit_work.bytes[0x3] * 0xC));
        *(struct batch_v3 *)(b + 0x30) = *(struct batch_v3 *)temp_a1;
        *(s32 *)(b + 0x6C) = 0x3F800000;
        *(s32 *)(b + 0x68) = 0x3F800000;
        *(s32 *)(b + 0x64) = 0x3F800000;
        b[0x21] = (s8) color_edit_work.bytes[0x3];
        return;
    }
    *(s32 *)(b + 0x28) = 0x401;
    temp_a1_2 = (f32 *)((struct batch_v3 *)&dc09_pos_03[0x54] + b[0x23]);
    *(struct batch_v3 *)(b + 0x30) = *(struct batch_v3 *)temp_a1_2;
    *(s32 *)(b + 0x6C) = 0x3F000000;
    *(s32 *)(b + 0x68) = 0x3F000000;
    *(s32 *)(b + 0x64) = 0x3F000000;
}

void ce_work_mov08_01(void *arg0) {
    ce_work_mov08_01_jmp__808[M2C_FIELD(arg0, s8 *, 0x23)]();
}

struct copy_vec3 { f32 x,y,z; };
void ce_work_mov08_01_00(void *arg0);
void ce_work_mov08_01_00(void *arg0) {
    f32 *src;
    f32 *dst;

    if (Sys->unk_000[5] != 1) {
        M2C_FIELD(arg0, s8 *, 2) = 0;
        M2C_FIELD(arg0, s16 *, 0x1C) = 0;
        return;
    }
    if (M2C_FIELD(arg0, u8 *, 0x21) != color_edit_work.bytes[0x3]) {
        M2C_FIELD(arg0, s16 *, 0x1C) = 0;
        ((PLW *)arg0)->unk_021 = (u8) color_edit_work.bytes[0x3];
    }
    M2C_FIELD(arg0, s16 *, 0x1C) = (s16) (M2C_FIELD(arg0, s16 *, 0x1C) + 1);
    src = (f32 *)(dc09_pos_03 + (color_edit_work.bytes[0x3] * 0xC));
    dst = (f32 *)((u8 *)arg0 + 0x30);
    *(struct copy_vec3 *)dst = *(struct copy_vec3 *)src;
    if (((s32) (M2C_FIELD(arg0, s16 *, 0x1C) / 30) % 2) == 0) {
        M2C_FIELD(arg0, s8 *, 2) = 1;
        return;
    }
    M2C_FIELD(arg0, s8 *, 2) = 0;
}

void ce_work_mov08_01_01(void *arg0);
void ce_work_mov08_01_01(void *arg0) {
    if (Sys->unk_000[5] != 1) {
        M2C_FIELD(arg0, s32 *, 0x6C) = 0x3F000000;
        M2C_FIELD(arg0, s32 *, 0x68) = 0x3F000000;
        M2C_FIELD(arg0, s32 *, 0x64) = 0x3F000000;
    } else {
        M2C_FIELD(arg0, s32 *, 0x6C) = 0x3F800000;
        M2C_FIELD(arg0, s32 *, 0x68) = 0x3F800000;
        M2C_FIELD(arg0, s32 *, 0x64) = 0x3F800000;
    }
}

void ce_work_mov08_01_02();
void ce_work_mov08_01_02(void *arg0) {
    s32 var_v1;

    var_v1 = 0x3F800000;
    if (color_edit_work.bytes[0x2] != 1) {
        var_v1 = 0x3F000000;
        M2C_FIELD(arg0, s32 *, 0x6C) = 0x3F000000;
        M2C_FIELD(arg0, s32 *, 0x68) = 0x3F000000;
        M2C_FIELD(arg0, s32 *, 0x64) = var_v1;
    } else {
        M2C_FIELD(arg0, s32 *, 0x6C) = 0x3F800000;
        M2C_FIELD(arg0, s32 *, 0x68) = 0x3F800000;
        M2C_FIELD(arg0, s32 *, 0x64) = var_v1;
    }
}

void ce_work_mov09(void *arg0);
void ce_work_mov09(void *arg0) {
    ce_work_mov09_jmp__839[*(volatile s8 *)((u8 *)arg0 + 0x23)](arg0);
    M2C_FIELD(arg0, s32 *, 0x28) = 0x400;
}

void ce_work_mov09_00(void *arg0);
void ce_work_mov09_00(void *arg0) {
    if (Sys->unk_000[5] == 2) {
        M2C_FIELD(arg0, s32 *, 0x6C) = 0x3F800000;
        M2C_FIELD(arg0, s32 *, 0x68) = 0x3F800000;
        M2C_FIELD(arg0, s32 *, 0x64) = 0x3F800000;
    } else {
        M2C_FIELD(arg0, s32 *, 0x6C) = 0x3F000000;
        M2C_FIELD(arg0, s32 *, 0x68) = 0x3F000000;
        M2C_FIELD(arg0, s32 *, 0x64) = 0x3F000000;
    }
}

void ce_work_mov09_01(void *arg0);
void ce_work_mov09_01(void *arg0) {
    struct { s8 p[0x64]; f32 v[3]; } *q = arg0;
    u32 a, b, c;
    u16 v;

    v = ((u16 *)(ColorRam + 0x10))[color_edit_work.bytes[4]];
    a = ((s32)v >> shift_tbl[0]) & 0x1F;
    b = ((s32)v >> shift_tbl[1]) & 0x1F;
    c = ((s32)v >> shift_tbl[2]) & 0x1F;
    q->v[0] = 0.032258064f * (f32)a;
    q->v[1] = 0.032258064f * (f32)b;
    q->v[2] = 0.032258064f * (f32)c;
    if (Sys->unk_000[5] != 2) {
        q->v[0] *= 0.5f;
        q->v[1] *= 0.5f;
        q->v[2] *= 0.5f;
    }
}

void arrow_flash_move2(PLW *, s8);
void ce_work_mov0a(PLW *arg0);
void ce_work_mov0a(PLW *arg0) {
    struct pos3 { f32 x, y, z; };
    s32 row;
    s8 col;
    u16 sw;

    row = (s8)(arg0->unk_023 / 2);
    col = arg0->unk_023 % 2;
    if (arg0->routine_0 == 0) {
        arg0->routine_0 += 1;
        arg0->disp_flags |= 0x21;
        arg0->routine_1 = 0;
        arg0->pos3d_x = arg0->pos3d_y = arg0->pos3d_z = 0.0f;
        *(struct pos3 *)&arg0->unk_054 = *(struct pos3 *)&arg0->pos3d_x;
        arg0->alpha = 1.0f;
        arg0->color_r = arg0->color_g = arg0->color_b = 1.0f;
        arg0->disp_on = 0;
    }
    if (Sys->unk_000[5] != 3) {
        arg0->disp_on = 0;
        arg0->step = 1;
        arrow_flash_move2(arg0, col);
        return;
    }
    arg0->disp_on = 1;
    if (row != 0) {
        arg0->pos3d_z = -0.01f;
        sw = *player_work[color_edit_work.bytes[0xC]].psw_src;
        if (((sw & 4) && col == 0) || ((sw & 8) && col == 1)) {
            arg0->step = 0;
        } else {
            arg0->step = 1;
        }
        arrow_flash_move2(arg0, col);
    }
}

void ce_work_mov0b(PLW *arg0);
void ce_work_mov0b(PLW *arg0) {
    u16 temp;

    temp = **(&player_work->lever_src - 1 + (color_edit_work.bytes[0xC] * 0x174)) & 0xC;
    arg0->disp_on = 0;
    if (Sys->unk_000[5] == 2) {
        if (temp == 4 && arg0->unk_023 == 0) {
            arg0->disp_on = 1;
        } else if (temp == 8 && arg0->unk_023 == 1) {
            arg0->disp_on = 1;
        }
    }
}

extern s8 item_etc_posno[8];
void ce_work_mov0c(PLW *arg0);
void ce_work_mov0c(PLW *arg0) {
    struct pos3 { f32 x, y, z; };
    if (arg0->routine_0 == 0) {
        arg0->disp_flags |= 1;
        *(struct pos3 *)&arg0->pos3d_x = *(struct pos3 *)&dc09_pos_xx[item_etc_posno[arg0->unk_023]];
        arg0->disp_on = 1;
    }
    if (arg0->unk_023 == 1) {
        arg0->disp_flags |= 0x400;
        arg0->color_b_bits = 0x3F000000;
        arg0->color_g_bits = 0x3F000000;
        arg0->color_r_bits = 0x3F000000;
        if (color_edit_work.bytes[7] != 0) {
            arg0->color_b_bits = 0x3F800000;
            arg0->color_g_bits = 0x3F800000;
            arg0->color_r_bits = 0x3F800000;
        }
    }
}

void ce_work_mov0d(PLW *arg0);
void ce_work_mov0d(PLW *arg0) {
    struct pos3 { f32 x, y, z; };
    s8 st;
    s32 v;
    s32 w;

    st = arg0->routine_0;
    if (st == 0) {
        arg0->routine_0 = st + 1;
        arg0->disp_flags |= 0x411;
        *(struct pos3 *)&arg0->pos3d_x = *(struct pos3 *)(dc09_pos_00 + arg0->unk_023 * 0xC);
        arg0->pos3d_z = arg0->pos3d_z - (0.2f + 0.01f * (f32)arg0->unk_023);
        arg0->color_r_bits = 0x41000000;
        arg0->color_g_bits = 0x3F800000;
        arg0->color_b_bits = 0x41000000;
        arg0->scale_x_bits = 0x3F333333;
        arg0->scale_y_bits = 0x3F266666;
        arg0->scale_z_bits = 0x3F800000;
        arg0->timer = 0;
        arg0->disp_on = 0;
    }
    arg0->timer += 1;
    arg0->disp_on = 0;
    if ((w = color_edit_work.fields.unk1c) != 0 && ((s16)w & (1 << arg0->unk_023))) {
        if ((arg0->timer / 30) % 2 != 0) {
            v = 0x3F4CCCCD;
            arg0->color_r_bits = v;
            arg0->color_b_bits = v;
        } else {
            v = 0x3F000000;
            arg0->color_r_bits = v;
            arg0->color_b_bits = v;
        }
        arg0->disp_on = 1;
    }
}

static void edit_player(void *arg0) {
    s8 *p = (s8 *)arg0;
    s8 t;

    if (p[4] == 0) {
        p[2] = 1;
        *(s32 *)(p + 0x28) = 0x8000;
        t = p[0x20];
        if (t == 8 || (u32)(t - 0x2A) <= 1U || t == 0x27) {
            *(s16 *)(p + 0x88) = 1;
        } else {
            *(s16 *)(p + 0x88) = 0;
        }
        p[4] = p[4] + 1;
        *(s32 *)(p + 0x38) = 0x41400000;
    }
}

extern f32 anon_950;
static u16 edit_sp_set_00(u16 arg0);
static u16 edit_sp_set_00(u16 arg0) {
    u8 v[4];
    union { f32 f; u8 b[4]; } sh;
    s16 i;
    u16 r;
    u16 avg;

    *(f32 *)&sh = anon_950;
    for (i = 0; i < 3; i++) {
        v[i] = (arg0 >> sh.b[i]) & 0x1F;
    }
    r = 0x8000;
    avg = (v[0] + v[1] + v[2]) / 3;
    for (i = 0; i < 3; i++) {
        r |= (u16)(avg << sh.b[i]);
    }
    return r;
}

extern f32 anon_973;
static u16 edit_sp_set_01(u16 arg0);
static u16 edit_sp_set_01(u16 arg0) {
    u8 v[4];
    union { f32 f; u8 b[4]; } sh;
    s16 i;
    u16 r;

    *(f32 *)&sh = anon_973;
    r = 0x8000;
    for (i = 0; i < 3; i++) {
        v[i] = (arg0 >> sh.b[i]) & 0x1F;
        r |= (u16)((u8)(0x1F - v[i]) << sh.b[i]);
    }
    return r;
}

extern u8 PlayerName[];
extern u8 player_name_init_tbl[];
static void cs_c_edit_init_name(void) {
    s32 temp_a0;
    s8 temp_v1;

    temp_a0 = color_edit_work.bytes[0xC] * 0x5D0;
    temp_v1 = *(&player_work->char_id + temp_a0);
    if (*(&player_work->pal_id + temp_a0) < 8) {
        memcpy((s32 *) (color_edit_work.bytes + 0x10), (u8 *)player_name_init_tbl + ((s8) temp_v1 * 8), 8);
        return;
    }
    memcpy((s32 *) (color_edit_work.bytes + 0x10), (u8 *)PlayerName + ((s8) temp_v1 * 8), 8);
}

static void cs_c_edit_loadinit_name(void) {
    memcpy((s32 *) (color_edit_work.bytes + 0x10), (u8 *)PlayerName + (*(&player_work->char_id + (color_edit_work.bytes[0xc] * 0x5D0)) * 8), 8);
}

static void cs_c_edit_save_name(void) {
    memcpy(PlayerName + (*(&player_work->char_id + (color_edit_work.bytes[0xc] * 0x5D0)) * 8), color_edit_work.bytes + 0x10, 8);
}

static void cs_c_edit_def_name(void) {
    memcpy((s32 *) (color_edit_work.bytes + 0x10), (u8 *)player_name_init_tbl + (*(&player_work->char_id + (color_edit_work.bytes[0xc] * 0x5D0)) * 8), 8);
}

extern s32 GTrPrint(s32, s32, s32, const char *, ...);
void no2codeOne(s32 arg0, s8 *arg1);
extern char anon_1018[];
static M2C_UNK cs_c_edit_draw_name(s8 arg0) {
    s8 buf[4];
    s32 col;
    s16 i;

    if (Sys->unk_000[5] == 1) {
        col = 0x10;
    } else {
        col = 0x13;
    }
    for (i = 0; i < 8; i++) {
        no2codeOne(color_edit_work.bytes[0x10 + i], buf);
        GTrPrint((s16)(i * 0x10 + 0x114), 0x159, col, anon_1018, buf);
    }
}

extern M2C_UNK ColPlayer;
static void set_col_flag(void) {
    s8 c;
    s8 row;
    s8 bit;
    s32 off;
    void *s;

    c = player_work[color_edit_work.bytes[0xc]].char_id;
    row = c / 32;
    bit = c % 32;
    if (!(((s32 *)&ColPlayer)[row] & (1 << bit))) {
        color_edit_work.bytes[0xb] = 1;
    }
    ((s32 *)&ColPlayer)[row] |= 1 << bit;
    off = row * 4;
    s = (void *)(off + (s32)Sys);
    M2C_FIELD(s, s32 *, 0x16C) = (s32) (M2C_FIELD(s, s32 *, 0x16C) | (1 << bit));
}

extern M2C_UNK ColPlayer;
static void ck_col_flag(void) {
    s32 *temp_v1_2;
    s32 temp_a0;
    s32 temp_a1;
    s8 temp_v1;
    s8 row;
    s8 bit;
    void *temp_v1_3;

    temp_v1 = *(&player_work->char_id + (color_edit_work.bytes[0xc] * 0x5D0));
    row = temp_v1 / 32;
    bit = temp_v1 % 32;
    if (color_edit_work.bytes[0xb] != 0) {
        temp_a1 = row * 4;
        temp_a0 = ~(1 << bit);
        temp_v1_2 = (s32 *)((u8 *)&ColPlayer + temp_a1);
        *temp_v1_2 &= temp_a0;
        temp_v1_3 = (void *)(temp_a1 + (s32)Sys);
        M2C_FIELD(temp_v1_3, s32 *, 0x16C) = (s32) (M2C_FIELD(temp_v1_3, s32 *, 0x16C) & temp_a0);
    }
    color_edit_work.bytes[0xb] = 0;
    memcpy((u8 *)EditColor + (color_edit_work.bytes[0xd] << 5), (s32 *) (ColorRam + 0x100), 0x20);
}

static void mes_window_sub(f32 arg0, f32 arg1, f32 arg2, s32 arg3, f32 arg4, f32 arg5);
void nfSetColor(s32);
extern s8 ce_mes_num_tbl[8];
extern char **ce_mes_tbl[];

void mes_window(s8 arg0, s32 arg1) {
    void mes_yesno_put(f32);
    void nfDisp(f32, f32, f32, char *);
    f32 y;
    s8 i;
    s8 n;
    f32 h;
    f32 x0;
    f32 x;
    f32 y0;

    n = ce_mes_num_tbl[arg0];
    x0 = x = 120.0f;
    y0 = y = 200.0f;
    nfSetColor(0);
    for (i = 0; i < n; i++) {
        nfDisp(x, y, 2.0f, ce_mes_tbl[arg0][i]);
        if (arg0 == 3) {
            if (i == 2) {
                nfSetColor(5);
                nfDisp(x, y, 2.0f, ce_mes_tbl[arg0][n]);
                nfSetColor(0);
            }
        }
        y = 20.0f + y;
    }
    h = 20.0f * n;
    if (arg1 != 0) {
        mes_yesno_put(20.0f + y);
        h = 40.0f + h;
    }
    mes_window_sub(x0 - 6.0f, y0 - 6.0f, 11.0f, 0xFF000000, 412.0f, 12.0f + h);
    mes_window_sub(x0 - 8.0f, y0 - 8.0f, 11.1f, -1, 416.0f, 16.0f + h);
}

#include "common.h"
#include "plw.h"
#include "m2c.h"
extern char anon_1120[];
extern const char *ce_yesno_tbl[2];

void mes_yesno_put(f32 arg0) {
    s32 col[2] = {0x11, 0x11};
    s32 i;
    s32 fptosi(f32);
    f32 x;
    f32 y;

    if (color_edit_work.bytes[0xF] == 0) {
        col[0] = 0x14;
    } else {
        col[1] = 0x14;
    }
    GTrPrint(fptosi((x = 320.0f) - 5.0f), fptosi(arg0), 0x10, anon_1120);
    x = (y = 320.0f) - 60.0f;
    for (i = 0; i < 2; i++) {
        GTrPrint(fptosi(10.0f + (x + (f32)(i * 60))), fptosi(arg0), col[i], ce_yesno_tbl[i]);
    }
}


M2C_UNK cpBeta(f32 *);
static void mes_window_sub(f32 arg0, f32 arg1, f32 arg2, s32 arg3, f32 arg4, f32 arg5);
static void mes_window_sub(f32 arg0, f32 arg1, f32 arg2, s32 arg3, f32 arg4, f32 arg5) {
    union {
        f32 f[12];
        s32 i[12];
    } u;

    u.f[0] = arg0;
    u.f[1] = arg1;
    u.f[6] = arg0 + arg4;
    u.f[7] = arg1 + arg5;
    u.f[8] = arg2;
    u.f[2] = arg2;
    u.i[11] = arg3;
    u.i[5] = arg3;
    cpBeta(u.f);
}

static void mes_window_ini(void) {
    nfInit(0);
}

static void omake_menu_ini(void);
static void omakeram_set();
static void omakeram_set();
static void omake_init(void) {
    omakeram_set();
    *(s16 *)((s8 *)Sys + 0xA) = 0;
    color_edit_work.bytes[0x8] = 0;
    color_edit_work.bytes[0x6] = 0;
    color_edit_work.bytes[0x18] = 0;
    color_edit_work.bytes[0x19] = 0;
    color_edit_work.bytes[0x1A] = 0;
    color_edit_work.bytes[0x1B] = 0;
    color_edit_work.fields.unk1c = 0;
    color_edit_work.bytes[0x1E] = color_edit_work.bytes[0x9];
    omake_menu_ini();
}

static void omake_exit_set(void);
static void omake_set();
void omake_window(void);
void omake_select(void);
void omake_select(void) {
    s32 temp_a0;
    s32 temp_s0;

    omake_window();
    temp_a0 = (u16) op_swdata();
    if (temp_a0 != 0) {
        if (M2C_FIELD(Sys, s16 *, 0xA) == 0) {
            temp_s0 = temp_a0 & 0xFFFF;
            if ((temp_s0 & 1) == 1) {
                cs_snd_cur(0);
                color_edit_work.bytes[24] = (s8) ((s32) (color_edit_work.bytes[24] + 8) % 9);
                omake_menu_ini();
            } else if ((temp_s0 & 2) == 2) {
                cs_snd_cur(0);
                color_edit_work.bytes[24] = (s8) ((s32) (color_edit_work.bytes[24] + 1) % 9);
                omake_menu_ini();
            }
            if (joy_cancel_ck_each(color_edit_work.bytes[12]) != 0) {
                if (color_edit_work.bytes[24] != 8) {
                    cs_snd_can(0);
                    color_edit_work.bytes[24] = 8;
                    omake_menu_ini();
                }
                goto block_16;
            }
            if (joy_ok_ck_each((s32) color_edit_work.bytes[12]) != 0) {
                if (color_edit_work.bytes[24] == 8) {
                    cs_snd_ok(0);
                    cs_c_edit_plt_backup();
                    omake_exit_set();
                    Sys->unk_000[6] = 0;
                    return;
                }
                goto block_14;
            }
block_14:
            if ((0x8000 & temp_s0) == 0x8000) {
                cs_snd_ok(0);
                cs_c_edit_plt_backup();
                omake_exit_set();
                Sys->unk_000[6] = 0;
                return;
            }
            goto block_16;
        }
block_16:
        if (color_edit_work.bytes[24] != 8) {
            omake_set(color_edit_work.bytes[24]);
        }
    }
}

static void omake_exit_set(void) {
    color_edit_work.fields.unk0[8] = 0;
    color_edit_work.fields.unk0[6] = 0;
    color_edit_work.fields.unk1c = 0;
    color_edit_work.fields.unk0[0xf] = 0;
    M2C_FIELD(Sys, s16 *, 0xa) = 0;
}


static void omake_menu_ini(void) {
    omakeini_jmp_tbl__1177[color_edit_work.bytes[0x18]]();
    omakeram_set();
}

void omake_set00ini(void) {
    color_edit_work.bytes[15] = (s8) color_edit_work.bytes[13];
}

void omake_set05ini();
void omake_set05ini(void) {
    color_edit_work.bytes[0xf] = 0;
    color_edit_work.bytes[0x6] = 0;
    color_edit_work.bytes[0x1b] = 0;
    color_edit_work.bytes[0x1a] = 0;
    color_edit_work.bytes[0x19] = 0;
}

void omake_setxxini(void) {
    color_edit_work.bytes[15] = 0;
}

static void omake_set(void) {
    omake_jmp_tbl__1194[color_edit_work.bytes[0x18]]();
}

void omake_set00(void);
void omake_set00(void) {
    u16 sw;
    s32 c;
    s32 old;
    u8 *flags;
    s32 idx;
    u8 *p;

    sw = (u16)((s16)op_swdata() & 0xC);
    if (sw != 0) {
        old = color_edit_work.bytes[0xF];
        c = old;
        if ((u16)sw & 4) {
            color_edit_work.bytes[0xF] = ((s8)c + 0x2F) % 48;
            flags = (u8 *)Sys + 0x164;
            c = color_edit_work.bytes[0xF];
            idx = c / 32;
            p = flags + idx * 4;
            if (!(*(s32 *)p & (1 << (c % 32)))) {
                color_edit_work.bytes[0xF] = (c + 0x2F) % 48;
                c = color_edit_work.bytes[0xF];
                idx = c / 32;
                p = flags + idx * 4;
                if (!(*(s32 *)p & (1 << (c % 32)))) {
                    color_edit_work.bytes[0xF] = (c + 0x2F) % 48;
                }
            }
            cs_snd_cur2(0);
        } else {
            color_edit_work.bytes[0xF] = ((s8)c + 1) % 48;
            flags = (u8 *)Sys + 0x164;
            c = color_edit_work.bytes[0xF];
            idx = c / 32;
            p = flags + idx * 4;
            if (!(*(s32 *)p & (1 << (c % 32)))) {
                color_edit_work.bytes[0xF] = (c + 1) % 48;
                c = color_edit_work.bytes[0xF];
                idx = c / 32;
                p = flags + idx * 4;
                if (!(*(s32 *)p & (1 << (c % 32)))) {
                    color_edit_work.bytes[0xF] = (c + 1) % 48;
                }
            }
            cs_snd_cur2(0);
        }
        if ((s8)old != color_edit_work.bytes[0xF]) {
            memcpy((void *)&color_edit_work.bytes[0x10], &PlayerName[color_edit_work.bytes[0xF] * 8], 8);
            color_edit_work.bytes[9] = color_edit_work.bytes[9] | 2;
        }
    }
}

void omake_set01(void);
void omake_set01(void) {
    u16 sw;
    s32 c;
    s32 old;
    u8 *flags;
    s32 idx;
    u8 *p;

    sw = (u16)((s16)op_swdata() & 0xC);
    if (sw != 0) {
        old = color_edit_work.bytes[0xF];
        c = old;
        if ((u16)sw & 4) {
            color_edit_work.bytes[0xF] = ((s8)c + 0x2F) % 48;
            flags = (u8 *)Sys + 0x164;
            c = color_edit_work.bytes[0xF];
            idx = c / 32;
            p = flags + idx * 4;
            if (!(*(s32 *)p & (1 << (c % 32)))) {
                color_edit_work.bytes[0xF] = (c + 0x2F) % 48;
                c = color_edit_work.bytes[0xF];
                idx = c / 32;
                p = flags + idx * 4;
                if (!(*(s32 *)p & (1 << (c % 32)))) {
                    color_edit_work.bytes[0xF] = (c + 0x2F) % 48;
                }
            }
            cs_snd_cur2(0);
        } else {
            color_edit_work.bytes[0xF] = ((s8)c + 1) % 48;
            flags = (u8 *)Sys + 0x164;
            c = color_edit_work.bytes[0xF];
            idx = c / 32;
            p = flags + idx * 4;
            if (!(*(s32 *)p & (1 << (c % 32)))) {
                color_edit_work.bytes[0xF] = (c + 1) % 48;
                c = color_edit_work.bytes[0xF];
                idx = c / 32;
                p = flags + idx * 4;
                if (!(*(s32 *)p & (1 << (c % 32)))) {
                    color_edit_work.bytes[0xF] = (c + 1) % 48;
                }
            }
            cs_snd_cur2(0);
        }
        if ((s8)old != color_edit_work.bytes[0xF]) {
            ColorRam[8] = 1;
            if (color_edit_work.bytes[0xD] == color_edit_work.bytes[0xF]) {
                memcpy((s32 *) (ColorRam + 0x10), (s32 *) (ColorRam + 0x100), 0x20);
                return;
            }
            memcpy((s32 *) (ColorRam + 0x10), &EditColor[color_edit_work.bytes[0xF] << 5], 0x20);
            color_edit_work.bytes[9] = color_edit_work.bytes[9] | 1;
        }
    }
}

void omake_set02(void);
void omake_set02(void);
void omake_set02(void) {
    u16 sw;
    s32 i;
    u16 *p;
    s32 m;

    sw = (u16)((s16)op_swdata() & 0xC);
    if (sw != 0) {
        if ((u16)sw & 4) {
            color_edit_work.bytes[0xF] = (color_edit_work.bytes[0xF] + 1) % 2;
            cs_snd_cur2(0);
        } else {
            color_edit_work.bytes[0xF] = (color_edit_work.bytes[0xF] + 1) % 2;
            cs_snd_cur2(0);
        }
        i = 1;
        ColorRam[8] = 1;
        if (color_edit_work.bytes[0xF] != 0) {
            color_edit_work.bytes[9] = color_edit_work.bytes[9] | 1;
            p = (u16 *)(ColorRam + 2);
            do {
                if (((m = color_edit_work.fields.unk1c) == 0) || (((s16)m) & (1 << i))) {
                    p[8] = edit_sp_set_00(p[8]);
                }
                i += 1;
                p += 1;
            } while (i < 0x10);
            return;
        }
        memcpy((s32 *) (ColorRam + 0x10), (s32 *) (ColorRam + 0x100), 0x20);
    }
}

void omake_set03(void);
void omake_set03(void) {
    u16 sw;
    s32 i;
    u16 *p;
    s32 m;

    sw = (u16)((s16)op_swdata() & 0xC);
    if (sw != 0) {
        if ((u16)sw & 4) {
            color_edit_work.bytes[0xF] = (color_edit_work.bytes[0xF] + 1) % 2;
            cs_snd_cur2(0);
        } else {
            color_edit_work.bytes[0xF] = (color_edit_work.bytes[0xF] + 1) % 2;
            cs_snd_cur2(0);
        }
        i = 1;
        ColorRam[8] = 1;
        if (color_edit_work.bytes[0xF] != 0) {
            color_edit_work.bytes[9] = color_edit_work.bytes[9] | 1;
            p = (u16 *)(ColorRam + 2);
            do {
                if (((m = color_edit_work.fields.unk1c) == 0) || (((s16)m) & (1 << i))) {
                    p[8] = edit_sp_set_01(p[8]);
                }
                i += 1;
                p += 1;
            } while (i < 0x10);
            return;
        }
        memcpy((s32 *) (ColorRam + 0x10), (s32 *) (ColorRam + 0x100), 0x20);
    }
}

u16 omake_set04_sub(u16);
void omake_set04(void);
void omake_set04(void) {
    u16 sw;
    s32 i;
    u16 *p;
    u16 *q;
    s32 m;

    sw = (u16)((s16)op_swdata() & 0xC);
    if (sw == 0) {
        return;
    }
    {
        if (((u16)sw & 4) && color_edit_work.bytes[0xF] > -31) {
            color_edit_work.bytes[0xF] -= 1;
            cs_snd_cur2(0);
            color_edit_work.bytes[9] |= 1;
        } else if (((u16)sw & 8) && color_edit_work.bytes[0xF] < 31) {
            color_edit_work.bytes[0xF] += 1;
            cs_snd_cur2(0);
            color_edit_work.bytes[9] |= 1;
        }
        q = (u16 *)(ColorRam + 0x10) + 1;
        i = 1;
        ColorRam[8] = 1;
        color_edit_work.bytes[0x19] = color_edit_work.bytes[0x1A] = color_edit_work.bytes[0x1B] = color_edit_work.bytes[0xF];
        p = (u16 *)(ColorRam + 2);
        do {
            if (((m = color_edit_work.fields.unk1c) == 0) || (((s16)m) & (1 << i))) {
                *q = omake_set04_sub(p[0x80]);
            }
            i += 1;
            p += 1;
            q += 1;
        } while (i < 0x10);
    }
}

void omake_set05(void);
void omake_set05(void) {
    s32 sw;
    s32 a;
    s32 flag;
    s32 b;
    s32 i;
    u16 *p;
    u16 *q;
    s32 m;

    if (joy_ok_ck_each(color_edit_work.bytes[0xC]) != 0 || joy_cancel_ck_each(color_edit_work.bytes[0xC]) != 0) {
        if (M2C_FIELD(Sys, s16 *, 0xA) == 0) {
            M2C_FIELD(Sys, s16 *, 0xA) = 1;
        } else {
            M2C_FIELD(Sys, s16 *, 0xA) = 0;
        }
        if (joy_ok_ck_each(color_edit_work.bytes[0xC]) != 0) {
            cs_snd_ok(0);
        } else if (joy_cancel_ck_each(color_edit_work.bytes[0xC]) != 0) {
            cs_snd_can(0);
        }
        return;
    }
    sw = (u16)op_swdata();
    if (M2C_FIELD(Sys, s16 *, 0xA) != 0) {
        a = sw & 0xFFFF;
        if ((a & 1) == 1) {
            color_edit_work.bytes[6] = (color_edit_work.bytes[6] + 2) % 3;
            cs_snd_cur(0);
            color_edit_work.bytes[9] |= 1;
        } else if ((a & 2) == 2) {
            color_edit_work.bytes[6] = (color_edit_work.bytes[6] + 1) % 3;
            cs_snd_cur(0);
            color_edit_work.bytes[9] |= 1;
        }
    }
    a = (u16)(sw & 0xC);
    if (a != 0) {
        b = a & 0xFFFF;
        flag = 0;
        if (b & 0xC) {
            M2C_FIELD(Sys, s16 *, 0xA) = 1;
        }
        if (b & 4) {
            if (color_edit_work.bytes[6] == 0 && color_edit_work.bytes[0x19] > -31) {
                color_edit_work.bytes[0x19] -= 1;
                flag = 1;
            } else if (color_edit_work.bytes[6] == 1 && color_edit_work.bytes[0x1A] > -31) {
                color_edit_work.bytes[0x1A] -= 1;
                flag = 1;
            } else if (color_edit_work.bytes[6] == 2 && color_edit_work.bytes[0x1B] > -31) {
                color_edit_work.bytes[0x1B] -= 1;
                flag = 1;
            }
        } else {
            if (color_edit_work.bytes[6] == 0 && color_edit_work.bytes[0x19] < 31) {
                color_edit_work.bytes[0x19] += 1;
                flag = 1;
            } else if (color_edit_work.bytes[6] == 1 && color_edit_work.bytes[0x1A] < 31) {
                color_edit_work.bytes[0x1A] += 1;
                flag = 1;
            } else if (color_edit_work.bytes[6] == 2 && color_edit_work.bytes[0x1B] < 31) {
                color_edit_work.bytes[0x1B] += 1;
                flag = 1;
            }
        }
        if (flag != 0) {
            cs_snd_cur2(0);
            q = (u16 *)(ColorRam + 0x10) + 1;
            i = 1;
            ColorRam[8] = 1;
            p = (u16 *)(ColorRam + 2);
            do {
                if (((m = color_edit_work.fields.unk1c) == 0) || (((s16)m) & (1 << i))) {
                    *q = omake_set04_sub(p[0x80]);
                }
                i += 1;
                p += 1;
                q += 1;
            } while (i < 0x10);
            return;
        }
    }
}

void omake_setxx(void);
void omake_setxx(void) {
    u16 sw;

    sw = (u16)((s16)op_swdata() & 0xC);
    if (sw != 0) {
        if ((u16)sw & 4) {
            color_edit_work.bytes[0xF] = (color_edit_work.bytes[0xF] + 1) % 2;
            cs_snd_cur2(0);
        } else {
            color_edit_work.bytes[0xF] = (color_edit_work.bytes[0xF] + 1) % 2;
            cs_snd_cur2(0);
        }
        ColorRam[8] = 1;
        if (color_edit_work.bytes[0xF] != 0) {
            memcpy((s32 *) (ColorRam + 0x10), (s32 *) (ColorRam + 0xD0), 0x20);
            if (color_edit_work.bytes[0x1E] == 0) {
                color_edit_work.bytes[9] = 0;
            }
        } else {
            memcpy((s32 *) (ColorRam + 0x10), (s32 *) (ColorRam + 0x100), 0x20);
        }
        memcpy((s32 *) &color_edit_work.bytes[0x10], (u8 *)PlayerName + (color_edit_work.bytes[0xD] * 8), 8);
        color_edit_work.bytes[6] = 0;
        color_edit_work.bytes[0x1B] = 0;
        color_edit_work.bytes[0x1A] = 0;
        color_edit_work.bytes[0x19] = 0;
    }
}

void omake_set07(void);
void omake_set07(void) {
    u16 sw;
    s8 old;
    s8 n;
    s8 v;

    if (joy_cancel_ck_each(color_edit_work.bytes[0xC]) != 0) {
        color_edit_work.fields.unk1c = 0;
        cs_snd_can(0);
    }
    sw = (u16)((s16)op_swdata() & 0x30C);
    old = color_edit_work.bytes[4];
    n = old - 1;
    if (sw & 4) {
        n = (n + 14) % 15;
    } else if (sw & 8) {
        n = (n + 1) % 15;
    }
    v = n + 1;
    color_edit_work.bytes[4] = v;
    if ((s8)old != color_edit_work.bytes[4]) {
        cs_snd_cur2(0);
        cs_c_edit_plt_kage();
    }
    if (joy_ok_ck_each(color_edit_work.bytes[0xC]) != 0) {
        cs_snd_ok(0);
        color_edit_work.fields.unk1c ^= 1 << color_edit_work.bytes[4];
    } else if ((sw & 0x300) && color_edit_work.fields.unk1c != 0) {
        cs_snd_ok(0);
        color_edit_work.fields.unk1c = 0;
    }
}

u16 omake_set04_sub(u16 col) {
    u8 c[3];
    u8 out[3];
    u8 sft[4] = {10, 5, 0, 0};
    s8 d[3];
    s16 i;
    s32 v;
    u16 r;

    for (i = 0; i < 3; i++) {
        c[i] = (col >> sft[i]) & 0x1F;
    }
    d[0] = color_edit_work.bytes[0x19];
    d[1] = color_edit_work.bytes[0x1A];
    d[2] = color_edit_work.bytes[0x1B];
    for (i = 0; i < 3; i++) {
        if (d[i] > 0) {
            out[i] = (c[i] + d[i]) < 0x1F ? (c[i] + d[i]) : 0x1F;
        } else {
            out[i] = (c[i] + d[i]) > 0 ? (c[i] + d[i]) : 0;
        }
    }
    r = 0x8000;
    for (i = 0; i < 3; i++) {
        r |= (u16)(out[i] << sft[i]);
    }
    return r;
}


static void omakeram_set(void) {
    memcpy(ColorRam + 0x100, ColorRam + 0x10, 0x20);
}

static void omake_sub_mess(s8 arg0, f32 arg1);
extern char *omake_menu_tbl[];
extern char anon_1541[];
u32 strlen(const char *);
void nfSetColor(s32);
void nfDisp(char *, f32, f32, f32);
void omake_window(void) {
    s8 i;
    f32 y;
    f32 y0;
    f32 x0;
    f32 x;

    x0 = x = 32.0f;
    y0 = y = 80.0f;
    for (i = 0; i < 9; i++) {
        if (color_edit_work.bytes[0x18] == i) {
            if (M2C_FIELD(Sys, s16 *, 0xA) == 0) {
                nfSetColor(2);
                nfDisp(anon_1541, x, y, 6.0f);
            }
            nfSetColor(4);
        } else {
            nfSetColor(0);
        }
        strlen(omake_menu_tbl[i]);
        nfDisp(omake_menu_tbl[i], x, y, 6.0f);
        omake_sub_mess(i, y);
        y = 20.0f + y;
    }
    mes_window_sub(x0 - 6.0f, y0 - 6.0f, 8.0f, 0xFF000000, 132.0f, 192.0f);
    mes_window_sub(x0 - 8.0f, y0 - 8.0f, 8.1f, -1, 136.0f, 196.0f);
}

static void omake_sub_mess(s8 arg0, f32 arg1);
static void omake_sub_mess(s8 arg0, f32 arg1) {
    if (color_edit_work.bytes[0x18] == arg0) {
        omake_sub_mess_jmp_tbl__1545[color_edit_work.bytes[0x18]](color_edit_work.bytes[0x18]);
    }
}

s32 no2code2(u8 *, u8 *);
void nfDisp(char *, f32, f32, f32);
void omake_sub_mess00(s8 no, f32 arg0);
void omake_sub_mess00(s8 no, f32 arg0) {
    u8 sp20[16];
    s32 idx;

    idx = no2code2(player_name_init_tbl + (color_edit_work.bytes[0xF] * 8), sp20);
    sp20[idx] = 0;
    nfDisp((char *)sp20, 152.0f, arg0, 3.0f);
    mes_window_sub(146.0f, arg0 - 2.0f, 5.0f, 0xFF000000, 92.0f, 24.0f);
    { f32 y = arg0 - 4.0f;
    mes_window_sub(144.0f, y, 5.1f, -1, 96.0f, 28.0f); }
}

extern char anon_1561[];
void omake_sub_mess02(f32 arg0);
void omake_sub_mess02(f32 arg0);
void omake_sub_mess02(f32 arg0) {
    extern char anon_1562[];
    if (color_edit_work.bytes[0xF]) {
        nfDisp(anon_1561, 152.0f, arg0, 3.0f);
    } else {
        nfDisp(anon_1562, 152.0f, arg0, 3.0f);
    }
    { f32 y = arg0 - 2.0f; mes_window_sub(146.0f, y, 5.0f, 0xFF000000, 42.0f, 24.0f); }
    mes_window_sub(144.0f, arg0 - 4.0f, 5.1f, -1, 46.0f, 28.0f);
}

s32 sprintf(char *, const char *, ...);
extern char anon_1571[];
extern char anon_1572[];
void omake_sub_mess04(f32 arg0);
void omake_sub_mess04(f32 arg0) {
    u8 buf[8];
    if (color_edit_work.bytes[0xF] == 0) {
        sprintf((char *)buf, anon_1571, color_edit_work.bytes[0xF]);
    } else {
        sprintf((char *)buf, anon_1572, color_edit_work.bytes[0xF]);
    }
    nfDisp((char *)buf, 152.0f, arg0, 3.0f);
    { f32 w = 42.0f; mes_window_sub(146.0f, arg0 - 2.0f, 5.0f, 0xFF000000, w, 24.0f); }
    mes_window_sub(144.0f, arg0 - 4.0f, 5.1f, -1, 46.0f, 28.0f);
}

typedef struct { char *p[3]; } CeNames3;
extern char anon_1604[];
extern char anon_1605[];
extern CeNames3 anon_1579;
void omake_sub_mess05(s8 no, f32 arg0);
void omake_sub_mess05(s8 no, f32 arg0) {
    char buf[8];
    CeNames3 names;
    s8 col[3];
    s8 i;
    f32 y;
    s8 *c;
    char **n;

    names = anon_1579;
    y = arg0;
    col[0] = color_edit_work.bytes[0x19];
    col[1] = color_edit_work.bytes[0x1A];
    col[2] = color_edit_work.bytes[0x1B];
    nfSetColor(0);
    c = col;
    n = names.p;
    for (i = 0; i < 3; i++) {
        if (*c == 0) {
            sprintf(buf, anon_1604, *n, *c);
        } else {
            sprintf(buf, anon_1605, *n, *c);
        }
        if (i == color_edit_work.bytes[6]) {
            if (M2C_FIELD(Sys, s16 *, 0xA) != 0) {
                nfSetColor(2);
                nfDisp(anon_1541, 152.0f, y, 3.0f);
            }
            nfSetColor(4);
        }
        nfDisp(buf, 152.0f, y, 3.0f);
        nfSetColor(0);
        c++;
        y = 20.0f + y;
        n++;
    }
    { f32 y1 = arg0 - 2.0f; f32 w1 = 62.0f; mes_window_sub(146.0f, y1, 5.0f, 0xFF000000, w1, 64.0f); }
    { f32 x2 = 144.0f; f32 y2 = arg0 - 4.0f; f32 z2 = 5.1f; mes_window_sub(x2, y2, z2, -1, 66.0f, 68.0f); }
}

void omake_sub_messxx(void) {

}
