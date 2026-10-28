#include "common.h"
#include "plw.h"

INCLUDE_ASM("asm/nonmatchings/modem_2DF580", searchSifCallRpc);

INCLUDE_ASM("asm/nonmatchings/modem_2DF580", setModemDeviceNo);

extern void (*modem_module_initialize_jmp[])(void);
void modem_module_initialize(void);
void modem_module_initialize(void) {
    modem_module_initialize_jmp[Sys->unk_000[0x6]]();
}

INCLUDE_ASM("asm/nonmatchings/modem_2DF580", modem_module_initialize_00);

INCLUDE_ASM("asm/nonmatchings/modem_2DF580", modem_module_initialize_01);

INCLUDE_ASM("asm/nonmatchings/modem_2DF580", modem_module_initialize_02);

INCLUDE_ASM("asm/nonmatchings/modem_2DF580", modem_module_initialize_03);

INCLUDE_ASM("asm/nonmatchings/modem_2DF580", modem_module_initialize_04);

INCLUDE_ASM("asm/nonmatchings/modem_2DF580", modem_module_initialize_05);

INCLUDE_ASM("asm/nonmatchings/modem_2DF580", modem_module_initialize_06);

INCLUDE_ASM("asm/nonmatchings/modem_2DF580", modem_module_initialize_07);

INCLUDE_ASM("asm/nonmatchings/modem_2DF580", modem_module_initialize_08);

INCLUDE_ASM("asm/nonmatchings/modem_2DF580", modem_module_initialize_09);

INCLUDE_ASM("asm/nonmatchings/modem_2DF580", modem_module_initialize_10);

INCLUDE_ASM("asm/nonmatchings/modem_2DF580", modem_module_initialize_11);

INCLUDE_ASM("asm/nonmatchings/modem_2DF580", modem_module_initialize_12);

INCLUDE_ASM("asm/nonmatchings/modem_2DF580", modem_module_initialize_13);

INCLUDE_ASM("asm/nonmatchings/modem_2DF580", modem_module_initialize_14);

INCLUDE_ASM("asm/nonmatchings/modem_2DF580", modem_module_initialize_15);

INCLUDE_ASM("asm/nonmatchings/modem_2DF580", get_optional_status);
