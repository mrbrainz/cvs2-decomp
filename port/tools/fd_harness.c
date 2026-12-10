/* D63: frame-data harness on the native slice. Moves by P1 against the standing training dummy (P2), one JSON line per
 * flip. Inert unless PORT_FD is set; boot_slice.c calls fd_on_input() after its pad script and fd_on_flip() before
 * each flip. Driver and summary: port/tools/fd_harness.py (definitions there and in docs/chardata.md D12).
 *
 *   PORT_FD=file.jsonl     output (one line per flip from each move's first input frame; "m" = move index)
 *   PORT_FD_INPUT=moves    moves separated by ';' (D64: several per boot), each "[gap/]tokens": P1 (port 0) raw pad
 *                          masks, one game frame each: hex mask, "xN" repeats ("20,40,60+8000"); gap overrides
 *                          PORT_FD_DIST for that move (-1 = no walk)
 *                          D82: "xw" holds a mask until P1 is hit or guards (routine_1 1; at most 120 frames); tokens
 *                          after '|' are P2's pad (port 1) from the move's first input frame on, as P1's but facing left,
 *                          and for that move the dummy is HUMAN (CS_Train_Work+2 = 4: training action,
 *                          src/traininginit.c; Sys+0x12C[1] is only its copy)
 *   PORT_FD_GUARD=n        P2's training guard mode Sys+0x12E[1] = n in the fight (grd_enable_ck src/dm.c, cmd_gc_check
 *                          src/cmd.c: 3 random guard, 8..12 guard + guard cancel); holding back on port 1 did not make
 *                          the dummy guard (2026-12-03)
 *   PORT_FD_DIST=n         before the input, P1 walks (right 0x20 / left 0x80) until P2 pos_x - P1 pos_x crosses n
 *   PORT_FD_START=flip     earliest flip to start (default 1950: in the P68 prefix P1 first walks at flip ~1923)
 *   PORT_FD_FRAMES=n       flips recorded at most after each move's last input frame (default 150; a move also ends
 *                          once both players have been neutral for 4 flips, from 10 flips on); after the last move the
 *                          run exits 0. A move that cannot start within 900 flips (both players never neutral, walk
 *                          never reaches the gap) is skipped with a "[fd] skip" line.
 *   PORT_FD_UNLOCK=mask    D79: from Sys[0] = 2 on (character select through the fight), Sys+0x168 0x49D4D8 |= mask
 *                          (hex): the available-character mask's second word (src/esel.c reads Sys+0x164 + id / 32);
 *                          the harness cards leave 0x2000 (Shin Akuma, 45) and 0x4000 (God Rugal, 46) clear (0x9FFF at
 *                          select, 2026-12-06), so the cursor skips their cells
 *   PORT_FD_SIDE=1         P88: the attacker is P2 (slot 1, port 1) and the dummy slot 0; everything above that says P1
 *                          means the attacker, "p1" in the JSON too
 *   PORT_FD_PLAIN=1        P88: no test aids (turbo, guard bar and stun as the game has them), so the pads alone replay
 *                          the run; a '|' move still makes the dummy HUMAN
 *   PORT_FD_VS=1           P225: a versus fight: both pads play, so a '|' move writes nothing to CS_Train_Work
 *   PORT_FD_SHELLS=1       D85: a move's record also waits until the attacker has no shell left ("sh" below), so a
 *                          projectile still flying never shows up in the next move's rows
 *   PORT_FD_PAD=file       P88: "flip mask0 mask1" whenever the pads the harness holds change; the flip is
 *                          PORT_BOOT_PAD's (port/tools/char_sweep.py writes the pad script from it)
 *                          and two moves in a row that cannot start end the run ("[fd] stuck at move N")
 *   PORT_FD_SELTRACE=1     D64: while Sys[0..3] = 2 1 1 1 (stage/groove/character/ratio select), one "[fd] sel" line
 *                          per flip: both slots' cursor_point 0x46A980 (x, y) and the 32 bytes of SelectWork 0x470230
 *
 * Test aid as in the D12 live check: turbo off (Sys+0x117 = 0) in the fight scene, so one game update per flip; and
 * P2's guard bar and stun counter reset before each move (begin_input).
 * PLW offsets (include/fields/PLW.txt): +4..7 routine_0..step (1/0/0/x = neutral, D12), +0x3E pos_x, +0x0B2 frm_time, +0x0B8 frame
 * (PL_FRAME, byte 9 atk_idx), +0x0B3 frm_flags, +0x144 vital, +0x14D hitstop, +0x14E hitstop2, +0x153 hit_flag,
 * +0x187 dm_kind, +0x18E guard_flag, +0x1A4 super_freeze, +0x042 pos_y,
 * +0x200 sp_id, strength, +0x210 anim_kind, +0x23C anim_no, +0x3A0 anim_kinds,
 * +0x0A0 cd (CHAR_DATA+0x14 anim file).
 * D85: "sh" lists the attacker's shells (projectiles) after the frame: every object on Hitck chain 0 (Pull_hitck(0, 0x80,
 * ...): the chain pshl_pl_check / pshl_pshl_check hit-check, src/dm.c) whose +0x018 owner is the attacker, as
 * [object address, frame offset in the anim file, frame byte 9 atk_idx, pos_x, pos_y, dir +0x0A4, the owner's dir,
 * then D86: the shell's tables as offsets in the hit file (cd+0x18): atk_tbl +0x170, hurt_sets +0x174, hurt_tbl[0]
 * +0x160 (pshl_tbl_set 0x299240, src/pl_2960A0.c), and +0x144 (the entry index pshl_tbl_set reads)]. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include "common.h"
#include "plw.h"

extern unsigned char SystemWork[];
extern SELECT_WORK SelectWork;
extern CS_TRAIN_WORK CS_Train_Work;
extern s32 cursor_point[][2];
extern void *Hitck_chain_top;
void port_pad_set_keys(int port, unsigned buttons);

enum { WAIT, WALK, SETTLE, INPUT, RECORD };
#define MAX_TOK 4096
#define MAX_MOVES 256
static int state = WAIT, on = -1, idle, quiet, walk_dir, walk_gap, walk_stall, mirror, ntok, nmoves, cur, tok, tok_left, last_input_flip, seltrace;
static unsigned masks[MAX_TOK], counts[MAX_TOK], start_flip = 1950, frames = 150, flip_n, wait_from;
static int move_tok[MAX_MOVES], move_end[MAX_MOVES], move_p2[MAX_MOVES], p2_tok, p2_left, human, action0;   /* tokens: P1 [tok, p2), P2 [p2, end) */
static long dist = -1, guard = -1, move_dist[MAX_MOVES];
static uint32_t unlock;
static FILE *out, *padlog;
static int me, plain, vs, last_skip = -2;        /* P88: the attacker's slot; no test aids; last move skipped in WAIT */
static int wait_shells, nsh;                     /* D85: PORT_FD_SHELLS; the attacker's shells this flip */

