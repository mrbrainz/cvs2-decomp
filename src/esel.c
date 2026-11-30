#include "common.h"
#include "plw.h"
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
void esel_work_mov00();
extern void (*esel_work_jmp__1531[])();
static void esel_work_move();
#include "m2c.h"
extern union { u8 v_u8[0x33C / 1]; f32 v_f32[0x33C / 4]; } esel_pos_tbl;
extern SELECT_WORK SelectWork;
s32 Push_work();
static void esel_work_die();

M2C_UNK flMemcpy(s32, s32, s32);
M2C_UNK flPS2Conv4_8_32(s16, s16, s32, s32, s32);
M2C_UNK flPS2ConvertAlpha(s32, s16, s16);
M2C_UNK flPS2CreatePaletteHandle(s32, s32);
M2C_UNK flPS2CreateTextureHandle(s32, s32);
s32 flPS2GetPaletteHandle();
M2C_UNK flPS2GetPaletteInfoFromContext(M2C_UNK *, s32, s32);
s32 flPS2GetSystemBuffAdrs(s32);
s32 flPS2GetSystemMemoryHandle(s32, M2C_UNK);
s32 flPS2GetTextureHandle();
M2C_UNK flPS2GetTextureInfoFromContext(M2C_UNK *, s32, s32);
s32 plTIM2GetPaletteAddressFromImage(s32);
s32 plTIM2GetPixelAddressFromImage(s32);
M2C_UNK plTIM2SetContextFromImage(M2C_UNK *, s32);
M2C_UNK plTIM2SetPaletteContextFromImage(M2C_UNK *, s32);
extern u8 flPalette[];
extern u8 flTexture[];
s32 flCreateTextureFromTIM2_2(s32 arg0, s32 arg1);
s32 flCreateTextureFromTIM2_2(s32 arg0, s32 arg1) {
    s32 sp70[20];
    s32 spC0[20];
    s32 h;
    s32 p;
    s32 b;
    s32 pa;
    u8 *t;
    u8 *pl;

    p = 0;
    h = flPS2GetTextureHandle();
    t = flTexture + (((u32)(-1) + (h & 0xFFFF)) << 6);
    plTIM2SetContextFromImage(sp70, arg0);
    flPS2GetTextureInfoFromContext(sp70, h, arg1);
    *(s32 *)(t + 0x28) = flPS2GetSystemMemoryHandle(*(s32 *)(t + 8), 2);
    switch (sp70[5]) {
    case 0:
    case 1:
        b = flPS2GetSystemBuffAdrs(*(s32 *)(t + 0x28));
        pa = plTIM2GetPixelAddressFromImage(arg0);
        if (*(s32 *)(t + 0x20) == 0) {
            flMemcpy(b, pa, *(s32 *)(t + 8));
        } else {
            flPS2Conv4_8_32(*(s16 *)(t + 0x18), *(s16 *)(t + 0x1A), pa, b, sp70[5]);
        }
        p = flPS2GetPaletteHandle();
        pl = flPalette + ((((u32)(p & 0xFFFF0000) >> 0x10) - 1) << 6);
        plTIM2SetPaletteContextFromImage(spC0, arg0);
        flPS2GetPaletteInfoFromContext(spC0, p, arg1);
        *(s32 *)(pl + 0x28) = flPS2GetSystemMemoryHandle(*(s32 *)(pl + 8), 2);
        b = flPS2GetSystemBuffAdrs(*(s32 *)(pl + 0x28));
        flMemcpy(b, plTIM2GetPaletteAddressFromImage(arg0), *(s32 *)(pl + 8));
        if (spC0[5] == 4) {
            flPS2ConvertAlpha(b, *(s16 *)(pl + 0x18), *(s16 *)(pl + 0x1A));
        }
        flPS2CreatePaletteHandle(p, arg1);
        break;
    case 4:
        b = flPS2GetSystemBuffAdrs(*(s32 *)(t + 0x28));
        flMemcpy(b, plTIM2GetPixelAddressFromImage(arg0), *(s32 *)(t + 8));
        flPS2ConvertAlpha(b, *(s16 *)(t + 0x18), *(s16 *)(t + 0x1A));
        break;
    default:
        b = flPS2GetSystemBuffAdrs(*(s32 *)(t + 0x28));
        flMemcpy(b, plTIM2GetPixelAddressFromImage(arg0), *(s32 *)(t + 8));
        break;
    }
    flPS2CreateTextureHandle(h, arg1);
    return h | p;
}

s32 plBMPGetPixelAddressFromImage(s32);
M2C_UNK plBMPSetContextFromImage(M2C_UNK *, s32);
s32 flCreateTextureFromBMP_2(s32 arg0, s32 arg1);
s32 flCreateTextureFromBMP_2(s32 arg0, s32 arg1) {
    s32 ctx[20];
    s32 x;
    s32 y;
    u8 *t;
    u8 *d;
    u8 *s;
    u8 r;
    u8 g;
    u8 b;
    s32 h;

    h = flPS2GetTextureHandle();
    t = flTexture + (((u32)(-1) + (h & 0xFFFF)) << 6);
    plBMPSetContextFromImage(ctx, arg0);
    if (ctx[5] != 3) {
        return 0;
    }
    flPS2GetTextureInfoFromContext(ctx, h, arg1);
    *(s32 *)(t + 0x28) = flPS2GetSystemMemoryHandle(*(s32 *)(t + 8), 2);
    d = (u8 *)flPS2GetSystemBuffAdrs(*(s32 *)(t + 0x28));
    s = (u8 *)plBMPGetPixelAddressFromImage(arg0);
    switch (ctx[5]) {
    case 3:
        for (y = 0; y < ctx[2]; y++) {
            for (x = 0; x < ctx[1]; x++) {
                b = s[0];
                g = s[1];
                r = s[2];
                d[0] = r;
                d[1] = g;
                d[2] = b;
                s += 3;
                d += 3;
            }
        }
        break;
    default:
        return 0;
    }
    flPS2CreateTextureHandle(h, arg1);
    return h;
}

M2C_UNK plPICSetContextFromImage(M2C_UNK *, s32);
s32 plPICGetPixelAddressFromImage(s32);
s32 flCreateTextureFromPIC_2(s32 arg0, s32 arg1);
s32 flCreateTextureFromPIC_2(s32 arg0, s32 arg1) {
    s32 ctx[20];
    s32 x;
    u8 *d;
    s32 y;
    s32 n;
    s32 h;
    u8 *t;
    u8 *s;
    u8 *p;
    u8 c;

    h = flPS2GetTextureHandle();
    t = flTexture + (((h & 0xFFFF) - 1) << 6);
    plPICSetContextFromImage(ctx, arg0);
    if (ctx[5] != 3 && ctx[5] != 4) {
        return 0;
    }
    flPS2GetTextureInfoFromContext(ctx, h, arg1);
    *(s32 *)(t + 0x28) = flPS2GetSystemMemoryHandle(*(s32 *)(t + 8), 2);
    d = (u8 *)flPS2GetSystemBuffAdrs(*(s32 *)(t + 0x28));
    s = (u8 *)plPICGetPixelAddressFromImage(arg0);
    for (y = 0; y < ctx[2]; y++) {
        p = d + y * ctx[3];
        for (x = 0; x < ctx[1];) {
            c = *s++;
            if (c == 0x80) {
                n = (s[0] << 8) | s[1];
                x += n;
                while (n--) {
                    p[0] = s[2];
                    p[1] = s[3];
                    p[2] = s[4];
                    p += ctx[5];
                }
                s += 5;
            } else if (c > 0x80) {
                n = c - 0x7F;
                x += n;
                while (n--) {
                    p[0] = s[0];
                    p[1] = s[1];
                    p[2] = s[2];
                    p += ctx[5];
                }
                s += 3;
            } else {
                n = c + 1;
                x += n;
                while (n--) {
                    p[0] = s[0];
                    p[1] = s[1];
                    p[2] = s[2];
                    s += 3;
                    p += ctx[5];
                }
            }
        }
        if (ctx[5] != 3) {
            p = d + y * ctx[3] + 3;
            for (x = 0; x < ctx[1];) {
                c = *s++;
                if (c == 0x80) {
                    n = (s[0] << 8) | s[1];
                    x += n;
                    while (n--) {
                        *p = s[2];
                        p += 4;
                    }
                    s += 3;
                } else if (c > 0x80) {
                    n = c - 0x7F;
                    x += n;
                    while (n--) {
                        *p = s[0];
                        p += 4;
                    }
                    s += 1;
                } else {
                    n = c + 1;
                    x += n;
                    while (n--) {
                        *p = *s;
                        s += 1;
                        p += 4;
                    }
                }
            }
        }
    }
    if (ctx[5] == 4) {
        flPS2ConvertAlpha(flPS2GetSystemBuffAdrs(*(s32 *)(t + 0x28)), *(s16 *)(t + 0x18), *(s16 *)(t + 0x1A));
    }
    flPS2CreateTextureHandle(h, arg1);
    return h;
}

static void esel_sub_main();
M2C_UNK load_player_face(M2C_UNK);
extern s8 esel_mode_tbl[];
s32 EasySelectMainMove(void);
s32 EasySelectMainMove(void) {
    s8 temp_v0;

    temp_v0 = Sys->unk_000[3];
    switch (temp_v0) {
    case 0:
        Sys->unk_000[3] += 1;
        Sys->unk_03B[0x1A] = 0;
        SelectWork.unk_03 = 0;
        SelectWork.unk_02 = 0;
        SelectWork.unk_01 = 0;
        SelectWork.unk_00 = 0;
        SelectWork.unk_04[1] = 0;
        SelectWork.unk_04[0] = 0;
        *(s32 *)((u8 *)Sys + 0x168) = *(u16 *)((u8 *)Sys + 0x168);
        SelectWork.unk_1F = esel_mode_tbl[Sys->unk_03B[0xB]];
        return 0;
    case 1:
        esel_sub_main();
        return 0;
    default:
        if (Sys->unk_000[2] == 1) {
            Sys->unk_000[2] = 2;
        }
        Sys->unk_000[3] = 0;
        if (SelectWork.unk_1F != 4) {
            if (Sys->unk_03B[0x1E] == 0) {
                load_player_face(3);
            }
        }
        return 1;
    }
}


extern void (*easy_sel_main_jmp__66[])();
static void esel_sub_main(void) {
    easy_sel_main_jmp__66[SelectWork.unk_00]();
}

void esel_init_sub(void);
M2C_UNK sdSelVoiceLoadN();
void esel_init(void);
void esel_init(void) {
    u32 temp_a0;

    temp_a0 = SelectWork.unk_00 + 1;
    SelectWork.unk_00 = temp_a0;
    Sys->unk_000[0x2E] = 1;
    Work_init_all(temp_a0);
    Palette_Init();
    Texture_Init();
    LoadReqKill();
    camera_init(0);
    bg_set(0);
    fog_init(0);
    light_set(0);
    load(0x30);
    load_set(7);
    if (SelectWork.unk_1F != 4) {
        sdStreamStopN();
        sdSelVoiceLoadN();
        CpSnd_na_vo_Req(0x7B, 8);
    }
    esel_init_sub();
}

extern u8 draw_dm00[];
M2C_UNK com_load_set(M2C_UNK);
static void esel_work_set(void);
M2C_UNK load_req(M2C_UNK);
M2C_UNK load_req_player_face(M2C_UNK);
void esel_wait();
void esel_wait(void) {
    if (LoadBusyCheck() == 0) {
        SelectWork.unk_00 += 1;
        if (SelectWork.unk_1F == 0) {
            Sys->unk_000[0x2E] = 0;
        }
        sel_item00_set();
        esel_work_set();
        M2C_FIELD(Sys, s16 *, 0x10) = 0x1E;
        screen_fade_set(-1, M2C_FIELD(Sys, s16 *, 0x10), 0);
        if (SelectWork.unk_1F != 4) {
            if (M2C_FIELD(Sys, s32 *, 0x1C) & 1) {
                CpSnd_stream_play(0xE);
            } else {
                CpSnd_stream_play(0xF);
            }
        }
        if (Sys->unk_03B[0x1E] != 0) {
            LoadReqKill();
            if (Sys->unk_03B[0xB] == 1) {
                load_req(0x31);
            } else {
                load_req(6);
            }
            load_req(2);
            load_req(1);
            load_req(0xB);
            load_req_player_face(3);
            if (Sys->unk_03B[0xB] == 0) {
                load_req(0);
            }
        }
        if (Sys->unk_03B[0xB] == 5) {
            com_load_set(0);
        }
        Work_move(5);
        GameTransSet((s32 *) draw_dm00);
    }
}

static void esel_pl_main(void *arg0);
void esel_crsini_set(s32 pl);
static M2C_UNK esel_sanka_ini(PLW *arg0, M2C_UNK arg1);
M2C_UNK match_IO_get();
s32 match_IO_read();
void esel_main(void);
void esel_main(void) {
    s32 r;

    if (Sys->unk_03B[0xB] == 5) {
        r = match_IO_read();
        switch (r) {
        case 1:
            match_IO_get();
            break;
        case 0:
            GameTransSet((s32 *) draw_dm00);
            return;
        case -1:
            ret_lobby_init(0);
            return;
        }
    }
    M2C_FIELD(Sys, s32 *, 0x1C) += 1;
    if (SelectWork.unk_0A > 0 && SelectWork.unk_1F == 5) {
        SelectWork.unk_0A -= 1;
    }
    if (SelectWork.unk_1C & 1) {
        esel_pl_main(player_work);
    }
    if (SelectWork.unk_1C & 2) {
        esel_pl_main(&player_work[1]);
    }
    if (SelectWork.unk_1F == 0) {
        if (SelectWork.unk_1C != Sys->unk_03B[0xC9]) {
            if (SelectWork.unk_1C & 1) {
                esel_sanka_ini(&player_work[1], 1);
                cs_snd_ok2(1);
            } else if (SelectWork.unk_1C & 2) {
                esel_sanka_ini(player_work, 0);
                cs_snd_ok2(0);
            }
            SelectWork.unk_1C |= (u8) Sys->unk_03B[0xC9];
        }
    }
    Work_move(5);
    GameTransSet((s32 *) draw_dm00);
}

extern CS_TRAIN_WORK CS_Train_Work;
void esel_exit(void);
void esel_exit(void) {
    s8 v;
    s16 i;
    s16 j;
    u8 *p;

    CS_Train_Work.unk_1B = 0;
    SelectWork.unk_00 += 1;
    p = (u8 *)player_work;
    for (i = 0; i < 2; i++, p += 0x5D0) {
        if (SelectWork.unk_1C & *(s8 *)(p + 0x4D8)) {
            v = *(s8 *)(p + 0x51C);
            *(s8 *)(p + 1) = v;
            *(s8 *)(p + 0x54A) = v;
            v = *(s8 *)(p + 0x520);
            *(s8 *)(p + 0x25) = v;
            *(s8 *)(p + 0x564) = v;
            if (*(s8 *)((u8 *)Sys + 0x12B) == 1 && *(s8 *)((u8 *)Sys + 0x12A) > 1) {
                for (j = 1; j < *(s8 *)((u8 *)Sys + 0x12A); j++) {
                    *(s8 *)(p + 0x51C + j) = *(s8 *)(p + 0x51C);
                    *(s8 *)(p + 0x528 + j) = *(s8 *)(p + 0x528);
                    *(s8 *)(p + 0x520 + j) = *(s8 *)(p + 0x520);
                }
                *(s8 *)(p + 0x51C + j) = -1;
                *(s8 *)(p + 0x524 + j) = -1;
            }
        }
    }
    trading_data_set();
    *(s16 *)((u8 *)Sys + 0x10) = 0x28;
    if (SelectWork.unk_1F == 4) {
        screen_fade_set(-1, *(s16 *)((u8 *)Sys + 0x10), 1);
    } else {
        screen_fade_set(-1, *(s16 *)((u8 *)Sys + 0x10), 6);
    }
    Work_move(5);
    GameTransSet((s32 *)draw_dm00);
}

s32 Pl_color_set(s32 arg0, s32 arg1);
void esel_ewait(void);
void esel_ewait(void) {
    s16 i;
    s32 t;
    s16 pl;
    s16 k;
    s16 j;
    PLW *wk;

    if (SelectWork.unk_1F != 4) {
        if (--M2C_FIELD(Sys, s16 *, 0x10) == 0) {
            M2C_FIELD(Sys, s16 *, 0x10) = 0;
            sdStreamStopN();
        }
    }
    if (screen_fade_ck()) {
        Work_move(5);
        GameTransSet((s32 *)draw_dm00);
        return;
    }
    Sys->unk_000[3]++;
    SelectWork.unk_00 = 0;
    SelectWork.unk_1C = 0;
    Sys->unk_03B[0xC8] |= Sys->unk_03B[0xC9];
    Sys->unk_03B[0xC9] = 0;
    if (Sys->unk_03B[0xC8] != 3 && Sys->unk_03B[0xB] != 3) {
        pl = (t = (Sys->unk_03B[0xC8] & 1) ? 1 : 0);
        for (i = 0; i < 3; i++) {
            player_work[pl].unk_518[8 + i] = Pl_color_set(pl, i);
        }
    }
    for (k = 0, wk = player_work; k < 2; k++, wk++) {
        wk->step = 0;
        wk->unk_006 = 0;
        wk->unk_005 = 0;
        wk->unk_004 = 0;
        wk->vel_y = 0;
        wk->acc_x = 0;
        wk->acc_y = 0;
        for (j = 0; j < 3; j++) {
            wk->unk_518[0xC + j] = j;
        }
        wk->unk_518[0xC + j] = -1;
        wk->unk_518[0x16] = 0;
        SelectWork.unk_16[wk->unk_548] = 0;
    }
    Work_chain_init(5);
}

