#include "common.h"
#include "plw.h"
#include "m2c.h"

extern s32 AveSifRPCResult;
s64 TcpInitialize(void);
s64 TcpInitialize(void) {
    s64 var_v0;

    var_v0 = (s16) (Ave_TcpInitialize());
    if (AveSifRPCResult == -2) {
        var_v0 = -2;
    }
    return var_v0;
}

s16 Ave_TcpOpen(s32, s32, s32);
s64 TcpOpen(u32 *arg0);
s64 TcpOpen(u32 *arg0) { s64 v = (s16)Ave_TcpOpen(arg0[0], ((u16*)arg0)[2], ((u16*)arg0)[3]); if (AveSifRPCResult == -2) return -2; switch (v) { case -2: case -3: case -6: case -7: v = -1; break; } return v; }

s32 TcpStatus(s16 arg0, u16 *arg1);
s32 TcpStatus(s16 arg0, u16 *arg1) {
    s64 var_v0;

    var_v0 = (s16)Ave_TcpStat(arg0, arg1, arg1 + 1, arg1 + 2);
    if (AveSifRPCResult == -2) {
        return -2;
    }
    switch (var_v0) {
    case -4:
    case -6:
    case -7:
    case -11:
        var_v0 = -1;
        break;
    }
    return (s32)var_v0;
}

s16 Ave_TcpRecv();
s64 TcpRead(s16 arg0, void *arg1, s32 arg2);
s64 TcpRead(s16 arg0, void *arg1, s32 arg2) {
    s64 var_v0;

    var_v0 = Ave_TcpRecv(arg0, arg1, arg2);
    if (AveSifRPCResult == -2) {
        var_v0 = -2;
    }
    return var_v0;
}

s16 Ave_TcpSend(s32, void *, s32);
s64 TcpWrite(s16 arg0, void *arg1, s32 arg2);
s64 TcpWrite(s16 arg0, void *arg1, s32 arg2) {
    s64 var_v0;

    var_v0 = (s16)Ave_TcpSend(arg0, arg1, arg2);
    if (AveSifRPCResult == -2) {
        var_v0 = -2;
    } else if (var_v0 == 0) {
        var_v0 = (s16)arg2;
    }
    return var_v0;
}

s64 TcpClose(s16 arg0);
s64 TcpClose(s16 arg0) {
    s64 var_v0;

    var_v0 = (s16) (Ave_TcpClose((s16) arg0));
    if (AveSifRPCResult == -2) {
        var_v0 = -2;
    }
    return var_v0;
}

s64 TcpTerminate(void);
s64 TcpTerminate(void) {
    s64 var_v0;

    var_v0 = (s16) (Ave_TcpTerminate());
    if (AveSifRPCResult == -2) {
        var_v0 = -2;
    }
    return var_v0;
}

s16 Ave_DnsInit(char *, s32, s32);
s32 DnsInitialize(char *arg0, s32 arg1, s32 arg2);
s32 DnsInitialize(char *arg0, s32 arg1, s32 arg2) {
    s32 var_v0;

    var_v0 = Ave_DnsInit(arg0, arg1, arg2);
    if (AveSifRPCResult == -2) {
        var_v0 = -2;
    }
    return var_v0;
}

extern s32 AveSifRPCResult;
s32 DnsDispose(void);
s32 DnsDispose(void) {
    s64 var_v0;

    var_v0 = (s16) (Ave_DnsDisp());
    if (AveSifRPCResult == -2) {
        var_v0 = -2;
    }
    return (s32) var_v0;
}

s64 DnsGetTicket(s32 arg0);
s64 DnsGetTicket(s32 arg0) {
    s64 temp_v0;

    temp_v0 = (s16)Ave_DnsGetTicket(arg0);
    if (AveSifRPCResult == -2) {
        return -2;
    }
    if (temp_v0 != -1) {
        return temp_v0;
    }
    return 0xFFFC;
}

s32 DnsLookUp(s32 arg0, s32 *arg1);
s32 DnsLookUp(s32 arg0, s32 *arg1) {
    s64 var_v0;
    var_v0 = (s16)Ave_DnsLookUp(arg0, arg1);
    if (AveSifRPCResult == -2) {
        return -2;
    }
    switch (var_v0) {
    case -1:
        var_v0 = 0xFFFC;
        break;
    case -6:
        var_v0 = 0xFFFD;
        break;
    case -2:
        var_v0 = 0xFFFE;
        break;
    }
    return (s32)var_v0;
}

s32 PppInitialize(void);
s32 PppInitialize(void) {
    Ave_PppInit();
    if (AveSifRPCResult == -2) {
        return -2;
    }
    return 0;
}

