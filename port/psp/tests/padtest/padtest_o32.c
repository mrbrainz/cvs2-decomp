/* o32 test suite for P17 (clang o32):
 * 1. psp_platform bridges (ctrl, RTC local time, system time, vblank)
 * 2. test_host_pad logic (host_paddec + host_padglue + host_pad)
 * 3. 6-button LP/MP/HP/LK/MK/HK mapping + D-pad/analog + 3P/3K macros + settings.txt
 * 4. L+R+Select live stretch/fit toggle & Select-mask isolation (CS_SoftResetCheck safe)
 * 5. QUIT_AFTER clean exit
 * 6. Forced-render-load 59.94 logic steps/s vblank frame-skip */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port_host.h"
#include "port_pad.h"
#include "psp_pad.h"
#include "psp_platform.h"
#include "psp_vblank.h"

void psp_log(const char *s);
const char *padtest_game_dir(void);
void padtest_report(const char *name, int pass, int d1, int d2);

/* Stub required by host_pad.c */
unsigned port_plugin_dispatch_input(int port, unsigned buttons) {
    (void)port;
    return buttons;
}

static int fails;
#define CHECK(cond) do { \
    if (!(cond)) { \
        char _b[160]; \
        snprintf(_b, sizeof _b, "FAIL line %d: %s\n", __LINE__, #cond); \
        psp_log(_b); \
        fails++; \
    } \
} while (0)

static void feed_raw(int port, unsigned hard, const unsigned char ax[4], unsigned char pressure) {
    unsigned char b[32];
    unsigned inv = ~hard & 0xFFFFu;
    int i;
    memset(b, 0, sizeof b);
    b[1] = 0x79;
    b[2] = (unsigned char)inv;
    b[3] = (unsigned char)(inv >> 8);
    memcpy(b + 4, ax, 4);
    for (i = 0; i < 12; i++) b[8 + i] = pressure;
    port_pad_test_raw(port, b);
}

static const unsigned char centre[4] = { 0x80, 0x80, 0x80, 0x80 };

static void test_platform_bridges(void) {
    int before = fails;
    PspPlatCtrl ctrl;
    PspPlatLocalTime lt;
    uint64_t t0 = 0, t1 = 0;
    unsigned int vc0, vc1;

    CHECK(psp_plat_ctrl_read(&ctrl) >= 0);
    CHECK(psp_plat_local_time(&lt) == 0);
    CHECK(lt.year >= 2020 && lt.month >= 1 && lt.month <= 12 && lt.day >= 1 && lt.day <= 31);

    vc0 = psp_plat_vcount();
    CHECK(psp_plat_system_time_us(&t0) == 0);
    psp_plat_wait_vblank();
    vc1 = psp_plat_vcount();
    CHECK(psp_plat_system_time_us(&t1) == 0);
    CHECK(vc1 > vc0);
    CHECK(t1 > t0);

    padtest_report("platform_bridges", fails == before, (int)(vc1 - vc0), (int)(t1 - t0));
}

