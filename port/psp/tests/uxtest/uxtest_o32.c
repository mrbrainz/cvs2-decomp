/* o32 test suite for P179 (clang o32):
 * 1. First-run settings.txt creation with sensible defaults
 * 2. Reload & parse custom settings.txt (screen=fit, color=16, unlock=all, buttons=l_3p_r_3k, log=on) + apply
 * 3. Validation of invalid settings.txt values (fallback to defaults)
 * 4. Port 2 disconnect (scePadGetState/tarPADRead/CS_PadInfo) & 1P menu guard & unlock=all
 * 5. Staff-roll port credit hook (psp_staff) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port_pad.h"
#include "psp_1p.h"
#include "psp_gu_2d.h"
#include "psp_pad.h"
#include "psp_platform.h"
#include "psp_settings.h"
#include "psp_staff.h"

void psp_log(const char *s);
const char *uxtest_game_dir(void);
void uxtest_report(const char *name, int pass, int d1, int d2);
void uxtest_remove_file(const char *path);
extern int psp_log_screen;

/* Stubs required by host_pad.c and psp_tex_ge.c */
unsigned port_tex_epoch = 1;
unsigned port_plugin_dispatch_input(int port, unsigned buttons) {
    (void)port;
    return buttons;
}

/* scePadGetState declared in host_pad.c */
int scePadGetState(int port, int slot);

static int fails;
#define CHECK(cond) do { \
    if (!(cond)) { \
        char _b[160]; \
        strcpy(_b, "FAIL: "); \
        strncat(_b, #cond, sizeof _b - 8); \
        strcat(_b, "\n"); \
        psp_log(_b); \
        fails++; \
    } \
} while (0)

static void test_settings_first_run(void) {
    int before = fails;
    char path[256], buf[512];
    PspSettings s;
    int created = 0;
    FILE *f;
    size_t got;

    snprintf(path, sizeof path, "%s/settings.txt", uxtest_game_dir());
    uxtest_remove_file(path);

    CHECK(psp_settings_load_or_create(&s, path, &created) == 0);
    CHECK(created == 1);
    CHECK(s.screen_mode == PSP_GU_2D_SCREEN_STRETCH);
    CHECK(s.color16 == 0);
    CHECK(s.unlock_all == 0);
    CHECK(s.buttons_preset == PSP_BUTTONS_STOCK);
    CHECK(s.macro_l == PSP_PAD_MACRO_NONE);
    CHECK(s.macro_r == PSP_PAD_MACRO_NONE);
    CHECK(s.log_enabled == 0);

    f = fopen(path, "r");
    CHECK(f != NULL);
    if (f) {
        got = fread(buf, 1, sizeof buf - 1, f);
        buf[got] = 0;
        fclose(f);
        CHECK(strstr(buf, "screen=stretch") != NULL);
        CHECK(strstr(buf, "color=32") != NULL);
        CHECK(strstr(buf, "unlock=stock") != NULL);
        CHECK(strstr(buf, "buttons=stock") != NULL);
        CHECK(strstr(buf, "log=off") != NULL);
        CHECK(strstr(buf, "crash_prx=off") != NULL);
        CHECK(strstr(buf, "run_txt=off") != NULL);
    }

    uxtest_report("settings_first_run", fails == before, created, s.screen_mode);
}

