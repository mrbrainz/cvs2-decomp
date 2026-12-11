/* PSP handheld settings.txt loader, validator, and first-run generator (clang o32, P179). */
#ifndef PSP_SETTINGS_H
#define PSP_SETTINGS_H

#include <stdint.h>
#include "psp_pad.h"
#include "psp_gu_2d.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum PspButtonsPreset {
    PSP_BUTTONS_STOCK = 0,     /* L=HK(R2), R=HP(R1) */
    PSP_BUTTONS_L_3P_R_3K = 1, /* L=3P, R=3K */
    PSP_BUTTONS_L_3K_R_3P = 2, /* L=3K, R=3P */
    PSP_BUTTONS_L_3P = 3,      /* L=3P, R=HP */
    PSP_BUTTONS_R_3P = 4,      /* L=HK, R=3P */
    PSP_BUTTONS_L_3K = 5,      /* L=3K, R=HP */
    PSP_BUTTONS_R_3K = 6       /* L=HK, R=3K */
} PspButtonsPreset;

typedef struct PspSettings {
    int screen_mode;         /* PSP_GU_2D_SCREEN_STRETCH (0) or PSP_GU_2D_SCREEN_FIT (1) */
    int widescreen;          /* 1 = screen=stretch shows the 16:9 picture (more of the stage), 0 = the 4:3 one pulled wide */
    int color16;             /* 0 = 32-bit (GU_PSM_8888), 1 = 16-bit (GU_PSM_5650) */
    int unlock_all;          /* 0 = stock, 1 = all (Shin Akuma/Ultimate Rugal/EX/stages 8-9) */
    int buttons_preset;      /* PspButtonsPreset */
    uint8_t macro_l;         /* PspPadMacro for L trigger */
    uint8_t macro_r;         /* PspPadMacro for R trigger */
    uint8_t analog_deadzone; /* 0..127 (default 16) */
    int log_enabled;         /* 0 = off, 1 = on (line-closed cvs2_psp.log + screen) */
    int run_txt;             /* 0 = off, 1 = on (cvs2_run.txt: a session that just stops is reported at the next start) */
    int nub;                 /* PspPadNub: auto (on for the PSP-1000), on, off */
    int dpad_fix;            /* 0 = off, 1 = on (fill in the down diagonals a worn d-pad skips) */
    int crash_prx;           /* 0 = off, 1 = on (cvs2exc.prx in the game folder catches CPU crashes) */
} PspSettings;

/* Populate s with P179 defaults:
 * screen=stretch, color=32, unlock=stock, buttons=stock, log=off, crash_prx=off, run_txt=off. */
void psp_settings_default(PspSettings *s);

/* Write s to path as settings.txt. Returns 0 on success, -1 on error. */
int psp_settings_save(const PspSettings *s, const char *path);

/* Load and validate settings from path. If path does not exist, create it
 * with defaults (setting *created = 1 if non-NULL).
 * Returns 0 on success, -1 on error. */
int psp_settings_load_or_create(PspSettings *s, const char *path, int *created);

/* Convert PspSettings into PspPadConfig (handling stretch_mode polarity). */
void psp_settings_to_pad_config(const PspSettings *s, PspPadConfig *out);

/* Apply parsed settings to PspPadConfig, active color16, unlock state, and
 * psp_log_screen / line-closed log state. Call before psp_gu_2d_init(). */
void psp_settings_apply(const PspSettings *s);

/* Apply screen_mode to psp_gu_2d. Call after psp_gu_2d_init(psp_settings_color16()). */
void psp_settings_apply_video(void);

/* Global active settings accessors (updated by psp_settings_apply). */
const PspSettings *psp_settings_get(void);
int psp_settings_screen_mode(void);
int psp_settings_wide_mode(int stretch);   /* PSP_GU_2D_SCREEN_* for stretch (1) or fit (0) */
int psp_settings_color16(void);
int psp_settings_unlock_all(void);
int psp_settings_log_enabled(void);
int psp_settings_crash_prx(void);
int psp_settings_run_txt(void);

/* Canonical string names for serialization/logging. */
const char *psp_settings_screen_name(int screen_mode);
const char *psp_settings_buttons_name(int preset);

#ifdef __cplusplus
}
#endif

#endif /* PSP_SETTINGS_H */
