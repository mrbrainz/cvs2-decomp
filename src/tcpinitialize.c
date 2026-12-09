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

INCLUDE_ASM("asm/nonmatchings/tcpinitialize", PppGetDns);

INCLUDE_ASM("asm/nonmatchings/tcpinitialize", PppGetATScript);

INCLUDE_ASM("asm/nonmatchings/tcpinitialize", PppStart);
