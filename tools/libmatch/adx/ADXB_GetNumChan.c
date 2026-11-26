typedef signed char s8;

typedef struct {
    char pad_0[0xE];
    s8 f_e;
} ARG0_T;
s8 ADXB_GetNumChan(ARG0_T *arg0) {
    return arg0->f_e;
}
