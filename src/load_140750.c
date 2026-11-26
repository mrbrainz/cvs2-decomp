#include "common.h"
#include "plw.h"
#include "m2c.h"
extern union { u8 v_u8[0x220 / 1]; s32 w[0x220 / 4]; } load_adrs_tbl;

void poladrs_change(void *arg0, void *arg1);
void poladrs_change(void *arg0, void *arg1) {
    s32 temp_a2;
    s32 temp_a3;
    u8 *var_a1;

    var_a1 = arg1;
    temp_a3 = (s32) arg1;
    temp_a2 = (s32) ((u8 *)arg0 - (M2C_FIELD(arg0, s32 *, 8) - 0x20));
    M2C_FIELD(arg0, s32 *, 0) = (s32) (M2C_FIELD(arg0, s32 *, 0) + temp_a2);
    M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) + temp_a2);
    M2C_FIELD(arg0, s32 *, 8) = (s32) (M2C_FIELD(arg0, s32 *, 8) + temp_a2);
    goto loop_check;
loop_body:
    M2C_FIELD(var_a1, s32 *, 8) = (s32) (M2C_FIELD(var_a1, s32 *, 8) + temp_a3);
    var_a1 += 0x10;
loop_check:
    if (M2C_FIELD(var_a1, s16 *, 0) > 0) {
        goto loop_body;
    }
}

extern s32 RAM_FREE_WORK_START;
typedef struct {
    u8 *data;
    u8 *tex;
    u8 *pal;
    u8 *cache;
    s32 handle;
} PL_MT;
extern PL_MT pl_mt[2];
extern u8 MeltCache[];
void net_patch_overlay_tbl(u8 *, s32);
void flMeltTransChangeData(PL_MT *, u8 *, u8 *);
void load_tex_player(PLW *wk);
void load_tex_player(PLW *wk) {
    u8 *data;
    CHAR_DATA *cd;
    s32 pal;
    u8 *base;
    u8 *em;

    data = wk->data_base;
    cd = wk->cd;
    net_patch_overlay_tbl(data, wk->chr_id);
    cd->unk_00[0] = data + *(s32 *)(data + 4);
    cd->unk_00[1] = data + *(s32 *)(data + 0xC);
    cd->unk_00[2] = data + *(s32 *)(data + 0x14);
    cd->unk_10 = 0;
    cd->unk_00[3] = data + *(s32 *)(data + 0x1C);
    pal = wk->unk_025;
    if (pal > 7) {
        cpsprpltset((s32)cd->unk_00[2], wk->disp_prio, 6);
        cpsprpltset((s32)((u8 *)Sys + 0x184), wk->disp_prio, 1);
    } else {
        cpsprpltset((s32)(cd->unk_00[2] + pal * 0xC0), wk->disp_prio, 6);
    }
    base = (u8 *)RAM_FREE_WORK_START + wk->unk_548 * 0x180000 + 0x200000;
    cd->anim = base + 0x150000;
    cd->hit = base + 0x15A000;
    em = base + 0x167000;
    cd->em = em;
    cd->unk_20[0] = em + ((s32 *)em)[0];
    cd->unk_20[1] = em + ((s32 *)em)[1];
    cd->unk_20[2] = em + ((s32 *)em)[2];
    cd->unk_20[3] = em + ((s32 *)em)[3];
    *(u8 **)&cd->unk_30[0] = em + ((s32 *)em)[4];
    *(u8 **)&cd->unk_30[4] = em + ((s32 *)em)[5];
    *(u8 **)&cd->unk_30[8] = em + ((s32 *)em)[6];
    *(u8 **)&cd->unk_30[0xC] = em + ((s32 *)em)[7];
    pl_mt[wk->unk_548].data = wk->data_base;
    pl_mt[wk->unk_548].tex = wk->cd->unk_00[0];
    pl_mt[wk->unk_548].pal = wk->cd->unk_00[1];
    pl_mt[wk->unk_548].cache = MeltCache + wk->unk_548 * 0xC00;
    flMeltTransChangeData(&pl_mt[wk->unk_548], wk->cd->unk_00[0], wk->cd->unk_00[1]);
}

