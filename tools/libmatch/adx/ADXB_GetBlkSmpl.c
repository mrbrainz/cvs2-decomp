typedef int s32;

typedef struct {
    char pad_0[0x10];
    s32 f_10;
} ARG0_T;
s32 ADXB_GetBlkSmpl(ARG0_T *arg0) {
    return arg0->f_10;
}
