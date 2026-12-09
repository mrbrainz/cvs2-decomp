/* SDL3 keyboard and gamepads as raw PS2 pad words (P190), with bindings, port assignment and hot-plug (P100); settings
   and tables in docs/native-port.md "Controllers and keyboard". Used by the native host of the wasm module
   (tools/wasm_host_pad.c, built with PORT_HAVE_SDL3_GPU) and by the host-built shims (host_pad.c, PORT_HAVE_SDL).
   Without SDL (the module itself, the PSP build) it reads nothing.

   PORT_INPUT (game.ini input=): both (default) = keyboard and gamepads, keyboard, gamepad = only that class, split =
   both, but the first gamepad goes to pad 1 (the keyboard plays P1). Bits are the libpad active-high mask. */
#include <string.h>
#include "port_pad_sdl.h"

#if defined(PORT_HAVE_SDL) || defined(PORT_HAVE_SDL3_GPU)
#include <stdio.h>
#include <stdlib.h>
#include <SDL3/SDL.h>
#ifdef __APPLE__
#include <dlfcn.h>
#endif

/* ---- bindings ------------------------------------------------------------------------------------------ */

/* The attack names are the game's default button config: option_init_tbl+0x20 (0x39A5D0) is the identity for both
   players, so sw_data_conv_sub (0x19F8A0) takes init_key_tbl (0x38AEF0: square, triangle, R1, cross, circle, R2, L1, L2)
   to key_data_tbl (0x38AF00: LP MP HP LK MK HK PPP KKK). */
enum { N_ACT = 19, MAX_BIND = 4, AXIS_ON = 16000 };
/* The launcher's Controls page holds the same names and default keys (launcher/src/lib.rs KEY_ACTIONS; its test compares). */
static const struct { const char *name; unsigned mask; const char *pad, *key[2]; } act[N_ACT] = {
    { "up", 0x10, "dpup", { "W", "Up" } },
    { "down", 0x40, "dpdown", { "S", "Down" } },
    { "left", 0x80, "dpleft", { "A", "Left" } },
    { "right", 0x20, "dpright", { "D", "Right" } },
    { "lp", 0x8000, "x", { "U", "Keypad 4" } },
    { "mp", 0x1000, "y", { "I", "Keypad 5" } },
    { "hp", 0x800, "rightshoulder", { "O", "Keypad 6" } },
    { "lk", 0x4000, "a", { "J", "Keypad 1" } },
    { "mk", 0x2000, "b", { "K", "Keypad 2" } },
    { "hk", 0x200, "righttrigger", { "L", "Keypad 3" } },
    { "ppp", 0x400, "leftshoulder", { "P", "Keypad +" } },
    { "kkk", 0x100, "lefttrigger", { ";", "Keypad Enter" } },
    { "lplk", 0xC000, "none", { "none", "none" } },
    { "mpmk", 0x3000, "none", { "none", "none" } },
    { "hphk", 0xA00, "none", { "none", "none" } },
    { "start", 0x8, "start", { "Return", "Keypad 0" } },
    { "select", 0x1, "back", { "Right Shift", "Keypad ." } },
    { "l3", 0x2, "leftstick", { "none", "none" } },
    { "r3", 0x4, "rightstick", { "none", "none" } } };

enum { NONE, BUTTON, AXIS_POS, AXIS_NEG, KEY };
typedef struct Bind { int kind, code; } Bind;
enum { PAD, KEYS };   /* device class */
static Bind bind[2][2][N_ACT][MAX_BIND];   /* [class][player][action] */
static char chosen[2][2][N_ACT];           /* set by game.ini, not the default */
static int bound;                          /* the defaults are filled in */

