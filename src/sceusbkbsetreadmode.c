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
typedef struct {
    s32 unk_00;
    s32 unk_04;
    union {
        f32 unk_08;
        s32 unk_08_bits;
    };
    union {
        f32 unk_0C;
        s32 unk_0C_bits;
    };
    u8 unk_10;
    u8 unk_11;
    s8 unk_12;
    u8 unk_13;
} SpwEntry;
extern SpwEntry spw[];
void sdInitN(void);
void sdInitN(void) {
    s32 temp_s0;

    _sdStreamInit();
    temp_s0 = (RAM_FREE_WORK_START + 0x3F) & ~0x3F;
    LoadBin(0x10000, temp_s0, 1);
    spw[1].unk_12 = tmsndPackLoad(temp_s0, 1);
    LoadBin(0x10001, temp_s0, 1);
    spw[5].unk_12 = tmsndPackLoad(temp_s0, 5);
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

M2C_UNK ADXT_Pause(s32, s32);
M2C_UNK ADXT_Stop(s32);
s32 sdStrVolumeSetN(s32 arg0);
M2C_UNK ADXT_StartAfs(s32, M2C_UNK, s32);
extern u8 adx_tbl[];
extern s32 adxt[];
extern u8 str_seq_max_vol[8];
void sdStreamStartN(s32 arg0);
void sdStreamStartN(s32 arg0) {
    if ((Sys->unk_000[0x22] == 0) && (disable_request == 0) && (adxt[0] != 0)) {
        ADXT_Pause(adxt[0], 0);
        ADXT_Stop(adxt[0]);
        ADXT_StartAfs(adxt[0], 0, (((s32 *)adx_tbl)[(arg0 & 0xFF)]));
        sdStrVolumeSetN(str_seq_max_vol[2] = 0x7F);
    }
}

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

void sdStreamStopN(void);
void sdStreamStopN(void) {
    if (adxt[0] != 0) {
        ADXT_Pause(adxt[0], 0);
        ADXT_Stop(adxt[0]);
    }
}

void tmsndPortVol(s32, s32);
s32 sdVolumeSetN(s32 arg0, s32 arg1, s32 arg2);
s32 sdVolumeSetN(s32 arg0, s32 arg1, s32 arg2) {
    tmsndPortVol(arg0, arg1 & 0xFF);
    spw[arg2].unk_10 = 0x7F;
    spw[arg2].unk_0C_bits = 0x42FE0000;
    spw[arg2].unk_11 = 0x7F;
    spw[arg2].unk_08_bits = 0;
}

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
s32 sdStageVoiceOffN(void);
s32 sdStageVoiceOffN(void) {
    s32 temp_v0;

    temp_v0 = sdVolumeSetN(2, 0, 2);
    spw[2].unk_10 = 0;
    return temp_v0;
}

s32 ADXT_SetOutVol(s32, s32);
extern u8 ADX_VolumeTbl[];
extern s32 adxt[];
extern f32 str_seq_fade[];
extern u8 str_seq_max_vol[8];
extern s8 str_seq_vol[8];
extern f32 str_seq_volf[];

s32 sdStrVolumeSetN(s32 arg0) {
    s32 temp_v0;
    u32 var_s0;

    var_s0 = arg0;
    if ((arg0 & 0xFF) > str_seq_max_vol[2]) {
        var_s0 = str_seq_max_vol[2];
    }
    temp_v0 = ADXT_SetOutVol(adxt[0], ((s32 *)ADX_VolumeTbl)[(u8) var_s0 & 0x7F]);
    str_seq_vol[2] = var_s0;
    str_seq_volf[2] = (f32) var_s0;
    str_seq_fade[2] = 0;
    return temp_v0;
}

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
void _sdFadeCtrl(s32);
void _sdStreamFadeCtrl(void);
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

extern f32 str_seq_fade[];
extern f32 str_seq_volf[];

void sdStreamFadeOutN(u32 arg0);
void sdStreamFadeOutN(u32 arg0) {
    f32 temp_f1;
    f32 new_var;
    f32 var_f0;

    temp_f1 = str_seq_volf[2] / (f32) arg0;
    new_var = -1.0f;
    if (temp_f1) {
        var_f0 = -temp_f1;
    } else {
        var_f0 = new_var;
    }
    str_seq_fade[2] = var_f0;
}

extern u8 str_seq_max_vol[8];

void sdStreamFadeInN(u32 arg0);
void sdStreamFadeInN(u32 arg0) {
    f32 var_f1_2;
    f32 one = 1.0f;
    f32 var_f0;

    var_f1_2 = ((f32) (u32) str_seq_max_vol[2] - str_seq_volf[2]) / (f32) arg0;
    if (var_f1_2) {
        var_f0 = var_f1_2;
    } else {
        var_f0 = one;
    }
    str_seq_fade[2] = var_f0;
}

void sdPlVoiceLoadN(void);
void sdPlVoiceLoadN(void) {
    s32 temp_s0;
    s32 temp_s1;
    s32 temp_a0;

    tmsndPackFree(4);
    tmsndPackFree(3);
    temp_s1 = (RAM_FREE_WORK_START + 0x3F) & ~0x3F;
    temp_s0 = player_work[0].unk_001 + 0x10002;
    spw[3].unk_04 = temp_s0;
    LoadBin(temp_s0, temp_s1, 1);
    spw[3].unk_12 = tmsndPackLoad(temp_s1, 3);
    temp_a0 = player_work[1].unk_001 + 0x10002;
    spw[4].unk_04 = temp_a0;
    if (temp_s0 != temp_a0) {
        LoadBin(temp_a0, temp_s1, 1);
    }
    spw[4].unk_12 = tmsndPackLoad(temp_s1, 4);
    disable_request = 0;
}

extern s8 stage_type;
extern s32 Load_stage_tbl[];
M2C_UNK tmsndPackFree(M2C_UNK);
void sdStVoiceLoadN(void);
void sdStVoiceLoadN(void) {
    s32 temp_a0;
    s32 temp_s0;

    tmsndPackFree(4);
    tmsndPackFree(3);
    tmsndPackFree(2);
    temp_s0 = (RAM_FREE_WORK_START + 0x3F) & ~0x3F;
    temp_a0 = Load_stage_tbl[stage_type];
    spw[2].unk_04 = temp_a0;
    LoadBin(temp_a0, temp_s0, 1);
    spw[2].unk_12 = tmsndPackLoad(temp_s0, 2);
    disable_request = 0;
}

void sdSelVoiceLoadN(void);
void sdSelVoiceLoadN(void) {
    s32 temp_s0;
    s32 temp_a0;

    tmsndPackFree(4);
    tmsndPackFree(3);
    temp_s0 = (RAM_FREE_WORK_START + 0x3F) & ~0x3F;
    temp_a0 = Load_stage_tbl[12];
    spw[3].unk_04 = temp_a0;
    LoadBin(temp_a0, temp_s0, 1);
    spw[3].unk_12 = tmsndPackLoad(temp_s0, 3);
    disable_request = 0;
}

void sdContVoiceLoadN(void);
void sdContVoiceLoadN(void) {
    s32 temp_s0;
    s32 temp_a0;

    tmsndPackFree(4);
    tmsndPackFree(3);
    temp_s0 = (RAM_FREE_WORK_START + 0x3F) & ~0x3F;
    temp_a0 = Load_stage_tbl[13];
    spw[3].unk_04 = temp_a0;
    LoadBin(temp_a0, temp_s0, 1);
    spw[3].unk_12 = tmsndPackLoad(temp_s0, 3);
    disable_request = 0;
}

void sdOpenVoiceLoadN(void);
void sdOpenVoiceLoadN(void) {
    s32 temp_s0;
    s32 temp_a0;

    tmsndPackFree(4);
    tmsndPackFree(3);
    temp_s0 = (RAM_FREE_WORK_START + 0x3F) & ~0x3F;
    temp_a0 = Load_stage_tbl[14];
    spw[3].unk_04 = temp_a0;
    LoadBin(temp_a0, temp_s0, 1);
    spw[3].unk_12 = tmsndPackLoad(temp_s0, 3);
    disable_request = 0;
}

void sdDemoVoiceLoadN(s32 arg0);
void sdDemoVoiceLoadN(s32 arg0) {
    s32 temp_s0;
    s32 temp_a0;

    tmsndPackFree(4);
    tmsndPackFree(3);
    temp_s0 = (RAM_FREE_WORK_START + 0x3F) & ~0x3F;
    temp_a0 = Load_stage_tbl[15 + (s8) arg0];
    spw[3].unk_04 = temp_a0;
    LoadBin(temp_a0, temp_s0, 1);
    spw[3].unk_12 = tmsndPackLoad(temp_s0, 3);
    disable_request = 0;
}

s32 sdStreamErrorCk(void);
s32 sdStreamErrorCk(void) {
    return 0;
}

extern f32 str_seq_fade[];
extern u8 str_seq_max_vol[8];
extern s8 str_seq_vol[8];
extern f32 str_seq_volf[];

void _sdWorkInit(void) {
    s32 i;

    for (i = 0; i < 8; i++) {
        spw[i].unk_04 = 0;
        spw[i].unk_0C = 127.0f;
        spw[i].unk_08 = 0.0f;
        spw[i].unk_11 = 0x7F;
        spw[i].unk_10 = 0x7F;
    }
    for (i = 0; i < 4; i++) {
        str_seq_max_vol[i] = 0x7F;
        str_seq_vol[i] = 0x7F;
        str_seq_volf[i] = 0.0f;
        str_seq_fade[i] = 0.0f;
    }
}

void _sdStreamInit(void) {

}

u32 fptoui(f32);
void _sdStreamFadeCtrl(void) {
    f32 var_f20;
    u8 temp_s0;

    var_f20 = str_seq_volf[2] + str_seq_fade[2];
    if (var_f20 < 0.0f) {
        var_f20 = 0.0f;
        str_seq_fade[2] = 0.0f;
    }
    temp_s0 = str_seq_max_vol[2];
    if ((s32) temp_s0 < (s32)((u32) var_f20 & 0xFF)) {
        var_f20 = (f32) temp_s0;
        str_seq_fade[2] = 0.0f;
    }
    if (((u32) var_f20 & 0xFF) != (u8) str_seq_vol[2]) {
        ADXT_SetOutVol(adxt[0], ((s32 *)ADX_VolumeTbl)[(s32) var_f20]);
    }
    str_seq_vol[2] = fptoui(var_f20);
    str_seq_volf[2] = var_f20;
}

void _sdFadeCtrl(s32 arg0) {
    f32 var_f20;
    u8 temp_s4;

    var_f20 = spw[arg0].unk_0C + spw[arg0].unk_08;
    if (var_f20 < 0.0f) {
        var_f20 = 0.0f;
        spw[arg0].unk_08 = 0.0f;
    }
    temp_s4 = spw[arg0].unk_11;
    if ((s32) temp_s4 < (s32) ((u32) var_f20 & 0xFF)) {
        var_f20 = (f32) temp_s4;
        spw[arg0].unk_08 = 0.0f;
    }
    if (((u32) var_f20 & 0xFF) != spw[arg0].unk_10) {
        tmsndPortVol(arg0, (s32) var_f20);
    }
    spw[arg0].unk_10 = fptoui(var_f20);
    spw[arg0].unk_0C = var_f20;
}
