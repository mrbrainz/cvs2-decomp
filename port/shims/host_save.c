/* P191: native saves like a desktop app (wasm32 native port only; docs/native-port.md "Saves like a desktop app").
 *
 * The game keeps its own save images (make_savedata / anal_vms_image in src/vms.c, checksums included); this file
 * replaces where they go and the screens around them:
 *   - storage: the bup and Vms calls other TUs make are answered here from plain files in port_save_dir()
 *     (system.sav: options, rankings, unlocks, colour and groove edits; replay0-9.sav; network.sav), at once.
 *     There is one save location; the second PS2 slot always reads as absent.
 *   - boot: auto_load loads system.sav (or writes a fresh one) in a single frame, with no window or message.
 *   - autosave: AutoSave writes at once with no window; it is always on. Unlock notices still show.
 *   - edits: leaving the colour or groove editor with changes saves them, with no prompt; the EDIT description in
 *     mode select no longer mentions a Memory Card.
 * Each function here wins over the matched one (port/tools/wasm_link.py "shim wins"), which stays linked as
 * <name>__matched. The PS2 flow comes back with PORT_SAVE_FLOW=card, and by default when PORT_BOOT_PAD replays a
 * pad script: those scripts were recorded against the recomp's card screens and must keep their timing. */
#if defined(__wasm__)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>
#include "port_os.h"

const char *port_save_dir(void);   /* host_file.c */

/* game globals (src/vms.c, src/mc.c, include/plw.h) */
extern unsigned char *Sys;                 /* SYS *: unk_000 at 0x000, unk_03B at 0x03B */
extern signed char CS_Option_Work[0x80];   /* [6] auto save */
extern unsigned char *RAM_FREE_WORK_START; /* save image buffer */
extern int mc_data_size[];                 /* bytes per kind */
extern unsigned char ReplayInfo[];         /* 10 x 0x14 */
extern int vms_routine;
extern int edit_pl_type, edit_grv_type;
void make_savedata(int kind);
int anal_vms_image(int kind, int arg);
void CS_ConfigSet(void);
int auto_save00(void);

void auto_load__matched(void);
int AutoSave__matched(void);
int Vms_check_unit__matched(void);
int Vms_drive_check_unit__matched(int);
int Vms_drive_check_unit2__matched(int);
int Vms_exist_check__matched(int, int);
int Vms_format__matched(int);
typedef struct { unsigned short year; unsigned char month, day, hour, minute, second, week; } VMS_DATE;
int bupGetTimestamp2__matched(int, int, VMS_DATE *);
int bupCheckDatafile__matched(void);
int bupCheckDatafile2__matched(int);
int bupCheckNetfile__matched(void);
int bupCheckNetfile2__matched(int);
int bupCheckFreeData__matched(void);
int bupCheckFreeData2__matched(int);
int bupCheckFreeNetfile2__matched(void *);
void bupCheckFreeReplay2__matched(void *);
int bupSaveData__matched(int);
int bupSaveNetfile__matched(int);
int bupSaveReplay__matched(int, int);
int bupSaveEditColor__matched(int, int);
int bupSaveEditGroove__matched(int, int);
int bupLoadData__matched(int);
void bupLoadNetfile__matched(int);
int bupLoadReplay__matched(int, int);
int bupLoadReplayInfo__matched(int, int);
void bupLoadEditColor__matched(int, int);
int bupLoadEditColorBuff__matched(int, int);
void bupLoadEditGroove__matched(int, int);
int bupLoadEditGrooveBuff__matched(int, int);

#define SYS8(off) (*(signed char *)(Sys + (off)))
#define SYS16(off) (*(short *)(Sys + (off)))
#define ST_MODE 0x001          /* Sys->unk_000[1]: game mode */
#define ST_AUTOLOAD 0x002      /* Sys->unk_000[2]: auto_load state */
#define ST_AUTOSAVE 0x006      /* Sys->unk_000[6]: AutoSave state */
#define ST_BUSY (0x03B + 7)    /* save window up */
#define ST_PORT (0x03B + 0xF)  /* save slot in use, 3 = none */
#define ST_PULLED (0x03B + 0x10)
#define ST_LOADED (0x03B + 0x11)

/* Error codes the game's screens expect (src/vms.c). */
#define SV_OK 0
#define SV_NOFILE (-0xFB)
#define SV_NOCARD (-0xFF)
#define SV_FAIL ((int)0xFFFF0000)

