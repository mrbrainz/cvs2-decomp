typedef int s32;

typedef struct {
    char pad_0[0x18];
    s32 f_18;
    s32 f_1c;
} ARG0_T;
s32 ADXSTM_GetBufSize(ARG0_T *arg0, s32 *arg1, s32 *arg2) {
    *arg1 = arg0->f_1c;
    *arg2 = arg0->f_18;
    return 1;
}