M2C_UNK load_player_edit();
extern s8 stage_type;
extern s32 RAM_FREE_WORK_START;
extern s16 load_file_eng[];
extern s16 stg_bin_eng[];
void load_sub(s32 arg0);
void load_sub(s32 arg0) {
    s16 *temp_s0;
    s32 *temp_s1;

    temp_s0 = load_file_eng + (arg0 * 2);
    temp_s1 = load_adrs_tbl.w + (arg0 * 2);
    switch (arg0) {
    case 0x0:
        LoadBin(stg_bin_eng[stage_type * 2], (s32)((u8 *)RAM_FREE_WORK_START + 0x500000), 1);
        LoadBin(stg_bin_eng[stage_type * 2 + 1], (s32)((u8 *)RAM_FREE_WORK_START + 0x670000), 1);
        return;
    case 0x3:
        LoadBin(temp_s0[0], RAM_FREE_WORK_START + temp_s1[0], 1);
        LoadBin(temp_s0[1], RAM_FREE_WORK_START + temp_s1[1], 1);
        LoadBin(0xE1, (s32)((u8 *)RAM_FREE_WORK_START + 0x236000), 1);
        return;
    case 0x4:
        LoadBin(temp_s0[0], RAM_FREE_WORK_START + temp_s1[0], 1);
        LoadBin(temp_s0[1], RAM_FREE_WORK_START + temp_s1[1], 1);
        LoadBin(0xE5, (s32)((u8 *)RAM_FREE_WORK_START + 0x2E9000), 1);
        return;
    case 0x22:
        LoadBin(0xFD, (s32)((u8 *)RAM_FREE_WORK_START + 0x22E000), 1);
        LoadBin(0xFE, (s32)((u8 *)RAM_FREE_WORK_START + 0x200000), 1);
        LoadBin(0xFF, (s32)((u8 *)RAM_FREE_WORK_START + 0x2B4000), 1);
        LoadBin(0x100, (s32)((u8 *)RAM_FREE_WORK_START + 0x254000), 1);
        LoadBin(0x101, (s32)((u8 *)RAM_FREE_WORK_START + 0x32A000), 1);
        LoadBin(0x102, (s32)((u8 *)RAM_FREE_WORK_START + 0x2E0000), 1);
        LoadBin(0x103, (s32)((u8 *)RAM_FREE_WORK_START + 0x3CA000), 1);
        LoadBin(0x104, (s32)((u8 *)RAM_FREE_WORK_START + 0x35A000), 1);
        LoadBin(0x105, (s32)((u8 *)RAM_FREE_WORK_START + 0x456000), 1);
        LoadBin(0x106, (s32)((u8 *)RAM_FREE_WORK_START + 0x3FC000), 1);
        LoadBin(0x107, (s32)((u8 *)RAM_FREE_WORK_START + 0x798000), 1);
        LoadBin(0x108, (s32)((u8 *)RAM_FREE_WORK_START + 0x742000), 1);
        return;
    case 0x1:
        LoadBin(0xEE, RAM_FREE_WORK_START + temp_s1[0], 1);
        LoadBin(0xF0, RAM_FREE_WORK_START + temp_s1[1], 1);
        return;
    case 0x8:
        LoadBin(temp_s0[0], RAM_FREE_WORK_START + temp_s1[0], 1);
        LoadBin(temp_s0[1], RAM_FREE_WORK_START + temp_s1[1], 1);
        return;
    case 0x16:
        LoadBin(temp_s0[0], RAM_FREE_WORK_START + temp_s1[0], 1);
        LoadBin(temp_s0[1], RAM_FREE_WORK_START + temp_s1[1], 1);
        return;
    case 0x2:
    case 0x5:
    case 0x6:
    case 0xA:
    case 0xB:
    case 0xC:
    case 0xD:
    case 0xE:
    case 0xF:
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x13:
    case 0x14:
    case 0x17:
    case 0x18:
    case 0x19:
    case 0x1A:
    case 0x1B:
    case 0x1C:
    case 0x1D:
    case 0x1E:
    case 0x1F:
    case 0x20:
    case 0x21:
        LoadBin(temp_s0[0], RAM_FREE_WORK_START + temp_s1[0], 1);
        LoadBin(temp_s0[1], RAM_FREE_WORK_START + temp_s1[1], 1);
        return;
    case 0x23:
        LoadBin(temp_s0[0], RAM_FREE_WORK_START + temp_s1[0], 1);
        return;
    case 0x24:
    case 0x25:
    case 0x26:
    case 0x27:
    case 0x28:
    case 0x29:
    case 0x2A:
    case 0x2B:
    case 0x2C:
    case 0x2E:
    case 0x2F:
    case 0x30:
    case 0x31:
    case 0x32:
    case 0x33:
    case 0x34:
    case 0x38:
    case 0x39:
    case 0x3A:
    case 0x3B:
    case 0x3C:
    case 0x3D:
    case 0x3E:
        LoadBin(temp_s0[0], RAM_FREE_WORK_START + temp_s1[0], 1);
        LoadBin(temp_s0[1], RAM_FREE_WORK_START + temp_s1[1], 1);
        return;
    case 0x2D:
        LoadBin(temp_s0[0], RAM_FREE_WORK_START + temp_s1[0], 1);
        LoadBin(temp_s0[1], RAM_FREE_WORK_START + temp_s1[1], 1);
        load_player_edit();
        return;
    case 0x3F:
    case 0x40:
    case 0x41:
    case 0x42:
    case 0x43:
        LoadBin(temp_s0[0], RAM_FREE_WORK_START + temp_s1[0], 1);
        return;
    default:
loop_14:
        goto loop_14;
    case 0x7:
    case 0x9:
    case 0x15:
        return;
    }
}

