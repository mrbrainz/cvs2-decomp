#include "common.h"
#include "plw.h"
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/usbkbdm", usbkbdm_init_0036ABF0);

s32 usbkbdm_irxLoad(s8 *arg0);
s32 usbkbdm_irxLoad(s8 *arg0) {
    *arg0 += 1;
    return 1;
}

s32 sceUsbKbInit(s32 *);
extern s8 init_flg;
extern s32 sync_done_or_exec;
s32 usbkbdm_Init(s8 *arg0);
s32 usbkbdm_Init(s8 *arg0) {
    s32 sp2C;

    if (init_flg == 0) {
        if (sceUsbKbInit(&sp2C) != 0) {
            *arg0 = 0;
            return 0;
        }
        if (sp2C == 0) {
            *arg0 = 0;
            return 0;
        }
        sync_done_or_exec = 0;
        init_flg = 1;
        *arg0 += 1;
        return 1;
    }
    *arg0 = 0;
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/usbkbdm", usbkbdm_getInfo);

s32 sceUsbKbSetArrangement(M2C_UNK, M2C_UNK);
s32 sceUsbKbSetCodeType(M2C_UNK, M2C_UNK);
s32 sceUsbKbSetReadMode(M2C_UNK, M2C_UNK);
s32 sceUsbKbSetRepeat(M2C_UNK, M2C_UNK, M2C_UNK);
extern s32 Arrangement;
extern s32 ReadMode;
extern u8 info[];
s32 usbkbdm_setting(s8 *arg0);
s32 usbkbdm_setting(s8 *arg0) {
    s32 temp_s0;
    s32 temp_s1;
    s32 temp_s2;
    s32 temp_v0;

    if (info[8] == 0) {
        *arg0 = 0;
        return 0;
    }
    temp_s0 = sceUsbKbSetRepeat(0, 0, 0);
    temp_s1 = sceUsbKbSetCodeType(0, 0);
    Arrangement = 1;
    temp_s2 = sceUsbKbSetArrangement(0, 1);
    ReadMode = 0;
    temp_v0 = sceUsbKbSetReadMode(0, 0);
    if ((temp_s0 == 0) && (temp_s1 == 0) && (temp_s2 == 0) && (temp_v0 == 0)) {
        *arg0 += 1;
    }
    return 1;
}

s32 sceUsbKbSetLEDMode(M2C_UNK, M2C_UNK);
s32 sceUsbKbSync(M2C_UNK, s32 *);
s32 usbkbdm_setLEDMD(s8 *arg0);
s32 usbkbdm_setLEDMD(s8 *arg0) {
    s32 sp2C;

    sp2C = sceUsbKbSetLEDMode(0, 2);
    if (sp2C == 0) {
        sync_done_or_exec = sceUsbKbSync(0, &sp2C);
        if ((sync_done_or_exec == 0) && (sp2C == 0)) {
            *arg0 += 1;
        }
    }
    return 1;
}

extern s16 is_usbkb;
s32 usbkbdm_end(s8 *arg0);
s32 usbkbdm_end(s8 *arg0) {
    *arg0 = 0;
    is_usbkb = 1;
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/usbkbdm", getPS2KbData);

INCLUDE_ASM("asm/nonmatchings/usbkbdm", usbKbConnectChk);