static void test_settings_reload_and_apply(void) {
    int before = fails;
    char path[256];
    PspSettings s;
    PspPadConfig pc;
    PspPlatCtrl raw;
    PspPadState ps;
    int created = -1;
    FILE *f;

    snprintf(path, sizeof path, "%s/settings.txt", uxtest_game_dir());
    f = fopen(path, "w");
    CHECK(f != NULL);
    if (f) {
        fprintf(f, "# custom P179 settings\n");
        fprintf(f, "screen=fit\n");
        fprintf(f, "color=16\n");
        fprintf(f, "unlock=all\n");
        fprintf(f, "buttons=l_3p_r_3k\n");
        fprintf(f, "log=on\n");
        fprintf(f, "crash_prx=on\n");
        fprintf(f, "run_txt=on\n");
        fprintf(f, "dpad_fix=on\n");
        fclose(f);
    }

    CHECK(psp_settings_load_or_create(&s, path, &created) == 0);
    CHECK(created == 0);
    CHECK(s.screen_mode == PSP_GU_2D_SCREEN_FIT);
    CHECK(s.color16 == 1);
    CHECK(s.unlock_all == 1);
    CHECK(s.buttons_preset == PSP_BUTTONS_L_3P_R_3K);
    CHECK(s.macro_l == PSP_PAD_MACRO_3P);
    CHECK(s.macro_r == PSP_PAD_MACRO_3K);
    CHECK(s.log_enabled == 1);

    psp_settings_apply(&s);
    CHECK(psp_settings_screen_mode() == PSP_GU_2D_SCREEN_FIT);
    CHECK(psp_settings_color16() == 1);
    CHECK(psp_settings_unlock_all() == 1);
    CHECK(psp_settings_log_enabled() == 1);
    CHECK(psp_settings_crash_prx() == 1);
    CHECK(psp_settings_run_txt() == 1);
    CHECK(psp_log_screen == 1);

    /* Reset psp_log_screen so screen output stays clean for remaining reports */
    psp_log_screen = 0;

    CHECK(psp_gu_2d_init(psp_settings_color16()) == 0);
    psp_settings_apply_video();
    CHECK(psp_gu_2d_get_screen_mode() == PSP_GU_2D_SCREEN_FIT);
    {
        PspGu2dMapping m;
        psp_gu_2d_get_mapping(&m);
        CHECK(m.mode == PSP_GU_2D_SCREEN_FIT && m.out_w == 362 && m.x_off == 59);
    }
    psp_gu_2d_shutdown();

    psp_pad_get_config(&pc);
    CHECK(pc.macro_l == PSP_PAD_MACRO_3P);
    CHECK(pc.macro_r == PSP_PAD_MACRO_3K);
    CHECK(pc.dpad_fix == 1);
    CHECK(pc.stretch_mode == 0); /* 0 = 4:3 fit in PspPadConfig */

    memset(&raw, 0, sizeof raw);
    raw.lx = 0x80;
    raw.ly = 0x80;
    raw.buttons = PSP_PAD_CTRL_LTRIGGER;
    psp_pad_reset_state();
    psp_pad_decode(&raw, &ps);
    CHECK(ps.buttons == PS2_HARD_3P);

    raw.buttons = PSP_PAD_CTRL_RTRIGGER;
    psp_pad_decode(&raw, &ps);
    CHECK(ps.buttons == PS2_HARD_3K);

    uxtest_report("settings_reload_apply", fails == before, s.screen_mode, s.color16);
}

static void test_settings_validation(void) {
    int before = fails;
    char path[256];
    PspSettings s;
    FILE *f;

    snprintf(path, sizeof path, "%s/settings.txt", uxtest_game_dir());
    f = fopen(path, "w");
    CHECK(f != NULL);
    if (f) {
        fprintf(f, "screen=invalid_val\n");
        fprintf(f, "color=99\n");
        fprintf(f, "unlock=nope\n");
        fprintf(f, "buttons=bogus\n");
        fprintf(f, "log=maybe\n");
        fprintf(f, "crash_prx=maybe\n");
        fprintf(f, "run_txt=maybe\n");
        fclose(f);
    }

    CHECK(psp_settings_load_or_create(&s, path, NULL) == 0);
    CHECK(s.screen_mode == PSP_GU_2D_SCREEN_STRETCH);
    CHECK(s.color16 == 0);
    CHECK(s.unlock_all == 0);
    CHECK(s.buttons_preset == PSP_BUTTONS_STOCK);
    CHECK(s.log_enabled == 0);
    CHECK(s.crash_prx == 0);
    CHECK(s.run_txt == 0);

    uxtest_remove_file(path);
    uxtest_report("settings_validation", fails == before, s.screen_mode, s.buttons_preset);
}

