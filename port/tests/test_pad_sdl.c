/* P100: shims/host_pad_sdl.c with SDL virtual gamepads and a poked keyboard state (no hardware, no window): every
   default binding, the P68 fight script played on devices, remapping, the left stick as the lever, port assignment,
   unplug and replug, PORT_INPUT. Real devices are kept out by the joystick driver hints. The bindings last for the
   process, so each setup runs as its own process: main runs itself once per case. Run from port/. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port_pad_sdl.h"
#include "port_padscript.h"
#include "port_pad.h"

#ifndef PORT_HAVE_SDL
int main(void) { puts("test_pad_sdl: skipped (no SDL3)"); return 0; }
#else
#include <SDL3/SDL.h>

static int fails;
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s\n", __LINE__, #c); fails++; } } while (0)

typedef struct { SDL_JoystickID id; SDL_Joystick *j; } Pad;
static Pad plug(const char *name, int product) {
    SDL_VirtualJoystickDesc d;
    Pad p;
    SDL_INIT_INTERFACE(&d);
    d.type = SDL_JOYSTICK_TYPE_GAMEPAD; d.vendor_id = 0x1234; d.product_id = (Uint16)product; d.name = name;
    d.naxes = SDL_GAMEPAD_AXIS_COUNT; d.nbuttons = 15; d.button_mask = 0x7FFF; d.axis_mask = 0x3F;
    p.id = SDL_AttachVirtualJoystick(&d);
    p.j = SDL_OpenJoystick(p.id);
    if (!p.j) { printf("FAIL virtual joystick: %s\n", SDL_GetError()); exit(1); }
    SDL_SetJoystickVirtualAxis(p.j, SDL_GAMEPAD_AXIS_LEFT_TRIGGER, -32768);
    SDL_SetJoystickVirtualAxis(p.j, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER, -32768);
    return p;
}
static void unplug(Pad *p) { SDL_CloseJoystick(p->j); SDL_DetachVirtualJoystick(p->id); }
static void press(Pad p, SDL_GamepadButton b, bool on) { SDL_SetJoystickVirtualButton(p.j, b, on); }
static void axis(Pad p, SDL_GamepadAxis a, int v) { SDL_SetJoystickVirtualAxis(p.j, a, (Sint16)v); }
static void key(SDL_Scancode k, bool on) { ((bool *)SDL_GetKeyboardState(NULL))[k] = on; }

static unsigned b[2];
static unsigned char ax[2][4];
static void rd(void) { CHECK(port_pad_sdl_read(b, ax) == 0); SDL_FlushEvents(SDL_EVENT_FIRST, SDL_EVENT_LAST); }
static int is(unsigned p1, unsigned p2) { rd(); if (b[0] != p1 || b[1] != p2) printf("  got %04x %04x, want %04x %04x\n", b[0], b[1], p1, p2); return b[0] == p1 && b[1] == p2; }
static int set(const char *k, const char *v) { char err[128] = ""; int r = port_pad_sdl_set(k, v, err, sizeof err); return r < 0 && !*err ? -2 : r; }

/* device inputs for each of the 16 pad bits, spelled out here apart from the table under test; -1 LT, -2 RT */
static const int pad_of[16] = { SDL_GAMEPAD_BUTTON_BACK, SDL_GAMEPAD_BUTTON_LEFT_STICK, SDL_GAMEPAD_BUTTON_RIGHT_STICK,
    SDL_GAMEPAD_BUTTON_START, SDL_GAMEPAD_BUTTON_DPAD_UP, SDL_GAMEPAD_BUTTON_DPAD_RIGHT, SDL_GAMEPAD_BUTTON_DPAD_DOWN,
    SDL_GAMEPAD_BUTTON_DPAD_LEFT, -1, -2, SDL_GAMEPAD_BUTTON_LEFT_SHOULDER, SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER,
    SDL_GAMEPAD_BUTTON_NORTH, SDL_GAMEPAD_BUTTON_EAST, SDL_GAMEPAD_BUTTON_SOUTH, SDL_GAMEPAD_BUTTON_WEST };
