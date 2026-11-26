typedef int s32;

typedef struct {
    char pad_0[0x40];
    s32 f_40;
} ARG0_T;
s32 ADXSJD_GetTrapCnt(ARG0_T *arg0) {
    return arg0->f_40;
}
