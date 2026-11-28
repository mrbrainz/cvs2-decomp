/* Readback/re-upload contract when CPU pixels and HAL draws share a frame. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "port_gfx.h"

int port_gpu_enable(int on);

static int high_alpha_bound(void) {
    FLPSSprF s = {0};
    uint32_t *fb;
    int rgbdiff = 0, alphadiff = 0, maxdelta = 0;
    int rgb_outside = 0, alpha_inside = 0;
    flClear(1, 0x00285078u);
    fb = port_framebuffer();
    for (int y = 100; y < 132; y++)
        for (int x = 100; x < 132; x++)
            fb[y * flWidth + x] = 0xC0785028u;  /* CPU destination alpha 0xC0 */
    flSetRenderState(0x5D, 0x54);  /* (Cs - Cd) * Ad / 128 + Cd */
    s.x0 = 100; s.y0 = 100; s.x1 = 132; s.y1 = 132;
    s.q0 = s.q1 = 1; s.col = 0xFFB42814u;
    if (flps0D00(&s) != 1) return 0;
    fb = port_framebuffer();
    for (int y = 0; y < flHeight; y++) for (int x = 0; x < flWidth; x++) {
        uint32_t got = fb[y * flWidth + x];
        int inside = x >= 100 && x < 132 && y >= 100 && y < 132;
        uint32_t cpu = inside ? 0x800014FAu : 0xFF785028u;
        int d = 0;
        for (int ch = 0; ch < 24; ch += 8) {
            int a = (got >> ch) & 255, b = (cpu >> ch) & 255;
            int e = a > b ? a - b : b - a;
            if (e > d) d = e;
        }
        rgbdiff += d != 0;
        alphadiff += (got >> 24) != (cpu >> 24);
        rgb_outside += !inside && d != 0;
        alpha_inside += inside && (got >> 24) != (cpu >> 24);
        if (d > maxdelta) maxdelta = d;
    }
    printf("test_host_gpu_mixed: high-alpha bound RGB %d alpha %d max RGB %d\n", rgbdiff, alphadiff, maxdelta);
    return rgbdiff <= 1024 && alphadiff <= 285696 && maxdelta <= 70 && !rgb_outside && !alpha_inside;
}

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
    flClear(1, 0x00112233u);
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
    if (!high_alpha_bound()) {
        fputs("test_host_gpu_mixed: high-alpha error exceeded measured bound\n", stderr);
        return 1;
    }
    puts("test_host_gpu_mixed: OK");
    return 0;
}