extern s8 stage_type;
extern s32 RAM_FREE_WORK_START;
extern s16 load_file_eng[];
extern s16 stg_bin_eng[];
void load_req(s32 arg0);
void load_req(s32 arg0) {
    s16 *temp_s0;
    s32 *temp_s1;

    temp_s0 = load_file_eng + (arg0 * 2);
    temp_s1 = load_adrs_tbl.w + (arg0 * 2);
    switch (arg0) {
    case 0x0:
        LoadBinReq(stg_bin_eng[stage_type * 2], (s32)((u8 *)RAM_FREE_WORK_START + 0x500000));
        LoadBinReq(stg_bin_eng[stage_type * 2 + 1], (s32)((u8 *)RAM_FREE_WORK_START + 0x670000));
        return;
    case 0x3:
        LoadBinReq(temp_s0[0], RAM_FREE_WORK_START + temp_s1[0]);
        LoadBinReq(temp_s0[1], RAM_FREE_WORK_START + temp_s1[1]);
        LoadBinReq(0xE1, (s32)((u8 *)RAM_FREE_WORK_START + 0x236000));
        return;
    case 0x4:
        LoadBinReq(temp_s0[0], RAM_FREE_WORK_START + temp_s1[0]);
        LoadBinReq(temp_s0[1], RAM_FREE_WORK_START + temp_s1[1]);
        LoadBinReq(0xE5, (s32)((u8 *)RAM_FREE_WORK_START + 0x2E9000));
        return;
    case 0x22:
        LoadBinReq(0xFD, (s32)((u8 *)RAM_FREE_WORK_START + 0x22E000));
        LoadBinReq(0xFE, (s32)((u8 *)RAM_FREE_WORK_START + 0x200000));
        LoadBinReq(0xFF, (s32)((u8 *)RAM_FREE_WORK_START + 0x2B4000));
        LoadBinReq(0x100, (s32)((u8 *)RAM_FREE_WORK_START + 0x254000));
        LoadBinReq(0x101, (s32)((u8 *)RAM_FREE_WORK_START + 0x32A000));
        LoadBinReq(0x102, (s32)((u8 *)RAM_FREE_WORK_START + 0x2E0000));
        LoadBinReq(0x103, (s32)((u8 *)RAM_FREE_WORK_START + 0x3CA000));
        LoadBinReq(0x104, (s32)((u8 *)RAM_FREE_WORK_START + 0x35A000));
        LoadBinReq(0x105, (s32)((u8 *)RAM_FREE_WORK_START + 0x456000));
        LoadBinReq(0x106, (s32)((u8 *)RAM_FREE_WORK_START + 0x3FC000));
        return;
    case 0x1:
        LoadBinReq(0xEE, RAM_FREE_WORK_START + temp_s1[0]);
        LoadBinReq(0xF0, RAM_FREE_WORK_START + temp_s1[1]);
        return;
    case 0x8:
        LoadBinReq(temp_s0[0], (s32)((u8 *)RAM_FREE_WORK_START + 0xA2000));
        LoadBinReq(temp_s0[1], (s32)((u8 *)RAM_FREE_WORK_START + 0x60000));
        return;
    case 0x16:
        LoadBinReq(temp_s0[0], (s32)((u8 *)RAM_FREE_WORK_START + 0xDD000));
        LoadBinReq(temp_s0[1], (s32)((u8 *)RAM_FREE_WORK_START + 0xD5000));
        return;
    case 0x2:
    case 0x5:
    case 0x6:
    case 0xA:
    case 0xB:
    case 0xC:
    case 0xD:
    case 0xE:
    case 0xF:
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x13:
    case 0x14:
    case 0x17:
    case 0x18:
    case 0x19:
    case 0x1A:
    case 0x1B:
    case 0x1C:
    case 0x1D:
    case 0x1E:
    case 0x1F:
    case 0x20:
    case 0x21:
        LoadBinReq(temp_s0[0], RAM_FREE_WORK_START + temp_s1[0]);
        LoadBinReq(temp_s0[1], RAM_FREE_WORK_START + temp_s1[1]);
        return;
    case 0x23:
        LoadBinReq(temp_s0[0], RAM_FREE_WORK_START + temp_s1[0]);
        return;
    case 0x24:
    case 0x25:
    case 0x26:
    case 0x27:
    case 0x28:
    case 0x29:
    case 0x2A:
    case 0x2B:
    case 0x2C:
    case 0x2E:
    case 0x2F:
    case 0x30:
    case 0x31:
    case 0x32:
    case 0x33:
    case 0x34:
    case 0x38:
    case 0x39:
    case 0x3A:
    case 0x3B:
    case 0x3C:
    case 0x3D:
    case 0x3E:
        LoadBinReq(temp_s0[0], RAM_FREE_WORK_START + temp_s1[0]);
        LoadBinReq(temp_s0[1], RAM_FREE_WORK_START + temp_s1[1]);
        return;
    case 0x2D:
        LoadBin(temp_s0[0], RAM_FREE_WORK_START + temp_s1[0], 1);
        LoadBin(temp_s0[1], RAM_FREE_WORK_START + temp_s1[1], 1);
        load_player_edit();
        return;
    case 0x3F:
    case 0x40:
    case 0x41:
    case 0x42:
    case 0x43:
        LoadBinReq(temp_s0[0], RAM_FREE_WORK_START + temp_s1[0]);
        return;
    default:
loop_14:
        goto loop_14;
    case 0x7:
    case 0x9:
    case 0x15:
        return;
    }
}

static void load_tex_stage(void);
static void load_tex_effect();
static void load_tex_dm05(void);
static void load_tex_dm07(void);
static void load_tex_dm18(void);
static void load_tex_dm30(void *arg0);
static void load_tex_dc13(void *arg0);
static void load_arc_texture();
void load_arc_sprite();
extern s32 AR_scissor_flag;
static M2C_UNK load_tex_dc09(void *arg0);
static void load_tex_dm00(void *arg0);
static s32 load_nml_texture(s32 arg0, s32 *arg1, s32 arg2);
static void load_modface_set(s32 arg0, s32 arg1);
static void load_tex_dm01(void *arg0);
static void load_tex_dm02(void *arg0);
static void load_tex_dm03(void *arg0);
static void load_tex_dm04(void *arg0);
static void load_tex_dm06(void *arg0);
static void load_tex_dm20(void *arg0);
static void load_tex_dm29(void *arg0);

void load_set(s32 arg0);
void load_set(s32 arg0)
{
  void *temp_a1;
  temp_a1 = load_adrs_tbl.v_u8 + (arg0 * 8);
  switch (arg0)
  {
    case 0x0:
      load_tex_stage();
      return;

    case 0x2:
      load_tex_effect(temp_a1);
      return;

    case 0x1:
      load_tex_dm04(temp_a1);
      return;

    case 0x3:
      load_tex_dm00(temp_a1);
      return;

    case 0x4:
      AR_scissor_flag = 1;
      load_tex_dm01(temp_a1);
      AR_scissor_flag = 0;
      return;

    case 0x5:
      load_tex_dm02(temp_a1);
      return;

    case 0x6:
      load_tex_dm03(temp_a1);
      return;

    case 0x7:
      load_tex_dm05();
      return;

    case 0x8:
      load_tex_dm06(temp_a1);
      return;

    case 0x9:
      load_tex_dm07();
      return;

    case 0xB:
      load_arc_texture(0x8B0, temp_a1, 3);
      return;

    case 0x15:
      load_tex_dm18();
      return;

    case 0x16:
      load_arc_texture(0x8F0, temp_a1, 5);
      return;

    case 0x17:
      load_tex_dm20(temp_a1);
      return;

    case 0x20:
      load_tex_dm29(temp_a1);
      return;

    case 0x21:
      load_tex_dm30(temp_a1);
      return;

    case 0xA:

    case 0x13:

    case 0x14:

    case 0x18:

    case 0x19:

    case 0x1B:

    case 0x1C:

    case 0x1D:

    case 0x1F:
      load_arc_texture(0x890, temp_a1, 2);
      return;

    case 0xC:

    case 0xD:

    case 0xE:

    case 0xF:

    case 0x10:

    case 0x11:

    case 0x12:

    case 0x1A:

    case 0x1E:
      AR_scissor_flag = 1;
      load_arc_texture(0x890, temp_a1, 2);
      AR_scissor_flag = 0;
      return;

    case 0x23:
      load_arc_sprite(0x870, temp_a1);
      return;

    case 0x24:

    case 0x25:

    case 0x26:

    case 0x27:

    case 0x28:

    case 0x29:

    case 0x2A:

    case 0x2B:

    case 0x2C:

    case 0x2E:

    case 0x2F:

    case 0x30:

    case 0x32:

    case 0x33:

    case 0x34:

    case 0x38:

    case 0x39:

    case 0x3A:

    case 0x3B:

    case 0x3C:

    case 0x3E:
      load_arc_texture(0x890, temp_a1, 2);
      return;

    case 0x2D:
      load_tex_dc09(temp_a1);
      return;

    case 0x31:
      load_tex_dc13(temp_a1);
      return;

    case 0x3D:
      load_arc_texture(0x8D0, temp_a1, 4);
      return;

    case 0x3F:

    case 0x40:

    case 0x41:

    case 0x42:

    case 0x43:
      load_arc_sprite(0x870, temp_a1);
      return;
      if (0)
    {
    }

    default:
      loop_26:
    goto loop_26;

    case 0x22:
      return;

  }

}

