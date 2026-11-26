typedef int s32;

typedef struct {
    char pad_0[0x34];
    s32 f_34;
} ARG0_T;
s32 ADXB_GetLpEndOfst(ARG0_T *arg0) {
    return arg0->f_34;
}