/* One input name: an SDL gamepad button or axis (a stick axis with + or -), or an SDL key name. */
static Bind parse_one(int class, const char *s) {
    Bind b = { NONE, 0 };
    size_t n = strlen(s);
    char t[64];
    if (!n || n >= sizeof t) return b;
    if (class == KEYS) {
        /* SDL renames the Alt keys on macOS (Left Option) once video is up: these names always work */
        b.code = !SDL_strcasecmp(s, "Left Alt") ? SDL_SCANCODE_LALT : !SDL_strcasecmp(s, "Right Alt") ? SDL_SCANCODE_RALT
                                                                                                     : SDL_GetScancodeFromName(s);
        if (b.code != SDL_SCANCODE_UNKNOWN && b.code != SDL_SCANCODE_ESCAPE && b.code != SDL_SCANCODE_F11 &&
            b.code != SDL_SCANCODE_F12) b.kind = KEY;   /* the game's quit, fullscreen and quit-now keys */
        return b;
    }
    if ((b.code = SDL_GetGamepadButtonFromString(s)) != SDL_GAMEPAD_BUTTON_INVALID) { b.kind = BUTTON; return b; }
    memcpy(t, s, n + 1);
    if (t[n - 1] == '+' || t[n - 1] == '-') t[n - 1] = 0;
    b.code = SDL_GetGamepadAxisFromString(t);
    if (b.code == SDL_GAMEPAD_AXIS_LEFT_TRIGGER || b.code == SDL_GAMEPAD_AXIS_RIGHT_TRIGGER) b.kind = s[n - 1] == '-' ? NONE : AXIS_POS;
    else if (b.code != SDL_GAMEPAD_AXIS_INVALID) b.kind = s[n - 1] == '+' ? AXIS_POS : s[n - 1] == '-' ? AXIS_NEG : NONE;
    return b;
}

/* "name | name ..." or "none" into out; 0 with the bad name in err */
static int parse(int class, const char *value, Bind out[MAX_BIND], char *err, size_t en) {
    int n = 0;
    memset(out, 0, MAX_BIND * sizeof *out);
    if (!SDL_strcasecmp(value, "none")) return 1;
    for (;;) {
        char t[64];
        size_t len = strcspn(value, "|"), skip = strspn(value, " \t"), k;
        const char *end = value + len;
        k = skip < len ? len - skip : 0;
        while (k && (value[skip + k - 1] == ' ' || value[skip + k - 1] == '\t')) k--;
        snprintf(t, sizeof t, "%.*s", (int)k, value + skip);
        if (n == MAX_BIND) { snprintf(err, en, "more than %d inputs", MAX_BIND); return 0; }
        if ((out[n++] = parse_one(class, t)).kind == NONE) {
            snprintf(err, en, "\"%s\" is not a %s", t, class == KEYS ? "key that can be bound" : "gamepad input");
            return 0;
        }
        if (!*end) return 1;
        value = end + 1;
    }
}

/* Is b chosen in game.ini for another action? A default then gives way: the same player's gamepad, either player's keys. */
static int taken(int class, int player, Bind b) {
    int p, a, i;
    for (p = 0; p < 2; p++)
        for (a = 0; a < N_ACT; a++)
            for (i = 0; i < MAX_BIND; i++)
                if ((class == KEYS || p == player) && chosen[class][p][a] && bind[class][p][a][i].kind == b.kind &&
                    bind[class][p][a][i].code == b.code) return 1;
    return 0;
}

static void fill_defaults(void) {
    int c, p, a;
    char err[8];
    if (bound) return;
    bound = 1;
    for (c = 0; c < 2; c++)
        for (p = 0; p < 2; p++)
            for (a = 0; a < N_ACT; a++) {
                if (chosen[c][p][a]) continue;
                parse(c, c == PAD ? act[a].pad : act[a].key[p], bind[c][p][a], err, sizeof err);
                if (bind[c][p][a][0].kind != NONE && taken(c, p, bind[c][p][a][0])) bind[c][p][a][0].kind = NONE;
            }
}

static char want[2][128];   /* p1_gamepad, p2_gamepad: part of a gamepad's name, none, or empty (any) */
static int strength[2] = { 100, 100 };   /* p1_rumble, p2_rumble: percent of the game's rumble, 0 = off (P230) */

/* "0".."100", an optional "%", or off/on: the percent, else -1. */
static int percent(const char *v) {
    char *end;
    long n;
    if (!SDL_strcasecmp(v, "off")) return 0;
    if (!SDL_strcasecmp(v, "on")) return 100;
    n = strtol(v, &end, 10);
    if (end == v) return -1;
    if (*end == '%') end++;
    return *end || n < 0 || n > 100 ? -1 : (int)n;
}

