typedef float f32;

typedef struct {
    char pad_0[0x28];
    f32 f_28;
} ARG0_T;
f32 ADXAMP_GetFrmPrd(ARG0_T *arg0) {
    return arg0->f_28;
}
