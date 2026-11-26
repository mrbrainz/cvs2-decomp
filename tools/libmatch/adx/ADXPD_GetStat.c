typedef int s32;

typedef struct {
    char pad_0[0xC];
    s32 f_c;
} ARG0_T;
s32 ADXPD_GetStat(ARG0_T *arg0) {
    return arg0->f_c;
}
