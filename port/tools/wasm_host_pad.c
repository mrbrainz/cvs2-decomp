/* P190: the host side of the module's pad import (port/shims/host_pad.c port_pad_poll). Each pad poll the module asks
 * for both pads; this reads the keyboard and gamepads (shims/host_pad_sdl.c: PORT_INPUT, game.ini bindings) and
 * writes per port a u32 libpad button mask and four stick bytes (rx ry lx ly) at the guest offset: 16 bytes. Answers -1
 * (module keeps its scripted or idle input) with PORT_HEADLESS=1 or without SDL3. F12 ends the run, as closing the
 * window does; Escape asks first (wasm_host_hal.c). PORT_PAD_RECORD=file records the live input as a pad script (P209, below). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "wasm_host.h"
#include "port_pad_sdl.h"
#include "port_padscript.h"

/* ---- P209: PORT_PAD_RECORD=file ----------------------------------------------------------------------- *
 * Records the live input of a run as a PORT_BOOT_PAD script (port/include/port_padscript.h), both ports, from the
 * first frame, written on exit (window close, F12 or Escape, frame limit, a player error; not after a crash signal or a
 * freeze). While recording, input is read once a frame: every pad read of a frame sees the same buttons, as a replayed
 * script gives them (the script is applied once a frame, port_on_input), and the sticks read as centred, since a
 * script has no stick bytes. The buttons the game reads in the frame the host counts as C (nh_current_frame, after
 * C port_host_frame calls) are the ones a replay applies at flip C. Replay it with the player's defaults for the flows
 * a pad script changes: PORT_SAVE_FLOW=desktop PORT_STAFF_CREDIT=1 PORT_BOOT_PAD="$(cat file)".
 * Test aid: PORT_PAD_RECORD_TEST=<script> stands in for the devices (also headless), so a scripted run goes through
 * the live path and the recorder (tools/pad_record_test.sh).
 *
 * P208: a player (unless PORT_NO_REPORTS) always records in memory, for the reports (wasm_host_player.c nh_report calls
 * nh_pad_report). The sticks stay live there: the game takes the lever from them, so their bytes are recorded too, in
 * sticks.txt beside pad.txt ("flip:port:frames:rrrrllll" a line: rx ry lx ly in hex; flips not listed are centred; no
 * file when the sticks never moved).
 * P230: nh_pad_rumble is the module's motor import (shims/host_pad.c scePadSetActDirect, live pads only): it drives
 * the gamepad of that port, and nothing headless or while a stand-in (PORT_PAD_REPLAY, PORT_PAD_RECORD_TEST) plays.
 * PORT_PAD_REPLAY=pad.txt plays such a recording back through this live path, also headless, with the sticks.txt
 * beside it (tools/report_replay.py). Nothing the guest sees says a script is running, so the save flow and the staff
 * credit stay the player's; a long session does not have to fit in the environment either. */
static const char *rec_path;
static PortPadRun *rec_runs;
static size_t rec_n, rec_cap;
typedef struct StickRun { uint32_t flip; unsigned char ax[2][4]; } StickRun;
static StickRun *rec_sticks;
static size_t rec_ns, rec_scap;
static uint32_t rec_frame = UINT32_MAX, rec_last;
static unsigned rec_b[2];
static unsigned char rec_ax[2][4];
static const unsigned char centred[2][4] = { { 0x80, 0x80, 0x80, 0x80 }, { 0x80, 0x80, 0x80, 0x80 } };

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
        else if (nh_player_mode() && nh_reports_on()) on = 1;   /* P208: in memory, for a report */
    }
    return on;
}

/* room for one more element, or no more recording (a player's game must not stop for it) */
static int rec_room(void **p, size_t n, size_t *cap, size_t size) {
    void *q;
    size_t c = *cap ? *cap * 2 : 4096;
    if (n < *cap) return 1;
    if (!(q = realloc(*p, c * size))) return 0;
    *p = q; *cap = c;
    return 1;
}

