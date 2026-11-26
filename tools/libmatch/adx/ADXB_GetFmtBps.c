typedef signed char s8;

typedef struct {
    char pad_0[0xD];
    s8 f_d;
} ARG0_T;
s8 ADXB_GetFmtBps(ARG0_T *arg0) {
    return arg0->f_d;
}
