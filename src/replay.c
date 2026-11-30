#include "common.h"
#include "plw.h"
#include "m2c.h"
typedef union { s8 a[0x1000]; u8 b[0x1000]; u16 h[0x800]; s32 w[0x400]; struct { s8 p16_s8[0x16]; s8 f16_s8; u8 f17_u8; }; struct { s8 p122_u8[0x122]; u8 f122_u8; }; struct { s8 p2C_u16[0x2C]; u16 f2C_u16; u16 f2E_u16; }; struct { s8 p30_u16[0x30]; u16 f30_u16; }; struct { s8 p1F2_s8[0x1F2]; s8 f1F2_s8; }; struct { s8 p1F3_s8[0x1F3]; s8 f1F3_s8; }; } ReplayWork_W;
extern ReplayWork_W ReplayWork;
extern s16 Csw[];
static void Replay_common_init();
void pl_screen_ck();
s32 Start_demo_cut();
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
s32 Game_demo_cut();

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
s32 Replay_play_main(s8 arg0, SYS *arg1);
static s32 Replay_record_main(s8 arg0, SYS *arg1);
s32 TrainingControll(s8, SYS *);
static s32 sw_data_conv_sub(s32 id);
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

static s32 sw_data_conv_sub(s32 id) {
    extern CS_OPTION_WORK CS_Option_Work;
    extern s16 init_key_tbl[8];
    extern u16 key_data_buf[2][8];
    extern u16 key_data_tbl[13];
    s32 i;
    u16 sw;
    u16 key;
    u16 *cfg;

    sw = Psw[id * 10];
    i = 0;
    do {
        key_data_buf[id][i] = sw & init_key_tbl[i];
        i++;
    } while (i < 8);
    Psw[id * 10] = sw;
    cfg = (u16 *)((u8 *)&CS_Option_Work + id * 16 + 0x20);
    key = 0;
    i = 0;
    do {
        if (key_data_buf[id][i]) {
            key |= key_data_tbl[*cfg];
        }
        i++;
        cfg++;
    } while (i < 8);
    sw = Psw[id * 10];
    if (sw & 0x4000) {
        key |= 0x8010;
    }
    Csw[id * 10 + 1] = *(u16 *)&Csw[id * 10];
    Csw[id * 10] = (s16)key | (sw & 0x800F);
    Csw[id * 10 + 2] = ~Csw[id * 10 + 1] & Csw[id * 10];
    Csw[id * 10 + 3] = Csw[id * 10 + 1] & ~Csw[id * 10];
}

s32 Start_demo_cut(void) {
    return demo_cut_sub(0x8000);
}

s32 Game_demo_cut(void) {
    return demo_cut_sub(0x8770);
}