extern s8 stage_type;
extern s16 Psw[];
void next_stage_set(PLW *wk);
void esel_init_sub(void);
void esel_init_sub(void) {
    SELECT_WORK *sw;
    s32 i;
    PLW *wk;
    s32 n;
    s8 t;
    u32 m;

    sw = &SelectWork;
    SelectWork.unk_18 = Sys->unk_126[5];
    SelectWork.unk_1C = 0;
    CS_Train_Work.unk_1B = 0;
    if (SelectWork.unk_1F == 1 || (m = sw->unk_1F) == 5) {
        Sys->unk_03B[0xC9] = 3;
    } else if ((u32)(m - 2) < 3) {
        Sys->unk_03B[0xC9] = Sys->unk_000[0x2D];
        sw->unk_18 = 1;
    }
    sw->unk_1C |= (u8)Sys->unk_03B[0xC9];
    player_work[0].opp = &player_work[1];
    player_work[1].opp = &player_work[0];
    player_work[0].unk_4D2[6] = 1;
    player_work[1].unk_4D2[6] = 2;
    player_work[0].unk_548 = 0;
    player_work[1].unk_548 = 1;
    stage_type = 0;
    if (SelectWork.unk_1F == 4) {
        player_work[0].unk_4EC = (u16 *)Psw;
        player_work[1].unk_4EC = (u16 *)(Psw + 0xA);
    }
    sw->unk_0A = 0xFFFF;
    if (SelectWork.unk_1F == 5) {
        sw->unk_0A = 0x258;
    }
    for (wk = player_work, i = 0; i < 2; i++, wk++) {
        if ((Sys->unk_03B[0xC9] & wk->unk_4D2[6]) || sw->unk_1F == 3) {
            esel_sanka_ini(wk, i);
            if ((sw->unk_1C | Sys->unk_03B[0xC8]) != 3 && sw->unk_1F != 3) {
                next_stage_set(wk);
            }
        }
    }
    if (sw->unk_1F == 0) {
        t = Sys->unk_03B[0xC8];
        if (t != 0) {
            n = (((s8)t & 1) == 0) ? 1 : 0;
            player_work[n].vel_y = 6;
            player_work[n].unk_004 = 0;
            sw->unk_04[n] = 3;
            stage_type = Rnd() % 7U;
            return;
        }
    }
}

extern s32 cursor_point[][2];
static M2C_UNK esel_sanka_ini(PLW *arg0, M2C_UNK arg1) {
    SELECT_WORK *sw;
    s16 i;

    sw = &SelectWork;
    esel_crsini_set(arg1);
    SelectWork.unk_1D[arg1] = 0;
    SelectWork.unk_16[arg1] = 0;
    SelectWork.unk_19[arg1] = 4;
    SelectWork.unk_14[arg1] = 0;
    *(u8 *)(arg1 + (s32)Sys + 0x160) = 8;
    cursor_point[arg1][1] = 0x18;
    cursor_point[arg1][0] = 0x18;
    arg0->unk_548 = arg1;
    arg0->unk_4D2[6] = 1 << arg1;
    arg0->step = 0;
    arg0->unk_006 = 0;
    arg0->unk_005 = 0;
    arg0->unk_004 = 0;
    arg0->unk_518[0x14] = 0;
    arg0->unk_518[0x21] = 0;
    arg0->unk_518[0x15] = 0;
    arg0->unk_518[0x25] = 0;
    arg0->acc_x = 0;
    arg0->acc_y = 0;
    arg0->vel_y = 7;
    for (i = 0; i < 3; i++) {
        arg0->unk_518[4 + i] = -1;
        arg0->unk_518[0x10 + i] = 3;
        arg0->unk_518[0x10 + i] = 1;
        arg0->unk_518[8 + i] = -1;
        arg0->unk_518[0xC + i] = i;
    }
    arg0->unk_518[4 + i] = -1;
    arg0->unk_518[0xC + i] = -1;
    arg0->unk_001 = arg0->unk_518[4] = sw->unk_06[arg1];
    Sys->unk_032 = 0;
    Sys->unk_03B[0xE9] = 0;
}

extern s8 cursor_id_003D71D0[12][12];
typedef struct { s8 v[2][2]; } EselCrsIni;
extern EselCrsIni anon_256_003F1878;
static s32 esel_crs_seek(s8 pl, s8 id);
static s32 esel_crsini_sub(s32 pl, s8 dr, s8 dc);
void esel_crsini_set(s32 pl);
void esel_crsini_set(s32 pl) {
    s32 mask[2];
    EselCrsIni tbl;
    s32 i;
    s8 id;
    s8 dr;
    s8 dc;
    s32 w;

    tbl = anon_256_003F1878;
    if (*(s8 *)(pl + (s32)Sys + 0x56) >= 0) {
        esel_crs_seek(pl, *(s8 *)(pl + (s32)Sys + 0x56));
        return;
    }
    SelectWork.unk_0E[pl][1] = tbl.v[pl][0];
    SelectWork.unk_0E[pl][0] = tbl.v[pl][1];
    id = cursor_id_003D71D0[tbl.v[pl][0]][tbl.v[pl][1]];
    SelectWork.unk_06[pl] = id;
    w = ((s32 *)((id / 32 << 2) + (s32)Sys))[0x59];
    if (w & (1 << (id % 32))) {
        return;
    }
    dr = dc = (pl == 0) ? 1 : -1;
    if (esel_crsini_sub(pl, dr, dc)) {
        return;
    }
    if (esel_crsini_sub(pl, 1, -1)) {
        return;
    }
    if (pl == 0) {
        mask[0] = *(u16 *)((u8 *)Sys + 0x164);
        mask[1] = *(s32 *)((u8 *)Sys + 0x168) & 0xB03B;
    } else {
        mask[0] = *(s32 *)((u8 *)Sys + 0x164) & 0xFFFF0000;
        mask[1] = *(s32 *)((u8 *)Sys + 0x168) & 0x4FC4;
    }
    for (i = 0; i < 48; i++) {
        if ((1 << (i % 32)) & mask[i / 32]) {
            if (esel_crs_seek(pl, i)) {
                return;
            }
        }
    }
    for (i = 0; i < 48; i++) {
        if ((((s32 *)Sys) + 0x59)[i / 32] & (1 << (i % 32))) {
            if (esel_crs_seek(pl, i)) {
                return;
            }
        }
    }
}

extern s8 cursor_id_003D71D0[12][12];
static s32 esel_crs_seek(s8 pl, s8 id);
static s32 esel_crs_seek(s8 pl, s8 id) {
    s8 i;
    s8 j;

    for (i = 0; i < 12; i++) {
        for (j = 0; j < 12; j++) {
            if (id == cursor_id_003D71D0[i][j]) {
                SelectWork.unk_0E[pl][1] = i;
                SelectWork.unk_0E[pl][0] = j;
                SelectWork.unk_06[pl] = id;
                return 1;
            }
        }
    }
    return 0;
}

static s32 esel_crsini_sub(s32 pl, s8 dr, s8 dc);
static s32 esel_crsini_sub(s32 pl, s8 dr, s8 dc) {
    s32 i;
    s8 row;
    s8 col;
    s8 id;
    row = SelectWork.unk_0E[pl][1];
    col = SelectWork.unk_0E[pl][0];
    for (i = 0; i < 12; i++) {
        row += dr;
        col += dc;
        id = cursor_id_003D71D0[row][col];
        if (id == 0x34) {
            break;
        }
        if (((s32 *)Sys + 0x59)[id / 32] & (1 << (id % 32))) {
            SelectWork.unk_0E[pl][1] = row;
            SelectWork.unk_0E[pl][0] = col;
            SelectWork.unk_06[pl] = id;
            return 1;
        }
    }
    return 0;
}

extern void (*esel_type_jmp[])();
typedef void (*EselFn)(void *, u8, s8);
static void esel_pl_main(void *arg0) {
    s8 temp_a2;
    u8 temp_a1;
    EselFn *tbl;

    tbl = ((EselFn **)esel_type_jmp)[SelectWork.unk_1F];
    temp_a2 = *(s8 *)((u8 *)arg0 + 0x548);
    temp_a1 = SelectWork.unk_04[temp_a2];
    tbl[temp_a1](arg0, temp_a1, temp_a2);
}

static s32 esel_sel_gv_inick(void *arg0);
static void esel_sel_gv(PLW *arg0);
void esel_gr(PLW *arg0);
void esel_gr(PLW *arg0) {
    s8 st;
    s16 t;
    u16 sw;

    st = arg0->unk_004;
    switch (st) {
    case 0:
        arg0->unk_004 = st + 1;
        arg0->vel_y = 0;
        SelectWork.unk_12[arg0->unk_548] = 0;
        SelectWork.unk_14[arg0->unk_548] = 0;
        SelectWork.unk_19[arg0->unk_548] = 4;
        if (esel_sel_gv_inick(arg0) != 0) {
            cs_snd_ok2(arg0->unk_548);
            arg0->unk_004 += 1;
            arg0->timer = 0x20;
            SelectWork.unk_14[arg0->unk_548] = 1;
            break;
        }
        SelectWork.unk_1D[arg0->unk_548] = 0;
    case 1:
        sw = arg0->unk_4EC[2];
        if (SelectWork.unk_0A == 0) {
            sw = 0x770;
        }
        if (sw & 0x770) {
            cs_snd_ok2(arg0->unk_548);
            arg0->unk_004 += 1;
            arg0->timer = 0x20;
            SelectWork.unk_14[arg0->unk_548] = 1;
            break;
        }
        esel_sel_gv(arg0);
        break;
    case 2:
        t = arg0->timer - 1;
        arg0->timer = t;
        if (t <= 0) {
            arg0->unk_004 += 1;
        }
        break;
    case 3:
        arg0->unk_518[0x25] = player_face_type_check(arg0->unk_548, arg0->unk_518[0x14]);
        SelectWork.unk_04[arg0->unk_548] += 1;
        arg0->unk_004 = 0;
        arg0->timer = 0;
        SelectWork.unk_12[arg0->unk_548] = 0;
        break;
    }
}

static s32 esel_char_exit_ck(void *arg0);
static void esel_char_rnd(PLW *arg0);
void esel_sel_crs(PLW *);
void esel_sel_col(PLW *, u16);
static void esel_same_char_ck(PLW *wk);
void load_req_player_face_once(PLW *, s32);
void copy_col_setbuffer(s32);
void esel_char(PLW *arg0);
void esel_char(PLW *arg0) {
    s8 st;
    s16 t;
    s8 n;
    SELECT_WORK *sp;
    u16 sw;

    sp = &SelectWork;

    st = arg0->unk_004;
    switch (st) {
    case 0:
        arg0->unk_004 = st + 1;
        arg0->vel_y = 1;
        sp->unk_14[arg0->unk_548] = 0;
        sp->unk_1D[arg0->unk_548] = 0;
        sp->unk_19[arg0->unk_548] = 1;
        esel_char_rnd(arg0);
    case 1:
        sw = ((s16 *)arg0->unk_4EC)[2] & 0x8770;
        if (SelectWork.unk_0A == 0) {
            if (arg0->unk_518[0x15] != 0 && *(s8 *)((u8 *)Sys + 0x12B) == 0) {
                sp->unk_0E[arg0->unk_548][1] = 6;
                sp->unk_0E[arg0->unk_548][0] = 5;
                sp->unk_06[arg0->unk_548] = 0x30;
                arg0->unk_001 = 0x30;
            }
            sw = 0x100;
        } else {
            esel_sel_crs(arg0);
            esel_char_rnd(arg0);
        }
        if (!sw) {
            break;
        }
        cs_snd_ok2(arg0->unk_548);
        if (arg0->unk_001 != 0x30) {
            arg0->unk_518[arg0->unk_518[0x15] + 4] = arg0->unk_001;
            if (arg0->acc_x != 0) {
                arg0->unk_518[arg0->unk_518[0x15] + 4] = ((s8 *)SelectWork.unk_1D)[arg0->unk_548];
            }
            arg0->unk_518[arg0->unk_518[0x15] + 5] = -1;
            n = arg0->unk_518[0x15];
            arg0->unk_518[n + 0xC] = n;
            arg0->unk_518[arg0->unk_518[0x15] + 0xD] = -1;
            esel_sel_col(arg0, sw);
            sp->unk_19[arg0->unk_548] = 1;
            esel_char_rnd(arg0);
            if (arg0->unk_001 != 0x30 || *(s8 *)((u8 *)Sys + 0x12B) != 0 || arg0->unk_518[0x15] == 0) {
                arg0->unk_518[0x15] += 1;
            }
        } else {
            arg0->unk_518[arg0->unk_518[0x15] + 4] = -1;
            arg0->unk_518[arg0->unk_518[0x15] + 5] = -1;
            n = arg0->unk_518[0x15];
            arg0->unk_518[n + 0xC] = n;
            arg0->unk_518[arg0->unk_518[0x15] + 0xD] = -1;
        }
        if (esel_char_exit_ck(arg0) != 0) {
            arg0->unk_004 += 2;
            arg0->timer = 0x20;
            sp->unk_14[arg0->unk_548] = 1;
            arg0->unk_001 = -1;
            if (Sys->unk_03B[0xB] != 6 && Sys->unk_03B[0x1E] != 0) {
                load_req_player_face_once(arg0, arg0->unk_518[0x15] - 1);
            }
            copy_col_setbuffer(arg0->unk_548);
            break;
        }
        esel_same_char_ck(arg0);
        if (sp->unk_0A != 0) {
            arg0->unk_004 += 1;
            sp->unk_14[arg0->unk_548] = 1;
            arg0->timer = 8;
        }
        if (Sys->unk_03B[0xB] != 6 && Sys->unk_03B[0x1E] != 0) {
            load_req_player_face_once(arg0, arg0->unk_518[0x15] - 1);
        }
        break;
    case 2:
        t = arg0->timer - 1;
        arg0->timer = t;
        if (t <= 0) {
            arg0->unk_004 -= 1;
            arg0->timer = 0;
            sp->unk_14[arg0->unk_548] = 0;
        }
        break;
    case 3:
        t = arg0->timer - 1;
        arg0->timer = t;
        if (t <= 0) {
            arg0->unk_004 += 1;
        }
        break;
    case 4:
        arg0->unk_004 = 0;
        arg0->timer = 0;
        sp->unk_04[arg0->unk_548] += 1;
        break;
    }
}

static void esel_sel_ratio(PLW *arg0);
extern s8 sel_ratio_level_tbl[3][3][3];
void esel_ratio(PLW *arg0);
void esel_ratio(PLW *arg0);
void esel_ratio(PLW *arg0) {
    s8 st;
    s16 i;
    s16 t;
    u16 sw;
    s8 v;

    st = arg0->unk_004;
    switch (st) {
    case 0:
        if (*(s8 *)((u8 *)Sys + 0x12B) != 0) {
            for (i = 0; i < *(s8 *)((u8 *)Sys + 0x12B); i++) {
                v = *(s8 *)((u8 *)Sys + 0x175);
                if (v == 0) {
                    arg0->unk_518[0x10 + i] = 1;
                } else {
                    arg0->unk_518[0x10 + i] = v - 1;
                }
            }
            arg0->unk_518[0x10 + i] = -1;
            SelectWork.unk_04[arg0->unk_548] += 1;
            break;
        }
        arg0->unk_004 = st + 1;
        arg0->vel_y = 2;
        SelectWork.unk_14[arg0->unk_548] = 0;
    case 1:
        sw = arg0->unk_4EC[2];
        if (SelectWork.unk_0A == 0) {
            sw = 0x770;
        }
        if (arg0->unk_518[0x15] == 1) {
            sw = 0x770;
        }
        if (sw & 0x8770) {
            cs_snd_ok2(arg0->unk_548);
            arg0->unk_004 += 1;
            arg0->timer = 0x20;
            SelectWork.unk_14[arg0->unk_548] = 1;
            break;
        }
        esel_sel_ratio(arg0);
        break;
    case 2:
        t = arg0->timer - 1;
        arg0->timer = t;
        if (t <= 0) {
            arg0->unk_004 += 1;
        }
        break;
    case 3:
        arg0->unk_004 = 0;
        arg0->timer = 0;
        for (i = 0; i < 3; i++) {
            arg0->unk_518[0x10 + i] = sel_ratio_level_tbl[arg0->unk_518[0x15] - 1][SelectWork.unk_16[arg0->unk_548]][i];
        }
        SelectWork.unk_04[arg0->unk_548] += 1;
        break;
    }
}

void esel_tr_ratio(PLW *arg0);
void esel_tr_ratio(PLW *arg0) {
    u16 sw;
    u16 k;
    s16 t;

    switch (arg0->unk_004) {
    case 0:
        arg0->unk_004 += 1;
        arg0->vel_y = 4;
        SelectWork.unk_16[arg0->unk_548] = 1;
        SelectWork.unk_14[arg0->unk_548] = 0;
    case 1:
        sw = arg0->unk_4EC[2];
        if (sw & 0x8770) {
            cs_snd_ok2(arg0->unk_548);
            arg0->unk_004 += 1;
            arg0->timer = 0x20;
            SelectWork.unk_14[arg0->unk_548] = 1;
            break;
        }
        k = ((sw & 0xFFFFU) | (u16)arg0->unk_4EC[8]) & 0xC;
        if (k != 0) {
            if ((k & 8) && SelectWork.unk_16[arg0->unk_548] < 3) {
                cs_snd_cur3(arg0->unk_548);
                SelectWork.unk_16[arg0->unk_548] += 1;
            } else if ((k & 4) && SelectWork.unk_16[arg0->unk_548] > 0) {
                cs_snd_cur3(arg0->unk_548);
                SelectWork.unk_16[arg0->unk_548] -= 1;
            }
        }
        break;
    case 2:
        t = arg0->timer - 1;
        arg0->timer = t;
        if (t <= 0) {
            arg0->unk_004 += 1;
        }
        break;
    case 3:
        arg0->unk_004 = 0;
        arg0->timer = 0;
        arg0->unk_518[0x10] = SelectWork.unk_16[arg0->unk_548];
        SelectWork.unk_04[arg0->unk_548] += 1;
        break;
    }
}

