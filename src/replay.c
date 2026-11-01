#include "common.h"
#include "plw.h"
#include "m2c.h"
extern s16 Csw[];
void Replay_common_init();
void pl_screen_ck();
void Start_demo_cut();
void Replay_stop();
void Replay_record_continue();
void Replay_play_continue();
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
s32 demo_cut_sub(s32 arg0);
void Game_demo_cut();

extern u8 Krnd0;
extern u8 Krnd1;
void RndInit(void);
void RndInit(void) {
    Krnd0 = 1;
    Krnd1 = 0xC3;
}

u32 Rnd(void);
u32 Rnd(void) {
    s32 var_v0;
    u16 temp_v1_2;

    var_v0 = ((Krnd1 + (Krnd0 << 8)) & 0xFFFF) * 3 / 256;
    temp_v1_2 = var_v0 & 0xFFFF;
    Krnd1 += temp_v1_2;
    Krnd0 = temp_v1_2;
    return (u32) Krnd1;
}

INCLUDE_ASM("asm/nonmatchings/replay", sw_set);

INCLUDE_ASM("asm/nonmatchings/replay", sw_data_conv_sub);

void Start_demo_cut(void) {
    demo_cut_sub(0x8000);
}

void Game_demo_cut(void) {
    demo_cut_sub(0x8770);
}

INCLUDE_ASM("asm/nonmatchings/replay", Clear_demo_cut);

s32 demo_cut_sub(s32 arg0) {
    s32 var_v0 = 0;
    s8 temp_a2 = Sys->unk_03B[0xC8];

    if ((temp_a2 & 1) && (M2C_FIELD(player_work->lever_src, u16 *, 4) & (arg0 & 0xFFFF))) {
        var_v0 = 1;
    }

    if ((temp_a2 & 2) && (M2C_FIELD(player_work[1].lever_src, u16 *, 4) & (arg0 & 0xFFFF))) {
        var_v0 = 1;
    }

    return var_v0;
}

s32 Replay_demo_cut(void);
s32 Replay_demo_cut(void) {
    s32 var_v0;
    s8 temp_a0;

    temp_a0 = Sys->unk_000[0x2D];
    var_v0 = 0;
    if ((temp_a0 & 1) && (M2C_FIELD(player_work->lever_src, u16 *, 4) & 0x8770)) {
        var_v0 = 1;
    }
    if ((temp_a0 & 2) && (M2C_FIELD(player_work[1].lever_src, u16 *, 4) & 0x8770)) {
        var_v0 = 1;
    }
    return var_v0;
}

void pl_screen_ck(void) {

}

INCLUDE_ASM("asm/nonmatchings/replay", screen_in_ck);

INCLUDE_ASM("asm/nonmatchings/replay", screen_lr_ck);

INCLUDE_ASM("asm/nonmatchings/replay", Meltw);

INCLUDE_ASM("asm/nonmatchings/replay", Replay_status);

void Replay_stop(void) {
    Sys->unk_03B[0x12] = 0;
}

void Replay_common_init(void) {
    Csw[0] = 0;
    Csw[10] = 0;
}

INCLUDE_ASM("asm/nonmatchings/replay", Replay_record);

INCLUDE_ASM("asm/nonmatchings/replay", Replay_record_sub);

INCLUDE_ASM("asm/nonmatchings/replay", Replay_record_main);

INCLUDE_ASM("asm/nonmatchings/replay", Replay_record_net);

INCLUDE_ASM("asm/nonmatchings/replay", Replay_record_pause);

void Replay_record_continue(void) {
    Sys->unk_03B[0x12] = 2;
}

extern s8 ReplayWork[];
M2C_UNK Replay_record_pause();
void Replay_record_stop();
void Replay_record_stop(void) {
    if (Sys->unk_03B[0x12] != 0) {
        Replay_record_pause();
        Sys->unk_03B[0x12] = 0;
        ReplayWork[0x12] = (s8) Sys->unk_03B[0xD6];
        ReplayWork[0x12d] = (s8) (Sys->unk_03B[0xD6] + 0x30);
    }
}

INCLUDE_ASM("asm/nonmatchings/replay", Replay_play_start);

INCLUDE_ASM("asm/nonmatchings/replay", Replay_play_set);

INCLUDE_ASM("asm/nonmatchings/replay", Replay_play_sub);

INCLUDE_ASM("asm/nonmatchings/replay", Replay_play_main);

INCLUDE_ASM("asm/nonmatchings/replay", Replay_play_pause);

void Replay_play_continue(void) {
    Sys->unk_03B[0x12] = 1;
}