M2C_UNK AR_load_texture_memory(M2C_UNK, s32);
M2C_UNK AR_set_material(u8 *, s32, M2C_UNK);
void poladrs_change(void *arg0, void *arg1);
M2C_UNK Meltw(s32, s32);
M2C_UNK Meltw(s32, s32);
extern s32 RAM_FREE_WORK_START;
extern u8 model_work[];
extern s8 stage_type;
M2C_UNK AR_set_model();
static void load_tex_stage(void) {
    light_set_stage();
    Meltw((s32)((u8 *)RAM_FREE_WORK_START + 0x670000), RAM_FREE_WORK_START);
    poladrs_change((void *)((s32)((u8 *)RAM_FREE_WORK_START + 0x500000)), (void *) RAM_FREE_WORK_START);
    AR_load_texture_memory(0x810, RAM_FREE_WORK_START);
    AR_set_material(model_work, (s32)((u8 *)RAM_FREE_WORK_START + 0x500000), 0x810);
    if (stage_type == 4) {
        flSetRenderState(1, 1);
    }
    AR_set_model(model_work, (s32)((u8 *)RAM_FREE_WORK_START + 0x500000));
    flSetRenderState(1, 0);
}

extern s32 RAM_FREE_WORK_START;
extern u8 model_work[];
M2C_UNK AR_set_effect_model(u8 *, s32, s32, M2C_UNK);
extern s32 RAM_COM_EFCT_START;
static void load_tex_effect(void *arg0) {
    light_set(0);
    Meltw(RAM_FREE_WORK_START + M2C_FIELD(arg0, s32 *, 4), RAM_FREE_WORK_START);
    poladrs_change((void *)(RAM_FREE_WORK_START + M2C_FIELD(arg0, s32 *, 0)), (void *) RAM_FREE_WORK_START);
    AR_load_texture_memory(0x850, RAM_FREE_WORK_START);
    AR_set_material(model_work + 0x20, RAM_FREE_WORK_START + M2C_FIELD(arg0, s32 *, 0), 0x850);
    AR_set_effect_model(model_work + 0x20, RAM_FREE_WORK_START + M2C_FIELD(arg0, s32 *, 0), RAM_COM_EFCT_START, 0x10000);
}

static s32 load_nml_texture(s32 arg0, s32 *arg1, s32 arg2);
static void load_modface_set(s32 arg0, s32 arg1);
extern s8 dm00_tex_conv[2];
static void load_tex_dm00(void *arg0) {
    s32 i;
    s32 base;
    s8 *conv;
    PLW *pw;
    s32 a1;
    s32 off;
    s32 m;

    Meltw(RAM_FREE_WORK_START + M2C_FIELD(arg0, s32 *, 4), RAM_FREE_WORK_START);
    base = RAM_FREE_WORK_START;
    conv = dm00_tex_conv;
    pw = player_work;
    for (i = 0; i < 2; i++) {
        off = M2C_FIELD((base + (*conv * 0x10)), s32 *, 8);
        a1 = 6;
        m = Sys->unk_03B[0xC8] | Sys->unk_03B[0xC9];
        if (m & pw->unk_4D2[6]) {
            a1 = pw->unk_518[0x14];
            if (a1 > 6) {
                a1 = 6;
            }
        }
        load_modface_set(RAM_FREE_WORK_START + off, a1);
        conv++;
        pw++;
    }
    load_nml_texture(0x890, arg0, 2);
}

static void load_selface_set(s32 arg0, s32 arg1);
extern s8 dm01_tex_conv[6];
static void load_tex_dm01(void *arg0) {
    s32 i;
    s32 base;
    char *pw;
    s32 a1;
    s32 off;

    Meltw(RAM_FREE_WORK_START + M2C_FIELD(arg0, s32 *, 4), RAM_FREE_WORK_START);
    base = RAM_FREE_WORK_START;
    pw = (char *)&player_work[0];
    for (i = 0; i < 3; i++) {
        off = M2C_FIELD((base + (dm01_tex_conv[i] * 0x10)), s32 *, 8);
        a1 = *(s8 *)(pw + i + 0x51C) + *(s8 *)(pw + 0x53D) * 0x30;
        if (a1 < 0) {
            a1 = 0;
        }
        load_selface_set(RAM_FREE_WORK_START + off, a1);
    }
    pw = (char *)&player_work[1];
    for (i = 0; i < 3; i++) {
        off = M2C_FIELD((base + (dm01_tex_conv[i + 3] * 0x10)), s32 *, 8);
        a1 = *(s8 *)(pw + i + 0x51C) + *(s8 *)(pw + 0x53D) * 0x30;
        if (a1 < 0) {
            a1 = 0;
        }
        load_selface_set(RAM_FREE_WORK_START + off, a1);
    }
    load_nml_texture(0x890, arg0, 2);
}

