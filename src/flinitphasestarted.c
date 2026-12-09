#include "common.h"
#include "plw.h"

extern s32 flPs2State[];
void flInitPhaseStarted(void);
void flInitPhaseStarted(void) {
    flPs2State[245] = 0;
}

extern s32 flPs2State[];
void flInitPhaseFinished(void);
void flInitPhaseFinished(void) {
    flPs2State[245] = 2;
}

typedef struct {
    u8 unk_00;
    u8 unk_01;
    u8 unk_02;
    u8 unk_03;
    u8 unk_04;
    u8 unk_05;
    s32 unk_08;
} PadSlot;
typedef struct {
    s16 a;
    s16 b;
    s16 c;
    s16 d;
} PadCfg;
typedef struct {
    s16 x;
    s16 y;
    s16 mag;
    s16 ang;
    f32 rad;
} PadStick;
typedef struct {
    u8 state;
    u8 kind;
    u16 type;
    u8 port;
    u8 slot;
    u8 unk_06;
    u32 sw;
    u8 depth[16];
    PadStick stick[2];
} TarPad;
typedef struct {
    u8 ok;
    u8 id;
    u16 sw;
    u8 lever[4];
    u8 press[12];
    u8 unk_14[12];
} Ps2Pad;
extern u8 flPadFixedAnalogSelectSwitch[4];
extern u8 flPadFASS[4];
extern s32 MtapPort;
extern PadSlot ps2slot[4];
extern PadCfg ps2pad_config[4];
extern TarPad tarpad_root[4];
extern Ps2Pad ps2pad_backup[4];
extern Ps2Pad ps2pad_clear;
extern Ps2Pad ps2pad_state[4];
void tarPADFixedAnalogSelectSwitch(s32 arg0);
void tarPADFixedAnalogSelectSwitch(s32 arg0) {
    s32 i;

    for (i = 0; i < 4; i++) {
        flPadFixedAnalogSelectSwitch[i] = arg0;
    }
}

void pad_port_open(s32 arg0, s32 arg1, PadSlot *arg2);
void ps2PADWorkClear(void);
extern u8 pad_dma_buf_00[0x100];
extern u8 pad_dma_buf_01[0x100];
extern u8 pad_dma_buf_02[0x100];
extern u8 pad_dma_buf_03[0x100];
extern const PadCfg ps2PadShotConf_Basic;
s32 scePadInit(s32);
s32 scePadGetSlotMax(s32);
s32 tarPADInit(void);
s32 tarPADInit(void);
s32 tarPADInit(void) {
    s32 i;
    s32 max;

    MtapPort = -1;
    if (scePadInit(0) != 1) {
        return 0;
    }
    ps2PADWorkClear();
    ps2pad_clear.ok = 0xFF;
    ps2pad_clear.sw = 0xFFFF;
    for (i = 0; i < 4; i++) {
        ps2pad_backup[i] = ps2pad_clear;
    }
    for (i = 0; i < 4; i++) {
        ps2slot[i].unk_00 = 0;
        ps2slot[i].unk_01 = 0;
        ps2slot[i].unk_02 = 0;
        ps2slot[i].unk_03 = 0;
        ps2slot[i].unk_05 = 0;
    }
    ps2slot[0].unk_08 = (s32)pad_dma_buf_00;
    ps2slot[1].unk_08 = (s32)pad_dma_buf_01;
    ps2slot[2].unk_08 = (s32)pad_dma_buf_02;
    ps2slot[3].unk_08 = (s32)pad_dma_buf_03;
    if (MtapPort == -1) {
        pad_port_open(0, 0, &ps2slot[0]);
        pad_port_open(1, 0, &ps2slot[1]);
    } else {
        max = scePadGetSlotMax(MtapPort);
        for (i = 0; i < max; i++) {
            pad_port_open(MtapPort, i, &ps2slot[i]);
        }
        if (max < 4) {
            pad_port_open((MtapPort + 1) & 1, 0, &ps2slot[i]);
        }
    }
    for (i = 0; i < 4; i++) {
        ps2pad_config[i] = ps2PadShotConf_Basic;
        tarpad_root[i].port = ps2slot[i].unk_02;
        tarpad_root[i].slot = ps2slot[i].unk_03;
        flPadFASS[i] = 0;
        flPadFixedAnalogSelectSwitch[i] = 0;
    }
    return 1;
}

s32 scePadPortOpen(s32, s32, s32);
void pad_port_open(s32 arg0, s32 arg1, PadSlot *arg2) {
    if (scePadPortOpen(arg0, arg1, arg2->unk_08) == 1) {
        arg2->unk_00 = 1;
        arg2->unk_01 = 0xA;
        arg2->unk_02 = arg0;
        arg2->unk_03 = arg1;
    }
}

void ps2PADWorkClear(void) {
    flpad_ram_clear((s32 *) tarpad_root, 0xD0);
    flpad_ram_clear(ps2pad_state, 0x80);
    flpad_ram_clear(ps2pad_backup, 0x80);
    flpad_ram_clear(&ps2pad_clear, 0x20);
}

