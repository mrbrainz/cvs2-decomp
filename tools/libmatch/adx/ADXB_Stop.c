typedef int s32;
typedef s32 M2C_UNK;

typedef struct {
    char pad_0[0x4];
    s32 f_4;
    s32 f_8;
} ARG0_T;
M2C_UNK ADXPD_Stop(s32);                            /* extern */

void ADXB_Stop(ARG0_T *arg0) {
    ADXPD_Stop(arg0->f_8);
    arg0->f_4 = 0;
}
