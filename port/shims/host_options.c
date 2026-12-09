/* Options screens of the desktop game (native port; PSP without VIDEO): RESET SAVE DATA (P191, the MEMORY CARD entry) and VIDEO
 * (P199, an entry of its own: docs/native-port.md "VIDEO options"). Functions here win over the matched ones, which stay
 * linked as <name>__matched; the PS2 Options come back with PORT_SAVE_FLOW=card (host_save.c port_save_card_flow). */
#if defined(__wasm__) || defined(__PSP__)
#include <stdio.h>
#include <string.h>

int port_save_card_flow(void);   /* host_save.c */
void port_save_reset(void);
#define CARD port_save_card_flow()

extern unsigned char *Sys;
extern signed char CS_Option_Work[0x80];
#define SYS8(off) (*(signed char *)(Sys + (off)))
#define SYS16(off) (*(short *)(Sys + (off)))
void load(int);

/* ---- Options: the MEMORY CARD entry (item 4) opens RESET SAVE DATA, a yes/no screen drawn with the game font in
 * the options frame, instead of the card menu (memorycard_option_move). ---- */
void memorycard_option_move__matched(void);
void cs_option_init_sub(void);
void option_set_common(void);
void option_menu_return(void);
int shot_ok_ck_no_snd(void);
int shot_ng_ck_no_snd(void);
unsigned short op_swdata(void);
void cs_snd_ok(int);
void cs_snd_can(int);
void cs_snd_cur(int);
void cs_snd_cur2(int);
void screen_fade_set(int, int, int);
signed char LoadBusyCheck(void);
void op_buff_set(void);
void CS_SoundDefault(void);
void yes_no_disp_yu(int flag, int y);
void gfDisp_yu(float x, int col, float y, void *str);

static void text_c(const char *s, int y, int col) {
    char buf[64];
    snprintf(buf, sizeof buf, "%s", s);
    gfDisp_yu((float)(320 - (int)(strlen(buf) / 2) * 10), col, (float)y, buf);
}

void cpBeta(void *rect);
/* A window as auto_load_window (src/auto.c) draws its own: a border, then the dark body. */
static void panel(float x0, float y0, float x1, float y1) {
    union { float f[12]; int i[12]; } u;
    memset(&u, 0, sizeof u);
    u.f[0] = x0 - 2; u.f[1] = y0 - 2; u.f[6] = x1 + 2; u.f[7] = y1 + 2; u.f[2] = u.f[8] = 11.93f;
    u.i[5] = u.i[11] = -1;
    cpBeta(u.f);
    u.f[0] = x0; u.f[1] = y0; u.f[6] = x1; u.f[7] = y1; u.f[2] = u.f[8] = 11.92f;
    u.i[5] = u.i[11] = (int)0xD0000000;
    cpBeta(u.f);
}

/* RESET SAVE DATA and VIDEO in the lettering of the other Options entries, put together from words of their sheets (textures
 * 0x890 + n of load 0x29; AFS02 #184): letters or words {sheet, u, v, width, gap before}, 20 texels high. The entries'
 * models draw these sheets about 1.1 times as wide, filtered. y is the top of the letters. Drawn as cpSprPut
 * (src/draw_13D3E0.c) does, which would turn the filter off. */
extern signed char TexCtrlWork[];
extern int TexWork[];
int flReloadTexture(int, void *);
int flSetRenderState(int, int);
int flps0F00(const void *);
void flmatInit(void *);
void flvecrRotTransPers(void *, void *);
int cpSetTrnslMode(int, int);
void GameTransSet(int *);
typedef struct { short sheet, u, v, w, gap; } Glyph;
static const Glyph reset_label[] = {
    { 2, 3, 194, 15, 0 }, { 3, 17, 146, 14, 2 }, { 3, 1, 146, 15, 2 }, { 3, 17, 146, 14, 2 }, { 3, 32, 146, 16, 2 },
    { 4, 132, 234, 14, 10 }, { 4, 147, 234, 49, 2 },
    { 4, 114, 26, 16, 10 }, { 4, 131, 26, 51, 2 }, { 0 } };
