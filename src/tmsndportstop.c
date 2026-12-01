#include "common.h"
#include "plw.h"
#include "m2c.h"

M2C_UNK SdrPortStop(s32);
void tmsndPortStop(s32 arg0);
void tmsndPortStop(s32 arg0) {
    SdrPortStop(arg0 & 0xFF);
}

M2C_UNK SdrAllStop();
s32 tmsndAllStop(void);
s32 tmsndAllStop(void) {
    return SdrAllStop();
}

M2C_UNK SdrPortMasterVol(s32, s32);
void tmsndPortVol(s32 arg0, s32 arg1);
void tmsndPortVol(s32 arg0, s32 arg1) {
    SdrPortMasterVol(arg0 & 0xFF, (arg1 * 2) & 0xFFFF);
}

void _adxError(void);
void _adxError(void) {

}

s32 ADXT_Create(M2C_UNK, s32, M2C_UNK);
M2C_UNK ADXT_EntryErrFunc(M2C_UNK *, M2C_UNK);
M2C_UNK ADXT_Init();
M2C_UNK ADXT_SetAutoRcvr(s32, M2C_UNK);
void adxLoadPT(void);
s32 flAllocMemory(M2C_UNK);
extern s32 adxt[];
extern s32 adxw[];

void Adx_init(void);
void Adx_init(void) {
    s32 i;

    ADXT_Init();
    ADXT_EntryErrFunc((void *)_adxError, 0);
    for (i = 0; i < 1; i++) {
        adxw[i] = flAllocMemory(0x231E4);
        do {
            adxt[i] = ADXT_Create(2, adxw[i], 0x231E4);
        } while (adxt[i] == 0);
        ADXT_SetAutoRcvr(adxt[i], 2);
    }
    adxLoadPT();
}

extern s32 adxf;
s32 ADXF_GetPtStat(s32);
s32 ADXF_LoadPartitionNw(s32, s8 *, M2C_UNK, s32);
M2C_UNK ADXM_WaitVsync();
extern s8 anon_93_003DB2F0[];
typedef struct {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
} PtiEntry;
extern PtiEntry pti_tbl[];

void adxLoadPT(void);
void adxLoadPT(void) {
    s32 var_s0;
    PtiEntry *var_s1;
    s8 sp30[0x40];

    var_s1 = pti_tbl;
    for (var_s0 = 0; var_s0 < 4; var_s0++, var_s1++) {
    loop_1:
        sprintf(sp30, anon_93_003DB2F0, var_s1->unk_00);
        if (ADXF_LoadPartitionNw(var_s0, sp30, 0, var_s1->unk_04) < 0) {
            goto loop_1;
        }
        while (1) {
            s32 stat;
            ADXM_WaitVsync();
            stat = ADXF_GetPtStat(var_s0);
            if (stat == 3) {
                break;
            }
            if (stat == 4) {
                goto loop_1;
            }
        }
    }
    adxf = 0;
}

u32 ADXT_GetStat(s32);
extern s32 adxt[];
s32 adxf_open_ck(void);
s32 adxf_open_ck(void) {
    u32 temp_v0;

    if (adxt[0] == 0) {
        return 1;
    }
    temp_v0 = ADXT_GetStat(adxt[0]);
    switch (temp_v0) {
    case 0:
    case 3:
    case 5:
        return 1;
    default:
    case 1:
    case 2:
    case 4:
        return 0;
    }
}
