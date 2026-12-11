/* PSP handheld settings.txt loader, validator, and first-run generator (clang o32, P179). */
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "psp_settings.h"

/* Optional screen-log flag defined in psp_entry.c; weak fallback for standalone tests. */
__attribute__((weak)) int psp_log_screen;
__attribute__((weak)) void psp_log(const char *s) { (void)s; }

static PspSettings g_settings = { .screen_mode = PSP_GU_2D_SCREEN_STRETCH, .buttons_preset = PSP_BUTTONS_STOCK, .analog_deadzone = 16 };

static int ieq(const char *a, const char *b) {
    while (*a && *b) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b))
            return 0;
        a++;
        b++;
    }
    return *a == 0 && *b == 0;
}

static char *trim_ws(char *s) {
    size_t len;
    while (*s == ' ' || *s == '\t' || *s == '\r' || *s == '\n')
        s++;
    len = strlen(s);
    while (len > 0 && (s[len - 1] == ' ' || s[len - 1] == '\t' || s[len - 1] == '\r' || s[len - 1] == '\n'))
        s[--len] = 0;
    return s;
}

static void apply_buttons_preset(PspSettings *s, int preset) {
    s->buttons_preset = preset;
    switch (preset) {
    case PSP_BUTTONS_L_3P_R_3K:
        s->macro_l = PSP_PAD_MACRO_3P;
        s->macro_r = PSP_PAD_MACRO_3K;
        break;
    case PSP_BUTTONS_L_3K_R_3P:
        s->macro_l = PSP_PAD_MACRO_3K;
        s->macro_r = PSP_PAD_MACRO_3P;
        break;
    case PSP_BUTTONS_L_3P:
        s->macro_l = PSP_PAD_MACRO_3P;
        s->macro_r = PSP_PAD_MACRO_NONE;
        break;
    case PSP_BUTTONS_R_3P:
        s->macro_l = PSP_PAD_MACRO_NONE;
        s->macro_r = PSP_PAD_MACRO_3P;
        break;
    case PSP_BUTTONS_L_3K:
        s->macro_l = PSP_PAD_MACRO_3K;
        s->macro_r = PSP_PAD_MACRO_NONE;
        break;
    case PSP_BUTTONS_R_3K:
        s->macro_l = PSP_PAD_MACRO_NONE;
        s->macro_r = PSP_PAD_MACRO_3K;
        break;
    case PSP_BUTTONS_STOCK:
    default:
        s->buttons_preset = PSP_BUTTONS_STOCK;
        s->macro_l = PSP_PAD_MACRO_NONE;
        s->macro_r = PSP_PAD_MACRO_NONE;
        break;
    }
}

static int parse_buttons_preset(const char *v, int *out_preset) {
    if (ieq(v, "stock") || ieq(v, "none") || ieq(v, "default")) {
        *out_preset = PSP_BUTTONS_STOCK;
        return 1;
    }
    if (ieq(v, "l_3p_r_3k")) {
        *out_preset = PSP_BUTTONS_L_3P_R_3K;
        return 1;
    }
    if (ieq(v, "l_3k_r_3p")) {
        *out_preset = PSP_BUTTONS_L_3K_R_3P;
        return 1;
    }
    if (ieq(v, "l_3p")) {
        *out_preset = PSP_BUTTONS_L_3P;
        return 1;
    }
    if (ieq(v, "r_3p")) {
        *out_preset = PSP_BUTTONS_R_3P;
        return 1;
    }
    if (ieq(v, "l_3k")) {
        *out_preset = PSP_BUTTONS_L_3K;
        return 1;
    }
    if (ieq(v, "r_3k")) {
        *out_preset = PSP_BUTTONS_R_3K;
        return 1;
    }
    return 0;
}

void psp_settings_default(PspSettings *s) {
    if (!s) return;
    s->screen_mode = PSP_GU_2D_SCREEN_STRETCH;
    s->widescreen = 1;
    s->color16 = 0;
    s->unlock_all = 0;
    apply_buttons_preset(s, PSP_BUTTONS_STOCK);
    s->analog_deadzone = 16;
    s->log_enabled = 0;
    s->crash_prx = 0;
    s->run_txt = 0;
    s->nub = PSP_PAD_NUB_AUTO;
    s->dpad_fix = 0;
}

static const char *nub_name(int nub) {
    return nub == PSP_PAD_NUB_ON ? "on" : nub == PSP_PAD_NUB_OFF ? "off" : "auto";
}

const char *psp_settings_screen_name(int screen_mode) {
    return (screen_mode == PSP_GU_2D_SCREEN_FIT) ? "fit" : "stretch";
}

