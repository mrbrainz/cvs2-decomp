#include "common.h"
#include "plw.h"
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/sceusbkbsetreadmode", sceUsbKbSetReadMode);

INCLUDE_ASM("asm/nonmatchings/sceusbkbsetreadmode", sceUsbKbClearRbuf);

void sdRequestEnableN(void);
void _sdStreamInit(void);
extern s32 RAM_FREE_WORK_START;
void _sdWorkInit(void);
void LoadBin(s32, s32, s32);
s8 tmsndPackLoad(s32, s32);
extern s8 spw[];
void sdInitN(void);
void sdInitN(void) {
    s32 temp_s0;

    _sdStreamInit();
    temp_s0 = (RAM_FREE_WORK_START + 0x3F) & ~0x3F;
    LoadBin(0x10000, temp_s0, 1);
    spw[0x26] = tmsndPackLoad(temp_s0, 1);
    LoadBin(0x10001, temp_s0, 1);
    spw[0x76] = tmsndPackLoad(temp_s0, 5);
    _sdWorkInit();
    sdRequestEnableN();
}

extern u8 disable_request;
void sdRequestDisableN(void);
void sdRequestDisableN(void) {
    disable_request = 1;
}

void sdRequestEnableN(void) {
    disable_request = 0;
}

M2C_UNK tmsndRequest(u32, u32);
void sdRequestN(s32 arg0, s32 arg1);
void sdRequestN(s32 arg0, s32 arg1) {
    s32 var_a1;
    u32 var_a0;

    var_a1 = arg1;
    if ((disable_request == 0) && ((u32) var_a1 < 0xA1U)) {
        var_a0 = (u32) (arg0 & 0xF0) >> 4;
        if ((u32) (var_a0 - 3) < 2U) {
            if ((u32) var_a1 >= 0x38U) {
                var_a1 += 1;
            }
        }
        if ((var_a0 == 1) && ((u32) var_a1 >= 0x80U)) {
            var_a0 += 4;
            var_a1 -= 0x80;
        }
        tmsndRequest(var_a0, (u32) var_a1);
    }
}

INCLUDE_ASM("asm/nonmatchings/sceusbkbsetreadmode", sdStreamStartN);

M2C_UNK ADXT_Pause(s32, s32);
extern s32 adxt[];
void sdStreamPauseN(s32 arg0);
void sdStreamPauseN(s32 arg0) {
    if (adxt[0] != 0) {
        ADXT_Pause(adxt[0], arg0 & 0xFF);
    }
}

s32 tmsndAllStop();
s32 sdAllSoundOffN(void);
s32 sdAllSoundOffN(void) {
    return tmsndAllStop();
}

void tmsndPortStop(s32);
void sdPortSoundOffN(s32 arg0);
void sdPortSoundOffN(s32 arg0) {
    tmsndPortStop(arg0 & 0xFF);
    arg0 &= 0xFF;
    if (arg0 == 1) {
        tmsndPortStop(arg0 + 4);
    }
}

s32 sdAllSeOffN(void);
s32 sdAllSeOffN(void) {
    return tmsndAllStop();
}

M2C_UNK ADXT_Stop(s32);
void sdStreamStopN(void);
void sdStreamStopN(void) {
    if (adxt[0] != 0) {
        ADXT_Pause(adxt[0], 0);
        ADXT_Stop(adxt[0]);
    }
}

INCLUDE_ASM("asm/nonmatchings/sceusbkbsetreadmode", sdVolumeSetN);

M2C_UNK tmsndVolChg(s32, u32, s32, M2C_UNK);
void sdVolumeSet2N(s32 arg0, u32 arg1, s32 arg2);
void sdVolumeSet2N(s32 arg0, u32 arg1, s32 arg2) {
    s32 var_a0;
    u32 var_a1;

    var_a1 = arg1;
    if ((disable_request == 0) && (var_a1 < 0xA1U)) {
        var_a0 = (s32) (arg0 & 0xF0) >> 4;
        if ((u32) (var_a0 - 3) < 2U) {
            if (var_a1 >= 0x38U) {
                var_a1 += 1;
            }
        }
        if ((var_a0 == 1) && (var_a1 >= 0x80U)) {
            var_a0 += 4;
            var_a1 -= 0x80;
        }
        tmsndVolChg(var_a0, var_a1, arg2 & 0xFF, 0);
    }
}