static uint32_t rd32(uintptr_t a) { uint32_t v; memcpy(&v, (const void *)a, 4); return v; }
static int16_t rd16(uintptr_t a) { int16_t v; memcpy(&v, (const void *)a, 2); return v; }
static const unsigned char *plw(int slot) { return (const unsigned char *)player_work + 0x5D0 * slot; }
static int neutral(const unsigned char *w) { return w[4] == 1 && w[5] == 0 && w[6] == 0; }
static int gap_x(void) { return rd16((uintptr_t)plw(!me) + 0x3E) - rd16((uintptr_t)plw(me) + 0x3E); }
/* D64: distance to the dummy; P1 can end a move on the right (a Shoryuken or a cross-up carries it through), then the
   walk and every pad mask are mirrored (mirror, set at each move's start) */
static int gap(void) { return mirror ? -gap_x() : gap_x(); }
static unsigned swap_lr(unsigned m) { return (m & ~0xA0u) | (m & 0x20 ? 0x80 : 0) | (m & 0x80 ? 0x20 : 0); }
static unsigned mirrored(unsigned m) { return mirror ? swap_lr(m) : m; }
#define UNTIL_HIT 0u          /* counts[]: "xw" */
static int tok_len(int t) { return counts[t] == UNTIL_HIT ? 120 : (int)counts[t]; }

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
    seltrace = getenv("PORT_FD_SELTRACE") != NULL;
    if ((p = getenv("PORT_FD_UNLOCK"))) unlock = (uint32_t)strtoul(p, NULL, 16);
    me = (p = getenv("PORT_FD_SIDE")) && *p == '1';
    plain = (p = getenv("PORT_FD_PLAIN")) && *p == '1';
    vs = (p = getenv("PORT_FD_VS")) && *p == '1';
    wait_shells = (p = getenv("PORT_FD_SHELLS")) && *p == '1';
    if ((p = getenv("PORT_FD_PAD")) && !(padlog = fopen(p, "w"))) { perror(p); exit(2); }
    p = getenv("PORT_FD_INPUT");
    while (p && *p && nmoves < MAX_MOVES) {
        const char *slash = strchr(p, '/'), *semi = strchr(p, ';');
        char *e;
        move_dist[nmoves] = dist;
        if (slash && (!semi || slash < semi)) { move_dist[nmoves] = strtol(p, NULL, 10); p = slash + 1; }
        move_tok[nmoves] = ntok;
        move_p2[nmoves] = -1;
        while (*p && *p != ';' && ntok < MAX_TOK) {
            masks[ntok] = (unsigned)strtoul(p, &e, 16);
            counts[ntok] = 1;
            if (e[0] == 'x' && e[1] == 'w') { counts[ntok] = UNTIL_HIT; e += 2; }
            else if (*e == 'x') counts[ntok] = (unsigned)strtoul(e + 1, &e, 10);
            ntok++;
            if (*e == '|') { move_p2[nmoves] = ntok; e++; }
            else if (*e && *e != ',' && *e != ';') { fprintf(stderr, "PORT_FD_INPUT: bad token at %.20s\n", e); exit(2); }
            p = e + (*e == ',');
        }
        move_end[nmoves] = ntok;
        if (move_p2[nmoves] < 0) move_p2[nmoves] = ntok;
        if (ntok > move_tok[nmoves]) nmoves++;
        p += *p == ';';
    }
    if (!nmoves) { fputs("PORT_FD_INPUT: no input\n", stderr); exit(2); }
    printf("[fd] harness on: %d moves, %d input tokens, guard %ld, dist %ld, start %u, frames %u, unlock %x\n", nmoves, ntok,
           guard, dist, start_flip, frames, (unsigned)unlock);
}