const char *psp_settings_buttons_name(int preset) {
    switch (preset) {
    case PSP_BUTTONS_L_3P_R_3K: return "l_3p_r_3k";
    case PSP_BUTTONS_L_3K_R_3P: return "l_3k_r_3p";
    case PSP_BUTTONS_L_3P:      return "l_3p";
    case PSP_BUTTONS_R_3P:      return "r_3p";
    case PSP_BUTTONS_L_3K:      return "l_3k";
    case PSP_BUTTONS_R_3K:      return "r_3k";
    default:                    return "stock";
    }
}

static void append_str(char *dst, size_t cap, const char *src) {
    size_t dlen = strlen(dst);
    size_t slen = strlen(src);
    if (dlen + 1 >= cap) return;
    if (slen > cap - 1 - dlen) slen = cap - 1 - dlen;
    memcpy(dst + dlen, src, slen);
    dst[dlen + slen] = 0;
}

int psp_settings_save(const PspSettings *s, const char *path) {
    FILE *f;
    if (!s || !path) return -1;
    f = fopen(path, "w");
    if (!f) return -1;
    fputs("# Capcom vs. SNK 2 PSP settings\n", f);
    fputs("screen=", f); fputs(psp_settings_screen_name(s->screen_mode), f); fputc('\n', f);
    fputs("widescreen=", f); fputs(s->widescreen ? "on" : "off", f); fputc('\n', f);
    fputs("color=", f); fputs(s->color16 ? "16" : "32", f); fputc('\n', f);
    fputs("unlock=", f); fputs(s->unlock_all ? "all" : "stock", f); fputc('\n', f);
    fputs("buttons=", f); fputs(psp_settings_buttons_name(s->buttons_preset), f); fputc('\n', f);
    fputs("log=", f); fputs(s->log_enabled ? "on" : "off", f); fputc('\n', f);
    fputs("crash_prx=", f); fputs(s->crash_prx ? "on" : "off", f); fputc('\n', f);
    fputs("run_txt=", f); fputs(s->run_txt ? "on" : "off", f); fputc('\n', f);
    fputs("nub=", f); fputs(nub_name(s->nub), f); fputc('\n', f);
    fputs("dpad_fix=", f); fputs(s->dpad_fix ? "on" : "off", f); fputc('\n', f);
    fclose(f);
    return 0;
}

int psp_settings_load_or_create(PspSettings *s, const char *path, int *created) {
    FILE *f;
    char line[256];
    if (created) *created = 0;
    if (!s || !path) return -1;

    psp_settings_default(s);
    f = fopen(path, "r");
    if (!f) {
        if (psp_settings_save(s, path) != 0)
            return -1;
        if (created) *created = 1;
        return 0;
    }

    while (fgets(line, sizeof line, f)) {
        char *eq, *k, *v;
        k = trim_ws(line);
        if (!k[0] || k[0] == '#' || k[0] == ';') continue;
        eq = strchr(k, '=');
        if (!eq) continue;
        *eq = 0;
        k = trim_ws(k);
        v = trim_ws(eq + 1);

        if (ieq(k, "screen")) {
            if (ieq(v, "stretch")) s->screen_mode = PSP_GU_2D_SCREEN_STRETCH;
            else if (ieq(v, "fit")) s->screen_mode = PSP_GU_2D_SCREEN_FIT;
        } else if (ieq(k, "color")) {
            if (ieq(v, "32")) s->color16 = 0;
            else if (ieq(v, "16")) s->color16 = 1;
        } else if (ieq(k, "unlock")) {
            if (ieq(v, "stock")) s->unlock_all = 0;
            else if (ieq(v, "all")) s->unlock_all = 1;
        } else if (ieq(k, "buttons")) {
            int preset = PSP_BUTTONS_STOCK;
            if (parse_buttons_preset(v, &preset))
                apply_buttons_preset(s, preset);
        } else if (ieq(k, "pad_deadzone")) {
            char *end = NULL;
            long dz = strtol(v, &end, 10);
            if (end != v) {
                if (dz < 0) dz = 0;
                if (dz > 127) dz = 127;
                s->analog_deadzone = (uint8_t)dz;
            }
        } else if (ieq(k, "widescreen")) {
            if (ieq(v, "on") || ieq(v, "1") || ieq(v, "true")) s->widescreen = 1;
            else if (ieq(v, "off") || ieq(v, "0") || ieq(v, "false")) s->widescreen = 0;
        } else if (ieq(k, "log")) {
            if (ieq(v, "on") || ieq(v, "1") || ieq(v, "true")) s->log_enabled = 1;
            else if (ieq(v, "off") || ieq(v, "0") || ieq(v, "false")) s->log_enabled = 0;
        } else if (ieq(k, "crash_prx")) {
            if (ieq(v, "on") || ieq(v, "1") || ieq(v, "true")) s->crash_prx = 1;
            else if (ieq(v, "off") || ieq(v, "0") || ieq(v, "false")) s->crash_prx = 0;
        } else if (ieq(k, "run_txt")) {
            if (ieq(v, "on") || ieq(v, "1") || ieq(v, "true")) s->run_txt = 1;
            else if (ieq(v, "off") || ieq(v, "0") || ieq(v, "false")) s->run_txt = 0;
        } else if (ieq(k, "dpad_fix")) {
            if (ieq(v, "on") || ieq(v, "1") || ieq(v, "true")) s->dpad_fix = 1;
            else if (ieq(v, "off") || ieq(v, "0") || ieq(v, "false")) s->dpad_fix = 0;
        } else if (ieq(k, "nub")) {
            if (ieq(v, "auto")) s->nub = PSP_PAD_NUB_AUTO;
            else if (ieq(v, "on") || ieq(v, "1") || ieq(v, "true")) s->nub = PSP_PAD_NUB_ON;
            else if (ieq(v, "off") || ieq(v, "0") || ieq(v, "false")) s->nub = PSP_PAD_NUB_OFF;
        }
    }
    fclose(f);
    return 0;
}