#ifndef __PSP__
static const Glyph video_label[] = {
    { 2, 2, 98, 17, 0 }, { 2, 21, 98, 5, 2 }, { 3, 1, 2, 16, 2 }, { 3, 17, 146, 14, 2 }, { 2, 2, 2, 18, 2 }, { 0 } };
#endif
static void label_draw(const Glyph *g, float y, unsigned rgb) {
    const float wide = 1.1f, edge = 0.5f;                 /* half a texel around each piece, for the filtered edge */
    float x = 318, w = 0, m[16], in[4] = { 0, 0, -11.9f, 0 }, out[4];   /* 11.9: in front of panel() */
    const Glyph *p;
    int tex;
    for (p = g; p->w; p++) w += p->gap + p->w * wide;
    x -= w / 2;
    flmatInit(m);
    flSetRenderState(0x19, (int)m);
    flvecrRotTransPers(out, in);
    flSetRenderState(0x61, 0);
    cpSetTrnslMode(4, 5);                                  /* alpha blend, the game's usual state */
    for (p = g; p->w; p++) {
        struct { float x0, y0, z0, w0, x1, y1, z1, w1; unsigned col; float u0, v0, u1, v1; } r;
        tex = TexWork[TexCtrlWork[0x890 + p->sheet]];
        x += p->gap;
        r.x0 = x - edge * wide;
        x += p->w * wide;
        r.x1 = x + edge * wide;
        r.y0 = y - edge; r.y1 = y + 20 + edge;
        r.z0 = r.z1 = out[2];
        r.w0 = r.w1 = 1;
        r.col = 0xFF000000u | rgb;
        r.u0 = (p->u - edge) / 256; r.u1 = (p->u + p->w + edge) / 256;
        r.v0 = (p->v - edge) / 256; r.v1 = (p->v + 20 + edge) / 256;
        if (TexCtrlWork[0x890 + p->sheet] < 0 || tex == -1) continue;
        flReloadTexture(1, &tex);
        flSetRenderState(4, tex);
        flps0F00(&r);
    }
}
static const Glyph *title_label;
static int title_draw(void) { label_draw(title_label, 140, 0xFFC000); return 0; }   /* int: the type GameTrans calls its functions by */
static void title(const Glyph *g) {
    title_label = g;
    GameTransSet((int *)title_draw);
}

static int reset_yes, reset_done;
static void reset_draw(void) {
    panel(96, 120, 544, 360);
    if (reset_done) {
        text_c("SAVE DATA HAS BEEN RESET.", 210, 0);
        return;
    }
    title(reset_label);
#ifdef __PSP__                                             /* no replays there (psp_1p.c) */
    text_c("ALL OPTIONS, RECORDS, UNLOCKS", 200, 0);
    text_c("AND EDITS WILL BE ERASED.", 225, 0);
#else
    text_c("ALL OPTIONS, RECORDS, UNLOCKS,", 200, 0);
    text_c("EDITS AND REPLAYS WILL BE ERASED.", 225, 0);
#endif
    text_c("RESET?", 280, 0);
    yes_no_disp_yu(!reset_yes, 320);                       /* the game's flag: 0 = YES chosen */
}

