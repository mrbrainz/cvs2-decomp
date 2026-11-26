typedef short s16;

typedef struct {
    char pad_0[0x60];
    s16 f_60;
} ARG0_T;
s16 ADXT_GetErrCode(ARG0_T *arg0) {
    return arg0->f_60;
}
