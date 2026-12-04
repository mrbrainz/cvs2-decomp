/* P190: SDL3 keyboard and gamepads as raw PS2 pad words (shims/host_pad_sdl.c), shared by the recomp's libpad surface
   (host_pad.c) and the native host of the wasm module (tools/wasm_host_pad.c). */
#ifndef PORT_PAD_SDL_H
#define PORT_PAD_SDL_H

/* Pumps SDL events and reads both pads: libpad active-high button masks and sticks (rx ry lx ly, 0x80 centred).
   0, or -1 in a build without SDL (zeros and centred sticks). PORT_INPUT: keyboard, gamepad or split. */
int port_pad_sdl_read(unsigned buttons[2], unsigned char axes[2][4]);
/* Window close, quit or Escape held, after a read pumped events; 0 without SDL. */
int port_pad_sdl_quit(void);
/* Motors of the gamepad that drives `port`: small on/off, large 0..255. */
void port_pad_sdl_rumble(int port, int small, int large);
#endif
