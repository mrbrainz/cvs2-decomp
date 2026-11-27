/* Host unit tests for the flib pad decode (shims/host_paddec.c): synthetic scePadRead buffers -> tarpad_root,
   plus the flupdate_pad_* edge/repeat helpers. */
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "port_pad.h"
#include "port_host.h"

static int fails;
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s\n", __LINE__, #c); fails++; } } while (0)

/* hard: active-high DualShock2 bits (SELECT=0x1 .. SQUARE=0x8000); axes rx ry lx ly; one pressure for all 12. */
static void feed(int port, unsigned hard, const unsigned char ax[4], unsigned char pressure) {
    unsigned char b[32] = { 0 };
    unsigned inv = ~hard & 0xFFFF;
    int i;
    b[1] = 0x79; b[2] = (unsigned char)inv; b[3] = (unsigned char)(inv >> 8);
    memcpy(b + 4, ax, 4);
    for (i = 0; i < 12; i++) b[8 + i] = pressure;
    port_pad_test_raw(port, b);
}

static const unsigned char centre[4] = { 0x80, 0x80, 0x80, 0x80 };

int main(void) {
    unsigned char flpad[0x88], depth[16] = { 0 };
    int i;

    port_pad_set_keys(0, 0); port_pad_set_keys(1, 0);
    feed(0, 0, centre, 0); feed(1, 0, centre, 0);
    CHECK(tarPADInit() == 1);
    CHECK(tarpad_root[0].state == 0 && tarpad_root[0].sw == 0); /* state is only written by PADRead_for_PS2 */
    CHECK(tarpad_root[1].port == 1 && ps2pad_config[0][0] == 1 && ps2pad_config[0][1] == 1);

    /* Port state machine: mode query -> pressure mode -> read (id change) -> query again -> settled. */
    for (i = 0; i < 20; i++) tarPADRead();
    CHECK(tarpad_root[0].state == 1 && tarpad_root[0].type == 1 && tarpad_root[0].kind == 0x73); /* 1 = good read */
    CHECK(tarpad_root[0].ext == 1 && tarpad_root[0].sw == 0);
    CHECK(tarpad_root[2].state == 0 && tarpad_root[2].type == 0);

    /* Buttons: CROSS | UP | START with pressure 0x80 -> depth 0x40 on the pressure buttons, 0x7F otherwise. */
    feed(0, 0x4000 | 0x10 | 0x8, centre, 0x80);
    tarPADRead();
    CHECK(tarpad_root[0].sw == (FLPAD_CROSS | FLPAD_UP | FLPAD_START));
    CHECK(tarpad_root[0].depth[4] == 0x40 && tarpad_root[0].depth[0] == 0x40 && tarpad_root[0].depth[15] == 0x7F);
    CHECK(tarpad_root[0].depth[5] == 0x40); /* unpressed pressure buttons still report the pressure byte */

    /* Pressure threshold (mlPADConfigSetACRtoXX): 0x80/2 = 0x40 < 0x41 -> 0. */
    mlPADConfigSetACRtoXX(0, 0x41, 1, 1);
    tarPADRead();
    CHECK(tarpad_root[0].depth[4] == 0 && (tarpad_root[0].sw & FLPAD_CROSS));
    mlPADConfigSetACRtoXX(0, 1, 1, 1);

    /* Opposing directions cancel (etclever_wrong_data): UP|DOWN|LEFT -> LEFT. */
    feed(0, 0x10 | 0x40 | 0x80, centre, 0);
    tarPADRead();
    CHECK((tarpad_root[0].sw & 0xF) == FLPAD_LEFT);

    /* Analog: left stick full left (lx 0 -> -127), right stick full down (ry 0xFF -> 127). */
    { unsigned char ax[4] = { 0x80, 0xFF, 0x00, 0x80 };
      feed(0, 0, ax, 0); tarPADRead(); }
    { TARSTICK *l = &tarpad_root[0].stick[0], *r = &tarpad_root[0].stick[1];
      CHECK(l->x == -127 && l->y == 0 && l->pow == 127 && l->ang == 180);
      CHECK(fabsf(l->rad - 3.1415927f) < 1e-4f);
      CHECK(r->x == 0 && r->y == 127 && r->pow == 127 && r->ang == 270);
      CHECK((tarpad_root[0].sw >> 16 & 0xF) == FLPAD_LEFT && (tarpad_root[0].sw >> 20 & 0xF) == FLPAD_DOWN); }
    /* Dead zone: |v| = 5 < 10 zeroes the stick. */
    mlPADConfigSetACRtoXX(0, 1, 10, 10);
    { unsigned char ax[4] = { 0x80, 0x80, 0x85, 0x80 };
      feed(0, 0, ax, 0); tarPADRead(); }
    CHECK(tarpad_root[0].stick[0].x == 0 && tarpad_root[0].stick[0].pow == 0);

    /* Disconnect: scePadGetState 0 -> state 1, no type, no buttons; reconnect settles again. */
    feed(0, 0x4000, centre, 0);
    port_pad_test_state(0, 0);
    tarPADRead();
    CHECK(tarpad_root[0].state == 1 && tarpad_root[0].type == 0 && tarpad_root[0].sw == 0);
    port_pad_test_state(0, -1);
    for (i = 0; i < 20; i++) tarPADRead();
    CHECK(tarpad_root[0].state == 1 && (tarpad_root[0].sw & FLPAD_CROSS));
    /* scePadRead status byte 0xFF (no data) -> previous buffer, state 2 */
    { unsigned char b[32] = { 0xFF, 0x79, 0xFF, 0xFF };
      port_pad_test_raw(0, b); tarPADRead(); CHECK(tarpad_root[0].state == 2); }

    /* Real host path (no raw override): keyboard/override keys reach tarpad via scePadRead. */
    port_pad_test_raw(0, NULL);
    port_pad_set_keys(0, 0x2000); /* CIRCLE */
    tarPADRead();
    CHECK(tarpad_root[0].sw & FLPAD_CIRCLE);
    port_pad_set_keys(0, 0);

    /* Edges and held counters on a flpad_root entry. */
    memset(flpad, 0, sizeof flpad);
#define W(o) (*(unsigned *)(flpad + (o)))
    flupdate_pad_button_data(flpad, FLPAD_CROSS); flupdate_pad_on_cnt(flpad);
    CHECK(W(0x8) == FLPAD_CROSS && W(0x10) == FLPAD_CROSS && W(0x14) == 0 && W(0x18) == FLPAD_CROSS);
    CHECK(flpad[0x48 + 2 * 4] == 1);
    for (i = 0; i < 2; i++) { flupdate_pad_button_data(flpad, FLPAD_CROSS); flupdate_pad_on_cnt(flpad); }
    CHECK(W(0x10) == 0 && W(0x18) == 0 && flpad[0x48 + 2 * 4] == 3);
    for (i = 0; i < 300; i++) { flupdate_pad_button_data(flpad, FLPAD_CROSS); flupdate_pad_on_cnt(flpad); }
    CHECK(flpad[0x48 + 2 * 4] == 0xFF);
    flupdate_pad_button_data(flpad, FLPAD_CIRCLE); flupdate_pad_on_cnt(flpad);
    CHECK(W(0x10) == FLPAD_CIRCLE && W(0x14) == FLPAD_CROSS && W(0x18) == (FLPAD_CIRCLE | FLPAD_CROSS));
    CHECK(flpad[0x48 + 2 * 4] == 0 && flpad[0x48 + 2 * 5] == 1);

    /* flupdate_pad_stick_dir: atan2(y, x), quirky x + y == 0 test. */
    { TARSTICK s = { 0, 50, 0, 0, 0 }; flupdate_pad_stick_dir(&s); CHECK(fabsf(s.rad - 1.5707964f) < 1e-4f);
      s.x = 5; s.y = -5; s.rad = 9; flupdate_pad_stick_dir(&s); CHECK(s.rad == 0); }

    /* padconf_setup_depth raises the masked entries only. */
    depth[0] = 0x10; depth[4] = 0x70;
    padconf_setup_depth(depth, 0x40, FLPAD_UP | FLPAD_CROSS);
    CHECK(depth[0] == 0x40 && depth[4] == 0x70 && depth[1] == 0);

    /* Pad glue (host_padglue.c): host key press -> scePadRead -> tarPADRead -> mlPADGetALL -> flpad_root/conf. */
    CHECK(sizeof(FLPAD) == 0x88 && sizeof(FLPAD_CONFIG) == 0x2C);
    port_pad_set_keys(0, 0); port_pad_set_keys(1, 0);
    CHECK(mlPADInitialize() == 1);
    CHECK(flpad_adr[0] == flpad_root && flpad_adr[1] == flpad_conf && flpad_config[3].map[23] == 23);
    CHECK(flpad_config[0].map_x[0] == 0x18 && ps2pad_config[2][0] == 1 && ps2pad_config[2][2] == 1);
    for (i = 0; i < 20; i++) mlPADGetALL();
    CHECK(flpad_root[0].state == 1 && flpad_root[0].type == 1 && flpad_root[1].port == 1);
    CHECK(NumOfValidPads == 2 && flpad_root[0].sw == 0 && flpad_conf[0].sw == 0);
    port_pad_set_keys(0, 0x4000 | 0x80); /* CROSS + LEFT */
    mlPADGetALL();
    CHECK(flpad_root[0].sw == (FLPAD_CROSS | FLPAD_LEFT) && flpad_root[0].trg == flpad_root[0].sw);
    CHECK(flpad_root[0].trg2 == flpad_root[0].trg && flpad_root[0].on_cnt[4] == 1 && flpad_root[0].depth[4] == 0x7F);
    CHECK(flpad_conf[0].sw == flpad_root[0].sw && flpad_conf[0].depth[2] == 0x7F && flpad_conf[0].on_cnt[2] == 1);
    CHECK(flpad_root[1].sw == 0);
    mlPADGetALL();
    CHECK(flpad_root[0].trg == 0 && flpad_root[0].on_cnt[4] == 2 && flpad_conf[0].on_cnt[4] == 2);
    /* Config: d-pad flip 1 swaps L/R (bits and depth), map[4] = 5 routes CROSS to CIRCLE. */
    flpad_config[0].flip[0] = 1; flpad_config[0].map[4] = 5;
    mlPADGetALL();
    CHECK(flpad_root[0].sw == (FLPAD_CROSS | FLPAD_LEFT));
    CHECK(flpad_conf[0].sw == (FLPAD_CIRCLE | FLPAD_RIGHT) && flpad_conf[0].trg == flpad_conf[0].sw);
    CHECK(flpad_conf[0].depth[3] == 0x7F && flpad_conf[0].depth[5] == 0x7F && flpad_conf[0].depth[4] == 0);
    port_pad_set_keys(0, 0);
    mlPADGetALL();
    CHECK(flpad_root[0].sw == 0 && flpad_root[0].rel == (FLPAD_CROSS | FLPAD_LEFT) && flpad_root[0].on_cnt[4] == 0);
    CHECK(flpad_conf[0].rel == (FLPAD_CIRCLE | FLPAD_RIGHT));
    /* Sticks reach flpad_root; flpad_conf sticks are never copied from it (only flipped in place, as in the asm). */
    { static const unsigned char right[4] = { 0x80, 0x80, 0xFF, 0x80 };
      feed(0, 0, right, 0); mlPADGetALL();
      CHECK(flpad_root[0].stick[0].x == 127 && (flpad_root[0].sw & (FLPAD_RIGHT << 16)));
      CHECK(flpad_conf[0].stick[0].x == 0 && (flpad_conf[0].sw & (FLPAD_RIGHT << 16)));
      flpad_config[0].flip[1] = 1; mlPADGetALL();
      CHECK(flpad_conf[0].sw & (FLPAD_LEFT << 16));
      port_pad_test_raw(0, NULL); }
    flpad_config[0] = fltpad_config_basic;

    tarPADFixedAnalogSelectSwitch(1);
    CHECK(flPadFixedAnalogSelectSwitch[0] == 1 && flPadFixedAnalogSelectSwitch[3] == 1);

    printf(fails ? "test_host_pad: %d FAILED\n" : "test_host_pad: OK\n", fails);
    return fails != 0;
}