void memorycard_option_move(void) {
    if (CARD) { memorycard_option_move__matched(); return; }
    switch (SYS8(6)) {
    case 0:
        SYS8(6) = 1;
        cs_option_init_sub();
        load(0x29);
        load(7);
        reset_yes = 0;
        reset_done = 0;
        break;
    case 1:
        if (!LoadBusyCheck()) {
            SYS8(6) = 2;
            SYS16(0xE) = 0;
            option_set_common();
            SYS16(8) = 20;
            screen_fade_set(-1, 20, 0);
        }
        break;
    case 2:
        reset_draw();
        if (--SYS16(8) <= 0) { SYS8(6) = 3; SYS16(8) = 0; }
        break;
    case 3:
        reset_draw();
        if (shot_ok_ck_no_snd()) {
            if (reset_yes) {
                cs_snd_ok(0);
                port_save_reset();
                CS_SoundDefault();
                op_buff_set();
                reset_done = 1;
                SYS16(0xA) = 120;
                SYS8(6) = 4;
            } else {
                cs_snd_can(0);
                SYS8(6) = 7;
            }
        } else if (shot_ng_ck_no_snd()) {
            cs_snd_can(0);
            SYS8(6) = 7;
        } else if (SYS16(8) > 0) {
            SYS16(8)--;
        } else if (op_swdata() & 0xC) {
            SYS16(8) = 8;
            cs_snd_cur(0);
            reset_yes ^= 1;
        }
        break;
    case 4:
        reset_draw();
        if (--SYS16(0xA) <= 0 || shot_ok_ck_no_snd() || shot_ng_ck_no_snd()) SYS8(6) = 7;
        break;
    case 7:
        reset_draw();
        SYS8(6) = 8;
        SYS16(8) = 21;
        screen_fade_set(-1, 20, 1);
        break;
    case 8:
        reset_draw();
        if (--SYS16(8) <= 0) option_menu_return();
        break;
    }
}
#define ROW_PX 41.43f                                      /* one row on screen; the first entry's letters start at y 93 */
#ifndef __PSP__
#define ROW_3D (-122.0f)                                   /* and in model units (op_model_007) */
/* ---- VIDEO. The host keeps the settings (port/tools/wasm_host_hal.c) and applies a change before the next frame;
 * leaving the screen stores them in game.ini. ---- */
__attribute__((import_module("env"), import_name("port_hal_host_video"))) int port_hal_host_video(int op, int value);
enum { VIDEO_GET, VIDEO_SET, VIDEO_STORE };
/* value: scale (1-5, 6 = FIT) | widescreen (P145) << 7 | 2D filter << 8 | 3D filter << 16 (PORT_TF_*); GET adds FIT's scale here << 24 */
#define VIDEO(sc, f2, f3) ((sc) | (f2) << 8 | (f3) << 16)
#define VIDEO_NORMAL VIDEO(1, 0, 0)
#define VIDEO_CRISP VIDEO(6, 1, 2)
#define VIDEO_WIDE 0x80
enum { V_PRESET, V_SCALE, V_2D, V_3D, V_WIDE, V_EXIT, V_ROWS };
static int video, video_wide, video_fit, video_row;   /* video: without VIDEO_WIDE */

static void video_change(int row, int d) {
    int sc = video & 0xFF, f2 = video >> 8 & 0xFF, f3 = video >> 16 & 0xFF;
    if (row == V_WIDE) video_wide ^= VIDEO_WIDE;
    else if (row == V_PRESET) video = video == VIDEO_NORMAL ? VIDEO_CRISP : VIDEO_NORMAL;
    else {
        if (row == V_SCALE) sc = (sc - 1 + d + 6) % 6 + 1;
        if (row == V_2D) f2 = (f2 + d + 5) % 5;
        if (row == V_3D) f3 = (f3 + d + 5) % 5;
        video = VIDEO(sc, f2, f3);
    }
    port_hal_host_video(VIDEO_SET, video | video_wide);
}

static void video_draw(void) {
    static const char *const name[V_ROWS] = { "PICTURE", "RENDER SCALE", "SPRITES", "3D STAGES", "WIDESCREEN", "EXIT" };
    static const char *const filter[5] = { "NATIVE", "NEAREST", "BILINEAR", "SCALE2X", "SCALE4X" };
    char buf[V_ROWS][32];
    int i;
    panel(96, 120, 544, 360);
    title(video_label);
    strcpy(buf[V_PRESET], video == VIDEO_NORMAL ? "NORMAL" : video == VIDEO_CRISP ? "4K CRISP" : "CUSTOM");
    if ((video & 0xFF) == 6) snprintf(buf[V_SCALE], sizeof buf[0], "FIT (%dX)", video_fit);
    else snprintf(buf[V_SCALE], sizeof buf[0], "%dX", video & 0xFF);
    strcpy(buf[V_2D], filter[video >> 8 & 0xFF]);
    strcpy(buf[V_3D], filter[video >> 16 & 0xFF]);
    strcpy(buf[V_WIDE], video_wide ? "16:9" : "OFF");
    for (i = 0; i < V_ROWS; i++) {
        int y = 184 + i * 28, col = i == video_row ? 4 : 0;
        if (i == V_EXIT) { text_c(name[i], y, col); break; }
        gfDisp_yu(140, col, (float)y, (void *)name[i]);
        gfDisp_yu(360, col, (float)y, buf[i]);
    }
}

