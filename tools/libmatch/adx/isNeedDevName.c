typedef int s32;
typedef s32 M2C_UNK;
#define M2C_FIELD(p, type, off) (*(type)((char *)(p) + (off)))
#define NULL 0

void *getDevice();                                  /* extern */

s32 isNeedDevName(void) {
    s32 (*temp_v0)(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    void *temp_v0_2;

    temp_v0_2 = getDevice();
    if (temp_v0_2 != NULL) {
        temp_v0 = M2C_FIELD(temp_v0_2, s32 (**)(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK), 0x60);
        if (temp_v0 != NULL) {
            return temp_v0(0, 0x64, 0, 0);
        }
    }
    return 0;
}
