#include "common.h"
#include "plw.h"
#include "m2c.h"
s32 sel_color_set(s32 arg0, s32 arg1, s32 arg2);
static void cursor_ck2(PLW *wk);
static void pl_sel_disp(PLW *wk);
static void sel_next_player_set(PLW *wk);
extern SELECT_WORK SelectWork;
void tex_sel_sub_wait();
void pl_sel_sub_wait();

extern void (*sel_main_jmp__38[])();
void SelectMainMove();
void SelectMainMove(PLW *wk) {
    sel_main_jmp__38[Sys->unk_000[3]]();
}

void next_stage_set(PLW *wk);
extern s8 stage_type;
void sel_init(PLW *wk);
void sel_init(PLW *wk) {
    typedef struct { s16 v[10]; } SW10;
    extern u8 old_sw_data[];
    s32 j;
    s32 i;
    s8 *pp;
    SYS *sys;
    PLW *pl;

    Work_init_all();
    Palette_Init();
    Texture_Init();
    sdStreamStopN();
    CpSnd_na_vo_Req(0x7B, 8);
    light_set(1);
    camera_init(0);
    if (_isdip(1, 0xD) == 0) {
        bg_set(1);
    } else {
        bg_set(0);
    }
    screen_init();
    load(3);
    load_set(7);
    sdSelVoiceLoadN();
    switch (Sys->unk_03B[0xC9]) {
    case 1:
        SelectWork.unk_06[0] = 0;
        pl = &player_work[0];
        pl->unk_518[0x15] = 0;
        pl->unk_518[0x14] = 0;
        pl->unk_518[0x25] = 0;
        for (i = 0; i < 3; i++) {
            pl->unk_518[4 + i] = 0;
            pl->unk_518[0x10 + i] = 1;
            pl->unk_518[8 + i] = -1;
            pl->unk_518[0xC + i] = i;
        }
        pl->unk_518[4 + i] = -1;
        pl->unk_518[0xC + i] = -1;
        pl->unk_001 = 0;
        SelectWork.unk_16[0] = 0;
        break;
    case 2:
        SelectWork.unk_06[1] = 0;
        pl = &player_work[1];
        pl->unk_518[0x15] = 0;
        pl->unk_518[0x14] = 0;
        pl->unk_518[0x25] = 0;
        for (i = 0; i < 3; i++) {
            pl->unk_518[4 + i] = 0;
            pl->unk_518[0x10 + i] = 1;
            pl->unk_518[8 + i] = -1;
            pl->unk_518[0xC + i] = i;
        }
        pl->unk_518[4 + i] = -1;
        pl->unk_518[0xC + i] = -1;
        pl->unk_001 = pl->unk_518[4] = 0x10;
        SelectWork.unk_16[1] = 0;
        break;
    case 3:
        pl = player_work;
        for (j = 0; j < 2; j++) {
            SelectWork.unk_06[j] = 0;
            pl->unk_518[0x15] = 1;
            if (SelectWork.unk_1B != 1 || !(SelectWork.unk_1C & (1 << pl->unk_548))) {
                pl->unk_518[0x14] = 0;
            }
            pl->unk_518[0x25] = 0;
            for (i = 0; i < 3; i++) {
                pl->unk_518[4 + i] = 0;
                pl->unk_518[0x10 + i] = 1;
                pl->unk_518[8 + i] = -1;
                pl->unk_518[0xC + i] = i;
            }
            pl->unk_518[4 + i] = -1;
            pl->unk_518[0xC + i] = -1;
            pl++;
        }
        player_work[0].unk_001 = 0;
        SelectWork.unk_16[0] = 0;
        SelectWork.unk_16[1] = 0;
        player_work[1].unk_001 = 0x10;
        player_work[0].unk_518[4] = 0;
        player_work[1].unk_518[4] = 0x10;
        break;
    default:
        while (1) {
        }
    }
    if (_isdip(1, 0xD) != 0) {
        SelectWork.unk_06[0] = 0;
        SelectWork.unk_06[1] = 0;
        player_work[0].unk_518[0x15] = 1;
        player_work[1].unk_518[0x15] = 1;
        player_work[0].unk_518[8] = 0;
        player_work[1].unk_518[8] = 0;
    }
    SelectWork.unk_08 = 0;
    SelectWork.unk_04[0] = 0;
    SelectWork.unk_04[1] = 0;
    SelectWork.unk_00 = 0;
    SelectWork.unk_0A = 0;
    sys = Sys;
    SelectWork.unk_09 = 0;
    SelectWork.unk_1B = 0;
    SelectWork.unk_1C = sys->unk_03B[0xC9];
    pp = &sys->unk_03B[0xC9];
    *(SW10 *)old_sw_data = *(SW10 *)player_work[0].unk_4EC;
    *(SW10 *)(old_sw_data + 0x14) = *(SW10 *)player_work[1].unk_4EC;
    switch (*pp | sys->unk_03B[0xC8]) {
    case 1:
        next_stage_set(&player_work[0]);
        for (i = 0; i < 3; i++) {
            player_work[1].unk_518[8 + i] = -1;
        }
        break;
    case 2:
        next_stage_set(&player_work[1]);
        for (i = 0; i < 3; i++) {
            player_work[0].unk_518[8 + i] = -1;
        }
        break;
    default:
        if (sys->unk_03B[0xB] == 5) {
            stage_type = 0;
        } else if (sys->unk_03B[0xB] == 3) {
            stage_type = 10;
        } else {
            stage_type = (u32)Rnd() % 7;
        }
        break;
    }
    Sys->unk_000[3] += 1;
    if (Sys->unk_03B[0x1E] != 0) {
        LoadReqKill();
        load_req(4);
        if (Sys->unk_03B[0x13] == 0) {
            load_req(5);
        }
        load_req(0);
        load_req(2);
        load_req(1);
        load_req(0xB);
        load_req_player_face(3);
    }
}

typedef struct { s16 a; s16 b; } SelSw2;
extern u8 draw_dm00[];
void draw_here();
extern u8 old_sw_data[];
extern void (*sel_main_main__157[])();
void HereDemoMain();
void TextSelect(void);
void sel_main(void);
void sel_main(void) {
    s32 i;
    SelSw2 *dst;
    SelSw2 *src;
    s32 j;
    SelSw2 *d2;
    SelSw2 *s2;

    if (*(s8 *)((u8 *)Sys + 0x104) != SelectWork.unk_1C) {
        HereDemoMain();
        GameTransSet((s32 *) draw_dm00);
        Work_move(8);
        GameTransSet((s32 *) draw_here);
        return;
    }
    if (_isdip(1, 0xD) != 0) {
        TextSelect();
    } else {
        sel_main_main__157[SelectWork.unk_00]();
    }
    src = (SelSw2 *)player_work[0].unk_4EC;
    dst = (SelSw2 *)old_sw_data;
    i = 5;
    do {
        i -= 1;
        *dst = *src;
        src++;
        dst++;
    } while (i > 0);
    s2 = (SelSw2 *)player_work[1].unk_4EC;
    d2 = (SelSw2 *)(old_sw_data + 0x14);
    j = 5;
    do {
        j -= 1;
        *d2 = *s2;
        s2++;
        d2++;
    } while (j > 0);
}

extern s8 reload_flag;
M2C_UNK sel_item01_set();
M2C_UNK sel_item02_set();
M2C_UNK sel_item03_set();
M2C_UNK sel_item04_set();
M2C_UNK sel_item05_set();
void gr_sel_init(PLW *wk);
void gr_sel_init(PLW *wk) {
    sel_item00_set();
    sel_item01_set();
    sel_item02_set();
    sel_item03_set();
    sel_item04_set();
    sel_item05_set();
    SelectWork.unk_0A = 0;
    SelectWork.unk_09 = 1;
    reload_flag = 7;
    CpSnd_stream_play(0xD);
    M2C_FIELD(Sys, s16 *, 0xE) = 0x4B0;
    screen_fade_set(-1, 0xA, 0);
    Sys->unk_000[0x2E] = 0;
    SelectWork.unk_00 += 1;
}

extern u8 draw_dm00[];
void gr_sel_demo(PLW *wk);
void gr_sel_demo(PLW *wk) {
    if (SelectWork.unk_0A > 0x96) { SelectWork.unk_00 += 1; }
    SelectWork.unk_0A += 1;
    Work_move(5);
    GameTransSet((s32 *) draw_dm00);
}