static const int key_of[2][16] = {
    { SDL_SCANCODE_RSHIFT, 0, 0, SDL_SCANCODE_RETURN, SDL_SCANCODE_W, SDL_SCANCODE_D, SDL_SCANCODE_S, SDL_SCANCODE_A,
      SDL_SCANCODE_SEMICOLON, SDL_SCANCODE_L, SDL_SCANCODE_P, SDL_SCANCODE_O, SDL_SCANCODE_I, SDL_SCANCODE_K, SDL_SCANCODE_J, SDL_SCANCODE_U },
    { SDL_SCANCODE_KP_PERIOD, 0, 0, SDL_SCANCODE_KP_0, SDL_SCANCODE_UP, SDL_SCANCODE_RIGHT, SDL_SCANCODE_DOWN, SDL_SCANCODE_LEFT,
      SDL_SCANCODE_KP_ENTER, SDL_SCANCODE_KP_3, SDL_SCANCODE_KP_PLUS, SDL_SCANCODE_KP_6, SDL_SCANCODE_KP_5, SDL_SCANCODE_KP_2,
      SDL_SCANCODE_KP_1, SDL_SCANCODE_KP_4 } };

static void hold_pad(Pad p, unsigned mask) {
    int i;
    for (i = 0; i < 16; i++) {
        if (pad_of[i] >= 0) press(p, (SDL_GamepadButton)pad_of[i], mask >> i & 1);
        else axis(p, pad_of[i] == -1 ? SDL_GAMEPAD_AXIS_LEFT_TRIGGER : SDL_GAMEPAD_AXIS_RIGHT_TRIGGER, mask >> i & 1 ? 32767 : -32768);
    }
}
static void hold_keys(int pl, unsigned mask) {
    int i;
    for (i = 0; i < 16; i++) if (key_of[pl][i]) key((SDL_Scancode)key_of[pl][i], mask >> i & 1);
}

static void case_defaults(void) {
    Pad x = plug("Xbox Test", 1), y = plug("DualSense Test", 2);
    static char script[65536];
    FILE *f = fopen("tests/pads/p68_fight.pad", "r");
    unsigned flip, want[2], pressed = 0;
    int i, mode;
    for (i = 0; i < 16; i++) {
        hold_pad(x, 1u << i); CHECK(is(1u << i, 0)); hold_pad(x, 0);
        hold_pad(y, 1u << i); CHECK(is(0, 1u << i)); hold_pad(y, 0);
        for (mode = 0; mode < 2; mode++)
            if (key_of[mode][i]) { hold_keys(mode, 1u << i); CHECK(is(mode ? 0 : 1u << i, mode ? 1u << i : 0)); hold_keys(mode, 0); }
    }
    CHECK(is(0, 0));
    /* The fight script on devices gives the script's words every flip: two gamepads, keyboard + gamepad, keyboard */
    CHECK(f != NULL);
    if (f) { script[fread(script, 1, sizeof script - 1, f)] = 0; fclose(f); }
    for (mode = 0; mode < 3; mode++) {
        int bad = 0;
        for (flip = 1; flip <= 2600; flip++) {
            port_pad_script_held(script, flip, want);
            if (mode == 0) hold_pad(x, want[0]); else hold_keys(0, want[0]);
            if (mode < 2) hold_pad(y, want[1]); else hold_keys(1, want[1]);
            rd();
            bad += b[0] != want[0] || b[1] != want[1];
            pressed |= want[0] | want[1];
        }
        CHECK(!bad);
        hold_keys(0, 0); hold_keys(1, 0); hold_pad(x, 0); hold_pad(y, 0);
    }
    CHECK(pressed);
}

