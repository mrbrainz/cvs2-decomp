typedef short s16;

typedef struct {
    char pad_0[0x1C];
    s16 f_1c;
} ARG0_T;
s16 ADXB_GetCof(ARG0_T *arg0) {
    return arg0->f_1c;
}