static void pl_select_grv_sub(PLW *wk);
void gr_sel_main(PLW *wk);
void gr_sel_main(PLW *wk) {
    s32 var_s0;
    u8 *var_s1;

    if (*(s16 *)(Sys->unk_000 + 0xE) > 0) {
        *(s16 *)(Sys->unk_000 + 0xE) -= 1;
    }
    switch (SelectWork.unk_08) {
    case 0:
    case 1:
    case 2:
        var_s1 = (u8 *)player_work;
        var_s0 = 0;
        do {
            pl_select_grv_sub((PLW *)var_s1);
            var_s0 += 1;
            var_s1 += 0x5D0;
        } while (var_s0 < 2);
        break;
    case 3:
        SelectWork.unk_00 += 1;
        SelectWork.unk_0C = 0x3C;
        Sys->unk_000[0x2E] = 1;
        SelectWork.unk_1B = 1;
        break;
    }
    Work_move(5);
    SelectWork.unk_0A += 1;
    GameTransSet((s32 *) draw_dm00);
}

extern u8 draw_dm00[];
void gr_sel_wait(PLW *wk);
void gr_sel_wait(PLW *wk) {
    u16 temp_v0;

    temp_v0 = --SelectWork.unk_0C;
    if ((temp_v0 & 0xFFFF) <= 0) {
        CpSnd_na_vo_Req(0x7C, 8);
        CpSnd_sl_vo_Req(8, 8, 0);
        sdStreamStopN();
        SelectWork.unk_00 += 1;
        SelectWork.unk_0C = 0xCU;
        screen_fade_set(-1, 0xA, 1);
        SelectWork.unk_1B = 1;
    }
    Work_move(5);
    SelectWork.unk_0A += 1;
    GameTransSet((s32 *) draw_dm00);
}

s32 LoadBusyCheckOnce(M2C_UNK);
void pl_sel_init1(PLW *wk);
void pl_sel_init1(PLW *wk) {
    u16 temp_v0;

    temp_v0 = --SelectWork.unk_0C;
    if ((temp_v0 & 0xFFFF) <= 0) {
        SelectWork.unk_0C = 1U;
        if (LoadBusyCheckOnce(0xE5) == 0) {
            Work_init_all();
            Palette_Init();
            Texture_Init();
            camera_init(0);
            bg_set(0);
            if (Sys->unk_03B[0x1E] != 0) {
                load_set(4);
                load_set(7);
                load_req(6);
            } else {
                load(4);
                load_set(7);
            }
            if (Rnd() & 1) {
                CpSnd_stream_play(0xE);
            } else {
                CpSnd_stream_play(0xF);
            }
            CpSnd_na_vo_Req(0x7B, 8);
            SelectWork.unk_09 = 0;
            SelectWork.unk_0A = 0;
            SelectWork.unk_00 += 1;
            return;
        }
        goto block_12;
    }
block_12:
    Work_move(5);
    SelectWork.unk_0A += 1;
    GameTransSet((s32 *) draw_dm00);
}

M2C_UNK sel_item10_set();
M2C_UNK sel_item14_set();
void pl_sel_init2(PLW *wk);
void pl_sel_init2(PLW *wk) {
    extern s32 cursor_point[][2];
    extern s8 cursor_id[8][16];
    extern s8 cursor_id_tbl[8][16];
    extern u8 map_id[];
    extern s8 map_id_tbl[];
    extern u8 cursor_map[];
    extern s8 cursor_map_tbl[];
    SYS *s;
    s8 *flg;
    s32 *bits;
    s8 *src;
    s8 *dst;
    s32 i;
    s8 c;
    s32 w;

    sel_item00_set();
    sel_item10_set();
    sel_item14_set();
    sel_item05_set();
    SelectWork.unk_04[0] = 0;
    SelectWork.unk_04[1] = 0;
    SelectWork.unk_08 = 0;
    M2C_FIELD(Sys, s16 *, 0x10) = 0x8C;
    s = Sys;
    flg = &s->unk_03B[0xC9];
    if (*flg & 1) {
        SelectWork.unk_0E[0][0] = 1;
        SelectWork.unk_0E[0][1] = 5;
        SelectWork.unk_06[0] = 0;
        SelectWork.unk_12[0] = 0;
        SelectWork.unk_19[0] = 4;
        SelectWork.unk_1D[0] = 0;
        SelectWork.unk_14[0] = 0xFF;
    }
    if (*flg & 2) {
        SelectWork.unk_0E[1][0] = 0xE;
        SelectWork.unk_0E[1][1] = 2;
        SelectWork.unk_06[1] = 0;
        SelectWork.unk_12[1] = 0;
        SelectWork.unk_19[1] = 4;
        SelectWork.unk_1D[1] = 0;
        SelectWork.unk_14[1] = 0xFF;
    }
    player_work[0].unk_001 = player_work[0].unk_518[4];
    player_work[1].unk_001 = player_work[1].unk_518[4];
    cursor_point[0][0] = 0x60;
    cursor_point[0][1] = 0xE0;
    cursor_point[1][0] = 0x200;
    cursor_point[1][1] = 0x180;
    s->unk_000[0x2E] = 0;
    M2C_FIELD(Sys, s16 *, 0xE) = 0xE10;
    screen_fade_set(-1, 0xA, 0);
    reload_flag = 3;
    src = cursor_id_tbl[0];
    dst = cursor_id[0];
    for (i = 0; i < 0x80; i++) {
        c = *src;
        if (c >= 0 && c < 0x30) {
            w = ((s32 *)Sys)[c / 32 + 0x59];
            if (w & (1 << (c % 32))) {
                *dst++ = *src++;
            } else {
                *dst++ = -0x80;
                src++;
            }
        } else if ((Sys->unk_03B[0x13] == 1 || Sys->unk_126[5] != 0) && (c == 0x31 || c == 0x33)) {
            *dst++ = -0x80;
            src++;
        } else {
            *dst++ = *src++;
        }
    }
    for (i = 0; i < 0x168; i++) {
        map_id[i] = map_id_tbl[i];
    }
    for (i = 0; i < 0x168; i++) {
        cursor_map[i] = cursor_map_tbl[i];
    }
    s = Sys;
    bits = (s32 *)((u8 *)s + 0x164);
    if (!(bits[0] & 0x8000) && !(*(s32 *)((u8 *)s + 0x168) & 0x2000)) {
        map_id[0x52] = 0x80;
        map_id[0x66] = 0x80;
        map_id[0x3F] = 0x80;
        map_id[0x53] = 0x80;
        map_id[0x67] = 1;
        map_id[0x40] = 0x80;
        cursor_map[0x52] = 1;
        cursor_map[0x66] = 1;
        map_id[0x54] = 0x30;
        cursor_map[0x3F] = 3;
        cursor_map[0x53] = 3;
        cursor_map[0x67] = 0xA;
        cursor_map[0x40] = 3;
        cursor_map[0x54] = 0xA;
    } else if (!(bits[0] & 0x8000)) {
        map_id[0x52] = 0x80;
        map_id[0x66] = 0x80;
        map_id[0x53] = 0x2D;
        map_id[0x67] = 1;
        cursor_map[0x52] = 1;
        cursor_map[0x66] = 1;
        cursor_map[0x53] = 9;
        cursor_map[0x67] = 0xA;
    } else if (!(*(s32 *)((u8 *)s + 0x168) & 0x2000)) {
        map_id[0x3F] = 0x80;
        map_id[0x53] = 0xF;
        map_id[0x40] = 0x80;
        map_id[0x54] = 0x30;
        cursor_map[0x3F] = 3;
        cursor_map[0x53] = 0xB;
        cursor_map[0x40] = 3;
        cursor_map[0x54] = 0xA;
    }
    if (!(bits[0] & 0x80000000) && !(*(s32 *)((u8 *)s + 0x168) & 0x4000)) {
        map_id[0x126] = 0x32;
        map_id[0x13A] = 0x80;
        map_id[0x113] = 0x12;
        map_id[0x127] = 0x80;
        map_id[0x13B] = 0x80;
        map_id[0x114] = 0x80;
        map_id[0x128] = 0x80;
        cursor_map[0x126] = 0xC;
        cursor_map[0x13A] = 4;
        cursor_map[0x113] = 9;
        cursor_map[0x127] = 2;
        cursor_map[0x13B] = 4;
        cursor_map[0x114] = 2;
        cursor_map[0x128] = 2;
    } else if (!(bits[0] & 0x80000000)) {
        map_id[0x113] = 0x12;
        map_id[0x127] = 0x2E;
        map_id[0x114] = 0x80;
        map_id[0x128] = 0x80;
        cursor_map[0x113] = 9;
        cursor_map[0x127] = 0xC;
        cursor_map[0x114] = 2;
        cursor_map[0x128] = 2;
    } else if (!(*(s32 *)((u8 *)s + 0x168) & 0x4000)) {
        map_id[0x126] = 0x32;
        map_id[0x13A] = 0x80;
        map_id[0x127] = 0x1F;
        map_id[0x13B] = 0x80;
        cursor_map[0x126] = 0xC;
        cursor_map[0x13A] = 4;
        cursor_map[0x127] = 9;
        cursor_map[0x13B] = 4;
    }
    if (s->unk_03B[0x13] == 1 || s->unk_126[5] != 0) {
        map_id[0x41] = 0x80;
        map_id[0x55] = 0x30;
        map_id[0x42] = 0x80;
        map_id[0x56] = 0x21;
        cursor_map[0x41] = 3;
        cursor_map[0x55] = 0xB;
        cursor_map[0x42] = 3;
        cursor_map[0x56] = 0xA;
        map_id[0x124] = 0x22;
        map_id[0x138] = 0x80;
        map_id[0x125] = 0x32;
        map_id[0x139] = 0x80;
        cursor_map[0x124] = 0xC;
        cursor_map[0x138] = 4;
        cursor_map[0x125] = 9;
        cursor_map[0x139] = 4;
    }
    SelectWork.unk_00++;
}

