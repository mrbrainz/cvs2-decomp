typedef short s16;

typedef struct {
    char pad_0[0xA8];
    s16 f_a8;
} ARG0_T;
s16 ADXB_GetFormat(ARG0_T *arg0) {
    return arg0->f_a8;
}
