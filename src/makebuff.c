#include "common.h"
#include "plw.h"
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/makebuff", wait_alarm);

s32 GetThreadId();
s32 SetAlarm(s32, M2C_UNK *, s32);
s32 SleepThread();
extern u8 wait_alarm[];
s32 SdrDelayThread(s32 arg0);
s32 SdrDelayThread(s32 arg0) {
    if (SetAlarm(arg0 & 0xFFFF, (void *)wait_alarm, GetThreadId()) < 0) {
        return -2;
    }
    return SleepThread();
}

extern s32 sbuff_idx[];
extern u8 sndque_tbl[];
extern s32 sque_r_idx[];
extern s32 sque_w_idx[];
void sdr_initQue(void);
void sdr_initQue(void) {
    s32 i;

    sbuff_idx[0] = 0;
    sque_r_idx[0] = 0;
    sque_w_idx[0] = 0;
    for (i = 0x1F; i >= 0; i--) {
        *(s32 *)&sndque_tbl[i * 8] = -1;
    }
}

INCLUDE_ASM("asm/nonmatchings/makebuff", sdr_initDev);

INCLUDE_ASM("asm/nonmatchings/makebuff", SdrInit);

INCLUDE_ASM("asm/nonmatchings/makebuff", SdrSeReq);

INCLUDE_ASM("asm/nonmatchings/makebuff", SdrSeChg);

s32 SdrPortMasterVol(s32 arg0, s32 arg1);
s32 SdrPortMasterVol(s32 arg0, s32 arg1) {
    s32 *p;
    s32 idx;

    p = (void *)(sndque_tbl + sque_w_idx[0] * 8);
    if (*p >= 0) {
        return -1;
    }
    *p = ((((arg0 & 0xFF) << 16) | (arg1 & 0xFFFF)) & 0xFFFFFF) | 0x4C000000;
    idx = sque_w_idx[0] + 1;
    sque_w_idx[0] = idx;
    sque_w_idx[0] = idx % 32;
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/makebuff", sdr_dmaadr_set);

INCLUDE_ASM("asm/nonmatchings/makebuff", SdrDmaLoadReq);

s32 SdrPortClr(s32 arg0);
s32 SdrPortClr(s32 arg0) {
    s32 *p;
    s32 idx;

    p = (void *)(sndque_tbl + sque_w_idx[0] * 8);
    if (*p >= 0) {
        return -1;
    }
    *p = ((u32)((arg0 & 0xFF) << 16) & 0xFFFFFF) | 0x48000000;
    idx = sque_w_idx[0] + 1;
    sque_w_idx[0] = idx;
    sque_w_idx[0] = idx % 32;
    return 0;
}

extern u8 sndque_tbl[];
extern s32 sque_w_idx[];
s32 SdrAllStop(void);
s32 SdrAllStop(void) {
    s32 *temp_v1;
    s32 temp_v1_2;

    temp_v1 = (void *) (sndque_tbl + (sque_w_idx[0] * 8));
    if (*temp_v1 >= 0) {
        return -1;
    }
    *temp_v1 = 0x40000000;
    temp_v1_2 = sque_w_idx[0] + 1;
    sque_w_idx[0] = temp_v1_2;
    sque_w_idx[0] = temp_v1_2 % 32;
    return 0;
}

s32 SdrPortStop(s32 arg0);
s32 SdrPortStop(s32 arg0) {
    s32 *p;
    s32 idx;

    p = (void *)(sndque_tbl + sque_w_idx[0] * 8);
    if (*p >= 0) {
        return -1;
    }
    *p = ((u32)((arg0 & 0xFF) << 16) & 0xFFFFFF) | 0x4A000000;
    idx = sque_w_idx[0] + 1;
    sque_w_idx[0] = idx;
    sque_w_idx[0] = idx % 32;
    return 0;
}

s32 SdrSetOutputMode(s32 arg0);
s32 SdrSetOutputMode(s32 arg0) {
    s32 *p;
    s32 idx;

    p = (void *)(sndque_tbl + sque_w_idx[0] * 8);
    if (*p >= 0) {
        return -1;
    }
    *p = ((((arg0 != 0) ? 1 : 0) << 16) & 0xFFFFFF) | 0x42000000;
    idx = sque_w_idx[0] + 1;
    sque_w_idx[0] = idx;
    sque_w_idx[0] = idx % 32;
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/makebuff", SdrSendReq);

M2C_UNK iSignalSema();
void cb_sifRpc(void);
void cb_sifRpc(void) {
    iSignalSema();
}

INCLUDE_ASM("asm/nonmatchings/makebuff", SdrGetStateSend);

s32 PollSema(s32);
M2C_UNK SignalSema(s32);
M2C_UNK WaitSema(s32);
extern s32 SmId_get;
extern s32 getbuff[];
s32 SdrGetStateReceive(s32 arg0);
s32 SdrGetStateReceive(s32 arg0) {
    s32 temp_s0;

    if (arg0 != 0) {
        if (PollSema(SmId_get) < 0) {
            return -1;
        }
        goto block_4;
    }
    WaitSema(SmId_get);
block_4:
    temp_s0 = getbuff[0];
    SignalSema(SmId_get);
    return temp_s0;
}

s32 SdrGetStateSend(s32, s32);
s32 SdrGetState(s32 arg0, s32 arg1);
s32 SdrGetState(s32 arg0, s32 arg1) {
    s32 ret;

    ret = SdrGetStateSend(arg0, arg1);
    if (ret < 0) {
        return ret;
    }
    return SdrGetStateReceive(0);
}

INCLUDE_ASM("asm/nonmatchings/makebuff", makebuff_tq);

INCLUDE_ASM("asm/nonmatchings/makebuff", makebuff_vmix);

INCLUDE_ASM("asm/nonmatchings/makebuff", makebuff8);

extern u8 sbuff[];
extern s32 sbuff_idx[];
s32 makebuff(u32 arg0, s32 arg1);
s32 makebuff(u32 arg0, s32 arg1);
s32 makebuff(u32 arg0, s32 arg1) {
    s32 idx;
    s32 shift;

    if (arg1 > 4) {
        return -1;
    }
    idx = sbuff_idx[0];
    if (idx + arg1 >= 0x200) {
        return -1;
    }
    shift = 0x18;
    for (; arg1 > 0; arg1--) {
        sbuff[idx++] = arg0 >> shift;
        shift -= 8;
    }
    sbuff_idx[0] = idx;
    sbuff[idx] = 0xFF;
    return 0;
}

s32 makebuff_ext(u32 arg0, s32 arg1, s32 arg2);
s32 makebuff_ext(u32 arg0, s32 arg1, s32 arg2) {
    s32 idx;
    s32 shift;

    if (arg1 >= arg2 || arg1 > 4) {
        return -1;
    }
    idx = sbuff_idx[0];
    if (idx + arg2 >= 0x200) {
        return -1;
    }
    shift = 0x18;
    for (; arg1 > 0; arg1--) {
        sbuff[idx++] = arg0 >> shift;
        shift -= 8;
    }
    sbuff_idx[0] = idx;
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/makebuff", sending_req);
