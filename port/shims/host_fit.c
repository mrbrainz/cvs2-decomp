/* P99 / P205: where a frame goes in a window, shared by the guest shims (host_render.c) and the native host's SDL3
 * GPU present (host_gpu_sdl3.c, linked by tools/wasm_native.sh). Plain C, no SDL. */
#include "port_gfx.h"

/* P145: aspect43 2 is a 16:9 frame: 640 of its fw columns are the 4:3 picture.
 * P99 video options. Destination rectangle (x, y, w, h in output pixels) of a fw x fh frame in an out_w x out_h
 * output. aspect43: the frame is shown at 4:3 display aspect (the PS2 games here run field modes that a TV
 * stretches to 4:3, P42), with black bars on the long side; otherwise it fills the output (fit) or keeps its own
 * pixel aspect (integer). integer: the height is the largest whole multiple of fh that fits (and the width k * fw
 * without aspect43); an output smaller than one frame falls back to fit. Presentation only: the frame is untouched. */
void port_gfx_fit_rect(int out_w, int out_h, int fw, int fh, int aspect43, int integer, int r[4]) {
    int w = out_w, h = out_h, an = 4, ad = 3;
    if (aspect43 == 2) { an = 4 * fw; ad = 3 * 640; }
    if (out_w <= 0 || out_h <= 0 || fw <= 0 || fh <= 0) { r[0] = r[1] = 0; r[2] = out_w > 0 ? out_w : 0; r[3] = out_h > 0 ? out_h : 0; return; }
    if (integer) {
        int k = out_h / fh;
        for (; k >= 1; k--) {
            h = k * fh;
            w = aspect43 ? (h * an + ad / 2) / ad : k * fw;
            if (w <= out_w) break;
        }
        if (k < 1) integer = 0;
    }
    if (!integer && aspect43) {
        if ((long long)out_w * ad > (long long)out_h * an) { h = out_h; w = (out_h * an + ad / 2) / ad; }   /* pillarbox */
        else { w = out_w; h = (out_w * ad + an / 2) / an; }                                          /* letterbox */
        if (w > out_w) w = out_w;
        if (h > out_h) h = out_h;
    } else if (!integer) { w = out_w; h = out_h; }                                                 /* stretch */
    r[0] = (out_w - w) / 2; r[1] = (out_h - h) / 2; r[2] = w; r[3] = h;
}
