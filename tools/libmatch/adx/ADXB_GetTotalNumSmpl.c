typedef int s32;

typedef struct {
    char pad_0[0x18];
    s32 f_18;
} ARG0_T;
s32 ADXB_GetTotalNumSmpl(ARG0_T *arg0) {
    return arg0->f_18;
}