extern u8 draw_dm00[];
void pl_sel_demo(PLW *wk);
void pl_sel_demo(PLW *wk) {
    s16 temp_v0;

    temp_v0 = M2C_FIELD(Sys, s16 *, 0x10) - 1;
    M2C_FIELD(Sys, s16 *, 0x10) = temp_v0;
    if ((s16) temp_v0 < 0) {
        SelectWork.unk_14[0] = 0;
        SelectWork.unk_14[1] = 0;
        M2C_FIELD(Sys, s16 *, 0xE) = 0xE10;
        SelectWork.unk_00 += 1;
    }
    SelectWork.unk_0A += 1;
    Work_move(5);
    GameTransSet((s32 *) draw_dm00);
}

static void pl_select_pl_sub(PLW *wk);
void pl_sel_main(PLW *wk);
void pl_sel_main(PLW *wk) {
    s32 var_s0;
    u8 *var_s1;

    if (*(s16 *)(Sys->unk_000 + 0xE) > 0) {
        *(s16 *)(Sys->unk_000 + 0xE) -= 1;
    }
    switch (SelectWork.unk_08) {
    case 0:
    case 1:
    case 2:
        var_s1 = (u8 *)player_work;
        var_s0 = 0;
        do {
            pl_select_pl_sub((PLW *)var_s1);
            var_s0 += 1;
            var_s1 += 0x5D0;
        } while (var_s0 < 2);
        break;
    case 3:
        SelectWork.unk_00 += 1;
        SelectWork.unk_0C = 0x3C;
        Sys->unk_000[0x2E] = 1;
        break;
    }
    Work_move(5);
    SelectWork.unk_0A += 1;
    GameTransSet((s32 *) draw_dm00);
}

void pl_sel_wait(PLW *wk);
void pl_sel_wait(PLW *wk) {
    u16 temp_v0;

    temp_v0 = --SelectWork.unk_0C;
    if ((temp_v0 & 0xFFFF) <= 0) {
        if (Sys->unk_126[5] == 0) {
            SelectWork.unk_00 += 1;
        } else {
            SelectWork.unk_00 = 0xB;
        }
        SelectWork.unk_0C = 0xCU;
        screen_fade_set(-1, 0xA, 1);
    }
    Work_move(5);
    SelectWork.unk_0A += 1;
    GameTransSet((s32 *) draw_dm00);
}

M2C_UNK load_player_face(M2C_UNK);
void rs_sel_init(PLW *wk);
void rs_sel_init(PLW *wk) {
    u16 temp_v0;

    temp_v0 = --SelectWork.unk_0C;
    if ((temp_v0 & 0xFFFF) <= 0) {
        SelectWork.unk_0C = 1U;
        if (LoadBusyCheck() == 0) {
            SelectWork.unk_00 += 1;
            Work_init_all();
            Palette_Init();
            Texture_Init();
            camera_init(0);
            bg_set(0);
            if (Sys->unk_03B[0x1E] != 0) {
                load_set(5);
            } else {
                load_player_face(3);
                load(5);
            }
            load_set(7);
            SelectWork.unk_0A = 0;
            SelectWork.unk_02 = 0;
            SelectWork.unk_03 = 0;
            SelectWork.unk_18 = 0;
            SelectWork.unk_19[0] = 0;
            SelectWork.unk_19[1] = 0;
            SelectWork.unk_04[0] = 0;
            SelectWork.unk_04[1] = 0;
            CpSnd_na_vo_Req(0x7B, 8);
            CpSnd_stream_play(0x10);
            Sys->unk_000[0x2E] = 0;
            screen_fade_set(-1, 0xA, 0);
            return;
        }
        goto block_10;
    }
    if (SelectWork.unk_0C == 1) {
        CpSnd_na_vo_Req(0x7C, 8);
        CpSnd_sl_vo_Req(9, 8, 0);
        sdStreamStopN();
    }
block_10:
    Work_move(5);
    SelectWork.unk_0A += 1;
    GameTransSet((s32 *) draw_dm00);
}

typedef struct { u8 b0; u8 p1[9]; u16 h0A; s16 h0C; u8 p2[0xA]; s8 b18; } SelW;
extern u8 draw_dm00[];
void rs_sel_main(PLW *wk);
void rs_sel_main(PLW *wk) {
    extern SELECT_WORK SelectWork;
    if (SelectWork.unk_18 != 0x30) {
        ratio_select();
    } else {
        SelectWork.unk_00 += 1;
        SelectWork.unk_0C = 0x28;
        Sys->unk_000[0x2E] = 1;
    }
    Work_move(5);
    SelectWork.unk_0A += 1;
    GameTransSet((s32 *)draw_dm00);
}

void rs_sel_end(PLW *wk);
void rs_sel_end(PLW *wk) {
    u16 temp_v0;

    temp_v0 = --SelectWork.unk_0C;
    if ((temp_v0 & 0xFFFF) <= 0) {
        Sys->unk_000[3] += 1;
        CpSnd_na_vo_Req(0x7C, 8);
        CpSnd_na_vo_Req(0x7D, 8);
        sdStreamStopN();
        Sys->unk_000[0x2E] = 1;
        SelectWork.unk_1B = 0xFF;
    }
    Work_move(5);
    SelectWork.unk_0A += 1;
    GameTransSet((s32 *) draw_dm00);
}

s8 Pl_color_set(s32, s32);
void sel_exit(PLW *wk);
void sel_exit(PLW *wk) {
    s32 i;
    s32 j;
    s32 k;
    u8 *p;
    u8 *q;
    SYS *sy;
    s32 s0;
    s8 a;

    p = (u8 *)player_work;
    i = 0;
    do {
        p[0x524] = i;
        p[0xAF4] = i;
        i += 1;
        p += 1;
    } while (i < 3);
    player_work->unk_518[0xF] = -1;
    player_work[1].unk_518[0xF] = -1;
    player_work->unk_518[0x16] = 0;
    player_work[1].unk_518[0x16] = 0;
    Sys->unk_000[2] = 2;
    Sys->unk_000[3] = 0;
    Sys->unk_000[4] = 0;
    Sys->unk_000[5] = 0;
    Sys->unk_000[6] = 0;
    Sys->unk_000[7] = 0;
    Sys->unk_03B[0xC8] |= Sys->unk_03B[0xC9];
    Sys->unk_03B[0xC9] = 0;
    Sys->unk_032 = 0;
    a = Sys->unk_03B[0xC8];
    if (a != 3) {
        s0 = !(a & 1) ? 0 : 1;
        {
            s32 ii;
            u8 *pp = (u8 *)&player_work[s0];
            for (ii = 0; ii < 3; ii++) {
                pp[0x520] = Pl_color_set(s0, ii);
                pp += 1;
            }
        }
    }
    if ((Sys->unk_126[5] != 0) && (Sys->unk_03B[0x1E] == 0)) {
        load_player_face(3);
    }
    switch (Sys->unk_126[5]) {
    case 0:
        break;
    case 1:
        if (Sys->unk_126[4] == 0) {
            player_work->unk_518[0x10] = 1;
            player_work[1].unk_518[0x10] = 1;
        } else {
            p = (u8 *)player_work;
            for (j = 0; j < 2; j++) {
                sy = Sys;
                for (k = 0, q = p; k < sy->unk_126[4]; k++) {
                    q[0x51C] = ((s8 *)p)[0x51C];
                    q[0x520] = ((s8 *)p)[0x520];
                    q[0x528] = 1;
                    q += 1;
                }
                p += 0x5D0;
            }
        }
        break;
    case 2:
        for (i = 0; i < 2; i++) {
            for (j = 0; j < player_work[i].unk_518[0x15]; j++) {
                player_work[i].unk_518[0x10 + j] = 1;
                if (player_work[i].unk_518[4 + j] == 0xFF) break;
            }
        }
        break;
    case 3:
        for (i = 0; i < 2; i++) {
            for (j = 0; j < player_work[i].unk_518[0x15]; j++) {
                player_work[i].unk_518[0x10 + j] = 1;
                if (player_work[i].unk_518[4 + j] == 0xFF) break;
            }
        }
        break;
    }
}

