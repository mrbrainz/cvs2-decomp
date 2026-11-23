/* Input: libpad surface fed from SDL3 gamepads + keyboard (when built with PORT_HAVE_SDL).
   flib's decode layer (tarPADInit/tarPADRead/PADRead_for_PS2 -> tarpad_root) is in host_paddec.c and
   reads through these scePad* calls; tarPADRead polls via port_pad_poll first. */
#include <string.h>
#include <stdlib.h>
#include "port_host.h"
#include "port_pad.h"
#include "port_plugin.h"
#ifdef PORT_HAVE_SDL
#include <SDL3/SDL.h>
#endif

enum { B_SELECT = 0x1, B_L3 = 0x2, B_R3 = 0x4, B_START = 0x8, B_UP = 0x10, B_RIGHT = 0x20, B_DOWN = 0x40,
       B_LEFT = 0x80, B_L2 = 0x100, B_R2 = 0x200, B_L1 = 0x400, B_R1 = 0x800, B_TRI = 0x1000,
       B_CIRCLE = 0x2000, B_CROSS = 0x4000, B_SQUARE = 0x8000 };

static unsigned pad_buttons[2], pad_override[2];
static unsigned char pad_axes[2][4] = { { 0x80, 0x80, 0x80, 0x80 }, { 0x80, 0x80, 0x80, 0x80 } };

#ifdef PORT_HAVE_SDL
static SDL_Gamepad *ctl[2];
static int sdl_up;

static void sdl_init(void) {
    int i, n = 0;
    if (sdl_up) return;
    sdl_up = 1;
    SDL_InitSubSystem(SDL_INIT_GAMEPAD | SDL_INIT_EVENTS);
    {
        int count = 0;
        SDL_JoystickID *ids = SDL_GetGamepads(&count);
        for (i = 0; ids && i < count && n < 2; i++)
            if ((ctl[n] = SDL_OpenGamepad(ids[i])) != NULL) n++;
        SDL_free(ids);
    }
}

static unsigned char axis8(SDL_Gamepad *c, SDL_GamepadAxis a) {
    return (unsigned char)((SDL_GetGamepadAxis(c, a) + 32768) >> 8);
}

static unsigned read_ctl(int p) {
    static const struct { SDL_GamepadButton b; unsigned m; } map[] = {
        { SDL_GAMEPAD_BUTTON_BACK, B_SELECT }, { SDL_GAMEPAD_BUTTON_LEFT_STICK, B_L3 },
        { SDL_GAMEPAD_BUTTON_RIGHT_STICK, B_R3 }, { SDL_GAMEPAD_BUTTON_START, B_START },
        { SDL_GAMEPAD_BUTTON_DPAD_UP, B_UP }, { SDL_GAMEPAD_BUTTON_DPAD_RIGHT, B_RIGHT },
        { SDL_GAMEPAD_BUTTON_DPAD_DOWN, B_DOWN }, { SDL_GAMEPAD_BUTTON_DPAD_LEFT, B_LEFT },
        { SDL_GAMEPAD_BUTTON_LEFT_SHOULDER, B_L1 }, { SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER, B_R1 },
        { SDL_GAMEPAD_BUTTON_NORTH, B_TRI }, { SDL_GAMEPAD_BUTTON_EAST, B_CIRCLE },
        { SDL_GAMEPAD_BUTTON_SOUTH, B_CROSS }, { SDL_GAMEPAD_BUTTON_WEST, B_SQUARE } };
    SDL_Gamepad *c = ctl[p];
    unsigned m = 0, i;
    if (!c) return 0;
    for (i = 0; i < sizeof map / sizeof *map; i++)
        if (SDL_GetGamepadButton(c, map[i].b)) m |= map[i].m;
    if (SDL_GetGamepadAxis(c, SDL_GAMEPAD_AXIS_LEFT_TRIGGER) > 16000) m |= B_L2;
    if (SDL_GetGamepadAxis(c, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER) > 16000) m |= B_R2;
    pad_axes[p][0] = axis8(c, SDL_GAMEPAD_AXIS_RIGHTX); pad_axes[p][1] = axis8(c, SDL_GAMEPAD_AXIS_RIGHTY);
    pad_axes[p][2] = axis8(c, SDL_GAMEPAD_AXIS_LEFTX);  pad_axes[p][3] = axis8(c, SDL_GAMEPAD_AXIS_LEFTY);
    return m;
}

/* Keyboard -> pad 0: arrows, Z/X/C = cross/circle/square, A/S/D = tri/L1/R1, Q/W = L2/R2, Enter/RShift. */
static unsigned read_keys(void) {
    static const struct { SDL_Scancode k; unsigned m; } map[] = {
        { SDL_SCANCODE_UP, B_UP }, { SDL_SCANCODE_DOWN, B_DOWN }, { SDL_SCANCODE_LEFT, B_LEFT },
        { SDL_SCANCODE_RIGHT, B_RIGHT }, { SDL_SCANCODE_Z, B_CROSS }, { SDL_SCANCODE_X, B_CIRCLE },
        { SDL_SCANCODE_C, B_SQUARE }, { SDL_SCANCODE_A, B_TRI }, { SDL_SCANCODE_S, B_L1 },
        { SDL_SCANCODE_D, B_R1 }, { SDL_SCANCODE_Q, B_L2 }, { SDL_SCANCODE_W, B_R2 },
        { SDL_SCANCODE_RETURN, B_START }, { SDL_SCANCODE_RSHIFT, B_SELECT } };
    const bool *ks = SDL_GetKeyboardState(NULL);
    unsigned m = 0, i;
    for (i = 0; i < sizeof map / sizeof *map; i++) if (ks[map[i].k]) m |= map[i].m;
    return m;
}
#endif