s32 Clear_demo_cut(void);
s32 Clear_demo_cut(void) {
    s32 var_v0;
    s8 temp_a0;

    var_v0 = 0;
    if (Sys->unk_03B[0xC8] != 0) {
        return Game_demo_cut();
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

void *memset(void *, s32, u32);
extern s16 replay_key_timer[4];
extern s8 stage_type;
extern u8 replay_start_flag;
extern CS_OPTION_WORK CS_Option_Work;
extern u8 NET_EDITCOL_WORK[];
extern s8 USER_PL_ID;
extern u8 PlayerName[];
extern u8 *CS_net_vsconf;
extern u8 EditColor[];
extern u8 GAM_PATCH_AREA[];
extern char VS_USER_HANDLE[];
extern char USER_HANDLE[];
extern char VS_USER_ID[8];
extern char USER_ID[8];
extern u16 VS_USER_RANK;
extern u8 USER_RANK;
extern u8 CS_Groove_Work[];
extern char anon_557[];
extern char anon_558[];
extern char anon_559[];
extern char anon_560[];
extern char anon_561[];
extern s8 rankstr__327[];
extern u8 serial_id[];
extern char *up_name[];
void flMISCGetDate(void *);
void flMISCGetSerialID(void *);
void Replay_record(void);
void Replay_record(void) {
    s32 i;
    s32 j;
    s32 c;
    u8 *g0;
    u8 *g1;
    s8 mode;
    u8 v;
    s32 pl;
    SYS *sys;
    s8 *mp;

    flMISCGetDate(&ReplayWork);
    sys = Sys;
    replay_rec_ptr[0] = 0;
    replay_key_timer[0] = 0;
    replay_rec_ptr[1] = 0;
    replay_key_timer[1] = 0;
    ReplayWork.a[8] = sys->unk_03B[0x13];
    ReplayWork.a[0x15] = 0;
    mp = &sys->unk_03B[0xB];
    if (*mp == 5) {
        ReplayWork.a[0x15] = sys->unk_03B[0xC8];
    } else {
        if (CS_Option_Work.unk_40[2] == 0) {
            ReplayWork.a[0x15] |= 1;
        }
        if (CS_Option_Work.unk_40[3] == 0) {
            ReplayWork.a[0x15] |= 2;
        }
    }
    ReplayWork.f30_u16 = (Krnd1 << 8) | Krnd0;
    ReplayWork.a[0x16] = sys->unk_03B[0x19];
    ReplayWork.a[0x1F2] = M2C_FIELD(sys, s8 *, 0x160);
    ReplayWork.a[0x1F3] = M2C_FIELD(sys, s8 *, 0x161);
    if (ReplayWork.a[0x15] != 3) {
        ReplayWork.b[8] |= 0x20;
        ReplayWork.a[0x1E0] = CS_Option_Work.unk_40[1] + 1;
    } else if (*mp == 5) {
        ReplayWork.b[8] |= 0x10;
        ReplayWork.a[0x1E0] = sys->unk_126[4];
    } else {
        ReplayWork.a[0x1E0] = CS_Option_Work.unk_40[1] + 1;
    }
    ReplayWork.a[0x14] = stage_type;
    ReplayWork.f2C_u16 = 0;
    ReplayWork.f2E_u16 = 0;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 3; j++) {
            ReplayWork.a[0xC + i * 3 + j] = player_work[i].unk_518[4 + j];
            ReplayWork.a[0x1A + i * 3 + j] = player_work[i].unk_518[8 + j];
            ReplayWork.a[0x26 + i * 3 + j] = player_work[i].unk_518[0x10 + j];
            ReplayWork.a[0x20 + i * 3 + j] = player_work[i].unk_518[0xC + j];
            if (Sys->unk_03B[0xB] == 5) {
                memcpy(ReplayWork.a + (i * 3 + j) * 0x20 + 0x32, NET_EDITCOL_WORK + (i * 3 + j) * 0x20, 0x20);
                if (i == USER_PL_ID) {
                    memcpy(ReplayWork.a + (i * 3 + j) * 8 + 0xF2, &PlayerName[player_work[i].unk_518[4 + j] * 8], 8);
                } else {
                    memcpy(ReplayWork.a + (i * 3 + j) * 8 + 0xF2, CS_net_vsconf + player_work[i].unk_518[4 + j] * 8 + 0x60, 8);
                }
            } else {
                memcpy(ReplayWork.a + (i * 3 + j) * 0x20 + 0x32, &EditColor[player_work[i].unk_518[4 + j] * 0x20], 0x20);
                memcpy(ReplayWork.a + (i * 3 + j) * 8 + 0xF2, &PlayerName[player_work[i].unk_518[4 + j] * 8], 8);
            }
        }
        ReplayWork.a[0xA + i] = player_work[i].unk_518[0x15];
        ReplayWork.a[0x18 + i] = player_work[i].unk_518[0x14];
    }
    ReplayWork.a[0x13] = ReplayWork.b[0x18] > 5 ? 6 : ReplayWork.b[0x18];
    ReplayWork.b[0x13] |= (u8)(ReplayWork.b[0x19] > 5 ? 0x60 : ReplayWork.b[0x19] << 4);
    ReplayWork.a[0x122] = Sys->unk_033[7];
    ReplayWork.a[0x17] = Sys->unk_033[10];
    ReplayWork.a[0x1DF] = Sys->unk_033[6];
    ReplayWork.a[0x123] = (M2C_FIELD(Sys, s8 *, 0x133) << 4) | M2C_FIELD(Sys, s8 *, 0x132);
    ReplayWork.a[0x124] = (M2C_FIELD(Sys, s8 *, 0x12F) << 4) | M2C_FIELD(Sys, s8 *, 0x12E);
    ReplayWork.a[0x125] = (M2C_FIELD(Sys, s8 *, 0x131) << 4) | M2C_FIELD(Sys, s8 *, 0x130);
    ReplayWork.a[0x126] = (M2C_FIELD(Sys, s8 *, 0x159) << 4) | M2C_FIELD(Sys, s8 *, 0x158);
    if (M2C_FIELD(Sys, s8 *, 0x13A) != 0) {
        ReplayWork.b[0x14] |= 0x80;
    }
    memcpy(&ReplayWork.a[0x1F4], GAM_PATCH_AREA, 0x200);
    mode = Sys->unk_03B[0xB];
    if (mode == 5 && USER_PL_ID != 0) {
        g0 = CS_net_vsconf + 0x200;
        if (player_work[0].unk_518[0x14] == 7) {
            g0 = CS_net_vsconf + 0x214;
        }
    } else {
        g0 = CS_Groove_Work;
        if (player_work[0].unk_518[0x14] == 7) {
            g0 = CS_Groove_Work + 0x14;
        }
    }
    if (mode == 5 && USER_PL_ID != 1) {
        g1 = CS_net_vsconf + 0x200;
        if (player_work[1].unk_518[0x14] == 7) {
            g1 = CS_net_vsconf + 0x214;
        }
    } else {
        g1 = CS_Groove_Work;
        if (player_work[1].unk_518[0x14] == 7) {
            g1 = CS_Groove_Work + 0x14;
        }
    }
    ReplayWork.a[0x1E1] = ((s8)g1[3] << 4) | (s8)g0[3];
    ReplayWork.a[0x1E2] = ((s8)g1[4] << 4) | (s8)g0[4];
    ReplayWork.a[0x1E4] = ((s8)g1[6] << 4) | (s8)g0[6];
    ReplayWork.a[0x1E3] = ((s8)g1[5] << 4) | (s8)g0[5];
    ReplayWork.a[0x1E5] = ((s8)g1[7] << 4) | (s8)g0[7];
    ReplayWork.a[0x1E6] = ((s8)g1[8] << 4) | (s8)g0[8];
    ReplayWork.a[0x1E7] = ((s8)g1[9] << 4) | (s8)g0[9];
    ReplayWork.a[0x1E8] = ((s8)g1[10] << 4) | (s8)g0[10];
    ReplayWork.a[0x1E9] = ((s8)g1[11] << 4) | (s8)g0[11];
    ReplayWork.a[0x1EA] = ((s8)g1[12] << 4) | (s8)g0[12];
    ReplayWork.a[0x1EB] = ((s8)g1[13] << 4) | (s8)g0[13];
    ReplayWork.a[0x1EC] = ((s8)g1[14] << 4) | (s8)g0[14];
    ReplayWork.a[0x1ED] = ((s8)g1[15] << 4) | (s8)g0[15];
    ReplayWork.a[0x1EE] = ((s8)g1[16] << 4) | (s8)g0[16];
    ReplayWork.a[0x1EF] = ((s8)g1[17] << 4) | (s8)g0[17];
    ReplayWork.a[0x1F0] = ((s8)g1[18] << 4) | (s8)g0[18];
    ReplayWork.a[0x1F1] = ((s8)g1[19] << 4) | (s8)g0[19];
    memset(&ReplayWork.a[0x412], 0, 0x3564);
    ReplayWork.a[9] = 1;
    ReplayWork.w[0x397C / 4] = 0;
    Replay_common_init();
    replay_start_flag = 1;
    strcpy(&ReplayWork.a[0x127], anon_557);
    v = ReplayWork.b[8];
    pl = ((v >> 4) & 1) ? USER_PL_ID : 0;
    sprintf(&ReplayWork.a[0x12B], anon_558, (v & 0xF) + 0x30, (v >> 4) + 0x30, 0x30, pl + 0x30);
    sprintf(&ReplayWork.a[0x12F], anon_559, ReplayWork.h[0], ReplayWork.b[2], ReplayWork.b[3], ReplayWork.b[4], ReplayWork.b[5], ReplayWork.b[6]);
    sprintf(&ReplayWork.a[0x13D], anon_561, up_name[ReplayWork.b[0xC]],
            ((s8)ReplayWork.b[0xD] != -1) ? up_name[ReplayWork.b[0xD]] : anon_560,
            ((s8)ReplayWork.b[0xE] != -1) ? up_name[ReplayWork.b[0xE]] : anon_560,
            ReplayWork.b[0x18] + 0x30,
            (ReplayWork.b[0x26] > 3) ? 0x58 : ReplayWork.b[0x26] + 0x30,
            (ReplayWork.b[0x27] > 3) ? 0x58 : ReplayWork.b[0x27] + 0x30,
            (ReplayWork.b[0x28] > 3) ? 0x58 : ReplayWork.b[0x28] + 0x30);
    memset(&ReplayWork.a[0x14A], 0, 0x18);
    if (Sys->unk_03B[0xB] == 5) {
        for (j = 0; j < 3; j++) {
            c = player_work[0].unk_518[4 + j];
            if (c >= 0) {
                if (USER_PL_ID == 0) {
                    memcpy(&ReplayWork.a[0x127] + (j * 8 + 0x23), &PlayerName[c * 8], 8);
                } else {
                    memcpy(&ReplayWork.a[0x127] + (j * 8 + 0x23), CS_net_vsconf + c * 8 + 0x60, 8);
                }
            }
        }
    } else {
        for (j = 0; j < 3; j++) {
            c = player_work[0].unk_518[4 + j];
            if (c >= 0) {
                memcpy(&ReplayWork.a[0x127] + (j * 8 + 0x23), &PlayerName[c * 8], 8);
            }
        }
    }
    { s32 k; for (k = 0; k < 0x18; k++) {
        ReplayWork.a[0x14A + k] += 0x20;
    } }
    strncpy(&ReplayWork.a[0x162], USER_PL_ID ? VS_USER_HANDLE : USER_HANDLE, 0x12);
    strncpy(&ReplayWork.a[0x174], USER_PL_ID ? VS_USER_ID : USER_ID, 8);
    ReplayWork.a[0x17C] = USER_PL_ID ? rankstr__327[VS_USER_RANK] : rankstr__327[USER_RANK];
    sprintf(&ReplayWork.a[0x17D], anon_561, up_name[ReplayWork.b[0xF]],
            ((s8)ReplayWork.b[0x10] != -1) ? up_name[ReplayWork.b[0x10]] : anon_560,
            ((s8)ReplayWork.b[0x11] != -1) ? up_name[ReplayWork.b[0x11]] : anon_560,
            ReplayWork.b[0x19] + 0x30,
            (ReplayWork.b[0x29] > 3) ? 0x58 : ReplayWork.b[0x29] + 0x30,
            (ReplayWork.b[0x2A] > 3) ? 0x58 : ReplayWork.b[0x2A] + 0x30,
            (ReplayWork.b[0x2B] > 3) ? 0x58 : ReplayWork.b[0x2B] + 0x30);
    memset(&ReplayWork.a[0x18A], 0, 0x18);
    if (Sys->unk_03B[0xB] == 5) {
        for (j = 0; j < 3; j++) {
            c = player_work[1].unk_518[4 + j];
            if (c >= 0) {
                if (USER_PL_ID == 1) {
                    memcpy(&ReplayWork.a[0x127] + (j * 8 + 0x63), &PlayerName[c * 8], 8);
                } else {
                    memcpy(&ReplayWork.a[0x127] + (j * 8 + 0x63), CS_net_vsconf + c * 8 + 0x60, 8);
                }
            }
        }
    } else {
        for (j = 0; j < 3; j++) {
            c = player_work[1].unk_518[4 + j];
            if (c >= 0) {
                memcpy(&ReplayWork.a[0x127] + (j * 8 + 0x63), &PlayerName[c * 8], 8);
            }
        }
    }
    { s32 k; for (k = 0; k < 0x18; k++) {
        ReplayWork.a[0x18A + k] += 0x20;
    } }
    strncpy(&ReplayWork.a[0x1A2], USER_PL_ID ? USER_HANDLE : VS_USER_HANDLE, 0x12);
    strncpy(&ReplayWork.a[0x1B4], USER_PL_ID ? USER_ID : VS_USER_ID, 8);
    ReplayWork.a[0x1BC] = USER_PL_ID ? rankstr__327[USER_RANK] : rankstr__327[VS_USER_RANK];
    flMISCGetSerialID(serial_id);
    memcpy(&ReplayWork.a[0x1D7], serial_id, 8);
    Sys->unk_03B[0x12] = 2;
}

