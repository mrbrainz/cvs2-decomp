/* P160: the native executable as a player: disc and save folders from game.ini or the command line, and crash and
   freeze reports naming the build and frame (docs/native-port.md "Native player config and reports").

   Player mode: any of --play, --disc, --save on the command line, or no PORT_* variable in the environment (a
   launch from the desktop). Test and harness runs set PORT_* variables and keep their defaults (800 frames, stop
   at the title entry). In player mode, unless the environment already sets them: PORT_BOOT_PAST_TITLE=1,
   PORT_BOOT_FRAMES=4294967295 (no limit), PORT_GPU=1, and the disc and save folders below.

   game.ini lives in port_save_dir (port/shims/host_file.c): PORT_SAVE_DIR, else
   ./save when ./save or ./portable.txt exists, else the per-user folder (macOS ~/Library/Application Support/cvs2,
   Windows %APPDATA%/cvs2, else $XDG_DATA_HOME/cvs2 or ~/.local/share/cvs2). Keys read here: disc= (an .iso or a folder holding PS2/) and
   save= (where the saves go; game.ini stays put), and the window keys (P205, the recomp's P99 set; defaults first):
   window=960x720 (points; the windowed size on exit is saved), fullscreen=off|on (F11 / Cmd+Ctrl+F toggle it live;
   the state on exit is saved), aspect=4:3|stretch, scale=fit|integer, filter=linear|nearest, vsync=on|off,
   hidpi=on|off, each with a command-line override (--window WxH, --fullscreen on, ...) that is written back, and
   passed to the window as PORT_WINDOW_SIZE, PORT_FULLSCREEN, PORT_ASPECT, PORT_SCALE, PORT_FILTER, PORT_VSYNC,
   PORT_HIDPI (port/shims/host_gpu_sdl3.c). Input keys (P100, docs/native-port.md "Controllers and keyboard"):
   input=both|keyboard|gamepad|split (--input, PORT_INPUT), and p1_* / p2_* bindings, gamepad choice and rumble strength
   (p1_rumble=0..100, P230), which go to
   port_pad_sdl_set; a gamecontrollerdb.txt next to game.ini adds SDL gamepad mappings (PORT_GAMEPAD_DB). Other keys
   are kept as they are. --disc and --save are written back too.
   Precedence: environment, command line, game.ini, default (disc: ./disc; save: the game.ini folder).

   Disc check (P206, port/shims/host_disc_check.c): an image or folder without SLUS_202.46 and PS2/AFS00..03.AFS, or
   whose SLUS_202.46 is not the retail executable (SHA-256), exits 2 with the reason; an image is then hashed whole
   and logged as the Redump image or unrecognised.

   Reports: a wasm trap, a guest abort or stack overflow, a host crash signal (SIGABRT/SIGILL/SIGFPE/SIGTRAP; best
   effort, the writer is not signal-safe) or a freeze (no frame for PORT_STALL_SECONDS, default 10, 0 = off, once
   the first frame is out) writes <save>/reports/<YYYYMMDD-HHMMSS>-<kind>/report.txt (kind, message, frame, build,
   translator, disc, save, PORT_* settings) and a copy of game.ini. A player's report also holds what a replay needs
   (P208, tools/report_replay.py): pad.txt and sticks.txt (the input since boot, wasm_host_pad.c), saves/ (the *.sav
   files and plugins.json as they were at start, kept in memory) and last_frame.png (the last frame shown: the CPU
   raster's copy, or one GPU readback made for the report, given up after 5 s); and game.log.tail, the last 256 KiB
   of the log when stderr goes to a file. The guest reports each frame through the import
   port_host_frame (port/tools/boot_slice.c). PORT_NO_REPORTS=1 turns reports off; a dialog names the folder in
   player mode unless PORT_HEADLESS or PORT_NO_DIALOG is set (never for a freeze: the main thread is stuck).
   Test aid (in the guest): PORT_FORCE_FAIL=trap@N or freeze@N at frame N. */
#include "wasm_host.h"
#include "port_iso.h"
#include "port_pad_sdl.h"
#include "wasm_host_os.h"

#include <stdarg.h>

#define STB_IMAGE_WRITE_IMPLEMENTATION
#define STB_IMAGE_WRITE_STATIC
#include "../third_party/stb_image_write.h"

#ifndef NH_BUILD
#define NH_BUILD "unknown"
#endif
#ifndef NH_TRANSLATOR
#define NH_TRANSLATOR "unknown"
#endif

static int player;
static char ini_dir[1024];
static volatile uint32_t cur_frame;
static volatile int frames_seen;
static volatile int held;   /* a quit dialog is open: no frames, but no freeze either */

int nh_player_mode(void) { return player; }
int nh_reports_on(void) { const char *e = getenv("PORT_NO_REPORTS"); return !(e && *e && *e != '0'); }
uint32_t nh_current_frame(void) { return cur_frame; }   /* P209: frames the guest has reported */

/* ---- folders ------------------------------------------------------------------------------------------- */

static int is_dir(const char *p) { struct stat s; return !stat(p, &s) && S_ISDIR(s.st_mode); }
static int is_file(const char *p) { struct stat s; return !stat(p, &s) && S_ISREG(s.st_mode); }

