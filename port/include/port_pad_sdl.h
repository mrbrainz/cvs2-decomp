/* SDL3 keyboard and gamepads as raw PS2 pad words (shims/host_pad_sdl.c; P190, P100), for the native host of the wasm
   module (tools/wasm_host_pad.c) and the host-built shims (host_pad.c). */
#ifndef PORT_PAD_SDL_H
#define PORT_PAD_SDL_H
#include <stddef.h>

/* Pumps SDL events and reads both pads: libpad active-high button masks and sticks (rx ry lx ly, 0x80 centred).
   0, or -1 in a build without SDL (zeros and centred sticks). PORT_INPUT: both, keyboard, gamepad or split. */
int port_pad_sdl_read(unsigned buttons[2], unsigned char axes[2][4]);
/* One game.ini input setting (P100: p1_pad_lp, p2_key_up, p1_gamepad, ...). 1 = taken, 0 = not an input setting (or no
   SDL), -1 = refused with the reason in err (the setting keeps what it had). */
int port_pad_sdl_set(const char *key, const char *value, char *err, size_t n);
/* Window close, quit or Escape held, after a read pumped events; 0 without SDL. */
int port_pad_sdl_quit(void);
/* Motors of the gamepad that drives `port`: small on/off, large 0..255. */
void port_pad_sdl_rumble(int port, int small, int large);
#endif