void psp_settings_to_pad_config(const PspSettings *s, PspPadConfig *out) {
    if (!out) return;
    psp_pad_config_default(out);
    if (!s) return;
    out->macro_l = s->macro_l;
    out->macro_r = s->macro_r;
    out->analog_deadzone = s->analog_deadzone;
    out->nub = (uint8_t)s->nub;
    out->dpad_fix = s->dpad_fix ? 1 : 0;
    /* PspPadConfig uses 1 = 16:9 stretch, 0 = 4:3 fit. */
    out->stretch_mode = (s->screen_mode == PSP_GU_2D_SCREEN_STRETCH) ? 1 : 0;
}

void psp_settings_apply(const PspSettings *s) {
    PspPadConfig pad_cfg;
    if (!s) return;
    g_settings = *s;
    psp_settings_to_pad_config(s, &pad_cfg);
    psp_pad_set_config(&pad_cfg);
    psp_log_screen = s->log_enabled ? 1 : 0;
    {
        char msg[200];
        msg[0] = 0;
        append_str(msg, sizeof msg, "[settings] screen=");
        append_str(msg, sizeof msg, psp_settings_screen_name(s->screen_mode));
        append_str(msg, sizeof msg, " widescreen=");
        append_str(msg, sizeof msg, s->widescreen ? "on" : "off");
        append_str(msg, sizeof msg, " color=");
        append_str(msg, sizeof msg, s->color16 ? "16" : "32");
        append_str(msg, sizeof msg, " unlock=");
        append_str(msg, sizeof msg, s->unlock_all ? "all" : "stock");
        append_str(msg, sizeof msg, " buttons=");
        append_str(msg, sizeof msg, psp_settings_buttons_name(s->buttons_preset));
        append_str(msg, sizeof msg, " log=");
        append_str(msg, sizeof msg, s->log_enabled ? "on" : "off");
        append_str(msg, sizeof msg, " crash_prx=");
        append_str(msg, sizeof msg, s->crash_prx ? "on" : "off");
        append_str(msg, sizeof msg, " run_txt=");
        append_str(msg, sizeof msg, s->run_txt ? "on" : "off");
        append_str(msg, sizeof msg, " nub=");
        append_str(msg, sizeof msg, nub_name(s->nub));
        append_str(msg, sizeof msg, " dpad_fix=");
        append_str(msg, sizeof msg, s->dpad_fix ? "on" : "off");
        append_str(msg, sizeof msg, "\n");
        psp_log(msg);
    }
}

void psp_settings_apply_video(void) {
    psp_gu_2d_set_screen_mode(psp_settings_wide_mode(g_settings.screen_mode == PSP_GU_2D_SCREEN_STRETCH));
}

const PspSettings *psp_settings_get(void) { return &g_settings; }
int psp_settings_screen_mode(void) { return g_settings.screen_mode; }
int psp_settings_wide_mode(int stretch) {
    return !stretch ? PSP_GU_2D_SCREEN_FIT : g_settings.widescreen ? PSP_GU_2D_SCREEN_WIDE : PSP_GU_2D_SCREEN_STRETCH;
}
int psp_settings_color16(void) { return g_settings.color16; }
int psp_settings_unlock_all(void) { return g_settings.unlock_all; }
int psp_settings_log_enabled(void) { return g_settings.log_enabled; }
int psp_settings_crash_prx(void) { return g_settings.crash_prx; }
int psp_settings_run_txt(void) { return g_settings.run_txt; }