static void mkdirs(const char *path) {
    char tmp[1024], *p;
    snprintf(tmp, sizeof tmp, "%s", path);
    for (p = tmp + 1; *p; p++)
        if (*p == '/') { *p = 0; mkdir(tmp, 0755); *p = '/'; }
    mkdir(tmp, 0755);
}

/* host paths use '/' in the game and its settings */
static void to_slashes(char *p) {
#ifdef _WIN32
    for (; *p; p++) if (*p == '\\') *p = '/';
#else
    (void)p;
#endif
}

static void user_dir(char *out, size_t n) {
    const char *home = getenv("HOME");
#ifdef __APPLE__
    snprintf(out, n, "%s/Library/Application Support/cvs2", home && *home ? home : ".");
#else
    const char *x = getenv("XDG_DATA_HOME");
#ifdef _WIN32
    const char *a = getenv("APPDATA");   /* as the launcher (port/launcher/src/lib.rs user_dir) */
    if (a && *a) { snprintf(out, n, "%s/cvs2", a); to_slashes(out); return; }
#endif
    if (x && *x) snprintf(out, n, "%s/cvs2", x);
    else snprintf(out, n, "%s/.local/share/cvs2", home && *home ? home : ".");
#endif
}

static void find_ini_dir(void) {
    const char *e = getenv("PORT_SAVE_DIR");
    if (e && *e) snprintf(ini_dir, sizeof ini_dir, "%s", e);
    else if (is_dir("save") || is_file("portable.txt")) snprintf(ini_dir, sizeof ini_dir, "save");
    else user_dir(ini_dir, sizeof ini_dir);
}

/* ---- game.ini ------------------------------------------------------------------------------------------ */

#define MAX_LINES 256
static char *ini_lines[MAX_LINES];
static int ini_count;

static char *trim(char *s) {
    char *e;
    while (*s == ' ' || *s == '\t') s++;
    e = s + strlen(s);
    while (e > s && (e[-1] == ' ' || e[-1] == '\t' || e[-1] == '\r' || e[-1] == '\n')) *--e = 0;
    return s;
}

static void ini_path(char *out, size_t n) { snprintf(out, n, "%s/game.ini", ini_dir); }

static void ini_load(void) {
    char path[1100], line[2048];
    FILE *f;
    ini_path(path, sizeof path);
    if (!(f = fopen(path, "r"))) return;
    while (ini_count < MAX_LINES && fgets(line, sizeof line, f)) {
        size_t n = strlen(line);
        if (n && line[n - 1] == '\n') line[n - 1] = 0;
        ini_lines[ini_count++] = strdup(line);
    }
    fclose(f);
}

/* value of key in game.ini, or NULL */
static const char *ini_get(const char *key) {
    static char buf[1024];
    int i;
    for (i = 0; i < ini_count; i++) {
        char tmp[2048], *l, *eq;
        snprintf(tmp, sizeof tmp, "%s", ini_lines[i]);
        l = trim(tmp);
        if (!*l || *l == '#' || !(eq = strchr(l, '='))) continue;
        *eq = 0;
        if (strcmp(trim(l), key)) continue;
        snprintf(buf, sizeof buf, "%s", trim(eq + 1));
        return buf;
    }
    return NULL;
}

static void ini_set(const char *key, const char *value) {
    char line[2048];
    int i;
    snprintf(line, sizeof line, "%s=%s", key, value);
    for (i = 0; i < ini_count; i++) {
        char tmp[2048], *l, *eq;
        snprintf(tmp, sizeof tmp, "%s", ini_lines[i]);
        l = trim(tmp);
        if (!*l || *l == '#' || !(eq = strchr(l, '='))) continue;
        *eq = 0;
        if (strcmp(trim(l), key)) continue;
        free(ini_lines[i]);
        ini_lines[i] = strdup(line);
        return;
    }
    if (ini_count == 0) ini_lines[ini_count++] = strdup("# Capcom vs. SNK 2 game settings");
    if (ini_count < MAX_LINES) ini_lines[ini_count++] = strdup(line);
}

static void ini_write(void) {
    char path[1100], tmp[1110];
    FILE *f;
    int i, ok;
    mkdirs(ini_dir);
    ini_path(path, sizeof path);
    snprintf(tmp, sizeof tmp, "%s.tmp", path);
    if (!(f = fopen(tmp, "w"))) { fprintf(stderr, "[host] cannot write %s: %s\n", tmp, strerror(errno)); return; }
    for (i = 0; i < ini_count; i++) fprintf(f, "%s\n", ini_lines[i]);
    ok = !ferror(f);
    ok = !fclose(f) && ok;
    if (!ok || rename(tmp, path)) { remove(tmp); fprintf(stderr, "[host] cannot save %s\n", path); }
}

/* ---- errors -------------------------------------------------------------------------------------------- */

static int dialogs(void) {
    const char *h = getenv("PORT_HEADLESS"), *d = getenv("PORT_NO_DIALOG");
    return player && !(h && *h && *h != '0') && !(d && *d && *d != '0');
}