int port_save_card_flow(void) {
    static int v = -1;
    if (v < 0) {
        const char *e = getenv("PORT_SAVE_FLOW"), *pad = getenv("PORT_BOOT_PAD");
        v = e && *e ? !strcmp(e, "card") : pad && *pad;
    }
    return v;
}
#define CARD port_save_card_flow()

/* PORT_SAVE_LOG=1: one line per load, save and reset, with the options block (CS_Option_Work, 0x80 bytes) as hex,
 * for the round-trip test (port/tools/save_roundtrip.sh). */
static void save_log(const char *what, int kind, int r) {
    static int on = -1;
    int i;
    if (on < 0) { const char *e = getenv("PORT_SAVE_LOG"); on = e && *e && *e != '0'; }
    if (!on) return;
    fprintf(stderr, "[save] %s kind %d -> %d options ", what, kind, r);
    for (i = 0; i < 0x80; i++) fprintf(stderr, "%02x", (unsigned char)CS_Option_Work[i]);
    fprintf(stderr, "\n");
}

/* Kinds (mc_data_name, src/vms.c): 0 system, 1 network, 2-11 replays, 12-21 replay headers, 22-25 edits (in the
 * system file), 26-27 unused by the game's callers. */
static void kind_path(int kind, char *out, size_t n) {
    const char *d = port_save_dir();
    if (kind == 1) snprintf(out, n, "%s/network.sav", d);
    else if (kind >= 2 && kind < 12) snprintf(out, n, "%s/replay%d.sav", d, kind - 2);
    else if (kind >= 12 && kind < 22) snprintf(out, n, "%s/replay%d.sav", d, kind - 12);
    else if (kind >= 26) snprintf(out, n, "%s/data%d.sav", d, kind);
    else snprintf(out, n, "%s/system.sav", d);
}

static int kind_exists(int kind) {
    char p[1024];
    struct stat st;
    kind_path(kind, p, sizeof p);
    return stat(p, &st) == 0 && st.st_size > 0;
}

static void mkdirs(const char *path) {
    char tmp[1024], *p;
    snprintf(tmp, sizeof tmp, "%s", path);
    for (p = tmp + 1; *p; p++) if (*p == '/') { *p = 0; port_mkdir(tmp); *p = '/'; }
    port_mkdir(tmp);
}

/* make_savedata builds the image in RAM_FREE_WORK_START; it goes to <file>.tmp, then over the file. */
static int save_kind(int kind) {
    char p[1024], t[1040];
    FILE *f;
    int size = mc_data_size[kind], ok;
    make_savedata(kind);
    mkdirs(port_save_dir());
    kind_path(kind, p, sizeof p);
    snprintf(t, sizeof t, "%s.tmp", p);
    if (!(f = fopen(t, "wb"))) return SV_FAIL;
    ok = fwrite(RAM_FREE_WORK_START, 1, (size_t)size, f) == (size_t)size;
    ok = fclose(f) == 0 && ok;
    if (!ok || rename(t, p) != 0) { remove(t); save_log("save", kind, SV_FAIL); return SV_FAIL; }
    save_log("save", kind, SV_OK);
    return SV_OK;
}

static int load_kind(int kind, int arg) {
    char p[1024];
    FILE *f;
    int size = mc_data_size[kind];
    size_t got;
    if (kind >= 12 && kind < 22) memset(ReplayInfo + (kind - 12) * 0x14, 0, 0x14);
    kind_path(kind, p, sizeof p);
    if (!(f = fopen(p, "rb"))) return SV_NOFILE;
    memset(RAM_FREE_WORK_START, 0, (size_t)size);
    got = fread(RAM_FREE_WORK_START, 1, (size_t)size, f);
    fclose(f);
    if (got != (size_t)size) return SV_FAIL;
    got = anal_vms_image(kind, arg) < 0 ? (size_t)SV_FAIL : SV_OK;
    save_log("load", kind, (int)got);
    return (int)got;
}

/* RESET SAVE DATA (Options): every save file goes, and everything the system file holds (options, rankings,
 * unlocks, edits, names) returns to the boot defaults, by loading the image make_savedata built before the first
 * load (auto_load). A fresh system file is then written. */
