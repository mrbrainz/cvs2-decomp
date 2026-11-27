/* flib pad decode: tarPADInit/tarPADRead/PADRead_for_PS2 turn scePadRead buffers into tarpad_root, plus the
   flupdate_pad_* helpers mlPADGetALL/flPADACRConf use on flpad_root. Follows the asm in
   asm/nonmatchings/{flinitphasestarted,flupdate,set_136DB0}; layouts in include/port_pad.h and FLIB.md. */
#include <math.h>
#include <string.h>
#include "port_pad.h"
#include "port_host.h"

int scePadInit(int); int scePadPortOpen(int, int, void *); int scePadGetSlotMax(int);
int scePadGetState(int, int); int scePadGetReqState(int, int); int scePadInfoMode(int, int, int, int);
int scePadSetMainMode(int, int, int, int); int scePadInfoPressMode(int, int); int scePadEnterPressMode(int, int);
int scePadSetActAlign(int, int, const unsigned char *); int scePadRead(int, int, unsigned char *);

_Static_assert(sizeof(TARPAD) == 0x34, "TARPAD");
_Static_assert(sizeof(TARSTICK) == 0x0C, "TARSTICK");

TARPAD tarpad_root[4];
short ps2pad_config[4][4];
unsigned char flPadFASS[4], flPadFixedAnalogSelectSwitch[4];
int MtapPort;
static PS2SLOT ps2slot[4];
static unsigned char ps2pad_state[4][32], ps2pad_backup[4][32], ps2pad_clear[32];
static unsigned char pad_dma_buf[4][0x100];

/* Data tables, copied from the ELF (.data 0x3C2030..0x3C2290). */
const unsigned flpad_io_map[25] = { 0x1, 0x2, 0x4, 0x8, 0x10, 0x20, 0x40, 0x80, 0x100, 0x200, 0x400, 0x800, 0x1000,
    0x2000, 0x4000, 0x8000, 0x10000, 0x20000, 0x40000, 0x80000, 0x100000, 0x200000, 0x400000, 0x800000, 0 };
/* soft bit i <- {hard (inverted 0x79 halfword) mask, pressure kind: 1 dpad, 2 buttons, 3 shoulders, 0 none} */
static const unsigned ps2pad_hard_to_soft[16][2] = { { 0x10, 1 }, { 0x40, 1 }, { 0x80, 1 }, { 0x20, 1 },
    { 0x4000, 2 }, { 0x2000, 2 }, { 0x200, 3 }, { 0x100, 3 }, { 0x8000, 2 }, { 0x1000, 2 }, { 0x800, 3 },
    { 0x400, 3 }, { 0x2, 0 }, { 0x4, 0 }, { 0x1, 0 }, { 0x8, 0 } };
/* soft bit -> index into the 12 pressure bytes (rdata[8..19]: R L U D tri circle cross square L1 R1 L2 R2) */
static const unsigned char ps2pad_an_rm_map[12] = { 2, 3, 1, 0, 6, 5, 11, 10, 7, 4, 9, 8 };
static const short ps2PadShotConf_Basic[4] = { 1, 1, 1, 0 };
static const unsigned char etclever_wrong_data[16] = { 0, 1, 2, 0, 4, 5, 6, 4, 8, 9, 10, 8, 0, 1, 2, 0 };
static const unsigned char anon_184[6] = { 0, 1, 0xFF, 0xFF, 0xFF, 0xFF };
static const unsigned char ps2lever_analog_to_digital[8][8] = {
    { 5, 5, 1, 1, 1, 1, 9, 9 }, { 5, 5, 5, 1, 1, 9, 9, 9 }, { 4, 5, 5, 0, 0, 9, 9, 8 }, { 4, 4, 0, 0, 0, 0, 8, 8 },
    { 4, 4, 0, 0, 0, 0, 8, 8 }, { 4, 6, 6, 0, 0, 10, 10, 8 }, { 6, 6, 6, 2, 2, 10, 10, 10 }, { 6, 6, 2, 2, 2, 2, 10, 10 } };

