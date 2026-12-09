#include "common.h"
#include "plw.h"
#include "m2c.h"

extern s32 (*modem_module_initialize_jmp[])(void);
typedef struct {
    u8 pad[0x24];
    void *serve;
} SifClientData_01;
extern SifClientData_01 SearchSif;
extern u8 SifRPCBuffer[];
s32 sceSifCallRpc(SifClientData_01 *, s32, s32, void *, s32, void *, s32, void *, void *);
s32 searchSifCallRpc(s32 arg0, s32 arg1, s32 arg2);
s32 searchSifCallRpc(s32 arg0, s32 arg1, s32 arg2) {
    s32 ret;

    ret = sceSifCallRpc(&SearchSif, arg0, 0, SifRPCBuffer, (16 - (arg1 % 16)) + arg1, SifRPCBuffer, (16 - (arg2 % 16)) + arg2, 0, 0);
    if (ret < 0) {
        return -2;
    }
    return ret;
}

typedef struct {
    s32 vendor;
    s32 product;
} ModemDeviceId;
extern ModemDeviceId DeviceIdTable[];
extern u8 modem_device_no;
s32 setModemDeviceNo(s32 arg0, s32 arg1);
s32 setModemDeviceNo(s32 arg0, s32 arg1) {
    s32 i;
    ModemDeviceId *p;

    for (i = 0, p = DeviceIdTable; p->vendor != 0; p++, i++) {
        if (arg0 == p->vendor && arg1 == p->product) {
            break;
        }
    }
    if (DeviceIdTable[i].vendor == 0) {
        return -1;
    }
    switch (arg0) {
    case 0x5DB:
        switch (arg1) {
        case 6:
            modem_device_no = 5;
            break;
        default:
            return -1;
        }
        break;
    case 0x590:
        switch (arg1) {
        case 0xE:
            return -1;
        case 0xB:
            return -1;
        case 0x1A:
            return -1;
        case 0x1D:
            return -1;
        default:
            return -1;
        }
        break;
    case 0x572:
        switch (arg1) {
        case 0x1272:
        case 0x1232:
            modem_device_no = 2;
            break;
        default:
            return -1;
        }
        break;
    default:
        return -1;
    }
    return 0;
}

s32 modem_module_initialize(void);
s32 modem_module_initialize(void) {
    return modem_module_initialize_jmp[Sys->unk_000[0x6]]();
}

M2C_UNK flPS2IopModuleLoad(M2C_UNK *, s32, s8 *, M2C_UNK);
extern s32 FoundDeviceId[2];
extern u8 anon_117_003D70B0[];
extern u8 anon_118_003D70D0[];
extern s8 anon_119_003D70F0[];
extern u8 modem_device_no;
extern u8 modules_bind_flag;
extern u8 modules_load_flag;
extern u8 system_modules_bind_flag;
extern u8 system_modules_load_flag;
s32 modem_module_initialize_00(void);
s32 modem_module_initialize_00(void) {
    if (modules_load_flag == 1) {
        if (modules_bind_flag == 1) {
            Sys->unk_000[6] = 0xB;
            return 0;
        }
        Sys->unk_000[6] = 0xF;
        return 5;
    }
    if (system_modules_load_flag == 0) {
        system_modules_load_flag = 1;
        flPS2IopModuleLoad((void *)anon_117_003D70B0, 0, 0, 0);
        flPS2IopModuleLoad((void *)anon_118_003D70D0, strlen(anon_119_003D70F0) + 1, anon_119_003D70F0, 0);
        FoundDeviceId[0] = 0;
        FoundDeviceId[1] = 0;
        modem_device_no = 0;
        M2C_FIELD(Sys, s16 *, 8) = 0x5A;
        Sys->unk_000[6] = 1;
        return 0;
    }
    if (system_modules_bind_flag == 1) {
        Sys->unk_000[6] = 2;
        return 0;
    }
    Sys->unk_000[6] = 1;
    M2C_FIELD(Sys, s16 *, 8) = 0;
    return 0;
}

