typedef int s32;

typedef struct {
    char pad_0[0x4];
    s32 f_4;
} ARG0_T;
s32 ADXB_GetStat(ARG0_T *arg0) {
    return arg0->f_4;
}