int port_pad_sdl_set(const char *key, const char *value, char *err, size_t n) {
    Bind b[MAX_BIND];
    int p, c, a;
    if (key[0] != 'p' || (key[1] != '1' && key[1] != '2') || key[2] != '_') return 0;
    p = key[1] - '1';
    key += 3;
    if (!strcmp(key, "gamepad")) {
        snprintf(want[p], sizeof want[p], "%s", SDL_strcasecmp(value, "auto") ? value : "");
        return 1;
    }
    if (!strcmp(key, "rumble")) {
        int k = percent(value);
        if (k < 0) { snprintf(err, n, "rumble is a percent, 0 to 100"); return -1; }
        strength[p] = k;
        return 1;
    }
    c = !strncmp(key, "pad_", 4) ? PAD : !strncmp(key, "key_", 4) ? KEYS : -1;
    for (a = 0; c >= 0 && a < N_ACT && strcmp(key + 4, act[a].name); a++) {}
    if (c < 0 || a == N_ACT) { snprintf(err, n, "no such input setting"); return -1; }
    if (!parse(c, value, b, err, n)) return -1;
    memcpy(bind[c][p][a], b, sizeof b);
    chosen[c][p][a] = 1;
    bound = 0;
    return 1;
}

/* ---- gamepads and ports -------------------------------------------------------------------------------- */

enum { MAX_DEV = 8 };
static struct Dev { SDL_Gamepad *pad; SDL_JoystickID id; int fresh; } dev[MAX_DEV];
/* What drives each port now (dev index, -1 = vacant) and what last did, so a replugged gamepad gets its port back. */
static struct Port { int dev, used; SDL_GUID guid; char serial[64], path[256]; } port[2] = { { .dev = -1 }, { .dev = -1 } };
static SDL_AtomicInt changed;

static const char *str(const char *s) { return s ? s : ""; }

static int input_is(const char *mode) {
    const char *e = getenv("PORT_INPUT");
    return e && !strcmp(e, mode);
}

static bool SDLCALL watch(void *data, SDL_Event *e) {
    (void)data;
    if (e->type == SDL_EVENT_GAMEPAD_ADDED || e->type == SDL_EVENT_GAMEPAD_REMOVED || e->type == SDL_EVENT_JOYSTICK_ADDED)
        SDL_SetAtomicInt(&changed, 1);
    return true;
}

static void sdl_init(void) {
    static int up;
    const char *db = getenv("PORT_GAMEPAD_DB");
    if (up) return;
    up = 1;
    if (!SDL_InitSubSystem(SDL_INIT_GAMEPAD | SDL_INIT_EVENTS)) fprintf(stderr, "[pad] no gamepads: %s\n", SDL_GetError());
    if (db && *db) {
        int n = SDL_AddGamepadMappingsFromFile(db);
        if (n < 0) fprintf(stderr, "[pad] %s: %s\n", db, SDL_GetError());
        else fprintf(stderr, "[pad] %d gamepad mappings from %s\n", n, db);
    }
    SDL_AddEventWatch(watch, NULL);
    SDL_SetAtomicInt(&changed, 1);
}

/* May gamepad d drive port p (p1_gamepad / p2_gamepad)? 2 = named there, 1 = any gamepad may. */
static int allowed(int d, int p) {
    if (!want[p][0]) return 1;
    return SDL_strcasecmp(want[p], "none") && SDL_strcasestr(str(SDL_GetGamepadName(dev[d].pad)), want[p]) ? 2 : 0;
}

/* How surely gamepad d is the one that last drove port p: 3 serial number, 2 same model on the same connection,
   1 same model, 0 another one. */
static int same(int d, int p) {
    const char *serial = str(SDL_GetGamepadSerial(dev[d].pad)), *path = str(SDL_GetGamepadPath(dev[d].pad));
    SDL_GUID g = SDL_GetGamepadGUIDForID(dev[d].id);
    if (!port[p].used || memcmp(&g, &port[p].guid, sizeof g)) return 0;
    if (*serial && port[p].serial[0]) return strcmp(serial, port[p].serial) ? 0 : 3;
    return *path && !strcmp(path, port[p].path) ? 2 : 1;
}

static int on_port(int d) { return port[0].dev == d || port[1].dev == d; }

