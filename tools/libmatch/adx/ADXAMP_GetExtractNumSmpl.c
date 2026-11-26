typedef int s32;

typedef struct {
    char pad_0[0x14];
    s32 f_14;
} ARG0_T;
s32 ADXAMP_GetExtractNumSmpl(ARG0_T *arg0) {
    return arg0->f_14;
}