extern s16 NetCsw[];extern s16 replay_key_timer[4];
static void Replay_record_sub(s32 id, s32 net);
static void Replay_record_sub(s32 id, s32 net) {
    u16 *p;
    u16 sw;
    u32 *ptr;
    u16 t;
    u32 n;
    u16 key;
    s32 v;
    u16 *q;
    s32 n2;
    s32 off;

    if (player_work[id].unk_549 != 0) {
        return;
    }
    if (net != 0) {
        p = (u16 *)&NetCsw[id * 10];
    } else {
        p = (u16 *)&Csw[id * 10];
    }
    sw = p[1];
    key = 0;
    if (sw & 1) {
        key |= 0x8000;
    }
    if (sw & 2) {
        key |= 0x4000;
    }
    if (sw & 4) {
        key |= 0x1000;
    }
    if (sw & 8) {
        key |= 0x2000;
    }
    if (sw & 0x100) {
        key |= 0x800;
    }
    if (sw & 0x200) {
        key |= 0x400;
    }
    if (sw & 0x400) {
        key |= 0x200;
    }
    if (sw & 0x10) {
        key |= 0x100;
    }
    if (sw & 0x20) {
        key |= 0x80;
    }
    if (sw & 0x40) {
        key |= 0x40;
    }
    if (sw & 0x8000) {
        key |= 0x20;
    }
    ptr = &replay_rec_ptr[id];
    n = *ptr;
    off = id * 0x1AB2;
    n2 = n * 2;
    q = (u16 *)(n2 + ((s32)(ReplayWork.a + 0x412) + off));
    *q = key;
    t = replay_key_timer[id];
    if (t != 0) {
        v = t & 0xFFFF;
        if (v > 15) {
            *q |= 0x10;
            *(u16 *)(n2 + ((s32)(ReplayWork.a + 0x414) + off)) = t;
            *ptr += 2;
        } else {
            *q |= v & 0xF;
            *ptr += 1;
        }
        replay_key_timer[id] = 0;
    } else {
        *ptr += 1;
    }
    (&ReplayWork.f2C_u16)[id] = *ptr;
}

