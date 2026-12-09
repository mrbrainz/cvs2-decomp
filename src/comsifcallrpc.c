#include "common.h"
#include "plw.h"
#include "m2c.h"

extern u8 SifRPCBuffer[];
typedef u8 ComSifClient[0x28];
extern ComSifClient ComSif;
s32 sceSifCallRpc(ComSifClient *, s32, s32, void *, s32, void *, s32, void *, void *);
s32 comSifCallRpc(s32 arg0, s32 arg1, s32 arg2);
s32 comSifCallRpc(s32 arg0, s32 arg1, s32 arg2) {
    s32 ret;

    ret = sceSifCallRpc(&ComSif, arg0, 0, SifRPCBuffer, (16 - (arg1 % 16)) + arg1, SifRPCBuffer, (16 - (arg2 % 16)) + arg2, 0, 0);
    if (ret < 0) {
        return -2;
    }
    return ret;
}

s32 comSifCallRpc(s32 arg0, s32 arg1, s32 arg2);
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

s32 ComRead(s32 arg0, s32 arg1, s32 arg2);
s32 ComRead(s32 arg0, s32 arg1, s32 arg2) {
    s32 n;
    s32 *p;

    if (arg2 <= 0) {
        return 0;
    }
    ((s32 *)SifRPCBuffer)[0] = arg0;
    p = &((s32 *)SifRPCBuffer)[1];
    *p = arg2;
    if (comSifCallRpc(2, 8, arg2 + 4) == -2) {
        return -2;
    }
    n = ((s32 *)SifRPCBuffer)[0];
    if (0 < n) {
        plMemcpy(arg1, (s32)p, n);
    }
    return n;
}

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

extern s8 anon_163_003D6C40[];
extern s8 anon_164_003D6CC0[];
extern s8 anon_165_003D6D40[];
extern s8 anon_166_003D6DC0[];
extern s8 anon_167_003D6E20[];
extern s8 anon_168_003D6E80[];
extern s8 anon_169_003D6EE0[];
extern s8 anon_170_003D6F40[];
extern s8 anon_171_003D6FA0[];
extern s8 anon_172_003D7000[];
extern s8 anon_173_003D7050[];
extern s8 anon_174_003D7080[];
extern s8 g_call_at_script_ps2[];
extern s8 n_call_at_script_ps2[];
extern s8 recver_at_script_ps2[];
extern s8 *script_ptr[3];
s32 ComATScriptSet(s32 arg0);
s32 ComATScriptSet(s32 arg0) {
    switch (arg0) {                                 /* irregular */
    case 2:
        sprintf(n_call_at_script_ps2, anon_163_003D6C40);
        sprintf(g_call_at_script_ps2, anon_164_003D6CC0);
        sprintf(recver_at_script_ps2, anon_165_003D6D40);
        break;
    case 3:
        sprintf(n_call_at_script_ps2, anon_166_003D6DC0);
        sprintf(g_call_at_script_ps2, anon_167_003D6E20);
        sprintf(recver_at_script_ps2, anon_166_003D6DC0);
        break;
    case 4:
        sprintf(n_call_at_script_ps2, anon_168_003D6E80);
        sprintf(g_call_at_script_ps2, anon_169_003D6EE0);
        sprintf(recver_at_script_ps2, anon_168_003D6E80);
        break;
    case 5:
        sprintf(n_call_at_script_ps2, anon_170_003D6F40);
        sprintf(g_call_at_script_ps2, anon_171_003D6FA0);
        sprintf(recver_at_script_ps2, anon_172_003D7000);
        break;
    default:
        sprintf(n_call_at_script_ps2, anon_173_003D7050);
        sprintf(g_call_at_script_ps2, anon_174_003D7080);
        sprintf(recver_at_script_ps2, anon_174_003D7080);
        break;
    }
    script_ptr[0] = n_call_at_script_ps2;
    script_ptr[1] = g_call_at_script_ps2;
    script_ptr[2] = recver_at_script_ps2;
    return 0;
}
