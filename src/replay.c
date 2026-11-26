#include "common.h"
#include "plw.h"
#include "m2c.h"
typedef union { s8 a[0x1000]; struct { s8 p16_s8[0x16]; s8 f16_s8; u8 f17_u8; }; struct { s8 p122_u8[0x122]; u8 f122_u8; }; struct { s8 p2C_u16[0x2C]; u16 f2C_u16; u16 f2E_u16; }; struct { s8 p30_u16[0x30]; u16 f30_u16; }; struct { s8 p1F2_s8[0x1F2]; s8 f1F2_s8; }; struct { s8 p1F3_s8[0x1F3]; s8 f1F3_s8; }; } ReplayWork_W;
extern ReplayWork_W ReplayWork;
extern s16 Csw[];
static void Replay_common_init();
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
static s32 demo_cut_sub(s32 arg0);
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

extern u16 Psw[];
s32 Replay_play_main(s8, SYS *);
s32 Replay_record_main(s8, SYS *);
s32 TrainingControll(s8, SYS *);
s32 sw_data_conv_sub(M2C_UNK);
s32 sw_set(void);
s32 sw_set(void) {
    s32 var_v0;
    s8 temp_a0;
    s8 temp_a0_2;

    *(&player_work[0].lever_src - 1) = Psw;
    *(&player_work[1].lever_src - 1) = Psw + 0xA;
    sw_data_conv_sub(0);
    var_v0 = sw_data_conv_sub(1);
    player_work[0].lever_src = (u16 *) Csw;
    player_work[1].lever_src = (u16 *) (Csw + 0xA);
    temp_a0_2 = Sys->unk_03B[0xB];
    if (temp_a0_2 == 3) {
        return TrainingControll(temp_a0_2, Sys);
    }
    temp_a0 = Sys->unk_03B[0x12];
    if (temp_a0 == 2) {
        return Replay_record_main(temp_a0, Sys);
    }
    if ((temp_a0 == 1) && !((u8)ReplayWork.a[8] & 0x10)) {
        var_v0 = Replay_play_main(temp_a0, Sys);
    }
    return var_v0;
}

INCLUDE_ASM("asm/nonmatchings/replay", sw_data_conv_sub);

void Start_demo_cut(void) {
    demo_cut_sub(0x8000);
}

void Game_demo_cut(void) {
    demo_cut_sub(0x8770);
}

s32 Clear_demo_cut(void);
s32 Clear_demo_cut(void) {
    s32 var_v0;
    s8 temp_a0;

    var_v0 = 0;
    if (Sys->unk_03B[0xC8] != 0) {
        Game_demo_cut();
        return;
    }
    temp_a0 = Sys->unk_000[0x2C];
    if ((temp_a0 & 1) && (M2C_FIELD(*(&player_work[0].lever_src - 1), u16 *, 4) & 0x8770)) {
        var_v0 = 1;
    }
    if ((temp_a0 & 2) && (M2C_FIELD(*(&player_work[1].lever_src - 1), u16 *, 4) & 0x8770)) {
        var_v0 = 1;
    }
    return var_v0;
}