#define TWO_PI 6.2831855f /* 0x40C90FDB */

void Set_Interface_Type(TARPAD *p, unsigned char id) {
    switch (id) {
    case 0x79: p->type = 1; p->kind = 0x73; break;
    case 0x73: p->type = 1; p->kind = 0x60; break;
    case 0x41: p->type = 1; p->kind = 0; break;
    case 0x63: p->type = 8; p->kind = 0; break;
    case 0: p->type = 0; p->kind = 0; break;
    default: p->type = 0x8000; p->kind = 0; break; /* incl. 0x23, 0x53 */
    }
}

/* 8x8 table indexed by (v + 127) >> 5; v is -127..127 so the index is 0..7. */
int lever_analog_to_digital(short x, short y) {
    return ps2lever_analog_to_digital[(y + 0x7F) / 32][(x + 0x7F) / 32];
}

void update_pad_stick_dir(TARSTICK *s, short dead) {
    double d;
    if ((s->x | s->y) == 0) s->rad = 0;
    else {
        float r = (float)atan2(-(double)s->y, (double)s->x);
        s->rad = r < 0 ? r + TWO_PI : r;
    }
    s->ang = (short)(int)(360.0f * (s->rad / TWO_PI));
    d = sqrt((double)(s->x * s->x) + (double)(s->y * s->y));
    s->pow = (short)(int)d;
    if (s->pow >= 0x80) s->pow = 0x7F;
    if (s->pow < dead) { s->x = s->y = 0; s->rad = 0; s->ang = 0; s->pow = 0; }
}

void ps2PADWorkClear(void) {
    memset(tarpad_root, 0, sizeof tarpad_root);
    memset(ps2pad_state, 0, sizeof ps2pad_state);
    memset(ps2pad_backup, 0, sizeof ps2pad_backup);
    memset(ps2pad_clear, 0, sizeof ps2pad_clear);
}

void pad_port_open(int port, int slot, PS2SLOT *s) {
    if (scePadPortOpen(port, slot, s->dma) == 1) { s->state = 1; s->phase = 0xA; s->port = port; s->slot = slot; }
}

void tarPADFixedAnalogSelectSwitch(unsigned char v) { memset(flPadFixedAnalogSelectSwitch, v, 4); }
void mlPADFixedAnalogSelectSwitch(unsigned char v) { tarPADFixedAnalogSelectSwitch(v); }

void mlPADConfigSetACRtoXX(int pad, short thr, short dzl, short dzr) {
    ps2pad_config[pad][0] = thr; ps2pad_config[pad][1] = dzl; ps2pad_config[pad][2] = dzr;
}

int tarPADInit(void) {
    int i, n;
    MtapPort = -1;
    if (scePadInit(0) != 1) return 0;
    ps2PADWorkClear();
    ps2pad_clear[0] = 0xFF; ps2pad_clear[2] = ps2pad_clear[3] = 0xFF;
    for (i = 0; i < 4; i++) memcpy(ps2pad_backup[i], ps2pad_clear, 32);
    for (i = 0; i < 4; i++) {
        ps2slot[i].state = ps2slot[i].phase = ps2slot[i].port = ps2slot[i].slot = ps2slot[i].ext = 0;
        ps2slot[i].dma = pad_dma_buf[i];
    }
    if (MtapPort == -1) { pad_port_open(0, 0, &ps2slot[0]); pad_port_open(1, 0, &ps2slot[1]); }
    else { /* multitap (unused: MtapPort is always -1 here) */
        n = scePadGetSlotMax(MtapPort);
        for (i = 0; i < n; i++) pad_port_open(MtapPort, i, &ps2slot[i]);
        if (n < 4) pad_port_open((MtapPort + 1) & 1, 0, &ps2slot[i]);
    }
    for (i = 0; i < 4; i++) {
        memcpy(ps2pad_config[i], ps2PadShotConf_Basic, 8);
        tarpad_root[i].port = ps2slot[i].port; tarpad_root[i].slot = ps2slot[i].slot;
        flPadFASS[i] = 0; flPadFixedAnalogSelectSwitch[i] = 0;
    }
    return 1;
}

