typedef signed char s8;

typedef struct {
    char pad_0[0x1];
    s8 f_1;
} ARG0_T;
void ADXAMP_Stop(ARG0_T *arg0) {
    arg0->f_1 = 0;
}
