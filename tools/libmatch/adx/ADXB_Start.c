typedef int s32;

typedef struct {
    char pad_0[0x4];
    s32 f_4;
} ARG0_T;
void ADXB_Start(ARG0_T *arg0) {
    if (arg0->f_4 == 0) {
        arg0->f_4 = 1;
    }
}
