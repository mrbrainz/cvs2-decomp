/* P191: native saves like a desktop app (wasm32 native port and PSP; docs/native-port.md "Saves like a desktop app").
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
 * The Options screens (RESET SAVE DATA, VIDEO) are in host_options.c.
 * Each function here wins over the matched one (port/tools/wasm_link.py "shim wins"), which stays linked as
 * <name>__matched. The PS2 flow comes back with PORT_SAVE_FLOW=card, and by default when PORT_BOOT_PAD replays a
 * pad script: those scripts were recorded against the recomp's card screens and must keep their timing.
 *
 * PSP (P226, port/psp/README.md "Saves"): the same screens over the system's savedata (port/psp/host/psp_saveui.c).
 * System data loads once at boot and is written in the background. With none there, auto_load asks before creating it;
 * after NO the saves stay in memory until the game closes. No replays: the PSP has no VS MODE to record them from. */
#if defined(__wasm__) || defined(__PSP__)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>
#include "port_os.h"
#ifdef __PSP__
#include "psp_save.h"
#include "psp_saveui.h"
#endif

const char *port_save_dir(void);   /* host_file.c */

/* game globals (src/vms.c, src/mc.c, include/plw.h) */
extern unsigned char *Sys;                 /* SYS *: unk_000 at 0x000, unk_03B at 0x03B */
extern signed char CS_Option_Work[0x80];   /* [6] auto save, [7] vibration bits */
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

#ifndef __PSP__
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

static void erase_saves(void) {
    char p[1024];
    int k;
    for (k = 0; k < 28; k++) { kind_path(k, p, sizeof p); remove(p); }
}
#define boot_load() load_kind(0, 0)
#else
/* ---- PSP savedata. Kinds 0 and 22-25 are the system image; the replay and network modes are closed. ---- */
#define SYS_BYTES 0x13A0
static int no_save;                                        /* the player chose NO at boot: nothing goes to the stick */

static int system_kind(int kind) { return kind == 0 || (kind >= 22 && kind < 26); }
static int kind_exists(int kind) { return system_kind(kind) && psp_saveui_sys() != 0; }

static int save_system(int always) {
    make_savedata(0);
    if (no_save) psp_saveui_set_sys(RAM_FREE_WORK_START);
    else psp_saveui_queue_sys(RAM_FREE_WORK_START, always);   /* written in the next frames, tried again if that fails */
    save_log("save", 0, SV_OK);
    return SV_OK;
}
static int save_kind(int kind) { return system_kind(kind) ? save_system(0) : SV_FAIL; }

static int load_kind(int kind, int arg) {
    int r;
    if (!kind_exists(kind)) return SV_NOFILE;
    memcpy(RAM_FREE_WORK_START, psp_saveui_sys(), SYS_BYTES);
    r = anal_vms_image(kind, arg) < 0 ? SV_FAIL : SV_OK;
    save_log("load", kind, r);
    return r;
}
static void erase_saves(void) { if (!no_save) psp_saveui_queue_delete_replays(); }   /* slots of earlier builds; the new system image replaces the old one */

/* System data at boot: a spare copy a stopped save left, else the savedata. SV_NOFILE = there is none. */
static int boot_load(void) {
    int from, r, none = 0;
    if (no_save) return load_kind(0, 0);                   /* back at boot in the same session */
    for (from = 0; from < PSP_SAVEUI_FROM_COUNT; from++) {
        r = psp_saveui_load_sys(from, RAM_FREE_WORK_START);
        if (from == PSP_SAVEUI_FROM_UTILITY) none = r == 1;
        if (r != 0) continue;
        psp_saveui_set_sys(RAM_FREE_WORK_START);
        if (anal_vms_image(0, 0) < 0) continue;
        save_log("load", 0, SV_OK);
        printf("[save] system data loaded (source %d)\n", from);
        if (from != PSP_SAVEUI_FROM_UTILITY) save_system(1);
        return SV_OK;
    }
    if (none) return SV_NOFILE;
    printf("[save] unreadable system data kept as .BAD: %d\n", psp_save_keep_unreadable());
    return SV_FAIL;
}

#endif

/* RESET SAVE DATA (Options): every save file goes, and everything the system file holds (options, rankings,
 * unlocks, edits, names) returns to the boot defaults, by loading the image make_savedata built before the first
 * load (auto_load). A fresh system file is then written. */