static void player_error(const char *fmt, ...) {
    char msg[2048];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(msg, sizeof msg, fmt, ap);
    va_end(ap);
    fprintf(stderr, "[host] %s\n", msg);
    if (dialogs()) nh_error_dialog(msg);
    exit(2);
}

/* P103. The dialog comes once (game.ini no_gpu_notice=shown), and never after the first frame: the freeze watchdog
   would take the wait for a freeze. */
void nh_no_gpu_notice(void) {
    static const char msg[] = "No graphics driver the game can use was found (it needs Direct3D 11 or Vulkan on Windows, Vulkan on Linux). "
                              "The game draws on the processor instead and may run slowly. A newer graphics driver may fix this.";
    const char *v = ini_get("no_gpu_notice");
    fprintf(stderr, "[host] %s\n", msg);
    if (!dialogs() || frames_seen || (v && !strcmp(v, "shown"))) return;
    nh_error_dialog(msg);
    ini_set("no_gpu_notice", "shown");
    ini_write();
}
void nh_no_window(void) {
    if (player) player_error("The game could not open a window.");
}

static void usage(void) {
    puts("Usage: boot_slice [--play] [--disc IMAGE.iso|DIR] [--save DIR] [options] [P70 capture]\n"
         "  --play        run as the game (on by default when no PORT_* variable is set)\n"
         "  --disc PATH   your SLUS-20246 disc image (.iso) or its extracted folder (holding PS2/); saved in game.ini\n"
         "  --save DIR    where the saves go; saved in game.ini (which stays in the per-user folder)\n"
         "Window options (saved in game.ini; F11 or Cmd+Ctrl+F toggles fullscreen while playing):\n"
         "  --window WxH              windowed size in points (default 960x720)\n"
         "  --fullscreen on|off       borderless desktop fullscreen (default off)\n"
         "  --aspect 4:3|stretch      4:3 with black bars, or fill the window (default 4:3)\n"
         "  --scale fit|integer       largest size that fits, or whole multiples of 448 lines (default fit)\n"
         "  --filter linear|nearest   filter for the scale-up (default linear)\n"
         "  --vsync on|off            wait for the display's refresh when presenting (default on)\n"
         "  --hidpi on|off            draw at the display's pixel density (default on)\n"
         "  --render-scale auto|1-5|fit   render scale for this run only (the game keeps it under Options, VIDEO)\n"
         "Input (saved in game.ini; buttons and keys are its p1_* and p2_* lines, docs/native-port.md):\n"
         "  --input both|keyboard|gamepad|split   devices that play; split: keyboard P1, first gamepad P2 (default both)\n"
         "  --pads        print connected gamepads and presses until stdin closes (the launcher uses it)\n"
         "Settings: game.ini in the per-user folder (or ./save with ./save or ./portable.txt, or PORT_SAVE_DIR).");
}

/* ---- window and input settings (P205, P100) ----------------------------------------------------------------- */

/* game.ini key, command-line option, environment variable, allowed values and what each sets the variable to */
static const struct video_key {
    const char *key, *env, *values[4], *env_values[4];
} video_keys[] = {
    { "fullscreen", "PORT_FULLSCREEN", { "on", "off" }, { "1", "0" } },
    { "aspect", "PORT_ASPECT", { "4:3", "stretch" }, { "4:3", "stretch" } },
    { "scale", "PORT_SCALE", { "fit", "integer" }, { "fit", "integer" } },
    { "filter", "PORT_FILTER", { "linear", "nearest" }, { "linear", "nearest" } },
    { "vsync", "PORT_VSYNC", { "on", "off" }, { "1", "0" } },
    { "hidpi", "PORT_HIDPI", { "on", "off" }, { "1", "0" } },
    { "input", "PORT_INPUT", { "both", "keyboard", "gamepad", "split" }, { "both", "keyboard", "gamepad", "split" } },
};
#define N_VIDEO_KEYS (int)(sizeof video_keys / sizeof video_keys[0])

static int window_size_ok(const char *v) {
    int w = 0, h = 0;
    char end;
    return sscanf(v, "%dx%d%c", &w, &h, &end) == 2 && w >= 320 && h >= 240 && w <= 7680 && h <= 4320;
}

/* index of value in key k's values, or -1 */
static int video_value(int k, const char *v) {
    int i;
    for (i = 0; i < 4 && video_keys[k].values[i]; i++)
        if (!strcmp(v, video_keys[k].values[i])) return i;
    return -1;
}

/* key k's values as "a, b or c" */
static const char *video_choices(int k) {
    static char buf[64];
    const char *const *v = video_keys[k].values;
    int i;
    buf[0] = 0;
    for (i = 0; i < 4 && v[i]; i++) {
        if (i) strcat(buf, i == 3 || !v[i + 1] ? " or " : ", ");
        strcat(buf, v[i]);
    }
    return buf;
}

static const char *cli_video[N_VIDEO_KEYS], *cli_window;

