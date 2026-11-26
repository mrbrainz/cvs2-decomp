typedef float f32;

typedef struct {
    char pad_0[0x24];
    f32 f_24;
} ARG0_T;
f32 ADXAMP_GetFrmLen(ARG0_T *arg0) {
    return arg0->f_24;
}
