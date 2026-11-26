typedef signed char s8;

typedef struct {
    char pad_0[0x1];
    s8 f_1;
} ARG0_T;
s8 ADXAMP_GetStat(ARG0_T *arg0) {
    return arg0->f_1;
}
