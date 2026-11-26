typedef int s32;

typedef struct {
    char pad_0[0xC];
    s32 f_c;
    s32 f_10;
} ARG0_T;
void ADXPD_Start(ARG0_T *arg0) {
    if (arg0->f_c == 0) {
        arg0->f_10 = 0;
        arg0->f_c = 1;
    }
}