/* the left stick reaches the game's lever bits through the pad decoder; a small drift does not */
static void case_stick(void) {
    static const struct { int x, y; unsigned lever; } at[] = { { 0, -32768, FLPAD_UP }, { 0, 32767, FLPAD_DOWN },
        { -32768, 0, FLPAD_LEFT }, { 32767, 0, FLPAD_RIGHT }, { 23170, 23170, FLPAD_RIGHT | FLPAD_DOWN },
        { -23170, 23170, FLPAD_LEFT | FLPAD_DOWN }, { -23170, -23170, FLPAD_LEFT | FLPAD_UP },
        { 23170, -23170, FLPAD_RIGHT | FLPAD_UP }, { 4000, -4000, 0 }, { 0, 0, 0 } };
    Pad p[2] = { plug("A", 1), plug("B", 2) };
    unsigned i, k;
    mlPADInitialize();
    for (i = 0; i < 20; i++) mlPADGetALL();
    for (k = 0; k < 2; k++)
        for (i = 0; i < sizeof at / sizeof *at; i++) {
            axis(p[k], SDL_GAMEPAD_AXIS_LEFTX, at[i].x); axis(p[k], SDL_GAMEPAD_AXIS_LEFTY, at[i].y);
            mlPADGetALL();
            CHECK((flpad_root[k].sw >> 16 & 0xF) == at[i].lever && (flpad_root[k].sw & 0xFFFF) == 0 && flpad_root[!k].sw == 0);
        }
}

static void case_remap(void) {
    Pad x, y;
    CHECK(set("disc", "x") == 0 && set("input", "both") == 0);
    CHECK(set("p1_pad_lp", "y") == 1);                       /* y's default (MP) gives way for P1 only */
    CHECK(set("p1_pad_mp", "leftshoulder | paddle1") == 1);
    CHECK(set("p2_pad_hk", "RightShoulder|rightx+") == 1);
    CHECK(set("p2_pad_up", "dpup | lefty-") == 1);
    CHECK(set("p2_pad_kkk", "none") == 1);
    CHECK(set("p1_key_lp", "Keypad 4") == 1 && set("p1_key_start", "Keypad Enter | Space") == 1);   /* Keypad 4 leaves P2's LP */
    CHECK(set("p1_key_lplk", "V") == 1 && set("p2_key_hphk", "left alt") == 1 && set("p2_pad_mpmk", "leftstick") == 1);
    CHECK(set("p1_pad_hp", "nosuch") == -1 && set("p1_pad_hp", "leftx") == -1 && set("p1_pad_hp", "") == -1 &&
          set("p1_pad_hp", "a|") == -1 && set("p1_pad_hp", "a|b|x|y|back") == -1);
    CHECK(set("p1_key_lk", "Escape") == -1 && set("p1_key_lk", "F11") == -1 && set("p1_pad_jab", "a") == -1 && set("p2_foo", "a") == -1);
    x = plug("A", 1); y = plug("B", 2);
    press(x, SDL_GAMEPAD_BUTTON_NORTH, 1); press(y, SDL_GAMEPAD_BUTTON_NORTH, 1); CHECK(is(0x8000, 0x1000));
    press(x, SDL_GAMEPAD_BUTTON_NORTH, 0); press(y, SDL_GAMEPAD_BUTTON_NORTH, 0);
    press(x, SDL_GAMEPAD_BUTTON_LEFT_SHOULDER, 1); CHECK(is(0x1000, 0)); press(x, SDL_GAMEPAD_BUTTON_LEFT_SHOULDER, 0);
    press(x, SDL_GAMEPAD_BUTTON_WEST, 1); CHECK(is(0, 0)); press(x, SDL_GAMEPAD_BUTTON_WEST, 0);
    press(x, SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER, 1); CHECK(is(0x800, 0)); press(x, SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER, 0);   /* refused: default kept */
    press(y, SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER, 1); CHECK(is(0, 0x200)); press(y, SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER, 0);
    axis(y, SDL_GAMEPAD_AXIS_LEFT_TRIGGER, 32767); axis(y, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER, 32767); CHECK(is(0, 0));
    /* a stick with bound directions is not passed on as a stick too */
    axis(y, SDL_GAMEPAD_AXIS_RIGHTX, 32767); axis(y, SDL_GAMEPAD_AXIS_LEFTY, -32768); CHECK(is(0, 0x210));
    CHECK(ax[1][0] == 0x80 && ax[1][1] == 0x80 && ax[1][2] == 0x80 && ax[1][3] == 0x80);
    axis(y, SDL_GAMEPAD_AXIS_RIGHTX, 0); axis(y, SDL_GAMEPAD_AXIS_LEFTY, 0);
    key(SDL_SCANCODE_KP_4, 1); CHECK(is(0x8000, 0)); key(SDL_SCANCODE_KP_4, 0);
    key(SDL_SCANCODE_U, 1); CHECK(is(0, 0)); key(SDL_SCANCODE_U, 0);
    /* one input for two buttons */
    key(SDL_SCANCODE_V, 1); key(SDL_SCANCODE_LALT, 1); CHECK(is(0xC000, 0xA00)); key(SDL_SCANCODE_V, 0); key(SDL_SCANCODE_LALT, 0);
    press(y, SDL_GAMEPAD_BUTTON_LEFT_STICK, 1); CHECK(is(0, 0x3000)); press(y, SDL_GAMEPAD_BUTTON_LEFT_STICK, 0);
    /* opposite directions cancel, the other axis stays */
    key(SDL_SCANCODE_A, 1); key(SDL_SCANCODE_D, 1); key(SDL_SCANCODE_S, 1); CHECK(is(0x40, 0));
    key(SDL_SCANCODE_W, 1); CHECK(is(0, 0)); key(SDL_SCANCODE_D, 0); key(SDL_SCANCODE_S, 0); CHECK(is(0x90, 0));
    key(SDL_SCANCODE_A, 0); key(SDL_SCANCODE_W, 0);
    key(SDL_SCANCODE_SPACE, 1); CHECK(is(0x8, 0)); key(SDL_SCANCODE_SPACE, 0);
    key(SDL_SCANCODE_KP_ENTER, 1); CHECK(is(0x8, 0)); key(SDL_SCANCODE_KP_ENTER, 0);
}