static void video_option_move(void) {
    unsigned short sw;
    if (SYS8(6) >= 2) video_draw();
    switch (SYS8(6)) {
    case 0:
        SYS8(6) = 1;
        cs_option_init_sub();
        load(0x29);
        load(7);
        video = port_hal_host_video(VIDEO_GET, 0);
        video_fit = video >> 24;
        video_wide = video & VIDEO_WIDE;
        video &= 0xFFFF3F;
        video_row = 0;
        break;
    case 1:
        if (!LoadBusyCheck()) {
            SYS8(6) = 2;
            SYS16(0xE) = 0;
            option_set_common();
            SYS16(8) = 20;
            screen_fade_set(-1, 20, 0);
        }
        break;
    case 2:
        if (--SYS16(8) <= 0) { SYS8(6) = 3; SYS16(8) = 0; }
        break;
    case 3:
        if (shot_ok_ck_no_snd() && video_row == V_EXIT) {
            cs_snd_ok(0);
            SYS8(6) = 7;
        } else if (shot_ng_ck_no_snd()) {
            cs_snd_can(0);
            SYS8(6) = 7;
        } else if (SYS16(8) > 0) {
            SYS16(8)--;
        } else if ((sw = op_swdata()) & 3) {
            SYS16(8) = 8;
            cs_snd_cur(0);
            video_row = (video_row + (sw & 1 ? -1 : 1) + V_ROWS) % V_ROWS;
        } else if (sw & 0xC && video_row != V_EXIT) {
            SYS16(8) = 8;
            cs_snd_cur2(0);
            video_change(video_row, sw & 4 ? -1 : 1);
        }
        break;
    case 7:
        port_hal_host_video(VIDEO_STORE, video | video_wide);
        SYS8(6) = 8;
        SYS16(8) = 21;
        screen_fade_set(-1, 20, 1);
        break;
    case 8:
        if (--SYS16(8) <= 0) option_menu_return();
        break;
    }
}

/* ---- the Options list with VIDEO. The game's cursor (Sys->unk_000[5]) keeps its values, 0-7; VIDEO is 8 and sits
 * between DISPLAY ADJUST (3) and RESET SAVE DATA (4). EXTRA (6) shows once unlocked (CS_Option_Work[0x4E]). Without it
 * the entries from RESET on move into its empty row; with it nine rows share the height of eight. ---- */
#define VIDEO_ENTRY 8
#define EXTRA_SHOWN (CS_Option_Work[0x4E] != 0)
static float list_row(int entry) {                         /* place on screen in the PS2 list's rows, 0-7 */
    static const signed char pos[9] = { 0, 1, 2, 3, 5, 6, 7, 8, 4 };
    int p = pos[entry];
    if (!EXTRA_SHOWN) return (float)(entry == 7 ? 7 : p);
    return (float)p * 7 / 8;
}
static int list_next(int entry, int d) {
    static const signed char order[9] = { 0, 1, 2, 3, VIDEO_ENTRY, 4, 5, 6, 7 };
    int i = 0;
    while (order[i] != entry) i++;
    do i = (i + d + 9) % 9; while (order[i] == 6 && !EXTRA_SHOWN);
    return order[i];
}
void cs_option_01__matched(void);
void cs_option_02__matched(void);
void cs_option_01(void) {
    int cur = SYS8(5), ready = !CARD && SYS8(4) == 3 && SYS16(8) == 0;
    cs_option_01__matched();
    /* a direction was taken (the game's own step knows eight entries): step through the nine */
    if (ready && SYS8(3) == 1 && SYS8(4) == 3 && SYS16(8) == 8 && !shot_ng_ck_no_snd())
        SYS8(5) = (signed char)list_next(cur, op_swdata() & 1 ? -1 : 1);
}
void cs_option_02(void) {
    if (!CARD && SYS8(5) == VIDEO_ENTRY) video_option_move();
    else cs_option_02__matched();
}

