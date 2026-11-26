typedef short s16;
typedef int s32;
typedef s32 M2C_UNK;
#define NULL 0

typedef struct {
    s16 f_0;
    char pad_0[0x6];
    s32 f_8;
} ARG0_T;
M2C_UNK ADXPD_Destroy(s32);                         /* extern */
M2C_UNK memset(void *, M2C_UNK, M2C_UNK);           /* extern */

void ADXB_Destroy(ARG0_T *arg0) {
    if (arg0 != NULL) {
        ADXPD_Destroy(arg0->f_8);
        memset(arg0, 0, 0xB8);
        arg0->f_0 = 0;
    }
}
