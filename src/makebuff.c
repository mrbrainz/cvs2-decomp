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

typedef struct {
    u8 pad[0x24];
    void *serve;
} SdrClientData;
s32 sceSifBindRpc(SdrClientData *, s32, s32);
s32 sdr_initDev(SdrClientData *cd, s32 id);
s32 sdr_initDev(SdrClientData *cd, s32 id) {
    s32 i;

    for (i = 0x400; i > 0; i--) {
        if (sceSifBindRpc(cd, id, 0) < 0) {
            return -1;
        }
        if (cd->serve != 0) {
            break;
        }
        if (SdrDelayThread(1) < 0) {
            return -1;
        }
    }
    return 0;
}

typedef struct {
    s32 count;
    s32 maxCount;
    s32 initCount;
    s32 waitThreads;
    u32 attr;
    u32 option;
} SdrSemaParam;
s32 CreateSema(SdrSemaParam *);
extern SdrClientData ClientData;
extern SdrClientData GetStClientData;
extern s32 SmId_get;
extern s32 SmId_send;
extern s32 flag_1st__57;
extern char anon_74_003E0690[];
s32 SdrInit(void);
s32 SdrInit(void) {
    SdrSemaParam sp;
    s32 id;

    if (flag_1st__57 != 0) {
        return 0;
    }
    sdr_initQue();
    if (sdr_initDev(&ClientData, 0) < 0) {
        return -1;
    }
    if (sdr_initDev(&GetStClientData, 1) < 0) {
        return -1;
    }
    sp.initCount = 1;
    sp.maxCount = 1;
    sp.option = 0;
    if (SmId_send < 0) {
        id = CreateSema(&sp);
        if (id <= 0) {
            return -1;
        }
        SmId_send = id;
    }
    if (SmId_get < 0) {
        id = CreateSema(&sp);
        if (id <= 0) {
            return -1;
        }
        SmId_get = id;
    }
    flag_1st__57 = 1;
    printf(anon_74_003E0690, 1, 7);
    return 0;
}

s32 SdrSeReq(u32 arg0, s8 arg1, s8 arg2, s16 arg3);
s32 SdrSeReq(u32 arg0, s8 arg1, s8 arg2, s16 arg3) {
    s32 off;
    s32 idx;
    s8 flags;

    off = sque_w_idx[0] * 8;
    if (*(s32 *)&sndque_tbl[off] >= 0) {
        return -1;
    }
    flags = (((arg1 >= 0) ? 1 : 0) & 1) | ((((arg2 >= 0) ? 1 : 0) & 1) << 1) | ((((arg3 >= 0) ? 1 : 0) & 1) << 2);
    *(s32 *)&sndque_tbl[off] = (flags << 24) | (arg0 & 0xFFFFFF);
    sndque_tbl[off + 4] = arg1;
    sndque_tbl[off + 5] = arg2;
    *(s16 *)((u8 *)(sndque_tbl + 6) + off) = arg3;
    idx = sque_w_idx[0] + 1;
    sque_w_idx[0] = idx;
    sque_w_idx[0] = idx % 32;
    return 0;
}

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

void cb_sifRpc(void);
M2C_UNK SignalSema(s32);
M2C_UNK WaitSema(s32);
s32 sceSifCallRpc(SdrClientData *, s32, s32, void *, s32, void *, s32, void *, void *);
s32 PollSema(s32);
extern SdrClientData ClientData;
extern s32 SmId_send;
extern u8 sbuff[];
s32 sending_req(s32 *);
s32 SdrSendReq(s32 arg0);
s32 SdrSendReq(s32 arg0) {
    s32 idx;
    s32 *p;
    s32 len;

    if (arg0 != 0) {
        if (PollSema(SmId_send) < 0) {
            return -1;
        }
    } else {
        WaitSema(SmId_send);
    }
    idx = sque_r_idx[0];
    while (*(p = (void *)(sndque_tbl + idx * 8)) >= 0) {
        if (sending_req(p) < 0) {
            break;
        }
        *p = -1;
        idx++;
        idx %= 32;
    }
    sque_r_idx[0] = idx;
    if (sbuff_idx[0] != 0) {
        len = (sbuff_idx[0] + 0x10) & ~0xF;
        if (arg0 != 0) {
            arg0 = 1;
        }
        if (sceSifCallRpc(&ClientData, 0, arg0, sbuff, len, sbuff, 0, cb_sifRpc, (void *)SmId_send) < 0) {
            SignalSema(SmId_send);
            return -1;
        }
        sbuff_idx[0] = 0;
    } else {
        SignalSema(SmId_send);
    }
    return 0;
}