#else
static float list_row(int entry) { return (float)entry; }  /* no VIDEO entry: the PS2 list */
#endif

/* Each entry is a model (op_model_006, dispatched by name from op_mode_move_jp) at its PS2 row; the red bar is
 * op_model_007. RESET SAVE DATA is drawn in place of the MEMORY CARD model and VIDEO along with DISPLAY ADJUST's, so
 * both keep the entries' place in the draw order, in the colours the game gives its entries (op_argb_tbl: 7 selected,
 * 5 not; they change with the bar, 6 frames after the cursor). */
void op_model_006__matched(void *wk);
void op_model_007__matched(void *wk);
void draw_work_model_sub__matched(void *wk, int kind);
extern float op_argb_tbl[][4];
#define WK_MOVE(wk) (*(void **)((unsigned char *)(wk) + 0x010))
#define WK_Y(wk) (*(float *)((unsigned char *)(wk) + 0x034))   /* pos3d_y */
static void *list_move;                                    /* op_mode_move, the Options entries' move function */
void op_model_006(void *wk) {
    list_move = WK_MOVE(wk);
    op_model_006__matched(wk);
}
#ifndef __PSP__
static int bar_entry;                                      /* the entry the red bar is on */
void op_model_007(void *wk) {
    op_model_007__matched(wk);
    if (CARD) return;
    if (((signed char *)wk)[4] == 1) bar_entry = SYS8(5);   /* routine_0: at rest, as the game moves it */
    WK_Y(wk) = list_row(bar_entry) * ROW_3D;
}
/* The spinning diamond reads its place from op_model_008_pos[cursor] (eight entries): it gets the selected entry's as
 * entry 0. The PS2 places are one step apart from GAME OPTION to EXIT; VIDEO and RESET SAVE
 * DATA take the x of EXIT and DISPLAY ADJUST, about as wide. */
extern float op_model_008_pos[8][2];
void op_model_008__matched(void *wk);
void op_model_008(void *wk) {
    float (*t)[2] = op_model_008_pos, x0 = t[0][0], y0 = t[0][1];
    int cur = SYS8(5);
    if (CARD || cur < 0 || cur > VIDEO_ENTRY) { op_model_008__matched(wk); return; }
    t[0][0] = t[cur == VIDEO_ENTRY ? 7 : cur == 4 ? 3 : cur][0];
    t[0][1] = y0 + (t[7][1] - y0) * list_row(cur) / 7;
    SYS8(5) = 0;
    op_model_008__matched(wk);
    SYS8(5) = (signed char)cur;
    t[0][0] = x0;
    t[0][1] = y0;
}
#endif
static unsigned rgb_of(const float *c) {
    return (unsigned)(c[0] * 255) << 16 | (unsigned)(c[1] * 255) << 8 | (unsigned)(c[2] * 255);
}
#if defined(__wasm__)
void port_wide_work(void *wk, int kind, void (*draw)(void *, int));   /* host_wide.c */
#else   /* PSP: no 16:9 */
#define port_wide_work(wk, kind, draw) draw(wk, kind)
#endif
static void work_model(void *wk, int kind);
void draw_work_model_sub(void *wk, int kind) { port_wide_work(wk, kind, work_model); }
static void work_model(void *wk, int kind) {
    const unsigned char *w = (const unsigned char *)wk;
    int entry = w[0x22];
    float y;
    if (CARD || !list_move || WK_MOVE(wk) != list_move || w[0x23] != 6 || entry > 7) {   /* 0x23: op_model_006 */
        draw_work_model_sub__matched(wk, kind);
        return;
    }
    if (entry == 4) {
        label_draw(reset_label, 93 + list_row(4) * ROW_PX, rgb_of((const float *)(w + 0x64)));   /* color_r, g, b */
        return;
    }
#ifdef __PSP__
    (void)y;
    draw_work_model_sub__matched(wk, kind);
#else
    y = WK_Y(wk);
    WK_Y(wk) = y + (list_row(entry) - (float)entry) * ROW_3D;
    draw_work_model_sub__matched(wk, kind);
    WK_Y(wk) = y;
    if (entry == 3) label_draw(video_label, 93 + list_row(VIDEO_ENTRY) * ROW_PX, rgb_of(op_argb_tbl[bar_entry == VIDEO_ENTRY ? 7 : 5] + 1));
#endif
}
#ifndef __PSP__
/* ---- Mode select: EXIT GAME (desktop; the PSP has HOME). SELECT opens an "EXIT GAME?" YES/NO panel in the look of the
 * mode select's own prompts (dc00_mes_disp: nfDisp lines, yes_no_disp_yu); a line at the top right says so. YES
 * fades out and the host ends the run as closing the window does (port_hal_host_video op 4). Psw per player, 10 u16
 * apart: [0] held, [2] pressed, [8] repeat (cs_main_menu03); 0x10 OK, 0x20 cancel (joy_ok_ck, joy_cancel_ck), 0x4000
 * SELECT, 0x8000 START (CS_SoftResetCheck: SELECT held and START pressed). ---- */
