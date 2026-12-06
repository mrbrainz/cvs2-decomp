/* P190: the host side of the module's pad import (port/shims/host_pad.c port_pad_poll). Each pad poll the module asks
 * for both pads; this reads the keyboard and gamepads with the recomp's map (shims/host_pad_sdl.c, PORT_INPUT) and
 * writes per port a u32 libpad button mask and four stick bytes (rx ry lx ly) at the guest offset: 16 bytes. Answers -1
 * (module keeps its scripted or idle input) with PORT_HEADLESS=1 or without SDL3. Escape ends the run, as closing the
 * window does (wasm_host_hal.c). PORT_PAD_RECORD=file records the live input as a pad script (P209, below). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "wasm_host.h"
#include "port_pad_sdl.h"
#include "port_padscript.h"

/* ---- P209: PORT_PAD_RECORD=file ----------------------------------------------------------------------- *
 * Records the live input of a run as a PORT_BOOT_PAD script (port/include/port_padscript.h), both ports, from the
 * first frame, written on exit (window close, Escape, frame limit, a player error; not after a crash signal or a
 * freeze). While recording, input is read once a frame: every pad read of a frame sees the same buttons, as a replayed
 * script gives them (the script is applied once a frame, port_on_input), and the sticks read as centred, since a
 * script has no stick bytes. The buttons the game reads in the frame the host counts as C (nh_current_frame, after
 * C port_host_frame calls) are the ones a replay applies at flip C. Replay it with the player's defaults for the flows
 * a pad script changes: PORT_SAVE_FLOW=desktop PORT_STAFF_CREDIT=1 PORT_BOOT_PAD="$(cat file)".
 * Test aid: PORT_PAD_RECORD_TEST=<script> stands in for the devices (also headless), so a scripted run goes through
 * the live path and the recorder (tools/pad_record_test.sh). */
static const char *rec_path;
static PortPadRun *rec_runs;
static size_t rec_n, rec_cap;
static uint32_t rec_frame = UINT32_MAX, rec_last;
static unsigned rec_b[2];

static void rec_write(void) {
    char tmp[1100];
    FILE *f;
    size_t n;
    snprintf(tmp, sizeof tmp, "%s.tmp", rec_path);
    if (!(f = fopen(tmp, "w"))) { fprintf(stderr, "[pad-host] cannot write %s\n", tmp); return; }
    n = port_pad_script_write(f, rec_runs, rec_n, rec_last + 1);
    if (fclose(f) || rename(tmp, rec_path)) { remove(tmp); fprintf(stderr, "[pad-host] cannot save %s\n", rec_path); return; }
    fprintf(stderr, "[pad-host] recorded flips 1-%u: %zu entries in %s\n", rec_last, n, rec_path);
}

static int recording(void) {
    static int on = -1;
    if (on < 0) {
        const char *e = getenv("PORT_PAD_RECORD"), *pad = getenv("PORT_BOOT_PAD");
        on = e && *e;
        if (on && pad && *pad) { fprintf(stderr, "[pad-host] PORT_PAD_RECORD ignored: PORT_BOOT_PAD drives the pads\n"); on = 0; }
        if (on) { rec_path = e; atexit(rec_write); fprintf(stderr, "[pad-host] recording input to %s\n", e); }
    }
    return on;
}

static void rec_add(uint32_t flip, const unsigned b[2]) {
    if (flip == 0) return;   /* reads before the first frame: no script flip reaches them */
    rec_last = flip;
    if (rec_n && rec_runs[rec_n - 1].buttons[0] == b[0] && rec_runs[rec_n - 1].buttons[1] == b[1]) return;
    if (!rec_n && !b[0] && !b[1]) return;
    if (rec_n == rec_cap) {
        rec_cap = rec_cap ? rec_cap * 2 : 4096;
        if (!(rec_runs = realloc(rec_runs, rec_cap * sizeof *rec_runs))) { fprintf(stderr, "[pad-host] out of memory\n"); abort(); }
    }
    rec_runs[rec_n].flip = flip; rec_runs[rec_n].buttons[0] = b[0]; rec_runs[rec_n].buttons[1] = b[1];
    rec_n++;
}

int32_t nh_pad_read(uint32_t out) {
    static int headless = -1;
    unsigned b[2];
    unsigned char ax[2][4], *p;
    if ((uint64_t)out + 16 > nh_mem_size()) { fprintf(stderr, "[pad-host] read outside memory\n"); abort(); }
    if (headless < 0) { const char *h = getenv("PORT_HEADLESS"); headless = h && *h == '1'; }
    if (recording()) {
        uint32_t now = nh_current_frame();
        const char *test = getenv("PORT_PAD_RECORD_TEST");
        if (headless && !(test && *test)) return -1;
        if (now != rec_frame) {   /* first read of this frame: read the devices, keep it for the frame */
            if (test && *test) port_pad_script_held(test, now, rec_b);   /* test aid: a script stands in for the devices */
            else if (port_pad_sdl_read(rec_b, ax)) return -1;
            if (now == 0) rec_b[0] = rec_b[1] = 0;   /* no script flip reaches the reads before the first frame */
            rec_frame = now;
            rec_add(now, rec_b);
        }
        b[0] = rec_b[0]; b[1] = rec_b[1];
        memset(ax, 0x80, sizeof ax);
    } else if (headless || port_pad_sdl_read(b, ax)) return -1;
    if (!headless && port_pad_sdl_quit()) { fprintf(stderr, "[pad-host] quit\n"); exit(0); }
    p = nh_mem() + out;
    memcpy(p, &b[0], 4); memcpy(p + 4, ax[0], 4);
    memcpy(p + 8, &b[1], 4); memcpy(p + 12, ax[1], 4);
    return 0;
}