static void test_host_pad_logic(void) {
    int before = fails, i;
    unsigned char flpad[0x88], depth[16];

    memset(depth, 0, sizeof depth);
    port_pad_set_keys(0, 0);
    port_pad_set_keys(1, 0);
    feed_raw(0, 0, centre, 0);
    feed_raw(1, 0, centre, 0);

    CHECK(tarPADInit() == 1);
    CHECK(tarpad_root[0].state == 0 && tarpad_root[0].sw == 0);
    CHECK(tarpad_root[1].port == 1 && ps2pad_config[0][0] == 1 && ps2pad_config[0][1] == 1);

    for (i = 0; i < 20; i++) tarPADRead();
    CHECK(tarpad_root[0].state == 1 && tarpad_root[0].type == 1 && tarpad_root[0].kind == 0x73);
    CHECK(tarpad_root[0].ext == 1 && tarpad_root[0].sw == 0);
    CHECK(tarpad_root[2].state == 0 && tarpad_root[2].type == 0);

    feed_raw(0, 0x4000 | 0x10 | 0x8, centre, 0x80);
    tarPADRead();
    CHECK(tarpad_root[0].sw == (FLPAD_CROSS | FLPAD_UP | FLPAD_START));
    CHECK(tarpad_root[0].depth[4] == 0x40 && tarpad_root[0].depth[0] == 0x40 && tarpad_root[0].depth[15] == 0x7F);
    CHECK(tarpad_root[0].depth[5] == 0x40);

    mlPADConfigSetACRtoXX(0, 0x41, 1, 1);
    tarPADRead();
    CHECK(tarpad_root[0].depth[4] == 0 && (tarpad_root[0].sw & FLPAD_CROSS));
    mlPADConfigSetACRtoXX(0, 1, 1, 1);

    feed_raw(0, 0x10 | 0x40 | 0x80, centre, 0);
    tarPADRead();
    CHECK((tarpad_root[0].sw & 0xF) == FLPAD_LEFT);

    {
        unsigned char ax[4] = { 0x80, 0xFF, 0x00, 0x80 };
        TARSTICK *l = &tarpad_root[0].stick[0], *r = &tarpad_root[0].stick[1];
        feed_raw(0, 0, ax, 0);
        tarPADRead();
        CHECK(l->x == -127 && l->y == 0 && l->pow == 127 && l->ang == 180);
        CHECK(fabsf(l->rad - 3.1415927f) < 1e-4f);
        CHECK(r->x == 0 && r->y == 127 && r->pow == 127 && r->ang == 270);
        CHECK((tarpad_root[0].sw >> 16 & 0xF) == FLPAD_LEFT && (tarpad_root[0].sw >> 20 & 0xF) == FLPAD_DOWN);
    }

    mlPADConfigSetACRtoXX(0, 1, 10, 10);
    {
        unsigned char ax[4] = { 0x80, 0x80, 0x85, 0x80 };
        feed_raw(0, 0, ax, 0);
        tarPADRead();
    }
    CHECK(tarpad_root[0].stick[0].x == 0 && tarpad_root[0].stick[0].pow == 0);

    feed_raw(0, 0x4000, centre, 0);
    port_pad_test_state(0, 0);
    tarPADRead();
    CHECK(tarpad_root[0].state == 1 && tarpad_root[0].type == 0 && tarpad_root[0].sw == 0);
    port_pad_test_state(0, -1);
    for (i = 0; i < 20; i++) tarPADRead();
    CHECK(tarpad_root[0].state == 1 && (tarpad_root[0].sw & FLPAD_CROSS));

    {
        unsigned char b[32] = { 0xFF, 0x79, 0xFF, 0xFF };
        port_pad_test_raw(0, b);
        tarPADRead();
        CHECK(tarpad_root[0].state == 2);
    }

    port_pad_test_raw(0, NULL);
    port_pad_set_keys(0, 0x2000);
    tarPADRead();
    CHECK(tarpad_root[0].sw & FLPAD_CIRCLE);
    port_pad_set_keys(0, 0);

    memset(flpad, 0, sizeof flpad);
#define W(o) (*(unsigned *)(flpad + (o)))
    flupdate_pad_button_data(flpad, FLPAD_CROSS);
    flupdate_pad_on_cnt(flpad);
    CHECK(W(0x8) == FLPAD_CROSS && W(0x10) == FLPAD_CROSS && W(0x14) == 0 && W(0x18) == FLPAD_CROSS);
    CHECK(flpad[0x48 + 2 * 4] == 1);
    for (i = 0; i < 2; i++) { flupdate_pad_button_data(flpad, FLPAD_CROSS); flupdate_pad_on_cnt(flpad); }
    CHECK(W(0x10) == 0 && W(0x18) == 0 && flpad[0x48 + 2 * 4] == 3);
    for (i = 0; i < 300; i++) { flupdate_pad_button_data(flpad, FLPAD_CROSS); flupdate_pad_on_cnt(flpad); }
    CHECK(flpad[0x48 + 2 * 4] == 0xFF);
    flupdate_pad_button_data(flpad, FLPAD_CIRCLE);
    flupdate_pad_on_cnt(flpad);
    CHECK(W(0x10) == FLPAD_CIRCLE && W(0x14) == FLPAD_CROSS && W(0x18) == (FLPAD_CIRCLE | FLPAD_CROSS));
    CHECK(flpad[0x48 + 2 * 4] == 0 && flpad[0x48 + 2 * 5] == 1);
#undef W

    {
        TARSTICK s = { 0, 50, 0, 0, 0 };
        flupdate_pad_stick_dir(&s);
        CHECK(fabsf(s.rad - 1.5707964f) < 1e-4f);
        s.x = 5; s.y = -5; s.rad = 9;
        flupdate_pad_stick_dir(&s);
        CHECK(s.rad == 0);
    }

    depth[0] = 0x10; depth[4] = 0x70;
    padconf_setup_depth(depth, 0x40, FLPAD_UP | FLPAD_CROSS);
    CHECK(depth[0] == 0x40 && depth[4] == 0x70 && depth[1] == 0);

    CHECK(sizeof(FLPAD) == 0x88 && sizeof(FLPAD_CONFIG) == 0x2C);
    port_pad_set_keys(0, 0);
    port_pad_set_keys(1, 0);
    CHECK(mlPADInitialize() == 1);
    for (i = 0; i < 20; i++) mlPADGetALL();
    CHECK(flpad_root[0].state == 1 && flpad_root[0].type == 1 && NumOfValidPads == 2);

    port_pad_set_keys(0, 0x4000 | 0x80);
    mlPADGetALL();
    CHECK(flpad_root[0].sw == (FLPAD_CROSS | FLPAD_LEFT) && flpad_root[0].trg == flpad_root[0].sw);
    port_pad_set_keys(0, 0);
    mlPADGetALL();

    padtest_report("host_pad_logic", fails == before, fails - before, (int)NumOfValidPads);
}