static void assign(int d, int p) {
    port[p].dev = d;
    port[p].used = 1;
    port[p].guid = SDL_GetGamepadGUIDForID(dev[d].id);
    snprintf(port[p].serial, sizeof port[p].serial, "%s", str(SDL_GetGamepadSerial(dev[d].pad)));
    snprintf(port[p].path, sizeof port[p].path, "%s", str(SDL_GetGamepadPath(dev[d].pad)));
    SDL_SetGamepadPlayerIndex(dev[d].pad, p);
    fprintf(stderr, "[pad] P%d: %s\n", p + 1, str(SDL_GetGamepadName(dev[d].pad)));
}

/* Gives gamepad d a vacant port: one that names it, else P1 before P2 (split: P2 before P1). */
static void seat(int d) {
    int level, i, p;
    for (level = 2; level > 0; level--)
        for (i = 0; i < 2; i++) {
            p = i ^ input_is("split");
            if (port[p].dev < 0 && allowed(d, p) == level) { assign(d, p); return; }
        }
}

/* After a device came or went: close the gone, open the new. A returning gamepad gets its port back, any other new one
   the first vacant port. A spare that was already there takes a vacant port only when it is pressed (below), so it does
   not grab the port of a gamepad that is about to be plugged back in. */
static void rescan(void) {
    static SDL_JoystickID told;
    SDL_JoystickID *ids;
    int i, k, d, p, score, count = 0;
    for (d = 0; d < MAX_DEV; d++)
        if (dev[d].pad && !SDL_GamepadConnected(dev[d].pad)) {
            for (p = 0; p < 2; p++)
                if (port[p].dev == d) { port[p].dev = -1; fprintf(stderr, "[pad] P%d: gamepad disconnected\n", p + 1); }
            SDL_CloseGamepad(dev[d].pad);
            dev[d].pad = NULL;
        }
    ids = SDL_GetJoysticks(&count);
    for (i = 0; ids && i < count; i++) {
        if (!SDL_IsGamepad(ids[i])) {
            char guid[33];
            if (ids[i] <= told) continue;
            told = ids[i];
            SDL_GUIDToString(SDL_GetJoystickGUIDForID(ids[i]), guid, sizeof guid);
            fprintf(stderr, "[pad] no mapping for \"%s\" (GUID %s): add its line to gamecontrollerdb.txt next to game.ini\n",
                    str(SDL_GetJoystickNameForID(ids[i])), guid);
            continue;
        }
        for (d = -1, k = 0; k < MAX_DEV; k++) {
            if (dev[k].pad && dev[k].id == ids[i]) break;
            if (!dev[k].pad && d < 0) d = k;
        }
        if (k < MAX_DEV || d < 0 || !(dev[d].pad = SDL_OpenGamepad(ids[i]))) continue;
        dev[d].id = ids[i];
        dev[d].fresh = 1;
    }
    SDL_free(ids);
    for (score = 3; score > 0; score--)
        for (d = 0; d < MAX_DEV; d++)
            for (p = 0; p < 2; p++)
                if (dev[d].pad && dev[d].fresh && !on_port(d) && port[p].dev < 0 && allowed(d, p) && same(d, p) == score) assign(d, p);
    for (k = 2; k > 0; k--)   /* gamepads named for a port first */
        for (d = 0; d < MAX_DEV; d++)
            if (dev[d].pad && dev[d].fresh && !on_port(d) && (k == 1 || allowed(d, 0) == 2 || allowed(d, 1) == 2)) seat(d);
    for (d = 0; d < MAX_DEV; d++) dev[d].fresh = 0;
}

static void spares(void) {
    int d, b;
    if (port[0].dev >= 0 && port[1].dev >= 0) return;
    for (d = 0; d < MAX_DEV; d++)
        for (b = 0; dev[d].pad && !on_port(d) && b < SDL_GAMEPAD_BUTTON_COUNT; b++)
            if (SDL_GetGamepadButton(dev[d].pad, (SDL_GamepadButton)b)) { seat(d); break; }
}

/* ---- reading ------------------------------------------------------------------------------------------- */

static unsigned char axis8(SDL_Gamepad *c, SDL_GamepadAxis a) {
    return (unsigned char)((SDL_GetGamepadAxis(c, a) + 32768) >> 8);
}

