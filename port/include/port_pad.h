/* flib pad decode layer (shims/host_paddec.c): PS2 layouts, read from asm/nonmatchings/flinitphasestarted
   and set_136DB0. See FLIB.md "Pad decode". */
#ifndef PORT_PAD_H
#define PORT_PAD_H

/* Soft (fl) button bits in TARPAD.sw / flpad sw (flpad_io_map[i] = 1 << i). */
enum { FLPAD_UP = 0x1, FLPAD_DOWN = 0x2, FLPAD_LEFT = 0x4, FLPAD_RIGHT = 0x8, FLPAD_CROSS = 0x10,
       FLPAD_CIRCLE = 0x20, FLPAD_R2 = 0x40, FLPAD_L2 = 0x80, FLPAD_SQUARE = 0x100, FLPAD_TRI = 0x200,
       FLPAD_R1 = 0x400, FLPAD_L1 = 0x800, FLPAD_L3 = 0x1000, FLPAD_R3 = 0x2000, FLPAD_SELECT = 0x4000,
       FLPAD_START = 0x8000 };
/* sw bits 16..19: left stick as digital (UP/DOWN/LEFT/RIGHT << 16), bits 20..23: right stick. */

typedef struct {        /* 0x0C */
    short x, y;         /* 0x00: -127..127 (raw byte - 0x80, clamped) */
    short pow;          /* 0x04: min(127, |v|); below the dead zone the whole stick is zeroed */
    short ang;          /* 0x06: degrees 0..359, atan2(-y, x) */
    float rad;          /* 0x08: radians 0..2pi */
} TARSTICK;

typedef struct {        /* 0x34, tarpad_root[4] (0xD0) */
    unsigned char state;    /* 0x00: ps2slot.state: 0 not opened, 1 good data, 2 not read / read failed */
    unsigned char kind;     /* 0x01: 0x01 btn pressure, 0x02 L/R pressure, 0x10 dpad pressure, 0x20 L stick, 0x40 R stick */
    unsigned short type;    /* 0x02: 0 none, 1 DualShock/digital, 0x8000 unknown */
    unsigned char port, slot; /* 0x04 */
    unsigned char ext;      /* 0x06: ps2slot.ext (CurExID != 0) */
    unsigned char pad7;
    unsigned int sw;        /* 0x08 */
    unsigned char depth[16];/* 0x0C: per soft bit 0..15: 0x7F pressed, pressure/2 for pressure buttons */
    TARSTICK stick[2];      /* 0x1C: left, 0x28: right */
} TARPAD;

typedef struct {        /* 0x0C, ps2slot[4] */
    unsigned char state, phase, port, slot, id, ext, pad6, pad7;
    void *dma;          /* 0x08 (4 bytes on the PS2) */
} PS2SLOT;

typedef struct {        /* 0x88, flpad_root[4] / flpad_conf[4] (game side, mflinit) */
    unsigned char state, kind; unsigned short type; /* 0x00: copied from TARPAD */
    unsigned char port, slot, ext, pad7;            /* 0x04: copied as one word */
    unsigned int sw, old, trg, rel, chg;            /* 0x08: flupdate_pad_button_data: trg = new&~old, rel, trg|rel */
    unsigned char depth[16];                        /* 0x1C */
    TARSTICK stick[2];                              /* 0x2C, 0x38 */
    unsigned int trg2;                              /* 0x44: copy of trg */
    unsigned short on_cnt[24];                      /* 0x48: u8 held counter (saturates 0xFF), cleared as u16 */
    unsigned char pad78[0x10];
} FLPAD;

typedef struct {        /* 0x2C, flpad_config[4] (mlPADConfigSet copies fltpad_config_basic) */
    unsigned char map[24];  /* 0x00: soft bit i -> output bit map[i] (0x18 = none); < 16 also routes depth */
    unsigned char map_x[8]; /* 0x18: unused by flPADACRConf (0x18 in the default) */
    unsigned char flip[3];  /* 0x20: d-pad, left stick, right stick: 1 swap L/R (stick x = -x), 2 swap U/D (y = -y), 3 both */
    unsigned char pad23;
    short thr, dz_l, dz_r;  /* 0x24: -> mlPADConfigSetACRtoXX */
    short pad2a;
} FLPAD_CONFIG;

extern FLPAD flpad_root[4], flpad_conf[4], *flpad_adr[2];
extern FLPAD_CONFIG flpad_config[4];
extern const FLPAD_CONFIG fltpad_config_basic;
extern unsigned char NumOfValidPads;
int mlPADInitialize(void);
void mlPADConfigSet(const FLPAD_CONFIG *c, int pad);
void mlPADGetALL(void);
void flPADACRConf(void);
void flPADWorkClear(void);
void flpad_ram_clear(void *p, int n);

extern TARPAD tarpad_root[4];
extern short ps2pad_config[4][4];  /* [0] pressure threshold, [1] L stick dead zone, [2] R stick dead zone */
extern unsigned char flPadFASS[4], flPadFixedAnalogSelectSwitch[4];

int tarPADInit(void);
int tarPADRead(void);
void flupdate_pad_button_data(void *flpad, unsigned sw);
void flupdate_pad_on_cnt(void *flpad);
void flupdate_pad_stick_dir(void *stick);
void padconf_setup_depth(unsigned char *depth, unsigned char v, unsigned mask);
void mlPADConfigSetACRtoXX(int pad, short thr, short dzl, short dzr);
void tarPADFixedAnalogSelectSwitch(unsigned char v);

/* Test hooks (host_pad.c): force scePadGetState / replace the scePadRead buffer for a port; NULL restores. */
void port_pad_test_state(int port, int state);
void port_pad_test_raw(int port, const unsigned char *buf32);
#endif
