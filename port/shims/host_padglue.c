/* flib pad glue (mflinit): mlPADInitialize/mlPADConfigSet/mlPADGetALL/flPADACRConf/flPADWorkClear copy the decoded
   tarpad_root (host_paddec.c) into the game-side flpad_root and build the remapped flpad_conf set. Follows
   asm/nonmatchings/mflinit; layouts in include/port_pad.h and FLIB.md "Pad glue". */
#include <string.h>
#include "port_pad.h"

FLPAD flpad_root[4], flpad_conf[4];
FLPAD *flpad_adr[2];
FLPAD_CONFIG flpad_config[4];
unsigned char NumOfValidPads;

extern const unsigned flpad_io_map[25];

/* .data 0x3C2200: identity button map, 0x18 (none) for bits 16..23, no flips, threshold 1, dead zones 1/1. */
const FLPAD_CONFIG fltpad_config_basic = {
    { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23 },
    { 0x18, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18 }, { 0, 0, 0 }, 0, 1, 1, 1 };
/* .rodata 0x3D28B0: [mode][UDLR nibble] -> nibble; mode 1 swaps L/R, 2 swaps U/D, 3 both. */
static const unsigned char fllever_flip_data[4][16] = {
    { 0, 1, 2, 0, 4, 5, 6, 0, 8, 9, 10, 0, 0, 0, 0, 0 }, { 0, 1, 2, 0, 8, 9, 10, 0, 4, 5, 6, 0, 0, 0, 0, 0 },
    { 0, 2, 1, 0, 4, 6, 5, 0, 8, 10, 9, 0, 0, 0, 0, 0 }, { 0, 2, 1, 0, 8, 10, 9, 0, 4, 6, 5, 0, 0, 0, 0, 0 } };
/* .rodata 0x3D28F0: [mode][dir] -> source depth index (0 U, 1 D, 2 L, 3 R); same modes. */
static const unsigned char fllever_depth_flip_data[4][4] = { { 0, 1, 2, 3 }, { 0, 1, 3, 2 }, { 1, 0, 2, 3 },
                                                             { 1, 0, 3, 2 } };

/* Zeroes n bytes (word loop, then the byte remainder). */
void flpad_ram_clear(void *p, int n) { if (n > 0) memset(p, 0, (size_t)n); }

void flPADWorkClear(void) {
    flpad_ram_clear(flpad_root, sizeof flpad_root);
    flpad_ram_clear(flpad_conf, sizeof flpad_conf);
}

void mlPADConfigSet(const FLPAD_CONFIG *c, int pad) {
    flpad_config[pad] = *c;
    mlPADConfigSetACRtoXX(pad, flpad_config[pad].thr, flpad_config[pad].dz_l, flpad_config[pad].dz_r);
}

int mlPADInitialize(void) {
    int r = tarPADInit(), i;
    flPADWorkClear();
    flpad_adr[0] = flpad_root;
    flpad_adr[1] = flpad_conf;
    for (i = 0; i < 4; i++) mlPADConfigSet(&fltpad_config_basic, i);
    return r;
}

/* mode 1: x = -x, ang = 540 - ang; 2: y = -y, ang = 360 - ang; 3: both, ang += 180. Then ang %= 360. */
static void flip_stick(TARSTICK *s, unsigned char mode) {
    if (mode == 3) { s->x = -s->x; s->y = -s->y; s->ang += 180; }
    else if (mode == 2) { s->y = -s->y; s->ang = 360 - s->ang; }
    else if (mode == 1) { s->x = -s->x; s->ang = 540 - s->ang; }
    s->ang %= 360;
}

void flPADACRConf(void) {
    int n, i;
    for (n = 0; n < 4; n++) {
        FLPAD *src = &flpad_adr[0][n], *dst = &flpad_adr[1][n];
        FLPAD_CONFIG *c = &flpad_config[n];
        unsigned sw = src->sw, fsw, out = 0;
        /* bits 16..23 of the stack buffer are never written on the PS2 (stack garbage); zero on the host. */
        unsigned char depth[24] = { 0 };
        fsw = (sw & 0xFFF0) | fllever_flip_data[c->flip[0]][sw & 0xF]
            | (unsigned)fllever_flip_data[c->flip[1]][(sw >> 16) & 0xF] << 16
            | (unsigned)fllever_flip_data[c->flip[2]][(sw >> 20) & 0xF] << 20;
        for (i = 0; i < 4; i++) depth[i] = src->depth[fllever_depth_flip_data[c->flip[0]][i]];
        for (i = 4; i < 16; i++) depth[i] = src->depth[i];
        memset(dst->depth, 0, 16);
        for (i = 0; i < 24; i++) {
            unsigned char t = c->map[i];
            if (fsw & flpad_io_map[i]) out |= t < 25 ? flpad_io_map[t] : 0; /* t >= 25 reads past the table */
            if (t < 16) { if (dst->depth[t] < depth[i]) dst->depth[t] = depth[i]; }
            /* t >= 0x19: padconf_setup_depth(depth, v, io_map[t]) reads past the 25-entry table; host skips it. */
        }
        flupdate_pad_button_data(dst, out);
        flupdate_pad_on_cnt(dst);
        dst->trg2 = dst->trg;
        flip_stick(&dst->stick[0], c->flip[1]);
        flip_stick(&dst->stick[1], c->flip[2]);
        flupdate_pad_stick_dir(&dst->stick[0]);
        flupdate_pad_stick_dir(&dst->stick[1]);
    }
}

void mlPADGetALL(void) {
    int n;
    tarPADRead();
    NumOfValidPads = 0;
    for (n = 0; n < 4; n++) {
        const TARPAD *t = &tarpad_root[n];
        FLPAD *p = &flpad_adr[0][n];
        p->state = t->state; p->kind = t->kind; p->type = t->type;
        p->port = t->port; p->slot = t->slot; p->ext = t->ext; p->pad7 = t->pad7;
        if (p->type != 0 && p->type != 0x8000) NumOfValidPads++;
        p->stick[0] = t->stick[0];
        p->stick[1] = t->stick[1];
        memcpy(p->depth, t->depth, 16);
        flupdate_pad_button_data(p, t->sw);
        flupdate_pad_on_cnt(p);
        p->trg2 = p->trg;
    }
    flPADACRConf();
}