/* --window / --fullscreen ...: 1 when argv[i] was one (and its value taken), exits on a bad value */
static int video_option(int *i, int argc, char **argv) {
    const char *name = argv[*i] + 2, *v;
    int k;
    if (strncmp(argv[*i], "--", 2)) return 0;
    for (k = 0; k < N_VIDEO_KEYS && strcmp(name, video_keys[k].key); k++) {}
    if (k == N_VIDEO_KEYS && strcmp(name, "window")) return 0;
    if (*i + 1 >= argc) { fprintf(stderr, "[host] %s needs a value\n", argv[*i]); exit(2); }
    v = argv[++*i];
    if (k == N_VIDEO_KEYS) {
        if (!window_size_ok(v)) { fprintf(stderr, "[host] --window %s: expected WxH, 320x240 to 7680x4320\n", v); exit(2); }
        cli_window = v;
        return 1;
    }
    if (video_value(k, v) < 0) {
        fprintf(stderr, "[host] --%s %s: expected %s\n", name, v, video_choices(k));
        exit(2);
    }
    cli_video[k] = v;
    return 1;
}

/* command line over game.ini; the result goes to the window's variable unless the environment set it */
static void apply_video(void) {
    const char *v;
    int k, saved = 0;
    v = cli_window ? cli_window : ini_get("window");
    if (v && *v) {
        if (window_size_ok(v)) setenv("PORT_WINDOW_SIZE", v, 0);
        else fprintf(stderr, "[host] game.ini window=%s ignored (WxH, 320x240 to 7680x4320)\n", v);
    }
    if (cli_window) { ini_set("window", cli_window); saved = 1; }
    for (k = 0; k < N_VIDEO_KEYS; k++) {
        int i;
        v = cli_video[k] ? cli_video[k] : ini_get(video_keys[k].key);
        if (!v || !*v) continue;
        if ((i = video_value(k, v)) < 0) {
            fprintf(stderr, "[host] game.ini %s=%s ignored (%s)\n", video_keys[k].key, v, video_choices(k));
            continue;
        }
        setenv(video_keys[k].env, video_keys[k].env_values[i], 0);
        if (cli_video[k]) { ini_set(video_keys[k].key, v); saved = 1; }
    }
    if (saved) ini_write();
}

/* ---- Options VIDEO (P199): render_scale=auto|1-5|fit (auto = 1) and texture_filter=sprite=MODE,poly=MODE ---------
   Order: --render-scale (one run, never saved) and PORT_RENDER_SCALE; CVS2_GS_TEXFILTER; game.ini; 1 and native. */
static const char *const tf_names[5] = { "native", "nearest", "bilinear", "scale2x", "scale4x" };
static const char *cli_render_scale;

static int render_scale_value(const char *v) {   /* 1-5, 6 = fit, 0 = bad */
    if (!strcmp(v, "auto")) return 1;
    if (!strcmp(v, "fit")) return 6;
    return v[0] >= '1' && v[0] <= '5' && !v[1] ? v[0] - '0' : 0;
}
static int texture_filter_value(const char *v, int f[2]) {   /* classes not named keep native */
    char buf[128], *p, *next;
    int out[2] = { 0, 0 };
    snprintf(buf, sizeof buf, "%s", v);
    for (p = buf; p && *p; p = next) {
        char *eq;
        int c, m;
        if ((next = strchr(p, ','))) *next++ = 0;
        if (!(eq = strchr(p, '='))) return 0;
        *eq = 0;
        c = !strcmp(trim(p), "sprite") ? 0 : !strcmp(trim(p), "poly") ? 1 : -1;
        for (m = 0; m < 5 && strcmp(trim(eq + 1), tf_names[m]); m++) {}
        if (c < 0 || m == 5) return 0;
        out[c] = m;
    }
    f[0] = out[0]; f[1] = out[1];
    return 1;
}
void nh_video_load(int v[4], const char *from[2]) {
    const char *s, *src;
    int n;
    v[0] = 1; v[1] = v[2] = 0;
    s = getenv(src = "PORT_WIDESCREEN");   /* P145 */
    if (!s || !*s) { s = ini_get("widescreen"); src = "game.ini"; }
    v[3] = s && (!strcmp(s, "on") || !strcmp(s, "1"));
    if (s && *s && !v[3] && strcmp(s, "off") && strcmp(s, "0")) fprintf(stderr, "[host] %s widescreen=%s ignored (on or off)\n", src, s);
    from[0] = from[1] = "default";
    src = cli_render_scale ? "--render-scale" : "PORT_RENDER_SCALE";
    s = cli_render_scale ? cli_render_scale : getenv("PORT_RENDER_SCALE");
    if (!s || !*s) { s = ini_get("render_scale"); src = "game.ini"; }
    if (s && *s) {
        if ((n = render_scale_value(s))) { v[0] = n; from[0] = src; }
        else fprintf(stderr, "[host] %s render_scale=%s ignored (auto, 1 to 5 or fit)\n", src, s);
    }
    s = getenv(src = "CVS2_GS_TEXFILTER");
    if (!s || !*s) { s = ini_get("texture_filter"); src = "game.ini"; }
    if (s && *s) {
        if (texture_filter_value(s, v + 1)) from[1] = src;
        else fprintf(stderr, "[host] %s texture_filter=%s ignored (sprite=MODE,poly=MODE: native, nearest, bilinear, scale2x or scale4x)\n", src, s);
    }
}
void nh_video_store(const int v[4]) {
    char scale[8], filter[64];
    const char *s;
    int same;
    if (!player) { fprintf(stderr, "[host] VIDEO settings not saved (not a player run)\n"); return; }
    snprintf(scale, sizeof scale, v[0] == 6 ? "fit" : "%d", v[0]);
    snprintf(filter, sizeof filter, "sprite=%s,poly=%s", tf_names[v[1]], tf_names[v[2]]);
    same = (s = ini_get("render_scale")) && !strcmp(s, scale);
    same = same && (s = ini_get("texture_filter")) && !strcmp(s, filter);
    if (same && ((s = ini_get("widescreen")) && !strcmp(s, "on")) == v[3]) return;
    if (v[3] || ini_get("widescreen")) ini_set("widescreen", v[3] ? "on" : "off");
    ini_set("render_scale", scale);
    ini_set("texture_filter", filter);
    ini_write();
    fprintf(stderr, "[host] saved render_scale=%s texture_filter=%s widescreen=%s\n", scale, filter, v[3] ? "on" : "off");
}

