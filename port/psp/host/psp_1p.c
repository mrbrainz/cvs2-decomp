/* Single-player handheld UX, P2 disconnect, menu guards, and unlock=all (clang o32, P179). */
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "port_pad.h"
#include "psp_1p.h"

/* Optional game globals (strong in libcvs2_game.a / guest_image, NULL in standalone tests). */
__attribute__((weak)) extern uint8_t SystemWork[0x204];
__attribute__((weak)) extern uint8_t CS_Option_Work[0x80];
__attribute__((weak)) extern int32_t UsePlayer[2];
__attribute__((weak)) extern int8_t CS_PadInfo[16];
/* MainMenu (src/cs_151DB0.c): the entries the cursor can stop on, without and with the EX grooves, and the menu's models. */
__attribute__((weak)) extern int8_t mode_nml_tbl[], mode_sec_tbl[];
__attribute__((weak)) extern uint8_t model_work[], op_p3_tbl[], op_argb_tbl[];
__attribute__((weak)) void *Pull_work(int, int, int);
__attribute__((weak)) void cs_menu_007(void *wk);

static int g_unlock_all;

void psp_1p_init(int unlock_all) {
    g_unlock_all = unlock_all ? 1 : 0;
    /* Keep port 2 disconnected (scePadStateDiscon = 0) so 2P join-in prompts
     * and 2P VS never trigger on handheld. */
    port_pad_test_state(1, 0);
    if (g_unlock_all)
        psp_1p_apply_unlock_to(SystemWork, CS_Option_Work, UsePlayer);
}

int psp_1p_is_mode_blocked(int mode) {
    return (mode == PSP_1P_MODE_VS_2P || mode == PSP_1P_MODE_NETWORK || mode == PSP_1P_MODE_REPLAY);
}

void psp_1p_enforce_p2_disconnect(int8_t *cs_pad_info) {
    port_pad_test_state(1, 0);
    if (cs_pad_info) {
        cs_pad_info[4] = 0;
        cs_pad_info[5] = 0;
        cs_pad_info[6] = 0;
        cs_pad_info[7] = 0;
    }
}

int psp_1p_guard_menu_state(uint8_t *sys_work) {
    uint8_t mode;
    if (!sys_work) return 0;
    /* Sys->unk_000[0] == 3 is MainMenu (main_loop_jmp__50, 0x39A580). */
    if (sys_work[0] != 3) return 0;
    /* Sys->unk_03B[0xB] is offset 0x46. */
    mode = sys_work[0x46];
    if (!psp_1p_is_mode_blocked((int)mode)) return 0;

    sys_work[0x46] = (mode == PSP_1P_MODE_VS_2P) ? PSP_1P_MODE_VS_CPU : PSP_1P_MODE_ARCADE;
    /* If inside confirm/launch substate (unk_000[1] == 4, 5, 6), return to menu idle (3). */
    if (sys_work[1] == 4 || sys_work[1] == 5 || sys_work[1] == 6)
        sys_work[1] = 3;
    return 1;
}

void psp_1p_apply_unlock_to(uint8_t *sys_work, uint8_t *opt_work, int32_t *use_player) {
    if (use_player) {
        use_player[0] = -1;
        use_player[1] = -1;
    }
    if (opt_work) {
        /* CS_Option_Work: src/mc.c auto_save00 + src/op_1A4C40.c + src/cs_151DB0.c */
        opt_work[0x0A] = 1;  /* secret/boss arcade unlock */
        opt_work[0x0D] = 1;  /* EX grooves / secret mode */
        opt_work[0x1F] |= 3; /* secret unlock bitflags */
        opt_work[0x4E] = 1;  /* unk_40[0x0E]: extra option / stage 8-9 */
        opt_work[0x4F] = 1;  /* unk_40[0x0F] */
        opt_work[0x50] = 1;  /* unk_40[0x10] */
    }
    if (sys_work) {
        int32_t all = -1;
        memcpy(sys_work + 0x164, &all, 4);
        memcpy(sys_work + 0x168, &all, 4);
    }
}

/* REPLAY is greyed out (P226): only VS MODE records replays. The cursor skips it: its place in the lists goes to OPTION,
 * listed twice. */
static int replay_closed;
static void close_replay(void) {
    int i;
    if (replay_closed || !mode_nml_tbl || !mode_sec_tbl) return;
    replay_closed = 1;
    for (i = 0; i < 7; i++) if (mode_nml_tbl[i] == PSP_1P_MODE_REPLAY) mode_nml_tbl[i] = PSP_1P_MODE_OPTION;
    for (i = 0; i < 8; i++) if (mode_sec_tbl[i] == PSP_1P_MODE_REPLAY) mode_sec_tbl[i] = PSP_1P_MODE_OPTION;
}

/* VS MODE's grey cover (menu_model_set00: model 14, cs_menu_007, up while pad 2 is out) on REPLAY too, once each time
 * cs_main_menu01 has set the menu up (state 2). */
static void cover_replay(void) {
    static int was;
    int now = SystemWork && SystemWork[0] == 3 && SystemWork[1] == 2, first = now && !was;
    uint8_t *wk, *models = model_work + 0x40;
    int32_t model = 14;
    int16_t model16 = 14;
    void (*move)(void *) = cs_menu_007;
    was = now;
    if (!first || !Pull_work || !(wk = Pull_work(0, 3, 0))) return;
    memcpy(wk + 0x10, &move, 4);
    wk[2] = 0;
    memcpy(wk + 0x90, &model, 4);
    memcpy(wk + 0x88, &model16, 2);
    memcpy(wk + 0x2C, &models, 4);
    wk[0x20] = 0;
    wk[0x21] = PSP_1P_MODE_REPLAY;
    memcpy(wk + 0x7C, op_p3_tbl + 12, 12);
    memcpy(wk + 0x60, op_argb_tbl, 16);
    wk[0x28] |= 1;
    memset(wk + 0x1C, 0, 4);
    wk[0x22] = 0;
}

void psp_1p_tick(void) {
    close_replay();
    cover_replay();
    psp_1p_enforce_p2_disconnect(CS_PadInfo);
    psp_1p_guard_menu_state(SystemWork);
    if (g_unlock_all)
        psp_1p_apply_unlock_to(SystemWork, CS_Option_Work, UsePlayer);
}

/* Link-time --wrap=NetworkModeMain guard: never trap player in offline network lobby. */
void __real_NetworkModeMain(void) __attribute__((weak));
void __wrap_NetworkModeMain(void) {
    if (SystemWork) {
        SystemWork[1] = 3;    /* MainMenu idle */
        SystemWork[0x46] = PSP_1P_MODE_ARCADE;
    }
}
