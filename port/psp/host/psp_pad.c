/* PSP 6-button input mapper (compiled with clang, o32). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "psp_pad.h"

static PspPadConfig pad_cfg = {
    PSP_PAD_MACRO_NONE,
    PSP_PAD_MACRO_NONE,
    16,
    0
};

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

void psp_pad_reset_state(void) {
    memset(&pad_cur, 0, sizeof pad_cur);
    pad_cur.axes[0] = 0x80;
    pad_cur.axes[1] = 0x80;
    pad_cur.axes[2] = 0x80;
    pad_cur.axes[3] = 0x80;
    pad_cur.stretch_mode = pad_cfg.stretch_mode ? 1 : 0;
    prev_combo = 0;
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

void psp_pad_poll(void) {
    PspPlatCtrl raw;
    if (psp_plat_ctrl_read(&raw) < 0)
        return;
    psp_pad_decode(&raw, &pad_cur);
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
