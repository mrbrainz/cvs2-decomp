#include "common.h"
#include "plw.h"
s32 flMISCGetSerialID();
#include "m2c.h"
extern s32 acr_timer;
s32 flMISCGetMicroSecond();

s32 flMISCGetSerialID(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0) = 0x50;
    M2C_FIELD(arg0, s8 *, 1) = 0x32;
    M2C_FIELD(arg0, s8 *, 2) = 0;
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/vib", flMISCGetDate);

s32 flMISCGetTimeOfDay();
s32 flMISCGetTimeOfDay(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0) = M2C_FIELD(arg0, s32 *, 4) = (s32) acr_timer;
    return 0;
}

s32 flMISCGetMicroSecond(void) {
    return acr_timer;
}

extern s8 CS_PadInfo[];
extern s32 flpad_adr;
static s32 vib_connect_ck(s32 arg0, s32 arg1);
static s32 vib_connect_ck(s32 arg0, s32 arg1) {
    if (CS_PadInfo[arg0 * 4] == 0) {
        return 0;
    } else {
        u8 *b = (u8 *)flpad_adr;
        return (b + arg0 * 0x88)[6];
    }
}

M2C_UNK scePadSetActAlign(s32, M2C_UNK, M2C_UNK *);
extern u8 Vib_work[];
extern u8 act_align[8];
extern s8 act_direct[8];
void Vib_init(void);
void Vib_init(void) {
    s32 var_s0;
    M2C_UNK *var_s1;

    act_align[0] = 0;
    act_align[1] = 1;
    act_align[2] = 0xFF;
    act_direct[0] = 0;
    act_align[3] = 0xFF;
    act_direct[1] = 0;
    act_align[4] = 0xFF;
    act_direct[2] = 0;
    act_align[5] = 0xFF;
    act_direct[3] = 0;
    act_direct[4] = 0;
    var_s1 = (void *)Vib_work;
    act_direct[5] = 0;
    var_s0 = 0;
    do {
        M2C_FIELD(var_s1, s32 *, 0) = 0;
        M2C_FIELD(var_s1, s32 *, 4) = 0;
        scePadSetActAlign(var_s0, 0, (M2C_UNK *)act_align);
        var_s0 += 1;
        var_s1 += 2;
    } while (var_s0 < 2);
}

INCLUDE_ASM("asm/nonmatchings/vib", Vib_req);

s32 scePadSetActDirect(s32, s32, u8 *);
void Vib_stop(void);
void Vib_stop(void) {
    s32 var_s0;
    u8 *var_s1;

    var_s1 = Vib_work;
    var_s0 = 0;
    do {
        if (vib_connect_ck(var_s0, 0) != 0) {
            act_direct[0] = 0;
            act_direct[1] = 0;
            scePadSetActDirect(var_s0, 0, (void *)act_direct);
        }
        var_s0++;
        *(s32 *)(var_s1 + 0) = 0;
        *(s32 *)(var_s1 + 4) = 0;
        var_s1 += 8;
    } while (var_s0 < 2);
}

INCLUDE_ASM("asm/nonmatchings/vib", Vib_execute);