static M2C_UNK load_plface_set();
extern s8 dm02_tex_conv;
static void load_tex_dm02(void *arg0) {
    s32 var_s1;
    s32 var_s2;
    s32 temp_s3;
    PLW *temp_s4;
    s8 *var_s5;
    s8 *var_a0;
    s8 *var_s1_2;
    PLW *temp_s4_2;
    s32 var_s5_2;

    Meltw(RAM_FREE_WORK_START + M2C_FIELD(arg0, s32 *, 4), RAM_FREE_WORK_START);
    temp_s3 = RAM_FREE_WORK_START;
    temp_s4 = &player_work[0];
    var_s5 = &dm02_tex_conv;
    var_s1 = 0;
    while (var_s1 < temp_s4->unk_518[0x15]) {
        var_s2 = M2C_FIELD((temp_s3 + (*var_s5 * 0x10)), s32 *, 8);
        load_plface_set(temp_s3 + var_s2, temp_s4->unk_518[0xC + var_s1], 0);
        var_s5 += 1;
        var_s1 += 1;
    }
    if (var_s1 < 3) {
        var_a0 = &(&dm02_tex_conv)[var_s1];
        do {
            var_s1 += 1;
            M2C_FIELD((void *) (temp_s3 + (*var_a0 * 0x10)), s32 *, 8) = var_s2;
            var_a0 += 1;
        } while (var_s1 < 3);
    }
    temp_s4_2 = &player_work[1];
    var_s1_2 = &dm02_tex_conv;
    var_s5_2 = 0;
    while (var_s5_2 < temp_s4_2->unk_518[0x15]) {
        var_s2 = M2C_FIELD((temp_s3 + (var_s1_2[3] * 0x10)), s32 *, 8);
        load_plface_set(temp_s3 + var_s2, temp_s4_2->unk_518[0xC + var_s5_2] + 3, 0);
        var_s1_2 += 1;
        var_s5_2 += 1;
    }
    if (var_s5_2 < 3) {
        var_a0 = &(&dm02_tex_conv)[var_s5_2];
        do {
            var_s5_2 += 1;
            M2C_FIELD((void *) (temp_s3 + (var_a0[3] * 0x10)), s32 *, 8) = var_s2;
            var_a0 += 1;
        } while (var_s5_2 < 3);
    }
    load_nml_texture(0x890, arg0, 2);
}

extern s8 dm03_tex_conv;
static void load_tex_dm03(void *arg0) {
    s32 var_s1;
    s32 temp_s2;
    s32 temp_s3;
    PLW *var_s4;
    s8 *var_s5;
    s32 var_s6;

    Meltw(RAM_FREE_WORK_START + M2C_FIELD(arg0, s32 *, 4), RAM_FREE_WORK_START);
    temp_s3 = RAM_FREE_WORK_START;
    var_s4 = player_work;
    var_s5 = &dm03_tex_conv;
    var_s1 = 0;
    var_s6 = 0;
    do {
        switch (var_s4->unk_518[0x15]) {
        case 1:
            temp_s2 = M2C_FIELD((temp_s3 + (var_s5[1] * 0x10)), s32 *, 8);
            load_plface_set(temp_s3 + temp_s2, var_s4->unk_518[0xC] + var_s6, 0);
            M2C_FIELD((temp_s3 + (var_s5[0] * 0x10)), s32 *, 8) = temp_s2;
            M2C_FIELD((temp_s3 + (var_s5[2] * 0x10)), s32 *, 8) = temp_s2;
            break;
        case 2:
            load_plface_set(temp_s3 + M2C_FIELD((temp_s3 + (var_s5[0] * 0x10)), s32 *, 8), var_s4->unk_518[0xC] + var_s6, 0);
            temp_s2 = M2C_FIELD((temp_s3 + (var_s5[2] * 0x10)), s32 *, 8);
            load_plface_set(temp_s3 + temp_s2, var_s4->unk_518[0xD] + var_s6, 0);
            M2C_FIELD((temp_s3 + (var_s5[1] * 0x10)), s32 *, 8) = temp_s2;
            break;
        case 3:
            load_plface_set(temp_s3 + M2C_FIELD((temp_s3 + (var_s5[0] * 0x10)), s32 *, 8), var_s4->unk_518[0xC] + var_s6, 0);
            load_plface_set(temp_s3 + M2C_FIELD((temp_s3 + (var_s5[1] * 0x10)), s32 *, 8), var_s4->unk_518[0xD] + var_s6, 0);
            load_plface_set(temp_s3 + M2C_FIELD((temp_s3 + (var_s5[2] * 0x10)), s32 *, 8), var_s4->unk_518[0xE] + var_s6, 0);
            break;
        }
        var_s1 += 1;
        var_s4 += 1;
        var_s5 += 3;
        var_s6 += 3;
    } while (var_s1 < 2);
    load_nml_texture(0x890, arg0, 2);
}

extern s8 dm04_tex_conv;
static void load_tex_dm04(void *arg0) {
    s32 var_s1;
    s32 var_s2;
    s32 temp_s3;
    PLW *temp_s4;
    s8 *var_s5;
    s8 *var_a0;
    s8 *var_s1_2;
    PLW *temp_s4_2;
    s32 var_s5_2;

    Meltw(RAM_FREE_WORK_START + M2C_FIELD(arg0, s32 *, 4), RAM_FREE_WORK_START);
    temp_s3 = RAM_FREE_WORK_START;
    temp_s4 = &player_work[0];
    var_s5 = &dm04_tex_conv;
    var_s1 = 0;
    while (var_s1 < temp_s4->unk_518[0x15]) {
        var_s2 = M2C_FIELD((temp_s3 + (*var_s5 * 0x10)), s32 *, 8);
        load_plface_set(temp_s3 + var_s2, temp_s4->unk_518[0xC + var_s1], 2);
        var_s5 += 1;
        var_s1 += 1;
    }
    if (var_s1 < 3) {
        var_a0 = &(&dm04_tex_conv)[var_s1];
        do {
            var_s1 += 1;
            M2C_FIELD((void *) (temp_s3 + (*var_a0 * 0x10)), s32 *, 8) = var_s2;
            var_a0 += 1;
        } while (var_s1 < 3);
    }
    temp_s4_2 = &player_work[1];
    var_s1_2 = &dm04_tex_conv;
    var_s5_2 = 0;
    while (var_s5_2 < temp_s4_2->unk_518[0x15]) {
        var_s2 = M2C_FIELD((temp_s3 + (var_s1_2[3] * 0x10)), s32 *, 8);
        load_plface_set(temp_s3 + var_s2, temp_s4_2->unk_518[0xC + var_s5_2] + 3, 2);
        var_s1_2 += 1;
        var_s5_2 += 1;
    }
    if (var_s5_2 < 3) {
        var_a0 = &(&dm04_tex_conv)[var_s5_2];
        do {
            var_s5_2 += 1;
            M2C_FIELD((void *) (temp_s3 + (var_a0[3] * 0x10)), s32 *, 8) = var_s2;
            var_a0 += 1;
        } while (var_s5_2 < 3);
    }
    load_nml_texture(0x890, arg0, 2);
}