extern SELECT_WORK SelectWork;
extern void (*pl_sel_grv_sub_jmp__471[])(PLW *);
static void pl_select_grv_sub(PLW *wk) {
    pl_sel_grv_sub_jmp__471[SelectWork.unk_04[wk->unk_548]](wk);
}

s8 player_face_type_check();
void pl_sel_sub_grv_ck(PLW *wk);
void pl_sel_sub_grv_ck(PLW *wk) {
    s8 temp_a2 = wk->unk_548;
    SYS *sys = Sys;
    if (sys->unk_03B[0xC9] & (1 << temp_a2)) {
        *((u8 *)&SelectWork.unk_04[0] + temp_a2) += 1;
        return;
    }
    ((u8 *)&SelectWork.unk_04[0])[temp_a2] = 2;
    if (sys->unk_03B[0xC8] & (1 << wk->unk_548)) {
        wk->unk_518[0x25] = player_face_type_check(wk->unk_548, wk->unk_518[0x14], temp_a2, sys);
    }
}

void pl_sel_sub_grb(PLW *wk);
void pl_sel_sub_grb(PLW *wk) {
    s32 temp_a0;
    s32 temp_a1;
    u16 *pad;
    u8 *p;

    temp_a1 = wk->unk_518[0x14];
    pad = M2C_FIELD(wk, u16 **, 0x4EC);
    temp_a0 = pad[2] | pad[8];
    if (temp_a0 & 1) {
        wk->unk_518[0x14] = temp_a1 - 1;
    } else if (temp_a0 & 2) {
        wk->unk_518[0x14] = temp_a1 + 1;
    }
    if (Sys->unk_137[2] == 0) {
        if (wk->unk_518[0x14] < 0) {
            wk->unk_518[0x14] += 6;
        }
        if (wk->unk_518[0x14] >= 6) {
            wk->unk_518[0x14] -= 6;
        }
    } else {
        if (wk->unk_518[0x14] < 0) {
            wk->unk_518[0x14] += 8;
        }
        if (wk->unk_518[0x14] >= 8) {
            wk->unk_518[0x14] -= 8;
        }
    }
    if (wk->unk_518[0x14] != temp_a1) {
        reload_flag |= wk->unk_4B3[0x25] + 4;
        CpSnd_sl_vo_Req((wk->unk_548 * 4) & 0xFF, 8, 0);
    }
    if ((*(u16 **)(wk->unk_4B3 + 0x39))[2] & 0x8770) {
        wk->unk_518[0x25] = player_face_type_check(wk->unk_548, wk->unk_518[0x14]);
        p = (u8 *)&SelectWork.unk_04[0] + wk->unk_548;
        *p += 1;
        CpSnd_sl_vo_Req(((wk->unk_548 * 4) + 1) & 0xFF, 8, 0);
        return;
    }
    if ((M2C_FIELD(Sys, s16 *, 0xE) <= 0) && (_isdip(1, 0xD) == 0)) {
        wk->unk_518[0x25] = player_face_type_check(wk->unk_548, wk->unk_518[0x14]);
        p = (u8 *)&SelectWork.unk_04[0] + wk->unk_548;
        *p += 1;
        CpSnd_sl_vo_Req(((wk->unk_548 * 4) + 1) & 0xFF, 8, 0);
    }
}

void pl_sel_sub_grv_end(PLW *wk);
void pl_sel_sub_grv_end(PLW *wk) {
    SelectWork.unk_08 |= (u8)(1 << wk->unk_548);
    SelectWork.unk_04[wk->unk_548] = 3;
}

extern void (*pl_sel_grv_sub_jmp__523[])(PLW *);
static void pl_select_pl_sub(PLW *wk) {
    pl_sel_grv_sub_jmp__523[SelectWork.unk_04[wk->unk_548]](wk);
}

void pl_sel_sub_ck(PLW *wk);
void pl_sel_sub_ck(PLW *wk) {
    s8 i = wk->unk_548;
    if (Sys->unk_03B[0xC9] & (1 << i)) {
        if (Sys->unk_03B[0x13] != 1) {
            switch (Sys->unk_126[5]) {
            case 0:
                SelectWork.unk_04[i] += 1;
                break;
            case 1:
                SelectWork.unk_04[i] = 7;
                break;
            case 2:
                SelectWork.unk_04[i] = 4;
                break;
            case 3:
                SelectWork.unk_04[i] += 1;
                break;
            }
        } else {
            SelectWork.unk_04[i] = 7;
        }
    } else {
        SelectWork.unk_04[i] = 0xA;
    }
}

void cursor_sub2(PLW *wk);
void pl_sel_sub_pl(PLW *wk);
void pl_sel_sub_pl(PLW *wk) {
    extern s8 cursor_id[8][16];
    extern s8 pl_rand_tbl[0x30];
    SYS *sys;
    s8 x;
    s8 y;
    s8 c;
    s8 v;
    s8 slot;
    s8 i;
    s32 w;
    s32 n;
    s32 w2;

    if (SelectWork.unk_14[wk->unk_548] != 0) {
        return;
    }
    x = ((s8 *)&SelectWork.unk_0E[0][0])[wk->unk_548 * 2];
    y = ((s8 *)&SelectWork.unk_0E[0][1])[wk->unk_548 * 2];
    cursor_sub2(wk);
    c = cursor_id[((s8 *)&SelectWork.unk_0E[0][1])[wk->unk_548 * 2]][((s8 *)&SelectWork.unk_0E[0][0])[wk->unk_548 * 2]];
    if ((c == 0x31 || c == 0x33) && SelectWork.unk_06[wk->unk_548] == 0) {
        ((s8 *)&SelectWork.unk_0E[0][0])[wk->unk_548 * 2] = x;
        ((s8 *)&SelectWork.unk_0E[0][1])[wk->unk_548 * 2] = y;
    }
    wk->unk_001 = cursor_id[((s8 *)&SelectWork.unk_0E[0][1])[wk->unk_548 * 2]][((s8 *)&SelectWork.unk_0E[0][0])[wk->unk_548 * 2]];
    if (wk->unk_001 == 0x30 || wk->unk_001 == 0x32) {
        if (!((wk->unk_4EC[2] | ((u16 *)(old_sw_data + 4))[wk->unk_548 * 10]) & 0x8770)) {
            if (--SelectWork.unk_19[wk->unk_548] <= 0) {
                SelectWork.unk_19[wk->unk_548] = 3;
                sys = Sys;
            loop:
                if ((u32)++*(s8 *)&SelectWork.unk_1D[wk->unk_548] >= 0x30U) {
                    *(s8 *)&SelectWork.unk_1D[wk->unk_548] = 0;
                }
                slot = wk->unk_548;
                v = pl_rand_tbl[*(s8 *)&SelectWork.unk_1D[slot]];
                w = ((s32 *)sys)[v / 32 + 0x59];
                if (!(w & (1 << (v % 32)))) {
                    goto loop;
                }
                if (sys->unk_137[0] == 0) {
                    for (i = 0; i < SelectWork.unk_06[slot]; i++) {
                        if (wk->unk_518[i + 4] == v) {
                            goto loop;
                        }
                    }
                }
            }
        }
        wk->unk_001 = pl_rand_tbl[((s8 *)SelectWork.unk_1D)[wk->unk_548]];
    }
    if (wk->unk_001 != wk->unk_518[SelectWork.unk_06[wk->unk_548] + 4]) {
        if (wk->unk_001 < 0x30) {
            reload_flag |= wk->unk_4B3[0x25];
        }
        CpSnd_sl_vo_Req(((wk->unk_548 * 4) + 2) & 0xFF, 8, 0);
    }
    wk->unk_518[SelectWork.unk_06[wk->unk_548] + 4] = wk->unk_001;
    if ((wk->unk_4EC[2] | ((u16 *)(old_sw_data + 4))[wk->unk_548 * 10]) & 0x8770) {
        if (wk->unk_001 == 0x31 || wk->unk_001 == 0x33) {
            SelectWork.unk_04[wk->unk_548] = 0xA;
            SelectWork.unk_09 |= (u8)(1 << wk->unk_548);
            CpSnd_sl_vo_Req(((wk->unk_548 * 4) + 3) & 0xFF, 8, 0);
            return;
        }
        reload_flag |= wk->unk_4B3[0x25];
        switch ((wk->unk_4EC[2] | ((u16 *)(old_sw_data + 4))[wk->unk_548 * 10]) & 0x8770) {
        case 0x100:
            wk->unk_518[SelectWork.unk_06[wk->unk_548] + 8] = sel_color_set(wk->unk_548, SelectWork.unk_06[wk->unk_548], 0);
            break;
        case 0x200:
            wk->unk_518[SelectWork.unk_06[wk->unk_548] + 8] = sel_color_set(wk->unk_548, SelectWork.unk_06[wk->unk_548], 1);
            break;
        case 0x400:
            wk->unk_518[SelectWork.unk_06[wk->unk_548] + 8] = sel_color_set(wk->unk_548, SelectWork.unk_06[wk->unk_548], 2);
            break;
        case 0x10:
            wk->unk_518[SelectWork.unk_06[wk->unk_548] + 8] = sel_color_set(wk->unk_548, SelectWork.unk_06[wk->unk_548], 3);
            break;
        case 0x20:
            wk->unk_518[SelectWork.unk_06[wk->unk_548] + 8] = sel_color_set(wk->unk_548, SelectWork.unk_06[wk->unk_548], 4);
            break;
        case 0x40:
            wk->unk_518[SelectWork.unk_06[wk->unk_548] + 8] = sel_color_set(wk->unk_548, SelectWork.unk_06[wk->unk_548], 5);
            break;
        case 0x700:
            wk->unk_518[SelectWork.unk_06[wk->unk_548] + 8] = sel_color_set(wk->unk_548, SelectWork.unk_06[wk->unk_548], 6);
            break;
        case 0x70:
            wk->unk_518[SelectWork.unk_06[wk->unk_548] + 8] = sel_color_set(wk->unk_548, SelectWork.unk_06[wk->unk_548], 7);
            break;
        case 0x8000:
            if ((sys = Sys)->unk_137[1] != 0 && (w2 = ((s32 *)(((wk->unk_001 / 32) << 2) + (s32)sys))[0x5B], w2 & (1 << (wk->unk_001 % 32)))) {
                wk->unk_518[SelectWork.unk_06[wk->unk_548] + 8] = sel_color_set(wk->unk_548, SelectWork.unk_06[wk->unk_548], 8);
            } else {
                wk->unk_518[SelectWork.unk_06[wk->unk_548] + 8] = sel_color_set(wk->unk_548, SelectWork.unk_06[wk->unk_548], 0);
            }
            break;
        default:
            wk->unk_518[SelectWork.unk_06[wk->unk_548] + 8] = sel_color_set(wk->unk_548, SelectWork.unk_06[wk->unk_548], 0);
            break;
        }
        n = SelectWork.unk_06[wk->unk_548];
        if (n <= 3) {
            if (Sys->unk_03B[0x13] == 1) {
                SelectWork.unk_09 |= (u8)(1 << wk->unk_548);
            } else if (Sys->unk_126[5] == 1) {
                SelectWork.unk_09 |= (u8)(1 << wk->unk_548);
            } else if (Sys->unk_126[5] == 2 && n >= 2) {
                SelectWork.unk_09 |= (u8)(1 << wk->unk_548);
            } else {
                wk->unk_518[(u8)n + 4] = wk->unk_001;
            }
        } else {
            SelectWork.unk_09 |= (u8)(1 << wk->unk_548);
        }
        wk->timer = 0x20;
        SelectWork.unk_04[wk->unk_548]++;
        CpSnd_sl_vo_Req(((wk->unk_548 * 4) + 3) & 0xFF, 8, 0);
        SelectWork.unk_14[wk->unk_548] = 1;
        return;
    }
    if (M2C_FIELD(Sys, s16 *, 0xE) <= 0) {
        wk->unk_518[SelectWork.unk_06[wk->unk_548] + 8] = sel_color_set(wk->unk_548, SelectWork.unk_06[wk->unk_548], 0);
        CpSnd_sl_vo_Req(((wk->unk_548 * 4) + 3) & 0xFF, 8, 0);
        SelectWork.unk_04[wk->unk_548] = 0xA;
    }
}