extern s8 stage_type;
void esel_sel_stg(PLW *arg0);
void esel_stg(PLW *wk);
void esel_stg(PLW *wk) {
    PLW *opp;
    u16 lever;
    s8 t;

    opp = wk->opp;
    switch (wk->unk_004) {
    case 0:
        if (SelectWork.unk_04[wk->unk_548] != SelectWork.unk_04[wk->unk_548 ^ 1]) {
            return;
        }
        wk->unk_004++;
    case 1:
        wk->unk_004++;
        wk->timer = 0x10;
        wk->vel_y = 3;
        stage_type = 0xB;
        if (SelectWork.unk_1F == 3) {
            stage_type = 0xA;
        }
    case 2:
        if (--wk->timer > 0) {
            return;
        }
        wk->unk_004++;
        SelectWork.unk_14[wk->unk_548] = 0;
    case 3:
        if (opp->unk_004 > wk->unk_004) {
            wk->unk_004++;
            wk->timer = 0x20;
            SelectWork.unk_14[wk->unk_548] = 1;
            return;
        }
        lever = wk->unk_4EC[2];
        if (SelectWork.unk_0A == 0) {
            lever = 0x770;
        }
        if (lever & 0x8770) {
            cs_snd_ok2(wk->unk_548);
            wk->unk_004++;
            wk->timer = 0x20;
            SelectWork.unk_14[wk->unk_548] = 1;
            if (stage_type == 0xB) {
                stage_type = Rnd() % 11U;
                t = M2C_FIELD(Sys, s8 *, 0x179);
                if (!((1 << stage_type) & (((t & 1) ? 0x100 : 0) | 0xCFF | ((t & 2) ? 0x200 : 0)))) {
                    stage_type = (stage_type + 2) % 11;
                }
            }
            if (Sys->unk_03B[0x1E] != 0) {
                load_req(0);
                return;
            }
        } else {
            esel_sel_stg(wk);
        }
        return;
    case 4:
        if (--wk->timer <= 0) {
            wk->unk_004++;
        }
        return;
    case 5:
        wk->unk_004 = 0;
        wk->timer = 0;
        SelectWork.unk_04[wk->unk_548]++;
        if (SelectWork.unk_1F == 5) {
            SelectWork.unk_0A = 0xBB8;
        }
        return;
    }
}

extern u16 BATTLE_CNT;
void esel_netstg(PLW *wk);
void esel_netstg(PLW *wk) {
    PLW *opp;
    u16 lever;
    s8 t;

    opp = wk->opp;
    switch (wk->unk_004) {
    case 0:
        if (SelectWork.unk_04[wk->unk_548] != SelectWork.unk_04[wk->unk_548 ^ 1]) {
            return;
        }
        wk->unk_004++;
    case 1:
        wk->unk_004++;
        wk->timer = 0x10;
        wk->vel_y = 3;
        stage_type = 0xB;
        SelectWork.unk_08 = (BATTLE_CNT + 1) % 2;
        SelectWork.unk_1B = Rnd() % 11U;
    case 2:
        if (--wk->timer > 0) {
            return;
        }
        wk->unk_004++;
        SelectWork.unk_14[wk->unk_548] = 0;
    case 3:
        if (opp->unk_004 > wk->unk_004) {
            wk->unk_004++;
            wk->timer = 0x20;
            SelectWork.unk_14[wk->unk_548] = 1;
            return;
        }
        if (SelectWork.unk_08 != wk->unk_548) {
            return;
        }
        SelectWork.unk_1B = (SelectWork.unk_1B + 1) % 11;
        lever = wk->unk_4EC[2];
        if (SelectWork.unk_0A == 0) {
            lever = 0x770;
        }
        if (lever & 0x8770) {
            cs_snd_ok2(wk->unk_548);
            wk->unk_004++;
            wk->timer = 0x20;
            SelectWork.unk_14[wk->unk_548] = 1;
            if (stage_type == 0xB) {
                stage_type = SelectWork.unk_1B;
                t = M2C_FIELD(Sys, s8 *, 0x179);
                if (!((1 << stage_type) & (((t & 1) ? 0x100 : 0) | 0xCFF | ((t & 2) ? 0x200 : 0)))) {
                    stage_type = (stage_type + 2) % 11;
                }
            }
            if (Sys->unk_03B[0x1E] != 0) {
                load_req(0);
                return;
            }
        } else {
            esel_sel_stg(wk);
        }
        return;
    case 4:
        if (--wk->timer <= 0) {
            wk->unk_004++;
        }
        return;
    case 5:
        wk->unk_004 = 0;
        wk->timer = 0;
        SelectWork.unk_04[wk->unk_548]++;
        if (SelectWork.unk_1F == 5) {
            SelectWork.unk_0A = 0xBB8;
        }
        SelectWork.unk_08 = 0;
        SelectWork.unk_1B = 0;
        return;
    }
}

static void esel_sel_handi(PLW *arg0);
void esel_handi(PLW *arg0);
void esel_handi(PLW *arg0) {
    s8 st;
    s16 t;

    st = arg0->unk_004;
    switch (st) {
    case 0:
        arg0->unk_004 = st + 1;
        SelectWork.unk_06[arg0->unk_548] = 8;
        arg0->vel_y = 5;
        if (arg0->unk_548 == 0) {
            arg0->acc_y = 2;
        } else {
            arg0->acc_y = 1;
        }
        SelectWork.unk_14[arg0->unk_548] = 0;
    case 1:
        if (arg0->unk_4EC[2] & 0x8770) {
            cs_snd_ok2(arg0->unk_548);
            *(u8 *)(arg0->unk_548 + (s32)Sys + 0x160) = SelectWork.unk_06[arg0->unk_548];
            arg0->unk_004 += 1;
            arg0->timer = 0x20;
            SelectWork.unk_14[arg0->unk_548] = 1;
            break;
        }
        esel_sel_handi(arg0);
        break;
    case 2:
        t = arg0->timer - 1;
        arg0->timer = t;
        if (t <= 0) {
            arg0->unk_004 += 1;
        }
        break;
    case 3:
        arg0->unk_004 = 0;
        arg0->timer = 0;
        arg0->acc_y = 0;
        SelectWork.unk_04[arg0->unk_548] += 1;
        break;
    }
}

void esel_cng(PLW *arg0);
void esel_cng(PLW *arg0)
{
  PLW *opp;
  unsigned short new_var;
  u8 *p;
  opp = arg0->opp;
  ((u8 *) (&SelectWork.unk_04))[arg0->unk_548] += 1;
  CS_Train_Work.unk_1B ^= 1;
  new_var = *((u8 *) (&opp->unk_4D2[6]));
  SelectWork.unk_1C |= new_var;
  p = &((u8 *) (&SelectWork.unk_04))[opp->unk_548];
  if ((*p) == 0)
  {
    *p += 1;
  }
}

void esel_end(void *arg0);
void esel_end(void *arg0) {
    s8 t;
    u8 *w = (u8 *)arg0;

    switch (*(s8 *)(w + 7)) {
    case 0:
        *(s8 *)(w + 7) = *(s8 *)(w + 7) + 1;
        *(s16 *)(w + 0x1C) = 0x20;
        return;
    case 1:
        *(s16 *)(w + 0x1C) = *(s16 *)(w + 0x1C) - 1;
        if (*(s16 *)(w + 0x1C) < 2) {
            Sys->unk_000[0x2E] = 1;
        }
        if (*(s16 *)(w + 0x1C) <= 0) {
            *(s16 *)(w + 0x1C) = 0;
        default:
            if (SelectWork.unk_1C == 3) {
                t = *(s8 *)(w + 0x548);
                if ((SelectWork.unk_04[t] == SelectWork.unk_04[(t ^ 1)]) && (SelectWork.unk_00 == 2)) {
                    SelectWork.unk_00 = SelectWork.unk_00 + 1;
                }
            } else {
                SelectWork.unk_00 += 1;
            }
            *(s8 *)(w + 7) = 0;
            if (Sys->unk_03B[0xB] == 5) {
                com_load_set(1);
            }
        }
        return;
    }
}

static s32 esel_char_exit_ck(void *arg0) {
    s32 var_v0;
    s8 temp_a3;
    u8 *base = (u8 *)&SelectWork;

    var_v0 = 0;
    if ((s8)SelectWork.unk_18 == 0) {
        temp_a3 = M2C_FIELD(arg0, s8 *, 0x52D);
        if (temp_a3 >= 3) {
            var_v0 = 1;
            goto block_11;
        }
        if ((temp_a3 > 1) && ((base + M2C_FIELD(arg0, s8 *, 0x548))[6] == 0x30)) {
            var_v0 = 1;
            goto block_11;
        }
        if ((temp_a3 != 0) && (M2C_FIELD(arg0, s8 *, 1) == 0x30)) {
            var_v0 = 1;
            goto block_11;
        }
    } else if (M2C_FIELD(arg0, s8 *, 0x52D) == (s8)SelectWork.unk_18) {
        var_v0 = 1;
block_11:;
    }
    return var_v0;
}

extern s8 anon_182_003D71B0[][12];
extern s8 D_003D71CF[][12];
static void setbit_sel_ok_player(PLW *wk, s32 *b);
static void cs_snd_chrcur();
void esel_sel_crs(PLW *wk) {
    s32 b[2];
    u16 sw;
    s32 lv;
    s16 d1;
    s16 d0;
    s8 pl;
    s8 c;
    s8 id;
    s8 prev;
    s8 old;

    lv = *(s16 *)wk->unk_4EC & 0xF;
    if (lv == 0) {
        return;
    }
    pl = wk->unk_548;
    d1 = d0 = 0;
    b[0] = -1;
    b[1] = 0xFFFF;
    b[1] |= 0x10000;
    if (SelectWork.unk_1F != 4) {
        b[1] |= 0x20000;
        b[1] |= 0x40000;
    }
    sw = lv;
    if ((sw & 5) == 5) {
        d1 -= 4;
    } else if ((sw & 6) == 6) {
        d0 -= 4;
    } else if ((sw & 9) == 9) {
        d0 = 4;
    } else if ((sw & 0xA) == 0xA) {
        d1 = 4;
    } else if ((sw & 1) == 1) {
        d1 -= 4;
        d0 = 4;
    } else if ((sw & 2) == 2) {
        d1 = 4;
        d0 -= 4;
    } else if ((sw & 4) == 4) {
        d1 -= 4;
        d0 -= 4;
    } else {
        d1 = 4;
        d0 = 4;
    }
    cursor_point[pl][1] += d1;
    cursor_point[pl][0] += d0;
    if (cursor_point[pl][1] < 0 && cursor_point[pl][0] < 0) {
        c = anon_182_003D71B0[SelectWork.unk_0E[pl][1] + 1][SelectWork.unk_0E[pl][0] + 7];
        if ((1 << (c % 32)) & b[c / 32]) {
            SelectWork.unk_0E[pl][1]--;
            SelectWork.unk_0E[pl][0]--;
            cursor_point[pl][1] = 0x2C;
            cursor_point[pl][0] = 0x2C;
        } else {
            c = anon_182_003D71B0[SelectWork.unk_0E[pl][1] + 1][SelectWork.unk_0E[pl][0] + 8];
            if ((1 << (c % 32)) & b[c / 32]) {
                SelectWork.unk_0E[pl][1]--;
                cursor_point[pl][1] = 0x2C;
                cursor_point[pl][0] = 0;
            } else {
                c = D_003D71CF[SelectWork.unk_0E[pl][1]][SelectWork.unk_0E[pl][0]];
                if ((1 << (c % 32)) & b[c / 32]) {
                    SelectWork.unk_0E[pl][0]--;
                    cursor_point[pl][1] = 0;
                    cursor_point[pl][0] = 0x2C;
                } else {
                    cursor_point[pl][1] = 0;
                    cursor_point[pl][0] = 0;
                }
            }
        }
    } else if (cursor_point[pl][1] >= 0x30 && cursor_point[pl][0] >= 0x30) {
        c = cursor_id_003D71D0[SelectWork.unk_0E[pl][1] + 1][SelectWork.unk_0E[pl][0] + 1];
        if ((1 << (c % 32)) & b[c / 32]) {
            SelectWork.unk_0E[pl][1]++;
            SelectWork.unk_0E[pl][0]++;
            cursor_point[pl][1] = 0;
            cursor_point[pl][0] = 0;
        } else {
            c = cursor_id_003D71D0[SelectWork.unk_0E[pl][1] + 1][SelectWork.unk_0E[pl][0]];
            if ((1 << (c % 32)) & b[c / 32]) {
                SelectWork.unk_0E[pl][1]++;
                cursor_point[pl][1] = 0;
                cursor_point[pl][0] = 0x2C;
            } else {
                c = cursor_id_003D71D0[SelectWork.unk_0E[pl][1]][SelectWork.unk_0E[pl][0] + 1];
                if ((1 << (c % 32)) & b[c / 32]) {
                    SelectWork.unk_0E[pl][0]++;
                    cursor_point[pl][1] = 0x2C;
                    cursor_point[pl][0] = 0;
                } else {
                    cursor_point[pl][1] = 0x2C;
                    cursor_point[pl][0] = 0x2C;
                }
            }
        }
    } else if (cursor_point[pl][1] >= 0x30 && cursor_point[pl][0] < 0) {
        c = cursor_id_003D71D0[SelectWork.unk_0E[pl][1] + 1][SelectWork.unk_0E[pl][0] - 1];
        if ((1 << (c % 32)) & b[c / 32]) {
            SelectWork.unk_0E[pl][1]++;
            SelectWork.unk_0E[pl][0]--;
            cursor_point[pl][1] = 0;
            cursor_point[pl][0] = 0x2C;
        } else {
            c = cursor_id_003D71D0[SelectWork.unk_0E[pl][1] + 1][SelectWork.unk_0E[pl][0]];
            if ((1 << (c % 32)) & b[c / 32]) {
                SelectWork.unk_0E[pl][1]++;
                cursor_point[pl][1] = 0;
                cursor_point[pl][0] = 0;
            } else {
                c = D_003D71CF[SelectWork.unk_0E[pl][1]][SelectWork.unk_0E[pl][0]];
                if ((1 << (c % 32)) & b[c / 32]) {
                    SelectWork.unk_0E[pl][0]--;
                    cursor_point[pl][1] = 0x2C;
                    cursor_point[pl][0] = 0x2C;
                } else {
                    cursor_point[pl][1] = 0x2C;
                    cursor_point[pl][0] = 0;
                }
            }
        }
    } else if (cursor_point[pl][1] < 0 && cursor_point[pl][0] >= 0x30) {
        c = anon_182_003D71B0[SelectWork.unk_0E[pl][1] + 1][SelectWork.unk_0E[pl][0] + 9];
        if ((1 << (c % 32)) & b[c / 32]) {
            SelectWork.unk_0E[pl][1]--;
            SelectWork.unk_0E[pl][0]++;
            cursor_point[pl][1] = 0x2C;
            cursor_point[pl][0] = 0;
        } else {
            c = anon_182_003D71B0[SelectWork.unk_0E[pl][1] + 1][SelectWork.unk_0E[pl][0] + 8];
            if ((1 << (c % 32)) & b[c / 32]) {
                SelectWork.unk_0E[pl][1]--;
                cursor_point[pl][1] = 0x2C;
                cursor_point[pl][1] = 0x2C;
            } else {
                c = cursor_id_003D71D0[SelectWork.unk_0E[pl][1]][SelectWork.unk_0E[pl][0] + 1];
                if ((1 << (c % 32)) & b[c / 32]) {
                    SelectWork.unk_0E[pl][0]++;
                    cursor_point[pl][1] = 0;
                    cursor_point[pl][0] = 0;
                } else {
                    cursor_point[pl][1] = 0;
                    cursor_point[pl][0] = 0x2C;
                }
            }
        }
    } else if (cursor_point[pl][1] < 0) {
        cursor_point[pl][1] = 0;
        c = anon_182_003D71B0[SelectWork.unk_0E[pl][1] + 1][SelectWork.unk_0E[pl][0] + 8];
        if ((1 << (c % 32)) & b[c / 32]) {
            SelectWork.unk_0E[pl][1]--;
            cursor_point[pl][1] = 0x2C;
        } else {
            if ((sw & 5) == 5) {
                cursor_point[pl][0] += 4;
                if (cursor_point[pl][0] >= 0x30) {
                    cursor_point[pl][0] = 0x2C;
                    c = anon_182_003D71B0[SelectWork.unk_0E[pl][1] + 1][SelectWork.unk_0E[pl][0] + 9];
                    if ((1 << (c % 32)) & b[c / 32]) {
                        SelectWork.unk_0E[pl][1]--;
                        SelectWork.unk_0E[pl][0]++;
                        cursor_point[pl][1] = 0x2C;
                        cursor_point[pl][0] = 0;
                    } else {
                        c = cursor_id_003D71D0[SelectWork.unk_0E[pl][1]][SelectWork.unk_0E[pl][0] + 1];
                        if ((1 << (c % 32)) & b[c / 32]) {
                            SelectWork.unk_0E[pl][0]++;
                            cursor_point[pl][0] = 0;
                        }
                    }
                }
            }
        }
    } else if (cursor_point[pl][0] < 0) {
        cursor_point[pl][0] = 0;
        c = D_003D71CF[SelectWork.unk_0E[pl][1]][SelectWork.unk_0E[pl][0]];
        if ((1 << (c % 32)) & b[c / 32]) {
            SelectWork.unk_0E[pl][0]--;
            cursor_point[pl][0] = 0x2C;
        } else {
            if ((sw & 6) == 6) {
                cursor_point[pl][1] += 4;
                if (cursor_point[pl][1] >= 0x30) {
                    cursor_point[pl][1] = 0x2C;
                    c = cursor_id_003D71D0[SelectWork.unk_0E[pl][1] + 1][SelectWork.unk_0E[pl][0] - 1];
                    if ((1 << (c % 32)) & b[c / 32]) {
                        SelectWork.unk_0E[pl][1]++;
                        SelectWork.unk_0E[pl][0]--;
                        cursor_point[pl][1] = 0;
                        cursor_point[pl][0] = 0x2C;
                    } else {
                        c = cursor_id_003D71D0[SelectWork.unk_0E[pl][1] + 1][SelectWork.unk_0E[pl][0]];
                        if ((1 << (c % 32)) & b[c / 32]) {
                            SelectWork.unk_0E[pl][1]++;
                            cursor_point[pl][1] = 0;
                        }
                    }
                }
            }
        }
    } else if (cursor_point[pl][1] >= 0x30) {
        cursor_point[pl][1] = 0x2C;
        c = cursor_id_003D71D0[SelectWork.unk_0E[pl][1] + 1][SelectWork.unk_0E[pl][0]];
        if ((1 << (c % 32)) & b[c / 32]) {
            SelectWork.unk_0E[pl][1]++;
            cursor_point[pl][1] = 0;
        } else {
            if ((sw & 10) == 10) {
                cursor_point[pl][0] -= 4;
                if (cursor_point[pl][0] < 0) {
                    cursor_point[pl][0] = 0;
                    c = cursor_id_003D71D0[SelectWork.unk_0E[pl][1] + 1][SelectWork.unk_0E[pl][0] - 1];
                    if ((1 << (c % 32)) & b[c / 32]) {
                        SelectWork.unk_0E[pl][1]++;
                        SelectWork.unk_0E[pl][0]--;
                        cursor_point[pl][1] = 0;
                        cursor_point[pl][0] = 0x2C;
                    } else {
                        c = D_003D71CF[SelectWork.unk_0E[pl][1]][SelectWork.unk_0E[pl][0]];
                        if ((1 << (c % 32)) & b[c / 32]) {
                            SelectWork.unk_0E[pl][0]--;
                            cursor_point[pl][0] = 0x2C;
                        }
                    }
                }
            }
        }
    } else if (cursor_point[pl][0] >= 0x30) {
        cursor_point[pl][0] = 0x2C;
        c = cursor_id_003D71D0[SelectWork.unk_0E[pl][1]][SelectWork.unk_0E[pl][0] + 1];
        if ((1 << (c % 32)) & b[c / 32]) {
            SelectWork.unk_0E[pl][0]++;
            cursor_point[pl][0] = 0;
        } else {
            if ((sw & 9) == 9) {
                cursor_point[pl][1] -= 4;
                if (cursor_point[pl][1] < 0) {
                    cursor_point[pl][1] = 0;
                    c = anon_182_003D71B0[SelectWork.unk_0E[pl][1] + 1][SelectWork.unk_0E[pl][0] + 9];
                    if ((1 << (c % 32)) & b[c / 32]) {
                        SelectWork.unk_0E[pl][1]--;
                        SelectWork.unk_0E[pl][0]++;
                        cursor_point[pl][1] = 0x2C;
                        cursor_point[pl][0] = 0;
                    } else {
                        c = anon_182_003D71B0[SelectWork.unk_0E[pl][1] + 1][SelectWork.unk_0E[pl][0] + 8];
                        if ((1 << (c % 32)) & b[c / 32]) {
                            SelectWork.unk_0E[pl][1]--;
                            cursor_point[pl][1] = 0x2C;
                        }
                    }
                }
            }
        }
    }
    old = wk->unk_001;
    id = cursor_id_003D71D0[SelectWork.unk_0E[pl][1]][SelectWork.unk_0E[pl][0]];
    prev = (s8)SelectWork.unk_06[pl];
    SelectWork.unk_06[pl] = id;
    setbit_sel_ok_player(wk, b);
    if (!((1 << (id % 32)) & b[id / 32]) && (prev == 0x31 || prev == 0x32)) {
        wk->acc_x = prev;
        return;
    }
    if ((1 << (id % 32)) & b[id / 32]) {
        if (id < 0x30 || id == 0x30) {
            wk->unk_001 = id;
            wk->acc_x = 0;
        }
    }
    if (wk->unk_001 != old) {
        cs_snd_chrcur(wk->unk_548, wk->unk_548);
    }
}


