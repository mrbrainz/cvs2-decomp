typedef int s32;

typedef struct {
    char pad_0[0xA0];
    s32 f_a0;
} ARG0_T;
s32 ADXB_GetDecNumSmpl(ARG0_T *arg0) {
    return arg0->f_a0;
}
