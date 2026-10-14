#include "common.h"
#include "plw.h"
#include "m2c.h"
s32 dialing_proc();
void internet_connect_00();
s32 AT_disp(s32);
void avetcp_terminate();
s32 AT_init(s32);
void avetcp_initialize();

INCLUDE_ASM("asm/nonmatchings/dialing", data_init_1line);

INCLUDE_ASM("asm/nonmatchings/dialing", data_set_1line);

INCLUDE_ASM("asm/nonmatchings/dialing", change_cm_disp);

M2C_UNK Work_move(M2C_UNK);
M2C_UNK draw_net_mode();
s32 vSyncCallbackProc();
s32 vSyncCallbackProc(void) {
    Work_move(5);
    Work_move(3);
    draw_net_mode();
    return 0;
}

void avetcp_initialize(void) {
    AT_init(0);
}

void avetcp_terminate(void) {
    AT_disp(0);
}

INCLUDE_ASM("asm/nonmatchings/dialing", dialing_00);

INCLUDE_ASM("asm/nonmatchings/dialing", dialing_10_00);

INCLUDE_ASM("asm/nonmatchings/dialing", dialing_10_01);

INCLUDE_ASM("asm/nonmatchings/dialing", dialing_10_02);

extern u8 COM_R_No_2;
extern void (*dial10_jmp_tbl__90[])();
void dialing_10();
void dialing_10(void) {
    dial10_jmp_tbl__90[COM_R_No_2]();
}

INCLUDE_ASM("asm/nonmatchings/dialing", dialing_20);

INCLUDE_ASM("asm/nonmatchings/dialing", dialing_30);

INCLUDE_ASM("asm/nonmatchings/dialing", dialing_40);

INCLUDE_ASM("asm/nonmatchings/dialing", dialing_50);

INCLUDE_ASM("asm/nonmatchings/dialing", dialing_60);

INCLUDE_ASM("asm/nonmatchings/dialing", dialing_70);

INCLUDE_ASM("asm/nonmatchings/dialing", dialing_proc);

INCLUDE_ASM("asm/nonmatchings/dialing", disconnect);

INCLUDE_ASM("asm/nonmatchings/dialing", tcp_init);

void internet_connect_00(void) {
    dialing_proc();
}

INCLUDE_ASM("asm/nonmatchings/dialing", internet_connect_10);

INCLUDE_ASM("asm/nonmatchings/dialing", internet_to_modem);

INCLUDE_ASM("asm/nonmatchings/dialing", internet_disconnect);