static void test_six_button_and_macros(void) {
    int before = fails, i;
    PspPadConfig cfg;
    PspPlatCtrl raw;
    PspPadState st;
    static const struct { uint32_t psp; uint16_t ps2; unsigned soft; } atk[6] = {
        { PSP_PAD_CTRL_SQUARE,   PS2_HARD_SQUARE,   FLPAD_SQUARE },   /* LP */
        { PSP_PAD_CTRL_TRIANGLE, PS2_HARD_TRIANGLE, FLPAD_TRI },      /* MP */
        { PSP_PAD_CTRL_RTRIGGER, PS2_HARD_R1,       FLPAD_R1 },       /* HP */
        { PSP_PAD_CTRL_CROSS,    PS2_HARD_CROSS,    FLPAD_CROSS },    /* LK */
        { PSP_PAD_CTRL_CIRCLE,   PS2_HARD_CIRCLE,   FLPAD_CIRCLE },   /* MK */
        { PSP_PAD_CTRL_LTRIGGER, PS2_HARD_R2,       FLPAD_R2 },       /* HK */
    };

    psp_pad_config_default(&cfg);
    psp_pad_set_config(&cfg);
    psp_pad_reset_state();

    CHECK(mlPADInitialize() == 1);
    for (i = 0; i < 20; i++) mlPADGetALL();

    for (i = 0; i < 6; i++) {
        memset(&raw, 0, sizeof raw);
        raw.buttons = atk[i].psp;
        raw.lx = 0x80;
        raw.ly = 0x80;
        psp_pad_decode(&raw, &st);
        CHECK(st.buttons == atk[i].ps2);
        port_pad_set_keys(0, st.buttons);
        mlPADGetALL();
        CHECK(flpad_root[0].sw == atk[i].soft);
    }
    port_pad_set_keys(0, 0);
    mlPADGetALL();

    /* The nub as a second d-pad: off by default here, eight sectors, the d-pad wins */
    {
        static const struct { uint8_t x, y; unsigned want; } nub[] = {
            {0x80, 0x80, 0}, {0x9C, 0x70, 0}, {0xFF, 0x80, PS2_HARD_RIGHT}, {0x00, 0x90, PS2_HARD_LEFT},
            {0x80, 0xFF, PS2_HARD_DOWN}, {0x88, 0x00, PS2_HARD_UP}, {0xD0, 0xD0, PS2_HARD_DOWN | PS2_HARD_RIGHT},
            {0x30, 0xC0, PS2_HARD_DOWN | PS2_HARD_LEFT}, {0x30, 0x30, PS2_HARD_UP | PS2_HARD_LEFT}};
        PspPadConfig nc;
        unsigned k;
        psp_pad_get_config(&nc);
        memset(&raw, 0, sizeof raw);
        raw.lx = 0xFF; raw.ly = 0x80;
        psp_pad_decode(&raw, &st);
        CHECK(st.buttons == 0);
        nc.nub = PSP_PAD_NUB_ON;
        psp_pad_set_config(&nc);
        for (k = 0; k < sizeof nub / sizeof nub[0]; k++) {
            raw.lx = nub[k].x; raw.ly = nub[k].y;
            psp_pad_decode(&raw, &st);
            CHECK(st.buttons == nub[k].want);
        }
        raw.buttons = PSP_PAD_CTRL_UP;
        psp_pad_decode(&raw, &st);
        CHECK(st.buttons == PS2_HARD_UP);
        nc.nub = PSP_PAD_NUB_AUTO;
        psp_pad_set_config(&nc);
        memset(&raw, 0, sizeof raw);
        raw.lx = raw.ly = 0x80;
    }

    /* dpad_fix: down, nothing, left + punch -> down, nothing, down-left, left + punch */
    {
        const uint32_t D = PSP_PAD_CTRL_DOWN, L = PSP_PAD_CTRL_LEFT, R = PSP_PAD_CTRL_RIGHT, P = PSP_PAD_CTRL_SQUARE;
        const uint32_t in[] = {D, 0, 0, L | P, L, 0, 0, 0, 0, 0, 0, 0, D, R, D | R, R, L, R, D};
        const uint32_t want[] = {D, 0, 0, D | L, L | P, 0, 0, 0, 0, 0, 0, 0, D, D | R, D | R, R, L, R, D | R};
        unsigned k;
        psp_pad_reset_state();
        for (k = 0; k < sizeof in / sizeof in[0]; k++) CHECK(psp_pad_bridge(in[k]) == want[k]);
        psp_pad_reset_state();
    }

    /* D-pad + analog deadzone */
    raw.buttons = PSP_PAD_CTRL_UP | PSP_PAD_CTRL_LEFT;
    raw.lx = 0x85; /* within deadzone 16 -> 0x80 */
    raw.ly = 0x10; /* outside deadzone -> 0x10 */
    psp_pad_decode(&raw, &st);
    CHECK(st.buttons == (PS2_HARD_UP | PS2_HARD_LEFT));
    CHECK(st.axes[2] == 0x80 && st.axes[3] == 0x10);

    /* 3P/3K macros */
    cfg.macro_l = PSP_PAD_MACRO_3K;
    cfg.macro_r = PSP_PAD_MACRO_3P;
    psp_pad_set_config(&cfg);
    raw.buttons = PSP_PAD_CTRL_LTRIGGER;
    raw.lx = 0x80; raw.ly = 0x80;
    psp_pad_decode(&raw, &st);
    CHECK(st.buttons == PS2_HARD_3K);
    raw.buttons = PSP_PAD_CTRL_RTRIGGER;
    psp_pad_decode(&raw, &st);
    CHECK(st.buttons == PS2_HARD_3P);

    /* settings.txt parser */
    {
        char sp[224];
        FILE *f;
        snprintf(sp, sizeof sp, "%s/test_settings.txt", padtest_game_dir());
        f = fopen(sp, "w");
        CHECK(f != NULL);
        if (f) {
            fprintf(f, "# test\npad_l=3p\npad_r=3k\npad_deadzone=24\nstretch=1\n");
            fclose(f);
            psp_pad_config_default(&cfg);
            CHECK(psp_pad_load_settings(&cfg, sp) == 0);
            CHECK(cfg.macro_l == PSP_PAD_MACRO_3P);
            CHECK(cfg.macro_r == PSP_PAD_MACRO_3K);
            CHECK(cfg.analog_deadzone == 24);
            CHECK(cfg.stretch_mode == 1);
            remove(sp);
        }
    }

    psp_pad_config_default(&cfg);
    psp_pad_set_config(&cfg);
    psp_pad_reset_state();
    padtest_report("six_button_and_macros", fails == before, fails - before, 6);
}