static void gamepad_db(void) {
    char db[1100];
    snprintf(db, sizeof db, "%s/gamecontrollerdb.txt", ini_dir);
    if (is_file(db)) setenv("PORT_GAMEPAD_DB", db, 0);
}

/* P100: the p1_* and p2_* lines; from the last up, so the first of two equal keys wins, as in ini_get */
static void apply_input(void) {
    char err[128];
    int i, n = 0;
    for (i = ini_count - 1; i >= 0; i--) {
        char tmp[2048], *l, *eq, *v;
        int rc;
        snprintf(tmp, sizeof tmp, "%s", ini_lines[i]);
        l = trim(tmp);
        if (!*l || *l == '#' || !(eq = strchr(l, '='))) continue;
        *eq = 0;
        l = trim(l);
        v = trim(eq + 1);
        if ((rc = port_pad_sdl_set(l, v, err, sizeof err)) < 0) fprintf(stderr, "[host] game.ini %s=%s ignored (%s)\n", l, v, err);
        n += rc > 0;
    }
    if (n) fprintf(stderr, "[host] %d input settings from game.ini\n", n);
    gamepad_db();
}

/* on exit: the windowed size and fullscreen state, as the recomp player kept them; other lines stay */
static void save_window_state(void) {
    int w, h, fs, same;
    char size[32];
    const char *v;
    if (!nh_window_state(&w, &h, &fs)) return;
    snprintf(size, sizeof size, "%dx%d", w, h);
    same = (v = ini_get("window")) && !strcmp(v, size);   /* ini_get's buffer is reused: compare at once */
    same = same && (v = ini_get("fullscreen")) && !strcmp(v, fs ? "on" : "off");
    if (same) return;
    ini_set("window", size);
    ini_set("fullscreen", fs ? "on" : "off");
    ini_write();
    fprintf(stderr, "[host] saved window=%s fullscreen=%s\n", size, fs ? "on" : "off");
}

/* ---- the saves at start (P208) ------------------------------------------------------------------------- */

#define MAX_START_SAVES 64
static struct { char name[64]; unsigned char *data; size_t size; } start_saves[MAX_START_SAVES];
static int n_start_saves;

static void snapshot_saves(const char *dir) {
    DIR *d = opendir(dir);
    struct dirent *e;
    while (d && (e = readdir(d)) && n_start_saves < MAX_START_SAVES) {
        size_t n = strlen(e->d_name);
        char path[1400];
        struct stat st;
        FILE *f;
        int i = n_start_saves;
        if (n >= sizeof start_saves[i].name) continue;
        if (strcmp(e->d_name, "plugins.json") && (n < 5 || strcmp(e->d_name + n - 4, ".sav"))) continue;
        snprintf(path, sizeof path, "%s/%s", dir, e->d_name);
        if (stat(path, &st) || !S_ISREG(st.st_mode) || st.st_size > 1 << 24 || !(f = fopen(path, "rb"))) continue;
        if ((start_saves[i].data = malloc((size_t)st.st_size + 1))) {
            start_saves[i].size = fread(start_saves[i].data, 1, (size_t)st.st_size, f);
            strcpy(start_saves[i].name, e->d_name);
            n_start_saves++;
        }
        fclose(f);
    }
    if (d) closedir(d);
}

/* ---- start-up ------------------------------------------------------------------------------------------ */

static int any_port_var(void) {
    char **v;
    for (v = environ; *v; v++)
        if (!strncmp(*v, "PORT_", 5)) return 1;
    return 0;
}

static void absolute(const char *in, char *out, size_t n) {
    char cwd[1024];
    int full = in[0] == '/';
#ifdef _WIN32
    full = full || in[0] == '\\' || (in[0] && in[1] == ':');
#endif
    if (full || !getcwd(cwd, sizeof cwd)) snprintf(out, n, "%s", in);
    else snprintf(out, n, "%s/%s", cwd, in);
    to_slashes(out);
}

/* P206: the recomp's checks (port/shims/host_disc_check.c), before the game starts; then the image is named in the
   log from a thread (hashing the whole image takes about a second, so the game does not wait for it) */
