/* adxb_2EBC28/ADXB_Reset */
typedef int s32;
typedef s32 M2C_UNK;
#define M2C_FIELD(p, type, off) (*(type)((char *)(p) + (off)))

M2C_UNK ADXPD_Reset(s32);                           /* extern */

void ADXB_Reset(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 4) == 3) {
        ADXPD_Reset(M2C_FIELD(arg0, s32 *, 8));
        M2C_FIELD(arg0, s32 *, 0x9C) = 0;
        M2C_FIELD(arg0, s32 *, 4) = 0;
    }
}