static unsigned char default_image[0x13A0];
static int have_default;
void port_save_reset(void) {
    erase_saves();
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

#ifdef __PSP__
int bupGetTimestamp2(int kind, int port, VMS_DATE *date) { return CARD ? bupGetTimestamp2__matched(kind, port, date) : 1; }
#else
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
#endif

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
#ifdef __PSP__
static char *edit_mes_no_save[3] = { "There is no save data: your edits", "last until you close the game.", "" };
#endif
static char *edit_mes[3] = { "Your edits are saved automatically.", "To use an edited character,", "select it with the START button." };   /* esel_sel_col: 0x8000 */

#ifdef __PSP__
/* First boot without savedata: the game's own boot window (auto_load_disp and yes_no_check, src/auto.c) with our text.
 * Called every frame: 0 = up, 1 = YES, 2 = NO. */
extern short Psw[];
void cpBeta(void *rect);
void nfInit(int);
void nfSetColor(int);
void nfDisp(char *, float, float, float);
void yes_no_disp_yu(int flag, int y);
int joy_ok_ck(void);
int joy_cancel_ck(void);
static void create_window(float edge, float z, int col) {
    union { float f[12]; int i[12]; } u;
    memset(&u, 0, sizeof u);
    u.f[0] = u.f[1] = 64 - edge; u.f[6] = 576 + edge; u.f[7] = 416 + edge; u.f[2] = u.f[8] = z;
    u.i[5] = u.i[11] = col;
    cpBeta(u.f);
}
static int create_ask(int first) {
    static char *mes[] = { "Create save data?", "", "Options, records and unlocks", "will be saved automatically." };
    static int no;
    int i;
    if (first) { nfInit(0); no = 0; }
    else if (joy_ok_ck()) return 1 + no;
    else if (joy_cancel_ck()) return 2;
    else if ((Psw[2] | Psw[12]) & 0xC) no ^= 1;
    nfSetColor(0);
    for (i = 0; i < 4; i++) nfDisp(mes[i], (float)(320 - (int)strlen(mes[i]) * 5), (float)(165 + i * 25), 11.91f);
    yes_no_disp_yu(no, 290);                               /* flag 0 = YES chosen */
    create_window(0, 11.92f, (int)0xFF000000);
    create_window(2, 11.93f, -1);
    return 0;
}
#endif

/* ---- boot: auto_load (src/auto.c) in one frame. Loaded: as auto_load04/05 (CS_ConfigSet). No file: a fresh one
 * is written, as answering yes in auto_load07/0a. Then auto_load10, with the auto save left on. ---- */
void auto_load(void) {
    int r;
#ifdef __PSP__
    static int asking;
#endif
    if (CARD) { auto_load__matched(); return; }
#ifdef __PSP__
    if (asking) {
        if (!(r = create_ask(0))) return;
        asking = 0;
        no_save = r == 2;
        printf("[save] create save data: %s\n", no_save ? "no" : "yes");
        if (no_save) menu_mes_tbl[14] = edit_mes_no_save;
        save_kind(0);
        goto done;
    }
#endif
    SYS8(ST_LOADED) = 0;
    SYS8(ST_PULLED) = 0;
    SYS8(ST_PORT) = 0;
    vms_routine = 0;
    CS_Option_Work[6] = 1;                                     /* auto save is always on */
#ifndef __PSP__
    CS_Option_Work[7] |= 3;   /* P230: VIBRATE ON for both players by default (bit 0 P1, bit 1 P2: src/bt.c); a save keeps its own */
#endif
    make_savedata(0);                                          /* the boot defaults, for RESET SAVE DATA */
    memcpy(default_image, RAM_FREE_WORK_START, sizeof default_image);
    have_default = 1;
    menu_mes_tbl[14] = edit_mes;
    r = boot_load();
#ifdef __PSP__
    if (no_save) menu_mes_tbl[14] = edit_mes_no_save;
    if (r == SV_NOFILE) {
        SYS8(ST_BUSY) = 1;                                 /* as auto_load00, while the window is up */
        asking = 1;
        create_ask(1);
        return;
    }
#endif
    if (r == SV_OK) {
        SYS8(ST_LOADED) = 1;
        CS_ConfigSet();
    } else if (save_kind(0) == SV_OK) {
        SYS8(ST_LOADED) = 1;
    }
#ifdef __PSP__
done:
    SYS8(ST_LOADED) = 1;
#endif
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
int load_set(int);
signed char LoadBusyCheck(void);
void nfInit(int);

int memory_card_move(int type) {
    int kind = type & 0xF0, save = type & 0xF, r = SV_OK;
#ifndef __PSP__
    int i, any = 0;
#endif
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
#ifdef __PSP__
    if (kind == 0x10) return 1;                            /* no replays: fails as with none saved */
#else
    if (kind == 0x10) {
        for (i = 0; i < 10; i++) any |= load_kind(12 + i, 0) == SV_OK;
        if (any || type != 0x10) mc_w[3] = 1;
        return 1;
    }
#endif
    if (save) r = save_kind(0);                        /* the edits are already in the game's work areas */
    else if (kind == 0x00) { if ((r = load_kind(0, 0)) == SV_OK) CS_ConfigSet(); }
    else if (kind == 0x60) bupLoadEditGroove(0, mc_id);
    else bupLoadEditColor(0, mc_id);
    CS_Option_Work[6] = 1;
    if (r == SV_OK) mc_w[3] = 1;
    return 1;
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