void port_pad_poll(void) {
#ifdef PORT_HAVE_SDL
    const char *input = getenv("PORT_INPUT");
    sdl_init();
    SDL_PumpEvents();
    pad_buttons[0] = ((input && !strcmp(input, "keyboard")) ? 0 : read_ctl(0)) |
                     ((input && !strcmp(input, "gamepad")) ? 0 : read_keys()) | pad_override[0];
    pad_buttons[1] = ((input && !strcmp(input, "keyboard")) ? 0 : read_ctl(1)) | pad_override[1];
#else
    pad_buttons[0] = pad_override[0]; pad_buttons[1] = pad_override[1];
#endif
}

/* Window close or Escape (SDL builds, after port_pad_poll pumped events); 0 headless. For interactive runs. */
int port_pad_quit_requested(void) {
#ifdef PORT_HAVE_SDL
    return SDL_HasEvent(SDL_EVENT_QUIT) || SDL_HasEvent(SDL_EVENT_WINDOW_CLOSE_REQUESTED) ||
           SDL_GetKeyboardState(NULL)[SDL_SCANCODE_ESCAPE];
#else
    return 0;
#endif
}
unsigned port_pad_buttons(int port) {
    uint32_t b = pad_buttons[port & 1];
    return port_plugin_dispatch_input(port, b);
}
void port_pad_analog(int port, unsigned char out[4]) { memcpy(out, pad_axes[port & 1], 4); }
void port_pad_set_keys(int port, unsigned b) { pad_override[port & 1] = b; }

/* Test hooks: test_state[p] >= 0 replaces scePadGetState; test_raw[p] replaces the scePadRead buffer. */
static int test_state[2] = { -1, -1 };
static unsigned char test_raw[2][32];
static int test_raw_on[2];
void port_pad_test_state(int port, int state) { test_state[port & 1] = state; }
void port_pad_test_raw(int port, const unsigned char *buf32) {
    test_raw_on[port & 1] = buf32 != 0;
    if (buf32) memcpy(test_raw[port & 1], buf32, 32);
}

/* libpad. Port/slot handles: port index 0/1. */
int scePadInit(int mode) { (void)mode; port_pad_poll(); return 1; }
int scePadPortOpen(int port, int slot, void *dma) { (void)slot; (void)dma; return 1; }
int scePadGetSlotMax(int port) { (void)port; return 1; }
int scePadGetState(int port, int slot) {
    (void)slot;
    return test_state[port & 1] >= 0 ? test_state[port & 1] : 6; /* scePadStateStable */
}
int scePadGetReqState(int port, int slot) { (void)port; (void)slot; return 0; /* scePadReqStateComplete */ }
int scePadInfoMode(int port, int slot, int term, int offs) {
    (void)port; (void)slot; (void)offs;
    /* CurID 7 = DualShock, CurExID 7 = DualShock2: PADRead_for_PS2 then enters pressure mode (0x79). */
    return term == 1 || term == 2 ? 7 : 0;
}
int scePadSetMainMode(int port, int slot, int offs, int lock) { (void)port; (void)slot; (void)offs; (void)lock; return 1; }
int scePadInfoPressMode(int port, int slot) { (void)port; (void)slot; return 1; }
int scePadEnterPressMode(int port, int slot) { (void)port; (void)slot; return 1; }
int scePadSetActAlign(int port, int slot, const unsigned char *data) { (void)port; (void)slot; (void)data; return 1; }

/* 0x79 (DS2 pressure) buffer: [0]=0 ok, [1]=0x79, [2]=SELECT..LEFT [3]=L2..SQUARE active-low, [4..7]=rx ry lx ly,
   [8..19]=pressure right,left,up,down,tri,circle,cross,square,L1,R1,L2,R2. */
int scePadRead(int port, int slot, unsigned char *rdata) {
    static const unsigned pmask[12] = { B_RIGHT, B_LEFT, B_UP, B_DOWN, B_TRI, B_CIRCLE, B_CROSS, B_SQUARE,
                                        B_L1, B_R1, B_L2, B_R2 };
    unsigned b = pad_buttons[port & 1], v = ~b & 0xFFFF;
    int i;
    (void)slot;
    if (test_raw_on[port & 1]) { memcpy(rdata, test_raw[port & 1], 32); return 32; }
    memset(rdata, 0, 32);
    rdata[1] = 0x79;
    rdata[2] = (unsigned char)v; rdata[3] = (unsigned char)(v >> 8);
    memcpy(rdata + 4, pad_axes[port & 1], 4);
    for (i = 0; i < 12; i++) rdata[8 + i] = (b & pmask[i]) ? 0xFF : 0;
    return 32;
}

/* data[0]: small motor (0/1), data[1]: large motor (0..255). */
int scePadSetActDirect(int port, int slot, const unsigned char *data) {
    (void)slot;
#ifdef PORT_HAVE_SDL
    if (ctl[port & 1]) {
        Uint16 lo = (Uint16)(data[1] * 257), hi = data[0] ? 0xFFFF : 0;
        SDL_RumbleGamepad(ctl[port & 1], lo, hi, (lo || hi) ? 1000 : 0);
    }
#else
    (void)port; (void)data;
#endif
    return 1;
}