void mlPADConfigSetACRtoXX(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void mlPADConfigSetACRtoXX(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    ps2pad_config[arg0].a = arg1;
    ps2pad_config[arg0].b = arg2;
    ps2pad_config[arg0].c = arg3;
}

s32 PADRead_for_PS2(s32 no);
s32 PADRead_for_PS2(s32 no);
extern u8 etclever_wrong_data[16];
u8 lever_analog_to_digital(s16 arg0, s16 arg1);
void update_pad_stick_dir(PadStick *p, s16 arg1);
void tarPADRead(void);
void tarPADRead(void);
void tarPADRead(void) {
    s32 i;
    TarPad *root;
    s32 l;
    s32 r;

    for (i = 0; i < 4; i++) {
        root = &tarpad_root[i];
        if (PADRead_for_PS2(i) != 0) {
            root->unk_06 = ps2slot[i].unk_05;
            root->sw = (root->sw & 0xFFF0) | etclever_wrong_data[root->sw & 0xF];
            l = lever_analog_to_digital(root->stick[0].x, root->stick[0].y);
            r = lever_analog_to_digital(root->stick[1].x, root->stick[1].y);
            root->sw |= l << 16;
            root->sw |= r << 20;
            update_pad_stick_dir(&root->stick[0], ps2pad_config[i].b);
            update_pad_stick_dir(&root->stick[1], ps2pad_config[i].c);
        }
        flPadFASS[i] = flPadFixedAnalogSelectSwitch[i];
    }
}

typedef struct {
    s32 mask;
    s32 kind;
} PadHardMap;
typedef struct {
    u8 unk_00[6];
} PadActAlign;
extern PadHardMap ps2pad_hard_to_soft[16];
extern s32 flpad_io_map[];
extern u8 ps2pad_an_rm_map[];
extern PadActAlign anon_184;
s32 scePadGetState(s32, s32);
s32 scePadInfoMode(s32, s32, s32, s32);
s32 scePadSetActAlign(s32, s32, PadActAlign *);
s32 scePadSetMainMode(s32, s32, s32, s32);
s32 scePadGetReqState(s32, s32);
s32 scePadInfoPressMode(s32, s32);
s32 scePadEnterPressMode(s32, s32);
s32 scePadRead(s32, s32, Ps2Pad *);
void Set_Interface_Type(TarPad *, u8);
s32 PADRead_for_PS2(s32 no) {
    u8 press[12];
    PadActAlign act;
    s32 port;
    s32 slot;
    s32 state;
    s32 mode;
    s32 ret;
    s32 i;
    u32 sw;

    if (ps2slot[no].unk_00 == 0) {
        return 0;
    }
    port = ps2slot[no].unk_02;
    slot = ps2slot[no].unk_03;
    ps2pad_state[no] = ps2pad_backup[no];
    state = scePadGetState(port, slot);
    switch (state) {
    case 0:
        ps2slot[no].unk_00 = 1;
        ps2slot[no].unk_01 = 0xA;
        ps2slot[no].unk_04 = 0;
        ps2slot[no].unk_05 = 0;
        ps2pad_state[no] = ps2pad_clear;
        break;
    case 7:
        ps2slot[no].unk_00 = 2;
        ps2slot[no].unk_01 = 0xA;
        break;
    default:
        ps2slot[no].unk_00 = 2;
        if (flPadFixedAnalogSelectSwitch[no] != flPadFASS[no]) {
            ps2slot[no].unk_01 = 0xA;
        }
        switch (ps2slot[no].unk_01) {
        case 0xA:
            mode = scePadInfoMode(port, slot, 1, 0);
            ret = scePadInfoMode(port, slot, 2, 0);
            if (mode == 0) {
                break;
            }
            if (ret > 0) {
                mode = ret;
            }
            if (ret != 0) {
                ps2slot[no].unk_05 = 1;
            } else {
                ps2slot[no].unk_05 = 0;
            }
            switch (mode) {
            case 7:
                ps2slot[no].unk_01 = 0x46;
                break;
            case 4:
                ps2slot[no].unk_01 = 0x28;
                break;
            default:
                ps2slot[no].unk_01 = 0x5A;
                break;
            }
            break;
        case 0x28:
            if (flPadFixedAnalogSelectSwitch[no] != 0 && scePadInfoMode(port, slot, 4, -1) != 0) {
                ps2slot[no].unk_01 = 0x29;
                flPadFixedAnalogSelectSwitch[no] = 0;
            } else {
                act = anon_184;
                scePadSetActAlign(no, 0, &act);
                ps2slot[no].unk_01 = 0x5A;
            }
            break;
        case 0x29:
            if (scePadSetMainMode(port, slot, 1, 0) == 1) {
                ps2slot[no].unk_01 = 0x2A;
            }
            break;
        case 0x2A:
            ret = scePadGetReqState(port, slot);
            if (ret == 1) {
                ps2slot[no].unk_01 = 0x29;
            }
            if (ret == 0) {
                ps2slot[no].unk_01 = 0xA;
            }
            break;
        case 0x46:
            if (scePadInfoPressMode(port, slot) == 1) {
                ps2slot[no].unk_01 = 0x4C;
            } else {
                ps2slot[no].unk_01 = 0x5A;
            }
            break;
        case 0x4C:
            if (scePadEnterPressMode(port, slot) == 1) {
                ps2slot[no].unk_01 = 0x4D;
            }
            break;
        case 0x4D:
            ret = scePadGetReqState(port, slot);
            if (ret == 1) {
                ps2slot[no].unk_01 = 0x4C;
            }
            if (ret == 0) {
                ps2slot[no].unk_01 = 0x5A;
            }
            break;
        default:
            if (state == 2 || state == 6) {
                ret = scePadRead(port, slot, &ps2pad_state[no]);
                if (ps2slot[no].unk_04 != ps2pad_state[no].id) {
                    ps2slot[no].unk_01 = 0xA;
                    ps2slot[no].unk_04 = ps2pad_state[no].id;
                } else if (ret == 0 || ps2pad_state[no].ok == 0xFF) {
                    ps2pad_state[no] = ps2pad_backup[no];
                } else {
                    ps2slot[no].unk_00 = 1;
                }
            } else {
                ps2pad_state[no] = ps2pad_backup[no];
            }
            break;
        }
        break;
    }
    tarpad_root[no].state = ps2slot[no].unk_00;
    Set_Interface_Type(&tarpad_root[no], ps2pad_state[no].id);
    if (tarpad_root[no].type != 0 && (tarpad_root[no].type & 3) == 0) {
        tarpad_root[no].type = 0x8000;
    }
    for (i = 0; i < 16; i += 2) {
        tarpad_root[no].depth[i] = 0;
        tarpad_root[no].depth[i + 1] = 0;
    }
    for (i = 0; i < 12; i++) {
        press[i] = ps2pad_state[no].press[i] / 2;
    }
    ps2pad_state[no].sw = ~ps2pad_state[no].sw;
    switch (tarpad_root[no].type) {
    case 1:
    case 2:
    case 4:
    case 8:
    case 0x10:
    case 0x20:
        sw = 0;
        for (i = 0; i < 16; i++) {
            if (ps2pad_state[no].sw & ps2pad_hard_to_soft[i].mask) {
                sw |= flpad_io_map[i];
                tarpad_root[no].depth[i] = 0x7F;
            }
            switch (ps2pad_hard_to_soft[i].kind) {
            case 1:
                if (tarpad_root[no].kind & 0x10) {
                    if (press[ps2pad_an_rm_map[i]] < ps2pad_config[no].a) {
                        tarpad_root[no].depth[i] = 0;
                    } else {
                        tarpad_root[no].depth[i] = press[ps2pad_an_rm_map[i]];
                    }
                }
                break;
            case 2:
                if (tarpad_root[no].kind & 1) {
                    if (press[ps2pad_an_rm_map[i]] < ps2pad_config[no].a) {
                        tarpad_root[no].depth[i] = 0;
                    } else {
                        tarpad_root[no].depth[i] = press[ps2pad_an_rm_map[i]];
                    }
                }
                break;
            case 3:
                if (tarpad_root[no].kind & 2) {
                    if (press[ps2pad_an_rm_map[i]] < ps2pad_config[no].a) {
                        tarpad_root[no].depth[i] = 0;
                    } else {
                        tarpad_root[no].depth[i] = press[ps2pad_an_rm_map[i]];
                    }
                }
                break;
            }
        }
        tarpad_root[no].sw = sw;
        if (tarpad_root[no].kind & 0x20) {
            tarpad_root[no].stick[0].x = ps2pad_state[no].lever[2] - 0x80;
            tarpad_root[no].stick[0].y = ps2pad_state[no].lever[3] - 0x80;
            if (tarpad_root[no].stick[0].x < -0x7F) {
                tarpad_root[no].stick[0].x = -0x7F;
            }
            if (tarpad_root[no].stick[0].y < -0x7F) {
                tarpad_root[no].stick[0].y = -0x7F;
            }
        }
        if (tarpad_root[no].kind & 0x40) {
            tarpad_root[no].stick[1].x = ps2pad_state[no].lever[0] - 0x80;
            tarpad_root[no].stick[1].y = ps2pad_state[no].lever[1] - 0x80;
            if (tarpad_root[no].stick[1].x < -0x7F) {
                tarpad_root[no].stick[1].x = -0x7F;
            }
            if (tarpad_root[no].stick[1].y < -0x7F) {
                tarpad_root[no].stick[1].y = -0x7F;
            }
        }
        ps2pad_backup[no] = ps2pad_state[no];
        ps2pad_backup[no].sw = ~ps2pad_backup[no].sw;
        break;
    default:
        tarpad_root[no].sw = 0;
        tarpad_root[no].stick[0].x = 0;
        tarpad_root[no].stick[0].y = 0;
        tarpad_root[no].stick[1].x = 0;
        tarpad_root[no].stick[1].y = 0;
        break;
    }
    return 1;
}
