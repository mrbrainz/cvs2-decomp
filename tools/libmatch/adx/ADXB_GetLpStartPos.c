typedef int s32;

typedef struct {
    char pad_0[0x28];
    s32 f_28;
} ARG0_T;
s32 ADXB_GetLpStartPos(ARG0_T *arg0) {
    return arg0->f_28;
}