typedef struct {
    u8 unk_00[4];
    u8 unk_04[4];
    u8 unk_08[0xC];
    u8 unk_14[0x1C];
} PPP_STATUS;
s64 PppGetDns(u8 *arg0);
s64 PppGetDns(u8 *arg0) {
    PPP_STATUS st;
    s64 ret;
    u8 *p;

    ret = (s16)Ave_PppStatus(&st);
    if (AveSifRPCResult == -2) {
        return -2;
    }
    p = st.unk_14;
    plMemcpy(arg0, st.unk_04, 4);
    plMemcpy(arg0 + 4, st.unk_00, 4);
    plMemcpy(arg0 + 8, p + 0x10, 4);
    plMemcpy(arg0 + 0xC, p + 0x14, 4);
    plMemcpy(arg0 + 0x10, p + 8, 4);
    plMemcpy(arg0 + 0x14, p + 0xC, 4);
    return ret;
}

extern char ppp_at_script_ps2_0[];
extern char ppp_at_script_ps2_1[];
extern char anon_228_003E1C50[];
extern char anon_229_003E1D20[];
extern char anon_230_003E1DB0[];
extern char anon_231_003E1E60[];
s32 PppGetATScript(s32 arg0, char **arg1);
s32 PppGetATScript(s32 arg0, char **arg1) {
    switch (arg0) {
    case 2:
        sprintf(ppp_at_script_ps2_0, anon_228_003E1C50);
        ppp_at_script_ps2_1[0] = 0;
        break;
    case 3:
    case 4:
        sprintf(ppp_at_script_ps2_0, anon_229_003E1D20);
        ppp_at_script_ps2_1[0] = 0;
        break;
    case 5:
        sprintf(ppp_at_script_ps2_0, anon_230_003E1DB0);
        ppp_at_script_ps2_1[0] = 0;
        break;
    default:
        sprintf(ppp_at_script_ps2_0, anon_231_003E1E60);
        ppp_at_script_ps2_1[0] = 0;
        break;
    }
    arg1[0] = ppp_at_script_ps2_0;
    arg1[1] = ppp_at_script_ps2_1;
    return 0;
}

typedef struct {
    s16 unk_00;
    s16 unk_02;
    s16 unk_04;
    s16 unk_06;
    s16 unk_08;
} PPP_MODEM;
typedef struct {
    s16 unk_00;
    s16 unk_02;
    char *unk_04;
} PPP_DIAL;
typedef struct {
    PPP_MODEM *modem;
    PPP_DIAL *dial;
    s32 unk_08;
    s32 unk_0C;
    s32 unk_10;
    s32 unk_14;
    s32 unk_18;
} PPP_PARAM;
typedef struct {
    s16 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
    s32 unk_10;
    s32 unk_14;
    s16 unk_18;
    char *unk_1C;
    s16 unk_20;
    s16 unk_22;
    s16 unk_24;
    s16 unk_26;
    s16 unk_28;
} AVE_PPP_PARAM;
typedef struct { char c[1]; } PPP_EMPTY;
extern PPP_EMPTY anon_235_003F2854;
s64 PppStart(PPP_PARAM **arg0);
s64 PppStart(PPP_PARAM **arg0) {
    AVE_PPP_PARAM prm;
    PPP_EMPTY empty = anon_235_003F2854;
    s64 ret;

    prm.unk_00 = 1;
    prm.unk_04 = (*arg0)->unk_08;
    prm.unk_08 = (*arg0)->unk_0C;
    prm.unk_0C = (*arg0)->unk_10;
    prm.unk_10 = (*arg0)->unk_14;
    prm.unk_14 = (*arg0)->unk_18;
    prm.unk_1C = (*arg0)->dial->unk_04;
    if (prm.unk_1C == 0) {
        prm.unk_1C = empty.c;
    }
    prm.unk_20 = 6;
    switch ((*arg0)->modem->unk_02) {
    default:
        prm.unk_22 = 0;
        break;
    case 1:
        prm.unk_22 = 1;
        break;
    }
    switch ((*arg0)->modem->unk_04) {
    case 2:
    default:
        prm.unk_24 = 2;
        break;
    case 1:
        prm.unk_24 = 1;
        break;
    case 0:
        prm.unk_24 = 0;
        break;
    }
    switch ((*arg0)->modem->unk_06) {
    case 1:
    default:
        prm.unk_26 = 3;
        break;
    case 0:
        prm.unk_26 = 2;
        break;
    }
    switch ((*arg0)->modem->unk_08) {
    case 1:
    default:
        prm.unk_28 = 1;
        break;
    case 2:
        prm.unk_28 = 2;
        break;
    case 0:
        prm.unk_28 = 0;
        break;
    }
    switch ((*arg0)->dial->unk_00) {
    default:
        prm.unk_18 = 0;
        break;
    case 1:
        prm.unk_18 = 1;
        break;
    }
    switch ((*arg0)->dial->unk_02) {
    case 0:
    default:
        prm.unk_1C[0] = 0;
        break;
    case 1:
        break;
    }
    ret = (s16)Ave_PppStart(&prm);
    if (AveSifRPCResult == -2) {
        ret = -2;
    }
    return ret;
}
