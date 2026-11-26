#include "common.h"
#include "plw.h"
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/comsifcallrpc", comSifCallRpc);

s32 comSifCallRpc(M2C_UNK, M2C_UNK, M2C_UNK);
s32 ComInitialize(void);
s32 ComInitialize(void) {
    s32 var_v0;

    if (comSifCallRpc(0, 0, 0) == -2) {
        var_v0 = -2;
    } else {
        var_v0 = 0;
    }
    return var_v0;
}

INCLUDE_ASM("asm/nonmatchings/comsifcallrpc", ComOpen);

s32 ComReflush(void);
s32 ComReflush(void) {
    s32 var_v0;

    if (comSifCallRpc(8, 0, 0) == -2) {
        var_v0 = -2;
    } else {
        var_v0 = 0;
    }
    return var_v0;
}

INCLUDE_ASM("asm/nonmatchings/comsifcallrpc", ComRead);

INCLUDE_ASM("asm/nonmatchings/comsifcallrpc", ComWrite);

INCLUDE_ASM("asm/nonmatchings/comsifcallrpc", ComCarrierCheck);

INCLUDE_ASM("asm/nonmatchings/comsifcallrpc", ComClose);

s32 ComFinish(void);
s32 ComFinish(void) {
    s32 var_v0;

    if (comSifCallRpc(7, 0, 0) == -2) {
        var_v0 = -2;
    } else {
        var_v0 = 0;
    }
    return var_v0;
}

s32 GetPerData(void);
s32 GetPerData(void) {
    return 3;
}

INCLUDE_ASM("asm/nonmatchings/comsifcallrpc", ComATScriptSet);
