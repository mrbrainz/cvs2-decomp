#include "common.h"
#include "plw.h"

extern s8 COM_R_No_5;
extern u8 COM_R_No_0;
void call_init(void);
void call_init(void) {
    COM_R_No_5 = 0;
    COM_R_No_0 = 0x11;
}

void call_select(void);
void call_select(void) {

}

void dial_select(void);
void dial_select(void) {

}

INCLUDE_ASM("asm/nonmatchings/modem_19ADC0", modem_initialize);

INCLUDE_ASM("asm/nonmatchings/modem_19ADC0", modem_finish);

INCLUDE_ASM("asm/nonmatchings/modem_19ADC0", modem_connect_init);

extern u8 COM_R_No_0;
void dummy_00(void);
void dummy_00(void) {
    COM_R_No_0 = 1;
}

INCLUDE_ASM("asm/nonmatchings/modem_19ADC0", modem_connect_00);

INCLUDE_ASM("asm/nonmatchings/modem_19ADC0", modem_connect_00R);

s32 ComReflush(s32);
extern u8 comopen_wait;
extern s32 modemhandle;
void modem_connect_10(void);
void modem_connect_10(void) {
    if (comopen_wait != 0) {
        comopen_wait -= 1;
        return;
    }
    if (ComReflush(modemhandle) == 0) {
        COM_R_No_0 += 1;
    }
}

extern s8 COM_RET;
extern s8 COM_R_No_6;
extern s8 at_retry_ctr;
void atcom_reopen_check(void);
void atcom_reopen_check(void) {
    s8 temp_v1;
    u8 var_v1;

    temp_v1 = at_retry_ctr - 1;
    at_retry_ctr = temp_v1;
    var_v1 = 0x13;
    if ((s8) temp_v1 < 0) {
        COM_RET = -0xA;
        var_v1 = 0x15;
        COM_R_No_0 = var_v1;
    } else {
        COM_R_No_6 = 0;
        COM_R_No_0 = var_v1;
    }
}

INCLUDE_ASM("asm/nonmatchings/modem_19ADC0", modem_connect_20);

INCLUDE_ASM("asm/nonmatchings/modem_19ADC0", modem_connect_30);

INCLUDE_ASM("asm/nonmatchings/modem_19ADC0", modem_connect_40);

INCLUDE_ASM("asm/nonmatchings/modem_19ADC0", modem_connect_50);

INCLUDE_ASM("asm/nonmatchings/modem_19ADC0", modem_connect_60);

INCLUDE_ASM("asm/nonmatchings/modem_19ADC0", modem_connect_70);

void modem_connect_wait(void);
void modem_connect_wait(void) {

}

extern s8 NET_FLAG;
s32 modem_finish();
void modem_connect_err_10(void);
void modem_connect_err_10(void) {
    if (modem_finish() == 0) {
        COM_R_No_0 = 0;
        NET_FLAG = 3;
    }
}

INCLUDE_ASM("asm/nonmatchings/modem_19ADC0", dummy_function);

INCLUDE_ASM("asm/nonmatchings/modem_19ADC0", modem_connect);

INCLUDE_ASM("asm/nonmatchings/modem_19ADC0", modem_IO_sync_init);

INCLUDE_ASM("asm/nonmatchings/modem_19ADC0", match_IO_sync);

INCLUDE_ASM("asm/nonmatchings/modem_19ADC0", match_IO_read_out);

INCLUDE_ASM("asm/nonmatchings/modem_19ADC0", match_IO_read_in);

INCLUDE_ASM("asm/nonmatchings/modem_19ADC0", match_IO_read);

INCLUDE_ASM("asm/nonmatchings/modem_19ADC0", match_IO_get);

INCLUDE_ASM("asm/nonmatchings/modem_19ADC0", Add_BattleCount);

INCLUDE_ASM("asm/nonmatchings/modem_19ADC0", ReBattle_Rule_Check);

INCLUDE_ASM("asm/nonmatchings/modem_19ADC0", ReBattle_Max_Set);

INCLUDE_ASM("asm/nonmatchings/modem_19ADC0", rebattle_check00);

INCLUDE_ASM("asm/nonmatchings/modem_19ADC0", rebattle_button_ck);

INCLUDE_ASM("asm/nonmatchings/modem_19ADC0", rebattle_select_sub);

INCLUDE_ASM("asm/nonmatchings/modem_19ADC0", rebattle_check01);

INCLUDE_ASM("asm/nonmatchings/modem_19ADC0", rebattle_check02);

INCLUDE_ASM("asm/nonmatchings/modem_19ADC0", bookmark);

INCLUDE_ASM("asm/nonmatchings/modem_19ADC0", rebattle_check03);

INCLUDE_ASM("asm/nonmatchings/modem_19ADC0", tk_replay_save);

INCLUDE_ASM("asm/nonmatchings/modem_19ADC0", rebattle_check04);

INCLUDE_ASM("asm/nonmatchings/modem_19ADC0", rebattle_check06);

extern u8 rebattle_flag;
extern void (*rebattle_jump_tbl__919[])();
s32 rebattle_check(void);
s32 rebattle_check(void) {
    rebattle_flag = 0;
    rebattle_jump_tbl__919[(u8) COM_R_No_5]();
    return (s32) rebattle_flag;
}

INCLUDE_ASM("asm/nonmatchings/modem_19ADC0", get_modem_one);