static void setbit_sel_ok_player(PLW *wk, s32 *b);
static void setbit_sel_ok_player(PLW *wk, s32 *b) {
    s32 i;
    s8 c;

    b[0] = *(s32 *)((u8 *)Sys + 0x164);
    b[1] = *(s32 *)((u8 *)Sys + 0x168);
    if (Sys->unk_126[5] != 0 || wk->unk_518[0x15] == 0) {
        b[1] &= ~0x10000;
    } else {
        b[1] |= 0x10000;
    }
    if (SelectWork.unk_1F != 4) {
        b[1] |= 0x20000;
        b[1] |= 0x40000;
    }
    if (Sys->unk_137[0] == 0 && wk->unk_518[0x15] != 0) {
        for (i = 0; i < wk->unk_518[0x15]; i++) {
            c = wk->unk_518[4 + i];
            b[c / 32] &= ~(1 << (c % 32));
        }
    }
}

static void cs_snd_chrcur();
s8 esel_rnd_same_char_ck(void *, s8, s64, s32);
static void esel_char_rnd(PLW *arg0) {
    s8 idx;
    s8 prev;
    s32 flag;
    u8 t;
    u8 *q;
    u8 tv;
    s8 sv;

    idx = arg0->unk_548;
    t = SelectWork.unk_06[idx];
    if (t == 0x31 || t == 0x32 || arg0->acc_x != 0) {
        q = &SelectWork.unk_19[idx];
        tv = SelectWork.unk_19[idx];
        tv -= 1;
        SelectWork.unk_19[idx] = tv;
        if ((tv & 0xFF) <= 0) {
            SelectWork.unk_19[arg0->unk_548] = 4;
            prev = SelectWork.unk_1D[arg0->unk_548];
            flag = Sys->unk_137[0];
            if (M2C_FIELD(Sys, s32 *, 0x1C) % 3 != 0) {
                flag = 0;
            }
            SelectWork.unk_1D[arg0->unk_548] = esel_rnd_same_char_ck(arg0, Rnd() % 48U, prev, flag);
            sv = ((s8 *)SelectWork.unk_1D)[arg0->unk_548];
            arg0->unk_001 = sv;
            idx = arg0->unk_548;
            cs_snd_chrcur(idx, idx);
        }
    }
}


s8 esel_rnd_same_char_ck(void *arg0, s8 arg1, s64 arg2, s32 arg3) {
    struct { u8 pad[0x51C]; s8 ch[0x11]; s8 n; } *w = arg0;
    s32 mask[2];
    s8 i;
    s8 ch;
    s8 q;
    s8 r;
    s8 n;

    mask[0] = M2C_FIELD(Sys, s32 *, 0x164);
    mask[1] = M2C_FIELD(Sys, s32 *, 0x168);
    if (arg3 == 0 && (n = w->n) != 0) {
        for (i = 0; i < n; i++) {
            ch = w->ch[i];
            q = ch / 32;
            r = ch % 32;
            mask[q] &= ~(1 << r);
        }
    }
    for (i = 0; i < 48; i++) {
        q = arg1 / 32;
        r = arg1 % 32;
        if (((1 << r) & mask[q]) && (s8)arg2 != arg1) {
            break;
        }
        arg1 = (arg1 + 1) % 48;
    }
    return arg1;
}


s32 esel_color_set(PLW *wk, s32 arg1);
extern s8 USER_PL_ID;
extern u8 *CS_net_vsconf;
extern s32 ColPlayer[2];
void send_col_setbuffer(s32 arg0, s32 arg1, s32 arg2);
void esel_sel_col(PLW *wk, u16 sw) {
    s8 a;
    s32 mask;
    s8 b;
    s32 sy;
    s32 pl;

    sw = (u16)((u32)sw & 0x8770);
    if (sw == 0) {
        return;
    }
    if (SelectWork.unk_06[pl = wk->unk_548] == 0x30 && Sys->unk_126[5] == 0 && wk->unk_518[0x15] != 0) {
        wk->unk_518[(s8)wk->unk_518[0x15] + 4] = -1;
        wk->unk_001 = -1;
        return;
    }
    switch ((u16)sw) {
    case 0x100:
        wk->unk_518[8 + wk->unk_518[0x15]] = esel_color_set(wk, 0);
        break;
    case 0x200:
        wk->unk_518[8 + wk->unk_518[0x15]] = esel_color_set(wk, 1);
        break;
    case 0x400:
        wk->unk_518[8 + wk->unk_518[0x15]] = esel_color_set(wk, 2);
        break;
    case 0x10:
        wk->unk_518[8 + wk->unk_518[0x15]] = esel_color_set(wk, 3);
        break;
    case 0x20:
        wk->unk_518[8 + wk->unk_518[0x15]] = esel_color_set(wk, 4);
        break;
    case 0x40:
        wk->unk_518[8 + wk->unk_518[0x15]] = esel_color_set(wk, 5);
        break;
    case 0x700:
        wk->unk_518[8 + wk->unk_518[0x15]] = esel_color_set(wk, 6);
        break;
    case 0x70:
        wk->unk_518[8 + wk->unk_518[0x15]] = esel_color_set(wk, 7);
        break;
    case 0x8000:
        if ((sy = (s32)Sys), ((SYS *)sy)->unk_03B[0xFD] != 0) {
            a = wk->unk_001 / 32;
            b = wk->unk_001 % 32;
            if (((SYS *)sy)->unk_03B[0xB] != 5) {
                mask = ((s32 *)((a << 2) + sy))[0x5B];
            } else if (USER_PL_ID == pl) {
                mask = ColPlayer[a];
            } else {
                mask = ((s32 *)((a << 2) + (sy = (s32)CS_net_vsconf)))[0x78];
            }
            if (mask & (1 << b)) {
                wk->unk_518[8 + wk->unk_518[0x15]] = esel_color_set(wk, 8);
            } else {
                wk->unk_518[8 + wk->unk_518[0x15]] = esel_color_set(wk, 0);
            }
        } else {
            wk->unk_518[8 + wk->unk_518[0x15]] = esel_color_set(wk, 0);
        }
        break;
    default:
        wk->unk_518[8 + wk->unk_518[0x15]] = esel_color_set(wk, 0);
        break;
    }
    send_col_setbuffer(wk->unk_548, wk->unk_518[0x15], wk->unk_518[8 + wk->unk_518[0x15]]);
}

s32 esel_color_set(PLW *wk, s32 arg1);
s32 esel_color_set(PLW *wk, s32 arg1) {
    s8 n = wk->unk_518[0x15];
    PLW *o = wk->opp;
    s32 col = wk->unk_518[4 + n];
    s16 mask = 0;
    s32 i;
    s32 n2;

    if (Sys->unk_137[0] != 0 && n != 0) {
        for (i = 0; i < n; i++) {
            if (wk->unk_518[4 + i] == (s8)col) {
                mask |= 1 << wk->unk_518[8 + i];
            }
        }
    }
    n2 = o->unk_518[0x15];
    if (n2 != 0 && (SelectWork.unk_1C | Sys->unk_03B[0xC8]) == 3) {
        for (i = 0; i < (s8)n2; i++) {
            if (o->unk_518[4 + i] == (s8)col) {
                if (SelectWork.unk_1F == 5) {
                    if (o->unk_518[8 + i] != 8) {
                        mask |= 1 << o->unk_518[8 + i];
                    }
                } else {
                    mask |= 1 << o->unk_518[8 + i];
                }
            }
        }
    }
    if (!(mask & (1 << (s8)arg1))) {
        return arg1;
    }
    for (i = 0; i < 8; i++) {
        if (!(mask & (1 << i))) {
            return i;
        }
    }
    return 0;
}

extern s8 anon_182_003D71B0[][12];
extern s8 D_003D71CF[][12];
static void esel_same_char_ck(PLW *wk) {
    s32 b[2];
    s32 m[2];
    s8 i;
    s8 j;
    s8 c;
    s8 k;
    s32 found;
    u8 t;

    if (SelectWork.unk_06[wk->unk_548] == 0x30 && SelectWork.unk_18 == 0 && esel_crs_seek(wk->unk_548, 0x30) != 0) {
        wk->unk_001 = 0x30;
        wk->acc_x = 0;
        return;
    }
    t = SelectWork.unk_06[wk->unk_548];
    if (t == 0x31 || t == 0x32 || wk->acc_x != 0) {
        return;
    }
    if (Sys->unk_137[0] != 0) {
        return;
    }
    setbit_sel_ok_player(wk, b);
    i = ((s8 *)&SelectWork.unk_0E[0][1])[wk->unk_548 * 2];
    j = ((s8 *)&SelectWork.unk_0E[0][0])[wk->unk_548 * 2];
    found = 0;
    if (i < 12 - j) {
        c = cursor_id_003D71D0[i + 1][j + 1];
        if ((1 << (c % 32)) & b[c / 32]) {
            ((s8 *)&SelectWork.unk_0E[0][1])[wk->unk_548 * 2]++;
            ((s8 *)&SelectWork.unk_0E[0][0])[wk->unk_548 * 2]++;
            found = 1;
        }
    } else {
        c = anon_182_003D71B0[i + 1][j + 7];
        if ((1 << (c % 32)) & b[c / 32]) {
            ((s8 *)&SelectWork.unk_0E[0][1])[wk->unk_548 * 2]--;
            ((s8 *)&SelectWork.unk_0E[0][0])[wk->unk_548 * 2]--;
            found = 1;
        }
    }
    if (found) goto end;
    c = cursor_id_003D71D0[i + 1][j + 1];
    if ((1 << (c % 32)) & b[c / 32]) {
        ((s8 *)&SelectWork.unk_0E[0][1])[wk->unk_548 * 2]++;
        ((s8 *)&SelectWork.unk_0E[0][0])[wk->unk_548 * 2]++;
        goto end;
    }
    c = anon_182_003D71B0[i + 1][j + 7];
    if ((1 << (c % 32)) & b[c / 32]) {
        ((s8 *)&SelectWork.unk_0E[0][1])[wk->unk_548 * 2]--;
        ((s8 *)&SelectWork.unk_0E[0][0])[wk->unk_548 * 2]--;
        goto end;
    }
    c = cursor_id_003D71D0[i + 1][j - 1];
    if ((1 << (c % 32)) & b[c / 32]) {
        ((s8 *)&SelectWork.unk_0E[0][1])[wk->unk_548 * 2]++;
        ((s8 *)&SelectWork.unk_0E[0][0])[wk->unk_548 * 2]--;
        goto end;
    }
    c = anon_182_003D71B0[i + 1][j + 9];
    if ((1 << (c % 32)) & b[c / 32]) {
        ((s8 *)&SelectWork.unk_0E[0][1])[wk->unk_548 * 2]--;
        ((s8 *)&SelectWork.unk_0E[0][0])[wk->unk_548 * 2]++;
        goto end;
    }
    c = cursor_id_003D71D0[i][j + 1];
    if ((1 << (c % 32)) & b[c / 32]) {
        ((s8 *)&SelectWork.unk_0E[0][0])[wk->unk_548 * 2]++;
        goto end;
    }
    c = D_003D71CF[i][j];
    if ((1 << (c % 32)) & b[c / 32]) {
        ((s8 *)&SelectWork.unk_0E[0][0])[wk->unk_548 * 2]--;
        goto end;
    }
    c = cursor_id_003D71D0[i + 1][j];
    if ((1 << (c % 32)) & b[c / 32]) {
        ((s8 *)&SelectWork.unk_0E[0][1])[wk->unk_548 * 2]++;
        goto end;
    }
    c = anon_182_003D71B0[i + 1][j + 8];
    if ((1 << (c % 32)) & b[c / 32]) {
        ((s8 *)&SelectWork.unk_0E[0][1])[wk->unk_548 * 2]--;
        goto end;
    }
    found = 0;
    for (k = 1; i + k < 12; k++) {
        c = cursor_id_003D71D0[k + i][j + k];
        if ((1 << (c % 32)) & b[c / 32]) {
            ((s8 *)&SelectWork.unk_0E[0][1])[wk->unk_548 * 2] = i + k;
            ((s8 *)&SelectWork.unk_0E[0][0])[wk->unk_548 * 2] = j + k;
            found = 1;
            break;
        }
    }
    if (found) goto end;
    for (k = -1; i + k > 0; k--) {
        c = cursor_id_003D71D0[i + k][j + k];
        if ((1 << (c % 32)) & b[c / 32]) {
            ((s8 *)&SelectWork.unk_0E[0][1])[wk->unk_548 * 2] = i + k;
            ((s8 *)&SelectWork.unk_0E[0][0])[wk->unk_548 * 2] = j + k;
            found = 1;
            break;
        }
    }
    if (found) goto end;
    for (k = 1; i + k < 12; k++) {
        c = cursor_id_003D71D0[i + k][j - k];
        if ((1 << (c % 32)) & b[c / 32]) {
            ((s8 *)&SelectWork.unk_0E[0][1])[wk->unk_548 * 2] = i + k;
            ((s8 *)&SelectWork.unk_0E[0][1])[wk->unk_548 * 2] = j - k;
            found = 1;
            break;
        }
    }
    if (found) goto end;
    for (k = -1; i + k > 0; k--) {
        c = cursor_id_003D71D0[i + k][j - k];
        if ((1 << (c % 32)) & b[c / 32]) {
            ((s8 *)&SelectWork.unk_0E[0][1])[wk->unk_548 * 2] = i + k;
            ((s8 *)&SelectWork.unk_0E[0][1])[wk->unk_548 * 2] = j - k;
            found = 1;
            break;
        }
    }
    if (found) goto end;
    if (wk->unk_548 == 0) {
        m[0] = b[0] & 0xFFFF;
        m[1] = b[1] & 0xB03B;
    } else {
        m[0] = b[0] & 0xFFFF0000;
        m[1] = b[1] & 0x4FC4;
    }
    for (c = 0; c < 0x30; c++) {
        if ((1 << (c % 32)) & m[c / 32]) {
            if (esel_crs_seek(wk->unk_548, c) != 0) {
                found = 1;
                break;
            }
        }
    }
    if (found) goto end;
    if (wk->unk_548 == 1) {
        m[0] = b[0] & 0xFFFF;
        m[1] = b[1] & 0xB03B;
    } else {
        m[0] = b[0] & 0xFFFF0000;
        m[1] = b[1] & 0x4FC4;
    }
    for (c = 0; c < 0x30; c++) {
        if ((1 << (c % 32)) & m[c / 32]) {
            if (esel_crs_seek(wk->unk_548, c) != 0) {
                break;
            }
        }
    }
end:
    c = cursor_id_003D71D0[((s8 *)&SelectWork.unk_0E[0][1])[wk->unk_548 * 2]][((s8 *)&SelectWork.unk_0E[0][0])[wk->unk_548 * 2]];
    SelectWork.unk_06[wk->unk_548] = c;
    if (c < 0x30 || c == 0x30) {
        wk->unk_001 = c;
    }
}

