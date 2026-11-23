/* Readback/re-upload contract when CPU pixels and HAL draws share a frame. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "port_gfx.h"

int port_gpu_enable(int on);

int main(void) {
    FLPSSprF s = {0};
    uint32_t *fb;
    int pos;
    port_gfx_set_headless(1);
    if (flInitialize() != 1 || !port_gpu_enable(1)) {
        fputs("test_host_gpu_mixed: HAL unavailable\n", stderr);
        return 2;
    }
    pos = 10 * flWidth + 10;
    fb = port_framebuffer();
    fb[pos] = 0x4028140Au;  /* host RGBA (10,20,40,64), within GS alpha range */
    s.x0 = 50; s.y0 = 50; s.x1 = 60; s.y1 = 60;
    s.q0 = s.q1 = 1; s.col = 0x80FF0000;
    flSetRenderState(0x5D, 1);
    if (flps0D00(&s) != 1 || port_framebuffer()[pos] != 0x4028140Au) {
        fputs("test_host_gpu_mixed: initial CPU write lost before first HAL draw\n", stderr);
        return 1;
    }
    fb = port_framebuffer();
    fb[pos] = 0x4040280Au;
    s.x0 = 70; s.x1 = 80;
    if (flps0D00(&s) != 1 || port_framebuffer()[pos] != 0x4040280Au) {
        fputs("test_host_gpu_mixed: CPU write lost after HAL readback\n", stderr);
        return 1;
    }
    flClear(0, 0x00112233u);
    for (int pass = 0; pass < 2; pass++) {
        fb = port_framebuffer();
        for (int i = 0; i < flWidth * flHeight; i++) {
            if (fb[i] != 0xFF332211u) {
                fprintf(stderr, "test_host_gpu_mixed: clear RGBA differs at %d, pass %d\n", i, pass);
                return 1;
            }
        }
        if (pass == 0) flFlip(0);  /* a later readback must not re-upload unchanged pixels */
    }
    puts("test_host_gpu_mixed: OK");
    return 0;
}