/* D64 test aid: each move starts against a fresh dummy, so guard damage and stun from earlier moves in the boot do not
   carry over (a guard crush or dizzy mid-run): P2 guard_bar +0x1A9 = its max +0x1A8 (gc_init 0x267990), stun counter
   +0x19E = 0 (what timer_dec_sub 0x268130 does after 180 quiet frames) */
static void begin_input(void) {
    unsigned char *w1 = (unsigned char *)player_work + 0x5D0 * !me;
    if (!plain) {
        w1[0x1A9] = w1[0x1A8];
        w1[0x19E] = 0;
    }
    state = INPUT; tok = move_tok[cur]; tok_left = tok_len(tok); quiet = 0;
    p2_tok = move_p2[cur];
    if (p2_tok < move_end[cur]) {
        unsigned char *w0 = (unsigned char *)player_work + 0x5D0 * me;
        if (!plain) w0[0x1A9] = w0[0x1A8];                               /* P1 guards here: a fresh guard bar too */
        p2_left = tok_len(p2_tok);
    }
}

static void finish(void) {
    fclose(out);
    if (padlog) fclose(padlog);
    fflush(NULL);                                             /* PORT_BOOT_STATE_HASH: exit does not flush (P200) */
    printf("[fd] done at flip %u\n", flip_n);
    exit(0);
}

static void next_move(void) {
    if (++cur >= nmoves) finish();
    state = WAIT; idle = 0; wait_from = flip_n;
}