#define SOUTH(p, on) press(p, SDL_GAMEPAD_BUTTON_SOUTH, on)
static void case_hotplug(void) {
    Pad x, y, z;
    CHECK(is(0, 0));                                                   /* nothing connected */
    x = plug("X", 1); SOUTH(x, 1); CHECK(is(0x4000, 0));               /* first comes to P1, second to P2 */
    y = plug("Y", 2); SOUTH(y, 1); CHECK(is(0x4000, 0x4000));
    unplug(&x); CHECK(is(0, 0x4000));                                  /* held button lets go, P2 stays P2 */
    x = plug("X", 1); SOUTH(x, 1); CHECK(is(0x4000, 0x4000));          /* back on P1 */
    SOUTH(y, 0);
    unplug(&x); unplug(&y); CHECK(is(0, 0));                           /* both gone, back in the other order */
    y = plug("Y", 2); SOUTH(y, 1); CHECK(is(0, 0x4000));
    x = plug("X", 1); SOUTH(x, 1); CHECK(is(0x4000, 0x4000));
    z = plug("Z", 3); SOUTH(z, 1); press(z, SDL_GAMEPAD_BUTTON_EAST, 1); CHECK(is(0x4000, 0x4000));   /* a third is spare */
    SOUTH(z, 0); press(z, SDL_GAMEPAD_BUTTON_EAST, 0); CHECK(is(0x4000, 0x4000));
    unplug(&x); CHECK(is(0, 0x4000)); CHECK(is(0, 0x4000));            /* an idle spare leaves P1 free for x */
    x = plug("X", 1); SOUTH(x, 1); CHECK(is(0x4000, 0x4000));
    unplug(&x); CHECK(is(0, 0x4000));
    press(z, SDL_GAMEPAD_BUTTON_EAST, 1); CHECK(is(0x2000, 0x4000));   /* pressed, it takes over */
    unplug(&z); CHECK(is(0, 0x4000));
    z = plug("W", 4); SOUTH(z, 1); CHECK(is(0x4000, 0x4000));          /* another model replaces it at once */
    unplug(&z); unplug(&y); CHECK(is(0, 0));
    x = plug("Same", 5); y = plug("Same", 5); CHECK(is(0, 0));         /* two of one model: both play, apart */
    SOUTH(x, 1); rd(); CHECK(b[0] + b[1] == 0x4000); SOUTH(y, 1); CHECK(is(0x4000, 0x4000));
}