s32 sceSifBindRpc(void *, s32, s32);
s32 modem_module_initialize_01(void);
s32 modem_module_initialize_01(void) {
    if (0 < M2C_FIELD(Sys, s16 *, 8)--) {
        return 0;
    }
    M2C_FIELD(Sys, s16 *, 8) = 0;
    if (sceSifBindRpc(&SearchSif, 0x01270010, 0) < 0) {
        Sys->unk_000[6] = 0xD;
        return 0;
    }
    if (SearchSif.serve == 0) {
        M2C_FIELD(Sys, s16 *, 8) = 0xA;
        if (M2C_FIELD(Sys, s16 *, 0xA)++ >= 0xC) {
            Sys->unk_000[6] = 0xD;
        }
        return 0;
    }
    system_modules_bind_flag = 1;
    Sys->unk_000[6] = 2;
    M2C_FIELD(Sys, s16 *, 8) = 0;
    M2C_FIELD(Sys, s16 *, 0xA) = 0;
    return 0;
}

s32 searchSifCallRpc(s32 arg0, s32 arg1, s32 arg2);
s32 modem_module_initialize_02(void);
s32 modem_module_initialize_02(void) {
    searchSifCallRpc(0, 0, 0);
    Sys->unk_000[6] = 3;
    M2C_FIELD(Sys, s16 *, 8) = 0x78;
    return 5;
}

s32 modem_module_initialize_03(void);
s32 modem_module_initialize_03(void) {
    searchSifCallRpc(2, 0, 4);
    if (0 < M2C_FIELD(Sys, s16 *, 8)--) {
        return 0;
    }
    M2C_FIELD(Sys, s16 *, 8) = 0;
    Sys->unk_000[6] = 4;
    return 0;
}

extern u8 SifRPCBuffer[];
s32 setModemDeviceNo(s32 arg0, s32 arg1);
s32 modem_module_initialize_04(void);
s32 modem_module_initialize_04(void) {
    searchSifCallRpc(1, 0, 0);
    searchSifCallRpc(2, 0, 4);
    switch (((s32 *)SifRPCBuffer)[0]) {
    case 1:
        searchSifCallRpc(3, 0, 8);
        if (modem_device_no != 0) {
            Sys->unk_000[6] = 0xE;
            M2C_FIELD(Sys, s16 *, 8) = 0x3C;
        } else {
            FoundDeviceId[0] = ((s32 *)SifRPCBuffer)[0];
            FoundDeviceId[1] = ((s32 *)SifRPCBuffer)[1];
            if (setModemDeviceNo(FoundDeviceId[0], FoundDeviceId[1]) == 0) {
                Sys->unk_000[6] = 6;
                M2C_FIELD(Sys, s16 *, 8) = 0x3C;
            } else {
                Sys->unk_000[6] = 5;
                M2C_FIELD(Sys, s16 *, 8) = 0x3C;
            }
        }
        break;
    default:
        if (modem_device_no != 0) {
            Sys->unk_000[6] = 0xC;
            M2C_FIELD(Sys, s16 *, 8) = 0x3C;
        } else {
            Sys->unk_000[6] = 5;
            M2C_FIELD(Sys, s16 *, 8) = 0x3C;
        }
        break;
    }
    return 6;
}

s32 modem_module_initialize_05(void);
s32 modem_module_initialize_05(void) {
    M2C_FIELD(Sys, s16 *, 8) = 0;
    Sys->unk_000[6] = 0xD;
    return 0;
}

s32 modem_module_initialize_06(void);
s32 modem_module_initialize_06(void) {
    M2C_FIELD(Sys, s16 *, 8) = 0;
    Sys->unk_000[6] = 7;
    return 0;
}

extern u8 anon_177_003D7110[];
extern u8 anon_178_003D7130[];
extern u8 anon_179_003D7150[];
extern u8 anon_180_003D7170[];
extern u8 anon_181_003D7190[];
extern u8 anon_182_003D71B0[];
s32 modem_module_initialize_07(void);
s32 modem_module_initialize_07(void) {
    switch (modem_device_no) {
    case 2:
        flPS2IopModuleLoad((void *)anon_177_003D7110, 0, 0, 0);
        break;
    case 3:
    case 4:
        flPS2IopModuleLoad((void *)anon_178_003D7130, 0, 0, 0);
        break;
    case 5:
        flPS2IopModuleLoad((void *)anon_179_003D7150, 0, 0, 0);
        break;
    }
    flPS2IopModuleLoad((void *)anon_180_003D7170, 0, 0, 0);
    flPS2IopModuleLoad((void *)anon_181_003D7190, 0, 0, 0);
    flPS2IopModuleLoad((void *)anon_182_003D71B0, 0, 0, 0);
    modules_load_flag = 1;
    Sys->unk_000[6] = 8;
    M2C_FIELD(Sys, s16 *, 8) = 0x5A;
    return 0;
}

