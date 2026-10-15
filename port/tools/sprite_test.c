/* Sprite-set smoke test: loads a real .ss blob (tools/ss.py dump output: data + 0x200 palette bytes) through
   flCreateSSHandle(data, 1), optionally replaces palette 0 via flUpdateSSPalette, then per frame
   flUpdateSSSystem + flTransSS(frame) + flFlip, cycling frames [first, first + count).
   Usage: sprite_test FILE.ss [first] [count] [hold] [nframes] [out.ppm]
   hold = vsyncs per sprite frame (default 6); nframes = total vsyncs (default: until Esc / window close);
   out.ppm = dump the last frame buffer (P6) for checking against ss.py's frames/NNNN.png. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port_gfx.h"
#ifdef PORT_HAVE_SDL
#include <SDL.h>
#endif

extern unsigned char flPs2State[];
int flCreateSSHandle(const unsigned char *data, int mode);
void flUpdateSSSystem(void);
int flTransSS(int n, int frame, const float mtx[4][4], unsigned argb, int palbase);

int main(int argc, char **argv) {
    FILE *f;
    long size, nf, v;
    unsigned char *data;
    int ss, first, count, hold, nframes;
    float m[4][4];
    if (argc < 2) { fprintf(stderr, "usage: %s FILE.ss [first] [count] [hold] [nframes] [out.ppm]\n", argv[0]); return 2; }
    if (!(f = fopen(argv[1], "rb"))) { perror(argv[1]); return 1; }
    fseek(f, 0, SEEK_END); size = ftell(f); fseek(f, 0, SEEK_SET);
    data = malloc((size_t)size);
    if (fread(data, 1, (size_t)size, f) != (size_t)size) { perror("read"); return 1; }
    fclose(f);
    first = argc > 2 ? atoi(argv[2]) : 0;
    count = argc > 3 ? atoi(argv[3]) : 8;
    hold = argc > 4 ? atoi(argv[4]) : 6;
    nframes = argc > 5 ? atoi(argv[5]) : -1;
    {   /* frame count = (first frame offset) / 4, frames are an offset table */
        int ft, f0;
        memcpy(&ft, data + 0xC, 4); memcpy(&f0, data + ft, 4);
        nf = f0 / 4;
        if (first >= nf) first = 0;
        if (first + count > nf) count = (int)(nf - first);
    }
    flInitialize();
    memset(flPs2State + 0x38C, 0, 8);    /* display origin 0,0: frame pixels */
    ss = flCreateSSHandle(data, 1);
    printf("flCreateSSHandle -> %d (%ld bytes, %ld frames; showing %d..%d)\n", ss, size, nf, first, first + count - 1);
    if (!ss) return 1;
    flSetRenderState(0x5D, 0x32);        /* begin_render: Cs*As + Cd*(1-As) */
    memset(m, 0, sizeof m);
    m[0][0] = m[1][1] = m[2][2] = m[3][3] = 1;
    m[3][0] = 320; m[3][1] = 360; m[3][2] = 0;   /* sprite origin: feet near the bottom centre */
    for (v = 0; nframes < 0 || v < nframes; v++) {
        int fr = first + (int)(v / hold) % count;
        flClear(1, 0xFF305070);
        flUpdateSSSystem();
        flTransSS(ss, fr, m, 0xFFFFFFFF, 0);
        if (argc > 6 && v == nframes - 1) {
            FILE *o = fopen(argv[6], "wb");
            const uint32_t *fb = port_framebuffer();
            int i;
            fprintf(o, "P6\n%d %d\n255\n", flWidth, flHeight);
            for (i = 0; i < flWidth * flHeight; i++) { fputc(fb[i] & 0xFF, o); fputc(fb[i] >> 8 & 0xFF, o); fputc(fb[i] >> 16 & 0xFF, o); }
            fclose(o);
            printf("wrote %s (sprite frame %d)\n", argv[6], fr);
        }
        flFlip(0);
#ifdef PORT_HAVE_SDL
        if (SDL_QuitRequested() || SDL_GetKeyboardState(0)[SDL_SCANCODE_ESCAPE]) break;
#endif
    }
    return 0;
}