/* What player p holds on the gamepad c (class PAD) or the keyboard (KEYS, c NULL). *sticks: the left (1) and right (2)
   stick have directions bound here. */
static unsigned held(int class, int p, SDL_Gamepad *c, int *sticks) {
    const bool *ks = SDL_GetKeyboardState(NULL);
    unsigned m = 0;
    int a, i, on;
    for (a = 0; a < N_ACT; a++)
        for (i = 0; i < MAX_BIND; i++) {
            Bind b = bind[class][p][a][i];
            switch (b.kind) {
            case KEY: on = ks[b.code]; break;
            case BUTTON: on = SDL_GetGamepadButton(c, (SDL_GamepadButton)b.code); break;
            case AXIS_POS: on = SDL_GetGamepadAxis(c, (SDL_GamepadAxis)b.code) > AXIS_ON; break;
            case AXIS_NEG: on = SDL_GetGamepadAxis(c, (SDL_GamepadAxis)b.code) < -AXIS_ON; break;
            default: continue;
            }
            if (on) m |= act[a].mask;
            if (b.kind == AXIS_POS || b.kind == AXIS_NEG) {
                if (b.code == SDL_GAMEPAD_AXIS_LEFTX || b.code == SDL_GAMEPAD_AXIS_LEFTY) *sticks |= 1;
                if (b.code == SDL_GAMEPAD_AXIS_RIGHTX || b.code == SDL_GAMEPAD_AXIS_RIGHTY) *sticks |= 2;
            }
        }
    return m;
}

int port_pad_sdl_read(unsigned buttons[2], unsigned char axes[2][4]) {
    int p, sticks;
    sdl_init();
    fill_defaults();
    SDL_PumpEvents();
    memset(axes, 0x80, 8);
    buttons[0] = buttons[1] = 0;
    if (!input_is("keyboard")) {
        if (SDL_SetAtomicInt(&changed, 0)) rescan();
        spares();
        for (p = 0; p < 2; p++) {
            SDL_Gamepad *c = port[p].dev < 0 ? NULL : dev[port[p].dev].pad;
            if (!c) continue;
            sticks = 0;
            buttons[p] = held(PAD, p, c, &sticks);
            /* The game takes the lever from the left stick when the d-pad is idle (CS_IORead 0x13BCD0), with its own
               eight-way table and dead zone (lever_analog_to_digital), so a stick not bound here goes through as it is. */
            if (!(sticks & 2)) { axes[p][0] = axis8(c, SDL_GAMEPAD_AXIS_RIGHTX); axes[p][1] = axis8(c, SDL_GAMEPAD_AXIS_RIGHTY); }
            if (!(sticks & 1)) { axes[p][2] = axis8(c, SDL_GAMEPAD_AXIS_LEFTX); axes[p][3] = axis8(c, SDL_GAMEPAD_AXIS_LEFTY); }
        }
    }
    if (!input_is("gamepad"))
        for (p = 0; p < 2; p++) buttons[p] |= held(KEYS, p, NULL, &sticks);
    for (p = 0; p < 2; p++) {   /* opposite directions cancel: a PS2 d-pad cannot press both */
        if ((buttons[p] & 0xA0) == 0xA0) buttons[p] &= ~0xA0u;
        if ((buttons[p] & 0x50) == 0x50) buttons[p] &= ~0x50u;
    }
    return 0;
}

/* ---- the launcher's gamepad page (--pads) ---------------------------------------------------------------- */

enum { N_IN = SDL_GAMEPAD_BUTTON_COUNT + 2 * SDL_GAMEPAD_AXIS_COUNT };   /* buttons, then each axis's + and - */
static struct Watched { SDL_JoystickID id; SDL_Gamepad *pad; char on[N_IN]; } watched[MAX_DEV];

static int input_on(SDL_Gamepad *c, int i) {
    int v;
    if (i < SDL_GAMEPAD_BUTTON_COUNT) return SDL_GetGamepadButton(c, (SDL_GamepadButton)i);
    i -= SDL_GAMEPAD_BUTTON_COUNT;
    v = SDL_GetGamepadAxis(c, (SDL_GamepadAxis)(i / 2));
    return i & 1 ? v < -AXIS_ON : v > AXIS_ON;
}

