#include "common.h"
#include "plw.h"
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/modem_2DF580", searchSifCallRpc);

INCLUDE_ASM("asm/nonmatchings/modem_2DF580", setModemDeviceNo);

extern void (*modem_module_initialize_jmp[])(void);
void modem_module_initialize(void);
void modem_module_initialize(void) {
    modem_module_initialize_jmp[Sys->unk_000[0x6]]();
}

M2C_UNK flPS2IopModuleLoad(M2C_UNK *, s32, s8 *, M2C_UNK);
extern s32 FoundDeviceId[2];
extern u8 anon_117_003D70B0[];
extern u8 anon_118_003D70D0[];
extern s8 anon_119_003D70F0[];
extern s8 modem_device_no;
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

INCLUDE_ASM("asm/nonmatchings/modem_2DF580", modem_module_initialize_01);

M2C_UNK searchSifCallRpc(M2C_UNK, M2C_UNK, M2C_UNK);
s32 modem_module_initialize_02(void);
s32 modem_module_initialize_02(void) {
    searchSifCallRpc(0, 0, 0);
    Sys->unk_000[6] = 3;
    M2C_FIELD(Sys, s16 *, 8) = 0x78;
    return 5;
}

INCLUDE_ASM("asm/nonmatchings/modem_2DF580", modem_module_initialize_03);

INCLUDE_ASM("asm/nonmatchings/modem_2DF580", modem_module_initialize_04);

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

INCLUDE_ASM("asm/nonmatchings/modem_2DF580", modem_module_initialize_07);

INCLUDE_ASM("asm/nonmatchings/modem_2DF580", modem_module_initialize_08);

INCLUDE_ASM("asm/nonmatchings/modem_2DF580", modem_module_initialize_09);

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

INCLUDE_ASM("asm/nonmatchings/modem_2DF580", get_optional_status);
