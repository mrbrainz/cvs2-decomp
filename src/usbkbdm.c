#include "common.h"
#include "plw.h"
#include "m2c.h"

extern s8 localTaskNum;
extern s32 (*usbkbdm_init_tbl[])(s8 *);
s32 usbkbdm_init_0036ABF0(void);
s32 usbkbdm_init_0036ABF0(void) {
    return usbkbdm_init_tbl[localTaskNum](&localTaskNum);
}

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

s32 sceUsbKbSync(M2C_UNK, s32 *);
extern s32 (*usbkbdm_pnp_init_tbl[])(s8 *);
typedef struct {
    s32 max_connect;
    s32 now_connect;
    u8 status[8];
} USBKB_INFO;
s32 sceUsbKbGetInfo(void *);
extern USBKB_INFO info;
s32 usbkbdm_getInfo(s8 *arg0);
s32 usbkbdm_getInfo(s8 *arg0) {
    s32 sp2C;

    sp2C = sceUsbKbGetInfo(&info);
    if (sp2C != 0) {
        *arg0 = 0;
        return 0;
    }
    sync_done_or_exec = sceUsbKbSync(0, &sp2C);
    if (sync_done_or_exec == 0) {
        if (sp2C == 0) {
            if (info.now_connect == 0) {
                *arg0 = 0;
                return 0;
            }
            *arg0 += 1;
        }
    }
    return 1;
}

s32 sceUsbKbSetArrangement(M2C_UNK, M2C_UNK);
s32 sceUsbKbSetCodeType(M2C_UNK, M2C_UNK);
s32 sceUsbKbSetReadMode(M2C_UNK, M2C_UNK);
s32 sceUsbKbSetRepeat(M2C_UNK, M2C_UNK, M2C_UNK);
extern s32 Arrangement;
extern s32 ReadMode;
s32 usbkbdm_setting(s8 *arg0);
s32 usbkbdm_setting(s8 *arg0) {
    s32 temp_s0;
    s32 temp_s1;
    s32 temp_s2;
    s32 temp_v0;

    if (info.status[0] == 0) {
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

typedef struct {
    u8 led;
    u8 unk_01[3];
    u8 mkey;
    u8 unk_05[3];
    s32 len;
    u16 keycode[62];
} USBKB_DATA;
typedef struct {
    u8 ctrl;
    u8 led;
    u8 key[6];
    void *info;
} PDS_KBD;
extern s8 localTaskNum;
extern USBKB_DATA kdat;
extern PDS_KBD pds_kdt;
extern s32 pds_kinfo;
s32 sceUsbKbRead(s32, USBKB_DATA *);
s32 usbKbConnectChk(s32 arg0);
PDS_KBD *getPS2KbData(void);
PDS_KBD *getPS2KbData(void) {
    s32 sp1C;
    s32 i;

    if (is_usbkb == 0) {
        usbkbdm_pnp_init_tbl[localTaskNum](&localTaskNum);
        return 0;
    }
    if (usbKbConnectChk(0) == -1) {
        return 0;
    }
    sceUsbKbRead(0, &kdat);
    sceUsbKbSync(0, &sp1C);
    if (kdat.len == 0) {
        return 0;
    }
    pds_kdt.ctrl = kdat.mkey;
    pds_kdt.led = kdat.led;
    pds_kdt.info = &pds_kinfo;
    for (i = 0; i <= 6; i++) {
        pds_kdt.key[i] = kdat.keycode[i];
    }
    return &pds_kdt;
}

s32 usbKbConnectChk(s32 arg0) {
    s32 res;

    if (sceUsbKbGetInfo(&info) != 0) {
        return -1;
    }
    sceUsbKbSync(0, &res);
    if (res != 0) {
        return -1;
    }
    return (info.status[arg0] == 0) ? -1 : 0;
}