static void input_name(int i, char *out, size_t n) {
    int a = (i - SDL_GAMEPAD_BUTTON_COUNT) / 2, trigger = a == SDL_GAMEPAD_AXIS_LEFT_TRIGGER || a == SDL_GAMEPAD_AXIS_RIGHT_TRIGGER;
    if (i < SDL_GAMEPAD_BUTTON_COUNT) snprintf(out, n, "press\t%s", str(SDL_GetGamepadStringForButton((SDL_GamepadButton)i)));
    else snprintf(out, n, "press\t%s%s", str(SDL_GetGamepadStringForAxis((SDL_GamepadAxis)a)), trigger ? "" : (i - SDL_GAMEPAD_BUTTON_COUNT) & 1 ? "-" : "+");
}

int port_pad_sdl_watch(char *out, size_t n) {
    static SDL_JoystickID seen[MAX_DEV];
    static int seen_n = -1;
    SDL_JoystickID *ids;
    int count = 0, i, k, d;
    sdl_init();
    SDL_PumpEvents();
    SDL_UpdateGamepads();
    ids = SDL_GetJoysticks(&count);
    if (count > MAX_DEV) count = MAX_DEV;
    if (count != seen_n || (count && memcmp(ids, seen, (size_t)count * sizeof *ids))) {
        size_t len = (size_t)snprintf(out, n, "pads");
        for (d = 0; d < MAX_DEV; d++) {
            for (i = 0; i < count && ids[i] != watched[d].id; i++) {}
            if (watched[d].pad && i == count) { SDL_CloseGamepad(watched[d].pad); memset(&watched[d], 0, sizeof watched[d]); }
        }
        for (i = 0; i < count; i++) {
            int known = SDL_IsGamepad(ids[i]);
            if (len < n) len += (size_t)snprintf(out + len, n - len, "\t%s%s", known ? "" : "?", str(known ? SDL_GetGamepadNameForID(ids[i]) : SDL_GetJoystickNameForID(ids[i])));
            for (d = 0; d < MAX_DEV && watched[d].id != ids[i]; d++) {}
            if (!known || d < MAX_DEV) continue;
            for (d = 0; d < MAX_DEV && watched[d].pad; d++) {}
            if (d == MAX_DEV || !(watched[d].pad = SDL_OpenGamepad(ids[i]))) continue;
            watched[d].id = ids[i];
            for (k = 0; k < N_IN; k++) watched[d].on[k] = (char)input_on(watched[d].pad, k);   /* held already: not a press */
        }
        if (count) memcpy(seen, ids, (size_t)count * sizeof *ids);
        seen_n = count;
        SDL_free(ids);
        return 1;
    }
    SDL_free(ids);
    for (d = 0; d < MAX_DEV; d++)
        for (k = 0; k < N_IN && watched[d].pad; k++) {
            int on = input_on(watched[d].pad, k), was = watched[d].on[k];
            watched[d].on[k] = (char)on;
            if (on && !was) { input_name(k, out, n); return 1; }
        }
    return 0;
}

/* The launcher's lines: "rumble <player> <percent>" (its Test buttons, P230) asks the main loop (below) to shake that
   player's gamepad for half a second. The launcher closing stdin ends the process. */
static SDL_AtomicInt test_req[2];   /* per player: percent + 1, 0 = none */
static int SDLCALL stdin_closed(void *unused) {
    char line[64], *end;
    long p;
    int n;
    (void)unused;
    while (fgets(line, sizeof line, stdin)) {
        line[strcspn(line, "\r\n")] = 0;
        if (strncmp(line, "rumble ", 7)) continue;
        p = strtol(line + 7, &end, 10);
        if ((p != 1 && p != 2) || *end != ' ' || (n = percent(end + 1)) < 0) continue;
        SDL_SetAtomicInt(&test_req[p - 1], n + 1);
    }
    _Exit(0);
}

/* Shakes the gamepad on port p as the game would seat it (rescan: first gamepad P1, p1_gamepad / p2_gamepad, split),
   and says which: "rumbled<TAB>player<TAB>percent<TAB>name", an empty name when the port has none. */