static void esel_sel_gv_sub0(s8 *buf, s8 *n, s8 slot);
static void esel_sel_gv(PLW *arg0) {
#pragma divbyzerocheck on
    s8 buf[15];
    s8 n;
    u16 lev;
    u16 sw;
    s8 old;
    u16 *p;

    old = arg0->unk_518[0x14];
    p = arg0->unk_4EC;
    lev = p[2];
    sw = (lev | p[8]) & 3;
    n = 0;
    esel_sel_gv_sub0(buf, &n, arg0->unk_548);
    if ((u16)(lev & 0x8000)) {
        ((s8 *)SelectWork.unk_1D)[arg0->unk_548] ^= 1;
    }
    if (((s8 *)SelectWork.unk_1D)[arg0->unk_548] != 0) {
        if (--SelectWork.unk_19[arg0->unk_548] <= 0) {
            SelectWork.unk_19[arg0->unk_548] = 4;
            SelectWork.unk_12[arg0->unk_548] = (SelectWork.unk_12[arg0->unk_548] + n - 1) % n;
        }
    } else if (sw & 1) {
        SelectWork.unk_12[arg0->unk_548] = (SelectWork.unk_12[arg0->unk_548] + n - 1) % n;
    } else if (sw & 2) {
        SelectWork.unk_12[arg0->unk_548] = (SelectWork.unk_12[arg0->unk_548] + 1) % n;
    }
    arg0->unk_518[0x14] = buf[SelectWork.unk_12[arg0->unk_548]];
    if (old != arg0->unk_518[0x14]) {
        cs_snd_cur3(arg0->unk_548);
    }
}

extern s8 USER_PL_ID;
extern CS_OPTION_WORK CS_Option_Work;
extern u8 CS_Groove_Work[];
extern u8 *CS_net_vsconf;
s32 ex_usable_check(void *arg0);
static void esel_sel_gv_sub0(s8 *buf, s8 *n, s8 slot) {
    s8 k;
    s8 i;
    u8 *p;

    k = 0;
    if (*(s8 *)((u8 *)Sys + 0x174) == 0) {
        for (i = 0; i < 6; i++) {
            buf[i] = i;
            k++;
        }
    } else {
        for (i = 0; i < 6; i++) {
            if (*(s8 *)((u8 *)Sys + 0x174) & (1 << i)) {
                buf[k] = i;
                k++;
            }
        }
    }
    if (Sys->unk_03B[0xB] != 5) {
        if (Sys->unk_137[2] != 0) {
            for (i = 0; i < 2; i++) {
                buf[k] = i + 6;
                k++;
            }
        }
    } else if (Sys->unk_137[2] != 0) {
        if (USER_PL_ID == player_work[slot].unk_548) {
            if (CS_Option_Work.unk_00[0xA] != 0) {
                p = CS_Groove_Work;
                for (i = 0; i < 2; i++, p += 0x14) {
                    if (ex_usable_check(p)) {
                        buf[k] = i + 6;
                        k++;
                    }
                }
            }
        } else if ((s8)CS_net_vsconf[0x202] == 2) {
            for (i = 0; i < 2; i++) {
                if (ex_usable_check(CS_net_vsconf + 0x200 + i * 0x14)) {
                    buf[k] = i + 6;
                    k++;
                }
            }
        }
    }
    *n = k;
}

static s32 esel_sel_gv_inick(void *arg0) {
    s32 var_a2;
    s32 var_a3;
    s8 t0;

    if (Sys->unk_03B[0x139] == 0) {
        M2C_FIELD(arg0, s8 *, 0x52C) = 0;
        return 0;
    }
    var_a3 = 0;
    for (var_a2 = 7; var_a2 >= 0; var_a2--) {
        if (Sys->unk_03B[0x139] & (1 << var_a2)) {
            t0 = var_a2;
            var_a3 += 1;
        }
    }
    M2C_FIELD(arg0, s8 *, 0x52C) = t0;
    return var_a3 == 1;
}

static void esel_sel_ratio(PLW *arg0)
{
  s32 temp_v1_2;
  s32 var_v1;
  s8 *temp_a3;
  s8 temp_a1;
  s8 temp_a2;
  s8 *new_var;
  u16 *temp_v1;
  temp_v1 = *((&arg0->lever_src) - 1);
  temp_v1_2 = (u16) ((temp_v1[2] | temp_v1[8]) & 0xC);
  if (temp_v1_2 != 0)
  {
    new_var = ((s8 *) ((u8 *) (&SelectWork.unk_16))) + arg0->unk_548;
    temp_a3 = new_var;
    temp_a2 = *temp_a3;
    if (temp_v1_2 & 8)
    {
      var_v1 = ((s32) (temp_a2 + 1)) % 3;
    }
    else
    {
      var_v1 = ((s32) (temp_a2 + 2)) % 3;
    }
    *temp_a3 = (s8) var_v1;
    temp_a1 = *temp_a3;
    if (temp_a1 != temp_a2)
    {
      cs_snd_cur3(arg0->unk_548);
    }
  }
}

static void esel_sel_handi(PLW *arg0) {
    u16 sw;
    s8 slot;
    s8 old;

    sw = (arg0->unk_4EC[2] | arg0->unk_4EC[8]) & 0xC;
    if (sw != 0) {
        slot = arg0->unk_548;
        if (slot == 0) {
            if (sw & 4) {
                sw = 8;
            } else {
                sw = 4;
            }
        }
        old = SelectWork.unk_06[slot];
        if ((sw & 8) && old < 8) {
            SelectWork.unk_06[slot] += 1;
            arg0->acc_y = 3;
            if (SelectWork.unk_06[slot] == 8) {
                arg0->acc_y = 2;
                if (slot == 1) {
                    arg0->acc_y = 1;
                }
            }
        } else if ((sw & 4) && old > 0) {
            SelectWork.unk_06[slot] -= 1;
            arg0->acc_y = 3;
            if (SelectWork.unk_06[slot] == 0) {
                arg0->acc_y = 1;
                if (slot == 1) {
                    arg0->acc_y = 2;
                }
            }
        }
        if (old != SelectWork.unk_06[slot]) {
            cs_snd_cur4(arg0->unk_548);
        }
    }
}

extern s8 stage_type;
void esel_sel_stg(PLW *arg0) {
    u16 *p;
    s32 sw;
    s16 old;
    s8 f;
    u16 mask;
    s32 i;

    p = arg0->unk_4EC;
    sw = (p[2] | p[8]) & 3;
    if (sw != 0) {
        old = stage_type;
        f = Sys->unk_03B[0x13E];
        mask = ((f & 1) ? 0x100 : 0) | 0xCFF | ((f & 2) ? 0x200 : 0);
        if (sw & 1) {
            for (i = 0; i < 3; i++) {
                stage_type = (stage_type + 11) % 12;
                if (mask & (1 << stage_type)) {
                    break;
                }
            }
        } else {
            for (i = 0; i < 3; i++) {
                stage_type = (stage_type + 1) % 12;
                if (mask & (1 << stage_type)) {
                    break;
                }
            }
        }
        if (old != stage_type) {
            cs_snd_cur3(arg0->unk_548);
        }
    }
}

extern u8 model_work[];
extern u8 easy_sel_tbl[];

typedef void (*EselWorkMoveFunc)(void *, void *, s32, s8);
static void esel_work_set(void) {
    struct pos3 { f32 x, y, z; };
    s8 *var_s0;
    s32 temp_a2;
    s8 temp_a3;
    void *temp_a1;
    void *temp_v0;
    f32 x;
    f32 y;
    f32 z;

    var_s0 = (s8 *)easy_sel_tbl;
loop_1:
    if (M2C_FIELD(var_s0, s8 *, 0) >= 0) {
        if ((temp_v0 = (void *)Pull_work(0, 5, 0)) != 0) {
            M2C_FIELD(temp_v0, EselWorkMoveFunc *, 0x10) = (EselWorkMoveFunc)esel_work_move;
            M2C_FIELD(temp_v0, s8 *, 0x23) = (s8)M2C_FIELD(var_s0, s8 *, 2);
            M2C_FIELD(temp_v0, s8 *, 0x20) = (s8)M2C_FIELD(var_s0, s8 *, 1);
            M2C_FIELD(temp_v0, s32 *, 0x90) = (s32)M2C_FIELD(var_s0, s8 *, 0);
            temp_a3 = M2C_FIELD(var_s0, s8 *, 3);
            temp_a2 = temp_a3 * 0xC;
            temp_a1 = (u8 *)esel_pos_tbl.v_u8 + temp_a2;
            *(struct pos3 *)((u8 *)temp_v0 + 0x30) = *(struct pos3 *)((u8 *)temp_a1 + 0);
            M2C_FIELD(temp_v0, s32 *, 0x28) = 1;
            M2C_FIELD(temp_v0, s16 *, 0x88) = (s16)M2C_FIELD(temp_v0, s32 *, 0x90);
            M2C_FIELD(temp_v0, u8 **, 0x2C) = (u8 *)(model_work + 0x40);
            M2C_FIELD(temp_v0, s8 *, 2) = 0;
            esel_work_move(temp_v0, temp_a1, temp_a2, temp_a3);
            var_s0 += 4;
            goto loop_1;
        }
    }
}

static void esel_work_die(void) {
    Push_work();
}

static void esel_work_move(void *arg0) {
    esel_work_jmp__1531[M2C_FIELD(arg0, s8 *, 0x20)]();
}

void esel_work_mov00(void *arg0) {
    M2C_FIELD(arg0, s8 *, 2) = 1;
}

void esel_work_mov01(PLW *arg0);
void esel_work_mov01(PLW *arg0) {
    s32 a;
    s32 b;

    a = arg0->unk_023 % 2;
    b = arg0->unk_023 / 2;
    arg0->unk_002 = 0;
    if ((1 << a) & (SelectWork.unk_1C | Sys->unk_03B[0xC8])) {
        arg0->unk_002 = 1;
    }
    if (b != 0 && SelectWork.unk_1F == 3 && !(Sys->unk_000[0x2D] & (1 << a))) {
        arg0->unk_002 = 0;
    }
}

extern void (*esel_work_mov02_jmp__1558[2])();
void esel_work_mov02();
void esel_work_mov02(void *arg0) {
    esel_work_mov02_jmp__1558[M2C_FIELD(arg0, s8 *, 0x23)]();
}

struct sp8_t { s8 bytes[8]; };
extern struct sp8_t anon_1563;
void esel_work_mov02_00(PLW *arg0);
void esel_work_mov02_00(PLW *arg0) {
    struct sp8_t sp8;
    s8 temp_v1;
    s8 sw;

    sp8 = anon_1563;
    temp_v1 = arg0->unk_004;
    if (temp_v1 == 0) {
        arg0->unk_004 = (s8) (temp_v1 + 1);
        sw = SelectWork.unk_1F;
        arg0->unk_088 = (s16) sp8.bytes[sw];
        arg0->unk_02C = (u8 *) (model_work + 0x40);
        if ((((u32) sw) <= (2U - 1)) || (sw == 5)) {
            arg0->unk_030 = (f32) (-5.0f + arg0->unk_030);
        }
        arg0->unk_002 = 1;
    }
}

struct sp4_t { s8 bytes[4]; };
extern struct sp4_t anon_1576_003F1890;
void esel_work_mov02_01(PLW *arg0);
void esel_work_mov02_01(PLW *arg0) {
    struct sp4_t spC;
    s8 temp_v1;
    s8 sw;
    s8 n;

    spC = anon_1576_003F1890;
    temp_v1 = arg0->unk_004;
    if (temp_v1 == 0) {
        arg0->unk_004 = (s8) (temp_v1 + 1);
        sw = SelectWork.unk_1F;
        if (sw == 1 || sw == 0 || sw == 5) {
            n = spC.bytes[Sys->unk_126[5]];
            if (n >= 0) {
                arg0->unk_088 = (s16) (arg0->vel_x + n);
                arg0->unk_02C = (u8 *) (model_work + 0x40);
                arg0->unk_002 = 1;
            } else {
                arg0->unk_002 = 0;
            }
        } else {
            arg0->unk_002 = 0;
        }
    }
}

static void esel_cur_blink_ini(PLW *arg0, s32 arg1);
static void esel_cur_blink_mov(PLW *arg0, s32 arg1);
typedef struct { f32 x, y, z; } EselCrsV3;
extern f32 esel_crspos_tbl[][3];
void esel_work_mov03(PLW *arg0);
void esel_work_mov03(PLW *arg0);
void esel_work_mov03(PLW *arg0) {
    s8 pl;
    s8 h;
    s8 st;
    u8 c;
    s8 idx;

    pl = arg0->unk_023 % 2;
    h = arg0->unk_023 / 2;
    st = arg0->unk_004;
    switch (st) {
    case 0:
        arg0->unk_004 = st + 1;
        *(EselCrsV3 *)&arg0->unk_030 = *(EselCrsV3 *)esel_crspos_tbl[(s8)SelectWork.unk_06[pl]];
        if (arg0->unk_023 == 1) {
            arg0->unk_038_bits = 0xC2B3FAE1;
        } else if (h == 1) {
            arg0->unk_038_bits = 0xC2B3F0A4;
        } else if (h == 2) {
            if (pl == 0) {
                arg0->unk_038_bits = 0xC2B38000;
            } else {
                arg0->unk_038_bits = 0xC2B38F5C;
            }
        }
        if (h == 1) {
            esel_cur_blink_ini(arg0, pl + 6);
        } else {
            esel_cur_blink_ini(arg0, 0);
        }
        arg0->unk_002 = 0;
        break;
    case 1:
        if (h == 1) {
            esel_cur_blink_mov(arg0, pl + 6);
        } else {
            esel_cur_blink_mov(arg0, 0);
        }
        if (player_work[pl].vel_y != 1) {
            arg0->unk_002 = 0;
            break;
        }
        if (player_work[pl].unk_004 > 2) {
            arg0->unk_004 += 1;
            arg0->unk_002 = 0;
            break;
        }
        c = SelectWork.unk_06[pl];
        if (c == 0x31 || c == 0x32) {
            idx = c;
        } else if (player_work[pl].acc_x != 0) {
            idx = player_work[pl].acc_x;
        } else if (c == 0x30 && *(s8 *)((u8 *)Sys + 0x12B) == 0 && player_work[pl].unk_518[0x15] != 0) {
            idx = c;
        } else if (player_work[pl].unk_001 == -1) {
            idx = player_work[pl].unk_518[3 + player_work[pl].unk_518[0x15]];
        } else {
            idx = player_work[pl].unk_001;
        }
        arg0->unk_030 = esel_crspos_tbl[idx][0];
        arg0->unk_034 = esel_crspos_tbl[idx][1];
        arg0->unk_002 = 1;
        break;
    }
}