M2C_UNK iSignalSema();
void cb_sifRpc(void) {
    iSignalSema();
}

extern SdrClientData GetStClientData;
extern s32 SmId_get;
extern s32 getbuff[];
s32 SdrGetStateSend(s32 arg0, s32 arg1);
s32 SdrGetStateSend(s32 arg0, s32 arg1) {
    WaitSema(SmId_get);
    getbuff[0] = arg1;
    if (sceSifCallRpc(&GetStClientData, arg0, 1, getbuff, 0x10, getbuff, 0x10, cb_sifRpc, (void *)SmId_get) < 0) {
        SignalSema(SmId_get);
        return -9;
    }
    return 0;
}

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

s32 SdrGetStateSend(s32 arg0, s32 arg1);
s32 SdrGetState(s32 arg0, s32 arg1);
s32 SdrGetState(s32 arg0, s32 arg1) {
    s32 ret;

    ret = SdrGetStateSend(arg0, arg1);
    if (ret < 0) {
        return ret;
    }
    return SdrGetStateReceive(0);
}

s32 makebuff_tq(u32 arg0, u8 arg1, u8 arg2, u16 arg3);
s32 makebuff_tq(u32 arg0, u8 arg1, u8 arg2, u16 arg3);
s32 makebuff_tq(u32 arg0, u8 arg1, u8 arg2, u16 arg3) {
    u32 idx;
    s32 len;
    u8 *p;
    u32 flags;

    flags = arg0 >> 24;
    len = 4;
    if (flags & 1) {
        len++;
    }
    if (flags & 2) {
        len++;
    }
    if (flags & 4) {
        len += 2;
    }
    idx = sbuff_idx[0];
    if ((s32)(idx + len) >= 0x200) {
        return -1;
    }
    p = &sbuff[idx];
    p[0] = flags;
    p[1] = arg0 >> 16;
    p[2] = arg0 >> 8;
    p[3] = arg0;
    p += 4;
    if (flags & 1) {
        *p++ = arg1;
    }
    if (flags & 2) {
        *p++ = arg2;
    }
    if (flags & 4) {
        p[0] = (u16)arg3 >> 8;
        p[1] = (u16)arg3;
        p += 2;
    }
    sbuff_idx[0] += len;
    *p = 0xFF;
    return 0;
}

extern u8 sbuff[];
s32 makebuff_vmix(u32 *arg0);
s32 makebuff_vmix(u32 *arg0) {
    s32 idx;
    s32 shift;
    s32 i;
    u32 val;

    idx = sbuff_idx[0];
    if (idx + 8 >= 0x200) {
        return -1;
    }
    val = arg0[0];
    shift = 0x18;
    for (i = 4; i > 0; i--) {
        sbuff[idx++] = val >> shift;
        shift -= 8;
    }
    sbuff_idx[0] = idx;
    val = arg0[1];
    shift = 0x10;
    for (i = 3; i > 0; i--) {
        sbuff[idx++] = val >> shift;
        shift -= 8;
    }
    sbuff_idx[0] = idx;
    sbuff[idx] = 0xFF;
    return 0;
}

s32 makebuff8(u32 arg0, s32 arg1, u8 arg2, u8 arg3, u8 arg4, u8 arg5);
s32 makebuff8(u32 arg0, s32 arg1, u8 arg2, u8 arg3, u8 arg4, u8 arg5) {
    s32 shift;
    s32 i;
    s32 idx;

    if (arg1 > 8) {
        return -1;
    }
    idx = sbuff_idx[0];
    if (idx + arg1 >= 0x200) {
        return -1;
    }
    shift = 0x18;
    for (i = 4; i > 0 && arg1 > 0; i--, arg1--) {
        sbuff[idx++] = arg0 >> shift;
        sbuff_idx[0]++;
        shift -= 8;
    }
    if (arg1-- > 0) {
        sbuff[sbuff_idx[0]] = arg2;
        sbuff_idx[0]++;
    }
    if (arg1-- > 0) {
        sbuff[sbuff_idx[0]] = arg3;
        sbuff_idx[0]++;
    }
    if (arg1-- > 0) {
        sbuff[sbuff_idx[0]] = arg4;
        sbuff_idx[0]++;
    }
    if (arg1 > 0) {
        sbuff[sbuff_idx[0]] = arg5;
        sbuff_idx[0]++;
    }
    sbuff[sbuff_idx[0]] = 0xFF;
    return 0;
}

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
