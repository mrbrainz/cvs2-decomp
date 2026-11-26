typedef int s32;

typedef struct {
    char pad_0[0x2C];
    s32 f_2c;
} ARG0_T;
s32 ADXSJD_GetDecNumSmpl(ARG0_T *arg0) {
    return arg0->f_2c;
}