static void axis(TARSTICK *s, const unsigned char *xy) {
    s->x = xy[0] - 0x80; s->y = xy[1] - 0x80;
    if (s->x < -0x7F) s->x = -0x7F;
    if (s->y < -0x7F) s->y = -0x7F;
}

/* Port state machine (ps2slot.phase): 0x0A query mode -> 0x28/0x29/0x2A analog lock (if
   flPadFixedAnalogSelectSwitch) or 0x46/0x4C/0x4D pressure mode -> 0x5A reading. */
int PADRead_for_PS2(int n) {
    PS2SLOT *s = &ps2slot[n];
    TARPAD *p = &tarpad_root[n];
    unsigned char *st = ps2pad_state[n], half[12];
    int port, slot, gs, id, ext, r, i;
    unsigned sw, hard;

    if (s->state == 0) return 0;
    port = s->port; slot = s->slot;
    memcpy(st, ps2pad_backup[n], 32);
    gs = scePadGetState(port, slot);
    if (gs == 7) { s->state = 2; s->phase = 0xA; }
    else if (gs == 0) {
        s->state = 1; s->phase = 0xA; s->id = 0; s->ext = 0;
        memcpy(st, ps2pad_clear, 32);
    } else {
        s->state = 2;
        if (flPadFixedAnalogSelectSwitch[n] != flPadFASS[n]) s->phase = 0xA;
        switch (s->phase) {
        case 0xA:
            id = scePadInfoMode(port, slot, 1, 0);
            ext = scePadInfoMode(port, slot, 2, 0);
            if (id == 0) break;
            if (ext > 0) id = ext;
            s->ext = ext != 0;
            s->phase = id == 4 ? 0x28 : id == 7 ? 0x46 : 0x5A;
            break;
        case 0x28:
            if (flPadFixedAnalogSelectSwitch[n] && scePadInfoMode(port, slot, 4, -1)) {
                s->phase = 0x29; flPadFixedAnalogSelectSwitch[n] = 0;
            } else {
                scePadSetActAlign(n, 0, anon_184);
                s->phase = 0x5A;
            }
            break;
        case 0x29: if (scePadSetMainMode(port, slot, 1, 0) == 1) s->phase = 0x2A; break;
        case 0x2A:
            r = scePadGetReqState(port, slot);
            if (r == 1) s->phase = 0x29;
            if (r == 0) s->phase = 0xA;
            break;
        case 0x46: s->phase = scePadInfoPressMode(port, slot) == 1 ? 0x4C : 0x5A; break;
        case 0x4C: if (scePadEnterPressMode(port, slot) == 1) s->phase = 0x4D; break;
        case 0x4D:
            r = scePadGetReqState(port, slot);
            if (r == 1) s->phase = 0x4C;
            if (r == 0) s->phase = 0x5A;
            break;
        default:
            if (gs == 2 || gs == 6) {
                r = scePadRead(port, slot, st);
                if (s->id != st[1]) { s->phase = 0xA; s->id = st[1]; }
                else if (r == 0 || st[0] == 0xFF) memcpy(st, ps2pad_backup[n], 32);
                else s->state = 1; /* a good read: the only state CS_IORead (0x13BCD0) accepts */
            } else memcpy(st, ps2pad_backup[n], 32);
            break;
        }
    }

    p->state = s->state;
    Set_Interface_Type(p, st[1]);
    if (p->type && !(p->type & 3)) p->type = 0x8000;
    memset(p->depth, 0, 16);
    for (i = 0; i < 12; i++) half[i] = st[8 + i] / 2;
    hard = (unsigned short)~(st[2] | st[3] << 8);
    st[2] = (unsigned char)hard; st[3] = (unsigned char)(hard >> 8);
    switch (p->type) {
    case 0x20: case 0x10: case 8: case 4: case 2: case 1:
        sw = 0;
        for (i = 0; i < 16; i++) {
            static const unsigned char kindbit[4] = { 0, 0x10, 0x01, 0x02 };
            unsigned k = ps2pad_hard_to_soft[i][1];
            if (hard & ps2pad_hard_to_soft[i][0]) { sw |= flpad_io_map[i]; p->depth[i] = 0x7F; }
            if (k && (p->kind & kindbit[k])) {
                unsigned char v = half[ps2pad_an_rm_map[i]];
                p->depth[i] = v < ps2pad_config[n][0] ? 0 : v;
            }
        }
        p->sw = sw;
        if (p->kind & 0x20) axis(&p->stick[0], st + 6);
        if (p->kind & 0x40) axis(&p->stick[1], st + 4);
        memcpy(ps2pad_backup[n], st, 32);
        ps2pad_backup[n][2] = (unsigned char)~st[2]; ps2pad_backup[n][3] = (unsigned char)~st[3];
        break;
    default:
        p->sw = 0;
        p->stick[0].x = p->stick[0].y = p->stick[1].x = p->stick[1].y = 0;
        break;
    }
    return 1;
}

