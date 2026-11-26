#include "common.h"
#include "plw.h"
#include "m2c.h"

s64 DnsGetTicket();
s32 gethostbyname_ps2_0(char *arg0);
s32 gethostbyname_ps2_0(char *arg0) {
    s16 temp_v0;

    temp_v0 = DnsGetTicket(arg0);
    switch (temp_v0) {
    case 0xFFFC:
        return -1;
    default:
        return temp_v0;
    }
}

INCLUDE_ASM("asm/nonmatchings/sock", gethostbyname_ps2_1);

typedef struct {
    s32 addr;
    s16 port1;
    s16 port2;
} TcpOpenParam;
s32 TcpOpen(TcpOpenParam *);
extern s8 HeaderReadedFlag;
extern s32 LobbyDataLength;
extern s32 ReadedDataLength;
s32 connect_ps2(s32 arg0, s32 arg1, s32 arg2);
s32 connect_ps2(s32 arg0, s32 arg1, s32 arg2) {
    TcpOpenParam param;
    s32 ret;

    param.addr = arg0;
    param.port1 = arg1;
    param.port2 = arg2;
    ret = TcpOpen(&param);
    ReadedDataLength = 0;
    LobbyDataLength = 0;
    HeaderReadedFlag = 0;
    return ret;
}

INCLUDE_ASM("asm/nonmatchings/sock", select_ps2);

s32 TcpClose();
s32 sock_close(s32 arg0);
s32 sock_close(s32 arg0) {
    return TcpClose();
}

s32 TcpRead(s32, void *, s16);
s32 sock_read(s32 arg0, void *arg1, s32 arg2);
s32 sock_read(s32 arg0, void *arg1, s32 arg2) {
    return TcpRead(arg0, arg1, arg2);
}

s32 TcpWrite(s32, void *, s16);
s32 sock_write(s32 arg0, void *arg1, s32 arg2);
s32 sock_write(s32 arg0, void *arg1, s32 arg2) {
    return TcpWrite(arg0, arg1, arg2);
}

s64 TcpInitialize();
s32 AT_init(s32 arg0);
s32 AT_init(s32 arg0) {
    return (s32) ((s16) (TcpInitialize()));
}

s64 TcpTerminate();
s32 AT_disp(s32 arg0);
s32 AT_disp(s32 arg0) {
    return (s32) ((s16) (TcpTerminate()));
}

s32 PppInitialize();
s32 AvepppInitialize(void);
s32 AvepppInitialize(void) {
    s32 var_v0;

    if (PppInitialize() == -1) {
        var_v0 = -1;
    } else {
        var_v0 = 0;
    }
    return var_v0;
}

s32 AvepppTerminate(void);
s32 AvepppTerminate(void) {
    return PppCleanup();
}

void AvepppSetDns(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
void AvepppSetDns(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {

}

INCLUDE_ASM("asm/nonmatchings/sock", AvepppGetDns);

INCLUDE_ASM("asm/nonmatchings/sock", AvepppOpen);

s64 PppFinish();
s32 AvepppClose(s16 arg0);
s32 AvepppClose(s16 arg0) {
    return (s16)PppFinish(arg0);
}

INCLUDE_ASM("asm/nonmatchings/sock", AvepppGetStatus);