static s32 Replay_record_main(s8 arg0, SYS *arg1) {
    extern u8 replay_start_flag;
    s32 i;
    u32 *rp;
    u16 *sw;
    u16 *kt;
    s32 t;

    if (Sys->unk_03B[0xB] != 5) {
        if (replay_start_flag != 0) {
            replay_start_flag = 0;
        } else {
            rp = replay_rec_ptr;
            sw = (u16 *)Csw;
            kt = (u16 *)replay_key_timer;
            i = 0;
            do {
                if (*rp < 0xD58U) {
                    if (sw[1] != sw[0] || (t = *kt) >= 0xFFFF) {
                        Replay_record_sub(i, 0);
                    } else {
                        *kt = t + 1;
                    }
                }
                i++;
                rp++;
                sw += 10;
                kt++;
            } while (i < 2);
        }
    }
}

extern u8 replay_start_flag;
void Replay_record_net(void);
void Replay_record_net(void) {
    s32 i;
    u32 t;

    if (replay_start_flag != 0) {
        replay_start_flag = 0;
        return;
    }
    for (i = 0; i < 2; i++) {
        if (replay_rec_ptr[i] < 0xD58U) {
            if ((u16)NetCsw[i * 10 + 1] != (u16)NetCsw[i * 10] || (s32)(t = (u16)replay_key_timer[i]) >= 0xFFFF) {
                Replay_record_sub(i, 1);
            } else {
                replay_key_timer[i] = t + 1;
            }
        }
    }
}

