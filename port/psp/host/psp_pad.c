/* PSP 6-button input mapper (compiled with clang, o32). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "psp_pad.h"

static PspPadConfig pad_cfg = {
    PSP_PAD_MACRO_NONE,
    PSP_PAD_MACRO_NONE,
    16,
    0,
    PSP_PAD_NUB_AUTO,
    0
};
int psp_pad_nub_auto;

static PspPadState pad_cur = {
    0,
    { 0x80, 0x80, 0x80, 0x80 },
    0,
    0,
    0
};

static uint8_t prev_combo;
static uint8_t stretch_toggle_pending;

void psp_pad_config_default(PspPadConfig *cfg) {
    if (!cfg) return;
    cfg->macro_l = PSP_PAD_MACRO_NONE;
    cfg->macro_r = PSP_PAD_MACRO_NONE;
    cfg->analog_deadzone = 16;
    cfg->stretch_mode = 0;
    cfg->nub = PSP_PAD_NUB_AUTO;
    cfg->dpad_fix = 0;
}

static uint8_t parse_macro(const char *v) {
    if (!v) return PSP_PAD_MACRO_NONE;
    if (strcmp(v, "3p") == 0 || strcmp(v, "3P") == 0) return PSP_PAD_MACRO_3P;
    if (strcmp(v, "3k") == 0 || strcmp(v, "3K") == 0) return PSP_PAD_MACRO_3K;
    return PSP_PAD_MACRO_NONE;
}

int psp_pad_load_settings(PspPadConfig *cfg, const char *path) {
    FILE *f;
    char line[128];
    if (!cfg || !path) return -1;
    f = fopen(path, "r");
    if (!f) return -1;
    while (fgets(line, sizeof line, f)) {
        char *eq, *end = line + strlen(line);
        while (end > line && (end[-1] == '\n' || end[-1] == '\r' || end[-1] == ' ' || end[-1] == '\t'))
            *--end = 0;
        if (!line[0] || line[0] == '#') continue;
        eq = strchr(line, '=');
        if (!eq) continue;
        *eq = 0;
        if (strcmp(line, "pad_l") == 0)
            cfg->macro_l = parse_macro(eq + 1);
        else if (strcmp(line, "pad_r") == 0)
            cfg->macro_r = parse_macro(eq + 1);
        else if (strcmp(line, "pad_deadzone") == 0) {
            long dz = strtol(eq + 1, NULL, 10);
            if (dz < 0) dz = 0;
            if (dz > 127) dz = 127;
            cfg->analog_deadzone = (uint8_t)dz;
        } else if (strcmp(line, "stretch") == 0) {
            cfg->stretch_mode = (eq[1] != '0' && eq[1] != '\0') ? 1 : 0;
        }
    }
    fclose(f);
    return 0;
}

void psp_pad_set_config(const PspPadConfig *cfg) {
    if (!cfg) return;
    pad_cfg = *cfg;
    pad_cur.stretch_mode = cfg->stretch_mode ? 1 : 0;
}

void psp_pad_get_config(PspPadConfig *cfg) {
    if (!cfg) return;
    *cfg = pad_cfg;
}

static struct { uint32_t last, prev, held_back; unsigned gap; } br;   /* psp_pad_bridge */

void psp_pad_reset_state(void) {
    memset(&pad_cur, 0, sizeof pad_cur);
    pad_cur.axes[0] = 0x80;
    pad_cur.axes[1] = 0x80;
    pad_cur.axes[2] = 0x80;
    pad_cur.axes[3] = 0x80;
    pad_cur.stretch_mode = pad_cfg.stretch_mode ? 1 : 0;
    prev_combo = 0;
    memset(&br, 0, sizeof br);
    stretch_toggle_pending = 0;
}

static uint16_t trigger_bits(uint8_t macro, uint16_t default_bit) {
    if (macro == PSP_PAD_MACRO_3P) return PS2_HARD_3P;
    if (macro == PSP_PAD_MACRO_3K) return PS2_HARD_3K;
    return default_bit;
}

static uint8_t apply_deadzone(uint8_t v, uint8_t dz) {
    int d = (int)v - 0x80;
    if (d < 0) d = -d;
    return (d < (int)dz) ? 0x80 : v;
}

#define DPAD (PSP_PAD_CTRL_UP | PSP_PAD_CTRL_DOWN | PSP_PAD_CTRL_LEFT | PSP_PAD_CTRL_RIGHT)

/* The nub as d-pad bits: eight equal sectors, past 48 of 128 from the centre (a worn nub rests as far as 30 off). */
static uint32_t nub_dirs(uint8_t lx, uint8_t ly) {
    int x = (int)lx - 0x80, y = (int)ly - 0x80, ax = x < 0 ? -x : x, ay = y < 0 ? -y : y;
    uint32_t d = 0;
    if (x * x + y * y < 48 * 48) return 0;
    if (ax * 1000 > ay * 414) d |= x < 0 ? PSP_PAD_CTRL_LEFT : PSP_PAD_CTRL_RIGHT;   /* tan 22.5 */
    if (ay * 1000 > ax * 414) d |= y < 0 ? PSP_PAD_CTRL_UP : PSP_PAD_CTRL_DOWN;
    return d;
}