static unsigned char default_image[0x13A0];
static int have_default;
void port_save_reset(void) {
    char p[1024];
    int k;
    for (k = 0; k < 28; k++) { kind_path(k, p, sizeof p); remove(p); }
    memset(ReplayInfo, 0, 10 * 0x14);
    if (have_default) {
        memcpy(RAM_FREE_WORK_START, default_image, sizeof default_image);
        if (anal_vms_image(0, 0) >= 0) CS_ConfigSet();
    }
    CS_Option_Work[6] = 1;
    save_log("reset", 0, SV_OK);
    save_kind(0);
}

/* ---- storage ---- */
int Vms_check_unit(void) { return CARD ? Vms_check_unit__matched() : 1; }
int Vms_drive_check_unit(int port) { return CARD ? Vms_drive_check_unit__matched(port) : port == 0; }
int Vms_drive_check_unit2(int port) { return CARD ? Vms_drive_check_unit2__matched(port) : port == 0; }
int Vms_exist_check(int kind, int port) {
    if (CARD) return Vms_exist_check__matched(kind, port);
    return port ? SV_NOCARD : kind_exists(kind) ? SV_OK : SV_NOFILE;
}
int Vms_format(int port) { return CARD ? Vms_format__matched(port) : port ? SV_NOCARD : SV_OK; }

int bupGetTimestamp2(int kind, int port, VMS_DATE *date) {
    char p[1024];
    struct stat st;
    struct tm *tm;
    time_t t;
    if (CARD) return bupGetTimestamp2__matched(kind, port, date);
    kind_path(kind, p, sizeof p);
    if (port || stat(p, &st) != 0) return 1;
    t = st.st_mtime;
    if (!(tm = localtime(&t))) return 1;
    date->year = (unsigned short)(tm->tm_year + 1900);
    date->month = (unsigned char)(tm->tm_mon + 1);
    date->day = (unsigned char)tm->tm_mday;
    date->hour = (unsigned char)tm->tm_hour;
    date->minute = (unsigned char)tm->tm_min;
    date->second = (unsigned char)tm->tm_sec;
    date->week = (unsigned char)tm->tm_wday;
    return 0;
}

/* Presence masks: bit 0 = the one save location. Free space: 0x11 = present with room (Vms_check_block). */
int bupCheckDatafile(void) { return CARD ? bupCheckDatafile__matched() : kind_exists(0); }
int bupCheckDatafile2(int port) { return CARD ? bupCheckDatafile2__matched(port) : port ? SV_NOCARD : kind_exists(0); }
int bupCheckNetfile(void) { return CARD ? bupCheckNetfile__matched() : kind_exists(1); }
int bupCheckNetfile2(int port) { return CARD ? bupCheckNetfile2__matched(port) : port ? SV_NOCARD : kind_exists(1); }
int bupCheckFreeData(void) { return CARD ? bupCheckFreeData__matched() : 0x11; }
int bupCheckFreeData2(int port) { return CARD ? bupCheckFreeData2__matched(port) : port ? SV_NOCARD : SV_OK; }
int bupCheckFreeNetfile2(void *port) {
    return CARD ? bupCheckFreeNetfile2__matched(port) : port ? SV_NOCARD : SV_OK;
}
void bupCheckFreeReplay2(void *port) { if (CARD) bupCheckFreeReplay2__matched(port); }

int bupSaveData(int port) { return CARD ? bupSaveData__matched(port) : port ? SV_NOCARD : save_kind(0); }
int bupSaveNetfile(int port) { return CARD ? bupSaveNetfile__matched(port) : port ? SV_NOCARD : save_kind(1); }
int bupSaveReplay(int port, int slot) {
    return CARD ? bupSaveReplay__matched(port, slot) : port ? SV_NOCARD : save_kind(slot + 2);
}
int bupSaveEditColor(int port, int type) {
    if (CARD) return bupSaveEditColor__matched(port, type);
    edit_pl_type = type;
    return port ? SV_NOCARD : save_kind(0x16);
}
int bupSaveEditGroove(int port, int type) {
    if (CARD) return bupSaveEditGroove__matched(port, type);
    edit_grv_type = type;
    return port ? SV_NOCARD : save_kind(0x18);
}

