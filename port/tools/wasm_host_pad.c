/* P190: the host side of the module's pad import (port/shims/host_pad.c port_pad_poll). Each pad poll the module asks
 * for both pads; this reads the keyboard and gamepads with the recomp's map (shims/host_pad_sdl.c, PORT_INPUT) and
 * writes per port a u32 libpad button mask and four stick bytes (rx ry lx ly) at the guest offset: 16 bytes. Answers -1
 * (module keeps its scripted or idle input) with PORT_HEADLESS=1 or without SDL3. Escape ends the run, as closing the
 * window does (wasm_host_hal.c). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "wasm_host.h"
#include "port_pad_sdl.h"

int32_t nh_pad_read(uint32_t out) {
    static int headless = -1;
    unsigned b[2];
    unsigned char ax[2][4], *p;
    if ((uint64_t)out + 16 > nh_mem_size()) { fprintf(stderr, "[pad-host] read outside memory\n"); abort(); }
    if (headless < 0) { const char *h = getenv("PORT_HEADLESS"); headless = h && *h == '1'; }
    if (headless || port_pad_sdl_read(b, ax)) return -1;
    if (port_pad_sdl_quit()) { fprintf(stderr, "[pad-host] quit\n"); exit(0); }
    p = nh_mem() + out;
    memcpy(p, &b[0], 4); memcpy(p + 4, ax[0], 4);
    memcpy(p + 8, &b[1], 4); memcpy(p + 12, ax[1], 4);
    return 0;
}
