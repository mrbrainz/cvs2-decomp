/* D63: frame-data harness on the native slice. One move by P1 against the standing training dummy (P2), one JSON
 * line per flip. Inert unless PORT_FD is set; boot_slice.c calls fd_on_input() after its pad script and fd_on_flip()
 * before each flip. Driver and summary: port/tools/fd_harness.py (definitions there and in docs/chardata.md D12).
 *
 *   PORT_FD=file.jsonl     output (one line per flip from the first input frame)
 *   PORT_FD_INPUT=tokens   P1 (port 0) raw pad masks, one game frame each: hex mask, "xN" repeats ("20,40,60+8000")
 *   PORT_FD_GUARD=n        P2's training guard mode Sys+0x12E[1] = n in the fight (grd_enable_ck src/dm.c, cmd_gc_check
 *                          src/cmd.c: 3 random guard, 8..12 guard + guard cancel); holding back on port 1 did not make
 *                          the dummy guard (2026-12-03)
 *   PORT_FD_DIST=n         before the input, P1 walks (right 0x20 / left 0x80) until P2 pos_x - P1 pos_x crosses n
 *   PORT_FD_START=flip     earliest flip to start (default 1950: in the P68 prefix P1 first walks at flip ~1923)
 *   PORT_FD_FRAMES=n       flips recorded after the last input frame (default 150), then the run exits 0
 *
 * Test aid as in the D12 live check: turbo off (Sys+0x117 = 0) in the fight scene, so one game update per flip.
 * PLW offsets (include/fields/PLW.txt): +4..7 routine_0..step (1/0/0/x = neutral, D12), +0x3E pos_x, +0x0B2 frm_time, +0x0B8 frame
 * (PL_FRAME, byte 9 atk_idx), +0x0B3 frm_flags, +0x144 vital, +0x14D hitstop, +0x14E hitstop2, +0x153 hit_flag,
 * +0x187 dm_kind, +0x18E guard_flag, +0x1A4 super_freeze, +0x210 anim_kind, +0x23C anim_no, +0x3A0 anim_kinds,
 * +0x0A0 cd (CHAR_DATA+0x14 anim file). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include "common.h"
#include "plw.h"

extern unsigned char SystemWork[];
void port_pad_set_keys(int port, unsigned buttons);

enum { WAIT, WALK, SETTLE, INPUT, RECORD };
static int state = WAIT, on = -1, idle, walk_dir, ninput, tok, tok_left, last_input_flip;
static unsigned masks[256], counts[256], start_flip = 1950, frames = 150, flip_n;
static long dist = -1, guard = -1;
static FILE *out;

static uint32_t rd32(uintptr_t a) { uint32_t v; memcpy(&v, (const void *)a, 4); return v; }
static int16_t rd16(uintptr_t a) { int16_t v; memcpy(&v, (const void *)a, 2); return v; }
static const unsigned char *plw(int slot) { return (const unsigned char *)player_work + 0x5D0 * slot; }
static int neutral(const unsigned char *w) { return w[4] == 1 && w[5] == 0 && w[6] == 0; }
static int gap(void) { return rd16((uintptr_t)plw(1) + 0x3E) - rd16((uintptr_t)plw(0) + 0x3E); }

static void init(void) {
    if (on >= 0) return;
    const char *p = getenv("PORT_FD");
    on = p && *p;
    if (!on) return;
    if (!(out = fopen(p, "w"))) { perror(p); exit(2); }
    if ((p = getenv("PORT_FD_GUARD"))) guard = atol(p);
    if ((p = getenv("PORT_FD_DIST"))) dist = atol(p);
    if ((p = getenv("PORT_FD_START"))) start_flip = (unsigned)atoi(p);
    if ((p = getenv("PORT_FD_FRAMES"))) frames = (unsigned)atoi(p);
    for (p = getenv("PORT_FD_INPUT"); p && *p && ninput < 256; ninput++) {
        char *e;
        masks[ninput] = (unsigned)strtoul(p, &e, 16);
        counts[ninput] = 1;
        if (*e == 'x') counts[ninput] = (unsigned)strtoul(e + 1, &e, 10);
        p = e + (*e == ',');
    }
    if (!ninput) { fputs("PORT_FD_INPUT: no input\n", stderr); exit(2); }
    printf("[fd] harness on: %d input tokens, guard %ld, dist %ld, start %u, frames %u\n", ninput, guard, dist, start_flip, frames);
}

/* pad for the frame after flip flip_n, from the state that flip shows */
void fd_on_input(void) {
    unsigned p0 = 0, p1 = 0;
    init();
    if (!on) return;
    if (getenv("PORT_FD_TRACE") && flip_n % 60 == 0)
        printf("[fd] flip %u state %d sys %d p1 %d/%d/%d p2 %d/%d/%d idle %d\n", flip_n, state, SystemWork[0], plw(0)[4],
               plw(0)[5], plw(0)[6], plw(1)[4], plw(1)[5], plw(1)[6], idle);
    /* the pad script drives the menus: Sys[0] is 2 from the versus screen on, before the last menu press */
    if (state == WAIT && (SystemWork[0] != 2 || flip_n < start_flip)) return;
    switch (state) {
    case WAIT:
        idle = neutral(plw(0)) && neutral(plw(1)) ? idle + 1 : 0;
        if (idle < 10) break;
        if (dist >= 0 && gap() != dist) { state = WALK; walk_dir = gap() > dist ? 1 : -1; }
        else { state = INPUT; tok = 0; tok_left = (int)counts[0]; }
        idle = 0;
        printf("[fd] flip %u: start, gap %d, chars %d %d\n", flip_n, gap(), (signed char)plw(0)[1], (signed char)plw(1)[1]);   /* PLW+0x001 char_id */
        if (state == INPUT) goto input;
        /* fall through */
    case WALK:
        if (walk_dir > 0 ? gap() <= dist : gap() >= dist) { state = SETTLE; printf("[fd] flip %u: walked, gap %d\n", flip_n, gap()); break; }
        p0 = walk_dir > 0 ? 0x20 : 0x80;
        break;
    case SETTLE:
        idle = neutral(plw(0)) && neutral(plw(1)) ? idle + 1 : 0;
        if (idle < 10) break;
        state = INPUT; tok = 0; tok_left = (int)counts[0];
        /* fall through */
    case INPUT:
    input:
        p0 = masks[tok];
        if (!--tok_left) {
            if (++tok == ninput) { state = RECORD; last_input_flip = (int)flip_n + 1; }   /* the flip of the frame that reads it */
            else tok_left = (int)counts[tok];
        }
        break;
    case RECORD:
        break;
    }
    port_pad_set_keys(0, p0);
    port_pad_set_keys(1, p1);
}