typedef struct { f32 x, y, z, w; } EselFad;
extern EselFad esel_fad_tbl[];
static void esel_com_blink00_mov();
static void esel_com_blink00_ini(void *arg0, s32 arg1, s32 arg2, s32 arg3);
static void esel_com_blink00_mov();
static void esel_com_blink00_ini(void *arg0, s32 arg1, s32 arg2, s32 arg3);
void esel_work_mov04(PLW *arg0);
void esel_work_mov04(PLW *arg0) {
    s8 i;
    s8 c;
    s8 st;
    s32 h;

    i = arg0->unk_023;
    if (!(SelectWork.unk_1C & (1 << i)) || player_work[i].vel_y != 0) {
        arg0->unk_002 = 0;
        return;
    }
    c = player_work[i].unk_518[0x14];
    st = arg0->unk_004;
    switch (st) {
    case 0:
        arg0->unk_004 = st + 1;
        arg0->unk_022 = c;
        esel_com_blink00_ini(arg0, c + 9, 0, 0x20);
        arg0->unk_088 = (s16)(arg0->vel_x + c);
        arg0->unk_02C = (u8 *)(model_work + 0x40);
        arg0->unk_002 = 1;
        break;
    case 1:
        if (SelectWork.unk_14[i] != 0) {
            arg0->unk_004 = st + 1;
            arg0->timer = 0;
            *(EselFad *)((u8 *)arg0 + 0x60) = esel_fad_tbl[c + 9];
        } else if (arg0->unk_022 != c) {
            arg0->unk_022 = c;
            esel_com_blink00_ini(arg0, c + 9, 0, 0x20);
            arg0->unk_088 = (s16)(arg0->vel_x + c);
            arg0->unk_02C = (u8 *)(model_work + 0x40);
        } else {
            esel_com_blink00_mov(arg0);
        }
        break;
    case 2:
        arg0->timer = arg0->timer + 1;
        h = arg0->timer / 2;
        if (h % 2 != 0) {
            *(EselFad *)((u8 *)arg0 + 0x60) = esel_fad_tbl[0];
        } else {
            *(EselFad *)((u8 *)arg0 + 0x60) = esel_fad_tbl[c + 9];
        }
        break;
    }
}

static void esel_work_mov05_sub0(PLW *arg0);
typedef struct { f32 x, y, z; } EselScl;
extern EselScl esel_scl_tbl[4];
void esel_work_mov05(PLW *arg0);
void esel_work_mov05(PLW *arg0) {
    s8 st;
    s32 h;
    s16 t;

    if (player_work[0].vel_y != 3 && player_work[1].vel_y != 3) {
        arg0->disp_flags &= ~0x4000;
        arg0->unk_002 = 0;
        return;
    }
    arg0->unk_002 = 1;
    st = arg0->unk_004;
    switch (st) {
    case 0:
        arg0->unk_004 = st + 1;
        arg0->disp_flags |= 0x4010;
        *(EselScl *)&arg0->unk_048 = esel_scl_tbl[2];
        arg0->timer2 = 0x10;
        arg0->unk_080 = 0.0625f;
        if (arg0->unk_023 == 1) {
            esel_work_mov05_sub0(arg0);
            break;
        }
        arg0->disp_flags |= 0x400;
        esel_com_blink00_ini(arg0, 0, 3, 0x20);
        break;
    case 1:
        t = arg0->timer2 - 1;
        arg0->timer2 = t;
        if (t <= 0) {
            arg0->unk_004 += 1;
            arg0->disp_flags &= ~0x10;
            break;
        }
        if (arg0->unk_023 == 0) {
            esel_com_blink00_mov(arg0);
        }
        arg0->unk_04C += arg0->unk_080;
        break;
    case 2:
        if (arg0->unk_023 == 1) {
            esel_work_mov05_sub0(arg0);
        } else {
            esel_com_blink00_mov(arg0);
        }
        if (SelectWork.unk_14[0] | SelectWork.unk_14[1]) {
            arg0->unk_004 += 1;
            *(EselFad *)&arg0->alpha = esel_fad_tbl[0];
            arg0->timer2 = 0x20;
        }
        break;
    case 3:
        t = arg0->timer2 - 1;
        arg0->timer2 = t;
        if (t <= 0) {
            arg0->unk_004 += 1;
            break;
        }
        if (arg0->unk_023 == 0) {
            *(EselFad *)&arg0->alpha = esel_fad_tbl[0];
            h = arg0->timer2 / 2;
            if (h % 2 != 0) {
                *(EselFad *)&arg0->alpha = esel_fad_tbl[3];
            }
        }
        break;
    }
}

static void esel_work_mov05_sub0(PLW *arg0) {
    s8 y;
    s8 x;

    arg0->disp_flags |= 0x4000;
    y = stage_type / 2;
    x = stage_type % 2;
    M2C_FIELD(arg0, f32 *, 0x100) = (126.0f * x) / 256.0f;
    M2C_FIELD(arg0, f32 *, 0x104) = (42.0f * y) / 256.0f;
}

extern void (*esel_work_mov06_jmp__1717[2])();
void esel_work_mov06(void *arg0);
void esel_work_mov06(void *arg0) {
    s32 var_v0;

    var_v0 = M2C_FIELD(arg0, s8 *, 0x23) / 16;
    esel_work_mov06_jmp__1717[var_v0]();
}

void esel_work_mov06_00(PLW *arg0);
void esel_work_mov06_00(PLW *arg0) {
    s8 temp_v1;
    s8 a;
    s8 b;
    s8 st;

    temp_v1 = arg0->unk_023;
    a = temp_v1 / 8;
    b = temp_v1 % 8;
    if (player_work[a].vel_y != 5) {
        arg0->unk_002 = 0;
        return;
    }
    st = arg0->unk_004;
    if (st == 0) {
        arg0->unk_004 = (s8)(st + 1);
        arg0->disp_flags |= 0x400;
        *(EselFad *)((u8 *)arg0 + 0x60) = esel_fad_tbl[a + 1];
    }
    if (SelectWork.unk_06[a] < b + 1) {
        arg0->unk_002 = 0;
        return;
    }
    arg0->unk_002 = 1;
}

void esel_work_mov06_01(PLW *arg0);
void esel_work_mov06_01(PLW *arg0);
void esel_work_mov06_01(PLW *arg0) {
    s8 pl;
    s8 st;
    s32 h;

    pl = arg0->unk_023 % 16;
    st = arg0->unk_004;
    switch (st) {
    case 0:
        arg0->unk_004 = st + 1;
        esel_com_blink00_ini(arg0, 0, 5, 0x20);
        arg0->unk_002 = 0;
        return;
    case 1:
        if (player_work[pl].vel_y == 5) {
            arg0->unk_004 = st + 1;
            arg0->unk_002 = 1;
        } else {
            esel_com_blink00_mov(arg0);
            return;
        }
    case 2:
        if (SelectWork.unk_14[pl] != 0) {
            arg0->unk_004 += 1;
            arg0->timer = 0x20;
            *(EselFad *)&arg0->alpha = esel_fad_tbl[0];
        } else {
            esel_com_blink00_mov(arg0);
        }
        break;
    case 3:
        if (--arg0->timer <= 0) {
            arg0->unk_004 += 1;
            *(EselFad *)&arg0->alpha = esel_fad_tbl[5];
        } else {
            h = arg0->timer / 2;
            *(EselFad *)&arg0->alpha = esel_fad_tbl[(h % 2) * 5];
        }
        break;
    case 4:
        if (player_work[pl].vel_y != 3) {
            arg0->unk_004 = st + 1;
        }
        return;
    }
}

extern s8 Name_uv_tbl_0039F040[0x30];
void esel_work_mov07(PLW *arg0);
void esel_work_mov07(PLW *arg0) {
    s8 n;
    s8 q;
    s8 st;
    s8 c;
    u8 u;
    s8 lo;
    s32 v;
    f32 fx;

    q = arg0->unk_023 / 3;
    n = arg0->unk_023 % 3;
    st = arg0->unk_004;
    if (st == 0) {
        arg0->unk_004 = st + 1;
        esel_com_blink00_ini(arg0, 0, 4, 0x20);
    }
    esel_com_blink00_mov(arg0);
    arg0->disp_flags &= ~0x400;
    arg0->disp_flags &= ~0x4000;
    v = player_work[q].vel_y;
    if (v != 1 && v != 6) {
        arg0->unk_002 = 0;
        return;
    }
    if (n <= player_work[q].unk_518[0x15]) {
        arg0->unk_002 = 1;
        if (n == player_work[q].unk_518[0x15]) {
            arg0->disp_flags |= 0x400;
            c = player_work[q].unk_001;
            if (SelectWork.unk_14[q] != 0) {
                arg0->unk_002 = 0;
            } else {
                u = SelectWork.unk_06[q];
                if (u == 0x31 || u == 0x32) {
                    c = SelectWork.unk_1D[q];
                } else if (player_work[q].acc_x != 0) {
                    c = SelectWork.unk_1D[q];
                } else if (u == 0x30 && *(s8 *)((u8 *)Sys + 0x12B) == 0 && player_work[q].unk_518[0x15] != 0) {
                    arg0->unk_002 = 0;
                } else if (c == 0x30 || c == -1) {
                    arg0->unk_002 = 0;
                }
            }
        } else {
            c = player_work[q].unk_518[4 + n];
        }
        if (c < 0x30) {
            arg0->disp_flags |= 0x4000;
            c = Name_uv_tbl_0039F040[c];
            lo = c % 16;
            c = c / 16;
            fx = (f32)c;
            *(f32 *)((u8 *)arg0 + 0x100) = 85.0f * fx / 256.0f;
            *(f32 *)((u8 *)arg0 + 0x104) = 16.0f * (f32)lo / 256.0f;
        }
    } else {
        arg0->unk_002 = 0;
    }
}

void esel_work_mov08(PLW *arg0);
void esel_work_mov08(PLW *arg0) {
    s8 idx;
    s8 st;
    s8 t;
    s8 b;

    t = arg0->unk_023;
    idx = t / 16;
    st = t % 16;
    if (st == 3) {
        arg0->unk_002 = 0;
        if (player_work[0].vel_y != st) {
            if (player_work[1].vel_y == st) {
                goto set1;
            }
        } else {
set1:
            arg0->unk_002 = 1;
        }
    } else {
        if (st == player_work[idx].vel_y) {
            arg0->unk_002 = 1;
        } else {
            arg0->unk_002 = 0;
        }
        if (!(SelectWork.unk_1C & (1 << idx))) {
            arg0->unk_002 = 0;
        }
    }
    b = arg0->unk_004;
    if (b == 0) {
        arg0->unk_004 = b + 1;
        esel_com_blink00_ini(arg0, 0, 4, 0x20);
    }
    esel_com_blink00_mov(arg0);
    if (SelectWork.unk_14[idx] != 0) {
        arg0->disp_flags = arg0->disp_flags & ~0x400;
    } else {
        arg0->disp_flags = arg0->disp_flags | 0x400;
    }
}

extern void (*esel_work_mov09_jmp__1834[])();
void esel_work_mov09(void *arg0);
void esel_work_mov09(void *arg0) {
    s8 v;
    s8 hi;
    s8 lo;

    v = M2C_FIELD(arg0, s8 *, 0x23);
    hi = v / 16;
    lo = v % 16;
    if (*(&player_work->vel_y + (lo * 0x174)) != 2) {
        M2C_FIELD(arg0, s8 *, 2) = 0;
    } else {
        M2C_FIELD(arg0, s8 *, 2) = 1;
    }
    esel_work_mov09_jmp__1834[hi](arg0);
}

void esel_work_mov09_00(PLW *arg0);
void esel_work_mov09_00(PLW *arg0);
void esel_work_mov09_00(PLW *arg0) {
    s32 pl;
    s8 st;
    s32 h;

    pl = arg0->unk_023 % 16;
    st = arg0->unk_004;
    switch (st) {
    case 0:
        arg0->unk_004 = st + 1;
        esel_com_blink00_ini(arg0, 0, 5, 0x20);
        arg0->unk_038_bits = 0xC28C051F;
        arg0->unk_002 = 0;
        break;
    case 1:
        if (player_work[pl].vel_y == 2) {
            arg0->unk_004 = st + 1;
            arg0->unk_002 = 1;
        }
        esel_com_blink00_mov(arg0);
        break;
    case 2:
        if (SelectWork.unk_14[pl] != 0) {
            arg0->unk_004 = st + 1;
            arg0->timer = 0x20;
            *(EselFad *)&arg0->alpha = esel_fad_tbl[0];
        } else {
            esel_com_blink00_mov(arg0);
        }
        break;
    case 3:
        if (--arg0->timer <= 0) {
            arg0->unk_004 += 1;
            *(EselFad *)&arg0->alpha = esel_fad_tbl[5];
        } else {
            h = arg0->timer / 2;
            *(EselFad *)&arg0->alpha = esel_fad_tbl[(h % 2) * 5];
        }
        break;
    case 4:
        if (player_work[pl].vel_y != 2) {
            arg0->unk_004 = st + 1;
            arg0->unk_002 = 0;
        }
        break;
    }
}

typedef struct { f32 x, y, z; } EselV3f;
extern s8 ratio_pos_tbl[][4];
extern s8 ratio_ang_tbl[][4];
extern s8 ratio_mdl_tbl[][4];
extern EselV3f esel_ratiopos_tbl[];
extern u8 esel_ang_tbl[];
void esel_work_mov09_01(PLW *arg0);
void esel_work_mov09_01(PLW *arg0) {
    s8 pl;
    s8 r;

    pl = arg0->unk_023 % 16;
    r = player_work[pl].unk_518[0x15] - 1;
    arg0->disp_flags |= 8;
    *(EselV3f *)&arg0->unk_030 = esel_ratiopos_tbl[(s8)(pl + ratio_pos_tbl[r][SelectWork.unk_16[pl]])];
    arg0->unk_038_bits = 0xC28C0000;
    *(EselV3f *)&arg0->unk_07C = ((EselV3f *)esel_ang_tbl)[ratio_ang_tbl[r][SelectWork.unk_16[pl]]];
    arg0->vel_x = ratio_mdl_tbl[r][SelectWork.unk_16[pl]];
    arg0->unk_088 = arg0->vel_x;
    arg0->unk_02C = model_work + 0x40;
}

extern s8 ratio_npos_tbl[][3][3];
extern EselV3f esel_rtnumpos_tbl[];
void esel_work_mov09_02(PLW *arg0);
void esel_work_mov09_02(PLW *arg0) {
    s8 pl;
    s8 q;
    s8 n;
    s8 s;
    s8 r;

    pl = arg0->unk_023 % 16;
    n = pl % 3;
    q = pl / 3;
    s = SelectWork.unk_16[q];
    r = player_work[q].unk_518[0x15] - 1;
    n = ratio_npos_tbl[r][s][n];
    if (n == -1) {
        arg0->unk_002 = 0;
    } else {
        *(EselV3f *)&arg0->unk_030 = esel_rtnumpos_tbl[n];
        arg0->unk_030 = arg0->unk_030 + 61.0f * (f32)q;
        arg0->unk_002 = 1;
    }
    if (player_work[q].vel_y != 2) {
        arg0->unk_002 = 0;
    }
}

typedef struct { f32 x, y, z; } EselV3a;
void arrow_flash_move(PLW *arg0, s8 arg1);
void esel_work_mov0a(PLW *arg0);
void esel_work_mov0a(PLW *arg0) {
    s8 t;
    s8 idx;
    s8 r;
    s32 h;
    s8 pl;
    s8 c;
    u16 sw;

    t = arg0->unk_023;
    idx = t / 16;
    r = t % 16;
    h = (s8)(r / 2);
    pl = r % 2;
    if (!(SelectWork.unk_1C & (1 << idx))) {
        arg0->unk_002 = 0;
        return;
    }
    if (arg0->unk_004 == 0) {
        arg0->unk_004 += 1;
        if (pl == 1) {
            arg0->disp_flags |= 8;
            *(EselV3a *)&arg0->unk_07C = *(EselV3a *)(esel_ang_tbl + 0xC);
        }
        arg0->unk_005 = 0;
        *(EselV3a *)&arg0->unk_054 = *(EselV3a *)&arg0->unk_030;
        *(EselFad *)((u8 *)arg0 + 0x60) = esel_fad_tbl[0];
        *(f32 *)((u8 *)arg0 + 0x100) = arg0->unk_038;
    }
    if (player_work[idx].vel_y != 0) {
        arg0->step = 1;
        arg0->unk_002 = 0;
        return;
    }
    if (SelectWork.unk_14[idx] != 0) {
        arg0->step = 1;
        arg0->unk_002 = 0;
        return;
    }
    c = 1;
    arg0->unk_002 = 1;
    if (player_work[idx].vel_y == 0 && (s8)SelectWork.unk_1D[idx] != 0) {
        c = 0;
    }
    if (h != 0) {
        arg0->unk_038 = 0.01f + *(f32 *)((u8 *)arg0 + 0x100);
        sw = *player_work[idx].unk_4EC;
        if ((((sw & 1) && pl == 0) || ((sw & 2) && pl == 1)) && c) {
            arg0->step = 0;
        } else {
            arg0->step = 1;
        }
        arrow_flash_move(arg0, pl);
        return;
    }
    arg0->unk_002 = c;
}