static void test_1p_ux_and_unlock(void) {
    int before = fails;
    int8_t cs_pad_info[16];
    uint8_t sys_work[0x204];
    uint8_t opt_work[0x80];
    int32_t use_player[2] = { 0, 0 };
    int i;

    psp_1p_init(1);
    CHECK(scePadGetState(0, 0) == 6);
    CHECK(scePadGetState(1, 0) == 0);

    CHECK(tarPADInit() == 1);
    for (i = 0; i < 20; i++) tarPADRead();
    CHECK(tarpad_root[0].state == 1 && tarpad_root[0].type == 1);
    CHECK(tarpad_root[1].state == 1 && tarpad_root[1].type == 0 && tarpad_root[1].sw == 0);

    memset(cs_pad_info, 1, sizeof cs_pad_info);
    psp_1p_enforce_p2_disconnect(cs_pad_info);
    CHECK(cs_pad_info[0] == 1);
    CHECK(cs_pad_info[4] == 0 && cs_pad_info[5] == 0);

    CHECK(psp_1p_is_mode_blocked(PSP_1P_MODE_VS_2P) == 1);
    CHECK(psp_1p_is_mode_blocked(PSP_1P_MODE_NETWORK) == 1);
    CHECK(psp_1p_is_mode_blocked(PSP_1P_MODE_REPLAY) == 1);
    CHECK(psp_1p_is_mode_blocked(PSP_1P_MODE_ARCADE) == 0);
    CHECK(psp_1p_is_mode_blocked(PSP_1P_MODE_VS_CPU) == 0);
    CHECK(psp_1p_is_mode_blocked(PSP_1P_MODE_OPTION) == 0);

    memset(sys_work, 0, sizeof sys_work);
    sys_work[0] = 3; /* MainMenu */
    sys_work[1] = 4; /* confirm substate */
    sys_work[0x46] = PSP_1P_MODE_VS_2P;
    CHECK(psp_1p_guard_menu_state(sys_work) == 1);
    CHECK(sys_work[0x46] == PSP_1P_MODE_VS_CPU);
    CHECK(sys_work[1] == 3);

    sys_work[1] = 6;
    sys_work[0x46] = PSP_1P_MODE_NETWORK;
    CHECK(psp_1p_guard_menu_state(sys_work) == 1);
    CHECK(sys_work[0x46] == PSP_1P_MODE_ARCADE);
    CHECK(sys_work[1] == 3);

    memset(opt_work, 0, sizeof opt_work);
    psp_1p_apply_unlock_to(sys_work, opt_work, use_player);
    CHECK(use_player[0] == -1 && use_player[1] == -1);
    CHECK(opt_work[0x0A] == 1);
    CHECK(opt_work[0x0D] == 1);
    CHECK((opt_work[0x1F] & 3) == 3);
    CHECK(opt_work[0x4E] == 1 && opt_work[0x4F] == 1 && opt_work[0x50] == 1);
    {
        int32_t u0 = 0, u1 = 0;
        memcpy(&u0, sys_work + 0x164, 4);
        memcpy(&u1, sys_work + 0x168, 4);
        CHECK(u0 == -1 && u1 == -1);
    }

    uxtest_report("1p_ux_and_unlock", fails == before, tarpad_root[1].state, opt_work[0x0D]);
}

static void test_staff_credit_hook(void) {
    int before = fails;
    unsigned char fake_tbl[32];
    void *ptr;
    unsigned char *roll;
    int rc;

    memset(fake_tbl, 0, sizeof fake_tbl);
    fake_tbl[0] = 0xFE;
    fake_tbl[1] = 0x00; /* 'A' */
    fake_tbl[2] = 0xFE;
    fake_tbl[3] = 0xFF;

    psp_staff_init(0);
    ptr = fake_tbl;
    rc = psp_staff_hook(&ptr, fake_tbl, sizeof fake_tbl);
    CHECK(rc == 0 && ptr == fake_tbl);

    psp_staff_init(1);
    ptr = fake_tbl;
    rc = psp_staff_hook(&ptr, fake_tbl, sizeof fake_tbl);
    CHECK(rc == 1 && ptr != fake_tbl);
    roll = (unsigned char *)ptr;
    CHECK(roll[0] == 0xFE);
    /* Heading size 1 (0x91), colour 2 (0x82), centre 13 chars (0xAD), 'D' (3) */
    CHECK(roll[1] == 0x91 && roll[2] == 0x82 && roll[3] == 0xAD && roll[4] == 3);

    /* Calling again while ptr != fake_tbl is a no-op */
    rc = psp_staff_hook(&ptr, fake_tbl, sizeof fake_tbl);
    CHECK(rc == 0 && ptr == roll);

    uxtest_report("staff_credit_hook", fails == before, rc, roll[1]);
}

int uxtest_run_o32(void) {
    test_settings_first_run();
    test_settings_reload_and_apply();
    test_settings_validation();
    test_1p_ux_and_unlock();
    test_staff_credit_hook();
    return fails;
}