M2C_UNK load_req_player_face_once(PLW *, u8);
void pl_sel_sub_end(PLW *wk);
void pl_sel_sub_end(PLW *wk) {
    s16 temp_v1;
    s8 temp_a1;

    if (wk->timer == 0x1C) {
        if (Sys->unk_03B[0x1E] != 0) {
            load_req_player_face_once(wk, SelectWork.unk_06[wk->unk_548]);
        }
        SelectWork.unk_06[wk->unk_548] += 1;
        SelectWork.unk_14[wk->unk_548] = 3;
    }
    temp_v1 = wk->timer - 1;
    wk->timer = temp_v1;
    if ((s16) temp_v1 < 0) {
        temp_a1 = wk->unk_548;
        if (SelectWork.unk_06[temp_a1] >= 3) {
            SelectWork.unk_04[temp_a1] = 0xA;
        } else {
            SelectWork.unk_04[temp_a1] += 1;
            if (!(SelectWork.unk_09 & (1 << wk->unk_548))) {
                sel_next_player_set(wk);
            }
        }
        SelectWork.unk_14[wk->unk_548] = 2;
        wk->timer = 4;
    }
}

void pl_sel_sub_wait1(PLW *wk);
void pl_sel_sub_wait1(PLW *wk) {
    s16 temp_v1;

    temp_v1 = wk->timer - 1;
    wk->timer = temp_v1;
    if ((s16)temp_v1 < 0) {
        SelectWork.unk_04[wk->unk_548]++;
        SelectWork.unk_14[wk->unk_548] = 0;
    }
}

extern s8 cursor_id[8][16];
extern s8 pl_rand_tbl[0x30];
static void sel_next_player_set(PLW *wk) {
    SYS *sys;
    s8 slot;
    s8 v;
    s32 i;
    s32 w;

    cursor_ck2(wk);
    wk->unk_001 = cursor_id[((s8 *)&SelectWork.unk_0E[0][1])[wk->unk_548 * 2]][((s8 *)&SelectWork.unk_0E[0][0])[wk->unk_548 * 2]];
    if (wk->unk_001 == 0x30 || wk->unk_001 == 0x32) {
        SelectWork.unk_19[wk->unk_548] = 3;
        ((s8 *)SelectWork.unk_1D)[wk->unk_548] += 3;
        ((s8 *)SelectWork.unk_1D)[wk->unk_548] *= 7;
        ((s8 *)SelectWork.unk_1D)[wk->unk_548] = (u32)((s8 *)SelectWork.unk_1D)[wk->unk_548] % 48U;
        sys = Sys;
    loop:
        if ((u32)++*(s8 *)&SelectWork.unk_1D[wk->unk_548] >= 0x30U) {
            *(s8 *)&SelectWork.unk_1D[wk->unk_548] = 0;
        }
        slot = wk->unk_548;
        v = pl_rand_tbl[*(s8 *)&SelectWork.unk_1D[slot]];
        w = ((s32 *)sys)[v / 32 + 0x59];
        if (!(w & (1 << (v % 32)))) {
            goto loop;
        }
        if (sys->unk_137[0] == 0) {
            for (i = 0; i < SelectWork.unk_06[slot]; i++) {
                if (wk->unk_518[i + 4] == v) {
                    goto loop;
                }
            }
        }
        wk->unk_001 = pl_rand_tbl[((s8 *)SelectWork.unk_1D)[slot]];
    }
    wk->unk_518[SelectWork.unk_06[wk->unk_548] + 4] = wk->unk_001;
    reload_flag |= wk->unk_4B3[0x25];
}

void pl_sel_sub_end_ck(PLW *wk);
void pl_sel_sub_end_ck(PLW *wk) {
    u8 n;

    if (Sys->unk_126[5] != 0) {
        if (M2C_FIELD(Sys, s16 *, 0xE) <= 0) {
            SelectWork.unk_04[wk->unk_548] = 0xC;
            wk->timer2 = 0;
            return;
        }
    } else if (M2C_FIELD(Sys, s16 *, 0xE) <= 0 && SelectWork.unk_06[wk->unk_548] == 0) {
        SelectWork.unk_04[wk->unk_548] = 0xC;
        wk->unk_518[SelectWork.unk_06[wk->unk_548] + 4] = wk->unk_001;
        wk->unk_518[SelectWork.unk_06[wk->unk_548] + 8] = sel_color_set(wk->unk_548, SelectWork.unk_06[wk->unk_548], 0);
        SelectWork.unk_14[wk->unk_548] = 1;
        reload_flag |= M2C_FIELD(wk, s8 *, 0x4D8);
        SelectWork.unk_09 |= (u8)(1 << wk->unk_548);
        wk->timer2 = 0x20;
        return;
    }
    SelectWork.unk_08 |= (u8)(1 << wk->unk_548);
    SelectWork.unk_04[wk->unk_548]++;
    if (Sys->unk_03B[0xC9] & M2C_FIELD(wk, s8 *, 0x4D8)) {
        n = SelectWork.unk_06[wk->unk_548];
        if (n == 0) {
            M2C_FIELD(wk, u8 *, 0x52D) = 1;
            return;
        }
        M2C_FIELD(wk, u8 *, 0x52D) = n;
    }
}