static int nub_on(void) {
    return pad_cfg.nub == PSP_PAD_NUB_ON || (pad_cfg.nub == PSP_PAD_NUB_AUTO && psp_pad_nub_auto);
}

/* dpad_fix: a worn d-pad (a PSP-1000's, 2026-12-11: 0 of 27 fireballs had their diagonal) gives down, nothing for 1-3
   frames, then left. When down and left / right follow each other in at most BRIDGE neutral frames, the first frame of
   the second one is sent as the diagonal. An attack pressed on that frame waits for the next, so the motion ends on
   the side as it was played. */
#define BRIDGE 6
#define ATTACKS (PSP_PAD_CTRL_SQUARE | PSP_PAD_CTRL_TRIANGLE | PSP_PAD_CTRL_CROSS | PSP_PAD_CTRL_CIRCLE | \
                 PSP_PAD_CTRL_LTRIGGER | PSP_PAD_CTRL_RTRIGGER)

uint32_t psp_pad_bridge(uint32_t buttons) {
    const uint32_t side = PSP_PAD_CTRL_LEFT | PSP_PAD_CTRL_RIGHT;
    uint32_t dir = buttons & DPAD, out = buttons | br.held_back;
    br.held_back = 0;
    if (!dir) {
        if (br.gap <= BRIDGE) br.gap++;
    } else {
        if (br.gap <= BRIDGE && ((br.last == PSP_PAD_CTRL_DOWN && (dir == PSP_PAD_CTRL_LEFT || dir == PSP_PAD_CTRL_RIGHT)) ||
                                 (dir == PSP_PAD_CTRL_DOWN && br.last && !(br.last & ~side)))) {
            br.held_back = buttons & ~br.prev & ATTACKS;
            out = (out & ~br.held_back) | br.last;
        }
        br.last = dir;
        br.gap = 0;
    }
    br.prev = buttons;
    return out;
}

void psp_pad_decode(const PspPlatCtrl *raw, PspPadState *out) {
    static const struct { uint32_t psp; uint16_t ps2; } map[] = {
        { PSP_PAD_CTRL_UP,       PS2_HARD_UP },
        { PSP_PAD_CTRL_DOWN,     PS2_HARD_DOWN },
        { PSP_PAD_CTRL_LEFT,     PS2_HARD_LEFT },
        { PSP_PAD_CTRL_RIGHT,    PS2_HARD_RIGHT },
        { PSP_PAD_CTRL_SQUARE,   PS2_HARD_SQUARE },   /* LP */
        { PSP_PAD_CTRL_TRIANGLE, PS2_HARD_TRIANGLE }, /* MP */
        { PSP_PAD_CTRL_CROSS,    PS2_HARD_CROSS },    /* LK */
        { PSP_PAD_CTRL_CIRCLE,   PS2_HARD_CIRCLE },   /* MK */
        { PSP_PAD_CTRL_START,    PS2_HARD_START },
        { PSP_PAD_CTRL_SELECT,   PS2_HARD_SELECT },
    };
    const uint32_t stretch_combo =
        PSP_PAD_CTRL_LTRIGGER | PSP_PAD_CTRL_RTRIGGER | PSP_PAD_CTRL_SELECT;
    uint16_t b = 0;
    uint32_t btns = raw ? raw->buttons : 0;
    uint8_t combo = (btns & stretch_combo) == stretch_combo;
    uint8_t toggled = 0;
    unsigned i;

    if (raw && nub_on() && !(btns & DPAD)) btns |= nub_dirs(raw->lx, raw->ly);   /* the d-pad wins */

    for (i = 0; i < sizeof map / sizeof map[0]; i++) {
        if (btns & map[i].psp)
            b |= map[i].ps2;
    }

    if (btns & PSP_PAD_CTRL_LTRIGGER)
        b |= trigger_bits(pad_cfg.macro_l, PS2_HARD_R2); /* HK */
    if (btns & PSP_PAD_CTRL_RTRIGGER)
        b |= trigger_bits(pad_cfg.macro_r, PS2_HARD_R1); /* HP */

    /* L+R+Select: toggle stretch/fit on rising edge and mask Select so
     * Select+Start CS_SoftResetCheck never fires while using the hotkey. */
    if (combo) {
        b &= (uint16_t)~PS2_HARD_SELECT;
        if (!prev_combo) {
            pad_cfg.stretch_mode ^= 1u;
            toggled = 1;
            stretch_toggle_pending = 1;
        }
    }
    prev_combo = combo;

    if (out) {
        out->buttons = b;
        out->axes[0] = 0x80;
        out->axes[1] = 0x80;
        out->axes[2] = raw ? apply_deadzone(raw->lx, pad_cfg.analog_deadzone) : 0x80;
        out->axes[3] = raw ? apply_deadzone(raw->ly, pad_cfg.analog_deadzone) : 0x80;
        out->stretch_mode = pad_cfg.stretch_mode;
        out->stretch_toggled = toggled;
        out->combo_active = combo;
    }
}