extern s32 RAM_KEEP_WORK_START;
static void load_tex_dm05(void) {
    light_set(0);
    AR_load_texture_memory(0x8B0, (s32)((u8 *)RAM_KEEP_WORK_START + 0x10500));
    AR_set_material(model_work + 0x60, (s32)((u8 *)RAM_KEEP_WORK_START + 0x41440), 0x8B0);
    AR_set_model(model_work + 0x60, (s32)((u8 *)RAM_KEEP_WORK_START + 0x41440));
}

extern s8 dm06_tex_conv;
static void load_tex_dm06(void *arg0) {
    s32 var_s0;
    s32 var_s1;
    s32 var_s2;
    s32 temp_s3;
    PLW *temp_s4;
    s8 *var_s5;
    s32 temp_s6;
    s32 temp_a1;
    s8 *var_a0;

    Meltw(RAM_FREE_WORK_START + M2C_FIELD(arg0, s32 *, 4), RAM_FREE_WORK_START);
    temp_s3 = RAM_FREE_WORK_START;
    var_s5 = &dm06_tex_conv;
    var_s0 = 0;
    temp_a1 = Sys->unk_03B[0xD6] & 1;
    temp_s4 = &player_work[temp_a1];
    var_s1 = temp_s4->unk_518[0x16];
    temp_s6 = temp_a1 * 3;
    while (var_s0 < temp_s4->unk_518[0x15]) {
        var_s2 = M2C_FIELD((temp_s3 + (*var_s5 * 0x10)), s32 *, 8);
        load_plface_set(temp_s3 + var_s2, temp_s4->unk_518[0xC + var_s1] + temp_s6, 1);
        var_s1 += 1;
        if (var_s1 >= temp_s4->unk_518[0x15]) {
            var_s1 = 0;
        }
        var_s5 += 1;
        var_s0 += 1;
    }
    if (var_s0 < 3) {
        var_a0 = &(&dm06_tex_conv)[var_s0];
        do {
            var_s0 += 1;
            M2C_FIELD((void *) (temp_s3 + (*var_a0 * 0x10)), s32 *, 8) = var_s2;
            var_a0 += 1;
        } while (var_s0 < 3);
    }
    load_nml_texture(0x890, arg0, 2);
}

static void load_tex_dm07(void) {
    light_set(0);
    AR_load_texture_memory(0x910, (s32)((u8 *)RAM_KEEP_WORK_START + 0x54DC0));
    AR_set_material(model_work + 0xC0, (s32)((u8 *)RAM_KEEP_WORK_START + 0x56300), 0x910);
    AR_set_model(model_work + 0xC0, (s32)((u8 *)RAM_KEEP_WORK_START + 0x56300));
}

static void load_tex_dm18(void) {
    light_set(0);
    AR_load_texture_memory(0x8D0, (s32)((u8 *)RAM_KEEP_WORK_START + 0x43F80));
    AR_set_material(model_work + 0x80, (s32)((u8 *)RAM_KEEP_WORK_START + 0x484C0), 0x8D0);
    AR_set_model(model_work + 0x80, (s32)((u8 *)RAM_KEEP_WORK_START + 0x484C0));
}

extern s8 dm20_tex_conv[8];
static void load_tex_dm20(void *arg0) {
    s32 var_s0;
    s32 var_s1;
    s32 temp_s2;
    PLW *temp_s3;
    s32 temp_s6;
    s32 temp_a1;
    s8 *var_a0;
    s32 offset;

    Meltw(RAM_FREE_WORK_START + M2C_FIELD(arg0, s32 *, 4), RAM_FREE_WORK_START);
    temp_s2 = RAM_FREE_WORK_START;
    var_s0 = 0;
    temp_a1 = Sys->unk_03B[0xD6] & 1;
    temp_s3 = &player_work[temp_a1];

    while (var_s0 < temp_s3->unk_518[0x15]) {
        var_s1 = M2C_FIELD((temp_s2 + (dm20_tex_conv[var_s0] * 0x10)), s32 *, 8);
        load_plface_set(temp_s2 + var_s1, var_s0 + temp_a1 * 3, 3);
        var_s0 += 1;
    }
    if (var_s0 < 3) {
        var_a0 = &dm20_tex_conv[var_s0];
        do {
            var_s0 += 1;
            M2C_FIELD((void *) (temp_s2 + (*var_a0 * 0x10)), s32 *, 8) = var_s1;
            var_a0 += 1;
        } while (var_s0 < 3);
    }
    offset = dm20_tex_conv[3] * 0x10;
    offset += temp_s2;
    load_plface_set(temp_s2 + M2C_FIELD(offset, s32 *, 8), temp_a1 * 3, 0);
    load_nml_texture(0x890, arg0, 2);
}