typedef struct {
    u8 pad[0x24];
    void *serve;
} SifClientData_08;
extern SifClientData_08 ComSif;
s32 modem_module_initialize_08(void);
s32 modem_module_initialize_08(void) {
    if (0 < M2C_FIELD(Sys, s16 *, 8)--) {
        return 0;
    }
    M2C_FIELD(Sys, s16 *, 8) = 0;
    if (sceSifBindRpc(&ComSif, 0x01270020, 0) < 0) {
        Sys->unk_000[6] = 0xD;
        return 0;
    }
    if (ComSif.serve == 0) {
        M2C_FIELD(Sys, s16 *, 8) = 0xA;
        if (M2C_FIELD(Sys, s16 *, 0xA)++ >= 0xC) {
            Sys->unk_000[6] = 0xD;
        }
        return 0;
    }
    Sys->unk_000[6] = 9;
    M2C_FIELD(Sys, s16 *, 8) = 0;
    M2C_FIELD(Sys, s16 *, 0xA) = 0;
    return 0;
}

typedef struct {
    u8 pad[0x24];
    void *serve;
} SifClientData_09;
extern SifClientData_09 AveWrapSif;
s32 modem_module_initialize_09(void);
s32 modem_module_initialize_09(void) {
    if (0 < M2C_FIELD(Sys, s16 *, 8)--) {
        return 0;
    }
    M2C_FIELD(Sys, s16 *, 8) = 0;
    if (sceSifBindRpc(&AveWrapSif, 0x01270030, 0) < 0) {
        Sys->unk_000[6] = 0xD;
        return 0;
    }
    if (AveWrapSif.serve == 0) {
        M2C_FIELD(Sys, s16 *, 8) = 0xA;
        if (M2C_FIELD(Sys, s16 *, 0xA)++ >= 0xC) {
            Sys->unk_000[6] = 0xD;
        }
        return 0;
    }
    modules_bind_flag = 1;
    Sys->unk_000[6] = 0xA;
    M2C_FIELD(Sys, s16 *, 8) = 0;
    M2C_FIELD(Sys, s16 *, 0xA) = 0;
    return 0;
}

s32 modem_module_initialize_10(void);
s32 modem_module_initialize_10(void) {
    Sys->unk_000[6] = 0;
    M2C_FIELD(Sys, s16 *, 8) = 0;
    M2C_FIELD(Sys, s16 *, 0xA) = 0;
    return 1;
}

s32 modem_module_initialize_11(void);
s32 modem_module_initialize_11(void) {
    searchSifCallRpc(4, 0, 0);
    Sys->unk_000[6] = 2;
    M2C_FIELD(Sys, s16 *, 8) = 0;
    return 0;
}

s32 modem_module_initialize_12(void);
s32 modem_module_initialize_12(void) {
    M2C_FIELD(Sys, s16 *, 8) = 0;
    Sys->unk_000[6] = 0;
    return 4;
}

s32 modem_module_initialize_13(void);
s32 modem_module_initialize_13(void) {
    M2C_FIELD(Sys, s16 *, 8) = 0;
    Sys->unk_000[6] = 0;
    return 2;
}

s32 modem_module_initialize_14(void);
s32 modem_module_initialize_14(void) {
    M2C_FIELD(Sys, s16 *, 8) = 0;
    Sys->unk_000[6] = 0;
    return 3;
}

s32 modem_module_initialize_15(void);
s32 modem_module_initialize_15(void) {
    Sys->unk_000[6] = 8;
    return 6;
}

extern s16 is_usbkb;
void get_optional_status(u16 *arg0, u16 *arg1, u16 *arg2);
void get_optional_status(u16 *arg0, u16 *arg1, u16 *arg2) {
    *arg0 = FoundDeviceId[0] & 0xFFFF;
    *arg1 = FoundDeviceId[1] & 0xFFFF;
    *arg2 = is_usbkb;
}
