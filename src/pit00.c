#include "common.h"
#include "plw.h"
#include "m2c.h"

static void pit00_mv(void *);
void Pit00_set(void);
void Pit00_set(void) {
    s32 n;
    s32 i;
    void *p;

    n = (Sys->unk_03B[0xD5] != 0) ? 5 : 6;
    for (i = 0; i < n; i++) {
        p = (void *) Pull_work(0, 5, 1);
        if (p == 0) {
            break;
        }
        M2C_FIELD(p, M2C_UNK **, 0x10) = (void *) pit00_mv;
        M2C_FIELD(p, s32 *, 0x28) |= 1;
        M2C_FIELD(p, s8 *, 0x20) = i;
    }
}

extern u8 model_work[];
extern u8 model_no__54[6];
static void pit00_mv(void *arg0);
static void pit00_mv(void *arg0) {
    struct { s8 p[0x28]; s32 v; } *fa_arg0_28;
    struct { s8 p[0x38]; s32 v; } *fa_arg0_38;
    struct { s8 p[0x88]; s16 v; } *fa_arg0_88;
    struct { s8 p[0x2]; s8 v; } *fa_arg0_2;
    struct { s8 p[0x4]; s8 v; } *fa_arg0_4;
    s8 temp_v1;

    fa_arg0_4 = (void *)arg0;
    fa_arg0_2 = (void *)arg0;
    fa_arg0_88 = (void *)arg0;
    fa_arg0_38 = (void *)arg0;
    fa_arg0_28 = (void *)arg0;
    temp_v1 = fa_arg0_4->v;
    switch (temp_v1) {                              /* irregular */
    case 0:
        fa_arg0_88->v = (s16) model_no__54[M2C_FIELD(arg0, s8 *, 0x20)];
        M2C_FIELD(arg0, u8 **, 0x2C) = (u8 *) (model_work + 0x40);
        fa_arg0_2->v = 1;
        fa_arg0_4->v = (s8) (fa_arg0_4->v + 1);
        if (M2C_FIELD(arg0, s8 *, 0x20) == 4) {
            fa_arg0_38->v = 0xBDCCCCCD;
            fa_arg0_28->v = (s32) (fa_arg0_28->v | 1);
        }
        /* fallthrough */
    case 1:
        break;
    }
}