static void test_stretch_combo_select_mask(void) {
    int before = fails;
    PspPadConfig cfg;
    PspPlatCtrl raw;
    PspPadState st;

    psp_pad_config_default(&cfg);
    psp_pad_set_config(&cfg);
    psp_pad_reset_state();

    /* Normal Select+Start passes Select through */
    memset(&raw, 0, sizeof raw);
    raw.lx = 0x80; raw.ly = 0x80;
    raw.buttons = PSP_PAD_CTRL_SELECT | PSP_PAD_CTRL_START;
    psp_pad_decode(&raw, &st);
    CHECK(st.buttons == (PS2_HARD_SELECT | PS2_HARD_START));
    CHECK(st.stretch_toggled == 0 && st.stretch_mode == 0);

    /* L+R+Select+Start: toggles stretch_mode, masks PS2_HARD_SELECT so CS_SoftResetCheck never fires */
    raw.buttons = PSP_PAD_CTRL_LTRIGGER | PSP_PAD_CTRL_RTRIGGER | PSP_PAD_CTRL_SELECT | PSP_PAD_CTRL_START;
    psp_pad_decode(&raw, &st);
    CHECK((st.buttons & PS2_HARD_SELECT) == 0);
    CHECK((st.buttons & PS2_HARD_START) == PS2_HARD_START);
    CHECK(st.combo_active == 1 && st.stretch_toggled == 1 && st.stretch_mode == 1);

    port_pad_set_keys(0, st.buttons);
    mlPADGetALL();
    CHECK((flpad_root[0].sw & FLPAD_SELECT) == 0);
    CHECK((flpad_root[0].sw & FLPAD_START) == FLPAD_START);

    /* Holding L+R+Select on next frame keeps Select masked and does not re-toggle */
    psp_pad_decode(&raw, &st);
    CHECK((st.buttons & PS2_HARD_SELECT) == 0);
    CHECK(st.stretch_toggled == 0 && st.stretch_mode == 1);

    /* Release then press again toggles back to 0 */
    raw.buttons = 0;
    psp_pad_decode(&raw, &st);
    CHECK(st.combo_active == 0 && st.stretch_mode == 1);

    raw.buttons = PSP_PAD_CTRL_LTRIGGER | PSP_PAD_CTRL_RTRIGGER | PSP_PAD_CTRL_SELECT;
    psp_pad_decode(&raw, &st);
    CHECK((st.buttons & PS2_HARD_SELECT) == 0);
    CHECK(st.stretch_toggled == 1 && st.stretch_mode == 0);

    port_pad_set_keys(0, 0);
    mlPADGetALL();
    padtest_report("stretch_combo_select_mask", fails == before, fails - before, st.stretch_mode);
}

