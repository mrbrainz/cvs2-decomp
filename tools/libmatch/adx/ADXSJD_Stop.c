typedef signed char s8;
typedef int s32;
typedef s32 M2C_UNK;

typedef struct {
    char pad_0[0x1];
    s8 f_1;
    char pad_1[0x2];
    s32 f_4;
} ARG0_T;
M2C_UNK ADXB_Stop(s32);                             /* extern */

void ADXSJD_Stop(ARG0_T *arg0) {
    ADXB_Stop(arg0->f_4);
    arg0->f_1 = 0;
}