static s32 demo_cut_sub(s32 arg0) {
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

extern s16 scroll_work[];
s32 screen_in_ck(void *arg0);
s32 screen_in_ck(void *arg0)
{
  s16 temp_a1;
  s16 temp_a1_2;
  s16 sx;
  s16 sy;
  sx = scroll_work[0x3];
  temp_a1_2 = *((s16 *) (((s8 *) arg0) + 0x3E));
  if ((sx + scroll_work[0x1a]) > (temp_a1_2 + (*((u8 *) (((s8 *) arg0) + 0xAA)))))
  {
    return 0;
  }
  if ((sx + scroll_work[0x1b]) < (temp_a1_2 - (*((u8 *) (((s8 *) arg0) + 0xAB)))))
  {
    return 0;
  }
  sy = scroll_work[0x5];
  temp_a1 = *((s16 *) (((s8 *) arg0) + 0x42));
  if (((sy + 0xE0) + scroll_work[0x1c]) < (temp_a1 + (*((u8 *) (((s8 *) arg0) + 0xA8)))))
  {
    return 0;
  }
  return ((*((s16 *) (((s8 *) arg0) + 0x42))) - (*((u8 *) (((s8 *) arg0) + 0xA9)))) >= (sy + scroll_work[0x1d]);
}

extern s16 scroll_work[];
s32 screen_lr_ck(PLW *arg0);
s32 screen_lr_ck(PLW *arg0)
{
  s16 sw3;
  s16 px;
  s32 right;
  sw3 = scroll_work[0x3];
  px = arg0->pos_x;
  right = sw3;
  right = right + scroll_work[0x1a];
  if ((px + ((s16) (*((u8 *) (&arg0->unk_0A8[2]))))) < right)
  {
    return 0;
  }
  return (sw3 + scroll_work[0x1b]) >= (px - ((s16) (*((u8 *) (&arg0->unk_0A8[3])))));
}

void Meltw(u16 *arg0, u16 *arg1);
void Meltw(u16 *arg0, u16 *arg1) {
    s64 flags;
    s64 mask = 0;
    u64 v1;
    u64 cnt;
    u16 *src = arg0;
    u16 *dst = arg1;
    u16 *back;

    for (;;) {
        if (mask == 0) {
            flags = (s16) *src;
            mask = 0x8000;
            src++;
        }
        v1 = flags & mask;

        if (v1 != 0) {
            v1 = *src++;
            cnt = v1 >> 11;
            if (cnt != 0) {
                v1 &= 0x7FF;
            } else {
                cnt = *src++;
            }

            if (v1 == 0) {
                if (cnt == 0) {
                    return;
                }
                do {
                    *dst++ = 0;
                    cnt--;
                } while (cnt != 0);
            } else {
                back = dst - (s32)v1;
                do {
                    *dst++ = *back++;
                    cnt--;
                } while (cnt != 0);
            }
        } else {
            *dst++ = *src++;
        }

        mask >>= 1;
    }
}

extern u32 replay_ply_ptr[2];
extern u32 replay_rec_ptr[2];
s32 Replay_status(void);
s32 Replay_status(void) {
    s8 t = Sys->unk_03B[0x12];
    if (t == 2) {
        if (replay_rec_ptr[0] >= 0xD58U || replay_rec_ptr[1] >= 0xD58U) return -1;
        return 0;
    }
    if (t == 1) {
        if (replay_ply_ptr[0] > ReplayWork.f2C_u16 || replay_ply_ptr[1] > ReplayWork.f2E_u16) return -1;
        return 0;
    }
    return 0;
}

void Replay_stop(void) {
    Sys->unk_03B[0x12] = 0;
}

static void Replay_common_init(void) {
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

extern ReplayWork_W ReplayWork;
M2C_UNK Replay_record_pause();
void Replay_record_stop();
void Replay_record_stop(void) {
    if (Sys->unk_03B[0x12] != 0) {
        Replay_record_pause();
        Sys->unk_03B[0x12] = 0;
        ReplayWork.a[0x12] = (s8) Sys->unk_03B[0xD6];
        ReplayWork.a[0x12d] = (s8) (Sys->unk_03B[0xD6] + 0x30);
    }
}

M2C_UNK nando_init(s32);
extern s16 replay_Psw[];
extern s16 replay_key_timer[4];
extern u32 replay_ply_ptr[2];
extern s16 replay_prev_key[4];
extern u8 replay_start_flag;
void Replay_play_start(void);
void Replay_play_start(void) {
    s32 temp_a0;

    Sys->unk_03B[0x12] = 1;
    replay_ply_ptr[0] = 0;
    replay_key_timer[0] = 0;
    replay_prev_key[0] = 0;
    replay_ply_ptr[1] = 0;
    replay_key_timer[1] = 0;
    replay_prev_key[1] = 0;
    Replay_common_init();
    replay_Psw[0] = 0;
    replay_Psw[6] = 0;
    Krnd0 = (s8) ReplayWork.f30_u16;
    temp_a0 = (s32) ReplayWork.f30_u16 >> 8;
    Krnd1 = (s8) temp_a0;
    Sys->unk_03B[0x19] = ReplayWork.f16_s8;
    nando_init(temp_a0);
    M2C_FIELD(Sys, s8 *, 0x160) = (s8) ReplayWork.f1F2_s8;
    M2C_FIELD(Sys, s8 *, 0x161) = (s8) ReplayWork.f1F3_s8;
    replay_start_flag = 1;
}

INCLUDE_ASM("asm/nonmatchings/replay", Replay_play_set);

INCLUDE_ASM("asm/nonmatchings/replay", Replay_play_sub);

INCLUDE_ASM("asm/nonmatchings/replay", Replay_play_main);

INCLUDE_ASM("asm/nonmatchings/replay", Replay_play_pause);

void Replay_play_continue(void) {
    Sys->unk_03B[0x12] = 1;
}
