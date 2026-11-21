#include "common.h"
#include "plw.h"
#include "m2c.h"

M2C_UNK ef_zanzo_set(s32, M2C_UNK);
void pl_spcom_ef2(PLW *arg0, s32 arg1, s32 arg2);
void pl_spcom_ef();
void pl_spcom_ef(s32 arg0) {
    s32 a1;
    s32 a2;
    pl_spcom_ef2((PLW *)arg0, a1, a2);
    ef_zanzo_set(arg0, 0);
}

void ef_comn_set(s32, s32, s32, s32, s32);
void pl_spcom_ef2(PLW *arg0, s32 arg1, s32 arg2)
{
  s32 i;
  s32 n;
  s32 j;
  arg0->unk_153 = 0;
  arg0->unk_194 = 0;
  if (arg0->unk_1E9 != (-1))
  {
    if (arg0->unk_1E9 < 3)
    {
      for (i = 0; i < 4; i++) ef_comn_set((s32) arg0, arg1, arg2, 0, i);
      ef_comn_set((s32) arg0, arg1, arg2, 1, 0);
      ef_comn_set((s32) arg0, arg1, arg2, 2, 0);
      n = 0;
      if (arg0->unk_142 == 1) n = 3;
      else if (arg0->unk_142 == 2) n = 6;
      for (j = 0; j < n; j++) ef_comn_set((s32) arg0, arg1, arg2, 3, j);
    }
    else
    {
      for (i = 0; i < 4; i++) ef_comn_set((s32) arg0, arg1, arg2, 0, i);
      ef_comn_set((s32) arg0, arg1, arg2, 1, 0);
      if (arg0->unk_142 != 0)
      {
        for (i = 0; i < 4; i++)
        {
          ef_comn_set((s32) arg0, arg1, arg2, 9, i);
          ef_comn_set((s32) arg0, arg1, arg2, 8, i);
        }
      }
      else
      {
        ef_comn_set((s32) arg0, arg1, arg2, 4, 0);
        ef_comn_set((s32) arg0, arg1, arg2, 8, 0);
      }
    }
    pl_spcom_sd(arg0);
  }
}

void pl_oricom_vc(PLW *);
void pl_oricom_sd(PLW *);
void pl_oricom_ef(PLW *arg0, s32 arg1, s32 arg2);
void pl_oricom_ef(PLW *arg0, s32 arg1, s32 arg2) {
    ef_comn_set((s32)arg0, arg1, arg2, 5, 0);
    ef_comn_set((s32)arg0, arg1, arg2, 6, 0);
    ef_comn_set((s32)arg0, arg1, arg2, 7, 0);
    pl_oricom_vc(arg0);
    pl_oricom_sd(arg0);
}

INCLUDE_ASM("asm/nonmatchings/set04", ef_comn_set);

INCLUDE_ASM("asm/nonmatchings/set04", set04_mv);

extern s8 set04_time_tbl[];
extern s8 timer_tbl__124[8];
void set04_type00(PLW *wk);
void set04_type00(PLW *wk) {
    s16 t;
    switch (wk->unk_005) {
    case 0:
        wk->timer2 = timer_tbl__124[*(u8 *)&wk->unk_021];
        wk->unk_002 = 0;
        wk->unk_005++;
    case 1:
        wk->timer = 0;
        t = wk->timer2 - 1;
        wk->timer2 = t;
        if (t >= 0) {
            break;
        }
        wk->unk_005++;
        wk->unk_002 = 1;
    case 2:
        if (wk->timer > set04_time_tbl[wk->unk_020]) {
            wk->unk_004 = 2;
        }
        break;
    }
}

extern s8 set04_time_tbl[];
void set04_type01(void *arg0);
void set04_type01(void *arg0) {
    struct { s8 p[0x1c]; s16 v; } *fa_arg0_1C;
    struct { s8 p[0xac]; u16 v; } *fa_arg0_AC;
    fa_arg0_AC = (void *)arg0;
    fa_arg0_1C = (void *)arg0;
    if (fa_arg0_1C->v >= *(set04_time_tbl + M2C_FIELD(arg0, s8 *, 0x20))) {
        fa_arg0_1C->v = 0;
    }
    fa_arg0_AC->v += 0x400;
}

void set04_type02(PLW *wk) {
    if (wk->timer > set04_time_tbl[wk->unk_020]) {
        wk->unk_004 = 2;
    }
}

INCLUDE_ASM("asm/nonmatchings/set04", set04_type03);

INCLUDE_ASM("asm/nonmatchings/set04", set04_type04);

void set04_type07(void *arg0);
void set04_type07(void *arg0) {
    s16 temp_v1;
    s8 temp_a1;
    s8 *p = (s8 *)arg0;

    temp_a1 = p[5];
    switch (temp_a1) {                              /* irregular */
    case 0:
        *(s16 *)(p + 0x1E) = 0x10;
        p[2] = 0;
        p[5] = (s8) (p[5] + 1);
        /* fallthrough */
    case 1:
        *(s16 *)(p + 0x1C) = 0;
        temp_v1 = *(s16 *)(p + 0x1E) - 1;
        *(s16 *)(p + 0x1E) = temp_v1;
        if ((s16) temp_v1 < 0) {
            p[5] = (s8) (p[5] + 1);
            p[2] = 1;
        case 2:
            if (*(s16 *)(p + 0x1C) > set04_time_tbl[p[0x20]]) {
                p[4] = 2;
            }
        }
        break;
    }
}

extern s8 timer_tbl__192[8];
void set04_type08(PLW *wk);
void set04_type08(PLW *wk) {
    s16 t;
    switch (wk->unk_005) {
    case 0:
        wk->timer2 = timer_tbl__192[*(u8 *)&wk->unk_021];
        wk->unk_002 = 0;
        wk->unk_005++;
        wk->unk_0AC = 0;
    case 1:
        wk->timer = 0;
        t = wk->timer2 - 1;
        wk->timer2 = t;
        if (t >= 0) {
            break;
        }
        wk->unk_005++;
        wk->unk_002 = 1;
        break;
    case 2:
        if (wk->timer > set04_time_tbl[wk->unk_020]) {
            wk->unk_004 = 2;
        }
        break;
    }
}