static void test_rumble(int p, int k, char *out, size_t n) {
    int d = port[p].dev;
    Uint16 v = (Uint16)(0xFFFF * k / 100);
    if (d >= 0) SDL_RumbleGamepad(dev[d].pad, v, v, 500);
    snprintf(out, n, "rumbled\t%d\t%d\t%s", p + 1, k, d >= 0 ? str(SDL_GetGamepadName(dev[d].pad)) : "");
}

void port_pad_sdl_watch_run(void) {
    char line[1024];
#ifdef __APPLE__
    /* Apple's gamepad framework needs the app event loop. The launcher's bundle would make this process a second app in
       the Dock: [[NSApplication sharedApplication] setActivationPolicy: accessory] (libobjc and AppKit come with SDL). */
    void *(*cls)(const char *) = (void *(*)(const char *))dlsym(RTLD_DEFAULT, "objc_getClass");
    void *(*sel)(const char *) = (void *(*)(const char *))dlsym(RTLD_DEFAULT, "sel_registerName");
    void *send = dlsym(RTLD_DEFAULT, "objc_msgSend"), *app = cls && sel ? cls("NSApplication") : NULL;
    if (app && send) {
        app = ((void *(*)(void *, void *))send)(app, sel("sharedApplication"));
        ((signed char (*)(void *, void *, long))send)(app, sel("setActivationPolicy:"), 1);
    }
#endif
    SDL_SetHint(SDL_HINT_MAC_BACKGROUND_APP, "1");
    SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS, "1");   /* the launcher has the focus */
    SDL_InitSubSystem(SDL_INIT_VIDEO);   /* for its event loop; gamepads mostly work without */
    SDL_DetachThread(SDL_CreateThread(stdin_closed, "stdin", NULL));
    for (;;) {
        int req, p;
        while (port_pad_sdl_watch(line, sizeof line)) { puts(line); fflush(stdout); }
        if (SDL_SetAtomicInt(&changed, 0)) rescan();   /* the ports as the game would give them, for Test */
        for (p = 0; p < 2; p++)
            if ((req = SDL_SetAtomicInt(&test_req[p], 0))) { test_rumble(p, req - 1, line, sizeof line); puts(line); fflush(stdout); }
        SDL_FlushEvents(SDL_EVENT_FIRST, SDL_EVENT_LAST);
        SDL_Delay(8);
    }
}

/* Window close or F12: quit now. Escape asks first (wasm_host_hal.c pump_events). */
int port_pad_sdl_quit(void) {
    return SDL_HasEvent(SDL_EVENT_QUIT) || SDL_HasEvent(SDL_EVENT_WINDOW_CLOSE_REQUESTED) ||
           SDL_GetKeyboardState(NULL)[SDL_SCANCODE_F12];
}

/* small_on: the small motor on/off; large: 0..255 (scePadSetActDirect data[0], data[1]); both scaled by the port's p<n>_rumble. */
int port_pad_sdl_rumble(int p, int small_on, int large) {
    int d = port[p & 1].dev, k = strength[p & 1];
    if (d >= 0) {
        Uint16 lo = (Uint16)(large * 257 * k / 100), hi = (Uint16)(small_on ? 0xFFFF * k / 100 : 0);
        /* The game sends the off itself (src/vib.c Vib_execute); its longest rumble is 80 frames, so the duration
           is only a backstop for a run that stops sending (P230). */
        return SDL_RumbleGamepad(dev[d].pad, lo, hi, (lo || hi) ? 3000 : 0) ? 1 : 0;
    }
    return 0;
}
#else
int port_pad_sdl_read(unsigned buttons[2], unsigned char axes[2][4]) {
    buttons[0] = buttons[1] = 0;
    memset(axes, 0x80, 8);
    return -1;
}
int port_pad_sdl_set(const char *key, const char *value, char *err, size_t n) { (void)key; (void)value; (void)err; (void)n; return 0; }
int port_pad_sdl_watch(char *out, size_t n) { (void)out; (void)n; return 0; }
void port_pad_sdl_watch_run(void) {}
int port_pad_sdl_quit(void) { return 0; }
int port_pad_sdl_rumble(int port, int small_on, int large) { (void)port; (void)small_on; (void)large; return 0; }
#endif
