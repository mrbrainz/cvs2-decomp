typedef int s32;
#define M2C_FIELD(p, type, off) (*(type)((char *)(p) + (off)))
#define NULL 0

extern s32 *D_003F7028;
extern s32 *D_003F702C;
extern s32 *D_003F7030;

void mceGetInfoApdx(s32 arg0) {
    s32 temp_a0;

    temp_a0 = arg0 | 0x20000000;
    if (D_003F7028 != NULL) {
        *D_003F7028 = M2C_FIELD(temp_a0, s32 *, 0);
    }
    if (D_003F702C != NULL) {
        *D_003F702C = M2C_FIELD(temp_a0, s32 *, 4);
    }
    if (D_003F7030 != NULL) {
        *D_003F7030 = M2C_FIELD(temp_a0, s32 *, 0x90);
    }
}