void Replay_record_pause(void);
void Replay_record_pause(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        if (replay_rec_ptr[i] < 0xD58U) {
            if (Sys->unk_03B[0xB] == 5) {
                Replay_record_sub(i, 1);
            } else {
                Replay_record_sub(i, 0);
            }
        }
    }
    Sys->unk_03B[0x12] = 3;
}

void Replay_record_continue(void) {
    Sys->unk_03B[0x12] = 2;
}

extern ReplayWork_W ReplayWork;
void Replay_record_pause(void);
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

extern s8 stage_type;
s32 player_face_type_check(s32, s32);
void Replay_play_set(void);
void Replay_play_set(void) {
    s32 i;
    s32 j;
    PLW *wk;
    u8 *rw;
    u8 *rw3;
    u8 *src;
    u8 *dst;

    replay_ply_ptr[0] = 0;
    replay_key_timer[0] = 0;
    replay_prev_key[0] = 0;
    replay_ply_ptr[1] = 0;
    replay_key_timer[1] = 0;
    replay_prev_key[1] = 0;
    M2C_FIELD(Sys, s8 *, 0x4E) = ReplayWork.a[8] & 0xF;
    M2C_FIELD(Sys, s8 *, 0x12A) = 0;
    if (M2C_FIELD(Sys, s8 *, 0x4E) == 1) {
        M2C_FIELD(Sys, s8 *, 0x12A) = ReplayWork.a[0x1E0];
        M2C_FIELD(Sys, s8 *, 0x12B) = 1;
    }
    if (M2C_FIELD(Sys, s8 *, 0x4E) == 2) {
        M2C_FIELD(Sys, s8 *, 0x12A) = 0;
        M2C_FIELD(Sys, s8 *, 0x12B) = 3;
    }
    stage_type = ReplayWork.a[0x14] & 0x7F;
    M2C_FIELD(Sys, s8 *, 0x103) = ReplayWork.a[0x15];
    M2C_FIELD(Sys, s8 *, 0x39) = ReplayWork.a[0x1DF];
    M2C_FIELD(Sys, u8 *, 0x3A) = ReplayWork.f122_u8;
    M2C_FIELD(Sys, u8 *, 0x3D) = ReplayWork.f17_u8;
    M2C_FIELD(Sys, s8 *, 0x13A) = ((u8)ReplayWork.a[0x14] >> 7) & 1;
    M2C_FIELD(Sys, s8 *, 0x132) = ReplayWork.a[0x123] & 0xF;
    M2C_FIELD(Sys, s8 *, 0x133) = (u8)ReplayWork.a[0x123] >> 4;
    M2C_FIELD(Sys, s8 *, 0x12E) = ReplayWork.a[0x124] & 0xF;
    M2C_FIELD(Sys, s8 *, 0x12F) = (u8)ReplayWork.a[0x124] >> 4;
    M2C_FIELD(Sys, s8 *, 0x130) = ReplayWork.a[0x125] & 0xF;
    M2C_FIELD(Sys, s8 *, 0x131) = (u8)ReplayWork.a[0x125] >> 4;
    M2C_FIELD(Sys, s8 *, 0x158) = ReplayWork.a[0x126] & 0xF;
    M2C_FIELD(Sys, s8 *, 0x159) = (u8)ReplayWork.a[0x126] >> 4;
    M2C_FIELD(Sys, s16 *, 0x1D4) = ((u8)ReplayWork.a[0x1E2] & 0xF)
        | (((u8)ReplayWork.a[0x1E3] & 0xF) << 1)
        | (((u8)ReplayWork.a[0x1E4] & 0xF) << 2)
        | (((u8)ReplayWork.a[0x1E5] & 0xF) << 3)
        | (((u8)ReplayWork.a[0x1E6] & 0xF) << 4)
        | (((u8)ReplayWork.a[0x1E7] & 0xF) << 5)
        | (((u8)ReplayWork.a[0x1E8] & 0xF) << 6)
        | (((u8)ReplayWork.a[0x1E9] & 0xF) << 7)
        | (((u8)ReplayWork.a[0x1EA] & 0xF) << 8)
        | (((u8)ReplayWork.a[0x1EB] & 0xF) << 9)
        | (((u8)ReplayWork.a[0x1EC] & 0xF) << 10)
        | (((u8)ReplayWork.a[0x1ED] & 0xF) << 11)
        | (((u8)ReplayWork.a[0x1EE] & 0xF) << 12)
        | (((u8)ReplayWork.a[0x1EF] & 0xF) << 13)
        | (((u8)ReplayWork.a[0x1F0] & 0xF) << 14)
        | (((u8)ReplayWork.a[0x1F1] & 0xF) << 15);
    M2C_FIELD(Sys, s8 *, 0x1DC) = ReplayWork.a[0x1E1] & 0xF;
    M2C_FIELD(Sys, s16 *, 0x1D8) = ((u8)ReplayWork.a[0x1E2] >> 4)
        | (((u8)ReplayWork.a[0x1E3] >> 4) << 1)
        | (((u8)ReplayWork.a[0x1E4] >> 4) << 2)
        | (((u8)ReplayWork.a[0x1E5] >> 4) << 3)
        | (((u8)ReplayWork.a[0x1E6] >> 4) << 4)
        | (((u8)ReplayWork.a[0x1E7] >> 4) << 5)
        | (((u8)ReplayWork.a[0x1E8] >> 4) << 6)
        | (((u8)ReplayWork.a[0x1E9] >> 4) << 7)
        | (((u8)ReplayWork.a[0x1EA] >> 4) << 8)
        | (((u8)ReplayWork.a[0x1EB] >> 4) << 9)
        | (((u8)ReplayWork.a[0x1EC] >> 4) << 10)
        | (((u8)ReplayWork.a[0x1ED] >> 4) << 11)
        | (((u8)ReplayWork.a[0x1EE] >> 4) << 12)
        | (((u8)ReplayWork.a[0x1EF] >> 4) << 13)
        | (((u8)ReplayWork.a[0x1F0] >> 4) << 14)
        | (((u8)ReplayWork.a[0x1F1] >> 4) << 15);
    M2C_FIELD(Sys, s8 *, 0x1DE) = (u8)ReplayWork.a[0x1E1] >> 4;
    for (i = 0; i < 2; i++) {
        ((s16 *)Sys)[i * 2 + 0xEB] = ((s16 *)Sys)[i * 2 + 0xEA];
        ((s8 *)Sys + 0x1DD)[i * 2] = ((s8 *)Sys + 0x1DC)[i * 2];
    }
    wk = player_work;
    rw = (u8 *)&ReplayWork;
    rw3 = (u8 *)&ReplayWork;
    for (i = 0; i < 2; i++) {
        memset(wk, 0, 0x5D0);
        wk->unk_518[0x15] = rw[0xA];
        wk->unk_518[0x14] = rw[0x18];
        wk->unk_518[0x25] = player_face_type_check(wk->unk_548, wk->unk_518[0x14]);
        wk->unk_518[0x17] = stage_type;
        for (j = 0, src = rw3, dst = (u8 *)wk; j < 3; j++, src++, dst++) {
            dst[0x51C] = src[0xC];
            dst[0x520] = src[0x1A];
            dst[0x528] = src[0x26];
            dst[0x524] = src[0x20];
        }
        wk++;
        rw++;
        rw3 += 3;
    }
    M2C_FIELD(Sys, s8 *, 0x4D) = 3;
}

