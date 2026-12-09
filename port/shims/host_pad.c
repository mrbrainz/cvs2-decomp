/* Input: libpad surface fed from SDL3 gamepads + keyboard (host_pad_sdl.c; the native slice through its host, P190).
   flib's decode layer (tarPADInit/tarPADRead/PADRead_for_PS2 -> tarpad_root) is in host_paddec.c and
   reads through these scePad* calls; tarPADRead polls via port_pad_poll first. */
#include <string.h>
#include <stdlib.h>
#include "port_host.h"
#include "port_pad.h"
#include "port_plugin.h"
#include "port_pad_sdl.h"

enum { B_SELECT = 0x1, B_L3 = 0x2, B_R3 = 0x4, B_START = 0x8, B_UP = 0x10, B_RIGHT = 0x20, B_DOWN = 0x40,
       B_LEFT = 0x80, B_L2 = 0x100, B_R2 = 0x200, B_L1 = 0x400, B_R1 = 0x800, B_TRI = 0x1000,
       B_CIRCLE = 0x2000, B_CROSS = 0x4000, B_SQUARE = 0x8000 };

static unsigned pad_buttons[2], pad_override[2];
static unsigned char pad_axes[2][4] = { { 0x80, 0x80, 0x80, 0x80 }, { 0x80, 0x80, 0x80, 0x80 } };

#if defined(__EMSCRIPTEN__)
/* P190: the native slice (wasm32 module) has no SDL. Its host reads the keyboard and gamepads with the same map
   (tools/wasm_host_pad.c over host_pad_sdl.c) and writes both pads' words: per port a u32 button mask and four
   stick bytes (16 bytes). -1 = no live input (node, PORT_HEADLESS=1, a host without SDL3). The boot program turns it
   on only when no pad script is set (port_pad_live), so scripted runs never see live input. */
__attribute__((import_module("env"), import_name("port_pad_host_read"))) int port_pad_host_read(void *out16);
/* P230: the motors of a live pad (scePadSetActDirect below); the host drives the gamepad of that port. */
__attribute__((import_module("env"), import_name("port_pad_host_rumble"))) void port_pad_host_rumble(int port, int small,
                                                                                                      int large);
static int pad_live;
void port_pad_live(int on) { pad_live = on; }
#endif

void port_pad_poll(void) {
    unsigned b[2] = { 0, 0 };
#if defined(PORT_HAVE_SDL)
    port_pad_sdl_read(b, pad_axes);
#elif defined(__EMSCRIPTEN__)
    if (pad_live) {
        unsigned char w[16];
        if (port_pad_host_read(w) == 0) {
            memcpy(&b[0], w, 4); memcpy(pad_axes[0], w + 4, 4);
            memcpy(&b[1], w + 8, 4); memcpy(pad_axes[1], w + 12, 4);
        }
    }
#endif
    pad_buttons[0] = b[0] | pad_override[0];
    pad_buttons[1] = b[1] | pad_override[1];
}

/* Window close or Escape (SDL builds, after port_pad_poll pumped events); 0 headless. For interactive runs. */
int port_pad_quit_requested(void) {
#ifdef PORT_HAVE_SDL
    return port_pad_sdl_quit();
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
    port_pad_sdl_rumble(port, data[0], data[1]);
#elif defined(__EMSCRIPTEN__)
    if (pad_live) port_pad_host_rumble(port & 1, data[0], data[1]);   /* P230: scripted runs never rumble */
#else
    (void)port; (void)data;
#endif
    return 1;
}