extern s8 dm29_tex_conv;
static void load_tex_dm29(void *arg0) {
    s32 var_s0;
    s32 var_s1;
    s32 temp_s2;
    PLW *temp_s3;
    s8 *var_s4;
    s32 temp_s5;
    s32 temp_a1;
    s8 *var_a0;

    Meltw(RAM_FREE_WORK_START + M2C_FIELD(arg0, s32 *, 4), RAM_FREE_WORK_START);
    temp_s2 = RAM_FREE_WORK_START;
    var_s4 = &dm29_tex_conv;
    var_s0 = 0;
    temp_a1 = Sys->unk_03B[0xD6] & 1;
    temp_s3 = &player_work[temp_a1];
    temp_s5 = temp_a1 * 3;
    while (var_s0 < temp_s3->unk_518[0x15]) {
        var_s1 = M2C_FIELD((temp_s2 + (*var_s4 * 0x10)), s32 *, 8);
        load_plface_set(temp_s2 + var_s1, temp_s3->unk_518[0xC + var_s0] + temp_s5, 0);
        var_s4 += 1;
        var_s0 += 1;
    }
    if (var_s0 < 3) {
        var_a0 = &(&dm29_tex_conv)[var_s0];
        do {
            var_s0 += 1;
            M2C_FIELD((void *) (temp_s2 + (*var_a0 * 0x10)), s32 *, 8) = var_s1;
            var_a0 += 1;
        } while (var_s0 < 3);
    }
    load_nml_texture(0x890, arg0, 2);
}

extern s8 dm30_tex_conv[8];
static void load_tex_dm30(void *arg0) {
    s32 temp_s0;
    s32 var_v1;
    s32 var_v1_2;

    Meltw(RAM_FREE_WORK_START + M2C_FIELD(arg0, s32 *, 4), RAM_FREE_WORK_START);
    temp_s0 = RAM_FREE_WORK_START;
    if (Sys->unk_03B[0xC8] == 1) {
        var_v1 = 0;
    } else {
        var_v1 = 1;
    }
    load_plface_set(temp_s0 + M2C_FIELD(((dm30_tex_conv[0] << 4) + temp_s0), s32 *, 8), var_v1 * 3, 2);
    if (Sys->unk_03B[0xC8] != 1) {
        var_v1_2 = 0;
    } else {
        var_v1_2 = 1;
    }
    load_plface_set(temp_s0 + M2C_FIELD(((dm30_tex_conv[1] << 4) + temp_s0), s32 *, 8), var_v1_2 * 3, 2);
    load_nml_texture(0x890, arg0, 2);
}

typedef struct {
    s16 w;
    s16 h;
    s32 c;
    s32 d;
    s32 e;
    s32 pad[4];
} DC09Tex;
extern DC09Tex anon_574;
s32 AR_load_texture_once_memory(s32, void *);
static M2C_UNK load_tex_dc09(void *arg0) {
    DC09Tex t;
    s32 i;
    s32 base;
    s32 e;
    s32 off;

    t = anon_574;
    base = (s32)((u8 *)RAM_FREE_WORK_START + 0x700000);
    Meltw((s32)((u8 *)RAM_FREE_WORK_START + 0x5A0000), base);
    cpsprpltset(base + *(s32 *)base, 0, 4);
    i = 0;
    e = 0;
    do {
        off = ((s32 *)base)[(i & 1) + 1];
        if (off == 0) {
            off = ((s32 *)base)[1];
        }
        t.d = base + off;
        t.e = e;
        AR_load_texture_once_memory(i + 0x10, &t);
        e += 0x10000;
        i++;
    } while (i < 4);
    load_arc_texture(0x890, arg0, 2);
}

extern s8 dc13_tex_conv;
static void load_tex_dc13(void *arg0) {
    s32 var_a0;
    s32 base;
    s32 offset;

    Meltw(RAM_FREE_WORK_START + M2C_FIELD(arg0, s32 *, 4), RAM_FREE_WORK_START);
    base = RAM_FREE_WORK_START;
    var_a0 = !(Sys->unk_000[0x2D] & 1) ? 0 : 1;
    if ((Sys->unk_03B[0xCD] != 0) || (Sys->unk_03B[0xC8] == 0)) {
        var_a0 ^= 1;
    }
    offset = dc13_tex_conv * 0x10;
    offset += base;
    load_plface_set(base + M2C_FIELD(offset, s32 *, 8), var_a0 * 3, 1, base);
    load_nml_texture(0x890, arg0, 2);
}

extern s32 RAM_FREE_WORK_START;
static void load_arc_texture(s32 arg0, void *arg1, M2C_UNK arg2) {
    Meltw(RAM_FREE_WORK_START + M2C_FIELD(arg1, s32 *, 4), RAM_FREE_WORK_START);
    load_nml_texture(arg0, arg1, arg2);
}

static s32 load_nml_texture(s32 arg0, s32 *arg1, s32 arg2) {
    void *temp_s1;

    light_set(0);
    poladrs_change((void *)(RAM_FREE_WORK_START + *arg1), (void *) RAM_FREE_WORK_START);
    AR_load_texture_memory(arg0, RAM_FREE_WORK_START);
    temp_s1 = model_work + (arg2 << 5);
    AR_set_material(temp_s1, RAM_FREE_WORK_START + *arg1, arg0);
    return AR_set_model(temp_s1, RAM_FREE_WORK_START + *arg1);
}

extern s32 RAM_FREE_WORK_START;
s32 load_nml_sprite(s32 arg0, s32 arg1);
void load_arc_sprite(s32 arg0, s32 *arg1) {
    Meltw(RAM_FREE_WORK_START + *arg1, RAM_FREE_WORK_START);
    load_nml_sprite(arg0, RAM_FREE_WORK_START);
}

s32 load_nml_sprite(s32 arg0, s32 arg1) {
    s32 temp_v1;
    s32 var_a1;

    var_a1 = arg1;
    temp_v1 = var_a1;
    while (*(volatile s32 *)(var_a1 + 8) > 0) {
        *(volatile s32 *)(var_a1 + 8) += temp_v1;
        var_a1 += 0x10;
    }
    return AR_load_texture_memory(arg0, RAM_FREE_WORK_START);
}

static M2C_UNK load_plface_set(arg0, arg1, arg2)
s32 arg0;
s32 arg1;
s32 arg2;
{
    u8 *t = (u8 *)RAM_FREE_WORK_START + arg1 * 0x15000 + 0x758000; Meltw((s32)(t + *(s32 *)(t + arg2 * 4)), arg0);
}

static void load_modface_set(s32 arg0, s32 arg1) {
    s32 *temp_v1 = (s32 *)RAM_FREE_WORK_START + 0x8D800;

    Meltw((s32)temp_v1 + temp_v1[arg1], arg0);
}