static void rec_add(uint32_t flip, const unsigned b[2], unsigned char ax[2][4]) {
    static int full;
    if (flip == 0 || full) return;   /* reads before the first frame: no script flip reaches them */
    if ((rec_n ? rec_runs[rec_n - 1].buttons[0] != b[0] || rec_runs[rec_n - 1].buttons[1] != b[1] : b[0] || b[1])) {
        if (!rec_room((void **)&rec_runs, rec_n, &rec_cap, sizeof *rec_runs)) goto out;
        rec_runs[rec_n].flip = flip; rec_runs[rec_n].buttons[0] = b[0]; rec_runs[rec_n].buttons[1] = b[1];
        rec_n++;
    }
    if (memcmp(rec_ns ? rec_sticks[rec_ns - 1].ax : centred, ax, 8)) {
        if (!rec_room((void **)&rec_sticks, rec_ns, &rec_scap, sizeof *rec_sticks)) goto out;
        rec_sticks[rec_ns].flip = flip; memcpy(rec_sticks[rec_ns].ax, ax, 8);
        rec_ns++;
    }
    rec_last = flip;
    return;
out:
    full = 1;
    fprintf(stderr, "[pad-host] out of memory: input recorded to flip %u only\n", rec_last);
}

/* P208: the session so far as dir/pad.txt and, when a stick moved, dir/sticks.txt. Called once, by the report writer
   (any thread; the game's is stopped). Nothing when PORT_BOOT_PAD drives the pads: report.txt has that script. */
void nh_pad_report(const char *dir) {
    const char *pad = getenv("PORT_BOOT_PAD");
    char path[1400];
    size_t i;
    int k;
    FILE *f;
    if (!recording() || (pad && *pad)) return;
    snprintf(path, sizeof path, "%s/pad.txt", dir);
    if ((f = fopen(path, "w"))) { port_pad_script_write(f, rec_runs, rec_n, rec_last + 1); fclose(f); }
    snprintf(path, sizeof path, "%s/sticks.txt", dir);
    if (!rec_ns || !(f = fopen(path, "w"))) return;
    for (i = 0; i < rec_ns; i++) {
        uint32_t to = i + 1 < rec_ns ? rec_sticks[i + 1].flip : rec_last + 1;
        for (k = 0; k < 2; k++) {
            const unsigned char *a = rec_sticks[i].ax[k];
            if (memcmp(a, centred[k], 4))
                fprintf(f, "%u:%d:%u:%02x%02x%02x%02x\n", rec_sticks[i].flip, k, to - rec_sticks[i].flip, a[0], a[1], a[2], a[3]);
        }
    }
    fclose(f);
}

/* ---- PORT_PAD_REPLAY: one entry per flip, filled from the two files at the first read ---- */
typedef struct ReplayFlip { unsigned b[2]; unsigned char ax[2][4]; } ReplayFlip;
static ReplayFlip *rep;
static uint32_t rep_n;

static void replay_bad(const char *path, const char *why) {
    fprintf(stderr, "[pad-host] PORT_PAD_REPLAY %s: %s\n", path, why);
    exit(2);
}
static void replay_reach(const char *path, unsigned at, unsigned len) {
    uint64_t end = (uint64_t)at + len;
    uint32_t i;
    if (end > 60u * 3600 * 48) replay_bad(path, "flip out of range");
    if (end <= rep_n) return;
    if (!(rep = realloc(rep, end * sizeof *rep))) replay_bad(path, "out of memory");
    for (i = rep_n; i < end; i++) { rep[i].b[0] = rep[i].b[1] = 0; memcpy(rep[i].ax, centred, 8); }
    rep_n = (uint32_t)end;
}
static void replay_load(const char *path) {
    char sticks[1400];
    const char *slash = strrchr(path, '/');
    unsigned at, mask, len, port, a[4], i;
    int c, k;
    FILE *f = fopen(path, "r");
    if (!f) replay_bad(path, "cannot open");
    while (fscanf(f, "%u:%x:%u", &at, &mask, &len) == 3) {
        port = 2;
        if ((c = fgetc(f)) == ':') { if (fscanf(f, "%u", &port) != 1) replay_bad(path, "bad port"); c = fgetc(f); }
        replay_reach(path, at, len);
        for (i = at; i < at + len; i++)
            for (k = 0; k < 2; k++)
                if (port > 1 || port == (unsigned)k) rep[i].b[k] |= mask;
        if (c != ',') { if (c != EOF) ungetc(c, f); break; }
    }
    while ((c = fgetc(f)) == '\n' || c == '\r' || c == ' ') {}
    if (c != EOF) replay_bad(path, "not a pad script");
    fclose(f);
    snprintf(sticks, sizeof sticks, "%.*ssticks.txt", slash ? (int)(slash - path + 1) : 0, path);
    if (!(f = fopen(sticks, "r"))) return;
    while ((c = fscanf(f, "%u:%u:%u:%2x%2x%2x%2x", &at, &port, &len, &a[0], &a[1], &a[2], &a[3])) == 7) {
        if (port > 1) replay_bad(sticks, "bad port");
        replay_reach(sticks, at, len);
        for (i = at; i < at + len; i++)
            for (k = 0; k < 4; k++) rep[i].ax[port][k] = (unsigned char)a[k];
    }
    if (c != EOF) replay_bad(sticks, "bad line");
    fclose(f);
}