static char identify_path[1024];
static void *identify(void *arg) {
    char msg[1024];
    (void)arg;
    port_disc_identify(identify_path, msg, sizeof msg);
    fprintf(stderr, "[host] disc: %s\n", msg);
    return NULL;
}
static void check_disc(const char *disc, const char *from) {
    char msg[1024];
    pthread_t t;
    if (port_disc_check(disc, msg, sizeof msg)) player_error("%s (%s)", msg, from);
    snprintf(identify_path, sizeof identify_path, "%s", disc);
    if (!pthread_create(&t, NULL, identify, NULL)) pthread_detach(t);
}

static void set_disc(const char *disc, const char *from) {
    char ps2[1100];
    if (is_file(disc)) { check_disc(disc, from); setenv("PORT_DISC_IMAGE", disc, 1); return; }
    if (is_dir(disc)) {
        snprintf(ps2, sizeof ps2, "%s/PS2", disc);
        if (!is_dir(ps2)) player_error("Missing disc data in %s (expected a PS2 folder) (%s)", disc, from);
        check_disc(disc, from);
        setenv("PORT_DISC_DIR", ps2, 1);
        snprintf(ps2, sizeof ps2, "%s/SLUS_202.46", disc);   /* P216: the checked one, also when PS2 is a link elsewhere */
        setenv("PORT_ELF", ps2, 0);
        return;
    }
    player_error("No disc found at %s (%s): pass --disc with your SLUS-20246 disc image (.iso) or its extracted folder",
                 disc, from);
}

void nh_player_init(int *argc, char **argv) {
    const char *cli_disc = NULL, *cli_save = NULL, *v;
    char abs_disc[1024], abs_save[1024];
    int i, out = 1, play = 0;
    for (i = 1; i < *argc; i++) {
        if (!strcmp(argv[i], "--help") || !strcmp(argv[i], "-h")) { usage(); exit(0); }
        if (!strcmp(argv[i], "--pads")) {   /* the launcher's gamepad page: presses on stdout, no game */
            const char *in;
            find_ini_dir();
            ini_load();
            /* P230: the ports as the game seats them (input=split, p1_gamepad, p2_gamepad), for the Test buttons */
            if ((in = ini_get("input")) && *in && !getenv("PORT_INPUT")) setenv("PORT_INPUT", in, 1);
            apply_input();   /* also gamepad_db */
            port_pad_sdl_watch_run();
            exit(0);
        }
        if (!strcmp(argv[i], "--play")) { play = 1; continue; }
        if (!strcmp(argv[i], "--disc") || !strcmp(argv[i], "--save")) {
            if (i + 1 >= *argc) { fprintf(stderr, "[host] %s needs a value\n", argv[i]); exit(2); }
            if (argv[i][2] == 'd') cli_disc = argv[++i]; else cli_save = argv[++i];
            continue;
        }
        if (!strcmp(argv[i], "--render-scale")) {
            if (i + 1 >= *argc || !render_scale_value(argv[i + 1])) { fprintf(stderr, "[host] --render-scale: expected auto, 1 to 5 or fit\n"); exit(2); }
            cli_render_scale = argv[++i];
            play = 1;
            continue;
        }
        if (video_option(&i, *argc, argv)) { play = 1; continue; }
        if (!strncmp(argv[i], "--", 2)) { fprintf(stderr, "[host] unknown option %s (--help)\n", argv[i]); exit(2); }
        argv[out++] = argv[i];
    }
    argv[out] = NULL;
    *argc = out;
    player = play || cli_disc || cli_save || !any_port_var();
    if (!player) return;

    find_ini_dir();
    ini_load();
    if (cli_disc) absolute(cli_disc, abs_disc, sizeof abs_disc);
    if (cli_save) absolute(cli_save, abs_save, sizeof abs_save);

    if (!(v = getenv("PORT_SAVE_DIR")) || !*v) {
        const char *s = cli_save ? abs_save : ini_get("save");
        setenv("PORT_SAVE_DIR", s && *s ? s : ini_dir, 1);
    }
    if (!getenv("PORT_DISC_IMAGE") && !getenv("PORT_DISC_DIR")) {
        const char *d = cli_disc ? abs_disc : ini_get("disc");
        if (d && *d) set_disc(d, cli_disc ? "--disc" : "game.ini disc=");
        else if (is_dir("disc") || is_file("disc")) set_disc("disc", "the default ./disc");
        else player_error("No disc set: pass --disc with your SLUS-20246 disc image (.iso) or its extracted folder");
    }
    /* saved only once the disc checked out, so a mistyped --disc does not stick */
    if (cli_disc) ini_set("disc", abs_disc);
    if (cli_save) ini_set("save", abs_save);
    if (cli_disc || cli_save) ini_write();
    apply_video();
    apply_input();
    atexit(save_window_state);
    if (nh_reports_on()) snapshot_saves(getenv("PORT_SAVE_DIR"));
    setenv("PORT_BOOT_PAST_TITLE", "1", 0);
    setenv("PORT_BOOT_FRAMES", "4294967295", 0);
    setenv("PORT_GPU", "1", 0);
    fprintf(stderr, "[host] player: settings %s/game.ini, saves %s, disc %s\n", ini_dir, getenv("PORT_SAVE_DIR"),
            getenv("PORT_DISC_IMAGE") ? getenv("PORT_DISC_IMAGE") : getenv("PORT_DISC_DIR"));
}

