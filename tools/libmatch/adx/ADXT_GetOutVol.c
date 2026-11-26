typedef short s16;

typedef struct {
    char pad_0[0x40];
    s16 f_40;
} ARG0_T;
s16 ADXT_GetOutVol(ARG0_T *arg0) {
    return arg0->f_40;
}