void cs_main_menu03__matched(void);
void dc00_mes_disp(void);
void nfDisp(char *, float, float, float);
void nfSetColor(int);
void CpSnd_cm_sd_Req(int, int);
int joy_ok_ck(void);
int joy_cancel_ck(void);
extern unsigned short Psw[];
#define HOST_QUIT 4
static int exit_open, exit_yes, exit_wait, exit_fade;

static void nf_c(const char *s, float y) {
    char buf[64];
    snprintf(buf, sizeof buf, "%s", s);
    nfDisp(buf, (float)(320 - (int)(strlen(buf) / 2) * 10), y, 9.7f);
}

static void exit_draw(void) {
    panel(200, 170, 440, 290);
    nfSetColor(0);
    nf_c("EXIT GAME?", 196);
    yes_no_disp_yu(!exit_yes, 244);                        /* the game's flag: 0 = YES chosen */
}

void cs_main_menu03(void) {
    unsigned short pressed = Psw[2] | Psw[0xC];
    if (!exit_open) {
        cs_main_menu03__matched();
        if (SYS8(1) != 3) return;                          /* a mode was chosen or the menu was left */
        nfSetColor(0);
        nfDisp("SELECT: EXIT GAME", 462, 18, 11.91f);   /* right of the title bar */
        if (SYS16(0xE) == 0 && (pressed & 0x4000) && !((Psw[0] | Psw[0xA]) & 0x8000)) {
            CpSnd_cm_sd_Req(0x92, 8);
            exit_open = 1;
            exit_yes = 0;
            exit_wait = 8;
        }
        return;
    }
    dc00_mes_disp();
    exit_draw();
    if (exit_fade) {                                       /* YES: the fade, then the host quits */
        if (--exit_fade == 0) port_hal_host_video(HOST_QUIT, 0);
        return;
    }
    if (exit_wait > 0) {
        exit_wait--;
    } else if (joy_ok_ck() || (pressed & 0x8000)) {
        if (exit_yes) {
            CpSnd_cm_sd_Req(0x92, 8);
            screen_fade_set(-1, 20, 1);
            exit_fade = 21;
        } else {
            CpSnd_cm_sd_Req(0x93, 8);
            exit_open = 0;
        }
    } else if (joy_cancel_ck() || (pressed & 0x4000)) {
        CpSnd_cm_sd_Req(0x93, 8);
        exit_open = 0;
    } else if ((pressed | Psw[8] | Psw[0x12]) & 0xC) {
        CpSnd_cm_sd_Req(0x90, 8);
        exit_yes ^= 1;
        exit_wait = 8;
    }
    if (!exit_open) SYS16(0xE) = 8;                        /* the menu waits a moment before it takes input again */
}
#endif
#endif