/* ---- reports ------------------------------------------------------------------------------------------- */

static pthread_mutex_t report_lock = PTHREAD_MUTEX_INITIALIZER;
static int reported;

static void copy_file(const char *from, const char *to) {
    char buf[8192];
    size_t n;
    FILE *in = fopen(from, "rb"), *out;
    if (!in) return;
    if ((out = fopen(to, "wb"))) {
        while ((n = fread(buf, 1, sizeof buf, in))) fwrite(buf, 1, n, out);
        fclose(out);
    }
    fclose(in);
}

static void report_saves(const char *dir) {
    char path[1500];
    FILE *f;
    int i;
    snprintf(path, sizeof path, "%s/saves", dir);
    mkdir(path, 0755);
    for (i = 0; i < n_start_saves; i++) {
        snprintf(path, sizeof path, "%s/saves/%s", dir, start_saves[i].name);
        if (!(f = fopen(path, "wb"))) continue;
        fwrite(start_saves[i].data, 1, start_saves[i].size, f);
        fclose(f);
    }
}

/* the last 256 KiB of the file stderr goes to (the launcher's last-run.log, a redirect); nothing for a terminal */
static void report_log_tail(const char *dir) {
    char from[1100] = "", to[1500], buf[8192];
    struct stat st;
    size_t n;
    FILE *in, *out;
    if (fstat(STDERR_FILENO, &st) || !S_ISREG(st.st_mode)) return;
#ifdef F_GETPATH
    if (fcntl(STDERR_FILENO, F_GETPATH, from) < 0) return;
#elif defined(_WIN32)
    if (nhw_fd_path(STDERR_FILENO, from, sizeof from)) return;
#else
    snprintf(from, sizeof from, "/proc/self/fd/%d", STDERR_FILENO);
#endif
    if (!(in = fopen(from, "rb"))) return;
    if (st.st_size > 256 * 1024) fseeko(in, st.st_size - 256 * 1024, SEEK_SET);
    snprintf(to, sizeof to, "%s/game.log.tail", dir);
    if ((out = fopen(to, "wb"))) {
        while ((n = fread(buf, 1, sizeof buf, in))) fwrite(buf, 1, n, out);
        fclose(out);
    }
    fclose(in);
}

/* P208 last frame. The CPU raster's is copied at each flip (import port_host_present, player only). */
static uint32_t *cpu_frame;
static int cpu_w, cpu_h;

void nh_present(uint32_t rgba, uint32_t w, uint32_t h) {
    static int on = -1;
    uint64_t bytes = (uint64_t)w * h * 4;
    if (on < 0) on = player && nh_reports_on();
    if (!bytes || w > 4096 || h > 4096 || rgba + bytes > nh_mem_size()) return;
    nh_cpu_present(nh_mem() + rgba, (int)w, (int)h);
    if (!on) return;
    if ((int)w != cpu_w || (int)h != cpu_h) {
        free(cpu_frame);
        cpu_frame = malloc(bytes);
        cpu_w = cpu_frame ? (int)w : 0; cpu_h = cpu_frame ? (int)h : 0;
        if (!cpu_frame) return;
    }
    memcpy(cpu_frame, nh_mem() + rgba, bytes);
}

static pthread_mutex_t frame_lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t frame_cond = PTHREAD_COND_INITIALIZER;
static int frame_done;

static void *write_frame(void *arg) {
    int w = cpu_w, h = cpu_h, i;
    uint32_t *px = nh_gpu_last_frame(&w, &h);
    if (!px) { px = cpu_frame; w = cpu_w; h = cpu_h; }
    if (px) {
        for (i = 0; i < w * h; i++) px[i] |= 0xFF000000u;   /* GS alpha is not shown */
        if (!stbi_write_png(arg, w, h, 4, px, w * 4)) fprintf(stderr, "[host] cannot write %s\n", (char *)arg);
    }
    pthread_mutex_lock(&frame_lock);
    frame_done = 1;
    pthread_cond_signal(&frame_cond);
    pthread_mutex_unlock(&frame_lock);
    return NULL;
}

/* On its own thread with a time limit: after a freeze or crash inside the GPU driver the readback may never return,
   and the process still has to exit. */
static void report_frame(const char *dir) {
    static char path[1500];
    struct timespec until;
    pthread_t t;
    int rc = 0;
    snprintf(path, sizeof path, "%s/last_frame.png", dir);
    clock_gettime(CLOCK_REALTIME, &until);
    until.tv_sec += 5;
    if (pthread_create(&t, NULL, write_frame, path)) return;
    pthread_detach(t);
    pthread_mutex_lock(&frame_lock);
    while (!frame_done && !rc) rc = pthread_cond_timedwait(&frame_cond, &frame_lock, &until);
    pthread_mutex_unlock(&frame_lock);
    if (rc) fprintf(stderr, "[host] no last frame: the readback did not finish\n");
}