static void case_named(void) {
    Pad x, y, z;
    CHECK(set("p1_gamepad", "dualsense") == 1 && set("p2_gamepad", "auto") == 1);
    x = plug("Xbox Test", 1); y = plug("Sony DualSense", 2); z = plug("Other", 3);
    SOUTH(x, 1); press(y, SDL_GAMEPAD_BUTTON_EAST, 1); CHECK(is(0x2000, 0x4000));
    unplug(&y); press(z, SDL_GAMEPAD_BUTTON_EAST, 1); CHECK(is(0, 0x4000));   /* P1 waits for a DualSense */
    CHECK(set("p1_gamepad", "none") == 1);
    y = plug("Sony DualSense", 2); press(y, SDL_GAMEPAD_BUTTON_EAST, 1); CHECK(is(0, 0x4000));
}

static void case_input(const char *mode) {
    Pad x = plug("X", 1);
    SOUTH(x, 1); key(SDL_SCANCODE_K, 1);
    if (!strcmp(mode, "both")) CHECK(is(0x6000, 0));
    if (!strcmp(mode, "gamepad")) CHECK(is(0x4000, 0));
    if (!strcmp(mode, "keyboard")) CHECK(is(0x2000, 0));
    if (!strcmp(mode, "split")) { CHECK(is(0x2000, 0x4000)); unplug(&x); CHECK(is(0x2000, 0)); x = plug("X", 1); SOUTH(x, 1); CHECK(is(0x2000, 0x4000)); }
}

/* The launcher's gamepad page: connected gamepads and each press, once, with the names game.ini takes. */
static int says(const char *want) {
    char s[256] = "";
    port_pad_sdl_watch(s, sizeof s);
    if (strcmp(s, want)) printf("  got \"%s\", want \"%s\"\n", s, want);
    return !strcmp(s, want);
}
static void case_watch(void) {
    Pad x, y;
    CHECK(says("pads") && says(""));
    x = plug("X", 1); CHECK(says("pads\tX") && says(""));
    SOUTH(x, 1); CHECK(says("press\ta") && says("")); SOUTH(x, 0); CHECK(says(""));
    y = plug("Y", 2); CHECK(says("pads\tX\tY") && says(""));
    axis(y, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER, 32767); CHECK(says("press\trighttrigger") && says(""));
    axis(y, SDL_GAMEPAD_AXIS_RIGHTX, -32768); CHECK(says("press\trightx-") && says(""));
    axis(x, SDL_GAMEPAD_AXIS_LEFTY, 32767); CHECK(says("press\tlefty+") && says(""));
    unplug(&x); CHECK(says("pads\tY") && says(""));
    press(y, SDL_GAMEPAD_BUTTON_DPAD_UP, 1); CHECK(says("press\tdpup") && says(""));
}

/* A joystick SDL has no mapping for plays with a line from gamecontrollerdb.txt (PORT_GAMEPAD_DB). */
static void case_db(void) {
    SDL_VirtualJoystickDesc d;
    SDL_JoystickID id;
    SDL_Joystick *j;
    char guid[33];
    FILE *f = fopen("build/test_pad_db.txt", "w");
    SDL_INIT_INTERFACE(&d);
    d.type = SDL_JOYSTICK_TYPE_UNKNOWN; d.vendor_id = 0x4321; d.product_id = 9; d.name = "Old Stick"; d.nbuttons = 4; d.naxes = 2;
    id = SDL_AttachVirtualJoystick(&d);
    CHECK(id && !SDL_IsGamepad(id) && f);
    if (!f) return;
    SDL_GUIDToString(SDL_GetJoystickGUIDForID(id), guid, sizeof guid);
    fprintf(f, "%s,Old Stick,a:b3,leftx:a0,lefty:a1,platform:%s,\n", guid, SDL_GetPlatform());
    fclose(f);
    setenv("PORT_GAMEPAD_DB", "build/test_pad_db.txt", 1);
    rd();
    j = SDL_OpenJoystick(id);
    SDL_SetJoystickVirtualButton(j, 3, true); CHECK(is(0x4000, 0));
    remove("build/test_pad_db.txt");
}