void pl_sel_sub_wait(PLW *wk) {

}

void pl_sel_sub_time_over(PLW *wk);
void pl_sel_sub_time_over(PLW *wk) {
    s16 t;
    u8 v;
    s32 sel;

    if (wk->timer2 == 0) {
        if (Sys->unk_03B[0xC9] & wk->unk_4B3[0x25]) {
            sel = SelectWork.unk_06[wk->unk_548];
            if (sel < Sys->unk_126[5]) {
                wk->unk_518[(u8)sel + 4] = wk->unk_001;
                wk->unk_518[SelectWork.unk_06[wk->unk_548] + 8] = sel_color_set(wk->unk_548, SelectWork.unk_06[wk->unk_548], 0);
                reload_flag |= wk->unk_4B3[0x25];
                SelectWork.unk_14[wk->unk_548] = 1;
                if (SelectWork.unk_06[wk->unk_548] >= Sys->unk_126[5] - 1) {
                    SelectWork.unk_09 |= (u8)(1 << wk->unk_548);
                }
                wk->timer2 = 0x20;
                return;
            }
            SelectWork.unk_08 |= (u8)(1 << wk->unk_548);
            SelectWork.unk_04[wk->unk_548] = 0xB;
            if (Sys->unk_03B[0xC9] & wk->unk_4B3[0x25]) {
                v = SelectWork.unk_06[wk->unk_548];
                if (v == 0) {
                    wk->unk_518[0x15] = 1;
                    return;
                }
                wk->unk_518[0x15] = v;
            }
        }
    } else {
        t = wk->timer2 - 1;
        wk->timer2 = t;
        if (t == 0x1C) {
            if (SelectWork.unk_06[wk->unk_548] <= Sys->unk_126[5] - 1 || (Sys->unk_126[5] == 0 && SelectWork.unk_06[wk->unk_548] == 0)) {
                if (Sys->unk_03B[0x1E] != 0) {
                    load_req_player_face_once(wk, SelectWork.unk_06[wk->unk_548]);
                }
                SelectWork.unk_14[wk->unk_548] = 3;
                SelectWork.unk_06[wk->unk_548] += 1;
            }
        } else if (wk->timer2 == 8) {
            if (SelectWork.unk_06[wk->unk_548] <= Sys->unk_126[5] - 1) {
                SelectWork.unk_14[wk->unk_548] = 2;
                if (SelectWork.unk_06[wk->unk_548] < Sys->unk_126[5]) {
                    sel_next_player_set(wk);
                    return;
                }
            }
        } else if (wk->timer2 == 1) {
            SelectWork.unk_14[wk->unk_548] = 0;
        }
    }
}

extern s8 cursor_ck_tbl[];
static void cursor_ck2(PLW *wk) {
    SYS *sys;
    s8 c;
    s8 col;
    s8 i;
    u8 n;

    sys = Sys;
    if (sys->unk_137[0] != 0) {
        return;
    }
    c = cursor_id[(s8)SelectWork.unk_0E[wk->unk_548][1]][(s8)SelectWork.unk_0E[wk->unk_548][0]];
    if (c == 0x30 || c == 0x32) {
        return;
    }
    col = SelectWork.unk_0E[wk->unk_548][0];
loop:
    if (col < cursor_ck_tbl[(s8)SelectWork.unk_0E[wk->unk_548][1]]) {
        SelectWork.unk_0E[wk->unk_548][0] = (s8)SelectWork.unk_0E[wk->unk_548][0] + 1;
        if ((s8)SelectWork.unk_0E[wk->unk_548][0] >= 16) {
            SelectWork.unk_0E[wk->unk_548][0] -= 16;
        }
    } else {
        SelectWork.unk_0E[wk->unk_548][0] = (s8)SelectWork.unk_0E[wk->unk_548][0] - 1;
        if ((s8)SelectWork.unk_0E[wk->unk_548][0] < 0) {
            SelectWork.unk_0E[wk->unk_548][0] += 16;
        }
    }
    if (cursor_id[(s8)SelectWork.unk_0E[wk->unk_548][1]][(s8)SelectWork.unk_0E[wk->unk_548][0]] < 0) {
        goto loop;
    }
    if (sys->unk_137[0] == 0) {
    n = SelectWork.unk_06[wk->unk_548];
    for (i = 0; i < n; i++) {
        if (wk->unk_518[4 + i] == cursor_id[(s8)SelectWork.unk_0E[wk->unk_548][1]][(s8)SelectWork.unk_0E[wk->unk_548][0]]) {
            goto loop;
        }
    }
    }
}