/* Writes the report once; returns its folder (empty when off or failed). */
const char *nh_report(const char *kind, const char *message) {
    static char dir[1300];
    const char *save = getenv("PORT_SAVE_DIR");
    char stamp[32], path[1400], ini[1100];
    time_t now = time(NULL);
    struct tm tm;
    FILE *f;
    char **v;
    pthread_mutex_lock(&report_lock);
    if (reported || !nh_reports_on()) { pthread_mutex_unlock(&report_lock); return reported ? dir : ""; }
    reported = 1;
    localtime_r(&now, &tm);
    strftime(stamp, sizeof stamp, "%Y%m%d-%H%M%S", &tm);
    snprintf(dir, sizeof dir, "%s/reports/%s-%s", save && *save ? save : "save", stamp, kind);
    mkdirs(dir);
    snprintf(path, sizeof path, "%s/report.txt", dir);
    if (!(f = fopen(path, "w"))) {
        fprintf(stderr, "[host] cannot write report %s: %s\n", path, strerror(errno));
        dir[0] = 0;
        pthread_mutex_unlock(&report_lock);
        return dir;
    }
    fprintf(f, "Capcom vs. SNK 2 native report\n");
    fprintf(f, "kind: %s\nmessage: %s\n", kind, message);
    if (frames_seen) fprintf(f, "frame: %u\n", cur_frame);
    else fprintf(f, "frame: none (before the first frame)\n");
    fprintf(f, "build: %s\ntranslator: %s\n", NH_BUILD, NH_TRANSLATOR);
    strftime(stamp, sizeof stamp, "%Y-%m-%d %H:%M:%S", &tm);
    fprintf(f, "time: %s\nplayer: %s\n", stamp, player ? "yes" : "no (harness run)");
    fprintf(f, "settings:\n");
    for (v = environ; *v; v++)
        if (!strncmp(*v, "PORT_", 5)) fprintf(f, "  %s\n", *v);
    fclose(f);
    if (ini_dir[0]) {
        snprintf(ini, sizeof ini, "%s/game.ini", ini_dir);
        snprintf(path, sizeof path, "%s/game.ini", dir);
        copy_file(ini, path);
    }
    if (player) {   /* P208; the frame last, it can fail to return */
        nh_pad_report(dir);
        report_saves(dir);
    }
    report_log_tail(dir);
    if (player) report_frame(dir);
    fprintf(stderr, "[host] %s report written to %s\n", kind, dir);
    pthread_mutex_unlock(&report_lock);
    return dir;
}

/* a failure on the main thread: report, dialog, exit */
void nh_fail(const char *kind, const char *message, int code) {
    const char *dir = nh_report(kind, message);
    if (dialogs()) {
        char msg[2048];
        if (*dir) snprintf(msg, sizeof msg, "The game stopped (%s: %s) at frame %u.\nA report was written to\n%s",
                           kind, message, cur_frame, dir);
        else snprintf(msg, sizeof msg, "The game stopped (%s: %s) at frame %u.", kind, message, cur_frame);
        nh_error_dialog(msg);
    }
    exit(code);
}

static void on_signal(int sig) {
    char msg[64];
    signal(sig, SIG_DFL);
    snprintf(msg, sizeof msg, "host signal %d (%s)", sig, strsignal(sig));
    fprintf(stderr, "[host] %s at frame %u\n", msg, cur_frame);
    nh_report("crash", msg);
    _exit(134);
}

#ifdef _WIN32
static void on_exception(const char *msg) {
    fprintf(stderr, "[host] %s at frame %u\n", msg, cur_frame);
    nh_report("crash", msg);
}
#endif

static void *watchdog(void *arg) {
    unsigned stall = (unsigned)(uintptr_t)arg, idle = 0;
    uint32_t last = cur_frame;
    for (;;) {
        sleep(1);
        if (cur_frame != last || held) { last = cur_frame; idle = 0; continue; }
        if (++idle >= stall) {
            char msg[96];
            snprintf(msg, sizeof msg, "no frame for %u s", stall);
            fprintf(stderr, "[host] freeze: %s at frame %u\n", msg, cur_frame);
            nh_report("freeze", msg);
            _exit(3);
        }
    }
    return NULL;
}

void nh_install_crash_handlers(void) {
    signal(SIGABRT, on_signal);
    signal(SIGILL, on_signal);
    signal(SIGFPE, on_signal);
#ifdef _WIN32
    nhw_install_crash_handler(on_exception);
#else
    signal(SIGTRAP, on_signal);
#endif
}

void nh_hold_watchdog(int on) { held = on; }

/* Escape's dialog, F12, or EXIT GAME on the mode select: the same ending as closing the window. */
void nh_quit(const char *why) {
    fprintf(stderr, "[host] quit: %s\n", why);
    exit(0);
}

/* import port_host_frame: the guest's frame counter after each frame */
void nh_frame(uint32_t frame) {
    cur_frame = frame;
    if (!frames_seen) {
        const char *e = getenv("PORT_STALL_SECONDS");
        unsigned stall = e && *e ? (unsigned)strtoul(e, NULL, 10) : 10;
        pthread_t t;
        frames_seen = 1;
        if (stall && !pthread_create(&t, NULL, watchdog, (void *)(uintptr_t)stall)) pthread_detach(t);
    }
}