/* pad for the frame after flip flip_n, from the state that flip shows */
void fd_on_input(void) {
    unsigned p0 = 0, p1 = 0;
    long d;
    init();
    if (!on) return;
    if (unlock && SystemWork[0] == 2) {                      /* D79 test aid: unlock characters (PORT_FD_UNLOCK) */
        uint32_t w;
        memcpy(&w, SystemWork + 0x168, 4);
        w |= unlock;
        memcpy(SystemWork + 0x168, &w, 4);
    }
    if (seltrace && SystemWork[0] == 2 && SystemWork[1] == 1 && SystemWork[2] == 1 && SystemWork[3] == 1) {
        const unsigned char *sw = (const unsigned char *)&SelectWork;
        int k;
        printf("[fd] sel %u %d %d %d %d", flip_n, (int)cursor_point[0][0], (int)cursor_point[0][1],
               (int)cursor_point[1][0], (int)cursor_point[1][1]);
        for (k = 0; k < 0x20; k++) printf(" %02x", sw[k]);
        putchar('\n');
    }
    if (getenv("PORT_FD_TRACE") && flip_n % 60 == 0)
        printf("[fd] flip %u state %d sys %d p1 %d/%d/%d p2 %d/%d/%d idle %d\n", flip_n, state, SystemWork[0], plw(0)[4],
               plw(0)[5], plw(0)[6], plw(1)[4], plw(1)[5], plw(1)[6], idle);
    /* the pad script drives the menus: Sys[0] is 2 from the versus screen on, before the last menu press */
    if (state == WAIT && (SystemWork[0] != 2 || flip_n < start_flip)) return;
    if (!wait_from) wait_from = flip_n;
    if (state <= SETTLE && flip_n - wait_from > 900) {
        printf("[fd] skip move %d at flip %u: state %d, gap %d\n", cur, flip_n, state, gap());
        if (padlog && state == WAIT && cur == last_skip + 1) {   /* P88: the move before last_skip holds the fight */
            printf("[fd] stuck at move %d\n", cur);
            finish();
        }
        last_skip = state == WAIT ? cur : -2;
        next_move();
        goto pads;                                           /* both pads released */
    }
    d = move_dist[cur];
    switch (state) {
    case WAIT:
        idle = neutral(plw(me)) && neutral(plw(!me)) ? idle + 1 : 0;
        if (idle < 10) break;
        mirror = gap_x() < 0;
        if (d >= 0 && gap() != d) { state = WALK; walk_dir = gap() > d ? 1 : -1; walk_gap = gap(); walk_stall = 0; }
        else begin_input();
        idle = 0;
        printf("[fd] flip %u: move %d start, gap %d%s, chars %d %d\n", flip_n, cur, gap(), mirror ? " (P1 on the right, mirrored)" : "", (signed char)plw(me)[1],
               (signed char)plw(!me)[1]);   /* PLW+0x001 char_id */
        if (state == INPUT) goto input;
        /* fall through */
    case WALK:
        if (walk_dir > 0 ? gap() <= d : gap() >= d) { state = SETTLE; printf("[fd] flip %u: walked, gap %d\n", flip_n, gap()); break; }
        /* the gap stopped changing (pushboxes touch, or the stage corner): settle at the gap reached; it is in the JSON */
        walk_stall = gap() == walk_gap ? walk_stall + 1 : 0;
        walk_gap = gap();
        if (walk_stall >= 20) { state = SETTLE; printf("[fd] flip %u: walk stopped, gap %d\n", flip_n, gap()); break; }
        p0 = walk_dir > 0 ? 0x20 : 0x80;
        break;
    case SETTLE:
        idle = neutral(plw(me)) && neutral(plw(!me)) ? idle + 1 : 0;
        if (idle < 10) break;
        begin_input();
        /* fall through */
    case INPUT:
    input:
        if (counts[tok] == UNTIL_HIT && plw(me)[5] == 1) tok_left = 1;   /* this frame is the last one held */
        p0 = masks[tok];
        if (!--tok_left) {
            if (++tok == move_p2[cur]) { state = RECORD; last_input_flip = (int)flip_n + 1; }   /* the flip of the frame that reads it */
            else tok_left = tok_len(tok);
        }
        break;
    case RECORD:
        break;
    }
    if ((state == INPUT || state == RECORD) && p2_tok < move_end[cur]) {   /* D82: P2 attacks */
        p1 = swap_lr(masks[p2_tok]);
        if (!--p2_left && ++p2_tok < move_end[cur]) p2_left = tok_len(p2_tok);
    }
pads:
    p0 = mirrored(p0);
    p1 = mirrored(p1);
    port_pad_set_keys(me, p0);
    port_pad_set_keys(!me, p1);
    if (padlog) {
        static unsigned last[2];
        unsigned now[2];
        now[me] = p0; now[!me] = p1;
        if (now[0] != last[0] || now[1] != last[1]) {
            fprintf(padlog, "%u %x %x\n", flip_n, now[0], now[1]);
            fflush(padlog);                                   /* a trap must not lose the script that led to it */
            last[0] = now[0]; last[1] = now[1];
        }
    }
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
    fprintf(out, "{\"r\":[%d,%d,%d,%d],\"kind\":%d,\"no\":%d,\"rec\":%ld,\"off\":%ld,\"atk\":%d,\"flags\":%d,\"x\":%d,\"y\":%d,"
            "\"tm\":%d,\"vit\":%d,\"hs\":%d,\"hs2\":%d,\"hit\":%d,\"dmk\":%d,\"gf\":%d,\"sf\":%d,"
            "\"sid\":%d,\"str\":%d}",
            (signed char)w[4], (signed char)w[5], (signed char)w[6], (signed char)w[7], kind, no, rec,
            anim && frame ? (long)(frame - anim) : -1L, frame ? ((const unsigned char *)frame)[9] : 0, w[0xB3],
            rd16(wa + 0x3E), rd16(wa + 0x42), (signed char)w[0xB2], rd16(wa + 0x144), (signed char)w[0x14D], (signed char)w[0x14E], (signed char)w[0x153],
            (signed char)w[0x187], (signed char)w[0x18E], (signed char)w[0x1A4],
            rd16(wa + 0x200), (signed char)((const PLW *)w)->strength);
}

