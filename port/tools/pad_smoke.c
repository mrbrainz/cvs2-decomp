/* Pad smoke test: opens the SDL window, mlPADInitialize, then per frame mlPADGetALL and draws
   flpad_root[0..1].sw bits 0..23 as rectangles via flps0F00 + flFlip. Lit = pressed.
   Row layout per pad: bits 0..15 (U D L R X O R2 L2 [] /\ R1 L1 L3 R3 SEL START), then 16..23 (stick digital).
   Two dots show the left/right stick x/y. Quit: Esc, window close, or argv[1] frames. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port_gfx.h"
#include "port_pad.h"
#ifdef PORT_HAVE_SDL
#include <SDL3/SDL.h>
#endif

extern unsigned char flPs2State[];

static void rect(float x, float y, float w, float h, unsigned argb) {
    FLPSSprT s;
    memset(&s, 0, sizeof s);
    s.x0 = x; s.y0 = y; s.x1 = x + w; s.y1 = y + h; s.q0 = s.q1 = 1;
    s.col = argb; s.s1 = s.t1 = 1;
    flps0F00(&s);
}

int main(int argc, char **argv) {
    static unsigned char white[32 * 32 * 4];
    FLThd thd;
    unsigned h;
    long frames = argc > 1 ? atol(argv[1]) : -1, f;
    int p, i;
    flInitialize();
    memset(flPs2State + 0x38C, 0, 8);
    memset(white, 0xFF, sizeof white);
    thd.w = 32; thd.h = 32; thd.format = 4; thd.pixels = white;
    h = flCreateTextureFromMemory(&thd, 0);
    flSetRenderState(4, h);
    flSetRenderState(0x5D, 1);           /* opaque */
    printf("mlPADInitialize -> %d\n", mlPADInitialize());
    for (f = 0; frames < 0 || f < frames; f++) {
        mlPADGetALL();
        flClear(1, 0xFF101018);
        for (p = 0; p < 2; p++) {
            FLPAD *pad = &flpad_root[p];
            float y0 = 40 + p * 200;
            for (i = 0; i < 24; i++) {
                int on = (pad->sw >> i) & 1;
                float x = 20 + (i % 16) * 38, y = y0 + (i / 16) * 44;
                unsigned c = i < 4 ? 0xFF4060FF : i < 16 ? 0xFFFF6040 : 0xFF40FF60;
                rect(x, y, 32, 32, on ? c : 0xFF303030);
            }
            for (i = 0; i < 2; i++) {    /* stick boxes: 64x64, dot at x/y */
                const TARSTICK *st = &pad->stick[i];
                float bx = 20 + i * 90, by = y0 + 96;
                rect(bx, by, 64, 64, 0xFF202040);
                rect(bx + 28 + st->x * 28 / 127.0f, by + 28 + st->y * 28 / 127.0f, 8, 8, 0xFFFFFFFF);
            }
        }
        flFlip(0);
        if (f % 60 == 0) printf("frame %ld sw0 %06X sw1 %06X\n", f, flpad_root[0].sw, flpad_root[1].sw);
#ifdef PORT_HAVE_SDL
        if (SDL_HasEvent(SDL_EVENT_QUIT) || SDL_GetKeyboardState(NULL)[SDL_SCANCODE_ESCAPE]) break;
#endif
    }
    return 0;
}