/* P230: p<n>_rumble scales both motors of the game's rumble (port_pad_sdl_rumble). */
static Uint16 got_lo, got_hi;
static int got_n;
static bool SDLCALL on_rumble(void *u, Uint16 lo, Uint16 hi) { (void)u; got_lo = lo; got_hi = hi; got_n++; return true; }
static void case_rumble(void) {
    SDL_VirtualJoystickDesc d;
    SDL_JoystickID id;
    SDL_INIT_INTERFACE(&d);
    d.type = SDL_JOYSTICK_TYPE_GAMEPAD; d.vendor_id = 0x1234; d.product_id = 7; d.name = "Shaker";
    d.naxes = SDL_GAMEPAD_AXIS_COUNT; d.nbuttons = 15; d.button_mask = 0x7FFF; d.axis_mask = 0x3F;
    d.Rumble = on_rumble;
    id = SDL_AttachVirtualJoystick(&d);
    CHECK(id != 0);
    CHECK(set("p1_rumble", "101") == -1 && set("p1_rumble", "x") == -1 && set("p1_rumble", "-1") == -1);
    CHECK(set("p2_rumble", "75%") == 1 && set("p2_rumble", "on") == 1);
    rd();   /* the gamepad takes port 1 */
    CHECK(port_pad_sdl_rumble(0, 1, 255) == 1 && got_lo == 0xFFFF && got_hi == 0xFFFF);   /* default 100 */
    CHECK(set("p1_rumble", "50") == 1);
    CHECK(port_pad_sdl_rumble(0, 1, 255) == 1 && got_lo == 0x7FFF && got_hi == 0x7FFF);
    CHECK(port_pad_sdl_rumble(0, 0, 128) == 1 && got_lo == 128 * 257 / 2 && got_hi == 0);
    CHECK(set("p1_rumble", "off") == 1);
    got_lo = got_hi = 1;
    CHECK(port_pad_sdl_rumble(0, 1, 255) == 1 && got_lo == 0 && got_hi == 0);
    CHECK(port_pad_sdl_rumble(1, 1, 255) == 0);   /* port 2 has no gamepad */
    CHECK(got_n >= 3);
}

int main(int argc, char **argv) {
    static const char *cases[] = { "defaults", "stick", "remap", "hotplug", "named", "watch", "db", "rumble", "both", "keyboard", "gamepad", "split" };
    unsigned i;
    if (argc < 2) {
        for (i = 0; i < sizeof cases / sizeof *cases; i++) {
            char cmd[1200];
            snprintf(cmd, sizeof cmd, "'%s' %s 2>build/test_pad_sdl.log", argv[0], cases[i]);
            if (system(cmd)) { printf("test_pad_sdl: case %s FAILED\n", cases[i]); fails++; }
        }
        if (!fails) puts("test_pad_sdl: OK");
        return fails != 0;
    }
    SDL_SetHint(SDL_HINT_JOYSTICK_HIDAPI, "0"); SDL_SetHint(SDL_HINT_JOYSTICK_MFI, "0"); SDL_SetHint(SDL_HINT_JOYSTICK_IOKIT, "0");
    setenv("PORT_INPUT", "both", 1);
    unsetenv("PORT_GAMEPAD_DB");
    if (!SDL_Init(SDL_INIT_GAMEPAD)) { printf("FAIL SDL_Init: %s\n", SDL_GetError()); return 1; }
    if (!strcmp(argv[1], "defaults")) case_defaults();
    else if (!strcmp(argv[1], "stick")) case_stick();
    else if (!strcmp(argv[1], "remap")) case_remap();
    else if (!strcmp(argv[1], "hotplug")) case_hotplug();
    else if (!strcmp(argv[1], "named")) case_named();
    else if (!strcmp(argv[1], "watch")) case_watch();
    else if (!strcmp(argv[1], "db")) case_db();
    else if (!strcmp(argv[1], "rumble")) case_rumble();
    else { setenv("PORT_INPUT", argv[1], 1); case_input(argv[1]); }
    return fails != 0;
}
#endif
