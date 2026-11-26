#include "common.h"
#include "plw.h"
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/sock", gethostbyname_ps2_0);

INCLUDE_ASM("asm/nonmatchings/sock", gethostbyname_ps2_1);

INCLUDE_ASM("asm/nonmatchings/sock", connect_ps2);

INCLUDE_ASM("asm/nonmatchings/sock", select_ps2);

s32 TcpClose();
s32 sock_close(s32 arg0);
s32 sock_close(s32 arg0) {
    return TcpClose();
}

INCLUDE_ASM("asm/nonmatchings/sock", sock_read);

INCLUDE_ASM("asm/nonmatchings/sock", sock_write);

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

INCLUDE_ASM("asm/nonmatchings/sock", AvepppClose);

INCLUDE_ASM("asm/nonmatchings/sock", AvepppGetStatus);