static s32 pl_color_ck_001B7FF0(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 sel_color_set(s32 arg0, s32 arg1, s32 arg2) {
    s32 c;

    c = player_work[arg0].unk_518[arg1 + 4];
    if (c == -1) {
        return 0;
    }
    if (pl_color_ck_001B7FF0(arg0, arg1, c, arg2) != 0) {
        do {
            arg2 = arg2 + 1;
            if ((Sys->unk_137[1] != 0) && (((struct { s8 p[0x16C]; s32 f[2]; } *)Sys)->f[c / 32] & (1 << (c % 32)))) {
                arg2 = arg2 % 9;
            } else {
                arg2 = arg2 % 8;
            }
        } while (pl_color_ck_001B7FF0(arg0, arg1, c, arg2) != 0);
    }
    return arg2 & 0xFF;
}

static s32 pl_color_ck_001B7FF0(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 side = arg0 ^ 1;
    s32 i = 0;
    u8 *p;

    if (0 < arg1) {
        p = (u8 *)&player_work[arg0];
        do {
            if (arg2 == *(s8 *)(p + 0x51c) && arg3 == *(s8 *)(p + 0x520)) {
                return 0xFF;
            }
            i++;
            p++;
        } while (i < arg1);
    }
    p = (u8 *)&player_work[side];
    arg0 = 0;
    do {
        if (arg2 == *(s8 *)(p + 0x51c) && arg3 == *(s8 *)(p + 0x520)) {
            return 0xFF;
        }
        arg0++;
        p++;
    } while (arg0 < 3);
    return 0;
}

static void tex_select_sub(PLW *wk);
void sel_stage();
static void tex_select_sub(PLW *wk);
void TextSelect(void) {
    s32 i;
    PLW *p;
    s32 k;
    SelSw2 *dst;
    SelSw2 *src;
    s32 j;
    SelSw2 *d2;
    SelSw2 *s2;

    switch (SelectWork.unk_08) {
    case 0:
    case 1:
    case 2:
        p = player_work;
        for (i = 0; i < 2; i++, p++) {
            tex_select_sub(p);
        }
        break;
    case 3:
        sel_stage();
        break;
    default:
        Sys->unk_000[3] += 1;
        load_player_face(3);
        if (Sys->unk_03B[0x1E] != 0) {
            load_req(6);
            load_req(0);
        }
        break;
    }
    p = player_work;
    for (i = 0; i < 2; i++, p++) {
        pl_sel_disp(p);
    }
    src = (SelSw2 *)player_work[0].unk_4EC;
    dst = (SelSw2 *)old_sw_data;
    k = 5;
    do {
        k -= 1;
        *dst = *src;
        src++;
        dst++;
    } while (k > 0);
    s2 = (SelSw2 *)player_work[1].unk_4EC;
    d2 = (SelSw2 *)(old_sw_data + 0x14);
    j = 5;
    do {
        j -= 1;
        *d2 = *s2;
        s2++;
        d2++;
    } while (j > 0);
}

extern void (*tex_sel_sub_jmp__960[])();
static void tex_select_sub(PLW *wk) {
    s8 temp_a1;

    temp_a1 = wk->unk_548;
    tex_sel_sub_jmp__960[SelectWork.unk_04[temp_a1]](wk);
}

extern SELECT_WORK SelectWork;
void tex_sel_sub_ck(PLW *wk);
void tex_sel_sub_ck(PLW *wk) {
    SelectWork.unk_04[wk->unk_548] += 1;
}

void tex_sel_sub_grb(PLW *wk);
void tex_sel_sub_grb(PLW *wk) {
    s32 temp_a0;
    s32 temp_a1;
    u16 *pad;
    u8 *p;

    temp_a1 = wk->unk_518[0x14];
    pad = M2C_FIELD(wk, u16 **, 0x4EC);
    temp_a0 = pad[2] | pad[8];
    if (temp_a0 & 4) {
        wk->unk_518[0x14] = temp_a1 - 1;
    } else if (temp_a0 & 8) {
        wk->unk_518[0x14] = temp_a1 + 1;
    }
    if (wk->unk_518[0x14] < 0) {
        wk->unk_518[0x14] += 8;
    }
    if (wk->unk_518[0x14] >= 8) {
        wk->unk_518[0x14] -= 8;
    }
    if (wk->unk_518[0x14] != temp_a1) {
        reload_flag |= wk->unk_4B3[0x25] + 4;
        CpSnd_sl_vo_Req((wk->unk_548 * 4) & 0xFF, 8, 0);
    }
    if ((*(u16 **)(wk->unk_4B3 + 0x39))[2] & 0x8770) {
        wk->unk_518[0x25] = player_face_type_check(wk->unk_548, wk->unk_518[0x14]);
        p = (u8 *)&SelectWork.unk_04[0] + wk->unk_548;
        *p += 1;
        CpSnd_sl_vo_Req(((wk->unk_548 * 4) + 1) & 0xFF, 8, 0);
    }
}

void tex_sel_sub_pl(PLW *wk);
void tex_sel_sub_pl(PLW *wk) {
    s32 sw;

    sw = wk->unk_4EC[2] | wk->unk_4EC[8];
    if (sw & 4) {
        wk->unk_518[SelectWork.unk_06[wk->unk_548] + 4] -= 1;
    } else if (sw & 8) {
        wk->unk_518[SelectWork.unk_06[wk->unk_548] + 4] += 1;
    } else if (sw & 1) {
        wk->unk_518[SelectWork.unk_06[wk->unk_548] + 4] -= 0x10;
    } else if (sw & 2) {
        wk->unk_518[SelectWork.unk_06[wk->unk_548] + 4] += 0x10;
    }
    if (wk->unk_518[SelectWork.unk_06[wk->unk_548] + 4] >= 0x30) {
        wk->unk_518[SelectWork.unk_06[wk->unk_548] + 4] -= 0x30;
    }
    if (wk->unk_518[SelectWork.unk_06[wk->unk_548] + 4] < 0) {
        wk->unk_518[SelectWork.unk_06[wk->unk_548] + 4] += 0x30;
    }
    if (wk->unk_4EC[2] & 0x8770) {
        SelectWork.unk_04[wk->unk_548] += 1;
    }
}

void tex_sel_sub_col(PLW *wk);
void tex_sel_sub_col(PLW *wk) {
    s32 sw;

    sw = wk->unk_4EC[2] | wk->unk_4EC[8];
    if (sw & 4) {
        wk->unk_518[SelectWork.unk_06[wk->unk_548] + 8] -= 1;
    } else if (sw & 8) {
        wk->unk_518[SelectWork.unk_06[wk->unk_548] + 8] += 1;
    }
    if (wk->unk_518[SelectWork.unk_06[wk->unk_548] + 8] >= 8) {
        wk->unk_518[SelectWork.unk_06[wk->unk_548] + 8] = 0;
    }
    if (wk->unk_518[SelectWork.unk_06[wk->unk_548] + 8] >= 0x40) {
        wk->unk_518[SelectWork.unk_06[wk->unk_548] + 8] = 7;
    }
    if (wk->unk_4EC[2] & 0x8770) {
        SelectWork.unk_04[wk->unk_548] += 1;
        SelectWork.unk_06[wk->unk_548] += 1;
    }
}

extern SELECT_WORK SelectWork;
void tex_sel_sub_end();
void tex_sel_sub_end(PLW *wk) {
    SelectWork.unk_04[wk->unk_548] = 0xE;
    SelectWork.unk_12[wk->unk_548] = 0;
}

void tex_sel_sub_check(PLW *wk);
void tex_sel_sub_check(PLW *wk) {
    SelectWork.unk_04[wk->unk_548] += 1;
}

void tex_sel_sub_end_ck(PLW *wk);
void tex_sel_sub_end_ck(PLW *wk) {
    u8 v;
    SelectWork.unk_08 |= (u8)(1 << wk->unk_548);
    SelectWork.unk_04[wk->unk_548] += 1;
    if (Sys->unk_03B[0xC9] & wk->unk_4B3[0x25]) {
        v = SelectWork.unk_06[wk->unk_548];
        if (v == 0) {
            wk->unk_518[0x15] = 1;
            return;
        }
        wk->unk_518[0x15] = v;
    }
}

void tex_sel_sub_wait(PLW *wk) {

}

void GTrPrint(s16 x, s16 y, s32 col, char *fmt, ...);
extern char anon_1089_003CD010[];
extern char anon_1090_003CD020[];
extern char anon_1091_003CD040[];
extern char anon_1092[];
extern char anon_1093[];
extern char anon_1094[];
extern char anon_1095[];
extern char anon_1096[];
extern char anon_1097[];
extern char anon_1098[];
extern char anon_1099[];
extern char anon_1100_003CD138[];
extern s8 stage_type;
static void pl_sel_disp(PLW *wk) {
    GTrPrint((wk->unk_548 * 100 + 6) * 4, 0x28, 9, anon_1089_003CD010, wk->unk_548 + 1);
    if (wk->unk_518[0x14] == 0) {
        GTrPrint((wk->unk_548 * 100 + 6) * 4, 0x48, 9, anon_1090_003CD020);
    } else if (wk->unk_518[0x14] == 1) {
        GTrPrint((wk->unk_548 * 100 + 6) * 4, 0x48, 9, anon_1091_003CD040);
    } else if (wk->unk_518[0x14] == 2) {
        GTrPrint((wk->unk_548 * 100 + 6) * 4, 0x48, 9, anon_1092);
    } else if (wk->unk_518[0x14] == 3) {
        GTrPrint((wk->unk_548 * 100 + 6) * 4, 0x48, 9, anon_1093);
    } else if (wk->unk_518[0x14] == 4) {
        GTrPrint((wk->unk_548 * 100 + 6) * 4, 0x48, 9, anon_1094);
    } else if (wk->unk_518[0x14] == 5) {
        GTrPrint((wk->unk_548 * 100 + 6) * 4, 0x48, 9, anon_1095);
    } else if (wk->unk_518[0x14] == 6) {
        GTrPrint((wk->unk_548 * 100 + 6) * 4, 0x48, 9, anon_1096);
    } else if (wk->unk_518[0x14] == 7) {
        GTrPrint((wk->unk_548 * 100 + 6) * 4, 0x48, 9, anon_1097);
    }
    if (SelectWork.unk_04[wk->unk_548] >= 2) {
        GTrPrint(((s8)wk->unk_548 * 100 + 6) * 4, 0x68, 9, anon_1098, wk->unk_518[4]);
    }
    if (SelectWork.unk_04[wk->unk_548] >= 3) {
        GTrPrint(((s8)wk->unk_548 * 100 + 6) * 4, 0x88, 9, anon_1099, wk->unk_518[8]);
    }
    if (wk->unk_548 == 0 && SelectWork.unk_08 >= 3) {
        GTrPrint(0xC8, 0x108, 9, anon_1100_003CD138, stage_type);
    }
}

extern s8 stage_type;
void sel_stage(PLW *wk) {
    s32 i;
    PLW *p;
    u16 *pad;
    s32 sw;

    p = player_work;
    for (i = 0; i < 2; i++, p++) {
        pad = M2C_FIELD(p, u16 **, 0x4EC);
        sw = pad[2] | pad[8];
        if (sw & 4) {
            stage_type--;
        } else if (sw & 8) {
            stage_type++;
        }
    }
    if (stage_type >= 11) {
        stage_type = 0;
    }
    if (stage_type < 0) {
        stage_type = 10;
    }
    if ((player_work[0].unk_4EC[2] | player_work[1].unk_4EC[2]) & 0x8770) {
        SelectWork.unk_08++;
    }
}

u8 point2id(PLW *wk);
u8 point2id(PLW *wk) {
    extern s32 cursor_point[][2];
    extern u8 cursor_map[][20];
    extern u8 map_id[][20];
    extern u8 D_0046A80F[][20];
    s32 x, y;
    s32 fx, fy;

    x = cursor_point[wk->unk_548][0];
    y = cursor_point[wk->unk_548][1];
    fx = x & 0x1F;
    fy = y & 0x1F;
    switch (cursor_map[y / 32][x / 32]) {
    case 9:
    case 10:
    case 11:
    case 12:
        return map_id[y / 32][x / 32];
    case 14:
        if (0x1F - fy < fx) {
            return map_id[y / 32][x / 32];
        } else {
            return D_0046A80F[y / 32][x / 32];
        }
    case 13:
        if (fy < fx) {
            return map_id[y / 32][x / 32];
        } else {
            return D_0046A80F[y / 32][x / 32];
        }
    default:
        while (1) {
        }
    }
}

static void point_hosei(PLW *wk, u8 dir);
static void point_hosei(PLW *wk, u8 dir) {
    extern s32 cursor_point[][2];
    extern u8 cursor_map[][20];
    s32 x, y;
    s32 bx, by, fx, fy;

    x = cursor_point[wk->unk_548][0];
    y = cursor_point[wk->unk_548][1];
    for (;;) {
        bx = x & ~0x1F;
        by = y & ~0x1F;
        fx = x & 0x1F;
        fy = y & 0x1F;
        switch (cursor_map[y / 32][x / 32]) {
        case 1:
            y = by + fy;
            x = bx + 0x20;
            continue;
        case 2:
            y = by + fy;
            x = bx - 1;
            continue;
        case 3:
            x = bx + fx;
            y = by + 0x20;
            continue;
        case 4:
            x = bx + fx;
            y = by - 1;
            continue;
        case 5:
            switch (dir) {
            case 1:
            case 2:
                bx += 0x20;
                fx = 0;
                break;
            case 4:
            case 5:
                by -= 0x20;
                fy = 0x1F;
                break;
            default:
                if (fy < 0x1F - fx) {
                    by -= 0x20;
                    fy = 0x1F;
                } else {
                    bx += 0x20;
                    fx = 0;
                }
                break;
            }
            x = bx + fx;
            y = by + fy;
            continue;
        case 6:
            if (fy < fx) {
                by += 0x20;
                fy = 0;
            } else {
                bx += 0x20;
                fx = 0;
            }
            x = bx + fx;
            y = by + fy;
            continue;
        case 7:
            switch (dir) {
            case 0:
            case 1:
                by += 0x20;
                fy = 0;
                break;
            case 5:
            case 6:
                bx -= 0x20;
                fx = 0x1F;
                break;
            default:
                if (0x1F - fx < fy) {
                    by += 0x20;
                    fy = 0;
                } else {
                    bx -= 0x20;
                    fx = 0x1F;
                }
                break;
            }
            x = bx + fx;
            y = by + fy;
            continue;
        case 8:
            if (fy < fx) {
                by -= 0x20;
                fy = 0x1F;
            } else {
                bx -= 0x20;
                fx = 0x1F;
            }
            x = bx + fx;
            y = by + fy;
            continue;
        case 9:
            switch (dir) {
            case 1:
            case 2:
                if (fx < fy) {
                    fx = fy + 1;
                    if (fx > 0x1F) {
                        fx = 0x1F;
                    }
                }
                break;
            case 4:
            case 5:
                if (fx < fy) {
                    fy = fx - 1;
                    if (fy < 0) {
                        fy = 0;
                    }
                }
                break;
            default:
                if (fx < fy) {
                    fx = (fx + fy) / 2 + 1;
                    if (fx > 0x1F) {
                        fx = 0x1F;
                    }
                    fy = fx - 1;
                    if (fy < 0) {
                        fy = 0;
                    }
                }
                break;
            }
            x = bx + fx;
            y = by + fy;
            break;
        case 10:
            switch (dir) {
            case 3:
            case 4:
                if (fx < 0x1F - fy) {
                    fy = 0x20 - fx;
                    if (fy > 0x1F) {
                        fy = 0x1F;
                    }
                }
                break;
            case 6:
            case 7:
                if (fx < 0x1F - fy) {
                    fx = 0x1E - fy;
                    if (fx < 0) {
                        fx = 0;
                    }
                }
                break;
            default:
                if (fx < 0x1F - fy) {
                    fx = 0x1F - ((0x1F - fx) + fy) / 2;
                    if (fx < 0) {
                        fx = 0;
                    }
                    fy = 0x20 - fx;
                    if (fy > 0x1F) {
                        fy = 0x1F;
                    }
                }
                break;
            }
            x = bx + fx;
            y = by + fy;
            break;
        case 11:
            switch (dir) {
            case 0:
            case 1:
                if (fy < fx) {
                    fy = fx + 1;
                    if (fy > 0x1F) {
                        fy = 0x1F;
                    }
                }
                break;
            case 5:
            case 6:
                if (fy < fx) {
                    fx = fy - 1;
                    if (fx < 0) {
                        fx = 0;
                    }
                }
                break;
            default:
                if (fy < fx) {
                    fx = (fx + fy) / 2;
                    fy = fx - 1;
                    if (fy < 0) {
                        fy = 0;
                    }
                }
                break;
            }
            x = bx | fx;
            y = by | fy;
            break;
        case 12:
            switch (dir) {
            case 0:
            case 7:
                if (0x1F - fy < fx) {
                    fy = 0x1E - fx;
                    if (fy < 0) {
                        fy = 0;
                    }
                }
                break;
            case 2:
            case 3:
                if (0x1F - fy < fx) {
                    fx = 0x20 - fy;
                    if (fx > 0x1F) {
                        fx = 0x1F;
                    }
                }
                break;
            default:
                if (0x1F - fy < fx) {
                    fx = 0x1F - ((0x1F - fx) + fy) / 2;
                    if (fx < 0) {
                        fx = 0;
                    }
                    fy = 0x1E - fx;
                    if (fy < 0) {
                        fy = 0;
                    }
                }
                break;
            }
            x = bx | fx;
            y = by | fy;
            break;
        case 13:
        case 14:
            break;
        default:
            while (1) {
            }
        }
        break;
    }
    cursor_point[wk->unk_548][0] = x;
    cursor_point[wk->unk_548][1] = y;
}

extern s32 cursor_point[][2];
static u8 point_lever_ck(PLW *wk);
static u8 point_lever_ck(PLW *wk) {
    u16 lv;
    u8 ret;

    lv = *wk->unk_4EC;
    ret = 0xFF;
    if (!(lv & 0xF)) {
        return 0xFF;
    }
    if ((lv & 5) == 5) {
        cursor_point[wk->unk_548][0] -= 4;
        cursor_point[wk->unk_548][1] += 4;
        ret = 3;
    } else if ((lv & 6) == 6) {
        cursor_point[wk->unk_548][0] -= 4;
        cursor_point[wk->unk_548][1] -= 4;
        ret = 5;
    } else if ((lv & 9) == 9) {
        cursor_point[wk->unk_548][0] += 4;
        cursor_point[wk->unk_548][1] += 4;
        ret = 1;
    } else if ((lv & 0xA) == 0xA) {
        cursor_point[wk->unk_548][0] += 4;
        cursor_point[wk->unk_548][1] -= 4;
        ret = 7;
    } else if (lv & 4) {
        cursor_point[wk->unk_548][0] -= 4;
        ret = 0;
    } else if (lv & 8) {
        cursor_point[wk->unk_548][0] += 4;
        ret = 4;
    } else if (lv & 1) {
        cursor_point[wk->unk_548][1] += 4;
        ret = 2;
    } else if (lv & 2) {
        cursor_point[wk->unk_548][1] -= 4;
        ret = 6;
    }
    return ret;
}

u8 cursor_sub(PLW *wk);
u8 cursor_sub(PLW *wk) {
    u8 dir;

    dir = point_lever_ck(wk);
    if (dir != 0xFF) {
        point_hosei(wk, dir);
    }
    return point2id(wk);
}

static s32 same_char_ck(PLW *arg0, s32 arg1);
static s32 same_char_ck(PLW *arg0, s32 arg1) {
    s32 var_a1;

    if (Sys->unk_137[0] != 0) {
        return 1;
    }
    for (var_a1 = 0; var_a1 < SelectWork.unk_06[arg0->unk_548]; var_a1++) {
        if (arg0->unk_518[var_a1 + 4] == (arg1 & 0xFF)) return 0;
    }
    return 1;
}

u8 cursor_sub(PLW *wk);
extern u8 id_cursor[52][2];
extern s8 cursor_id[8][16];
void cursor_sub2(PLW *wk);
void cursor_sub2(PLW *wk) {
    u32 r;
    s32 c;
    s8 v;
    s32 w;
    u8 col;
    u8 row;

    r = cursor_sub(wk);
    c = r;
    if (c == 0x31 || c == 0x33) {
        if (SelectWork.unk_06[wk->unk_548] == 0) {
            return;
        }
    }
    v = cursor_id[id_cursor[(u8)r][1]][id_cursor[(u8)r][0]];
    if (v == -1) {
        return;
    }
    if (v == -0x80) {
        return;
    }
    w = ((s32 *)((c / 32 << 2) + (s32)Sys))[0x59];
    if (w & (1 << (c % 32))) {
        if ((s8)same_char_ck(wk, r) != 0) {
            col = id_cursor[(u8)r][0];
            ((u8 *)&SelectWork.unk_0E[0][0])[wk->unk_548 * 2] = col;
            row = id_cursor[(u8)r][1];
            ((u8 *)&SelectWork.unk_0E[0][1])[wk->unk_548 * 2] = row;
            if (c == cursor_id[row][col]) {
                return;
            }
            for (;;) {
            }
        }
    }
    if ((u32)(c - 0x30) < 4) {
        ((u8 *)&SelectWork.unk_0E[0][0])[wk->unk_548 * 2] = id_cursor[(u8)r][0];
        ((u8 *)&SelectWork.unk_0E[0][1])[wk->unk_548 * 2] = id_cursor[(u8)r][1];
    }
}