/* PAD_LOG: a ring of attack presses, each with the last directions (numpad digits) and how many frames each lasted. */
#define PL_MAX 1024u
#define PL_RUNS 10
typedef struct { uint8_t dir, len; } PadRun;   /* dir: 1-9, +0x10 = from the nub */
typedef struct { uint32_t frame; uint16_t btn, lost; PadRun run[PL_RUNS]; } PadPress;
static PadPress *pl;
static int pl_on = -1;
static unsigned pl_n, pl_frame, pl_lost, pl_vc, pl_hold[10], pl_nub_hold[10];
static uint16_t pl_prev;
static PadRun pl_run[PL_RUNS];   /* [0] = now */

static void pad_log(const PspPlatCtrl *raw) {
    uint16_t b = pad_cur.buttons, press;
    unsigned vc = psp_plat_vcount();
    uint8_t d;
    if (pl_on < 0) {
        const char *e = getenv("PAD_LOG");
        pl_on = e && *e && *e != '0' && (pl = calloc(PL_MAX, sizeof *pl)) != NULL;
        pl_vc = vc - 1u;
    }
    if (!pl_on) return;
    if (vc - pl_vc > 1u && vc - pl_vc < 120u) pl_lost += vc - pl_vc - 1u;   /* vblanks this frame ran over */
    pl_vc = vc;
    pl_frame++;
    d = (uint8_t)(5 + ((b & PS2_HARD_RIGHT) != 0) - ((b & PS2_HARD_LEFT) != 0) +
                  3 * ((b & PS2_HARD_UP) != 0) - 3 * ((b & PS2_HARD_DOWN) != 0));
    if (d != 5 && !(raw->buttons & DPAD)) { pl_nub_hold[d]++; d |= 0x10; }
    else pl_hold[d]++;
    if (d == pl_run[0].dir) { if (pl_run[0].len < 255) pl_run[0].len++; }
    else {
        memmove(pl_run + 1, pl_run, sizeof pl_run - sizeof pl_run[0]);
        pl_run[0].dir = d; pl_run[0].len = 1;
    }
    press = (uint16_t)(b & ~pl_prev & (PS2_HARD_3P | PS2_HARD_3K));
    pl_prev = b;
    if (press) {
        PadPress *p = &pl[pl_n++ % PL_MAX];
        p->frame = pl_frame; p->btn = press; p->lost = (uint16_t)pl_lost;
        memcpy(p->run, pl_run, sizeof pl_run);
    }
}

void psp_pad_log_write(const char *path) {
    static char buf[256];
    FILE *f;
    unsigned i, k;
    int n;
    if (pl_on <= 0 || !(f = fopen(path, "w"))) return;
    n = snprintf(buf, sizeof buf, "frames %u, vblanks lost %u, presses %u\n", pl_frame, pl_lost, pl_n);
    fwrite(buf, 1, (size_t)n, f);
    for (i = 1; i < 10; i++) {
        n = snprintf(buf, sizeof buf, "held %u: dpad %u nub %u\n", i, pl_hold[i], pl_nub_hold[i]);
        fwrite(buf, 1, (size_t)n, f);
    }
    for (i = pl_n > PL_MAX ? pl_n - PL_MAX : 0; i < pl_n; i++) {   /* frame lost buttons: oldest..newest dir x frames */
        const PadPress *p = &pl[i % PL_MAX];
        n = snprintf(buf, sizeof buf, "%u %u %04x:", (unsigned)p->frame, p->lost, p->btn);
        for (k = PL_RUNS; k-- > 0;)
            if (p->run[k].dir)
                n += snprintf(buf + n, sizeof buf - (size_t)n, " %s%ux%u", p->run[k].dir & 0x10 ? "n" : "",
                              p->run[k].dir & 15u, p->run[k].len);
        buf[n++] = '\n';
        fwrite(buf, 1, (size_t)n, f);
    }
    fclose(f);
}

void psp_pad_poll(void) {
    PspPlatCtrl raw;
    if (psp_plat_ctrl_read(&raw) < 0)
        return;
    if (pad_cfg.dpad_fix) raw.buttons = psp_pad_bridge(raw.buttons);
    psp_pad_decode(&raw, &pad_cur);
    pad_log(&raw);
}

uint16_t psp_pad_buttons(void) { return pad_cur.buttons; }

void psp_pad_analog(uint8_t out[4]) {
    if (out) memcpy(out, pad_cur.axes, 4);
}

int psp_pad_stretch_mode(void) { return pad_cfg.stretch_mode; }

int psp_pad_stretch_toggled(void) {
    int r = stretch_toggle_pending;
    stretch_toggle_pending = 0;
    return r;
}