static void Replay_play_sub(s32 id);
static void Replay_play_sub(s32 id) {
    u32 n;
    u16 v;
    u32 key;

    if (player_work[id].unk_549 != 0) {
        return;
    }
    ((u16 *)&replay_Psw[1])[id * 6] = ((u16 *)replay_Psw)[id * 6];
    n = replay_ply_ptr[id];
    if ((&ReplayWork.f2C_u16)[id] < n) {
        ((u16 *)replay_Psw)[id * 6] = 0;
    } else if (((u16 *)replay_key_timer)[id] == 0) {
        key = 0;
        v = *(u16 *)(n * 2 + ((s32)(ReplayWork.a + 0x412) + id * 0x1AB2));
        if (v & 0x8000) {
            key |= 1;
        }
        if (v & 0x4000) {
            key |= 2;
        }
        if (v & 0x1000) {
            key |= 4;
        }
        if (v & 0x2000) {
            key |= 8;
        }
        if (v & 0x800) {
            key |= 0x100;
        }
        if (v & 0x400) {
            key |= 0x200;
        }
        if (v & 0x200) {
            key |= 0x400;
        }
        if (v & 0x100) {
            key |= 0x10;
        }
        if (v & 0x80) {
            key |= 0x20;
        }
        if (v & 0x40) {
            key |= 0x40;
        }
        if (v & 0x20) {
            key |= 0x8000;
        }
        replay_prev_key[id] = key;
        ((u16 *)replay_Psw)[id * 6] = key;
        if (v & 0x10) {
            { s32 q = (s32)(ReplayWork.a + 0x414) + id * 0x1AB2; ((u16 *)replay_key_timer)[id] = *(u16 *)((u8 *)(n * 2) + q); }
            replay_ply_ptr[id] += 2;
        } else {
            ((u16 *)replay_key_timer)[id] = v & 0xF;
            replay_ply_ptr[id] += 1;
        }
    } else {
        ((u16 *)replay_key_timer)[id] -= 1;
        ((u16 *)replay_Psw)[id * 6] = ((u16 *)replay_prev_key)[id];
    }
    ((s16 *)&replay_Psw[2])[id * 6] = ~((s16 *)&replay_Psw[1])[id * 6] & ((s16 *)replay_Psw)[id * 6];
    ((s16 *)&replay_Psw[4])[id * 6] = ((s16 *)&replay_Psw[1])[id * 6] & ~((s16 *)replay_Psw)[id * 6];
    ((u16 *)Csw)[id * 10] = ((u16 *)replay_Psw)[id * 6];
    ((u16 *)&Csw[1])[id * 10] = ((u16 *)&replay_Psw[1])[id * 6];
    ((u16 *)&Csw[2])[id * 10] = ((u16 *)&replay_Psw[2])[id * 6];
    ((u16 *)&Csw[3])[id * 10] = ((u16 *)&replay_Psw[4])[id * 6];
}

s32 Replay_play_main(s8 arg0, SYS *arg1) {
    s32 i;

    for (i = 0; i < 2; i++) {
        Replay_play_sub(i);
    }
}

void Replay_play_pause(void);
void Replay_play_pause(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        Replay_play_sub(i);
    }
    Sys->unk_03B[0x12] = 3;
}

void Replay_play_continue(void) {
    Sys->unk_03B[0x12] = 1;
}