int tarPADRead(void) {
    int n;
    port_pad_poll(); /* host: refresh SDL/keyboard state (the IOP does this on the PS2) */
    for (n = 0; n < 4; n++) {
        TARPAD *p = &tarpad_root[n];
        if (PADRead_for_PS2(n)) {
            int l, r;
            p->ext = ps2slot[n].ext;
            p->sw = (p->sw & 0xFFF0) | etclever_wrong_data[p->sw & 0xF];
            l = lever_analog_to_digital(p->stick[0].x, p->stick[0].y);
            r = lever_analog_to_digital(p->stick[1].x, p->stick[1].y);
            p->sw |= (unsigned)(l & 0xFF) << 16;
            p->sw |= (unsigned)(r & 0xFF) << 20;
            update_pad_stick_dir(&p->stick[0], ps2pad_config[n][1]);
            update_pad_stick_dir(&p->stick[1], ps2pad_config[n][2]);
        }
        flPadFASS[n] = flPadFixedAnalogSelectSwitch[n];
    }
    return 1;
}

/* flpad_root entries (0x88 each, filled by mlPADGetALL/flPADACRConf, still asm): sw at +0x08, old +0x0C,
   trigger (press) +0x10, release +0x14, change +0x18, on-counters u8 at +0x48 + 2*i (24 bits). */
void flupdate_pad_button_data(void *flpad, unsigned sw) {
    unsigned *w = (unsigned *)((unsigned char *)flpad + 8);
    w[1] = w[0]; w[0] = sw;
    w[2] = w[0] & (w[1] ^ w[0]);
    w[3] = w[1] & (w[1] ^ w[0]);
    w[4] = w[2] | w[3];
}

void flupdate_pad_on_cnt(void *flpad) {
    unsigned char *b = flpad;
    unsigned sw;
    int i;
    memcpy(&sw, b + 8, 4);
    for (i = 0; i < 24; i++) {
        if (sw & flpad_io_map[i]) { if (b[0x48 + 2 * i] != 0xFF) b[0x48 + 2 * i]++; }
        else b[0x48 + 2 * i] = b[0x49 + 2 * i] = 0; /* sh $zero */
    }
}

/* Unlike update_pad_stick_dir: atan2(y, x) (no negate), and the zero test is x + y == 0 (as in the asm). */
void flupdate_pad_stick_dir(void *stick) {
    TARSTICK *s = stick;
    float r;
    if (s->x + s->y == 0) { s->rad = 0; return; }
    r = (float)atan2((double)s->y, (double)s->x);
    s->rad = r < 0 ? r + TWO_PI : r;
}

void padconf_setup_depth(unsigned char *depth, unsigned char v, unsigned mask) {
    int i;
    for (i = 0; i < 16; i++) {
        if (!(mask & flpad_io_map[i])) continue;
        if (depth[i] < v) depth[i] = v;
        mask ^= flpad_io_map[i];
        if (!mask) break;
    }
}
