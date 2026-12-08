/* Single-player handheld UX, P2 disconnect, menu guards, and unlock=all (clang o32, P179). */
#ifndef PSP_1P_H
#define PSP_1P_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Main menu mode IDs in Sys->unk_03B[0xB] (src/cs_151DB0.c). */
enum {
    PSP_1P_MODE_ARCADE  = 0,
    PSP_1P_MODE_VS_CPU  = 1,
    PSP_1P_MODE_VS_2P   = 2,
    PSP_1P_MODE_TRAIN   = 3,
    PSP_1P_MODE_GROOVE  = 4,
    PSP_1P_MODE_NETWORK = 5,
    PSP_1P_MODE_COLOR   = 6,
    PSP_1P_MODE_REPLAY  = 7,
    PSP_1P_MODE_OPTION  = 8
};

/* Initialize 1P handheld UX: disconnects pad port 2 via port_pad_test_state(1, 0)
 * and records whether unlock=all should be enforced. */
void psp_1p_init(int unlock_all);

/* Returns 1 if mode is unreachable on single-player offline PSP (VS_2P, NETWORK or REPLAY). */
int psp_1p_is_mode_blocked(int mode);

/* Enforce P2 disconnect on pad state and CS_PadInfo[4..7] (4 bytes/port). */
void psp_1p_enforce_p2_disconnect(int8_t *cs_pad_info);

/* Guard Sys main-menu state (redirects VS_2P -> VS_CPU NETWORK and REPLAY -> ARCADE,
 * and cancels confirmation substate 4/6 if on a blocked mode).
 * sys_work must point to at least 0x204 bytes (SYS layout). Returns 1 if redirected. */
int psp_1p_guard_menu_state(uint8_t *sys_work);

/* Apply unlock=all (Shin Akuma / Ultimate Rugal / EX grooves / stages 8-9)
 * directly to arbitrary SYS (0x204 B), CS_OPTION_WORK (0x80 B), and UsePlayer[2]. */
void psp_1p_apply_unlock_to(uint8_t *sys_work, uint8_t *opt_work, int32_t *use_player);

/* Per-frame tick for the full game: enforces P2 disconnect, guards MainMenu,
 * and applies unlock=all if enabled. */
void psp_1p_tick(void);

#ifdef __cplusplus
}
#endif

#endif /* PSP_1P_H */
