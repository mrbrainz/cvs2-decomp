/* PSP 6-button input mapper (clang o32).
 * Maps PSP physical buttons and analog nub onto PS2 DualShock2 hard bits
 * so stock option_init_tbl (0x39A5B0) places all 6 CvS2 attacks (LP/MP/HP/
 * LK/MK/HK) on Square/Triangle/R/Cross/Circle/L out of the box.
 * Reserves L+R+Select for live stretch/fit toggle while masking Select so
 * Select+Start CS_SoftResetCheck never fires accidentally. */
#ifndef PSP_PAD_H
#define PSP_PAD_H

#include <stdint.h>
#include "psp_platform.h"

/* PSP sceCtrl button masks (matching pspctrl.h). */
enum {
    PSP_PAD_CTRL_SELECT   = 0x000001u,
    PSP_PAD_CTRL_START    = 0x000008u,
    PSP_PAD_CTRL_UP       = 0x000010u,
    PSP_PAD_CTRL_RIGHT    = 0x000020u,
    PSP_PAD_CTRL_DOWN     = 0x000040u,
    PSP_PAD_CTRL_LEFT     = 0x000080u,
    PSP_PAD_CTRL_LTRIGGER = 0x000100u,
    PSP_PAD_CTRL_RTRIGGER = 0x000200u,
    PSP_PAD_CTRL_TRIANGLE = 0x001000u,
    PSP_PAD_CTRL_CIRCLE   = 0x002000u,
    PSP_PAD_CTRL_CROSS    = 0x004000u,
    PSP_PAD_CTRL_SQUARE   = 0x008000u
};

/* PS2 DualShock2 hard bits (active-high halfword ~(rdata[2] | rdata[3]<<8)). */
enum {
    PS2_HARD_SELECT   = 0x0001u,
    PS2_HARD_L3       = 0x0002u,
    PS2_HARD_R3       = 0x0004u,
    PS2_HARD_START    = 0x0008u,
    PS2_HARD_UP       = 0x0010u,
    PS2_HARD_RIGHT    = 0x0020u,
    PS2_HARD_DOWN     = 0x0040u,
    PS2_HARD_LEFT     = 0x0080u,
    PS2_HARD_L2       = 0x0100u,
    PS2_HARD_R2       = 0x0200u, /* HK */
    PS2_HARD_L1       = 0x0400u,
    PS2_HARD_R1       = 0x0800u, /* HP */
    PS2_HARD_TRIANGLE = 0x1000u, /* MP */
    PS2_HARD_CIRCLE   = 0x2000u, /* MK */
    PS2_HARD_CROSS    = 0x4000u, /* LK */
    PS2_HARD_SQUARE   = 0x8000u  /* LP */
};

#define PS2_HARD_3P (PS2_HARD_SQUARE | PS2_HARD_TRIANGLE | PS2_HARD_R1)
#define PS2_HARD_3K (PS2_HARD_CROSS  | PS2_HARD_CIRCLE   | PS2_HARD_R2)

typedef enum PspPadMacro {
    PSP_PAD_MACRO_NONE = 0,
    PSP_PAD_MACRO_3P   = 1,
    PSP_PAD_MACRO_3K   = 2
} PspPadMacro;

typedef enum PspPadNub { PSP_PAD_NUB_AUTO = 0, PSP_PAD_NUB_ON = 1, PSP_PAD_NUB_OFF = 2 } PspPadNub;
extern int psp_pad_nub_auto;   /* what AUTO means: switch NUB (psp_memprofile.c), on for the PSP-1000 */

typedef struct PspPadConfig {
    uint8_t macro_l;          /* PspPadMacro for L trigger (default NONE -> HK/R2) */
    uint8_t macro_r;          /* PspPadMacro for R trigger (default NONE -> HP/R1) */
    uint8_t analog_deadzone;  /* 0..127 around 0x80 (default 16) */
    uint8_t stretch_mode;     /* 0 = 4:3 fit, 1 = 16:9 stretch */
    uint8_t nub;              /* PspPadNub: the analog nub as a second d-pad */
    uint8_t dpad_fix;         /* 1 = fill in a down diagonal the d-pad skips (psp_pad_bridge) */
} PspPadConfig;

typedef struct PspPadState {
    uint16_t buttons;         /* PS2 DualShock2 hard bits */
    uint8_t axes[4];          /* rx, ry, lx, ly (0x80 = centre) */
    uint8_t stretch_mode;     /* current stretch/fit state */
    uint8_t stretch_toggled;  /* 1 on the rising edge of L+R+Select */
    uint8_t combo_active;     /* 1 while L+R+Select is held */
} PspPadState;

/* Configuration & settings.txt loader. */
void psp_pad_config_default(PspPadConfig *cfg);
int psp_pad_load_settings(PspPadConfig *cfg, const char *path);
void psp_pad_set_config(const PspPadConfig *cfg);
void psp_pad_get_config(PspPadConfig *cfg);
void psp_pad_reset_state(void);

/* Pure decode of a raw PspPlatCtrl sample into PS2 DualShock2 state. */
void psp_pad_decode(const PspPlatCtrl *raw, PspPadState *out);

/* Live polling via psp_plat_ctrl_read(). */
uint32_t psp_pad_bridge(uint32_t buttons);   /* dpad_fix on one frame of PSP buttons */
void psp_pad_poll(void);
uint16_t psp_pad_buttons(void);
void psp_pad_analog(uint8_t out[4]);
int psp_pad_stretch_mode(void);
int psp_pad_stretch_toggled(void);

/* PAD_LOG=1 in env.txt: the directions held before each attack press, written to `path` at the end of the run. */
void psp_pad_log_write(const char *path);

#endif
