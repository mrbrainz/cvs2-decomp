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

extern u8 SifRPCBuffer[];
s32 ComOpen(void *arg0);
s32 ComOpen(void *arg0) {
    plMemcpy((s32)SifRPCBuffer, (s32)arg0, 8);
    if (comSifCallRpc(1, 8, 4) == -2) {
        return -2;
    }
    return *(s32 *)SifRPCBuffer;
}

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

s32 ComWrite(s32 arg0, void *arg1, s32 arg2);
s32 ComWrite(s32 arg0, void *arg1, s32 arg2) {
    if (arg2 <= 0) {
        return 0;
    }
    ((s32 *)SifRPCBuffer)[0] = arg0;
    ((s32 *)SifRPCBuffer)[1] = arg2;
    plMemcpy((s8 *)SifRPCBuffer + 8, arg1, arg2);
    if (comSifCallRpc(3, arg2 + 8, 4) == -2) {
        return -2;
    }
    return ((s32 *)SifRPCBuffer)[0];
}

s32 ComCarrierCheck(s32 arg0);
s32 ComCarrierCheck(s32 arg0) {
    ((s32 *)SifRPCBuffer)[0] = arg0;
    if (comSifCallRpc(6, 4, 4) == -2) {
        return -2;
    }
    return ((s32 *)SifRPCBuffer)[0];
}

s32 ComClose(s32 arg0);
s32 ComClose(s32 arg0);
s32 ComClose(s32 arg0) {
    ((s32 *)SifRPCBuffer)[0] = arg0;
    if (comSifCallRpc(4, 4, 4) == -2) {
        return -2;
    }
    return ((s32 *)SifRPCBuffer)[0];
}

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
