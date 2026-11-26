typedef short s16;

typedef struct {
    char pad_0[0x24];
    s16 f_24;
} ARG0_T;
s16 ADXB_GetNumLoop(ARG0_T *arg0) {
    return arg0->f_24;
}