static void player(const unsigned char *w) {
    uintptr_t wa = (uintptr_t)w, frame = rd32(wa + 0xB8), cd = rd32(wa + 0xA0), anim = cd ? rd32(cd + 0x14) : 0;
    uintptr_t kinds = rd32(wa + 0x3A0);
    int kind = rd16(wa + 0x210), no = (int)rd32(wa + 0x23C);
    long rec = -1;
    if (anim && kinds && kind >= 0 && no >= 0) {
        uintptr_t start = anim + rd32(anim + rd32(kinds + 4 * kind) + 4 * no);
        rec = ((long)frame - (long)start) / 20;
    }
    fprintf(out, "{\"r\":[%d,%d,%d,%d],\"kind\":%d,\"no\":%d,\"rec\":%ld,\"off\":%ld,\"atk\":%d,\"flags\":%d,\"x\":%d,"
            "\"tm\":%d,\"vit\":%d,\"hs\":%d,\"hs2\":%d,\"hit\":%d,\"dmk\":%d,\"gf\":%d,\"sf\":%d}",
            (signed char)w[4], (signed char)w[5], (signed char)w[6], (signed char)w[7], kind, no, rec,
            anim && frame ? (long)(frame - anim) : -1L, frame ? ((const unsigned char *)frame)[9] : 0, w[0xB3],
            rd16(wa + 0x3E), (signed char)w[0xB2], rd16(wa + 0x144), (signed char)w[0x14D], (signed char)w[0x14E], (signed char)w[0x153],
            (signed char)w[0x187], (signed char)w[0x18E], (signed char)w[0x1A4]);
}

/* state after the frame's logic */
void fd_on_flip(void) {
    init();
    if (on <= 0) return;
    flip_n++;                                                 /* numbered from 1, as the parity trace's flips */
    if (SystemWork[0] == 2) {
        SystemWork[0x117] = 0;                                /* turbo off (D12 test aid) */
        if (guard >= 0) SystemWork[0x12E + 1] = (unsigned char)guard;   /* P2 guard mode (D59 test aid) */
    }
    if (state != INPUT && state != RECORD) return;
    fprintf(out, "{\"flip\":%u,\"input\":%d,\"p1\":", flip_n, state == INPUT || (int)flip_n == last_input_flip);
    player(plw(0));
    fputs(",\"p2\":", out);
    player(plw(1));
    fputs("}\n", out);
    if (state == RECORD && flip_n >= (unsigned)last_input_flip + frames) {
        fclose(out);
        printf("[fd] done at flip %u\n", flip_n);
        exit(0);
    }
}
