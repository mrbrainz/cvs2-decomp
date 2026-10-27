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
M2C_UNK demo_cut_sub(M2C_UNK);
void Game_demo_cut();

extern u8 Krnd0;
extern u8 Krnd1;
void RndInit(void);
void RndInit(void) {
    Krnd0 = 1;
    Krnd1 = 0xC3;
}

INCLUDE_ASM("asm/nonmatchings/replay", Rnd);

INCLUDE_ASM("asm/nonmatchings/replay", sw_set);

INCLUDE_ASM("asm/nonmatchings/replay", sw_data_conv_sub);

void Start_demo_cut(void) {
    demo_cut_sub(0x8000);
}

void Game_demo_cut(void) {
    demo_cut_sub(0x8770);
}

INCLUDE_ASM("asm/nonmatchings/replay", Clear_demo_cut);

INCLUDE_ASM("asm/nonmatchings/replay", demo_cut_sub);

INCLUDE_ASM("asm/nonmatchings/replay", Replay_demo_cut);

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
