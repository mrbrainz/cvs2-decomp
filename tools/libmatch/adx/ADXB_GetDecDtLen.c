typedef int s32;

typedef struct {
    char pad_0[0xA4];
    s32 f_a4;
} ARG0_T;
s32 ADXB_GetDecDtLen(ARG0_T *arg0) {
    return arg0->f_a4;
}