typedef struct LoadCtx {
    uint32_t updates;
    uint32_t renders;
    uint32_t busy_us;
} LoadCtx;

static void cb_update(void *user, int is_last_step) {
    LoadCtx *c = (LoadCtx *)user;
    (void)is_last_step;
    c->updates++;
}

static void cb_render(void *user) {
    LoadCtx *c = (LoadCtx *)user;
    c->renders++;
    if (c->busy_us > 0) {
        uint64_t t0 = 0, t1 = 0;
        psp_plat_system_time_us(&t0);
        do {
            psp_plat_system_time_us(&t1);
        } while ((t1 - t0) < c->busy_us);
    }
}

static void test_quit_after(void) {
    int before = fails;
    LoadCtx ctx = { 0, 0, 0 };
    PspVblankCallbacks cb = { cb_update, cb_render, NULL, &ctx };
    PspVblankStats st;

    setenv("QUIT_AFTER", "15", 1);
    setenv("PROFILE", "0", 1);
    psp_vblank_init();
    psp_vblank_run(&cb);
    psp_vblank_stats(&st);

    CHECK(psp_vblank_quit_requested() == 1);
    CHECK(st.total_steps == 15 && ctx.updates == 15);
    CHECK(st.total_renders == 15 && ctx.renders == 15);

    padtest_report("quit_after_15", fails == before, (int)st.total_steps, (int)st.total_renders);
}

static void test_vblank_frame_skip(void) {
    int before = fails;
    LoadCtx ctx = { 0, 0, 35000 }; /* 35 ms render load (> 2 vblanks at 59.94 Hz) */
    PspVblankCallbacks cb = { cb_update, cb_render, NULL, &ctx };
    PspVblankStats st;
    unsigned int vc0, vc1, dv;
    float eff_fps;

    setenv("QUIT_AFTER", "60", 1);
    setenv("PROFILE", "1", 1);
    psp_vblank_init();
    vc0 = psp_plat_vcount();
    psp_vblank_run(&cb);
    vc1 = psp_plat_vcount();
    psp_vblank_stats(&st);

    dv = vc1 - vc0;
    eff_fps = dv ? ((float)st.total_steps * 59.94f / (float)dv) : 0.0f;

    CHECK(st.total_steps == 60 && ctx.updates == 60);
    CHECK(st.total_renders < st.total_steps);
    CHECK(st.dropped_render > 0);
    CHECK(eff_fps >= 55.0f && eff_fps <= 65.0f);

    padtest_report("vblank_frame_skip_59_94hz", fails == before,
                   (int)(eff_fps * 100.0f), (int)st.dropped_render);
}

int padtest_run_o32(void) {
    fails = 0;
    test_platform_bridges();
    test_host_pad_logic();
    test_six_button_and_macros();
    test_stretch_combo_select_mask();
    test_quit_after();
    test_vblank_frame_skip();
    return fails;
}