s32 sdVolumeSetN(M2C_UNK, M2C_UNK, M2C_UNK);
extern s8 spw[];
s32 sdStageVoiceOffN(void);
s32 sdStageVoiceOffN(void) {
    s32 temp_v0;

    temp_v0 = sdVolumeSetN(2, 0, 2);
    spw[56] = 0;
    return temp_v0;
}

INCLUDE_ASM("asm/nonmatchings/sceusbkbsetreadmode", sdStrVolumeSetN);

s32 ADXT_SetOutputMono(s32);
M2C_UNK tmsndOutputMode(u8);
extern u8 str_seq_type;
s32 sdSoundModeSetN(s32 arg0);
s32 sdSoundModeSetN(s32 arg0) {
    if (arg0 != 0) {
        str_seq_type = 1;
    } else {
        str_seq_type = 0;
    }
    tmsndOutputMode(str_seq_type);
    return ADXT_SetOutputMono(str_seq_type ^ 1);
}

M2C_UNK tmsndPanChg(u32, u32);
void sdPanSetN(s32 arg0, s32 arg1);
void sdPanSetN(s32 arg0, s32 arg1) {
    s32 var_a1;
    u32 var_a0;

    var_a1 = arg1;
    if ((disable_request == 0) && ((u32) var_a1 < 0xA1U)) {
        var_a0 = (u32) (arg0 & 0xF0) >> 4;
        if ((u32) (var_a0 - 3) < 2U) {
            if ((u32) var_a1 >= 0x38U) {
                var_a1 += 1;
            }
        }
        if ((var_a0 == 1) && ((u32) var_a1 >= 0x80U)) {
            var_a0 += 4;
            var_a1 -= 0x80;
        }
        tmsndPanChg(var_a0, (u32) var_a1);
    }
}

extern CS_PAUSE_WORK CS_Pause_Work;
M2C_UNK _sdFadeCtrl(M2C_UNK);
M2C_UNK _sdStreamFadeCtrl();
void sdSoundServerN(void);
void sdSoundServerN(void) {
    if (CS_Pause_Work.unk_00 == 0) {
        _sdStreamFadeCtrl();
        _sdFadeCtrl(1);
        _sdFadeCtrl(2);
        _sdFadeCtrl(3);
        _sdFadeCtrl(4);
    }
}

INCLUDE_ASM("asm/nonmatchings/sceusbkbsetreadmode", sdStreamFadeOutN);

INCLUDE_ASM("asm/nonmatchings/sceusbkbsetreadmode", sdStreamFadeInN);

INCLUDE_ASM("asm/nonmatchings/sceusbkbsetreadmode", sdPlVoiceLoadN);

INCLUDE_ASM("asm/nonmatchings/sceusbkbsetreadmode", sdStVoiceLoadN);

INCLUDE_ASM("asm/nonmatchings/sceusbkbsetreadmode", sdSelVoiceLoadN);

INCLUDE_ASM("asm/nonmatchings/sceusbkbsetreadmode", sdContVoiceLoadN);

INCLUDE_ASM("asm/nonmatchings/sceusbkbsetreadmode", sdOpenVoiceLoadN);

INCLUDE_ASM("asm/nonmatchings/sceusbkbsetreadmode", sdDemoVoiceLoadN);

s32 sdStreamErrorCk(void);
s32 sdStreamErrorCk(void) {
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/sceusbkbsetreadmode", _sdWorkInit);

void _sdStreamInit(void) {

}

INCLUDE_ASM("asm/nonmatchings/sceusbkbsetreadmode", _sdStreamFadeCtrl);

INCLUDE_ASM("asm/nonmatchings/sceusbkbsetreadmode", _sdFadeCtrl);