struct EselV3 { f32 x, y, z; };
extern u8 esel_ang_tbl[];
void esel_work_mov0b(PLW *arg0);
void esel_work_mov0b(PLW *arg0) {
    s8 st;
    s8 t;
    s16 tv;
    s32 h;

    st = arg0->unk_004;
    switch (st) {
    case 0:
        arg0->unk_004 = (s8)(st + 1);
        if (arg0->unk_023 != 0) {
            arg0->disp_flags |= 4;
            *(struct EselV3 *)&arg0->unk_07C = *(struct EselV3 *)(esel_ang_tbl + 0x18);
        }
        esel_com_blink00_ini(arg0, 0, 3, 0x20);
        arg0->unk_002 = 1;
        break;
    case 1:
        if (player_work[arg0->unk_023].vel_y == 1) {
            arg0->unk_004 = (s8)(st + 1);
        }
        break;
    case 2:
        if (SelectWork.unk_14[arg0->unk_023] != 0) {
            arg0->unk_004 = (s8)(st + 1);
            arg0->timer2 = player_work[arg0->unk_023].timer;
        } else {
            esel_com_blink00_mov(arg0);
        }
        break;
    case 3:
        tv = arg0->timer2 - 1;
        arg0->timer2 = tv;
        if (tv <= 0) {
            t = arg0->unk_023;
            if (player_work[t].vel_y != 1) {
                arg0->unk_004 = arg0->unk_004 + 1;
                arg0->disp_flags = arg0->disp_flags & ~0x400;
                break;
            }
            if (SelectWork.unk_14[t] == 0) {
                arg0->unk_004 = arg0->unk_004 - 1;
                arg0->disp_flags = arg0->disp_flags | 0x400;
                esel_com_blink00_ini(arg0, 0, 3, 0x20);
                break;
            }
        }
        h = arg0->timer2 / 2;
        *(EselFad *)&arg0->alpha = esel_fad_tbl[(h % 2) * 3];
        break;
    }
}

void esel_work_mov0c(PLW *arg0);
void esel_work_mov0c(PLW *arg0) {
    s8 st;

    if (((1 << arg0->unk_023) & (SelectWork.unk_1C | Sys->unk_03B[0xC8])) || SelectWork.unk_1F == 3) {
        st = arg0->unk_004;
        if (st == 0) {
            arg0->unk_004 = (s8)(st + 1);
            arg0->disp_flags |= 0x400;
            *(EselFad *)&arg0->alpha = esel_fad_tbl[arg0->unk_023 + 1];
            if (arg0->unk_023 != 0) {
                arg0->disp_flags |= 8;
                *(struct EselV3 *)&arg0->unk_07C = *(struct EselV3 *)(esel_ang_tbl + 0xC);
            }
            arg0->unk_002 = 1;
        }
    } else {
        arg0->unk_002 = 0;
    }
}

typedef struct {
    f32 x, y, z;
} EselVec3;
void esel_work_mov0d(void *arg0);
void esel_work_mov0d(void *arg0) {
    s8 *p = (s8 *)arg0;
    s8 temp_v1;

    temp_v1 = p[4];
    if (temp_v1 == 0) {
        p[4] = (s8)(temp_v1 + 1);
        if (SelectWork.unk_1F == 3) {
            p[2] = 1;
        } else {
            p[2] = 0;
        }
        if (Sys->unk_000[0x2D] & 1) {
            EselVec3 *src = (EselVec3 *)&esel_pos_tbl.v_f32[9];
            EselVec3 *dst = (EselVec3 *)(p + 0x30);
            *dst = *src;
        }
        *(s32 *)(p + 0x38) = 0xC2E5E666;
    }
}

void esel_work_mov0e(PLW *arg0);
void esel_work_mov0e(PLW *arg0);
void esel_work_mov0e(PLW *arg0) {
    s8 f;
    s8 b;
    s8 a;

    f = 0;
    b = arg0->unk_023 / 32;
    a = arg0->unk_023 % 32;
    if (arg0->unk_004 == 0) {
        s32 v;
        { s32 *p = (s32 *)Sys; v = p[b + 0x59]; }
        if (v & (1 << a)) {
            arg0->unk_002 = 0;
            esel_work_die();
            return;
        }
        arg0->unk_004++;
        arg0->unk_002 = 1;
        arg0->disp_flags |= 1;
        *(EselCrsV3 *)&arg0->unk_030 = *(EselCrsV3 *)esel_crspos_tbl[arg0->unk_023];
        *(s32 *)&arg0->unk_038 = 0xC2B3FD71;
    }
    if (SelectWork.unk_1C == 3) {
        if (player_work[0].vel_y == 1 && player_work[0].unk_004 != 0) {
            f = 1;
        }
        if (player_work[1].vel_y == 1 && player_work[1].unk_004 != 0) {
            f = 1;
        }
    } else if ((SelectWork.unk_1C & 1) && player_work[0].vel_y == 1) {
        f = 1;
    } else if ((SelectWork.unk_1C & 2) && player_work[1].vel_y == 1) {
        f = 1;
    }
    switch (arg0->unk_005) {
    case 0:
        arg0->unk_005++;
        *(EselFad *)&arg0->alpha = esel_fad_tbl[4];
        break;
    case 1:
        if (f) {
            arg0->disp_flags &= ~0x400;
        } else {
            arg0->disp_flags |= 0x400;
        }
        break;
    }
}

extern void (*esel_work_mov0f_jmp__2008[])();
void esel_work_mov0f(void *arg0);
void esel_work_mov0f(void *arg0) {
    s8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, s8 *, 0x23);
    esel_work_mov0f_jmp__2008[(s8) (temp_v1 / 16)]();
}

void esel_work_mov0f_00(PLW *arg0);
void esel_work_mov0f_00(PLW *arg0) {
    s8 r;
    s8 q;
    s8 n;
    s8 st;
    s32 h;

    r = arg0->unk_023 % 16;
    n = r % 3;
    q = r / 3;
    st = arg0->unk_004;
    switch (st) {
    case 0:
        arg0->unk_004 = st + 1;
        esel_com_blink00_ini(arg0, 0, 5, 0x20);
        arg0->unk_002 = 0;
        arg0->unk_038_bits = 0xC2A0051F;
    case 1:
        if (player_work[q].vel_y != 2) {
            break;
        }
        arg0->unk_004 += 1;
    case 2:
        if (SelectWork.unk_14[q] != 0) {
            arg0->unk_004 += 1;
            arg0->timer = 0x20;
            *(EselFad *)&arg0->alpha = esel_fad_tbl[0];
            break;
        }
        esel_com_blink00_mov(arg0);
        if (n < player_work[q].unk_518[0x15]) {
            arg0->unk_002 = 1;
        } else {
            arg0->unk_002 = 0;
        }
        break;
    case 3:
        if (--arg0->timer <= 0) {
            arg0->unk_004 += 1;
            *(EselFad *)&arg0->alpha = esel_fad_tbl[5];
        } else {
            h = arg0->timer / 2;
            *(EselFad *)&arg0->alpha = esel_fad_tbl[(h % 2) * 5];
        }
        break;
    case 4:
        if (player_work[q].vel_y != 2) {
            arg0->unk_004 = st + 1;
            arg0->unk_002 = 0;
        }
        break;
    }
}

void esel_work_mov0f_01(PLW *arg0);
void esel_work_mov0f_01(PLW *arg0) {
    s8 temp_v1;
    s16 a;
    s16 b;
    s8 st;

    temp_v1 = arg0->unk_023;
    a = temp_v1 % 16;
    b = a % 3;
    a = a / 3;
    st = arg0->unk_004;
    if (st == 0) {
        arg0->unk_004 = (s8)(st + 1);
        arg0->disp_flags |= 0x400;
        arg0->unk_038_bits = 0xC2A00000;
        *(EselFad *)((u8 *)arg0 + 0x60) = esel_fad_tbl[a + 1];
    }
    if (player_work[a].vel_y == 2) {
        arg0->unk_002 = 1;
    } else {
        arg0->unk_002 = 0;
        return;
    }
    if (b < *(&player_work->unk_518[0x15] + a * 0x5D0)) {
        arg0->unk_002 = 1;
    } else {
        arg0->unk_002 = 0;
    }
}

void esel_work_mov0f_02(PLW *arg0);
void esel_work_mov0f_02(PLW *arg0) {
    s8 temp_v1;
    s16 a;
    s16 b;

    temp_v1 = arg0->unk_023;
    a = temp_v1 % 16;
    b = a % 3;
    arg0->unk_038_bits = 0xC29FFD71;
    a = a / 3;
    if (player_work[a].vel_y == 2) {
        arg0->unk_002 = 1;
    } else {
        arg0->unk_002 = 0;
        return;
    }
    if (b < *(&player_work->unk_518[0x15] + a * 0x5D0)) {
        arg0->unk_002 = 1;
    } else {
        arg0->unk_002 = 0;
    }
}

void esel_work_mov10(PLW *arg0);
void esel_work_mov10(PLW *arg0) {
    s8 t;
    s8 idx;
    s8 r;
    s32 h;
    s8 pl;
    u16 sw;

    t = arg0->unk_023;
    idx = t / 16;
    r = t % 16;
    h = (s8)(r / 2);
    pl = r % 2;
    if (arg0->unk_004 == 0) {
        arg0->unk_004 += 1;
        arg0->disp_flags |= 0x10;
        *(EselScl *)&arg0->unk_048 = esel_scl_tbl[1];
        if (pl == 1) {
            arg0->disp_flags |= 8;
            *(EselV3a *)&arg0->unk_07C = *(EselV3a *)(esel_ang_tbl + 0xC);
        }
        arg0->unk_005 = 0;
        *(EselV3a *)&arg0->unk_054 = *(EselV3a *)&arg0->unk_030;
        *(EselFad *)((u8 *)arg0 + 0x60) = esel_fad_tbl[0];
        arg0->unk_002 = 0;
        *(f32 *)((u8 *)arg0 + 0x100) = arg0->unk_038;
    }
    if (player_work[idx].vel_y != 3 || SelectWork.unk_14[idx] != 0) {
        arg0->step = 1;
        arg0->unk_002 = 0;
        return;
    }
    if (SelectWork.unk_1F == 5 && SelectWork.unk_08 != idx) {
        arg0->unk_002 = 0;
        return;
    }
    arg0->unk_002 = 1;
    if (h != 0) {
        arg0->unk_038 = 0.01f + *(f32 *)((u8 *)arg0 + 0x100);
        sw = *player_work[idx].unk_4EC;
        if (((sw & 1) && pl == 0) || ((sw & 2) && pl == 1)) {
            arg0->step = 0;
        } else {
            arg0->step = 1;
        }
        arrow_flash_move(arg0, pl);
    }
}

void esel_work_mov11(PLW *arg0);
void esel_work_mov11(PLW *arg0) {
    s8 p;
    s8 k;
    PLW *pw;
    s16 chr;
    s32 ok;
    s8 adj;
    s32 kp;
    s8 n;
    s8 m;

    p = arg0->unk_023 / 3;
    k = arg0->unk_023 % 3;
    if (!((1 << p) & (SelectWork.unk_1C | Sys->unk_03B[0xC8]))) {
        arg0->unk_088 = 0x13;
        arg0->unk_02C = model_work + 0x40;
        arg0->unk_002 = 1;
        return;
    }
    pw = &player_work[p];
    ok = 0;
    if (*(s32 *)((u8 *)&player_work->vel_y + p * 0x5D0) == 1) {
        n = *(&player_work->unk_518[0x15] + p * 0x5D0);
        kp = k;
        if (kp <= n) {
            ok = 1;
            if (kp == n) {
                chr = pw->unk_001;
                if (SelectWork.unk_14[p] != 0) {
                    ok = 0;
                }
                if (SelectWork.unk_06[p] == 0x30 && Sys->unk_126[5] == 0 && n != 0) {
                    ok = 0;
                }
                if (pw->acc_x != 0) {
                    chr = (s8)SelectWork.unk_1D[p];
                }
            } else {
                chr = pw->unk_518[4 + kp];
            }
        }
        if (chr < 0 || chr >= 0x30) {
            ok = 0;
        }
    } else if (k < *(&player_work->unk_518[0x15] + p * 0x5D0)) {
        chr = pw->unk_518[4 + k];
        ok = 1;
    }
    if (ok) {
        adj = 0;
        if (p == 1 && (chr == 9 || chr == 0x19 || chr == 8 || chr == 0x12 || chr == 0x23 || chr == 0x2F)) {
            adj = -3;
        }
        m = chr % 16;
        arg0->disp_flags |= 0x4000;
        *(f32 *)&arg0->unk_0BC[0x44] = 64.0f * (f32)(m % 4) / 256.0f;
        *(f32 *)&arg0->unk_0BC[0x48] = 64.0f * (f32)(m / 4) / 256.0f;
        arg0->unk_088 = *(s16 *)&arg0->vel_x + (s8)(chr / 16 + adj);
        arg0->unk_02C = model_work + 0x40;
    } else {
        arg0->disp_flags &= ~0x4000;
        arg0->unk_088 = 0x13;
        arg0->unk_02C = model_work + 0x40;
    }
    arg0->unk_002 = 1;
}

extern f32 esel_crspos_tbl[][3];
void esel_work_mov12(PLW *arg0);
void esel_work_mov12(PLW *arg0) {
    s16 pl;
    s16 n;
    s8 st;
    s8 c;

    if (Sys->unk_137[0] != 0) {
        arg0->unk_002 = 0;
        return;
    }
    pl = arg0->unk_023 / 2;
    n = arg0->unk_023 % 2;
    if (player_work[pl].vel_y != 1) {
        arg0->unk_002 = 0;
        return;
    }
    st = arg0->unk_004;
    switch (st) {
    case 0:
        arg0->unk_004 = st + 1;
        arg0->unk_038_bits = 0xC2B3FE77;
        arg0->unk_002 = 0;
        esel_com_blink00_ini(arg0, 0, 8, 0x20);
        break;
    case 1:
        arg0->unk_002 = 0;
        if (player_work[pl].unk_004 > 2) {
            arg0->unk_004 += 1;
            break;
        }
        esel_com_blink00_mov(arg0);
        if (n < player_work[pl].unk_518[0x15]) {
            arg0->unk_002 = 1;
            c = player_work[pl].unk_518[4 + n];
            arg0->unk_030 = esel_crspos_tbl[c][0];
            arg0->unk_034 = esel_crspos_tbl[c][1];
        }
        break;
    }
}

extern void (*esel_work_mov13_jmp__2178[])();
void esel_work_mov13(void *arg0);
void esel_work_mov13(void *arg0) {
    s32 var_v0;
    s8 temp_a1;
    s8 temp_a2;
    s8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, s8 *, 0x23);
    var_v0 = temp_v1 >> 4;
    if (temp_v1 < 0) {
        var_v0 = (temp_v1 + 0xF) >> 4;
    }
    temp_a2 = (s8)var_v0;
    temp_a1 = (s8)(temp_v1 % 16);
    if (SelectWork.unk_1F != 3) {
        M2C_FIELD(arg0, s8 *, 2) = 0;
        esel_work_die();
        return;
    }
    if (player_work[temp_a1].vel_y != 4) {
        M2C_FIELD(arg0, s8 *, 2) = 0;
    } else {
        M2C_FIELD(arg0, s8 *, 2) = 1;
    }
    esel_work_mov13_jmp__2178[temp_a2](arg0);
}

void esel_work_mov13_00(PLW *arg0);
void esel_work_mov13_00(PLW *arg0);
void esel_work_mov13_00(PLW *arg0) {
    s8 pl;
    s8 st;
    s32 h;

    pl = arg0->unk_023 % 16;
    st = arg0->unk_004;
    switch (st) {
    case 0:
        arg0->unk_004 = st + 1;
        esel_com_blink00_ini(arg0, 0, 5, 0x20);
        arg0->unk_038_bits = 0xC28C051F;
        arg0->unk_002 = 0;
        return;
    case 1:
        if (player_work[pl].vel_y == 4) {
            arg0->unk_004 = st + 1;
        } else {
            esel_com_blink00_mov(arg0);
            return;
        }
    case 2:
        if (SelectWork.unk_14[pl] != 0) {
            arg0->unk_004 += 1;
            arg0->timer = 0x20;
            *(EselFad *)&arg0->alpha = esel_fad_tbl[0];
        } else {
            esel_com_blink00_mov(arg0);
            arg0->unk_002 = 1;
        }
        break;
    case 3:
        if (--arg0->timer <= 0) {
            arg0->unk_004 += 1;
            *(EselFad *)&arg0->alpha = esel_fad_tbl[5];
        } else {
            h = arg0->timer / 2;
            *(EselFad *)&arg0->alpha = esel_fad_tbl[(h % 2) * 5];
        }
        break;
    }
}

void esel_work_mov13_01(PLW *arg0) {
    s16 idx;
    s32 m;

    m = arg0->unk_023;
    idx = m % 16;
    if (arg0->unk_004 == 0) {
        arg0->unk_004++;
        arg0->unk_038_bits = 0xC28C0000;
    }
    arg0->unk_088 = arg0->vel_x + SelectWork.unk_16[idx];
    arg0->unk_02C = model_work + 0x40;
}

extern u8 model_work[];
void esel_work_mov13_02(void *arg0);
void esel_work_mov13_02(void *arg0) {
    s8 temp_a1;
    s16 idx;
    s8 val;

    temp_a1 = M2C_FIELD(arg0, s8 *, 0x23);
    idx = temp_a1 % 16;
    val = *((s8 *)((u8 *)&SelectWork.unk_16) + idx);
    M2C_FIELD(arg0, s32 *, 0x38) = 0xC28BE666;
    M2C_FIELD(arg0, s16 *, 0x88) = (s16) (M2C_FIELD(arg0, s16 *, 0x90) + val);
    M2C_FIELD(arg0, u8 **, 0x2C) = (u8 *) (model_work + 0x40);
}