/* Input of frame `now` from a stand-in for the devices: 1 = given, 0 = none set. */
static int stand_in(uint32_t now, unsigned b[2], unsigned char ax[2][4]) {
    static const char *test, *replay;
    static int init;
    if (!init) {
        init = 1;
        if ((test = getenv("PORT_PAD_RECORD_TEST")) && !*test) test = NULL;
        if ((replay = getenv("PORT_PAD_REPLAY")) && !*replay) replay = NULL;
        if (replay) { replay_load(replay); fprintf(stderr, "[pad-host] replaying %s\n", replay); }
    }
    memcpy(ax, centred, 8);
    b[0] = b[1] = 0;
    if (replay) { if (now < rep_n) { memcpy(b, rep[now].b, sizeof rep[now].b); memcpy(ax, rep[now].ax, 8); } return 1; }
    if (test) { port_pad_script_held(test, now, b); return 1; }
    return 0;
}

int32_t nh_pad_read(uint32_t out) {
    static int headless = -1;
    uint32_t now = nh_current_frame();
    unsigned b[2];
    unsigned char ax[2][4], *p;
    if ((uint64_t)out + 16 > nh_mem_size()) { fprintf(stderr, "[pad-host] read outside memory\n"); abort(); }
    if (headless < 0) { const char *h = getenv("PORT_HEADLESS"); headless = h && *h == '1'; }
    if (recording()) {
        if (now != rec_frame) {   /* first read of this frame: read the devices, keep it for the frame */
            if (!stand_in(now, rec_b, rec_ax) && (headless || port_pad_sdl_read(rec_b, rec_ax))) return -1;
            if (now == 0) rec_b[0] = rec_b[1] = 0;   /* no script flip reaches the reads before the first frame */
            if (now == 0 || rec_path) memcpy(rec_ax, centred, 8);   /* a PORT_PAD_RECORD script has no sticks */
            rec_frame = now;
            rec_add(now, rec_b, rec_ax);
        }
        b[0] = rec_b[0]; b[1] = rec_b[1];
        memcpy(ax, rec_ax, 8);
    } else if (!stand_in(now, b, ax) && (headless || port_pad_sdl_read(b, ax))) return -1;
    if (!headless && port_pad_sdl_quit()) { fprintf(stderr, "[pad-host] quit\n"); exit(0); }
    p = nh_mem() + out;
    memcpy(p, &b[0], 4); memcpy(p + 4, ax[0], 4);
    memcpy(p + 8, &b[1], 4); memcpy(p + 12, ax[1], 4);
    return 0;
}

/* P230: small motor on/off, large 0..255, as the game sends them (src/vib.c Vib_execute). */
static int rumbled;
static unsigned said;
static void rumble_stop(void) { port_pad_sdl_rumble(0, 0, 0); port_pad_sdl_rumble(1, 0, 0); }
void nh_pad_rumble(uint32_t port, uint32_t small_on, uint32_t large) {
    static int off = -1;
    if (off < 0) {
        const char *h = getenv("PORT_HEADLESS"), *r = getenv("PORT_PAD_REPLAY"), *t = getenv("PORT_PAD_RECORD_TEST");
        off = (h && *h == '1') || (r && *r) || (t && *t);
    }
    if (off || port > 1) return;
    if (!rumbled && (small_on || large)) { rumbled = 1; atexit(rumble_stop); }
    if (port_pad_sdl_rumble((int)port, small_on ? 1 : 0, (int)(large > 255 ? 255 : large)) != 1 && (small_on || large) &&
        !(said & (1u << port))) {
        said |= 1u << port;   /* once a port: a keyboard player or a pad without motors */
        fprintf(stderr, "[pad-host] P%u rumble: no gamepad with motors on this port\n", port + 1);
    }
}
