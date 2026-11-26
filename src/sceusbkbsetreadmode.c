#include "common.h"
#include "plw.h"
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/sceusbkbsetreadmode", sceUsbKbSetReadMode);

INCLUDE_ASM("asm/nonmatchings/sceusbkbsetreadmode", sceUsbKbClearRbuf);

INCLUDE_ASM("asm/nonmatchings/sceusbkbsetreadmode", sdInitN);

extern s8 disable_request;
void sdRequestDisableN(void);
void sdRequestDisableN(void) {
    disable_request = 1;
}

void sdRequestEnableN(void);
void sdRequestEnableN(void) {
    disable_request = 0;
}

INCLUDE_ASM("asm/nonmatchings/sceusbkbsetreadmode", sdRequestN);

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

INCLUDE_ASM("asm/nonmatchings/sceusbkbsetreadmode", sdPortSoundOffN);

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

INCLUDE_ASM("asm/nonmatchings/sceusbkbsetreadmode", sdVolumeSet2N);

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

INCLUDE_ASM("asm/nonmatchings/sceusbkbsetreadmode", sdPanSetN);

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

void _sdStreamInit(void);
void _sdStreamInit(void) {

}

INCLUDE_ASM("asm/nonmatchings/sceusbkbsetreadmode", _sdStreamFadeCtrl);

INCLUDE_ASM("asm/nonmatchings/sceusbkbsetreadmode", _sdFadeCtrl);
