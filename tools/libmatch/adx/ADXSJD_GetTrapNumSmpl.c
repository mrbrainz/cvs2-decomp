typedef int s32;

typedef struct {
    char pad_0[0x3C];
    s32 f_3c;
} ARG0_T;
s32 ADXSJD_GetTrapNumSmpl(ARG0_T *arg0) {
    return arg0->f_3c;
}
