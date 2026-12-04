/* P190: SDL3 keyboard and gamepads as raw PS2 pad words, shared by the recomp's libpad surface (host_pad.c, built with
   PORT_HAVE_SDL) and the native host of the wasm module (tools/wasm_host_pad.c, built with PORT_HAVE_SDL3_GPU), so
   both have the same default map. Without SDL (the module itself, headless test builds) it reads nothing.

   Default map: first gamepad and the keyboard drive pad 0, second gamepad pad 1. PORT_INPUT=keyboard or gamepad keeps
   only that device class; PORT_INPUT=split puts the keyboard on pad 0 and the first gamepad on pad 1 (one controller
   and a keyboard for two players). Keyboard: arrows, Z/X/C = cross/circle/square, A/S/D = tri/L1/R1, Q/W = L2/R2,
   Enter = Start, right Shift = Select. Bits are the libpad active-high mask (port_pad_buttons). */
#include <string.h>
#include "port_pad_sdl.h"

#if defined(PORT_HAVE_SDL) || defined(PORT_HAVE_SDL3_GPU)
#include <stdlib.h>
#include <SDL3/SDL.h>

enum { B_SELECT = 0x1, B_L3 = 0x2, B_R3 = 0x4, B_START = 0x8, B_UP = 0x10, B_RIGHT = 0x20, B_DOWN = 0x40,
       B_LEFT = 0x80, B_L2 = 0x100, B_R2 = 0x200, B_L1 = 0x400, B_R1 = 0x800, B_TRI = 0x1000,
       B_CIRCLE = 0x2000, B_CROSS = 0x4000, B_SQUARE = 0x8000 };

static SDL_Gamepad *ctl[2];
static int sdl_up;

static void sdl_init(void) {
    int i, n = 0, count = 0;
    SDL_JoystickID *ids;
    if (sdl_up) return;
    sdl_up = 1;
    SDL_InitSubSystem(SDL_INIT_GAMEPAD | SDL_INIT_EVENTS);
    ids = SDL_GetGamepads(&count);
    for (i = 0; ids && i < count && n < 2; i++)
        if ((ctl[n] = SDL_OpenGamepad(ids[i])) != NULL) n++;
    SDL_free(ids);
}

static unsigned char axis8(SDL_Gamepad *c, SDL_GamepadAxis a) {
    return (unsigned char)((SDL_GetGamepadAxis(c, a) + 32768) >> 8);
}

/* Gamepad `i` (0, 1): buttons, and its sticks into ax (rx ry lx ly) when it is connected. */
static unsigned read_ctl(int i, unsigned char ax[4]) {
    static const struct { SDL_GamepadButton b; unsigned m; } map[] = {
        { SDL_GAMEPAD_BUTTON_BACK, B_SELECT }, { SDL_GAMEPAD_BUTTON_LEFT_STICK, B_L3 },
        { SDL_GAMEPAD_BUTTON_RIGHT_STICK, B_R3 }, { SDL_GAMEPAD_BUTTON_START, B_START },
        { SDL_GAMEPAD_BUTTON_DPAD_UP, B_UP }, { SDL_GAMEPAD_BUTTON_DPAD_RIGHT, B_RIGHT },
        { SDL_GAMEPAD_BUTTON_DPAD_DOWN, B_DOWN }, { SDL_GAMEPAD_BUTTON_DPAD_LEFT, B_LEFT },
        { SDL_GAMEPAD_BUTTON_LEFT_SHOULDER, B_L1 }, { SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER, B_R1 },
        { SDL_GAMEPAD_BUTTON_NORTH, B_TRI }, { SDL_GAMEPAD_BUTTON_EAST, B_CIRCLE },
        { SDL_GAMEPAD_BUTTON_SOUTH, B_CROSS }, { SDL_GAMEPAD_BUTTON_WEST, B_SQUARE } };
    SDL_Gamepad *c = ctl[i];
    unsigned m = 0, k;
    if (!c) return 0;
    for (k = 0; k < sizeof map / sizeof *map; k++)
        if (SDL_GetGamepadButton(c, map[k].b)) m |= map[k].m;
    if (SDL_GetGamepadAxis(c, SDL_GAMEPAD_AXIS_LEFT_TRIGGER) > 16000) m |= B_L2;
    if (SDL_GetGamepadAxis(c, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER) > 16000) m |= B_R2;
    ax[0] = axis8(c, SDL_GAMEPAD_AXIS_RIGHTX); ax[1] = axis8(c, SDL_GAMEPAD_AXIS_RIGHTY);
    ax[2] = axis8(c, SDL_GAMEPAD_AXIS_LEFTX);  ax[3] = axis8(c, SDL_GAMEPAD_AXIS_LEFTY);
    return m;
}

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

int port_pad_sdl_read(unsigned buttons[2], unsigned char axes[2][4]) {
    const char *input = getenv("PORT_INPUT");
    int keys = !(input && !strcmp(input, "gamepad")), pads = !(input && !strcmp(input, "keyboard"));
    int split = input && !strcmp(input, "split");
    sdl_init();
    SDL_PumpEvents();
    memset(axes, 0x80, 8);
    buttons[0] = buttons[1] = 0;
    if (split) {
        buttons[0] = read_keys();
        buttons[1] = read_ctl(0, axes[1]);
        return 0;
    }
    if (pads) {
        buttons[0] = read_ctl(0, axes[0]);
        buttons[1] = read_ctl(1, axes[1]);
    }
    if (keys) buttons[0] |= read_keys();
    return 0;
}

int port_pad_sdl_quit(void) {
    return SDL_HasEvent(SDL_EVENT_QUIT) || SDL_HasEvent(SDL_EVENT_WINDOW_CLOSE_REQUESTED) ||
           SDL_GetKeyboardState(NULL)[SDL_SCANCODE_ESCAPE];
}

/* small: on/off; large: 0..255 (scePadSetActDirect data[0], data[1]). The pad that drives `port` (split: gamepad 0 on
   port 1). */
void port_pad_sdl_rumble(int port, int small, int large) {
    const char *input = getenv("PORT_INPUT");
    int i = port & 1;
    if (input && !strcmp(input, "split")) { if (i == 0) return; i = 0; }
    if (ctl[i]) {
        Uint16 lo = (Uint16)(large * 257), hi = small ? 0xFFFF : 0;
        SDL_RumbleGamepad(ctl[i], lo, hi, (lo || hi) ? 1000 : 0);
    }
}
#else
int port_pad_sdl_read(unsigned buttons[2], unsigned char axes[2][4]) {
    buttons[0] = buttons[1] = 0;
    memset(axes, 0x80, 8);
    return -1;
}
int port_pad_sdl_quit(void) { return 0; }
void port_pad_sdl_rumble(int port, int small, int large) { (void)port; (void)small; (void)large; }
#endif