int bupLoadData(int port) { return CARD ? bupLoadData__matched(port) : port ? SV_NOCARD : load_kind(0, 0); }
void bupLoadNetfile(int port) { if (CARD) bupLoadNetfile__matched(port); else if (!port) load_kind(1, 0); }
int bupLoadReplay(int port, int slot) {
    return CARD ? bupLoadReplay__matched(port, slot) : port ? SV_NOCARD : load_kind(slot + 2, 0);
}
int bupLoadReplayInfo(int port, int slot) {
    return CARD ? bupLoadReplayInfo__matched(port, slot) : port ? SV_NOCARD : load_kind(slot + 12, 0);
}
void bupLoadEditColor(int port, int type) {
    if (CARD) { bupLoadEditColor__matched(port, type); return; }
    edit_pl_type = type;
    if (!port) load_kind(0x16, 0);
}
int bupLoadEditColorBuff(int port, int type) {
    if (CARD) return bupLoadEditColorBuff__matched(port, type);
    edit_pl_type = type;
    return port ? SV_NOCARD : load_kind(0x17, 0);
}
void bupLoadEditGroove(int port, int type) {
    if (CARD) { bupLoadEditGroove__matched(port, type); return; }
    edit_grv_type = type;
    if (!port) load_kind(0x18, 0);
}
int bupLoadEditGrooveBuff(int port, int type) {
    if (CARD) return bupLoadEditGrooveBuff__matched(port, type);
    edit_grv_type = type;
    return port ? SV_NOCARD : load_kind(0x19, 0);
}

/* Mode select: EDIT's description (menu_mes_tbl[14], src/cs_151DB0.c dc00_mes_disp) warned that a System File must
 * exist on a Memory Card; the desktop game always has one. */
extern char **menu_mes_tbl[];
static char *edit_mes[3] = { "Your edits are saved automatically.", "To use an edited character,", "select it with the START button." };   /* esel_sel_col: 0x8000 */

/* ---- boot: auto_load (src/auto.c) in one frame. Loaded: as auto_load04/05 (CS_ConfigSet). No file: a fresh one
 * is written, as answering yes in auto_load07/0a. Then auto_load10, with the auto save left on. ---- */
void auto_load(void) {
    if (CARD) { auto_load__matched(); return; }
    SYS8(ST_LOADED) = 0;
    SYS8(ST_PULLED) = 0;
    SYS8(ST_PORT) = 0;
    vms_routine = 0;
    CS_Option_Work[6] = 1;                                     /* auto save is always on */
    make_savedata(0);                                          /* the boot defaults, for RESET SAVE DATA */
    memcpy(default_image, RAM_FREE_WORK_START, sizeof default_image);
    have_default = 1;
    menu_mes_tbl[14] = edit_mes;
    if (load_kind(0, 0) == SV_OK) {
        SYS8(ST_LOADED) = 1;
        CS_ConfigSet();
    } else if (save_kind(0) == SV_OK) {
        SYS8(ST_LOADED) = 1;
    }
    CS_Option_Work[6] = 1;
    SYS8(ST_MODE) = 0xB;
    SYS8(ST_AUTOLOAD) = 0;
    SYS8(ST_BUSY) = 0;
}

/* ---- autosave: AutoSave (src/mc.c) returns 1 while busy, 0 when done. auto_save00 queues unlock notices
 * (state 0xC, shown by the game's window, unchanged) or asks for a save (state 1); a save is written here at
 * once, as auto_save06 then auto_save0b would, with no window. ---- */
int AutoSave(void) {
    if (CARD) return AutoSave__matched();
    CS_Option_Work[6] = 1;
    if (SYS8(ST_AUTOSAVE) == 0 && !auto_save00()) return 0;
    if (SYS8(ST_AUTOSAVE) != 1) return AutoSave__matched();   /* unlock notices */
    SYS8(ST_PORT) = 0;
    save_kind(0);
    SYS8(ST_AUTOSAVE) = 0;
    SYS16(8) = 0;
    SYS8(ST_LOADED) = 1;
    SYS8(ST_BUSY) = 0;
    return 0;
}
/* ---- card screens: memory_card_move (src/mc.c) for system data (0x00, from Options and menus) and colour/groove
 * edits (0x20, 0x60): low nibble set = save, clear = load. Here the save or load happens at once. The PS2 screen
 * first cleared the caller's scene (memory_card00_sub), which the caller rebuilds after; that clearing stays.
 * Replays (0x10-0x1F): the card picker goes; the ten slot headers are read (data_load_sub2 / data_save_sub2) and
 * the replay mode's own slot screen follows. Loading with no replay saved fails as on the PS2 (mc_w[3] -1).
 * Network (0x40, 0x70) is refused elsewhere and keeps the PS2 path. ---- */
extern signed char mc_w[8];
extern signed char mc_id;
int memory_card_move__matched(int);
void Palette_Init(void);
void Texture_Init(void);
int Work_init_all(void);
int LoadReqKill(void);
void camera_init(int);
int bg_set(int);
int fog_init(int);
void light_set(int);
void load(int);
void nfInit(int);