extern void (*esel_work_mov14_jmp__2222[2])();
void esel_work_mov14(PLW *arg0);
void esel_work_mov14(PLW *arg0) {
    PLW *p1;
    PLW *p2;
    s32 f;
    u8 sw;

    p1 = &player_work[0];
    p2 = &player_work[1];
    sw = SelectWork.unk_1C;
    f = 0;
    if (sw == 3) {
        if (p1->vel_y == 1 && p1->unk_004 != 0) {
            f = 1;
        }
        if (p2->vel_y == 1 && p2->unk_004 != 0) {
            f = 1;
        }
    } else if ((sw & 1) && p1->vel_y == 1) {
        f = 1;
    } else if ((sw & 2) && p2->vel_y == 1) {
        f = 1;
    }
    esel_work_mov14_jmp__2222[arg0->unk_023](arg0, f);
}

void esel_work_mov14_00(PLW *arg0, s32 arg1);
void esel_work_mov14_00(PLW *arg0, s32 arg1) {
    s8 temp_a1;

    temp_a1 = arg0->unk_004;
    switch (temp_a1) {
    case 0:
        arg0->unk_004 = (s8)(temp_a1 + 1);
        esel_com_blink00_ini(arg0, 4, 0, 0x20);
        arg0->unk_002 = 1;
        /* fallthrough */
    case 1:
        if (arg1 == 0) {
            *(EselFad *)&arg0->alpha = esel_fad_tbl[4];
        } else {
            esel_com_blink00_mov(arg0);
        }
        break;
    }
}

void esel_work_mov14_01(PLW *arg0, s32 arg1);
void esel_work_mov14_01(PLW *arg0, s32 arg1) {
    switch (arg0->unk_004) {
    case 0:
        arg0->unk_004 += 1;
        *(EselFad *)((u8 *)arg0 + 0x60) = esel_fad_tbl[4];
        arg0->unk_002 = 1;
        break;
    case 1:
        if (arg1 != 0) {
            arg0->disp_flags &= ~0x400;
        } else {
            arg0->disp_flags |= 0x400;
        }
        break;
    }
}

void esel_work_mov15(PLW *arg0);
void esel_work_mov15(PLW *arg0);
void esel_work_mov15(PLW *arg0) {
    s8 st;
    s32 t;
    s8 sec;
    s32 m;
    s8 d0;
    s8 d1;
    s8 d2;

    st = arg0->unk_004;
    t = SelectWork.unk_0A;
    switch (st) {
    case 0:
        arg0->unk_004 = st + 1;
        if (SelectWork.unk_1F != 5) {
            arg0->unk_004 += 1;
            arg0->unk_002 = 0;
            return;
        }
        arg0->unk_002 = 1;
        arg0->disp_flags |= 0x400;
    case 1:
        if (t < 600) {
            *(EselFad *)&arg0->alpha = esel_fad_tbl[1];
        } else {
            *(EselFad *)&arg0->alpha = esel_fad_tbl[0];
        }
        sec = t / 60;
        m = t - sec * 60;
        d0 = sec / 10;
        d2 = m / 6;
        d1 = sec % 10;
        if (arg0->unk_023 == 0) {
            arg0->unk_088 = arg0->vel_x + d0;
            arg0->unk_02C = model_work + 0x40;
        } else if (arg0->unk_023 == 1) {
            arg0->unk_088 = arg0->vel_x + d1;
            arg0->unk_02C = model_work + 0x40;
        } else {
            arg0->unk_088 = arg0->vel_x + d2;
            arg0->unk_02C = model_work + 0x40;
        }
        break;
    }
}

void esel_work_mov16(PLW *arg0);
void esel_work_mov16(PLW *arg0) {
    s32 var_v1;
    s8 temp_a1;

    temp_a1 = arg0->unk_004;
    var_v1 = 0;
    switch (temp_a1) {
    case 0:
        arg0->unk_004 = (s8) (temp_a1 + 1);
        arg0->unk_002 = 0;
        *(EselFad *)&arg0->alpha = esel_fad_tbl[4];
        if (SelectWork.unk_1F == 4) {
            arg0->unk_002 = 1;
            break;
        }
        if ((arg0->unk_023 == 0x30) && ((Sys->unk_126[5] != 0) || ((u32) (SelectWork.unk_1F - 2) < 2U))) {
            arg0->unk_002 = 1;
            break;
        }
    case 1:
        if (SelectWork.unk_1C == 3) {
            if ((player_work[0].vel_y == 1) && (player_work[0].unk_004 != 0)) {
                var_v1 = 1;
            }
            if ((player_work[1].vel_y == 1) && (player_work[1].unk_004 != 0)) {
                var_v1 = 1;
            }
        } else {
            if ((SelectWork.unk_1C & 1) && (player_work[0].vel_y == 1)) {
                var_v1 = 1;
            } else if ((SelectWork.unk_1C & 2) && (player_work[1].vel_y == 1)) {
                var_v1 = 1;
            }
        }
        if (var_v1 != 0) {
            arg0->disp_flags &= ~0x400;
        } else {
            arg0->disp_flags |= 0x400;
        }
        break;
    }
}

static void esel_work_mov17_posset(PLW *arg0);
void arrow_flash_move2(PLW *, s8);
void esel_work_mov17(PLW *arg0);
void esel_work_mov17(PLW *arg0) {
    s8 a;
    s8 b;
    s32 c;
    s8 d;
    s8 st;
    s32 f;
    u16 sw;

    a = arg0->unk_023 / 16;
    b = arg0->unk_023 % 16;
    c = (s8)(b / 2);
    d = b % 2;
    if (arg0->unk_004 == 0) {
        arg0->unk_004++;
        arg0->disp_flags |= 0x38;
        *(EselScl *)&arg0->unk_048 = esel_scl_tbl[3];
        if (d == 1) {
            *(EselV3f *)&arg0->unk_07C = *(EselV3f *)(esel_ang_tbl + 0x30);
        } else {
            *(EselV3f *)&arg0->unk_07C = *(EselV3f *)(esel_ang_tbl + 0x24);
        }
        arg0->unk_005 = 0;
        arg0->unk_08F = 0;
        *(EselV3f *)&arg0->unk_054 = *(EselV3f *)&arg0->unk_030;
        *(EselFad *)&arg0->alpha = esel_fad_tbl[0];
        *(f32 *)&arg0->unk_0BC[0x44] = arg0->unk_038;
        arg0->unk_002 = 0;
    }
    st = *(s8 *)((u8 *)&player_work->vel_y + a * 0x5D0);
    if (!(st == 5 || st == 2 || st == 4) || SelectWork.unk_14[a] != 0) {
        arg0->step = 1;
        arg0->unk_08F = 0;
        arg0->unk_002 = 0;
        return;
    }
    if ((u8)arg0->unk_08F == 0) {
        (*(u8 *)&arg0->unk_08F)++;
        esel_work_mov17_posset(arg0);
        arg0->unk_038 = 0.01f + *(f32 *)&arg0->unk_0BC[0x44];
        arg0->unk_002 = 1;
    }
    f = 1;
    if (st == 5) {
        if (!((1 << d) & player_work[a].acc_y)) {
            f = 0;
        }
    }
    if (c != 0) {
        sw = *player_work[a].unk_4EC;
        if ((((sw & 4) && d == 0) || ((sw & 8) && d == 1)) && f) {
            arg0->step = 0;
        } else {
            arg0->step = 1;
        }
        arrow_flash_move2(arg0, d);
    } else {
        arg0->unk_002 = f;
    }
}

struct sp2_t { s8 bytes[2]; };
typedef struct { f32 x, y, z; } EselV3;
extern struct sp2_t anon_2360;
static void esel_work_mov17_posset(PLW *arg0) {
    struct sp2_t spC;
    s8 t;
    s8 a;
    s8 b;
    s8 c;
    s8 v;
    s32 i;

    spC = anon_2360;
    t = arg0->unk_023;
    a = t / 16;
    b = t % 16;
    c = b % 2;
    if (player_work[a].vel_y == 5) {
        v = spC.bytes[0];
    } else {
        v = spC.bytes[1];
    }
    if (a == 0) {
        i = v + c;
    } else {
        i = v + c + 2;
    }
    *(EselV3 *)&arg0->unk_030 = ((EselV3 *)&esel_pos_tbl)[i];
    *(EselV3 *)&arg0->unk_054 = *(EselV3 *)&arg0->unk_030;
}

void esel_work_mov18(void *arg0);
void esel_work_mov18(void *arg0) {
    if (*(&player_work->vel_y + (M2C_FIELD(arg0, s8 *, 0x23) * 0x174)) == 5) {
        M2C_FIELD(arg0, s8 *, 2) = 1;
        return;
    }
    M2C_FIELD(arg0, s8 *, 2) = 0;
}

static void esel_work_mov19_00(PLW *arg0);
f32 flCos(f32);
f32 flSin(f32);
void esel_work_mov19(PLW *arg0);
void esel_work_mov19(PLW *arg0);
void esel_work_mov19(PLW *arg0) {
    s8 st;
    s8 pl;
    s8 c;
    f32 dx;
    f32 x;
    f32 y;
    f32 dy;

    st = arg0->unk_004;
    pl = arg0->unk_023;
    switch (st) {
    case 0:
        arg0->unk_004 = st + 1;
        *(EselV3f *)&arg0->unk_030 = *(EselV3f *)esel_crspos_tbl[(s8)SelectWork.unk_06[pl]];
        if (pl == 0) {
            arg0->unk_038_bits = 0xC2B38000;
        } else {
            arg0->unk_038_bits = 0xC2B38F5C;
        }
        esel_work_mov19_00(arg0);
        arg0->unk_002 = 0;
        break;
    case 1:
        esel_work_mov19_00(arg0);
        if (player_work[pl].vel_y != 1) {
            arg0->unk_002 = 0;
            break;
        }
        if (player_work[pl].unk_004 > 2) {
            arg0->unk_002 = 0;
            arg0->unk_004 += 1;
            break;
        }
        c = SelectWork.unk_06[pl];
        arg0->unk_030 = esel_crspos_tbl[c][0];
        arg0->unk_034 = esel_crspos_tbl[c][1];
        x = 0.25f * (f32)(cursor_point[pl][1] - 0x18);
        y = 0.25f * (f32)(cursor_point[pl][0] - 0x18);
        dx = x * flCos(-0.7853982f) + y * -flSin(-0.7853982f);
        dy = x * flSin(-0.7853982f) + y * flCos(-0.7853982f);
        arg0->unk_030 = arg0->unk_030 + dx;
        arg0->unk_034 = arg0->unk_034 + dy;
        arg0->unk_002 = 1;
        break;
    }
}

static void esel_work_mov19_00(PLW *arg0) {
    s8 st;
    s8 t;
    s16 tv;

    st = arg0->unk_006;
    t = arg0->unk_023;
    if (st == 0) {
        arg0->unk_006 = st + 1;
        arg0->timer2 = 0x18;
        arg0->unk_005 = 0;
        *(EselFad *)&arg0->alpha = esel_fad_tbl[0];
    }
    switch (arg0->unk_005) {
    case 0:
        tv = arg0->timer2 - 1;
        arg0->timer2 = tv;
        if (tv <= 0) {
            arg0->unk_005 += 1;
            arg0->timer2 = 0xA;
            esel_com_blink00_ini(arg0, 0, t + 0x11, arg0->timer2);
        }
        break;
    case 1:
        tv = arg0->timer2 - 1;
        arg0->timer2 = tv;
        if (tv <= 0) {
            arg0->unk_005 += 1;
            arg0->timer2 = 8;
            esel_com_blink00_ini(arg0, t + 0x11, 5, arg0->timer2);
        } else {
            esel_com_blink00_mov(arg0);
        }
        break;
    case 2:
        tv = arg0->timer2 - 1;
        arg0->timer2 = tv;
        if (tv <= 0) {
            arg0->unk_005 += 1;
            arg0->timer2 = 0xC;
            esel_com_blink00_ini(arg0, 5, 0, arg0->timer2);
        } else {
            esel_com_blink00_mov(arg0);
        }
        break;
    case 3:
        tv = arg0->timer2 - 1;
        arg0->timer2 = tv;
        if (tv <= 0) {
            arg0->unk_005 = 0;
            arg0->timer2 = 0x18;
            *(EselFad *)&arg0->alpha = esel_fad_tbl[0];
        } else {
            esel_com_blink00_mov(arg0);
        }
        break;
    }
}

static void esel_cur_blink_ini(PLW *arg0, s32 arg1) {
    arg0->timer = 0xA;
    arg0->timer2 = 0xA;
    arg0->unk_07C = 180.0f / (f32)arg0->timer;
    arg0->unk_080_bits = 0;
    *(EselFad *)&arg0->alpha = esel_fad_tbl[arg1];
    if (arg1 == 0) {
        arg0->disp_flags |= 0x20;
    } else {
        arg0->disp_flags |= 0x400;
    }
}

static void esel_cur_blink_mov(PLW *arg0, s32 arg1) {
    f32 f;
    f32 t;

    if (--arg0->timer <= 0) {
        *(EselFad *)&arg0->alpha = esel_fad_tbl[arg1];
        if (--arg0->timer2 <= 0) {
            arg0->timer = 0xA;
            arg0->timer2 = 0xA;
            arg0->unk_080 = 0.0f;
        }
    } else {
        t = arg0->unk_07C; t = arg0->unk_080 + t;
        arg0->unk_080 = t;
        f = flCos((3.1415927f * t) / 180.0f);
        arg0->scale_z = f;
        arg0->scale_y = f;
        arg0->scale_x = f;
        arg0->alpha = f;
        if (arg0->disp_flags & 0x400) {
            arg0->alpha = 1.0f;
            arg0->scale_x *= esel_fad_tbl[arg1].y;
            arg0->scale_y *= esel_fad_tbl[arg1].z;
            arg0->scale_z *= esel_fad_tbl[arg1].w;
        }
    }
}

static void esel_com_blink00_ini(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    *(EselFad *)((u8 *)arg0 + 0x60) = esel_fad_tbl[arg1];
    if (esel_fad_tbl[arg1].x < 1.0f || esel_fad_tbl[arg2].x < 1.0f) {
        *(u32 *)((u8 *)arg0 + 0x28) |= 0x20;
        *(f32 *)((u8 *)arg0 + 0x5C) = (esel_fad_tbl[arg1].x - esel_fad_tbl[arg2].x) / (f32)-arg3;
    }
    *(u32 *)((u8 *)arg0 + 0x28) |= 0x400;
    *(f32 *)((u8 *)arg0 + 0x70) = (esel_fad_tbl[arg1].y - esel_fad_tbl[arg2].y) / (f32)-arg3;
    *(f32 *)((u8 *)arg0 + 0x74) = (esel_fad_tbl[arg1].z - esel_fad_tbl[arg2].z) / (f32)-arg3;
    *(f32 *)((u8 *)arg0 + 0x78) = (esel_fad_tbl[arg1].w - esel_fad_tbl[arg2].w) / (f32)-arg3;
    *(s8 *)((u8 *)arg0 + 0x8F) = arg3;
    *(s16 *)((u8 *)arg0 + 0x1C) = arg3 & 0xFF;
}

static void esel_com_blink00_mov(void *arg0) {
    struct { s8 p[0x1c]; s16 v; } *fa_arg0_1C;
    struct { s8 p[0x5c]; f32 v; } *fa_arg0_5C;
    struct { s8 p[0x60]; f32 v; } *fa_arg0_60;
    struct { s8 p[0x64]; f32 v; } *fa_arg0_64;
    struct { s8 p[0x68]; f32 v; } *fa_arg0_68;
    struct { s8 p[0x6c]; f32 v; } *fa_arg0_6C;
    struct { s8 p[0x70]; f32 v; } *fa_arg0_70;
    struct { s8 p[0x74]; f32 v; } *fa_arg0_74;
    struct { s8 p[0x78]; f32 v; } *fa_arg0_78;
    s16 temp_v1;

    fa_arg0_78 = (void *)arg0;
    fa_arg0_74 = (void *)arg0;
    fa_arg0_70 = (void *)arg0;
    fa_arg0_6C = (void *)arg0;
    fa_arg0_68 = (void *)arg0;
    fa_arg0_64 = (void *)arg0;
    fa_arg0_60 = (void *)arg0;
    fa_arg0_5C = (void *)arg0;
    fa_arg0_1C = (void *)arg0;
    temp_v1 = fa_arg0_1C->v - 1;
    fa_arg0_1C->v = temp_v1;
    if ((s16) temp_v1 <= 0) {
        fa_arg0_1C->v = (s16) M2C_FIELD(arg0, u8 *, 0x8F);
        fa_arg0_5C->v = (f32) (-1.0f * fa_arg0_5C->v);
        fa_arg0_70->v = (f32) (-1.0f * fa_arg0_70->v);
        fa_arg0_74->v = (f32) (-1.0f * fa_arg0_74->v);
        fa_arg0_78->v = (f32) (-1.0f * fa_arg0_78->v);
    }
    fa_arg0_60->v = (f32) (fa_arg0_60->v + fa_arg0_5C->v);
    fa_arg0_64->v = (f32) (fa_arg0_64->v + fa_arg0_70->v);
    fa_arg0_68->v = (f32) (fa_arg0_68->v + fa_arg0_74->v);
    fa_arg0_6C->v = (f32) (fa_arg0_6C->v + fa_arg0_78->v);
}

M2C_UNK CpSnd_cm_sd_Req(M2C_UNK, s32);
static void cs_snd_chrcur(s32 arg0, s32 arg1) {
    s32 temp_a1;

    temp_a1 = arg1 + 1;
    if (arg0 != 0) {
        CpSnd_cm_sd_Req(0x95, temp_a1);
        return;
    }
    CpSnd_cm_sd_Req(0x90, temp_a1);
}
