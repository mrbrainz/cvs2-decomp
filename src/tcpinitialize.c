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

INCLUDE_ASM("asm/nonmatchings/tcpinitialize", TcpOpen);

INCLUDE_ASM("asm/nonmatchings/tcpinitialize", TcpStatus);

INCLUDE_ASM("asm/nonmatchings/tcpinitialize", TcpRead);

INCLUDE_ASM("asm/nonmatchings/tcpinitialize", TcpWrite);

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

INCLUDE_ASM("asm/nonmatchings/tcpinitialize", DnsInitialize);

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

INCLUDE_ASM("asm/nonmatchings/tcpinitialize", DnsGetTicket);

INCLUDE_ASM("asm/nonmatchings/tcpinitialize", DnsLookUp);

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