int memory_card_move(int type) {
    int kind = type & 0xF0, save = type & 0xF, r = SV_OK;
    int i, any = 0;
    if (CARD || kind == 0x40 || kind == 0x50 || kind >= 0x70) return memory_card_move__matched(type);
    Palette_Init();
    Texture_Init();
    Work_init_all();
    LoadReqKill();
    camera_init(3);
    bg_set(0);
    fog_init(0);
    light_set(0);
    nfInit(0);
    SYS16(0xE) = 0;
    mc_w[1] = 0;
    mc_w[2] = (signed char)type;
    mc_w[3] = -1;
    if (kind == 0x10) {
        for (i = 0; i < 10; i++) any |= load_kind(12 + i, 0) == SV_OK;
        if (any || type != 0x10) mc_w[3] = 1;
        return 1;
    }
    if (save) r = save_kind(0);                        /* the edits are already in the game's work areas */
    else if (kind == 0x00) { if ((r = load_kind(0, 0)) == SV_OK) CS_ConfigSet(); }
    else if (kind == 0x60) bupLoadEditGroove(0, mc_id);
    else bupLoadEditColor(0, mc_id);
    CS_Option_Work[6] = 1;
    if (r == SV_OK) mc_w[3] = 1;
    return 1;
}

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

/* RESET SAVE DATA in the lettering of the other Options entries, put together from words of their sheets (textures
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
static float label_y;
static unsigned label_rgb;
static int menu_label_draw(void) {                         /* int: the type GameTrans calls its functions by */
    static const short part[][5] = {
        { 2, 3, 194, 15, 0 }, { 3, 17, 146, 14, 2 }, { 3, 1, 146, 15, 2 }, { 3, 17, 146, 14, 2 }, { 3, 32, 146, 16, 2 },
        { 4, 132, 234, 14, 10 }, { 4, 147, 234, 49, 2 },
        { 4, 114, 26, 16, 10 }, { 4, 131, 26, 51, 2 } };
    enum { N = sizeof part / sizeof part[0] };
    const float wide = 1.1f, edge = 0.5f;                 /* half a texel around each piece, for the filtered edge */
    float x = 318, w = 0, m[16], in[4] = { 0, 0, -11.9f, 0 }, out[4];   /* 11.9: in front of panel() */
    int i, tex;
    for (i = 0; i < N; i++) w += part[i][4] + part[i][3] * wide;
    x -= w / 2;
    flmatInit(m);
    flSetRenderState(0x19, (int)m);
    flvecrRotTransPers(out, in);
    flSetRenderState(0x61, 0);
    cpSetTrnslMode(4, 5);                                  /* alpha blend, the game's usual state */
    for (i = 0; i < N; i++) {
        struct { float x0, y0, z0, w0, x1, y1, z1, w1; unsigned col; float u0, v0, u1, v1; } r;
        tex = TexWork[TexCtrlWork[0x890 + part[i][0]]];
        x += part[i][4];
        r.x0 = x - edge * wide;
        x += part[i][3] * wide;
        r.x1 = x + edge * wide;
        r.y0 = label_y - edge; r.y1 = label_y + 20 + edge;
        r.z0 = r.z1 = out[2];
        r.w0 = r.w1 = 1;
        r.col = 0xFF000000u | label_rgb;
        r.u0 = (part[i][1] - edge) / 256; r.u1 = (part[i][1] + part[i][3] + edge) / 256;
        r.v0 = (part[i][2] - edge) / 256; r.v1 = (part[i][2] + 20 + edge) / 256;
        if (TexCtrlWork[0x890 + part[i][0]] < 0 || tex == -1) continue;
        flReloadTexture(1, &tex);
        flSetRenderState(4, tex);
        flps0F00(&r);
    }
    return 0;
}
static void menu_label(float y, unsigned rgb) {
    label_y = y;
    label_rgb = rgb;
    GameTransSet((int *)menu_label_draw);
}

static int reset_yes, reset_done;
static void reset_draw(void) {
    panel(96, 120, 544, 360);
    if (reset_done) {
        text_c("SAVE DATA HAS BEEN RESET.", 210, 0);
        return;
    }
    menu_label(140, 0xFFC000);
    text_c("ALL OPTIONS, RECORDS, UNLOCKS,", 200, 0);
    text_c("EDITS AND REPLAYS WILL BE ERASED.", 225, 0);
    text_c("RESET?", 280, 0);
    yes_no_disp_yu(!reset_yes, 320);                       /* the game's flag: 0 = YES chosen */
}

