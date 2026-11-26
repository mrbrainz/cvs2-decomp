typedef signed char s8;

typedef struct {
    char pad_0[0xF];
    s8 f_f;
} ARG0_T;
s8 ADXB_GetBlkLen(ARG0_T *arg0) {
    return arg0->f_f;
}
