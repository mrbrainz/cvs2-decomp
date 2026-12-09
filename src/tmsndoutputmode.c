#include "common.h"
#include "plw.h"
#include "m2c.h"

M2C_UNK SdrSetOutputMode(M2C_UNK);
void tmsndOutputMode(s32 arg0);
void tmsndOutputMode(s32 arg0) {
    if (arg0 == 1) {
        SdrSetOutputMode(1);
        return;
    }
    SdrSetOutputMode(0);
}

M2C_UNK SdrGetState(M2C_UNK, M2C_UNK);
s32 tmsndPackLoadStatus(void);
s32 tmsndPackLoadStatus(void) {
    return SdrGetState(0x8000000C, 1);
}

typedef struct {
    u8 use;
    u8 pan;
    u8 key;
    u8 link;
} TSB;
typedef struct {
    u8 unk_00[3];
    u8 link;
    u8 pan;
    u8 unk_05[9];
    u8 key;
    u8 unk_0F;
} PACK_SE;
extern u8 tsb2_005528D0[];
s32 SdrDmaLoadReq(s32, u8 *, u32, u8 *, u32, u8 *, u32);
s32 PackLoadSub(s32 pack, s32 bank);
s32 PackLoadSub(s32 pack, s32 bank) {
    u8 *base;
    u32 *head;
    PACK_SE *se;
    TSB *p;
    TSB *tsb;
    s32 i;
    s32 ret;

    if ((u32)bank >= 8) {
        return -1;
    }
    base = (u8 *)pack;
    head = (u32 *)pack;
    se = (PACK_SE *)(base + head[6]);
    tsb = (TSB *)(tsb2_005528D0 + (bank << 9));
    p = tsb;
    memset(tsb, 0, 0x200);
    for (i = 0; i < 0x80 && i < head[7] >> 4; i++) {
        p->use = 1;
        p->pan = se->pan;
        p->key = se->key;
        p->link = se->link;
        se++;
        p++;
    }
    ret = SdrDmaLoadReq(bank, base + head[0], head[1], base + head[2], head[3], base + head[4], head[5]);
    if (ret < 0) {
        memset(tsb, 0, 0x200);
        return ret;
    }
    SdrSendReq(1);
    return 0;
}

M2C_UNK ADXM_WaitVsync(void);
s32 PackLoadSub(s32 pack, s32 bank);
extern u8 tsb2_005528D0[];
s32 tmsndPackLoad(s32 arg0, s32 arg1);
s32 tmsndPackLoad(s32 arg0, s32 arg1);
s32 tmsndPackLoad(s32 arg0, s32 arg1) {
    s32 temp_s0;
    s32 temp_v0;
    s32 var_s1;

    temp_s0 = SdrGetState(0x8000000C, 1);
    temp_v0 = PackLoadSub(arg0, arg1);
    if (temp_v0 < 0) {
        return temp_v0;
    }
    var_s1 = 0xF0;
    while (temp_s0 == SdrGetState(0x8000000C, 1)) {
        ADXM_WaitVsync();
        var_s1 -= 1;
        if (var_s1 < 0) {
            memset((s32)(tsb2_005528D0 + (arg1 << 9)), 0, 0x200);
            return -1;
        }
    }
    if (tmsndPackLoadStatus() > 0) {
        do {
            ADXM_WaitVsync();
        } while (tmsndPackLoadStatus() > 0);
    }
    return 0;
}

s32 SdrPortClr(s32);
extern u8 tsb2_005528D0[];
s32 tmsndPackFree(s32 arg0);
s32 tmsndPackFree(s32 arg0) {
    s32 temp_s0;

    temp_s0 = SdrPortClr(arg0 & 0xFF);
    memset((s32) (tsb2_005528D0 + (arg0 << 9)), 0, 0x200);
    return temp_s0;
}

s32 SdrSeReq(s32, s8, s8, s32);
extern s32 SND_PanTbl[];
s32 tmsndRequest(s32 bank, u32 no, s32 pan, s32 oct);
s32 tmsndRequest(s32 bank, u32 no, s32 pan, s32 oct) {
    TSB *p;
    s32 on;
    s32 key;

    p = (TSB *)(no * 4 + (tsb2_005528D0 + (bank << 9)));
    while (1) {
        if (no >= 0x80) {
            break;
        }
        if (p->use == 1) {
            if (p->key == 0xFF) {
                key = 0;
                on = 0;
            } else {
                key = p->key + oct * 20;
                on = 1;
            }
            if (p->pan & 0x80) {
                pan = p->pan & 0x7F;
            } else {
                pan = SND_PanTbl[pan];
            }
            if (SdrSeReq(((bank & 0x7F) << 16) | ((no & 0x7F) << 8) | (((on & 1) << 7) | (key & 0x7F)), -1, pan, -1) < 0) {
                break;
            }
        }
        if (p->link == 0) {
            break;
        }
        no++;
        p++;
    }
    return 0;
}

s32 SdrSeChg(s32, s8, s8, s32);
extern s32 SND_PanTbl[];
s32 tmsndPanChg(s32 bank, u32 no, s32 pan, s32 oct);
s32 tmsndPanChg(s32 bank, u32 no, s32 pan, s32 oct) {
    TSB *p;
    s32 key;

    p = (TSB *)(no * 4 + (tsb2_005528D0 + (bank << 9)));
    while (1) {
        if (no >= 0x80) {
            break;
        }
        if (p->use == 1) {
            if (p->key == 0xFF) {
                key = 0;
            } else {
                key = p->key + oct * 20;
            }
            if (p->pan & 0x80) {
                pan = p->pan & 0x7F;
            } else {
                pan = SND_PanTbl[pan];
            }
            if (SdrSeChg(((bank & 0x7F) << 16) | ((no & 0x7F) << 8) | (key & 0x7F), -1, pan, -1) < 0) {
                break;
            }
        }
        if (p->link == 0) {
            break;
        }
        no++;
        p++;
    }
    return 0;
}

s32 tmsndVolChg(s32 bank, u32 no, s32 vol, s32 oct);
s32 tmsndVolChg(s32 bank, u32 no, s32 vol, s32 oct) {
    TSB *p;
    s32 key;

    p = (TSB *)(no * 4 + (tsb2_005528D0 + (bank << 9)));
    while (1) {
        if (no >= 0x80) {
            break;
        }
        if (p->use == 1) {
            key = p->key;
            if (key == 0xFF) {
                key = 0;
            } else {
                key += oct * 20;
            }
            if (SdrSeChg(((bank & 0x7F) << 16) | ((no & 0x7F) << 8) | (key & 0x7F), vol, -1, -1) < 0) {
                break;
            }
        }
        if (p->link == 0) {
            break;
        }
        no++;
        p++;
    }
    return 0;
}