static int shells(const unsigned char *w) {    /* D85: see the header; -> number of shells */
    int n = 0;
    uintptr_t o;
    fputs(",\"sh\":[", out);
    for (o = (uintptr_t)Hitck_chain_top; o; o = rd32(o + 0xC)) {
        uintptr_t frame = rd32(o + 0xB8), cd = rd32(o + 0xA0), anim = cd ? rd32(cd + 0x14) : 0;
        if (rd32(o + 0x18) != (uint32_t)(uintptr_t)w) continue;
        uintptr_t hit = cd ? rd32(cd + 0x18) : 0;
        fprintf(out, "%s[%lu,%ld,%d,%d,%d,%d,%d,%ld,%ld,%ld,%d]", n++ ? "," : "", (unsigned long)o,
                anim && frame ? (long)(frame - anim) : -1L, frame ? ((const unsigned char *)frame)[9] : 0,
                rd16(o + 0x3E), rd16(o + 0x42), ((const signed char *)o)[0xA4], ((const signed char *)w)[0xA4],
                hit ? (long)(rd32(o + 0x170) - hit) : -1L, hit ? (long)(rd32(o + 0x174) - hit) : -1L,
                hit ? (long)(rd32(o + 0x160) - hit) : -1L, rd16(o + 0x144));
    }
    fputc(']', out);
    return n;
}

/* state after the frame's logic */
void fd_on_flip(void) {
    init();
    if (on <= 0) return;
    flip_n++;                                                 /* numbered from 1, as the parity trace's flips */
    if (SystemWork[0] == 2) {
        if (!plain) SystemWork[0x117] = 0;                                /* turbo off (D12 test aid) */
        if (!vs && (state != WAIT || flip_n >= start_flip)) {          /* D82: the dummy is HUMAN only for moves with a P2 pad */
            unsigned char *train = (unsigned char *)&CS_Train_Work;
            int want = move_p2[cur] < move_end[cur];
            if (want != human) {
                if (want) action0 = train[2];
                train[2] = (unsigned char)(want ? 4 : action0);
                human = want;
                printf("[fd] flip %u: P2 training action %d, is_cpu %d\n", flip_n, train[2], plw(!me)[0x549]);
            }
        }
        if (guard >= 0) SystemWork[0x12E + !me] = (unsigned char)guard;   /* P2 guard mode (D59 test aid) */
    }
    if (state != INPUT && state != RECORD) return;
    fprintf(out, "{\"flip\":%u,\"m\":%d,\"input\":%d,\"p1\":", flip_n, cur, state == INPUT || (int)flip_n == last_input_flip);
    player(plw(me));
    fputs(",\"p2\":", out);
    player(plw(!me));
    nsh = shells(plw(me));
    fputs("}\n", out);
    quiet = neutral(plw(me)) && neutral(plw(!me)) && !(wait_shells && nsh) ? quiet + 1 : 0;
    /* a move ends after PORT_FD_FRAMES flips, or once both players have been neutral for 4 flips from 10 flips after
       its last input frame (D64: shorter runs; summary() needs only each side's first neutral flip) */
    if (state == RECORD && (flip_n >= (unsigned)last_input_flip + frames
                            || (flip_n >= (unsigned)last_input_flip + 10 && quiet >= 4))) next_move();
}