void memorycard_option_move(void) {
    unsigned short sw;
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
        } else if ((sw = op_swdata()) & 0xC) {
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
/* The Options list draws each entry as a model (op_model_006, dispatched by name from op_mode_move_jp). Entry 4 keeps
 * its place in the draw order, behind it the list's panel and the red bar, but RESET SAVE DATA is drawn there instead
 * of the MEMORY CARD model, in the colour the game gave the entry. */
void op_model_006__matched(void *wk);
#define WK_MOVE(wk) (*(void **)((unsigned char *)(wk) + 0x010))
static void *list_move;                                    /* op_mode_move, the Options entries' move function */
void op_model_006(void *wk) {
    list_move = WK_MOVE(wk);
    op_model_006__matched(wk);
}
void draw_work_model_sub__matched(void *wk, int kind);
void draw_work_model_sub(void *wk, int kind) {
    const unsigned char *w = (const unsigned char *)wk;
    const float *c = (const float *)(w + 0x64);            /* color_r, color_g, color_b */
    if (CARD || !list_move || WK_MOVE(wk) != list_move || w[0x23] != 6 || w[0x22] != 4) {   /* 0x23: op_model_006 */
        draw_work_model_sub__matched(wk, kind);
        return;
    }
    label_y = 259;
    label_rgb = (unsigned)(c[0] * 255) << 16 | (unsigned)(c[1] * 255) << 8 | (unsigned)(c[2] * 255);
    menu_label_draw();
}

/* ---- edits save on leaving (desktop): no "exit without saving?" prompt. ---- */

/* Colour edit (src/ce.c, cedit_main_jmp__84 by Sys->unk_000[5]: 4 save, 6 change character, 7 exit). With unsaved
 * changes (color_edit_work.bytes[9]) exit and change-character run the game's own save step (ce_save, whose card
 * screen is answered at once by memory_card_move here) and then go on from the menu as if nothing were unsaved. */
extern union { signed char bytes[0x20]; } color_edit_work;
void ce_menu__matched(void);
void ce_ccng__matched(void);
void ce_exit__matched(void);
static signed char ce_after;                               /* 6 or 7: leave this way once the save is done */
static int ce_leave(int item) {
    if (CARD || !color_edit_work.bytes[9]) return 0;
    ce_after = (signed char)item;
    SYS8(5) = 4;
    SYS8(6) = 0;
    return 1;
}
void ce_ccng(void) { if (!ce_leave(6)) ce_ccng__matched(); }
void ce_exit(void) { if (!ce_leave(7)) ce_exit__matched(); }
void ce_menu(void) {
    if (ce_after) {
        signed char a = ce_after;
        ce_after = 0;
        if (!color_edit_work.bytes[9]) { SYS8(5) = a; return; }   /* a failed save keeps the game's prompt */
    }
    ce_menu__matched();
}

/* Groove edit (src/ge.c): groove_edit03 asks before leaving with changes (state 1); here both edit grooves are
 * stored as the game's save does (restore_gr_sub into CS_Groove_Work, gr_diff_w updated), the system file is written,
 * and the editor leaves as on YES (state 2). */
typedef struct { short money; signed char unk2, gauge, sys0[6], sys1[10]; } GrooveWork;
extern GrooveWork CS_Groove_Work[2], gr_diff_w[2];
extern signed char ge_gauge[2], ge_sys0_buff[][7], ge_sys1_buff[][10], ge_buyable;
extern short ge_money[2];
void groove_edit03__matched(void);
void groove_edit03(void) {
    int i, k;
    if (CARD || SYS8(4) != 1) { groove_edit03__matched(); return; }
    ge_buyable = 1;
    for (i = 0; i < 2; i++) {
        GrooveWork *g = &CS_Groove_Work[i];
        g->gauge = ge_gauge[i];
        g->money = ge_money[i];
        for (k = 0; k < 6; k++) g->sys0[k] = ge_sys0_buff[i][k] ^ 1;
        for (k = 0; k < 10; k++) g->sys1[k] = ge_sys1_buff[i][k] ^ 1;
        g->unk2 = CS_Option_Work[0x4F] != 0;
        gr_diff_w[i] = *g;
    }
    save_kind(0);
    SYS8(4) = 2;
}
#endif