static void load_selface_set(s32 arg0, s32 arg1) {
    s32 temp_v1;

    temp_v1 = (s32)((u8 *)RAM_FREE_WORK_START + 0x2E9000);
    Meltw(temp_v1 + *(s32 *)(temp_v1 + (arg1 * 4)), arg0);
}

static s32 end_face_reload(void);
static s32 mod_face_reload(s32 arg0);
static void pit_face_reload(void);
static void sel_face_reload(s32 arg0);
extern s8 reload_flag;
void Reload_set();
void Reload_set(void) {
    switch (reload_flag) {
    case 1:
        sel_face_reload(0);
        break;
    case 2:
        sel_face_reload(1);
        break;
    case 3:
        sel_face_reload(0);
        reload_flag = 2;
        return;
    case 5:
        mod_face_reload(0);
        break;
    case 6:
        mod_face_reload(1);
        break;
    case 7:
        mod_face_reload(0);
        reload_flag = 6;
        return;
    case 8:
        pit_face_reload();
        break;
    case 9:
        end_face_reload();
        break;
    }
    reload_flag = 0;
    return;
}

s32 CommonTextureReloadA(s32, s32, s32);
s32 plTIM2GetPaletteAddressFromImage(s32);
s32 plTIM2GetPixelAddressFromImage(s32);
extern struct { u8 pad[6]; u8 f6[10]; } SelectWork;
extern s8 dm01_tex_conv[6];
static void sel_face_reload(s32 arg0) {
    PLW *temp_a0;
    s32 temp_s0;
    s32 var_a1;
    s8 temp_a2;
    s8 temp_a3;
    s32 temp_s1_2;

    temp_a0 = &player_work[arg0];
    temp_a3 = temp_a0->unk_518[0x25];
    temp_a2 = temp_a0->unk_001;
    var_a1 = temp_a2 + (temp_a3 * 0x30);
    if (var_a1 < 0x60) {
        if (temp_a0->unk_548 == 1) {
            if (temp_a2 == 8) {
                var_a1 = temp_a3 + 0x60;
            }
            if (temp_a2 == 9) {
                var_a1 = temp_a3 + 0x62;
            }
            if (temp_a2 == 0x12) {
                var_a1 = temp_a3 + 0x64;
            }
            if (temp_a2 == 0x19) {
                var_a1 = temp_a3 + 0x66;
            }
            if (temp_a2 == 0x23) {
                var_a1 = temp_a3 + 0x68;
            }
            if (temp_a2 == 0x2F) {
                var_a1 = temp_a3 + 0x6A;
            }
        }
        if (SelectWork.f6[arg0] < 3) {
            load_selface_set(RAM_FREE_WORK_START, var_a1);
            temp_s1_2 = *((arg0 * 3) + (dm01_tex_conv + SelectWork.f6[arg0]));
            temp_s0 = plTIM2GetPixelAddressFromImage(RAM_FREE_WORK_START);
            CommonTextureReloadA(temp_s1_2 + 0x890, temp_s0, plTIM2GetPaletteAddressFromImage(RAM_FREE_WORK_START));
        }
    }
}

extern s8 dm00_tex_conv[2];
static s32 mod_face_reload(s32 arg0) {
    PLW *temp_a2;
    s32 temp_s0;
    s32 temp_s1;
    s8 temp_v0;
    s32 var_a1;

    temp_a2 = &player_work[arg0];
    var_a1 = 6;
    if (temp_a2->unk_4B3[0x25] & (Sys->unk_03B[0xC9] | Sys->unk_03B[0xC8])) {
        temp_v0 = temp_a2->unk_518[0x14];
        if (temp_v0 < 6) {
            var_a1 = temp_v0;
        }
    }
    load_modface_set(RAM_FREE_WORK_START, var_a1);
    temp_s1 = dm00_tex_conv[arg0];
    temp_s0 = plTIM2GetPixelAddressFromImage(RAM_FREE_WORK_START);
    return CommonTextureReloadA(temp_s1 + 0x890, temp_s0, plTIM2GetPaletteAddressFromImage(RAM_FREE_WORK_START));
}

static void pit_face_reload(void) {
    s32 i;
    s32 px2;
    s32 t2;
    s32 ram;
    s8 *tc2;
    PLW *pw2;
    s32 px;
    s32 j;
    PLW *pw;
    s32 t;
    s8 *tc;

    ram = RAM_FREE_WORK_START;
    if (Sys->unk_03B[0xD6] != 0) {
        i = player_work[0].unk_518[0x16];
        pw = &player_work[0];
        tc = &dm04_tex_conv;
        for (; i < pw->unk_518[0x15]; i++) {
            t = *tc;
            load_plface_set(ram, pw->unk_518[0xC + i], 2);
            px = plTIM2GetPixelAddressFromImage(ram);
            CommonTextureReloadA(t + 0x890, px, plTIM2GetPaletteAddressFromImage(ram));
            tc++;
        }
    }
    if (Sys->unk_03B[0xD6] != 1) {
        pw2 = &player_work[1];
        j = pw2->unk_518[0x16];
        tc2 = &dm04_tex_conv + 3;
        for (; j < pw2->unk_518[0x15]; j++) {
            t2 = *tc2;
            load_plface_set(ram, pw2->unk_518[0xC + j] + 3, 2);
            px2 = plTIM2GetPixelAddressFromImage(ram);
            CommonTextureReloadA(t2 + 0x890, px2, plTIM2GetPaletteAddressFromImage(ram));
            tc2++;
        }
    }
}

extern s8 dm20_tex_conv[8];
static s32 end_face_reload(void) {
    s32 temp_s0;
    u32 temp_s0_2;

    temp_s0_2 = RAM_FREE_WORK_START;
    load_plface_set(temp_s0_2, M2C_FIELD(Sys, s8 *, 0x162), 0);
    temp_s0 = plTIM2GetPixelAddressFromImage(temp_s0_2);
    return CommonTextureReloadA(dm20_tex_conv[3] + 0x890, temp_s0, plTIM2GetPaletteAddressFromImage(temp_s0_2));
}
